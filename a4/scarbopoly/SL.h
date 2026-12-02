#ifndef SL_H
#define SL_H
#include "NonProperty.h"
#include <iostream>

class Game;

class SL: public NonProperty{
public:
    SL(std::string name,int position);
    void isOnSquare(Player &player, Game &game) override;
};

#endif
