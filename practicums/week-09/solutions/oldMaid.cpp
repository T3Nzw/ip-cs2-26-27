#include <iostream>

/* THE PLAN: */
// Players amount: 2-8
    // getValidPlayerAmount() -> playerAmount

// Prepare cards
    // fillDeck(deck)
    // shuffle(deck) 

// Dealing the cards
    // deal(players)

// Remove pairs
    // removePairs(hand)
    // removePair(hand, cardIdx, cardIdx)
    // isPair(cardIdx, cardIdx) -> bool 
        // Проверка дали боя и стойност са равни

// Ranglist
    // fillRanglist(ranglist, ranglistSize, players, playersSize, playerIdx, positon)

// Play
    // rang = 0;
    // player takes from "another player"
        // getNextPlayerIdx(playerIdx) -> nextHandIdx
        // getTakenCardIdx(playerIdx) -> takenCardIdx
        // takeCard(hand, hand, takenCardIdx)
        // Remove pair
            // removePair(hand, cardIdx, takenCardIdx)
        // Is player Done.
            // isHandEmpty(hand);
                // Update Ranglist
                    // fillRanglist(ranglist, ranglistSize, players, playersSize, currPlayer, ++rang);

        // "another player" next player
            // switchCurrPlayer(currHandIdx, nextHandIdx);

// Show Ranglist
    // printRanglist(ranglist, ranglistSize);

size_t getValidPlayerAmount() {
    // Прочита броя от клавиатурата.
    // Въвежда докато не е между 2 и 8.
    // Връща броя играчи.
}

const size_t SUITS_AMOUNT = 4;
const size_t VALUES_AMOUNT = 13;
const char SUITS[SUITS_AMOUNT] = {'C', 'D', 'H', 'S'};
const char VALUES[VALUES_AMOUNT] = {'A', '2', '3', '4', '5', '6', '7', '8', '9', 'X', 'J', 'Q', 'K'};
const size_t CARDS_AMOUNT = 51;
const size_t CARD_INFO_AMOUNT = 2; // боя и стойност
void fillDeck(char deck[CARDS_AMOUNT][CARD_INFO_AMOUNT]) {
    // Създаваме променлива за индекс на deck
    // Обхождаме SUITS
        // Обхождаме VALUES
            // Добавяме карта: deck[idx][0] = SUITS[i] и deck[idx][1] = VALUES[j],
            // ако SUITS[i] != "H" и VALUES[j] != "Q"
}

void shuffle(char deck[CARDS_AMOUNT][CARD_INFO_AMOUNT]) {}

void addCard(const char card[CARD_INFO_AMOUNT], char**& hand, size_t& handSize) {
    // Добавя подадената карта на края на ръката.
    // Обновява handSize.
}

void removeCard(char**& hand, size_t& handSize, size_t cardIdx) {
    // Премахва карта на подадения индекс.
    // Обновява handSize.
}

void deal(
    char*** players, size_t playersSize, 
    size_t*& handSizes,
    const char deck[CARDS_AMOUNT][CARD_INFO_AMOUNT]
) {
    // Ще обхождаме deck с deckIdx  
    // Обхождаме players
        // Ако deckIdx е валиден. Ако не е прекратяваме цикъла!
        // извикваме addCard(deck[deckIdx], player[j], handSizes[j])
        // Обновяваме deckIdx
}

void removePairs(char**& hand, size_t& handSize) {
    // Обхожда hand до handSize - 1
        // Обхожда hand от i + 1 до handSize - 1
        // вика removePair(hand, i, j) ако isPair(i, j).
}

void removePair(char**& hand, size_t fCardIdx, size_t sCardIdx, size_t& handSize) {
    // Извиква removeCard(hand, handSize, fCardIdx);
    // Ако fCardIdx < sCardIdx, nамалява sCardIdx с 1.
    // Извиква removeCard(hand, handSize, sCardIdx);
}

bool sameColour(char lhsSuit, char rhsSuit) {
    // Проверява дали двете подадени стойности са едновременно червени или черни
}

bool isPair(const char** hand, size_t fCardIdx, size_t sCardIdx) {
    // Връща истина ако sameColour(hand[fCardIdx][0], hand[sCardIdx][0]) и hand[fCardIdx][1] == hand[sCardIdx][1]
}

void setRanglistPosition(unsigned* ranglist, size_t position, size_t playerIdx) {
    // На подадената позиция, поставя индекса на играча
}

