#pragma once

#include <cstddef>
#include <vector>

class RingBuffer {
private:
  std::vector<int> buf;
  size_t capac;
  size_t size;
  size_t last;
  size_t first;

public:
  explicit RingBuffer(size_t capacity) : capac(capacity), size(0), last(0), first(0) {
    buf.resize(capac);
  }

  size_t Size() const { 
    return size; 
  }

  bool Empty() const {
    return size == 0; 
  }

  bool TryPush(int element) {
    if (size < capac) {
      buf[last] = element;
      last = (last + 1) % capac;
      ++size;
      return true;
    }
    return false;
  }

  bool TryPop(int *element) {
    if (size != 0) {
      *element = buf[first];
      first = (first + 1) % capac;
      --size;
      return true;
    }
    return false;
  }
};
