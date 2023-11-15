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
  const int64_t asq = 1ll * a * a;
  const int64_t bsq = 1ll * b * b;
  const int64_t csq = 1ll * c * c;
  if (a > b + c) {
    return 0;
  }
  if (a == b + c) {
    return 1;
  }
  if (asq < bsq + csq) {
    return 2;
  }
  if (asq == bsq + csq) {
    return 3;
  }
  if (asq > bsq + csq) {
    return 4;
  }
}
