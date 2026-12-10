/*
 * card.cpp
 * Author: Erin Fong
 * Date: 12/2/2026
 * Purpose: Implement a Vector class
 */

#include "card.h"

/* Constructor
 * Input: none
 * Description: initialize an empty card
 * Output: none
 */
Card::Card () {
    sushiType = "";
    makiCount = 0;
}

/* setSushiType
 * Input: the name of the sushi
 * Description: stores the sushi type of a card
 * Output: none
 */
void Card::setSushiType(string sushiType) {
    this->sushiType = sushiType;
}

/* setMakiCount
 * Input: the maki count
 * Description: stores the maki count of a card
 * Output: none
 */
void Card::setMakiCount(int makiCount) {
    this->makiCount = makiCount;
}

/* getSushiType
 * Input: none
 * Description: gets the sushi type of a card
 * Output: the sushi type of a card
 */
string Card::getSushiType() {
    return sushiType;
}

/* getMakiCount
 * Input: none
 * Description: gets the maki count of a card
 * Output: the maki count of a card
 */
int Card::getMakiCount () {
    return makiCount;
}
