int* PointwiseSum(const int* a, const int* b, int n) {
  int* res = new int[n];
  for (unsigned int i = 0; i < n; ++i) {
    res[i] = a[i] + b[i];
  }
  return res;
}
