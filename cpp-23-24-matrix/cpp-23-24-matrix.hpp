#pragma once

#include <algorithm>
#include <vector>

template <size_t N, size_t M, typename T = int64_t>
class Matrix {
 public:
  Matrix();
  Matrix(const T& elem);
  Matrix(const std::vector<std::vector<T>>& vec);

  T& operator()(size_t index1, size_t index2);
  const T& operator()(size_t index1, size_t index2) const;
  const Matrix<N, M, T>& operator+=(const Matrix<N, M, T>& matrix);
  const Matrix<N, M, T>& operator-=(const Matrix<N, M, T>& matrix);
  Matrix<M, N, T> Transposed() const;
  bool operator==(const Matrix<N, M, T>& matrix) const;

 private:
  std::vector<std::vector<T>> data_;
};

template <size_t N, typename T>
class Matrix<N, N, T> {
 public:
  Matrix();
  Matrix(const T& elem);
  Matrix(const std::vector<std::vector<T>>& vec);

  T& operator()(size_t index1, size_t index2);
  const T& operator()(size_t index1, size_t index2) const;
  const Matrix<N, N, T>& operator+=(const Matrix<N, N, T>& matrix);
  const Matrix<N, N, T>& operator-=(const Matrix<N, N, T>& matrix);
  Matrix<N, N, T> Transposed() const;
  bool operator==(const Matrix<N, N, T>& matrix) const;
  T Trace() const;

 private:
  std::vector<std::vector<T>> data_;
};

template <size_t N, size_t M, typename T>
Matrix<N, M, T> operator*(const Matrix<N, M, T>& matrix, const T& scalar);

template <size_t N, size_t M, typename T>
Matrix<N, M, T> operator*(const T& scalar, const Matrix<N, M, T>& matrix);

template <size_t N, size_t M, typename T>
Matrix<N, M, T> operator+(const Matrix<N, M, T>& matrix1,
                          const Matrix<N, M, T>& matrix2);

template <size_t N, size_t M, typename T>
Matrix<N, M, T> operator-(const Matrix<N, M, T>& matrix1,
                          const Matrix<N, M, T>& matrix2);

template <size_t N, size_t M, typename T>
Matrix<N, M, T> operator*=(const Matrix<N, M, T>& matrix, const T& scalar);

template <size_t N, size_t M, size_t K, typename T>
Matrix<N, K, T> operator*(const Matrix<N, M, T>& matrix1,
                          const Matrix<M, K, T>& matrix2);

template <size_t N, size_t M, typename T>
Matrix<N, M, T>::Matrix() : data_(N, std::vector<T>(M)) {}

template <size_t N, size_t M, typename T>
Matrix<N, M, T>::Matrix(const T& elem) : data_(N, std::vector<T>(M, elem)) {}

template <size_t N, size_t M, typename T>
Matrix<N, M, T>::Matrix(const std::vector<std::vector<T>>& vec) : data_(vec) {}

template <size_t N, size_t M, typename T>
T& Matrix<N, M, T>::operator()(size_t index1, size_t index2) {
  return data_[index1][index2];
}

template <size_t N, size_t M, typename T>
const T& Matrix<N, M, T>::operator()(size_t index1, size_t index2) const {
  return data_[index1][index2];
}

template <size_t N, size_t M, typename T>
const Matrix<N, M, T>& Matrix<N, M, T>::operator+=(
    const Matrix<N, M, T>& matrix) {
  for (size_t i = 0; i < N; ++i) {
    for (size_t j = 0; j < M; ++j) {
      data_[i][j] += matrix(i, j);
    }
  }
  return *this;
}

template <size_t N, size_t M, typename T>
const Matrix<N, M, T>& Matrix<N, M, T>::operator-=(
    const Matrix<N, M, T>& matrix) {
  for (size_t i = 0; i < N; ++i) {
    for (size_t j = 0; j < M; ++j) {
      data_[i][j] -= matrix(i, j);
    }
  }
  return *this;
}

template <size_t N, size_t M, typename T>
Matrix<M, N, T> Matrix<N, M, T>::Transposed() const {
  Matrix<M, N, T> res_trans;
  for (size_t i = 0; i < M; ++i) {
    for (size_t j = 0; j < N; ++j) {
      res_trans(i, j) = data_[j][i];
    }
  }
  return res_trans;
}

