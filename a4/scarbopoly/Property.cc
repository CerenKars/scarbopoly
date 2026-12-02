#include "Property.h"
#include "Square.h"
#include <iostream>
#include <string>
using namespace std;


Property::Property(const string &propertyName, int position, int purchaseCost): Square{propertyName, position}, purchaseCost{purchaseCost}, owner{nullptr}, isMortgaged{false}, isUnmortLater{false}{}


Property::~Property() = default;


Player* Property::getOwner() const{
    return this->owner;
}
void Property::setOwner(Player *owner){
    this->owner = owner;
}
int Property::getPurchaseCost() const{
    return this->purchaseCost;
}


int Property::getPrice() const{
    return this->purchaseCost;
}

bool Property::getMortgaged() const{
    return isMortgaged;
}
void Property::setMortgaged(bool mortgage){
    isMortgaged=mortgage;
}

void Property::setUnmortLater(bool later){
    isUnmortLater = later;
}


bool Property::getUnmortLater() const{
    return isUnmortLater;
}
