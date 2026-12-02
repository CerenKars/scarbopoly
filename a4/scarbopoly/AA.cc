#include "AA.h"
#include "Player.h"
#include "Bank.h"
#include "Game.h"
#include <iostream>
#include <cstdlib>


AA::AA(std::string name, int position) : NonProperty{name,position}{}

void AA::isOnSquare(Player &player, Game &game){
    std::cout<<player.getName()<<  " is on AA(Arts & Admin)\n";
    if(game.getNumRollCups()<4){
        int prob=rand()%100;
        if(prob==0){
            player.addRollUpRimCup();
            game.addRollUpRimCup();
            std::cout<<player.getName()<< " won a Roll Up Rim Cup from SL. Yey :)\nTotal left cups in play: "<< game.getNumRollCups()<<" out of 4\n";
            return;
        }
    }
    int prob=rand()%18;
    if(prob<1){
        std::cout<<"You got AA Card 1 (-$200)"<<std::endl;
        if(player.getMoney()>=200){
            player.payMoney(200);
            std::cout<< player.getName()<< " payed $200\n";
            
        }
        else{
            player.setDebt(200,nullptr);
            std::cout<<player.getName()<<" owes $200\n";
        }
    }
    else if(prob<3){
        std::cout<<"You got AA Card 2 (-$100)"<<std::endl;
        if(player.getMoney()>=100){
            player.payMoney(100);
            std::cout<< player.getName()<< " payed $100\n";
        }
        else{
            player.setDebt(100,nullptr);
            std::cout<<player.getName()<<" owes $100\n";
        }
    }
    else if(prob<6){
        std::cout<<"You got AA Card 3 (-$50)"<<std::endl;
        if(player.getMoney()>=50){
            player.payMoney(50);
            std::cout<< player.getName()<< " payed $50\n";
        }
        else{
            player.setDebt(50,nullptr);
            std::cout<<player.getName()<<" owes $50\n";
        }
     }
    else if(prob<12){
        std::cout<<"You got AA Card 4 (+$25)"<<std::endl;
        player.addMoney(25);
        std::cout<< player.getName()<< " earned $25\n";
    }
    else if(prob<15){
        std::cout<<"You got AA Card 5 (+$50)"<<std::endl;
        player.addMoney(50);
        std::cout<< player.getName()<< " earned $50\n";
    }
    else if(prob<17){
        std::cout<<"You got AA Card 6 (+$100)"<<std::endl;
        player.addMoney(100);
        std::cout<< player.getName()<< " earned $100\n";
     }
    else{
        std::cout<<"You got AA Card 7 (+$200)"<<std::endl;
        player.addMoney(200);
        std::cout<< player.getName()<< " earned $200\n";
    }
} 
