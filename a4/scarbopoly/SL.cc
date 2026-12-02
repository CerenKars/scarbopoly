#include "SL.h"
#include "Player.h"
#include "Bank.h"
#include "Game.h"
#include <iostream>
#include <cstdlib>


SL::SL(std::string name,int position) : NonProperty{name,position}{}
void SL::isOnSquare(Player &player, Game &game){
    std::cout<<player.getName()<<  " is on SL(Student Centre)\n";
    if(game.getNumRollCups()<4){
        int prob=rand()%100;
        if(prob==0){
            player.addRollUpRimCup();
            game.addRollUpRimCup();
            std::cout<<player.getName()<< " won a Roll Up Rim Cup from SL. Yey :)\nTotal left cups in play: "<< game.getNumRollCups()<<" out of 4\n";
            return;
        }
    }
    int position=player.getPosition();
    int prob=rand()%24;
   if(prob<3){
        std::cout<<"You got SL Card 1 (Back 3)"<<std::endl;
        std::cout<< player.getName()<< " moved back 3 squares.\n";
        game.move(-3);
    }
    else if(prob<7){
        std::cout<<"You got SL Card 2 (Back 2)"<<std::endl;
        std::cout<< player.getName()<< " moved back 2 squares\n";
        game.move(-2);
    }
    else if(prob<11){
        std::cout<<"You got SL Card 3 (Back 1)"<<std::endl;
         std::cout<< player.getName()<< " moved back 1 square.\n";
         game.move(-1);
    }
    else if(prob<14){
        std::cout<<"You got SL Card 4 (Forward 1)"<<std::endl;
        if(position+1>=40){
            player.addMoney(200);  //b.c. passed the collect osap
        }
        std::cout<< player.getName()<< " moved forward 1 square.\n";
        game.move(1);
    }
    else if(prob<18){
        std::cout<<"You got SL Card 5 (Forward 2)"<<std::endl;
        if(position+2>=40){
            player.addMoney(200);  //b.c. passed the collect osap
        }
        std::cout<< player.getName()<< " moved forward 2 squares.\n";
        game.move(2);
    }
    else if(prob<22){
        std::cout<<"You got SL Card 6 (Forward 2)"<<std::endl;
        if(position+3>=40){
            player.addMoney(200);  //b.c. passed the collect osap
        }
        std::cout<< player.getName()<< " moved forward 3 squares.\n";
        game.move(3);
    }
    else if(prob==22){
        std::cout<<"You got SL Card 7 (Forward 3)"<<std::endl;
        player.goToTims();
        std::cout<< player.getName()<< " is now in Tims Line\n";
        game.notifyObservers();
    }
    else{
        player.setPosition(0);
        player.addMoney(200);
        std::cout<< player.getName()<< " moved to Collect OSAP square\n";
        game.notifyObservers();
    }
} 

