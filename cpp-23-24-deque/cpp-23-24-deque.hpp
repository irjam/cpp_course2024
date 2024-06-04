#include <iostream>
#include <vector>

template <typename T>
class Deque {
 public:
  Deque();
  Deque(const Deque& other);
  Deque(size_t count, const T& val = T());
  ~Deque();

  Deque& operator=(const Deque& other);

  void swap(Deque& other);

  size_t size() const;
  const T& operator[](size_t idx) const;
  T& operator[](size_t idx);
  T& at(size_t idx);
  const T& at(size_t idx) const;
  void push_front(const T& val);
  void push_back(const T& val);
  void pop_front();
  void pop_back();
  bool empty() const;

  template <bool IsConst>
  struct CommonIterator {
    size_t block;
    size_t pos;
    Deque<T>* container;
    using value_type = typename std::conditional<IsConst, const T, T>::type;
    using iterator_category = std::random_access_iterator_tag;
    operator CommonIterator<true>() const;
    CommonIterator(size_t block, size_t pos, Deque<T>* container);
    CommonIterator& operator++();
    CommonIterator operator++(int);
    CommonIterator& operator--();
    CommonIterator operator--(int);
    CommonIterator& operator-=(size_t delta);
    CommonIterator& operator+=(size_t delta);
    CommonIterator operator-(size_t delta) const;
    CommonIterator operator+(size_t delta) const;

    bool operator<(const CommonIterator& other) const;
    bool operator<=(const CommonIterator& other) const;
    bool operator>(const CommonIterator& other) const;
    bool operator>=(const CommonIterator& other) const;
    bool operator!=(const CommonIterator& other) const;
    bool operator==(const CommonIterator& other) const;
    std::ptrdiff_t operator-(const CommonIterator& other) const;

    value_type& operator*();
    value_type* operator->() const;
  };

  using const_iterator = CommonIterator<true>;
  const_iterator cbegin() const;
  const_iterator begin() const;
  const_iterator cend() const;
  const_iterator end() const;

  using iterator = CommonIterator<false>;
  iterator begin();
  iterator begin() const;
  iterator end();
  iterator end() const;

  using const_reverse_iterator = std::reverse_iterator<const_iterator>;
  const_reverse_iterator rbegin() const;
  const_reverse_iterator crbegin() const;
  const_reverse_iterator rend() const;
  const_reverse_iterator crend() const;

  using reverse_iterator = std::reverse_iterator<iterator>;
  reverse_iterator rbegin();
  reverse_iterator rend();

  void erase(iterator target);
  void insert(iterator target, const T& val);

 private:
  const size_t kBlockNumber = 11;
  size_t block_number_ = kBlockNumber;
  iterator left_iter_;
  iterator right_iter_;
  std::vector<T*> buffer_;
  static const size_t kBlockSize = 64;
};

template <typename T>
Deque<T>::Deque()
    : left_iter_((block_number_ - 1) / 2, 0, this),
      right_iter_((block_number_ - 1) / 2, 0, this),
      buffer_(block_number_) {
  size_t idx = 0;
  for (; idx < block_number_; ++idx) {
    buffer_[idx] = reinterpret_cast<T*>(new char*[kBlockSize * sizeof(T)]);
  }
}

template <typename T>
Deque<T>::Deque(const Deque& other)
    : block_number_(other.size()),
      left_iter_((block_number_ - 1) / 2, 0, this),
      right_iter_((block_number_ - 1) / 2, 0, this),
      buffer_(block_number_) {
  try {
    for (size_t idx = 0; idx < block_number_; ++idx) {
      buffer_[idx] = reinterpret_cast<T*>(new char*[kBlockSize * sizeof(T)]);
    }
    for (size_t idx = 0; idx < other.size(); ++idx) {
      iterator current = right_iter_;
      new (&buffer_[current.block][current.pos]) T(other[idx]);
      ++right_iter_;
    }
  } catch (...) {
    for (auto& block : buffer_) {
      delete[] (block);
    }
    throw;
  }
}

template <typename T>
Deque<T>::Deque(size_t count, const T& val)
    : block_number_((count / kBlockSize + 1) * 2),
      left_iter_((block_number_ - 1) / 2, 0, this),
      right_iter_((block_number_ - 1) / 2, 0, this),
      buffer_(block_number_) {
  size_t idx = 0;
  try {
    for (; idx < block_number_; ++idx) {
      buffer_[idx] = reinterpret_cast<T*>(new char*[kBlockSize * sizeof(T)]);
    }
    idx = 0;
    for (; idx < count; ++idx) {
      iterator current = right_iter_;
      new (&buffer_[current.block][current.pos]) T(val);
      ++right_iter_;
    }
  } catch (...) {
    for (auto& block : buffer_) {
      delete[] (block);
    }
    throw;
  }
}

template <typename T>
Deque<T>::~Deque() {
  for (auto& block : buffer_) {
    delete[] (block);
  }
}

