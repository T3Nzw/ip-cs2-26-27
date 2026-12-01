#include <cstddef>
#include <iostream>

// [1,2,3,4,5]
int binarySearch(int search, int *begin, int *end) {
  int *initialBegin = begin;
  while (begin <= end) {

    int *middle = begin + (end - begin) / 2;

    if (*middle == search) {
      return middle - initialBegin;
    }
    else if (*middle < search) {
      begin = middle + 1;
    }
    else {
      end = middle - 1;
    }
  }

  return -1;
}

int binarySearch(int search, int *arr, size_t n) {
  return binarySearch(search, arr, arr + n - 1);
}

int main() {

  int arr[] = {1,2,3,4,5};
  const size_t size = sizeof(arr) / sizeof(int);

  for (size_t i = 1; i <= 6; ++i) {
    std::cout << binarySearch(i, arr, arr + size - 1);
  }

  return 0;
}
