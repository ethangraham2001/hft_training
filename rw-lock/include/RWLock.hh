#ifndef RW_LOCK_HH
#define RW_LOCK_HH

#include <atomic>
#include <cstdint>
#include <emmintrin.h>

class RWSpinLock {
public:
  RWSpinLock() : a_(0) {}

  /* Delete copy and move semantics. */
  RWSpinLock(const RWSpinLock &) = delete;
  RWSpinLock &operator=(const RWSpinLock &) = delete;

  /* Reader interface. */
  void lockRead() {
    do {
      std::int32_t curr = a_.load(std::memory_order_relaxed);
      /* A writer currently holds the lock. */
      if (curr == -1) {
        _mm_pause();
        continue;
      }
      std::int32_t desired = curr + 1;
      if (a_.compare_exchange_strong(curr, desired, std::memory_order_acquire,
                                     std::memory_order_relaxed))
        return;

      _mm_pause();
    } while (true);
  }

  void unlockRead() { a_.fetch_sub(1, std::memory_order_release); }

  /* Writer interface. */
  void lockWrite() {
    do {
      std::int32_t curr = a_.load(std::memory_order_relaxed);
      if (curr != 0) {
        _mm_pause();
        continue;
      }
      std::int32_t desired = -1;
      if (a_.compare_exchange_strong(curr, desired, std::memory_order_acquire,
                                     std::memory_order_relaxed))
        return;

      _mm_pause();
    } while (true);
  }

  void unlockWrite() {
    /*
     * Since a only single writer can ever hold the lock, we don't need a fetch
     * add.
     */
    a_.store(0, std::memory_order_release);
  }

private:
  /* 0 means free, -1 means one writer, else n means number of readers. */
  std::atomic<std::int32_t> a_;
};

#endif /* RW_LOCK_HH */
