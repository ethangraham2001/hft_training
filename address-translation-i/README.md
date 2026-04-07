# Address Translation I: Single-Level Paging

In low-latency systems, developers must be intimately aware of memory
hierarchies and page boundaries to optimize cache utilization and minimize TLB 
(Translation Lookaside Buffer) misses.

Your task is to write a function that simulates the hardware Memory Management
Unit (MMU). Given a 32-bit virtual address, you must translate it into a 32-bit
physical address using a provided single-level page table.

The system architecture has the following specifications:

- Address Size: 32-bit (for both virtual and physical addresses).
- Page Size: 4 KB (4096 bytes).
- The Virtual Page Number (VPN) occupies the most significant bits of the
  virtual address.
- The Page Offset occupies the least significant bits.

```cpp
#include <cstdint>
#include <vector>
#include <stdexcept>

uint32_t translate_address(uint32_t virtual_address,
                           const std::vector<uint32_t>& page_table);
```
