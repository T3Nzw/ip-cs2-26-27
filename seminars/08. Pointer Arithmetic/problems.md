## Задача 01

Да се определи поведението на всеки от следните кодови фрагменти:

01.
```cpp
#include <iostream>

int main() {
  int* arr = new int[5]{10, 20, 30, 40, 50};
  int* p = arr;

  for (int i = 0; i <= 5; ++i) {
    std::cout << *(p + i) << "\n";
  }

  delete arr;
  return 0;
}
```

02.
```cpp
#include <iostream>

int *mkArray(size_t const size, int init = 0) {
  int arr[size];

  for (size_t i = 0; i < size; ++i)
    arr[i] = init;

  return arr;
}

int main() {

  int *arr = mkArray(10);

  delete[] arr;

  return 0;
}
```

03.
```cpp
#include <iostream>

int **allocateMatrix(size_t rows, size_t cols) {
  int **matrix = new int[rows];
  for (size_t i = 0; i < rows; ++i)
    matrix[i] = new int{10};

  return matrix;
}

void deallocateMatrix(int **matrix, size_t rows) {
  for (size_t i = 0; i < rows; ++i)
    delete[] matrix[i];
  delete[] matrix;
}

void printMatrix(int const **matrix, size_t rows, size_t cols) {
  for (size_t i = 0; i < rows; ++i) {
    for (size_t j = 0; j < cols; ++j)
      std::cout << matrix[i][j] << ' ';
    std::cout << '\n';
  }
}

int main() {

  size_t rows, cols;
  std::cin >> rows >> cols;

  int **matrix = allocateMatrix(rows, cols);

  printMatrix(matrix, rows, cols);

  deallocateMatrix(matrix, rows);

  return 0;
}
```

## Задача 02

Нека са дадени следните дефиниции на `arr1` и `arr2`.

```cpp
int main() {

  constexpr size_t SIZE = 10;

  int *arr1[SIZE];
  int (*arr2)[SIZE];

  return 0;
}
```

На кои от следните функции можем да подадем `arr1` и на кои - `arr2`?

```cpp
void foo(int arr[][10]);

void baz(int **arr);

void bar(int *arr[]);

void qux(int (*arr)[5]);
```

## Задача 03

Да се напише функция `void split(char const *str, size_t n, char **dest, char delim)`,
която разделя низа `str` с дължина `n` на множество от низове,
които се записват в `dest`, спрямо разделителя `delim`.

```cpp
split("i$<3 $c++", 9, dest, '$');
// ~> dest = ["i", "<3 ", "c++"]
```

## Задача 04

Да се напише функция, която приема указатели към начало и край
на масив и обръща неговите елементи.

## Задача 05

Да се имплементира алгоритъма за двоично търсене чрез функция,
която приема указатели към началото и края на масив.

## Задача 06

Да се напише програма, която приема число `n` като вход от конзолата
и създава масив от цели числа с този размер. След това се въвеждат
неограничен брой двойки индекс и стойност - тази стойност се записва
на съответния индекс в масива. Въвеждането продължава, докато не се
въведе невалиден индекс. Това позволява в масива да се появят "дупки"
(позиции, на които няма записани стойности). Да се извеждат елементите
на този масив на конзолата, като при срещане на "дупка" да се изведе
символът `#`.
