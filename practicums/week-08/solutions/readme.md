# Седмица 8 - Примерни решения

## Задача 1
```cpp
void swapRows(int** matrix, size_t row1, size_t row2, size_t size) {
    if (row1 >= size)
        throw std::out_of_range("Невалиден индекс: row1");
    if (row2 >= size)
        throw std::out_of_range("Невалиден индекс: row2");

    int* temp = matrix[row1];
    matrix[row1] = matrix[row2];
    matrix[row2] = temp;
}
```

## Задача 2
```cpp
#include <iostream>

void swapRows(int** matrix, size_t row1, size_t row2, size_t size) {
    if (row1 >= size)
        throw std::out_of_range("Невалиден индекс: row1");
    if (row2 >= size)
        throw std::out_of_range("Невалиден индекс: row2");

    int* temp = matrix[row1];
    matrix[row1] = matrix[row2];
    matrix[row2] = temp;
}

void swapValues(size_t& lhs, size_t& rhs) {
    size_t temp = lhs;
    lhs = rhs;
    rhs = temp;
}

void sortByRowLength(int** matrix, size_t* rowSizes, size_t size) {
    for (size_t idx = 0; idx < size; ++idx) {
        for (size_t jdx = 0; jdx < size - 1; ++jdx) {
            if (rowSizes[jdx] > rowSizes[jdx + 1]) {
                swapRows(matrix, jdx, jdx + 1, size);
                swapValues(rowSizes[jdx], rowSizes[jdx + 1]);
            }
        }
    }
}

void printMatrix(const int* const* matrix, size_t* rowSizes, size_t size) {
    for (size_t row = 0; row < size; ++row) {
        for (size_t col = 0; col < rowSizes[row]; ++col)
            std::cout << matrix[row][col] << ' ';
        
        std::cout << std::endl;
    }
}

int main() {
    size_t n;
    std::cin >> n;
    size_t* sizes = new size_t[n];
    int** nums = new int*[n];

    for (size_t row = 0; row < n; ++row) {
        std::cin >> sizes[row];
        nums[row] = new int[sizes[row]];
        for (size_t col = 0; col < sizes[row]; ++col)
            std::cin >> nums[row][col];
    }

    sortByRowLength(nums, sizes, n);
    printMatrix(nums, sizes, n);


    for (size_t row = 0; row < n; ++row)
        delete[] nums[row];

    delete[] sizes;
    delete[] nums;

    return 0;
}
```

## Задача 3
```cpp
void insertArray(
    int*& target, size_t& targetSize, 
    int* values, size_t valuesSize, 
    size_t at
) {
    if (at > targetSize)
        throw std::out_of_range("Невалиден индекс: at");

    int* result = new int[targetSize + valuesSize];
    size_t idx;
    for (idx = 0; idx < at; ++idx)
        result[idx] = target[idx];

    for (size_t jdx = 0; jdx < valuesSize; ++jdx){
        result[idx] = values[jdx];
        ++idx;
    }

    for (size_t jdx = at; jdx < targetSize; ++jdx){
        result[idx] = target[jdx];
        ++idx;
    }

    delete[] target;
    target = result;
    targetSize += valuesSize;
}
```

## Задача 4
```cpp
#include <cassert>

void addRow(
    int**& matrix, size_t& rows, size_t cols,
    const int* rowValues, size_t rowSize,
    size_t atRow
) {
    assert(atRow <= rows);
    assert(rowSize == cols); // Задължително, само ако искаме матрицата да остане правоъгълна

    int** result = new int*[rows + 1];

    size_t row;
    for (row = 0; row < atRow; ++row) {
        result[row] = new int[cols];
        for(size_t col = 0; col < cols; ++col)
            result[row][col] = matrix[row][col];
    }

    result[row] = new int[rowSize];
    for (size_t col = 0; col < rowSize; ++col) 
        result[row][col] = rowValues[col];

    for (row += 1; row <= rows; ++row) {
        result[row] = new int[cols];
        for (size_t col = 0; col < cols; ++col)
            result[row][col] = matrix[row - 1][col];
    }

    for (size_t row = 0; row < rows; ++row)
        delete[] matrix[row];

    delete[] matrix;

    matrix = result;
    ++rows;
}

/*  Обичайно искаме размерът да се променя "сам". Тук обаче би
    довело до увеличаване на броя на колоните на всяка стъпка! */
void insert(int*& array, size_t size, int element, size_t at) {
    assert(at <= size);

    int* result = new int[size + 1];
    size_t idx;
    for (idx = 0; idx < at; ++idx)
        result[idx] = array[idx];

    result[idx] = element;
    
    for (idx += 1; idx <= size; ++idx)
        result[idx] = array[idx - 1];

    delete[] array;
    array = result;
}

void addCol(
    int**& matrix, size_t rows, size_t& cols,
    const int* colValues, size_t colSize,
    size_t atCol
) {
    assert(atCol <= cols);
    assert(colSize == rows); // Може да е "назъбена" по редове, но не и по колони

    for (size_t row = 0; row < rows; ++row)
        insert(matrix[row], cols, colValues[row], atCol);

    ++cols;
}
```

