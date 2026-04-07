#include <array>
#include <cstdint>

/* Using templating... */
template <std::uint64_t N> struct Fibonacci {
  static constexpr std::uint64_t value =
      Fibonacci<N - 2>::value + Fibonacci<N - 1>::value;
};

template <> struct Fibonacci<0> {
  static constexpr std::uint64_t value = 0;
};

template <> struct Fibonacci<1> {
  static constexpr std::uint64_t value = 1;
};

static consteval std::uint64_t fibonacci(std::uint64_t n) {
  if (n == 0)
    return 0;
  if (n == 1)
    return 1;
  return fibonacci(n - 2) + fibonacci(n - 1);
}

int main() {
  constexpr std::uint64_t fibTemplate = Fibonacci<10>::value;
  constexpr std::uint64_t fibConstexpr = fibonacci(10);
  static_assert(fibTemplate == fibConstexpr, "values should be equal");

  std::array<char, fibTemplate> testTemplate;
  std::array<char, fibConstexpr> testConstexpr;
  static_assert(sizeof(testTemplate) == sizeof(testConstexpr));
}
