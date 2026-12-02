#ifndef COOPFEE_H
#define COOPFEE_H
#include "NonProperty.h"
#include <iostream>

class Game;
class CoopFee: public NonProperty{
    int fee;
public:
    CoopFee(std::string name,int position,int fee=150);
    int getFee() const;
    void isOnSquare(Player &player, Game &game) override;
};

#endif
