#pragma once

#include <algorithm>

/*
 * Верните 0 если и только если треугольник невозможно построить
 * Верните 1 если и только если треугольник вырожденный
 * Верните 2 если и только если треугольник остроугольный
 * Верните 3 если и только если треугольник прямоугольный
 * Верните 4 если и только если треугольник тупоугольный
 */

int WhichTriangle(double a, double b, double c) {
  int res;
  if (c > a) {
    std::swap(a, c);
  }
  if (b > a) {
    std::swap(a, b);
  }
  int64_t asq = a * a;
  int64_t bsq = b * b;
  int64_t csq = c * c;
  if (asq < bsq + csq) {
    res = 2;
  }
  if (asq == bsq + csq) {
    res = 3;
  }
  if (asq > bsq + csq) {
    res = 4;
  }
  if (a > b + c) {
    res = 0;
  }
  if (a == b + c) {
    res = 1;
  }
  return res;
}
