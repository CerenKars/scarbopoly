#include "Tuition.h"
#include "Player.h"
#include "Game.h"
#include <iostream>


Tuition::Tuition(std::string name,int position, int fee) : NonProperty{name,position}, fee{fee}{}
int Tuition::getFee() const{return fee; }
void Tuition::isOnSquare(Player &player, Game &game){
    std::cout<<player.getName()<<" is in Tuition.\n";
    player.setinTuition();
    //game.playerInTuitionSquare(true);
}
