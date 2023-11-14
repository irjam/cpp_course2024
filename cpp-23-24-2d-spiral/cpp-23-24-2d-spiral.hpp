int** MakeSpiral(int n) {
  unsigned int cur_element_number = 0;
  unsigned int bounder = n * n;
  unsigned int unsigned_n = n;
  int** spiral_matrix = new int*[n];
  for (unsigned int i = 0; i < unsigned_n; ++i) {
    spiral_matrix[i] = new int[n];
  }
  unsigned int right_boundary = unsigned_n - 1;
  unsigned int left_boundary = 0;
  while (cur_element_number < bounder) {
    for (unsigned int i = left_boundary; i <= right_boundary; ++i) {
      spiral_matrix[left_boundary][i] = ++cur_element_number;
    }
    if (cur_element_number >= bounder) {
      return spiral_matrix;
    }
    for (unsigned int i = left_boundary + 1; i <= right_boundary; ++i) {
      spiral_matrix[i][right_boundary] = ++cur_element_number;
    }
    for (unsigned int i = right_boundary; i >= left_boundary + 1; --i) {
      spiral_matrix[right_boundary][i - 1] = ++cur_element_number;
    }
    for (unsigned int i = right_boundary; i > left_boundary + 1; --i) {
      spiral_matrix[i - 1][left_boundary] = ++cur_element_number;
    }
    ++left_boundary;
    --right_boundary;
  }
  return spiral_matrix;
}
