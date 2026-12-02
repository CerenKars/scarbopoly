#include "GoToTims.h"
#include "Player.h"
#include "Bank.h"
#include "Game.h"
#include <iostream>

GoToTims::GoToTims(std::string name,int position) : NonProperty{name,position} {}
void GoToTims::isOnSquare(Player &player, Game &game){
    std::cout<<player.getName()<< " moved to Tims Line\n";
    player.goToTims();
}
