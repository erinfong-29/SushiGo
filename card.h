/*
 * card.h
 * Author: Erin Fong
 * Date: 12/2/2026
 * Purpose: Define the Card class type  
 */

#ifndef CARD_H
#define CARD_H
#include <iostream>
#include <string>
using namespace std;

class Card{
public:
    Card();
    //setters
    void setSushiType(string sushiType);
    void setMakiCount(int makiCount);
    //getters
    string getSushiType();
    int getMakiCount();

private:
    string sushiType;
    int makiCount;
};

#endif
