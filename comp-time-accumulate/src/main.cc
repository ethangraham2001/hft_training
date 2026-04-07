#include <array>
#include <cstdint>

template <typename T, std::size_t N>
constexpr T compile_time_accumulate(const std::array<T, N> &arr, T init) {
  T out = init;
  for (std::size_t i = 0; i < N; i++)
    out += arr.at(i);
  return out;
}

// Version 2: Custom binary operation
template <typename T, std::size_t N, typename BinaryOperation>
constexpr T compile_time_accumulate(const std::array<T, N> &arr, T init,
                                    BinaryOperation op) {
  T out = init;
  for (std::size_t i = 0; i < N; i++)
    out = op(out, arr[i]);
  return out;
}

int main() {
  constexpr std::array<int, 5> values = {1, 2, 3, 4, 5};
  constexpr int sum = compile_time_accumulate(values, 0);
  static_assert(sum == 15, "Sum should be 15");

  struct Multiplier {
    constexpr int operator()(int a, int b) const { return a * b; }
  };
  constexpr std::array<int, 4> factors = {1, 2, 3, 4};
  constexpr int product = compile_time_accumulate(factors, 1, Multiplier{});
  static_assert(product == 24, "Product should be 24");

  constexpr std::array<std::uint32_t, 3> keys = {0x0F, 0xF0, 0xAA};
  constexpr std::uint32_t hash = compile_time_accumulate(
      keys, static_cast<std::uint32_t>(0x00),
      [](std::uint32_t a, std::uint32_t b) { return a ^ b; });
  static_assert(hash == 0x55, "Hash should be 0x55");
}
