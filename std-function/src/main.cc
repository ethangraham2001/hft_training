#include <iostream>
#include <print>

#include "../include/Function.hh"

void print_num(int i) { std::print("{} | ", i); }

int main() {
  /* Test that this makes sense... */
  function<void, int> f_print_num;
}