## Задача 5
```cpp
#include <cassert>

void removeRow(            /* Явно не трябват */
    int** matrix, size_t& rows, size_t cols, 
    size_t rowIdx
) {
    assert(rowIdx < rows);

    delete[] matrix[rowIdx];

    for (size_t row = rowIdx; row < rows - 1; ++row)
        matrix[row] = matrix[row + 1];

    --rows;
}

/*  Обичайно искаме размерът да се променя "сам". Тук обаче би
    довело до увеличаване на броя на колоните на всяка стъпка! */
void remove(int* arr, size_t size, size_t at) {
    assert(at < size);

    for (size_t idx = at; idx < size - 1; ++idx)
        arr[idx] = arr[idx + 1];
}

void removeCol(
    int** matrix, size_t rows, size_t& cols,
    size_t colIdx
) {
    assert(colIdx < cols);

    for (size_t row = 0; row < rows; ++row)
        remove(matrix[row], cols, colIdx);

    --cols;
}
```


## Задача 6
```cpp
#include <iostream>
#include <cassert>

size_t getSize() {
    size_t size;
    std::cin >> size;

    return size;
}

void fillArray(int* array, size_t size) {
    for (size_t idx = 0; idx < size; ++idx)
        std::cin >> array[idx];
}

bool contains(int* array, size_t size, int element) {
    for (size_t idx = 0; idx < size; ++idx)
        if (array[idx] == element)
            return true;

    return false;
}

/* Сигурни сме, че го има, защото contains вече е проверило */
size_t getIdx(int* array, size_t size, int element) {
    for (size_t idx = 1; idx < size; ++idx)
        if (array[idx] == element)
            return idx;

    return 0;
}

void remove(int* arr, size_t& size, size_t at) {
    assert(at < size);

    for (size_t idx = at; idx < size - 1; ++idx)
        arr[idx] = arr[idx + 1];

    --size;
}

void copy(int* from, size_t fromSize, int* to, size_t toSize) {
    assert(fromSize == toSize);

    for (size_t idx = 0; idx < fromSize; ++idx)
        to[idx] = from[idx];
}

void minus(int* lhs, size_t& lhsSize, int* rhs, size_t rhsSize) {
    if (lhsSize == 0) return;

    for (size_t idx = 0; idx < rhsSize; ++idx)
        if (contains(lhs, lhsSize, rhs[idx]))
            remove(lhs, lhsSize, getIdx(lhs, lhsSize, rhs[idx]));
}

void printArray(int* array, size_t size) {
    std::cout << "[ ";
    for (size_t idx = 0; idx < size; ++idx)
        std::cout << array[idx] << ' ';

    std::cout << ']' << std::endl;
}

int main(){
    size_t arrayOneSize = getSize(), arrayTwoSize = getSize();
    int* arrayOne = new int[arrayOneSize];
    int* arrayTwo = new int[arrayTwoSize];
    fillArray(arrayOne, arrayOneSize);
    fillArray(arrayTwo, arrayTwoSize);

    size_t arrayOneCopySize = arrayOneSize;
    int* arrayOneCopy = new int[arrayOneCopySize];
    copy(arrayOne, arrayOneSize, arrayOneCopy, arrayOneCopySize);
    
    minus(arrayOne, arrayOneSize, arrayTwo, arrayTwoSize);
    minus(arrayTwo, arrayTwoSize, arrayOneCopy, arrayOneCopySize);

    printArray(arrayOne, arrayOneSize);
    printArray(arrayTwo, arrayTwoSize);

    delete[] arrayOne;
    delete[] arrayOneCopy;
    delete[] arrayTwo;

    return 0;
}
```
- Алтернативно решение:
```cpp
#include <iostream>
#include <cassert>

size_t getSize() {
    size_t size;
    std::cin >> size;

    return size;
}

void fillArray(int* array, size_t size) {
    for (size_t idx = 0; idx < size; ++idx)
        std::cin >> array[idx];
}

int getIdx(int* array, size_t size, int element) {
    for (size_t idx = 0; idx < size; ++idx)
        if (array[idx] == element)
            return idx;

    return -1;
}

void remove(int* arr, size_t& size, size_t at) {
    assert(at < size);

    for (size_t idx = at; idx < size - 1; ++idx)
        arr[idx] = arr[idx + 1];

    --size;
}

void symmetricDifference(int* lhs, size_t& lhsSize, int* rhs, size_t& rhsSize) {
    /* Винаги очакваме левия масив да е по-дълъг от десния */
    int idxToRemove;
    size_t idx = 0;
    while (idx < lhsSize) {
        idxToRemove = getIdx(rhs, rhsSize, lhs[idx]);

        if (idxToRemove >= 0) {
            remove(lhs, lhsSize, idx);
            remove(rhs, rhsSize, idxToRemove);
            continue;
        }

        ++idx;
    }
}

void printArray(int* array, size_t size) {
    std::cout << "[ ";
    for (size_t idx = 0; idx < size; ++idx)
        std::cout << array[idx] << ' ';

    std::cout << ']' << std::endl;
}

int main(){
    size_t arrayOneSize = getSize(), arrayTwoSize = getSize();
    int* arrayOne = new int[arrayOneSize];
    int* arrayTwo = new int[arrayTwoSize];
    fillArray(arrayOne, arrayOneSize);
    fillArray(arrayTwo, arrayTwoSize);
    
    if (arrayOneSize > arrayTwoSize)
        symmetricDifference(arrayOne, arrayOneSize, arrayTwo, arrayTwoSize);
    else
        symmetricDifference(arrayTwo, arrayTwoSize, arrayOne, arrayOneSize);

    printArray(arrayOne, arrayOneSize);
    printArray(arrayTwo, arrayTwoSize);

    delete[] arrayOne;
    delete[] arrayTwo;

    return 0;
}
```

