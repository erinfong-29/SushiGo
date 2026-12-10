/*
 * player.cpp
 * Author: Erin Fong
 * Date: 12/2/2026
 * Purpose: Implement a Player class
 */

#include "player.h"

/* Constructor
 * Input: none
 * Description: initialize an empty player
 * Output: none
 */
Player::Player() {
    revealedCards = new Vector;
    score = 0;
    puddingCount = 0;
}

/* Destructor
 * Input: none
 * Description: deletes revealed cards
 * Output: none
 */
Player::~Player() {
    for (int i = 0; i < revealedCards->size(); i++) {
        delete revealedCards->at(i);
    }
    delete revealedCards;
}

/* setPassingHand
 * Input: a player's hand
 * Description: stores the player's hand
 * Output: none
 */
void Player::setPassingHand(Vector *passingHand) {
    this->passingHand = passingHand;
}

/* setRevealedCards
 * Input: a player's revealed cards
 * Description: stores the player's revealed cards
 * Output: none
 */
void Player::setRevealedCards(Card *revealedCard) {
    int size = this->revealedCards->size();
    revealedCards->insert(size, revealedCard);
}

/* setScore
 * Input: a player's score
 * Description: stores the player's score
 * Output: none
 */
void Player::setScore(int score) {
    this->score = score;
}

/* setPuddingCount
 * Input: a player's pudding count
 * Description: stores the player's pudding count
 * Output: none
 */
void Player::setPuddingCount(int puddingCount) {
    this->puddingCount = puddingCount;
}

/* getPassingHand
 * Input: none
 * Description: returns the player's hand
 * Output: the player's hand
 */
Vector* Player::getPassingHand() {
    return passingHand;
}

/* getRevealedCards
 * Input: none
 * Description: returns the player's revealed cards
 * Output: the player's revealed cards
 */
Vector* Player::getRevealedCards() {
    return revealedCards;
}

/* getScore
 * Input: none
 * Description: returns the player's score
 * Output: the player's score
 */
int Player::getScore() {
    return score;
}

/* getPuddingCount
 * Input: none
 * Description: returns the player's pudding count
 * Output: the player's pudding count
 */
int Player::getPuddingCount() {
    return puddingCount;
}
