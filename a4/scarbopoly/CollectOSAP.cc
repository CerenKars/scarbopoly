#include "CollectOSAP.h"
#include "Player.h"
#include "Game.h"
#include <iostream>

CollectOSAP::CollectOSAP(std::string name,int position) : NonProperty{name,position}{}
void CollectOSAP::isOnSquare(Player &player,Game &game){
    player.addMoney(200);
    game.getBank().removeMoney(200);
    std::cout<<player.getName()<< " is at Collect OSAP. You have earned $200"<<std::endl;
   
}