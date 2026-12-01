#include <cstddef>
#include <iostream>
#include <stdexcept>

int main() {

  size_t n;
  std::cin >> n;

  if (n == 0) {
    throw std::runtime_error("size must be greater than zero");
  }

  int **arr = new int*[n]{};

  size_t index;
  int value;

  while (true) {
    std::cin >> index >> value;

    if (index >= n) {
      break;
    }

    arr[index] = new int(value);
  }

  for (size_t i = 0; i < n; ++i) {
    std::cout << (arr[index] ? *arr[index] : '#') << ' ';
  }

  int *ptr = nullptr;
  delete ptr;

  for (size_t i = 0; i < n; ++i) {
    delete arr[i];
  }
  delete[] arr;

  return 0;
}
