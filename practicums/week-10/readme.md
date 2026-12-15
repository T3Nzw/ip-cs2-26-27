# Седмица 10 - Низове

## 1. Структура и представяне в паметта
- Низовете (*Strings*) са `char[]` масиви от символи, с уловката, че винаги последният елемент е `'\0'`
- Хубаво е да си припомним, че този силвом беше стойността по подразбиране за типа `char`.

!["string"](./images/string.png "string")

- Както и при обикновенните масиви, така и при низовете, можем да работим и с масиви, и с указатели:
    - `const char str[] = "Hello, C++!"` - чрез едномерен масив от символи
    - `const char* str = "Hello, C++!"` - чрез указател към тип `char`
- Ако ползваме `char*` за низ, губим възможността да въвеждаме от клавитура директно, защото не можем да въвеждаме указатели по този начин.
```cpp
size_t length;
std::cin >> length;
std::cin.ignore(); // За да игнорираме ' ', '\t', '\n', '\v', '\f', '\r'
// Тези символи имат общо наименование: Whitespace characters

char* str = new char[length + 1];
for (size_t idx = 0; idx < length; ++idx) {
    // Защото `std::cin >>` "не приема" Whitespace characters
    std::cin.get(str[idx]); 
}

str[length] = '\0';

std::cout << str << std::endl;

delete[] str;
```
- Въвеждане на низ, който пазим като указател

```cpp
char str[11];
std::cin.getline(str, 6);

std::cout << strcat(str, str) << std::endl;
```
- `std::cin.getline(<низ>, <дължина> [,<символ>])` - Използва се за въвеждане на низове. Въвеждането приключва, ако се стигне до `<символ>` (по подразбиране е `'\n'`), или до подадената дължина без едно (, защото всеки низ трябва да завръшва с `'\0'`). Функцията сама поставя `'\0'` след въведените символи.

