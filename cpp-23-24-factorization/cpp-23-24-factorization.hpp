#pragma once
#include <vector>

std::vector<int> Factorize(int n) {
  std::vector<unsigned int> factors;
  unsigned int num = n;

  for (unsigned int i = 2; i * i <= num; ++i) {
    while (num % i == 0) {
      factors.push_back(i);
      num /= i;
    }
  }

  if (num > 1) {
    factors.push_back(num);
  }

  return factors;
}
