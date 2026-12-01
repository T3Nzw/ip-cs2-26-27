#include <cstddef>
#include <iostream>

void removeElementAtIndex(size_t index, int *arr, size_t n) {

}

void printDynamicArr(int *arr, unsigned sz) {
  if (!arr)
    return;

  for (unsigned i = 0; i < sz; ++i) {
    std::cout << arr[i];
  }
}

void printSingleElement(int *ptr) {
  if (!ptr)
    return;

  std::cout << *ptr;
}

void printDynamicMatrix(int **matrix, unsigned rows, unsigned cols) {
  if (!matrix)
    return;

  // ...
}

int main() {

  int arr[10];

  unsigned n;
  std::cin >> n; // 2

  // new
  // array of elements
  int *arr2 = nullptr;

  printDynamicArr(arr2, n);

  for (unsigned i = 0; i < n; ++i) {
    std::cin >> arr2[i];
  }

  delete[] arr2;

  int k = 10;

  // single element
  int *m = new int{10};

  printSingleElement(m);
  printDynamicArr(m, 1);

  std::cout << *m << '\n';

  delete m;

  // matrix
  unsigned rows, cols;
  std::cin >> rows >> cols;

  int matrixStatic[3][4];

  int **matrix = new int*[rows];
  for (unsigned row = 0; row < rows; ++row) {
    // matrix[row] ~> int *
    // matrix[row][i]
    matrix[row] = new int[cols];
  }

  for (unsigned row = 0; row < rows; ++row) {
    for (unsigned col = 0; col < cols; ++col) {
      std::cin >> matrix[row][col];
    }
  }

  printDynamicMatrix(matrix, rows, cols);

  for (unsigned row = 0; row < rows; ++row) {
    delete[] matrix[row];
  }
  delete[] matrix;

  // n, n-1, n+1,...

  return 0;
}
