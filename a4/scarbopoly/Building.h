#ifndef BUILDING_H
#define BUILDING_H
#include "Property.h"
#include "Player.h"
#include <iostream>
#include <string>
#include <vector>

class Game;

class Building : public Property{
    std::string MonopolyBlock;
    int ImprovementCost;
    std::vector<int> TuitionImprovements;//vector of 6 integers reprsentign the tuition fee with up to 5 improvements.
    int numImprovements;//0 if none. -1 if mortgaged. 1-5 if improvement exists.
    int tuitionFee;
public:
    Building();
    Building(const std::string &propertyName, int position, int purchaseCost, const std::string& MonopolyBlock, int ImprovementCost, const std::vector<int> &TuitionImprovements);
    virtual ~Building() = default;
    virtual void print(std::ostream& out) const override;
    //can be called whenever player wishes to improve building
    void increaseFee();
    //can be called whenever player wishes to unimprove building
    void decreaseFee();
    void setTuitionFee(int fee);
    int getTuitionFee() const;
    int getNumImprovements() const;
    int getImprovementCost() const;
    int getInitialFee() const;
    std::string getMonopolyBlock() const;
    //void setFee(int fee);
    void setNumImprovements(int num);
    void isOnSquare(Player &player, Game &Game) override;
};

std::ostream& operator<<(std::ostream &out, const Building &building);
#endif
