#include <iostream>

#include "../include/RWLock.hh"

int main() {
  RWSpinLock lock;
  lock.lockRead();
  lock.unlockRead();
}
