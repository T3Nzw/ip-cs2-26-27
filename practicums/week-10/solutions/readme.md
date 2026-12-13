# Седмица 10 - Примерни решения

## Задача 1
```cpp
size_t mstrlen(const char* str) {
    if (str == nullptr) return 0;

    size_t size = 0;

    while (*str) {
        ++str;
        ++size;
    }

    return size;
}

int mstrcmp(const char* lhs, const char* rhs) {
    if (lhs == nullptr && rhs == nullptr) return 0;
    if (lhs == nullptr) return -(unsigned char) *rhs;
    if (rhs == nullptr) return (unsigned char) *lhs;

    while (*lhs && *rhs) {
        if (*lhs != *rhs)
            return (unsigned char) *lhs - (unsigned char) *rhs;

        ++lhs;
        ++rhs;
    }

    return (unsigned char) *lhs - (unsigned char) *rhs;
}

size_t mstrspn(const char* dest, const char* src) {
    if (!dest || !src) return 0;

    size_t count = 0;

    while (*dest) {
        const char* temp = src;
        bool found = false;

        while (*temp) {
            if (*dest == *temp) {
                found = true;
                break;
            }
            ++temp;
        }

        if (!found)
            break;

        ++count;
        ++dest;
    }

    return count;
}

char* mstrcat(char* dest, const char* src) {
    if (dest == nullptr) return nullptr;
    if (src == nullptr) return dest;

    // Потребителя ни гарантира, че в dest има достатъчно памет
    char* temp = dest;
    while (*temp)
        ++temp;

    while (*src) {
        *temp = *src;
        
        ++temp;
        ++src;
    }

    *temp = '\0';

    return dest;
}

char* mstrcpy(char* dest, const char* src) {
    if (dest == nullptr) return nullptr;
    if (src == nullptr) {
        // Ако го направим nullptr много лесно може да получим memory leak
        dest[0] = '\0';
        return nullptr;
    }

    // Потребителя ни гарантира, че в dest има достатъчно памет
    char* temp = dest;
    while (*src) {
        *temp = *src;
        
        ++temp;
        ++src;
    }
    *temp = '\0';

    return dest;
}

char* mstrstr(char* haystack, const char* needle) {
    if (!haystack || !needle)
        return nullptr;

    if (!*needle)
        return haystack;

    while (*haystack) {
        const char* h = haystack;
        const char* n = needle;

        while (*h && *n && *h == *n) {
            ++h;
            ++n;
        }

        if (!*n)
            return haystack;

        ++haystack;
    }

    return nullptr;
}

char* mstrchr(char* str, char ch) {
    if (str == nullptr) return nullptr;

    while (*str) {
        if (*str == ch)
            return str;

        ++str;
    }

    if (ch == '\0') 
        return str;

    return nullptr;
}

int matoi(const char* str) {
    if (str == nullptr) throw std::invalid_argument("nullptr is not a number!");
    bool negative = str[0] == '-';

    if (negative) ++str;
    if (!*str) throw std::invalid_argument("'-' is not a number!");

    int result = 0;
    while (*str >= '0' && *str <= '9') {
        result =result * 10 + *str - '0';
        ++str;
    }

    if (result == 0) return 0;

    return negative ? -result : result;
}

double matof(const char* str) {
    if (str == nullptr) throw std::invalid_argument("nullptr is not a number!");
    bool negative = str[0] == '-';

    if (negative) ++str;
    if (!*str) throw std::invalid_argument("'-' is not a number!");

    double beforeDot = 0;
    while (*str >= '0' && *str <= '9') {
        beforeDot = beforeDot * 10 + *str - '0';
        ++str;
    }

    double afterDot = 0;
    if (*str == '.' && mstrlen(str) > 1) {
        ++str;
        unsigned div = 1;
        while (*str >= '0' && *str <= '9') {
            afterDot = afterDot * 10 + *str - '0';
            div *= 10;
            ++str;
        }
        afterDot /= div;
    }

    double result = beforeDot + afterDot;
    
    if (result == 0) return 0;

    return negative ? -result : result;
}
``` 

