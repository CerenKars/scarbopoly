#ifndef AA_H
#define AA_H
#include "NonProperty.h"
#include <iostream>

class Game;
class AA: public NonProperty{
public:
    AA(std::string name,int position);
    void isOnSquare(Player &player, Game &game) override;
};

#endif
