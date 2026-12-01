#include <cstddef>
#include <iostream>
#include <stdexcept>

// a$$b
void split(char const *str, size_t n, char **dest, size_t cols, char delim) {

  size_t writeRow = 0, writeCol = 0;
  for (size_t i = 0; i < n; ++i) {
    if (str[i] == delim && writeCol != 0) {
      writeRow++;
      writeCol = 0;
    }
    else if (str[i] != delim) {
      dest[writeRow][writeCol] = str[i];
      writeCol++;
    }

    if (writeCol > cols) {
      throw std::runtime_error("string is too long");
    }

  }
}

void print(char **matrix, size_t rows, size_t cols) {
  for (size_t i = 0; i < rows; ++i) {
    for (size_t j = 0; j < cols && matrix[i][j]; ++j) {
      std::cout << matrix[i][j];
    }
    std::cout << '\n';
  }
}

int main() {

  size_t rows = 2, cols = 2;
  char **dest = new char*[rows];
  for (size_t i = 0; i < rows; ++i) {
    dest[i] = new char[cols]{}; // '\0'
  }

  // "ab"
  // "t" ~> t, \0
  char str[] = {'a', '$', '$', 't'};

  split(str, 4, dest, cols, '$');

  print(dest, rows, cols);

  // deallocate

  return 0;
}
