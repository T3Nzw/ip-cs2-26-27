#include <cstddef>
#include <iostream>

int *mkArray(size_t const size, int init = 0) {
  int arr[size];

  for (size_t i = 0; i < size; ++i)
    arr[i] = init;

  return arr;
}

int main() {

  size_t n;
  std::cin >> n;

  int *arr = mkArray(n);

  delete[] arr;

  int **matrix;

  int const * const *cmatrix;

  cmatrix = matrix;


  // int const x = 10;
  // int *ptr = nullptr;
  // int **ptrptr = &ptr;

  // int const **cptrptr = ptrptr;

  // *cptrptr = &x;
  // **ptrptr = 11;

  return 0;
}
