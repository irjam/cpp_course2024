#include <utility>

std::pair<int, const int*> Range(int from, int to, int step = 1) {
  unsigned int size = 0;
  int* result = nullptr;

  if (from < to && step > 0) {
    size = (to - from + step - 1) / step;
    result = new int[size];
    for (int i = 0, val = from; i < size; ++i, val += step) {
      result[i] = val;
    }
  }
  if (from > to && step < 0) {
    size = (from - to - step - 1) / (-step);
    result = new int[size];
    for (int i = 0, val = from; i < size; ++i, val += step) {
      result[i] = val;
    }
  }
  
  std::pair<int, const int*> ans(size, result);
  return ans;
}
