#ifndef RACCOONRAID_H
#define RACCOONRAID_H
#include "NonProperty.h"
#include <iostream>

class Game;
class RaccoonRaid: public NonProperty{
public:
    RaccoonRaid(std::string name,int position);
    void isOnSquare(Player &player, Game &game) override;
};

#endif
