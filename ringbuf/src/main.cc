#include <iostream>
#include <stdexcept>
#include <thread>

#include "RingBuf.hh"

template <typename T, typename Rb>
  requires(RingBuf<Rb, T>)
void test(Rb &rb) {
  constexpr std::uint64_t numIters = 10'000'000;
  auto thread1Work = [&rb]() {
    float ctr = 0.0f;
    for (std::uint64_t i = 0; i < numIters; i++) {
      while (!rb.put(ctr))
        std::this_thread::yield();
      ctr += 1.0f;
    }
  };

  auto thread2Work = [&rb]() {
    float ctr = 0.0f;
    for (std::uint64_t i = 0; i < numIters; i++) {
      std::optional<float> val = std::nullopt;
      do {
        val = rb.get();
        std::this_thread::yield();
      } while (!val.has_value());

      if (val.value() != ctr)
        throw std::runtime_error(std::format(
            "incorrect value! expected {} but got {}", ctr, val.value()));
      ctr += 1.0f;
    }
  };

  auto start = std::chrono::high_resolution_clock::now();
  auto thread1 = std::thread(thread1Work);
  auto thread2 = std::thread(thread2Work);

  thread1.join();
  thread2.join();
  auto end = std::chrono::high_resolution_clock::now();

  auto duration =
      std::chrono::duration_cast<std::chrono::milliseconds>(end - start)
          .count();
  std::cout << std::format("bench took {}ms\n", duration);
}

int main() {
  constexpr std::uint64_t dataSize = 1024;

  std::cout << "running on lock-free ring buffer...\n";
  LockFreeRingBuf<float, dataSize> lockFreeRb;
  test<float, LockFreeRingBuf<float, dataSize>>(lockFreeRb);

  std::cout << "running on locked ring buffer...\n";
  LockedRingBuf<float, dataSize> rb;
  test<float, LockedRingBuf<float, dataSize>>(rb);
}
