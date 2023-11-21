#pragma once

#include <cstddef>
#include <vector>

class RingBuffer {
 public:
  explicit RingBuffer(size_t capacity)
      : capac_(capacity), size_(0), last_(0), first_(0) , buf_.resize(capac_) {
  }

  size_t Size() const { return size_; }

  bool Empty() const { return size_ == 0; }

  bool TryPush(int element) {
    if (size_ < capac_) {
      buf_[last_] = element;
      last_ = (last_ + 1) % capac_;
      ++size_;
      return true;
    }
    return false;
  }

  bool TryPop(int* element) {
    if (size_ != 0) {
      *element = buf_[first_];
      first_ = (first_ + 1) % capac_;
      --size_;
      return true;
    }
    return false;
  }
  private:
  std::vector<int> buf_;
  size_t capac_;
  size_t size_;
  size_t last_;
  size_t first_;
};
