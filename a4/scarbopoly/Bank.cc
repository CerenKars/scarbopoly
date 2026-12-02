#include "Bank.h"
#include <iostream>
#include <string>
using namespace std;


Bank::Bank(): totalAmount{100000000}{}


void Bank::addMoney(int amount){
    this->totalAmount += amount;
}
void Bank::removeMoney(int amount){
    this->totalAmount -= amount;
}


int Bank::getTotal(){
    return this->totalAmount;
}
