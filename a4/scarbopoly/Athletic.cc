#include "Athletic.h"
#include "Player.h"
#include "Game.h"
#include <iostream>
#include <string>
#include <cstdlib>
using namespace std;


//remove propertyPrice?
Athletic::Athletic(const string &propertyName, int position, int propertyPrice): Property{propertyName, position, propertyPrice}{}

void Athletic::print(ostream &out) const{
    if(getOwner()){
        out<< getName()<<getOwner()->getName()<<" 0";
    }
    else{
        out<<getName()<<" BANK 0";
    }
}

void Athletic::isOnSquare(Player &player, Game &game){
    cout << player.getName()<< " is at " << getName() << endl;
    if(getOwner()){//if this building is owned by a player.
        //if player lands on a property they own.
        if(getOwner()->getName() == player.getName()){
            std::cout<<"You have landed on your own property."<<std::endl;
            return;
        }
        int fee= 0;
        if(getMortgaged()){
            fee = 0;
            cout << player.getName() << " landed on " << getName() << " owned by " << getOwner()->getName() << ". $" << fee << " was payed." << endl;
            return;


        }
        game.roll();
        int numAth = getOwner()->getnumAthletic();
        cout << player.getName() << " landed on " << getName() << " owned by " << getOwner()->getName() << ". $";
        if(numAth == 1){
            fee =  4*(game.getDice1() + game.getDice2());
            cout << fee;


        }
        else if(numAth == 2){
            fee = 10*(game.getDice1() + game.getDice2());
            cout << fee;
        }
        player.transferMoney(*getOwner(), fee);
        cout << " rent was payed." << endl;
    }
}

ostream &operator<<(ostream &out, const Athletic &athletic){
    athletic.print(out);
    return out;
}

