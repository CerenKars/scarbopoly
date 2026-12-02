#include "CoopFee.h"
#include "Player.h"
#include "Bank.h"
#include "Game.h"
#include <iostream>


CoopFee::CoopFee(std::string name,int position,int fee) : NonProperty{name,position}, fee{fee}{}
int CoopFee::getFee() const{return fee; }
void CoopFee::isOnSquare(Player &player, Game &game){
    std::cout<<player.getName()<<  " is on CoopFee.\n";
    if(player.getMoney()>=fee){
        player.payMoney(fee);
        game.getBank().addMoney(fee);
    }
    else{
        player.setDebt(fee,nullptr);
        std::cout<<player.getName()<<" later has to pay $"<<fee<<" to Bank, they can declare bankruptcy.\n";
    }
}
