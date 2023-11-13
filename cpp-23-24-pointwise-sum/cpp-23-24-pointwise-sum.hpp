int* PointwiseSum(const int* a, const int* b, int n) {
  int* c = new int[n];
  for (int i = 0; i < n; ++i) {
    c[i] = a[i] + b[i];
  }
  return c;
}
