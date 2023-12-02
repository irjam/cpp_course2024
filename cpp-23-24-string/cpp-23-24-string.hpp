#pragma once

#include <string.h>

#include <iostream>
#include <vector>

class String {
 public:
  String();
  String(size_t size, char character);
  String(const char* str);
  String(const String& str);

  String& operator=(const String& str);
  ~String();

  void Clear();
  bool Empty() const;
  size_t Size() const;
  size_t Capacity() const;
  const char* Data();
  const char* Data() const;
  void PushBack(char character);
  void PopBack();
  void Resize(size_t new_size);
  void Resize(size_t new_size, size_t character);
  void Reserve(size_t new_cap);
  void ShrinkToFit();
  void Swap(String& other);
  const char& operator[](size_t ind) const;
  char& operator[](size_t ind);
  char& Front();
  const char& Front() const;
  char& Back();
  const char& Back() const;

  String& operator+=(const String& str);
  String& operator*=(size_t n);

  std::vector<String> Split(const String& delim = " ");
  String Join(const std::vector<String>& strings) const;

 private:
  size_t size_;
  size_t capacity_;
  char* str_;
};

std::istream& operator>>(std::istream& input, String& str);
std::ostream& operator<<(std::ostream& ostream, const String& str);
String operator+(const String& str1, const String& str2);
String operator*(const String& str, size_t n);

bool operator<(const String& str1, const String& str2);
bool operator>(const String& str1, const String& str2);
bool operator!=(const String& str1, const String& str2);
bool operator==(const String& str1, const String& str2);
bool operator<=(const String& str1, const String& str2);
bool operator>=(const String& str1, const String& str2);
