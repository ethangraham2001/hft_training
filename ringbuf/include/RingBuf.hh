#ifndef RINGBUF_HH
#define RINGBUF_HH

#include <atomic>
#include <concepts>
#include <mutex>
#include <optional>
#include <vector>

template <typename T, typename D>
concept RingBuf = requires(T t, D d) {
  { t.put(d) } -> std::same_as<bool>;
  { t.get() } -> std::same_as<std::optional<D>>;
};

template <typename T, std::uint64_t dataSize>
  requires(std::is_trivially_copy_assignable_v<T>)
class LockedRingBuf {
public:
  LockedRingBuf() : data_(dataSize), consumer_(0), producer_(0) {}

  bool put(T elem) {
    m_.lock();
    if (used() >= dataSize) {
      m_.unlock();
      return false;
    }

    data_[producer_++ % dataSize] = elem;

    m_.unlock();
    return true;
  }

  std::optional<T> get() {
    m_.lock();
    if (consumer_ == producer_) {
      m_.unlock();
      return std::nullopt;
    }

    T value = data_[(consumer_++) % dataSize];
    m_.unlock();
    return value;
  }

private:
  std::vector<T> data_;
  std::mutex m_;

  std::uint64_t consumer_;
  std::uint64_t producer_;

  std::size_t used() { return producer_ - consumer_; }
};

template <typename T, std::uint64_t dataSize>
  requires(std::is_trivially_copyable_v<T>)
class LockFreeRingBuf {
public:
  LockFreeRingBuf() : data_(dataSize), producer_(0), consumer_(0) {}

  bool put(T elem) {
    std::uint64_t producer = producer_.load(std::memory_order_relaxed);
    std::uint64_t consumer = consumer_.load(std::memory_order_acquire);

    if (producer - consumer >= dataSize)
      return false;

    data_[producer % dataSize] = elem;

    /* All previous writes should complete before release. */
    producer_.store(producer + 1, std::memory_order_release);
    return true;
  }

  std::optional<T> get() {
    std::uint64_t consumer = consumer_.load(std::memory_order_relaxed);
    /* All previous writes to this variable should be visible. */
    std::uint64_t producer = producer_.load(std::memory_order_acquire);

    if (consumer == producer)
      return std::nullopt;

    auto val = data_[consumer % dataSize];
    consumer_.store(consumer + 1, std::memory_order_release);
    return val;
  }

private:
  std::vector<T> data_;
  std::atomic<std::uint64_t> producer_;
  std::atomic<std::uint64_t> consumer_;
};

#endif /* RINGBUF_HH */
