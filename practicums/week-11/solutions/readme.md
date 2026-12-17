# Седмица 11 - Holiday special

## Задача 1
```cpp
#include <iostream>
#include <cstring>

const size_t MAX_PRODUCT_SIZE = 512;
const size_t MAX_WISH_SIZE = 2048;

void addTo(char**& strs, const char* str, size_t size) {
    if (!str) return;

    char** temp = new char*[size + 1];
    
    for (size_t idx = 0; idx < size; ++idx) {
        temp[idx] = strs[idx];
        strs[idx] = nullptr;
    }


    size_t strSize = strlen(str) + 1;
    temp[size] = new char[strSize];
    for (size_t idx = 0; idx < strSize; ++idx)
        temp[size][idx] = str[idx];

    if (strs)
        delete[] strs;

    strs = temp;
}

void addTo(double*& nums, double num, size_t size) {
    double* temp = new double[size + 1];
    
    for (size_t idx = 0; idx < size; ++idx)
        temp[idx] = nums[idx];

    temp[size] = num;

    if (nums)
        delete[] nums;

    nums = temp;
}

size_t getDelimIdx(const char* str, char delim) {
    if (!str) throw std::logic_error("Passed string is nullptr");

    size_t idx = 0;
    while (*str && *str != delim) {
        ++str;
        ++idx;
    }

    if (*str != delim) throw std::logic_error("Delim not in string!");

    return idx;
}

void addProductAndPrice(
    const char* data, 
    char**& products,
    double*& prices, 
    size_t& size
) {
    const char DELIM = ':';
    char* currProductName = new char[getDelimIdx(data, DELIM) + 1];
    char* temp = currProductName;
    while (*data != DELIM) {
        *temp = *data;
        ++data;
        ++temp;
    }
    *temp = '\0';
    ++data;

    addTo(products, currProductName, size);
    addTo(prices, atof(data), size);
    ++size;

    delete[] currProductName;
}

void addWishProduct(char**& products, const char* product, size_t& size) {
    char** temp = new char*[size + 2];

    for (size_t idx = 0; idx < size; ++idx) {
        temp[idx] = products[idx];
        products[idx] = nullptr;
    }

    size_t strSize = strlen(product) + 1;
    temp[size] = new char[strSize];

    for (size_t idx = 0; idx < strSize; ++idx)
        temp[size][idx] = product[idx];

    temp[size + 1] = nullptr;

    delete[] products;
    products = temp;

    ++size;
}

void addWishList(char***& lists, char** wishList, size_t size) {
    char*** temp = new char**[size + 1];

    for (size_t idx = 0; idx < size; ++idx)
        temp[idx] = lists[idx];

    temp[size] = wishList;

    delete[] lists;
    lists = temp;
}

void addClientAndWish(
    const char* data,
    char**& clients,
    char***& lists,
    size_t& size
) {
    const char CLIENT_DELIM = '[';
    const char PRODUCT_DELIM = ',';
    const char END_DELIM = ']';

    size_t clientNameSize = getDelimIdx(data, CLIENT_DELIM);

    char* clientName = new char[clientNameSize + 1];

    for (size_t idx = 0; idx < clientNameSize; ++idx)
        clientName[idx] = data[idx];

    clientName[clientNameSize] = '\0';

    addTo(clients, clientName, size);
    delete[] clientName;

    data += clientNameSize + 1;

    char** wishList = nullptr;
    size_t wishSize = 0;

    while (*data != END_DELIM) {
        size_t productSize = 0;

        while (data[productSize] != PRODUCT_DELIM &&
               data[productSize] != END_DELIM)
            ++productSize;

        char* product = new char[productSize + 1];

        for (size_t idx = 0; idx < productSize; ++idx)
            product[idx] = data[idx];

        product[productSize] = '\0';

        addWishProduct(wishList, product, wishSize);

        delete[] product;

        data += productSize;

        if (*data == PRODUCT_DELIM)
            ++data;
    }

    addWishList(lists, wishList, size);

    ++size;
}

size_t getListSize(char** list) {
    size_t size = 0;

    while (*list) {
        ++list;
        ++size;
    }

    return size;
}

void readProducts(char**& products, double*& prices, size_t& size) {
    const char END_OF_FILE = '.';
    char currData[MAX_PRODUCT_SIZE];
    bool productsLeft = true;
    do {
        std::cin.get(currData[0]);

        if (currData[0] == END_OF_FILE) {
            productsLeft = false;
            std::cin.ignore(); // За да прескочим разделителя между двата файла
            continue;
        }

        std::cin.getline(currData + 1, MAX_PRODUCT_SIZE - 1, ';');

        addProductAndPrice(currData, products, prices, size);
    } while (productsLeft);
}

void readWishes(
    char**& clients,
    char***& lists,
    size_t& size
) {
    const char END_OF_FILE = '|';

    char currWish[MAX_WISH_SIZE];
    bool wishesLeft = true;

    do {
        std::cin.get(currWish[0]);

        if (currWish[0] == END_OF_FILE) {
            wishesLeft = false;
            continue;
        }

        std::cin.getline(
            currWish + 1,
            MAX_WISH_SIZE - 1,
            '\n'
        );

        addClientAndWish(currWish, clients, lists, size);

    } while (wishesLeft);
}

int getProductIdx(const char** products, size_t productsSize, const char* product) {
    for (size_t idx = 0; idx < productsSize; ++idx)
        if (strcmp(products[idx], product) == 0)
            return idx; 

    return -1; // Продукт не е намерен
}

double calculateOrderPrice(
    const char** products, const double* prices, size_t productsSize,
    const char** list
) {
    double orderPrice = 0;
    int productIdx;
    while (*list) {
        productIdx = getProductIdx(products, productsSize, *list);
        if (productIdx < 0)
            throw std::invalid_argument("Product not available!");
        
        orderPrice += prices[productIdx];
        ++list;
    }

    return orderPrice;
}

char* generateSorryMessage(const char* client) {
    const char* MESSAGE_TEMPLATE = "We are so sorry $! We couldn't fulfil your order!\n";
    size_t sorryMessageLength = strlen(MESSAGE_TEMPLATE) + strlen(client) - 1; // Заради '$'
    char* sorryMessage = new char[sorryMessageLength + 1];

    size_t idx = 0;
    while (*MESSAGE_TEMPLATE != '$') {
        sorryMessage[idx] = *MESSAGE_TEMPLATE;
        ++idx;
        ++MESSAGE_TEMPLATE;
    }
    ++MESSAGE_TEMPLATE; // Прескачаме '$'

    while (*client) {
        sorryMessage[idx] = *client;
        ++idx;
        ++client;
    }

    while (*MESSAGE_TEMPLATE) {
        sorryMessage[idx] = *MESSAGE_TEMPLATE;
        ++idx;
        ++MESSAGE_TEMPLATE;
    }

    sorryMessage[sorryMessageLength] = '\0';
    
    return sorryMessage;
}

char* generateJoinedString(const char* lhs, const char* rhs, char sep) {
    size_t resultLenght = strlen(lhs) + 1 + strlen(rhs);
    char* result = new char[resultLenght + 1];

    size_t idx = 0;
    while (*lhs) {
        result[idx] = *lhs;
        ++idx;
        ++lhs;
    }

    result[idx] = sep;
    ++idx;

    while (*rhs) {
        result[idx] = *rhs;
        ++idx;
        ++rhs;
    }
    result[resultLenght] = '\0';
    
    return result;
}

char digitToSymbol(unsigned short digit) {
    return '0' + digit;
}

size_t digitAmount(unsigned num) {
    size_t amount = 0;

    do {
        num /= 10;
        ++amount;
    } while (num);

    return amount;
}

void unsignedToString(unsigned num, char* str, size_t digitAmount) {
    for (size_t idx = 0; idx < digitAmount; ++idx) {
        str[digitAmount - 1 - idx] = digitToSymbol(num %10);
        num /= 10;
    }

    str[digitAmount] = '\0';
}

char* generateStringFromPrice(double price) {
    unsigned totalCents = (unsigned)(price * 100 + 0.5);

    unsigned wholePart = totalCents / 100;
    unsigned afterPoint = totalCents % 100;

    size_t digitsAmount = digitAmount(wholePart);

    char* wholePartStr = new char[digitsAmount + 1];
    unsignedToString(wholePart, wholePartStr, digitsAmount);

    char afterPointStr[3];
    unsignedToString(afterPoint, afterPointStr, 2);

    char* result = generateJoinedString(
        wholePartStr,
        afterPointStr,
        '.'
    );

    delete[] wholePartStr;

    return result;
}

char* generateFinalisedOrder(const char* client, double orderPrice) {
    char* orderPriceStr = generateStringFromPrice(orderPrice);
    char* joinedResult = generateJoinedString(client, orderPriceStr, ':');
    char* result = generateJoinedString(joinedResult, "", ';');

    delete[] orderPriceStr;
    delete[] joinedResult;

    return result;
}

void manageOrders(
    const char** products, const double* prices, size_t productsSize,
    const char** clients, const char*** lists, size_t clientsSize,
    char**& finalisedOrders, size_t& finalisedOrdersSize,
    char**& sorryMessages, size_t& sorryMessagesSize
) {
    for (size_t idx = 0; idx < clientsSize; ++idx) {
        double orderPrice;
        try {
            orderPrice = calculateOrderPrice(products, prices, productsSize, lists[idx]);
        } catch (const std::invalid_argument& e) {
            char* sorryMessage = generateSorryMessage(clients[idx]);
            addTo(sorryMessages, sorryMessage, sorryMessagesSize);
            ++sorryMessagesSize;
            delete[] sorryMessage; // generateSorryMessage Заделя памет!
            continue;
        }

        char* finalisedOrder = generateFinalisedOrder(clients[idx], orderPrice);
        addTo(finalisedOrders, finalisedOrder, finalisedOrdersSize);
        ++finalisedOrdersSize;
        delete[] finalisedOrder;
    }
}

char* generateFlattenWithEndChar(const char** strs, size_t strsAmount, char endChar) {
    size_t flattenLength = 1; // endChar
    for (size_t idx = 0; idx < strsAmount; ++idx) {
        flattenLength += strlen(strs[idx]);
    }

    char* flatten = new char[flattenLength + 1];
    size_t flattenIdx = 0;
    for (size_t idx = 0; idx < strsAmount; ++idx) {
        size_t strLenght = strlen(strs[idx]);
        for (size_t jdx = 0; jdx < strLenght; ++jdx) {
            flatten[flattenIdx] = strs[idx][jdx];
            ++flattenIdx;
        }
    }
    flatten[flattenLength - 1] = endChar;
    flatten[flattenLength] = '\0';

    return flatten;
}

void freeProducts(char** products, size_t productsSize) {
    if (!products) return;

    for (size_t idx = 0; idx < productsSize; ++idx)
            delete[] products[idx];

        delete[] products;
}

void freePrices(double* prices) {
    if (!prices) return;

    delete[] prices;
}

void freeClients(char** clients, size_t clientsSize) {
    if (!clients) return;

    for (size_t idx = 0; idx < clientsSize; ++idx)
        delete[] clients[idx];

    delete[] clients;
}

void freeLists(char*** lists, size_t listsSize) {
    if (!lists) return;

    for (size_t idx = 0; idx < listsSize; ++idx) {
            for (size_t j = 0; lists[idx][j] != nullptr; ++j)
                delete[] lists[idx][j];

            delete[] lists[idx];
        }

    delete[] lists;
}

void freeFinalisedOrders(char** finalisedOrders, size_t finalisedOrdersSize) {
    if (!finalisedOrders) return;

    for (size_t idx = 0; idx < finalisedOrdersSize; ++idx)
        delete[] finalisedOrders[idx];

    delete[] finalisedOrders;
}

void freeSorryMessages(char** sorryMessages, size_t sorryMessagesSize) {
    if (!sorryMessages) return;

    for (size_t idx = 0; idx < sorryMessagesSize; ++idx)
        delete[] sorryMessages[idx];

    delete[] sorryMessages;
}

void freeFinalisedOrdersString(char* finalisedOrdersString) {
    if (!finalisedOrdersString) return;

    delete[] finalisedOrdersString;
}

void freeSorryMessagesString(char* sorryMessagesString) {
    if (!sorryMessagesString) return;

    delete[] sorryMessagesString;
}

int main() {
    char** products = nullptr;
    double* prices = nullptr;
    size_t productsSize = 0;
    readProducts(products, prices, productsSize);

    char** clients = nullptr;
    char*** lists = nullptr;
    size_t clientsSize = 0;
    readWishes(clients, lists, clientsSize);

    char** finalisedOrders = nullptr;
    size_t finalisedOrdersSize = 0;
    char** sorryMessages = nullptr;
    size_t sorryMessagesSize = 0;

    manageOrders(
        (const char**) products, prices, productsSize, 
        (const char**) clients, (const char***) lists, clientsSize,
        finalisedOrders, finalisedOrdersSize,
        sorryMessages, sorryMessagesSize
    );

    char* finalisedOrdersString = generateFlattenWithEndChar(
        (const char**) finalisedOrders, finalisedOrdersSize, '.'
    );
    char* sorryMessagesString = generateFlattenWithEndChar(
        (const char**) sorryMessages, sorryMessagesSize, '|'
    );

    std::cout << finalisedOrdersString << std::endl;
    std::cout << sorryMessagesString << std::endl;
    
    freeProducts(products, productsSize);
    freePrices(prices);
    freeClients(clients, clientsSize);
    freeLists(lists, clientsSize);
    freeFinalisedOrders(finalisedOrders, finalisedOrdersSize);
    freeSorryMessages(sorryMessages, sorryMessagesSize);
    freeFinalisedOrdersString(finalisedOrdersString);
    freeSorryMessagesString(sorryMessagesString);

    return 0;
}
```