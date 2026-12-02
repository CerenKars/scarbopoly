#ifndef TUITION_H
#define TUITION_H
#include "NonProperty.h"
#include <iostream>

class Game;

class Tuition: public NonProperty{
    int fee;
public:
    Tuition(std::string name,int position, int fee=300);
    int getFee() const;
    void isOnSquare(Player &player, Game &game) override;
};

#endif
