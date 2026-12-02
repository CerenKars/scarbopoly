#ifndef RESIDENCE_H
#define RESIDENCE_H
#include "Property.h"
#include <iostream>
#include <string>


using namespace std;
class Player;
class Game;


class Residence : public Property{
public:
    Residence(const string &propertyName, int position, int purchaseCost);
    virtual ~Residence() = default;
    virtual void print(ostream &out) const override;
    //should be called whenever a player buys a new residence
    void isOnSquare(Player &player, Game &Game) override;
};


ostream & operator<<(ostream &out, const Residence &residence);
#endif
