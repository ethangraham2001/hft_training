#include <iostream>

#include <cstdint>
#include <limits>
#include <vector>

static constexpr std::uint32_t pageSize = 4096;
static constexpr std::uint32_t log2PageSize = 12;

std::uint32_t translate_address(std::uint32_t virtual_address,
                                const std::vector<uint32_t> &page_table) {
  constexpr std::uint32_t mask = (1 << log2PageSize) - 1;
  const std::uint32_t offset = virtual_address & mask;
  const std::uint32_t vpn = virtual_address >> log2PageSize;

  if (vpn >= page_table.size() ||
      page_table[vpn] == std::numeric_limits<std::uint32_t>::max())
    throw std::invalid_argument("invalid virtual address: not mapped");

  return (page_table[vpn] << log2PageSize) | offset;
}

int main() { std::cout << "C++ template" << std::endl; }
