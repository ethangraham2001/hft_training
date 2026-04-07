#ifndef INSTANT_WRITE_MULTIPLE_READ_HH
#define INSTANT_WRITE_MULTIPLE_READ_HH

#include <array>
#include <atomic>

template <typename Element>
  requires(sizeof(Element) < 128)
class InstantWriteMultipleRead {
public:
  InstantWriteMultipleRead() : pos_(0) {}

  void Write(const Element &value) {
    std::int64_t curr = pos_.load(std::memory_order_relaxed);
    elems_[curr & mask] = value;
    pos_.store(curr + 1, std::memory_order_release);
  }

  bool Read(Element &out) const {
    std::int64_t currPos = pos_.load(std::memory_order_acquire);
    if (currPos == 0)
      return false;
    out = elems_[(currPos - 1) & mask];
    return pos_.load(std::memory_order_acquire) == currPos;
  }

private:
  static constexpr std::int64_t elemsSize = 128;
  static constexpr std::int64_t mask = elemsSize - 1;
  static_assert((elemsSize & (elemsSize - 1)) == 0,
                "elemsSize should be a power of 2");

  std::array<Element, elemsSize> elems_;
  alignas(64) std::atomic<std::int64_t> pos_;
};

#endif /* INSTANT_WRITE_MULTIPLE_READ_HH */
