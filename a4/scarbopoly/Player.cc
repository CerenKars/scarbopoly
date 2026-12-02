#include "Player.h"
#include "Property.h"
#include "Building.h"
#include "Athletic.h"
#include "Residence.h"
#include "Observer.h"
#include <iostream>
#include <map>
#include <vector>
#include <algorithm>

Player::Player(std::string name, char piece, int money) : name{name}, piece{piece}, RollUpRimCup{0}, amountOwed{0}, position{0}, money{money}, bankrupt{false}, inTims{false}, inTuition{false}, timLineTurns{0}, numResidences{0}, numAthletic{0}, properties_of_player{}, MonopoloyBlocksOfPlayer{} {}

std::string Player::getName() const{ return name; }

char Player::getPiece() const{ return piece; }

int Player::getRollUpRimCup() const{ return RollUpRimCup; }

void Player::setRollUpRimCup(int x){RollUpRimCup=x; }

void Player::addRollUpRimCup(){
    RollUpRimCup++; 
}

void Player::useRollUpRimCup(){
    if(RollUpRimCup>0){
        RollUpRimCup--;
    }
}

int Player::getamountOwed() const{ return amountOwed; }

void Player::setamountOwed(int x){
    amountOwed = (x>0) ? x: 0 ; 
}

int Player::getPosition() const{ return position; }

void Player::setPosition(int x){ 
    position= ((x % 40) +40) %40; 
}

int Player::getMoney(){ return money; }

void Player::addMoney(int x){ money+=x;}

void Player::payMoney(int x){ money-=x; }

bool Player::getBankrupt() const{ return bankrupt; }

void Player::setBankrupt(){
    bankrupt=true;
    money=0;
    std::cout<<name<<"has declared bankruptcy.\n";  
    //buna bak
}

std::vector<Property*>& Player::getProperties(){return properties_of_player; }

void Player::addProperty(Property *property){
   if(!property) {return;}
   if(std::find(properties_of_player.begin(), properties_of_player.end(),property) ==properties_of_player.end()){
        properties_of_player.push_back(property);
   }
}

void Player::removeProperty(Property *property){
    if(property==nullptr){return;}
    properties_of_player.erase(std::remove(properties_of_player.begin(), properties_of_player.end(), property), properties_of_player.end());
}

void Player::assets() const{
    //std::cout<< name<< " " << piece<< " "<< RollUpRimCup<< " "<< money<< " "<<position<<"\n";
    std::cout<<"Player's name: "<<name<<". Player has piece: "<< piece <<"."<<std::endl;
    std::cout<<"Player has "<<RollUpRimCup<<" Roll Rim Cups."<<std::endl;
    std::cout<<"Player has "<< money <<" amount of money."<<std::endl;
    std::cout<<"Player has total worth of "<<playersTotalWorth()<<std::endl;
    std::cout<<"Player's position is "<<position<<std::endl;
    std::cout<<"Player's TimsLine Turns is "<<timLineTurns<<std::endl;
    std::cout<<"Properties: ";
    if(properties_of_player.empty()){
        std::cout<<"none"<<std::endl;
    }
    else{
        for(auto *property:properties_of_player){
            std::cout<<property->getName()<<" .";
            if(auto *b=dynamic_cast<Building*>(property)){
                std::cout<<" Monopoly Block: "<<b->getMonopolyBlock()<<". Improvements: "<< b->getNumImprovements();
            }
            else if(dynamic_cast<Residence*>(property)){
                std::cout<<" has Residence "<<property->getName();
            }
            else if(dynamic_cast<Athletic*>(property)){
                std::cout<<" has Athletic Facility "<<property->getName();
            }
            if(property->getMortgaged()){
                std::cout<< " mortgaged.";
            }
            std::cout<<"\n";
        }
    }
    std::cout<<"------------\n";

}

void Player::transferMoney(Player &other, int num){
    payMoney(num);
    other.addMoney(num);
}

bool Player::getInTims() const{ return inTims; }

void Player::goToTims(){
    inTims=true;
    position=10;
    timLineTurns=1;
}

void Player::leaveTims(){
    inTims=false;
    timLineTurns=0;
}

int Player::getTimLineTurn() const{return timLineTurns; }

void Player::setTimLineTurn(int x) {timLineTurns=x; }

bool Player::getinTuition() const{
    return inTuition;
}
void Player::setinTuition(){
    inTuition=true;
    position=4;
}

void Player::leaveTuition(){
    inTuition=false;
}

int Player::getnumResidence() const{ return numResidences; }

void Player::setnumResidence(int x){ numResidences=x; }

int Player::getnumAthletic() const{return numAthletic; }

void Player::setnumAthletic(int x){ numAthletic=x; }

int Player::numBuildingsinBlock(const std::string &block) const{
    auto temp=MonopoloyBlocksOfPlayer.find(block);
    if(temp==MonopoloyBlocksOfPlayer.end()){
        return 0;
    }
    return temp->second;
    //as the mapping showed how many numbers did the player have for the block
}
void Player::setnumofbuildingblocks(const std::string &block, int count){
    MonopoloyBlocksOfPlayer[block]=count;
    //to change the number of the blocks the player has
}

int Player::playersTotalWorth() const{
    int total=money;
    for(auto *temp:properties_of_player){
        total+=temp->getPrice();
        auto *building=dynamic_cast<Building*>(temp);
        if(building){
            total+=building->getNumImprovements() * building->getImprovementCost();
        }  
    }
    return total;
}
void Player::notify() const{}

Player *Player::getPersonOwed() const{
    return personOwed;
}
void Player::setPersonOwed(Player *to_owed){
    personOwed= (to_owed !=this) ? to_owed : nullptr;
}
bool Player::inDebt() const{
    return amountOwed>money;
}
bool Player::oweToSomeone() const{
    return amountOwed>0 && personOwed !=nullptr && personOwed!=this;
}
void Player::noMoreDebt(){
    amountOwed=0;
    personOwed=nullptr;
}
void Player::setDebt(int amount, Player *owed){
    if(amount<=0){
        noMoreDebt();
        return;
    }
    amountOwed=amount;
    personOwed=(owed != nullptr && owed!=this) ? owed : nullptr;
}
void Player::addDebt(int amount, Player *owed){
    if(amount<=0){return;}
    amountOwed+=amount;
    if(owed !=nullptr && owed !=this){
        personOwed=owed;
    }
}
void Player::decreaseDebt(int amount){
    if(amount<=0){return;}
    if(amount>= amountOwed){
        noMoreDebt();
    }
    else{
        amountOwed-=amount;
    }
}