## Задача 2
```cpp
void capitalise(char& symbol) {
    if (symbol >= 'a' && symbol <= 'z') {
        symbol -= 'a';
        symbol += 'A';
    }
}

void lower(char& symbol) {
    if (symbol >= 'A' && symbol <= 'Z') {
        symbol -= 'A';
        symbol += 'a';
    }
}

void setSeparator(char* str, const char* newSep, char oldSep = ' ') {
    if (!str) return;
    
    char* temp = str;
    while (*str) {
        if (*temp == oldSep) {
            if (newSep) 
                *str = *newSep;
            else
                ++temp;
        }

        
        *str = *temp;
        if (*str == '\0') break;

        ++str;
        ++temp;
    }

    *str = '\0';
}

void capitalCase(char* str) {
    if (!str) return;
    if (strlen(str) == 0) return;

    capitalise(*str);
    char* next = str + 1;
    while (*next) {
        if (*str == ' ') {
            capitalise(*next);
        } else {
            lower(*next);
        }

        ++next;
        ++str;
    }
}

void lowerCase(char* str) {
    if (!str) return;

    while (*str) {
        lower(*str);
        ++str;
    }
}

void upperCase(char* str) {
    if (!str) return;

    while (*str) {
        capitalise(*str);
        ++str;
    }
}

void camelCase(char* str) {
    capitalCase(str);
    lower(*str);
    setSeparator(str, nullptr);
}

void pascalCase(char* str) {
    capitalCase(str);
    setSeparator(str, nullptr);
}

void snakeCase(char* str) {
    const char snakeCaseSep = '_';
    lowerCase(str);
    setSeparator(str, &snakeCaseSep);
}

void screamingSnakeCase(char* str) {
    const char screamingSnakeCaseSep = '_';
    upperCase(str);
    setSeparator(str, &screamingSnakeCaseSep);
}

void kebabCase(char* str) {
    const char kebabCaseSep = '-';
    lowerCase(str);
    setSeparator(str, &kebabCaseSep);
}

void trainCase(char* str) {
    const char trainCaseSep = '-';
    capitalCase(str);
    setSeparator(str, &trainCaseSep);
}
```

## Задача 3
```cpp
#include <iostream>
#include <cstring>

void ltrim(char* str, char symbol) {
    size_t start = 0;
    while (*str == symbol) {
        ++start;
        ++str;
    }

    while (*str) {
        *(str - start) = *str;
        ++str;
    }

    *(str - start) = '\0';
}

void swap(char& lhs, char& rhs) {
    char temp = lhs;
    lhs = rhs;
    rhs = temp;
}

void reverse(char* str) {
    size_t length = strlen(str);
    for (size_t idx = 0; idx < length / 2; ++idx)
        swap(str[idx], str[length - 1 - idx]);
}

void rtrim(char* str, char symbol) {
    reverse(str);
    ltrim(str, symbol);
    reverse(str);
}

void trim(char* str, char symbol) {
    ltrim(str, symbol);
    rtrim(str, symbol);
}

int main() {
    /* Тестване */
    char l[] = "---+-ltrim";
    char r[] = "rtrim-+---";
    char t[] = "---+-trim-+---";
    ltrim(l, '-');
    rtrim(r, '-');
    trim(t, '-');

    std::cout << l << std::endl;
    std::cout << r << std::endl;
    std::cout << t << std::endl;

    return 0;
}
```

