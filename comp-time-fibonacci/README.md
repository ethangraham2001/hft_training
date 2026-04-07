# Compile-Time Fibonacci

In ultra-low-latency trading systems, any calculation that can be known before
the program runs should be executed by the compiler, leaving zero runtime
overhead.

Your task is to write a C++ utility that calculates the N-th number in the
Fibonacci sequence entirely at compile time. The resulting value must be a
compile-time constant, meaning it can be used in contexts that require strict
compile-time evaluation (e.g., as the size of a `std::array`, as a template
parameter, or inside a `static_assert`).

The Fibonacci sequence is defined as follows:

- `Fib(0) = 0`
- `Fib(1) = 1`
- `Fib(n) = Fib(n - 2) + Fib(n - 1)`

```cpp
#include <cstdint>

template <uint64_t N>
struct Fibonacci {
    static constexpr uint64_t value = /* ... */;
};
```
