#include "cpp-23-24-string.hpp"

String::String() : size_(0), capacity_(0), str_(nullptr) {}

String::String(size_t size, char character)
    : size_(size), capacity_(size), str_(new char[size + 1]) {
  memset(str_, character, size);
  str_[size] = '\0';
}

String::String(const char* str)
    : size_(strlen(str)),
      capacity_(strlen(str)),
      str_(new char[strlen(str) + 1]) {
  strcpy(str_, str);
}

String::String(const String& str)
    : size_(str.Size()),
      capacity_(str.Capacity()),
      str_(new char[str.Capacity() + 1]) {
  strcpy(str_, str.Data());
}

String& String::operator=(const String& str) {
  if (str_ != nullptr) {
    if (*this == str) {
      return *this;
    }
    delete[] str_;
  }
  str_ = new char[str.capacity_ + 1];
  strcpy(str_, str.Data());
  size_ = str.Size();
  capacity_ = str.Capacity();
  return *this;
}

String::~String() { delete[] str_; }

void String::Clear() {
  str_[0] = '\0';
  size_ = 0;
}

bool String::Empty() const { return size_ == 0; }

size_t String::Size() const { return size_; }

size_t String::Capacity() const { return capacity_; }

const char* String::Data() { return str_; }

const char* String::Data() const { return str_; }

void String::PushBack(char character) {
  if (capacity_ == size_) {
    if (capacity_ == 0) {
      capacity_ = 1;
    }
    Reserve(capacity_ * 2);
  }
  str_[size_] = character;
  ++size_;
  str_[size_] = '\0';
}

void String::PopBack() {
  if (size_ != 0) {
    --size_;
    str_[size_] = '\0';
  }
}

void String::Reserve(size_t new_cap) {
  if (new_cap > capacity_) {
    if (str_ == nullptr) {
      str_ = new char[new_cap + 1];
      str_[0] = '\0';
    } else {
      char* str = new char[new_cap + 1];
      strcpy(str, str_);
      delete[] str_;
      str_ = str;
    }
    capacity_ = new_cap;
  }
}

void String::Resize(size_t new_size) {
  if (new_size > capacity_) {
    Reserve(new_size + 1);
  }
  size_ = new_size;
  str_[size_] = '\0';
}

void String::Resize(size_t new_size, size_t character) {
  if (new_size > capacity_) {
    Reserve(new_size + 1);
  }
  for (size_t i = size_; i < new_size; ++i) {
    str_[i] = static_cast<char>(character);
  }
  size_ = new_size;
  str_[size_] = '\0';
}

void String::ShrinkToFit() {
  if (capacity_ > size_) {
    char* str = new char[size_ + 1];
    strcpy(str, str_);
    delete[] str_;
    str_ = str;
    capacity_ = size_;
  }
}

void String::Swap(String& other) {
  std::swap(*this, other);
  std::swap(capacity_, other.capacity_);
  std::swap(size_, other.size_);
}

char& String::operator[](size_t ind) { return *(str_ + ind); }

const char& String::operator[](size_t ind) const { return *(str_ + ind); }

char& String::Front() { return str_[0]; }

const char& String::Front() const { return str_[0]; }

char& String::Back() { return str_[size_ - 1]; }

const char& String::Back() const { return str_[size_ - 1]; }

bool String::operator<(const String& other) const {
  return strcmp(str_, other.Data()) < 0;
}

bool String::operator!=(const String& other) const {
  return strcmp(str_, other.Data()) != 0;
}

bool String::operator>=(const String& other) const {
  return strcmp(str_, other.Data()) >= 0;
}
bool String::operator==(const String& other) const {
  return strcmp(str_, other.Data()) == 0;
}
bool String::operator<=(const String& other) const {
  return strcmp(str_, other.Data()) <= 0;
}

bool String::operator>(const String& other) const {
  return strcmp(str_, other.Data()) > 0;
}

String& String::operator+=(const String& str) {
  if (capacity_ < size_ + str.Size()) {
    Reserve(std::max(size_ + str.Size(), 2 * capacity_));
  }
  strcat(str_, str.Data());
  size_ += str.size_;
  return *this;
}

String String::operator+(const String& str) const {
  String temp;
  if ((*this).Data() != nullptr) {
    temp = *this;
  }
  temp += str;
  return temp;
}

String operator*(const String& str, size_t n) {
  String temp = str;
  temp *= n;
  return temp;
}

String& String::operator*=(size_t n) {
  if (n == 0) {
    (*this).Clear();
    return *this;
  }
  String temp;
  temp = *this;
  for (size_t i = 0; i < n - 1; ++i) {
    *this += temp;
  }
  return *this;
}

std::vector<String> String::Split(const String& delim) {
  std::vector<String> ans;
  char* str = str_;
  char* temp = strstr(str, delim.Data());
  char* res = new char[Size()];
  while (temp != nullptr) {
    strncpy(res, str, temp - str);
    res[temp - str] = '\0';
    ans.push_back(res);
    str = temp + delim.Size();
    temp = strstr(str, delim.Data());
  }
  ans.push_back(str);
  delete[] res;
  return ans;
}

String String::Join(const std::vector<String>& strings) const {
  if (strings.empty()) {
    return String("");
  }
  String res = strings[0];
  for (size_t i = 1; i < strings.size(); ++i) {
    res += *this + strings[i];
  }
  return res;
}

std::istream& operator>>(std::istream& input, String& str) {
  char character;
  while (input >> character) {
    if (character != ' ' && character != '\t' && character != '\n' &&
        character != '\f' && character != '\0' && character != '\v') {
      str.PushBack(character);
    }
  }
  return input;
}

std::ostream& operator<<(std::ostream& ostream, const String& str) {
  ostream << str.Data();
  return ostream;
}
