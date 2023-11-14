unsigned int** MakeSpiral(unsigned int n) {
  unsigned int cur_element_number = 0;
  const unsigned int bounder = n * n;
  const unsigned int unsigned_n = n;
  unsigned int** spiral_matrix = new unsigned int*[n];
  for (unsigned int i = 0; i < unsigned_n; ++i) {
    spiral_matrix[i] = new unsigned int[n];
  }
  unsigned int right_boundary = n - 1;
  unsigned int left_boundary = 0;
  while (cur_element_number < bounder) {
    for (unsigned int i = left_boundary; i <= right_boundary; ++i) {
      spiral_matrix[left_boundary][i] = ++cur_element_number;
    }
    if (cur_element_number >= bounder) {
      break;
    }
    for (unsigned int i = left_boundary + 1; i <= right_boundary; ++i) {
      spiral_matrix[i][right_boundary] = ++cur_element_number;
    }
    for (unsigned int i = right_boundary - 1; i >= left_boundary; --i) {
      spiral_matrix[right_boundary][i] = ++cur_element_number;
    }
    for (unsigned int i = right_boundary - 1; i > left_boundary; --i) {
      spiral_matrix[i][left_boundary] = ++cur_element_number;
    }
    ++left_boundary;
    --right_boundary;
  }
  return spiral_matrix;
}
