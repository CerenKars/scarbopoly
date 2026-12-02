#include "Residence.h"
#include "Property.h"
#include "Player.h"
#include <iostream>
#include <string>


using namespace std;


Residence::Residence(const string &propertyName, int position, int purchaseCost): Property{propertyName, position, purchaseCost}{}


void Residence::print(ostream&out) const{
    if(getOwner()){
        out<<getName()<<" "<< getOwner()->getName()<<" 0";
    
    }
    else{
        out<<getName()<<" BANK 0";
    }
}

void Residence::isOnSquare(Player &player, Game &game){
    cout << player.getName()<< " is at " << getName() << endl;
    if(getOwner()){//if this building is owned by a player.
        //if player lands on a property they own.
        if(getOwner()->getName() == player.getName()){
            std::cout<<"You have landed on your own property."<<std::endl;
            return;
        }
        int fee =0;
        int numRes = getOwner()->getnumResidence();
        if(getMortgaged()){
            fee = 0;
            cout << player.getName() << " landed on " << getName() << " owned by " << getOwner()->getName() << ". $" << fee << " usage fee was payed." << endl;
            return;
        }
        else if(numRes >= 1 && numRes <=2){
            fee = 25*numRes;
        }
        else if(numRes == 3){
            fee = 100;
        }
        else if(numRes == 4){
            fee = 200;
        }
        player.transferMoney(*getOwner(), fee);
        cout << player.getName() << " landed on " << getName() << " owned by " << getOwner()->getName() << ". $" << fee << " usage fee was payed." << endl;


    }
}

ostream &operator<<(ostream &out, const Residence &residence){
    residence.print(out);
    out<<endl;
    return out;
}

