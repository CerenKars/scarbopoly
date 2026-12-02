#include "RaccoonRaid.h"
#include "Player.h"
#include "Bank.h"
#include "Game.h"
#include <iostream>

RaccoonRaid::RaccoonRaid(std::string name,int position) : NonProperty{name, position}{}
void RaccoonRaid::isOnSquare(Player &player,Game &game){
    std::cout<<player.getName()<< " is attacked by Raccoon Raid. Oh no!\n";
}