template <typename T>
void Deque<T>::swap(Deque& other) {
  std::swap(block_number_, other.block_number_);
  std::swap(left_iter_, other.left_iter_);
  std::swap(right_iter_, other.right_iter_);
  std::swap(buffer_, other.buffer_);
}

template <typename T>
Deque<T>& Deque<T>::operator=(const Deque& other) {
  Deque copy = other;
  swap(copy);
  return *this;
}

template <typename T>
size_t Deque<T>::size() const {
  return (right_iter_.block - left_iter_.block) * kBlockSize + right_iter_.pos -
         left_iter_.pos;
}

template <typename T>
const T& Deque<T>::operator[](size_t idx) const {
  auto start_pos = left_iter_;
  start_pos += idx;
  return buffer_[start_pos.block][start_pos.pos];
}

template <typename T>
T& Deque<T>::operator[](size_t idx) {
  auto start_pos = left_iter_;
  start_pos += idx;
  return buffer_[start_pos.block][start_pos.pos];
}

template <typename T>
T& Deque<T>::at(size_t idx) {
  if (idx < size()) {
    return this->operator[](idx);
  }
  throw std::out_of_range("Out_of_deque");
}

template <typename T>
const T& Deque<T>::at(size_t idx) const {
  if (idx < size()) {
    return this->operator[](idx);
  }
  throw std::out_of_range("Out_of_deque");
}

template <typename T>
void Deque<T>::push_front(const T& val) {
  if (left_iter_.pos != 0 || left_iter_.block != 0) {
    --left_iter_;
    new (&buffer_[left_iter_.block][left_iter_.pos]) T(val);
  } else {
    size_t add_size = right_iter_.block + 1;
    buffer_.reserve((buffer_.size() + add_size));
    block_number_ += add_size;
    left_iter_.block += add_size;
    right_iter_.block += add_size;
    --left_iter_;
    new (&buffer_[left_iter_.block][left_iter_.pos]) T(val);
  }
}

template <typename T>
void Deque<T>::push_back(const T& val) {
  if (right_iter_.pos != 0 || right_iter_.block != block_number_) {
    new (&buffer_[right_iter_.block][right_iter_.pos]) T(val);
    ++right_iter_;
  } else {
    size_t add_num_block = right_iter_.block - left_iter_.block + 1;
    block_number_ += add_num_block;
    for (size_t i = 0; i < add_num_block; ++i) {
      buffer_.insert(buffer_.end(),
                     reinterpret_cast<T*>(new char*[kBlockSize * sizeof(T)]));
    }
    new (&buffer_[right_iter_.block][right_iter_.pos]) T(val);
    ++right_iter_;
  }
}

template <typename T>
void Deque<T>::pop_front() {
  buffer_[left_iter_.block][left_iter_.pos].~T();
  ++left_iter_;
}

template <typename T>
void Deque<T>::pop_back() {
  buffer_[right_iter_.block][right_iter_.pos].~T();
  --right_iter_;
}

template <typename T>
bool Deque<T>::empty() const {
  return size() == 0;
}

template <typename T>
template <bool IsConst>
Deque<T>::CommonIterator<IsConst>::CommonIterator(size_t block, size_t pos,
                                                  Deque<T>* container)
    : block(block), pos(pos), container(container) {}

template <typename T>
template <bool IsConst>
Deque<T>::CommonIterator<IsConst>::operator CommonIterator<true>() const {
  return CommonIterator<true>(block, pos, container);
}

template <typename T>
template <bool IsConst>
typename Deque<T>::template CommonIterator<IsConst>&
Deque<T>::CommonIterator<IsConst>::operator++() {
  if (pos < kBlockSize - 1) {
    ++pos;
    return *this;
  }
  ++block;
  pos = 0;
  return *this;
}

template <typename T>
template <bool IsConst>
typename Deque<T>::template CommonIterator<IsConst>
Deque<T>::CommonIterator<IsConst>::operator++(int) {
  CommonIterator copy = *this;
  this->operator++();
  return copy;
}

template <typename T>
template <bool IsConst>
typename Deque<T>::template CommonIterator<IsConst>&
Deque<T>::CommonIterator<IsConst>::operator--() {
  if (pos > 0) {
    --pos;
    return *this;
  }
  --block;
  pos = kBlockSize - 1;
  return *this;
}

template <typename T>
template <bool IsConst>
typename Deque<T>::template CommonIterator<IsConst>
Deque<T>::CommonIterator<IsConst>::operator--(int) {
  CommonIterator copy = *this;
  this->operator--();
  return copy;
}

template <typename T>
template <bool IsConst>
typename Deque<T>::template CommonIterator<IsConst>&
Deque<T>::CommonIterator<IsConst>::operator-=(size_t delta) {
  *this += (-delta);
  return *this;
}