bool isHandEmpty(size_t handIdx, size_t* handSizes) {
    // Връща дали handSizes[handIdx] == 0
}

size_t getNextPlayerIdx(size_t playerIdx, size_t playersSize, size_t* handSizes) {
    // Отпечатва на екрана "Player <playerIdx> picks a player: "
    // Въвежда играч по индекс
    // Докато playerSize >= избрания индекс или isHandEmpty(избрания индекс, handSizes)
}

size_t getTakenCardIdx(size_t playerIdx, size_t nextPlayerIdx, size_t nextPlayerHandSize) {
    // Отпечатва на екрана "Player <playerIdx> picks a card from <nextPlayerIdx>: "
    // Въвежда карта по индекс
    // Докато nextPlayerHandSize >= избрания индекс
}

void takeCard(
    char**& playerHand, size_t& playerHandSize,
    char**& otherPlayerHand, size_t& otherPlayerHandSize,
    size_t takenCardIdx
) {
    // Извиква addCard(otherPlayerHand[takenCardIdx], playerHand, playerHandSize);
    // Извиква removeCard(otherPlayerHand, otherPlayerHandSize, takenCardIdx);
}

void switchCurrPlayer(size_t& currPlayerIdx, size_t& nextPlayerIdx) {
    // Задава текущия играч да бъде nextPlayerIdx
}

void switchToNextValid(size_t& currPlayerIdx, size_t* handSizes, size_t playersSize) {
    // Докато isHandEmpty(currPlayerIdx, handSizes)
        // Увеличава currPlayerIdx с едно 
        // Ако currPlayerIdx >= playerSize, то задава currPlayerIdx = 0
}

void play(
    char*** players, 
    size_t playersSize, 
    size_t* handSizes, 
    unsigned* ranglist
) {
    // Задаваме текущия ранг на 0.
    // Задаваме индекса на текущия играч да е 0.
    // Докато текущия ранг < playerSize.
        // Ако isHandEmpty(currPlayerIdx, handSizes); (Ако играч ЗАПОЧНЕ хода си с празна ръка)
                // Извиква fillRanglist(ranglist, ranglistSize, players, playersSize, currPlayer, rang++);
                // switchToNextValid(currPlayerIdx, handSizes, playerSize)

        // Извиква getNextPlayerIdx(currPlayerIdx, playersSize, handSizes);
        // Извиква getTakenCardIdx(playerIdx, nextPlayerIdx, handSizes[nextPlayerIdx]);

        // Извиква takeCard(hand, hand, takenCardIdx);

        // Ако новата карта образува двойка,
        // извиква removePair(hand, cardIdx, takenCardIdx);

        // Ако isHandEmpty(currPlayerIdx, handSizes); (Ако играч ЗАВЪРШИ хода си с празна ръка)
            // Извиква fillRanglist(ranglist, ranglistSize, players, playersSize, currPlayer, rang++);

        // Извиква switchCurrPlayer(currHandIdx, nextHandIdx);
}

void printRanglist(unsigned* ranglist, size_t ranglistSize) {
    // Отпечатва ранглистата 
}

int main(){
    // Извикваме getValidPlayerAmount();
    // Създаваме deck[][];
    // Извикваме fillDeck(deck); и shuffle(deck);

    // Заделяме памет за играчите
    // Заделяме памет за рамера на ръцете
    // Заделяме памет за ранглистата

    // Извикваме deal(players, playersSize, handSizes, deck);
    // Обхождаме играчите, като за всеки викаме removePairs(players[idx], handSize[idx]);
    // Извикваме play(players, playersSize, handSizes);

    // Извикваме printRanglist(ranglist, playersSize);

    // Освобождаваме заделената памет за ранглистата
    // Освобождаваме заделената памет за размера на ръцете
    // Освобождаваме заделената памет за играчите

    return 0;
}

/* 
Бонус: Картинка на play() (генерирана от ИИ)

        Играч A 
           |
           v
      Избира играч B
           |
           v
   Взима една карта от B
           |
           v
Премахва чифт, ако има такъв
           |
           v
  Ръката на А празна ли е?
      |           |
     Да           Не
      |           |
   Добави А       |
   в ранглистата  |
      |           |
      +-----+-----+
            |
            v
  Ръката на B празна ли е?
      |              |
      Да             Не
      |              |
 Намери нов    B става новия
 текущ играч   текущ играч
       |             |
       +------+------+
              |
              v
           Следващ
             ход

*/