template <size_t N, size_t M, typename T>
bool Matrix<N, M, T>::operator==(const Matrix<N, M, T>& matrix) const {
  for (size_t i = 0; i < N; ++i) {
    for (size_t j = 0; j < M; ++j) {
      if (data_[i][j] != matrix(i, j)) {
        return false;
      }
    }
  }
  return true;
}

template <size_t N, typename T>
Matrix<N, N, T>::Matrix() : data_(N, std::vector<T>(N)) {}

template <size_t N, typename T>
Matrix<N, N, T>::Matrix(const T& elem) : data_(N, std::vector<T>(N, elem)) {}

template <size_t N, typename T>
Matrix<N, N, T>::Matrix(const std::vector<std::vector<T>>& vec) : data_(vec) {}

template <size_t N, typename T>
T& Matrix<N, N, T>::operator()(size_t index1, size_t index2) {
  return data_[index1][index2];
}

template <size_t N, typename T>
const T& Matrix<N, N, T>::operator()(size_t index1, size_t index2) const {
  return data_[index1][index2];
}

template <size_t N, typename T>
const Matrix<N, N, T>& Matrix<N, N, T>::operator+=(
    const Matrix<N, N, T>& matrix) {
  for (size_t i = 0; i < N; ++i) {
    for (size_t j = 0; j < N; ++j) {
      data_[i][j] += matrix(i, j);
    }
  }
  return *this;
}

template <size_t N, typename T>
const Matrix<N, N, T>& Matrix<N, N, T>::operator-=(
    const Matrix<N, N, T>& matrix) {
  for (size_t i = 0; i < N; ++i) {
    for (size_t j = 0; j < N; ++j) {
      data_[i][j] -= matrix(i, j);
    }
  }
  return *this;
}

template <size_t N, typename T>
Matrix<N, N, T> Matrix<N, N, T>::Transposed() const {
  Matrix<N, N, T> res_trans;
  for (size_t i = 0; i < N; ++i) {
    for (size_t j = 0; j < N; ++j) {
      res_trans(i, j) = data_[j][i];
    }
  }
  return res_trans;
}

template <size_t N, typename T>
bool Matrix<N, N, T>::operator==(const Matrix<N, N, T>& matrix) const {
  for (size_t i = 0; i < N; ++i) {
    for (size_t j = 0; j < N; ++j) {
      if (data_[i][j] != matrix(i, j)) {
        return false;
      }
    }
  }
  return true;
}

template <size_t N, typename T>
T Matrix<N, N, T>::Trace() const {
  T res = data_[0][0];
  for (size_t i = 1; i < N; i++) {
    res += data_[i][i];
  }
  return res;
}

template <size_t N, size_t M, typename T>
Matrix<N, M, T> operator*=(const Matrix<N, M, T>& matrix, const T& scalar) {
  for (size_t i = 0; i < N; ++i) {
    for (size_t j = 0; j < M; ++j) {
      matrix(i, j) = matrix(i, j) * scalar;
    }
  }
  return matrix;
}

template <size_t N, size_t M, typename T>
Matrix<N, M, T> operator*(const Matrix<N, M, T>& matrix, const T& scalar) {
  Matrix<N, M, T> result = matrix;
  return result *= scalar;
}

template <size_t N, size_t M, typename T>
Matrix<N, M, T> operator*(const T& scalar, const Matrix<N, M, T>& matrix) {
  Matrix<N, M, T> result = matrix;
  return result *= scalar;
}

template <size_t N, size_t M, typename T>
Matrix<N, M, T> operator+(const Matrix<N, M, T>& matrix1,
                          const Matrix<N, M, T>& matrix2) {
  Matrix<N, M, T> copy = matrix1;
  copy += matrix2;
  return copy;
}

template <size_t N, size_t M, typename T>
Matrix<N, M, T> operator-(const Matrix<N, M, T>& matrix1,
                          const Matrix<N, M, T>& matrix2) {
  Matrix<N, M, T> copy = matrix1;
  copy -= matrix2;
  return copy;
}

template <size_t N, size_t M, size_t K, typename T>
Matrix<N, K, T> operator*(const Matrix<N, M, T>& matrix1,
                          const Matrix<M, K, T>& matrix2) {
  Matrix<N, K, T> result;
  for (size_t i = 0; i < N; ++i) {
    for (size_t j = 0; j < K; ++j) {
      for (size_t k = 0; k < M; ++k) {
        result(i, j) += matrix1(i, k) * matrix2(k, j);
      }
    }
  }
  return result;
}