## Задача 7
```cpp
void harshSort(int*& array, size_t& size, char filter) {
    if (filter != 'u' && filter != 'd')
        throw std::logic_error("Подаденият филтър не се поддържа!");

    if (size == 0) return;

    size_t removed = 0;
    for (size_t idx = 1; idx < size; ++idx) {
        if (filter == 'u' && array[idx - 1 - removed] > array[idx]){
            ++removed;
            continue;
        }

        if (filter == 'd' && array[idx - 1 - removed] < array[idx]) {
            ++removed;
            continue;
        }
        
        array[idx - removed] = array[idx];
    }
    
    size -= removed;
}
```

## Задача 8
```cpp
#include <iostream>

size_t getSize() {
    size_t size;
    std::cin >> size;

    return size;
}

void fillSizes(size_t* sizes, size_t sizesSize) {
    for (size_t idx = 0; idx < sizesSize; ++idx)
        sizes[idx] = getSize();
}

void fillWord(char* word, size_t wordSize) {
    for (size_t idx = 0; idx < wordSize; ++idx)
        std::cin >> word[idx];
}

void swapRows(char** matrix, size_t* rowSizes, size_t row1, size_t row2, size_t size) {
    if (row1 >= size)
        throw std::out_of_range("Невалиден индекс: row1");
    if (row2 >= size)
        throw std::out_of_range("Невалиден индекс: row2");

    char* temp = matrix[row1];
    matrix[row1] = matrix[row2];
    matrix[row2] = temp;

    size_t tempSize = rowSizes[row1];
    rowSizes[row1] = rowSizes[row2];
    rowSizes[row2] = tempSize;
}

bool greaterThan(char* lhs, size_t lhsSize, char* rhs, size_t rhsSize) {
    size_t idx = 0;
    while (idx < lhsSize && idx < rhsSize) {
        if (lhs[idx] > rhs[idx]) return true;
        if (lhs[idx] < rhs[idx]) return false;

        ++idx;
    }

    if (rhsSize == idx && lhsSize > idx) return true;

    return false;
}

void lexicographicSort(char** words, size_t* wordSizes, size_t wordsAmount) {
    for (size_t idx = 0; idx < wordsAmount; ++idx)
        for (size_t jdx = 0; jdx < wordsAmount - 1; ++jdx)
            if (greaterThan(words[jdx], wordSizes[jdx], words[jdx + 1], wordSizes[jdx + 1]))
                swapRows(words, wordSizes, jdx, jdx + 1, wordsAmount);
}

void printWord(char* word, size_t wordSize) {
    for (size_t idx = 0; idx < wordSize; ++idx)
        std::cout << word[idx];
}

void printWords(char** words, size_t* wordSizes, size_t wordsAmount) {

    for (size_t idx = 0; idx < wordsAmount; ++idx) {
        std::cout << idx + 1 << ". ";

        printWord(words[idx], wordSizes[idx]);
        std::cout << std::endl;
    }
}

int main(){
    size_t wordsAmount = getSize();
    size_t* wordSizes = new size_t[wordsAmount];
    fillSizes(wordSizes, wordsAmount);

    char** words = new char*[wordsAmount];
    for (size_t idx = 0; idx < wordsAmount; ++idx) {
        words[idx] = new char[wordSizes[idx]];
        fillWord(words[idx], wordSizes[idx]);
    }

    lexicographicSort(words, wordSizes, wordsAmount);

    printWords(words, wordSizes, wordsAmount);

    for (size_t idx = 0; idx < wordsAmount; ++idx)
        delete[] words[idx];
    
    delete[] words;
    delete[] wordSizes;

    return 0;
}
```

