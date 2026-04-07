# Low-Latency Reader-Writer Spinlock

In high-frequency trading, order book state is read frequently by multiple
strategy threads but written to only occasionally by a single market data
thread. Standard C++ primitives like `std::shared_mutex` rely on OS-level
futexes, which can cause unacceptable microsecond-level latency spikes due to
kernel context switching.

Your task is to implement a high-performance, user-space Reader-Writer lock
using only standard atomic operations.

The lock must support the following semantics:

1. Shared Read: Multiple threads can acquire the read lock simultaneously,
   provided no thread holds the write lock.
2. Exclusive Write: Only one thread can acquire the write lock. It cannot be
   acquired if any threads are currently reading or writing.
3. Blocking: Threads attempting to acquire a lock must busy-wait (spin) in user
   space until the lock becomes available.

```cpp
#include <atomic>

class RWSpinLock {
public:
    RWSpinLock() = default;

    // Delete copy and move semantics
    RWSpinLock(const RWSpinLock&) = delete;
    RWSpinLock& operator=(const RWSpinLock&) = delete;

    // Reader interface
    void lockRead();
    void unlockRead();

    // Writer interface
    void lockWrite();
    void unlockWrite();

private:
    // TODO: Define your atomic state here
};
```
