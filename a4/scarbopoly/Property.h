#ifndef PROPERTY_H
#define PROPERTY_H
#include "Square.h"
#include <iostream>
#include <string>


class Player;
class Game;


using namespace std;


class Property : public Square{
    int purchaseCost;
    Player *owner;
    bool isMortgaged;
    bool isUnmortLater;

public:
    Property(const string &propertyName, int position, int purchaseCost);
    ~Property();
    virtual void print(ostream &out) const = 0;//concrete subclasses will use this to print its contents with its overloaded output operator
    Player* getOwner() const;
    void setOwner(Player *owner);
    int getPurchaseCost() const;
    int getPrice() const;
    bool getMortgaged() const;
    void setMortgaged(bool mortgage);
    void setUnmortLater(bool later);
    bool getUnmortLater() const;
};


#endif
