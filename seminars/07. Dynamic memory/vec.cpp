#include <iostream>

// push_back()

// 1. empty()
// 2. push_back()
// 3. pop_back()
// 4. at()

void print(int *arr, size_t n) {
  for (size_t i = 0; i < n; ++i) {
    std::cout << arr[i] << ' ';
  }
  std::cout << '\n';
}

void foo(int &x) {
  x = 10;
}

void resize(int *&arr, size_t n, size_t newSize) {
  if (newSize <= n)
    return ;

  int *newArr = new int[newSize];
  for (size_t i = 0; i < n; ++i) {
    newArr[i] = arr[i];
  }
  delete[] arr;

  arr = newArr;
}

void removeElementAtIndex(size_t index, int *&arr, size_t &n) {
  if (index >= n || n == 0)
    return;

  int *newArr = new int[n - 1];
  for (size_t i = 0; i < index; ++i) {
    newArr[i] = arr[i];
  }

  for (size_t i = index + 1; i < n; ++i) {
    newArr[i - 1] = arr[i];
  }

  delete[] arr;
  arr = newArr;
  n--;
}

int main() {

  size_t n;
  std::cin >> n;

  n = n == 0 ? 1 : n;
  int *arr = new int[n];

  size_t newSize = 2 * n;

  // resize(arr, n, newSize);
  // print(arr, newSize);

  removeElementAtIndex(2, arr, n);

  std::cout << n << '\n';

  // double-free
  delete[] arr;

  return 0;
}
