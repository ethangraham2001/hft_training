# Compile-Time Accumulate

In high-frequency trading, lookup tables and configuration hashes are often
precomputed at compile time to ensure the critical path does zero unnecessary
work.

Your task is to implement a constexpr version of a fold operation (similar to
`std::accumulate`). Your function must take a compile-time sized array (like
`std::array`), an initial value, and an optional binary operation. It must
reduce the array to a single value entirely during compilation.

If no binary operation is provided, the function should default to addition.

You should implement the following templated constexpr functions. You may use
C++14 or C++17 features.

```cpp
#include <array>
#include <cstdint>

// Version 1: Default addition
template <typename T, std::size_t N>
constexpr T compile_time_accumulate(const std::array<T, N>& arr, T init);

// Version 2: Custom binary operation
template <typename T, std::size_t N, typename BinaryOperation>
constexpr T compile_time_accumulate(const std::array<T, N>& arr, T init,
                                    BinaryOperation op);
```
