#include <cstddef>
#include <iostream>
#include <utility>

// [1,2,3,4]
// 1, 4
// 2, 3

// [4,3,2,1]
void reverse(int *begin, int *end) {
  while (begin < end) {
    std::swap(*begin, *end);
    begin++;
    end--;
  }
}

int main() {

  int arr[] = {1,2,3,4};

  const size_t size = sizeof(arr) / sizeof(int);
  reverse(arr, arr + size - 1);

  for (size_t i = 0; i < size; ++i) {
    std::cout << arr[i] << ' ';
  }

  return 0;
}
