/*
 * player.h
 * Author: Erin Fong
 * Date: 12/2/2026
 * Purpose: Define the Player class type  
 */

#ifndef PLAYER_H
#define PLAYER_H
#include <iostream>
#include <string>
#include "vector.h"
using namespace std;

class Player{
public:
    Player();
    ~Player();
    //setters
    void setPassingHand(Vector *passingHand);
    void setRevealedCards(Card *revealedCard);
    void setScore(int score);
    void setPuddingCount(int puddingcount);
    //getters
    Vector *getPassingHand();
    Vector *getRevealedCards();
    int getScore();
    int getPuddingCount();
private:
    Vector *passingHand;
    Vector *revealedCards;
    int score;
    int puddingCount;

};

#endif
