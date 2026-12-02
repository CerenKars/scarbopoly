#ifndef COLLECTOSAP_H
#define COLLECTOSAP_H
#include "NonProperty.h"
#include <iostream>

class Game;
class CollectOSAP: public NonProperty{
    public:
    CollectOSAP(std::string name,int position);
    void isOnSquare(Player &player, Game &game) override;
};

#endif
