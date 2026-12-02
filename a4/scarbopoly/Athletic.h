#ifndef ATHLETIC_H
#define ATHLETIC_H
#include "Property.h"
#include "Player.h"
#include <iostream>
#include <string>
#include <random>

class Player;
class Property;
class Game;

class Athletic : public Property{
public:
    Athletic(const std::string &propertyName, int position, int purchaseCost);
    virtual ~Athletic() = default;
    virtual void print(std::ostream &out) const override;
    //updateFee should be called to recalculate usage fees depending on ownership
    void isOnSquare(Player &player, Game &Game) override;
};

ostream &operator<<(ostream &out, const Athletic &athletic);
#endif

