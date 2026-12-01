#include <cstddef>
#include <iostream>

void foo(int arr[][10]);

void baz(int **arr);

void bar(int *arr[]);

void qux(int (*arr)[5]);

// array-to-pointer decay
// void print(T arr[]);

int main() {

  constexpr size_t SIZE = 10;

  int *arr1[SIZE];
  int (*arr2)[SIZE];

  for (size_t i = 0; i < SIZE; ++i)
    arr1[i] = new int[10];

  int **matrix;

  foo(arr2);

  baz(arr1);

  bar(arr1);

  // qux(arr2);

  return 0;
}