## Задача 4
```cpp
size_t strlenTo(const char* str, char del = '\0') {
    if (!str) return 0;

    size_t size = 0;

    while (*str && *str != del) {
        ++size;
        ++str;
    }

    return size;
}

void assignStr(const char*& data, char* str, char del = '\0') {
    if (!data) return;

    while (*data && *data != del) {
        *str = *data;

        ++str;
        ++data;
    }

    *str = '\0';
    if (*data)
        ++data; // За да прескочим разделителя
}

void jumpTo(const char*& data, char del = '\0') {
    if (!data) return;

    while (*data && *data != del) ++data;

    if (*data) ++data; // За да прескочим разделителя
}

const int CURR_YEAR = 2026;
const int CURR_MONTH = 12;
const int CURR_DAY = 10;
void printInvitation(const char* data) {
    char* surname = new char[strlenTo(data, ' ') + 1];
    assignStr(data, surname, ' ');

    char* name = new char[strlenTo(data, '|') + 1];
    assignStr(data, name, '|');

    char day[3]; // Две цифри и една \0
    assignStr(data, day, '-');
    char month[3]; // Две цифри и една \0
    assignStr(data, month, '-');
    int year = atoi(data);
    jumpTo(data, '/');
    int age = CURR_YEAR - year;
    if (atoi(month) == CURR_MONTH && atoi(day) < CURR_DAY) ++age;
    if (atoi(month) < CURR_MONTH) ++age;

    char* address = new char[strlenTo(data, '+') + 1];
    assignStr(data, address, '+');
    char* colour = new char[strlenTo(data) + 1];
    assignStr(data, colour);

    std::cout << name << ' ' << surname << " has a birthday at " << day << '.' << month << '.' << std::endl; 
    std::cout << "He is becoming " << age << " and is expecting you at " << address << '.' << std::endl;
    std::cout << "All guests must come in " << colour << '.' << std::endl;

    delete[] name;
    delete[] surname;
    delete[] address;
    delete[] colour;
}
```

## Задача 5
```cpp
size_t getWordLenght(const char* str) {
    if (!str) return 0;

    size_t lenght = 0;
    while (*str && *str != ' ') {
        ++lenght;
        ++str;
    }

    return lenght;
}

const char* jumpTo(const char* data, char del = '\0') {
    if (!data) return nullptr;

    while (*data && *data != del) ++data;

    if (*data) ++data;
    else return nullptr;

    return data;
}

const char* getLongestWords(const char* str) {
    const char* longestWord = str;
    size_t longestLen = getWordLenght(longestWord);
    const char* currWord = jumpTo(str, ' ');
    size_t currLen;

    while (currWord) {
        currLen = getWordLenght(currWord);
        if (longestLen < currLen) {
            longestWord = currWord;
            longestLen = currLen;
        }

        currWord = jumpTo(currWord, ' ');
    }

    return longestWord;
}

int main() {
    /* 
    Като получим указател към първия елемнт и знаем, ча дума се определя 
    от интервалите извиличането на самата дума не е трудна задача.
    */
    std::cout << getLongestWords("Today is __a_long_word__ the day!") << std::endl;

    return 0;
}
```

## Задача 6
```cpp
size_t getWordAmount(const char* str) {
    if (!str || !strlen(str)) return 0;

    size_t amount = 1;

    while (*str) {
        if (*str == ' ') 
            ++amount;

        ++str;
    }
    
    return amount;
}

size_t strlenTo(const char* str, char del = '\0') {
    if (!str) return 0;

    size_t size = 0;

    while (*str && *str != del) {
        ++size;
        ++str;
    }

    return size;
}

void assignStr(const char*& data, char* str, char del = '\0') {
    if (!data) return;

    while (*data && *data != del) {
        *str = *data;

        ++str;
        ++data;
    }

    *str = '\0';
    if (*data)
        ++data;
}

void swap(char*& lhs, char*& rhs) {
    char* temp = lhs;
    lhs = rhs;
    rhs = temp;
}

void reverseArray(char** words, size_t wordsAmount) {
    for (size_t idx = 0; idx < wordsAmount / 2; ++idx)
        swap(words[idx], words[wordsAmount - 1 - idx]);
}

void flipSentance(char* str) {
    size_t wordsAmount = getWordAmount(str);
    char** words = new char*[wordsAmount];

    const char* temp = str;
    for (size_t idx = 0; idx < wordsAmount; ++idx) {
        words[idx] = new char[strlenTo(temp, ' ') + 1];
        assignStr(temp, words[idx], ' ');
    }

    reverseArray(words, wordsAmount);

    size_t currWordLen;
    for (size_t idx = 0; idx < wordsAmount; ++idx) {
        currWordLen = strlen(words[idx]);
        for (size_t lettIdx = 0; lettIdx < currWordLen; ++lettIdx) {
            *str = words[idx][lettIdx];
            ++str;
        }

        if (idx + 1 < wordsAmount) {
            *str = ' ';
            ++str;
        }

        delete[] words[idx];
    }
    *str = '\0';

    delete[] words;
}
```

