#ifndef TIMSLINE_H
#define TIMSLINE_H
#include "NonProperty.h"
#include <iostream>

class Game;

class TimsLine: public NonProperty{
    int fee;
public:
    TimsLine(std::string name,int position,int fee=50);
    int getFee() const;
    void isOnSquare(Player &player, Game &game) override;
};

#endif
