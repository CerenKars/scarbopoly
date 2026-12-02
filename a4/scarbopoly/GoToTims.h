#ifndef GOTOTIMS_H
#define GOTOTIMS_H
#include "NonProperty.h"
#include <iostream>

class Game;
class GoToTims: public NonProperty{
public:
    GoToTims(std::string name,int position);
    void isOnSquare(Player &player, Game &game) override;
};

#endif