template <typename T>
template <bool IsConst>
typename Deque<T>::template CommonIterator<IsConst>&
Deque<T>::CommonIterator<IsConst>::operator+=(size_t delta) {
  block = (block * kBlockSize + pos + delta) / kBlockSize;
  pos = (pos + delta) % kBlockSize;
  return *this;
}

template <typename T>
template <bool IsConst>
typename Deque<T>::template CommonIterator<IsConst>
Deque<T>::CommonIterator<IsConst>::operator-(size_t delta) const {
  CommonIterator update = *this;
  update -= delta;
  return update;
}

template <typename T>
template <bool IsConst>
typename Deque<T>::template CommonIterator<IsConst>
Deque<T>::CommonIterator<IsConst>::operator+(size_t delta) const {
  CommonIterator update = *this;
  update += delta;
  return update;
}

template <typename T>
template <bool IsConst>
bool Deque<T>::CommonIterator<IsConst>::operator<(
    const CommonIterator& other) const {
  return other > *this;
}

template <typename T>
template <bool IsConst>
bool Deque<T>::CommonIterator<IsConst>::operator<=(
    const CommonIterator& other) const {
  return !(*this > other);
}

template <typename T>
template <bool IsConst>
bool Deque<T>::CommonIterator<IsConst>::operator>(
    const CommonIterator& other) const {
  return block > other.block || (block == other.block && pos > other.pos);
}

template <typename T>
template <bool IsConst>
bool Deque<T>::CommonIterator<IsConst>::operator>=(
    const CommonIterator& other) const {
  return !(*this < other);
}

template <typename T>
template <bool IsConst>
bool Deque<T>::CommonIterator<IsConst>::operator!=(
    const CommonIterator& other) const {
  return !(*this == other);
}

template <typename T>
template <bool IsConst>
bool Deque<T>::CommonIterator<IsConst>::operator==(
    const CommonIterator& other) const {
  return (*this <= other) && (*this >= other);
}

template <typename T>
template <bool IsConst>
std::ptrdiff_t Deque<T>::CommonIterator<IsConst>::operator-(
    const CommonIterator& other) const {
  return (block - other.block) * kBlockSize - other.pos + pos;
}

template <typename T>
template <bool IsConst>
typename Deque<T>::template CommonIterator<IsConst>::value_type&
Deque<T>::CommonIterator<IsConst>::operator*() {
  return (container->buffer_)[block][pos];
}

template <typename T>
template <bool IsConst>
typename Deque<T>::template CommonIterator<IsConst>::value_type*
Deque<T>::CommonIterator<IsConst>::operator->() const {
  return &((container->buffer_)[block][pos]);
}

template <typename T>
typename Deque<T>::const_iterator Deque<T>::cbegin() const {
  return left_iter_;
}

template <typename T>
typename Deque<T>::const_iterator Deque<T>::begin() const {
  return left_iter_;
}

template <typename T>
typename Deque<T>::const_iterator Deque<T>::cend() const {
  return right_iter_;
}

template <typename T>
typename Deque<T>::const_iterator Deque<T>::end() const {
  return right_iter_;
}

template <typename T>
typename Deque<T>::iterator Deque<T>::begin() const {
  return left_iter_;
}

template <typename T>
typename Deque<T>::iterator Deque<T>::begin() {
  return left_iter_;
}

template <typename T>
typename Deque<T>::iterator Deque<T>::end() const {
  return right_iter_;
}

template <typename T>
typename Deque<T>::iterator Deque<T>::end() {
  return right_iter_;
}

template <typename T>
typename Deque<T>::const_reverse_iterator Deque<T>::rbegin() const {
  return reverse_iterator(end());
}

template <typename T>
typename Deque<T>::const_reverse_iterator Deque<T>::crbegin() const {
  return reverse_iterator(cend());
}

template <typename T>
typename Deque<T>::const_reverse_iterator Deque<T>::rend() const {
  return reverse_iterator(begin());
}

template <typename T>
typename Deque<T>::const_reverse_iterator Deque<T>::crend() const {
  return reverse_iterator(cbegin());
}

template <typename T>
typename Deque<T>::reverse_iterator Deque<T>::rbegin() {
  return reverse_iterator(end());
}

template <typename T>
typename Deque<T>::reverse_iterator Deque<T>::rend() {
  return reverse_iterator(begin());
}

template <typename T>
void Deque<T>::erase(iterator target) {
  if (target != begin()) {
    for (iterator it = target + 1; it < end(); ++it) {
      std::swap(*(it - 1), *it);
    }
    pop_back();
    return;
  }
  pop_front();
}

template <typename T>
void Deque<T>::insert(iterator target, const T& val) {
  if (target != begin()) {
    auto meaning = *(end() - 1);
    push_back(meaning);
    for (iterator it = end() - 2; it > target; --it) {
      std::swap(*(it - 1), *it);
    }
    *target = val;
    return;
  }
  push_front(val);
}