## Задача 9
```cpp
#include <iostream>

size_t getSize() {
    size_t size;
    std::cin >> size;

    return size;
}

void fillArray(int* array, size_t size) {
    for (size_t idx = 0; idx < size; ++idx)
        std::cin >> array[idx];
}

bool contains(int* array, size_t size, int element) {
    for (size_t idx = 0; idx < size; ++idx)
        if (array[idx] == element)
            return true;

    return false;
}

void push(int*& array, size_t& size, int element) {
    int* result = new int[size + 1];
    size_t idx;
    for (idx = 0; idx < size; ++idx)
        result[idx] = array[idx];

    result[idx] = element;

    delete[] array;
    array = result;
    ++size;
}

void fillSet(
    int* array, size_t arraySize, 
    int*& set, size_t& setSize
) {
    for (size_t idx = 0; idx < arraySize; ++idx)
        if (!contains(set, setSize, array[idx]))
            push(set, setSize, array[idx]);
}

void swap(int& lhs, int& rhs) {
    int temp = lhs;
    lhs = rhs;
    rhs = temp;
}

void sort(int* array, size_t size) {
    for (size_t idx = 0; idx < size; ++idx)
        for (size_t jdx = 0; jdx < size - 1; ++jdx)
            if (array[jdx] > array[jdx + 1])
                swap(array[jdx], array[jdx + 1]);
}

bool equal(int* lhs, size_t lhsSize, int* rhs, size_t rhsSize) {
    if (lhsSize != rhsSize) return false;

    for (size_t idx = 0; idx < lhsSize; ++idx)
        if (lhs[idx] != rhs[idx])
            return false;

    return true;
}

int main(){
    size_t arrayASize = getSize(), arrayBSize = getSize();
    int* arrayA = new int[arrayASize];
    int* arrayB = new int[arrayBSize];
    fillArray(arrayA, arrayASize);
    fillArray(arrayB, arrayBSize);

    size_t setASize = 0, setBSize = 0;
    int* setA = nullptr;
    int* setB = nullptr;
    fillSet(arrayA, arrayASize, setA, setASize);
    fillSet(arrayB, arrayBSize, setB, setBSize);

    sort(setA, setASize);
    sort(setB, setBSize);

    std::cout << std::boolalpha << equal(setA, setASize, setB, setBSize) << std::endl;
    
    delete[] arrayA;
    delete[] setA;
    delete[] arrayB;
    delete[] setB;

    return 0;
}
```