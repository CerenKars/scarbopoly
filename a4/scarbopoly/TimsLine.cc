#include "TimsLine.h"
#include "Player.h"
#include "Bank.h"
#include "Game.h"
#include <iostream>

TimsLine::TimsLine(std::string name,int position,int fee) : NonProperty{name,position}, fee{fee}{}
int TimsLine::getFee() const { return fee;}
void TimsLine::isOnSquare(Player &player, Game &game){
    if(player.getInTims()){
        std::cout<<player.getName()<< " is in Tims Line\n";
    }
    else{
        std::cout<<player.getName()<< " is visiting Tims Line.\n";
    }
}