## Задача 7
```cpp
#include <cstring>

size_t getWordAmount(const char* str) {
    if (!str || !strlen(str)) return 0;

    size_t amount = 1;

    while (*str) {
        if (*str == ' ') 
            ++amount;

        ++str;
    }
    
    return amount;
}

size_t strlenTo(const char* str, char del = '\0') {
    if (!str) return 0;

    size_t size = 0;

    while (*str && *str != del) {
        ++size;
        ++str;
    }

    return size;
}

void assignStr(const char*& data, char* str, char del = '\0') {
    if (!data) return;

    while (*data && *data != del) {
        *str = *data;

        ++str;
        ++data;
    }

    *str = '\0';
    if (*data)
        ++data;
}

void swap(char*& lhs, char*& rhs) {
    char* temp = lhs;
    lhs = rhs;
    rhs = temp;
}

void reverseArray(char** words, size_t wordsAmount) {
    for (size_t idx = 0; idx < wordsAmount / 2; ++idx)
        swap(words[idx], words[wordsAmount - 1 - idx]);
}

size_t getIdx(char** words, size_t wordsAmount, const char* word) {
    for (size_t idx = 0; idx < wordsAmount; ++idx)
        if (strcmp(words[idx], word) == 0)
            return idx;

    throw std::invalid_argument("word not in words!");
}

void swapFirstAndLast(char* str, const char* first, const char* second) {
    size_t wordsAmount = getWordAmount(str);
    char** words = new char*[wordsAmount];

    const char* temp = str;
    for (size_t idx = 0; idx < wordsAmount; ++idx) {
        words[idx] = new char[strlenTo(temp, ' ') + 1];
        assignStr(temp, words[idx], ' ');
    }

    size_t firstIdx = getIdx(words, wordsAmount, first);
    reverseArray(words, wordsAmount);

    // Защото го взимаме отзад напред
    size_t secondIdx = wordsAmount - 1 - getIdx(words, wordsAmount, second);
    reverseArray(words, wordsAmount);
    
    swap(words[firstIdx], words[secondIdx]);

    size_t currWordLen;
    for (size_t idx = 0; idx < wordsAmount; ++idx) {
        currWordLen = strlen(words[idx]);
        for (size_t lettIdx = 0; lettIdx < currWordLen; ++lettIdx) {
            *str = words[idx][lettIdx];
            ++str;
        }

        if (idx + 1 < wordsAmount) {
            *str = ' ';
            ++str;
        }

        delete[] words[idx];
    }
    *str = '\0';

    delete[] words;
}
```

## Задача 8
```cpp
#include <cstring>

void removeSymbol(char* str, char* symbol) {
    if (!symbol) return;

    bool found = false;
    char* temp = str;
    while (*str) {
        if (*str == *symbol)
            found = true;
        
        if (found)
            *str = *(str + 1);
        else
            *str = *str;
        
        ++str;
    }

    if (found)
        str[strlen(temp) - 1] = '\0';
}

bool canConstruct(const char* dest, const char* src) {
    char* copy = new char[strlen(dest) + 1];
    strcpy(copy, dest);

    while (*src) {
        removeSymbol(copy, strchr(copy, *src));

        ++src;
    }

    bool success = strlen(copy) == 0;

    delete[] copy;

    return success;
}
```