## 2. Библиотеката [`<cstring>`](https://en.cppreference.com/cpp/header/cstring)
Тази библиотека ни дава функции за работа с низове:
- [`strlen(const char* str)`](https://en.cppreference.com/cpp/string/byte/strlen) - Връща дължината на стринг (броят елементи до първия '\0').
- [`strcmp(const char* lhs, const char* rhs)`](https://en.cppreference.com/cpp/string/byte/strcmp) - Сравнява два низа лексикографски. Връща `0`, ако `lhs == rhs`. Връща положително число, ако `lhs > rhs`. Връща отрицателно число, ако `lhs < rhs`.
- [`strspn(const char* dest, const char* src)`](https://en.cppreference.com/cpp/string/byte/strspn) - Връща дължината на началната част на `dest`, съставена само от символи, които се съдържат в `src`.
- [`strcat(char* dest, const char* src)`](https://en.cppreference.com/cpp/string/byte/strcat) | [`strncat(char* dest, const char* src, std::size_t count)`](https://en.cppreference.com/cpp/string/byte/strncat) - Залепя елементите на втория низ към първия. Връща указател към първия низ, защото там се записват промените. Има и следната *safe* версия: [`strcat_s`](https://en.cppreference.com/c/string/byte/strcat).
- [`strcpy(char* dest, const char* src)`](https://en.cppreference.com/cpp/string/byte/strcpy) | [`strncpy(char* dest, const char* src, std::size_t count)`](https://en.cppreference.com/cpp/string/byte/strncpy) - Копира елементите на втория масив в първия. Функцията директно присвоява елементите на съответните индекси (включително `'\0'`)! Има и следната *safe* версия: [`strcpy_s`](https://en.cppreference.com/c/string/byte/strcpy).
- [`strstr(const char* haystack, const char* needle)`](https://en.cppreference.com/cpp/string/byte/strstr) - Връща указател към първия елемент на намерения подниз в низа. Ако не е намерен подниз, връща `nullptr`. Ако се подаде празен подниз, връща указател към първия елемент на низ.
- [`strchr(const char* str, int ch)`](https://en.cppreference.com/cpp/string/byte/strchr) - Връща указател към първото срещане на подадения символ в низа. Ако символът не се съдържа в низа, връща `nullptr`. ([Защо int, а не char?](https://stackoverflow.com/questions/2394011/why-does-strchr-take-an-int-for-the-char-to-be-found))
- [`atoi(const char* str)`](https://en.cppreference.com/cpp/string/byte/atoi) | [`atof(const char* str)`](https://en.cppreference.com/cpp/string/byte/atof) - Преобразува (цифрите на) низа до съответния числов тип.

# Задачи
## Задача 0 - Храна за размисъл
### 1. Нямаме гаранция за размер
```cpp
unsigned short age;
char name[10];
std::cin >> age;
std::cin >> name; 
std::cout << name << " is " << age << " years old!" << std::endl;
```

### 2. Имаме гаранция за размер, но...
```cpp
unsigned short age;
char name[10];
std::cin >> age;
std::cin.getline(name, 10);
std::cout << name << " is " << age << " years old!" << std::endl;
```

### 3. Можем и да взимаме нещо (и да го слагаме в нищо)
```cpp
unsigned short age;
char name[10];
std::cin >> age;
std::cin.get();
std::cin.getline(name, 10);
std::cout << name << " is " << age << " years old!" << std::endl;
```

### 4. Презаписване на низ
```cpp
char str[] = {'H', 'e', 'l', 'l', 'o', '!', '\0'};
strcpy(str, "Hey!");

for (size_t idx = 0; idx < 7; ++idx) {
    if (str[idx] == '\0') std::cout << "\\0";
    std::cout.put(str[idx]);
}

std::cout << std::endl << str << std::endl;
```

## Задача 1
Напишете **ваши имплементации** (без да използвате библиотеката `<cstring>`) на функциите `strlen`, `strcmp`, `strspn`, `strcat`, `strcpy`, `strstr`, `strchr`, `atoi`, `atof`.

## Задача 2
Напишете функции, които приемат низ и го преобразуват в съответния стил. Стиловете са: `Capital Case`, `lower case`, `UPPER CASE`, `camelCase`, `PascalCase`, `snake_case`, `SCREAMING_SNAKE_CASE`, `kebab-case`, `Train-Case`.

## Задача 3
Напишете функция, която приема низ и символ. Функцията трябва да премахва всички срещания на този символ в началото на низа.

Напишете аналогична функция, която премахва всички срещания на подадения символ от края на низа.

Напишете и функция, която премахва всички срещания на подадения символ както в началото, така и в края на низа.

Пример:

Вход: `---hello---C++!---`, символ: `-`

Премахване от началото: `hello---C++!---`

Премахване от края: `---hello---C++!`

Премахване от началото и края: `hello---C++!`

## Задача 4
Напишете функция, която приема информация за човек като низ, за който е изпълнен следния шаблон: `<фамилия> <име>|<ден>-<месец>-<година>/<адрес>+<любим цвят>`. Функцията да отпечатва на екрана информацията за човек, по следния начин
```
<име> <фамилия> has a birthday at <ден>.<месец>. 
He is becoming <години> and is expecting you at <адрес>.
All guests must come in <любим цвят>.
```

Забележка: Приемаме, че за пресмятането на годините използваме днешната дата.

Пример:

Вход: `Ivanov Georgi|01-01-2000/Konyavo village, Dimitar Stoyanov street #3+Royal purple`

Изход: 
```
Georgi Ivanov has a birthday at 01.01.
He is becoming 27 and is expecting you at Konyavo village, Dimitar Stoyanov street #3.
All guests must come in Royal purple.
``` 
(Днес сме 10.12.2026)

## Задача 5
Напишете функция, която получава *"изречение"* и връща указател към първия елемент на най-дългата дума от него.

"*Изречение*" е низ от "*думи*", разделени със сепаратор (обикновено символ ' ').

"*Дума*" е поредица от символи, която не съдържа "*сепаратора*" на "*изречението*".

"*Сепаратор*" е символ, който разделя думите в изречение.

Пример: 

Вход: `Today is __a_long_word__ the day!`

Изход: `__a_long_word__`

## Задача 6
Напишете функция, която получава изречение. Функцията да обръща реда на думите на изречението.

Пример:

Вход: `Today is the day!`

Изход: `day! the is Today`

## Задача 7
Напишете функция, която получава изречение и две негови думи. Функцията да разменя първото срещане на първата дума, с последното срещане на втория дума.

Пример: 

Вход:

Низ: `abc def abc ghi def`

Първи подниз: `abc`

Втори подниз: `def`

Изход: `def def abc ghi abc`

## Задача 8
Напишете функция, която приема два низа. Функцията да връща дали първият низ може да се построи, като се използват символите от втория низ.

Примери: 

Първи низ: `apple`, Втори низ: `peal`, Върнат резултат: `false`;

Първи низ: `peal`, Втори низ: `apple`, Върнат резултат: `true`;

## Задача 9
Напишете функция, която получава "*шаблон*" и низ съставени само от малки и големи латински букви. Функцията да връща дали низът отговаря на шаблона. Шаблонът може да съдържа и следните символи, които имат специално значение:

`*` - Може да се замени с произволен брой еднакви символи, равни на този преди нея.

`+` - Може да се замени с положителен брой еднакви символи, равни на този преди него.

`?` - Може да се замени с произвелен символ.

`#` - Може да се замени с произволен брой произволни символи.

Ако шаблон започва със с `*`, `+`, тогава за предходен символ приемаме празния такъв (игнорира се).

"*Шаблон*" е низ, който съдържа символи със специално значение.

Примери:

Шаблон: `a*b`, Низ: `aaab`, Върнат резултат: `true`;

Шаблон: `a+b`, Низ: `ab`, Върнат резултат: `false`;

Шаблон: `a?c`, Низ: `abc`, Върнат резултат: `true`;

Шаблон: `a#c`, Низ: `axyzc`, Върнат резултат: `true`;

Шаблон: `a#c`, Низ: `ac`, Върнат резултат: `true`.