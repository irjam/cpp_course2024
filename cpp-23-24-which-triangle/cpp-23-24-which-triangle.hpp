#pragma once

#include <algorithm>

/*
 * Верните 0 если и только если треугольник невозможно построить
 * Верните 1 если и только если треугольник вырожденный
 * Верните 2 если и только если треугольник остроугольный
 * Верните 3 если и только если треугольник прямоугольный
 * Верните 4 если и только если треугольник тупоугольный
 */

int WhichTriangle(int a, int b, int c) {
  if (c > a) {
    std::swap(a, c);
  }
  if (b > a) {
    std::swap(a, b);
  }
  const int64_t kASquare = 1ll * a * a;
  const int64_t kBSquare = 1ll * b * b;
  const int64_t kCSquare = 1ll * c * c;
  if (a > b + c) {
    return 0;
  }
  if (a == b + c) {
    return 1;
  }
  if (kASquare < kBSquare + kCSquare) {
    return 2;
  }
  if (kASquare == kBSquare + kCSquare) {
    return 3;
  }
  return 4;
}
