#include <iostream>

#include "../include/InstantWriteMultipleRead.hh"

int main() {
  InstantWriteMultipleRead<std::array<std::uint8_t, 128>> ds;
  ds.Write(2);
  int res = 0;
  if (!ds.Read(res))
    std::cerr << "failed to read!\n";
  if (res != 2)
    std::cerr << "res was not 2\n";
}
