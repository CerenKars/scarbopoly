#ifndef BANK_H
#define BANK_H
#include <iostream>
#include <string>


using namespace std;

class Property;
class Player;
class Game;

class Bank{
    int totalAmount;
public:
    Bank();//default constructor
    ~Bank() = default;
    void addMoney(int amount);
    void removeMoney(int amount);
    int getTotal();
};


#endif
