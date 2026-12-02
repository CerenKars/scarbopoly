#include "Property.h"
#include "Building.h"
#include "Player.h"
#include <iostream>
#include <string>
#include <vector>


Building::Building(): Property{"",0,0}, MonopolyBlock{""}, ImprovementCost{0}, TuitionImprovements{},numImprovements{0},tuitionFee{0} {}
Building::Building(const std::string &propertyName, int position, int purchaseCost, const std::string& MonopolyBlock, int ImprovementCost, const std::vector<int> &TuitionImprovements) : Property{propertyName, position, purchaseCost}, MonopolyBlock{MonopolyBlock}, ImprovementCost{ImprovementCost}, TuitionImprovements{TuitionImprovements}, numImprovements{0}, tuitionFee{TuitionImprovements.empty() ? 0: TuitionImprovements[0]}{}


void Building::print(std::ostream &out) const{
    std::string owner= getOwner() ? getOwner()->getName() : "BANK";
    out<<getName()<<" "<<owner<< " "<<numImprovements;
}


void Building::increaseFee(){
    if(numImprovements<5 && numImprovements+1<static_cast<int>(TuitionImprovements.size())){
        numImprovements++;
        tuitionFee = TuitionImprovements[numImprovements];
    }
}


void Building::decreaseFee(){
    if(numImprovements>0 && numImprovements-1<static_cast<int>(TuitionImprovements.size())){
        numImprovements--;
        tuitionFee = TuitionImprovements[numImprovements];
    }
}


//for when the player owns the entire monopoly and building has no improvements
void Building::setTuitionFee(int fee){
    tuitionFee = fee;
}

int Building::getTuitionFee() const{
    return this->tuitionFee;
}

int Building::getNumImprovements() const{
    return this->numImprovements;
}

int Building::getImprovementCost() const{
    return this->ImprovementCost;
}

int Building::getInitialFee() const{
    return TuitionImprovements.empty() ? 0: this->TuitionImprovements[0];//accesses improvement cost of 0 improvements
}

std::string Building::getMonopolyBlock() const{
    return this->MonopolyBlock;
}


void Building::setNumImprovements(int num){
    this->numImprovements = num;
}

void Building::isOnSquare(Player &player, Game &game){
    cout << player.getName()<< " is at " << getName() << endl;
    if(getOwner()){//if this building is owned by a player.
        //if player lands on a property they own.
        if(getOwner()->getName() == player.getName()){
            cout<<"You have landed on your own property."<<endl;
            return;
        }
        int fee = 0;
        if(getMortgaged()){
            cout << player.getName() << " landed on " << getName() << " owned by " << getOwner()->getName() << ". $" << fee << " fee was payed." << endl;
            return;
 
        }
        if(!(getMortgaged())){
            fee = tuitionFee;
            cout << player.getName() << " landed on " << getName() << " owned by " << getOwner()->getName() << ". $" << fee << " fee is due." << endl;
            if(fee > player.getMoney()){
                cerr << "You do not have enough money to pay " << getOwner()->getName() << ". You are now in debt." << endl;
                player.setDebt(fee, getOwner());
                return;
            }
            player.transferMoney(*getOwner(), tuitionFee);
        }
    }
}



std::ostream &operator<<(std::ostream &out, const Building &building){
    building.print(out);
    out<<endl;
    return out;
}

