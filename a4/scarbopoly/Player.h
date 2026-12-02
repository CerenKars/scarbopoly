#ifndef PLAYER_H
#define PLAYER_H
#include "Observer.h"
#include <string>
#include <vector>
#include <map>
#include <algorithm>

using namespace std;

class Property;
class Game;
class Player : public Observer{
	std::string name;
	char piece;   // there are 8 pieces - each player has unique piece
    int RollUpRimCup;
    int amountOwed;
	int position;
	int money=1500;
	bool bankrupt;
	bool inTims;
	bool inTuition;
	int timLineTurns;
	int numResidences;
	int numAthletic;
	Player *personOwed=nullptr;
	std::vector<Property*> properties_of_player;
	//this field is so that we can associate how many blocks does the player have
	//the string is name of the block - int shows how many does the player have of that block
	std::map<std::string,int> MonopoloyBlocksOfPlayer;

public:
	Player(std::string name, char piece, int money=1500);  //constructor
	~Player() override=default;
	void notify() const override;
	std::string getName() const;
	char getPiece() const;
	int getRollUpRimCup() const;
	void setRollUpRimCup(int x);
	void addRollUpRimCup();
	void useRollUpRimCup();
	int getamountOwed() const;
	void setamountOwed(int x);
	int getPosition() const;
	void setPosition(int x);
	int getMoney();
	void addMoney(int x);
	void payMoney(int x);
	bool getBankrupt() const;
	void setBankrupt();
	std::vector<Property*> &getProperties();
	void addProperty(Property *property);
	void removeProperty(Property *property);
	void assets() const;
	void transferMoney(Player &other, int num);
	bool getInTims() const;
	void goToTims();
	void leaveTims();
	int getTimLineTurn() const;
	void setTimLineTurn(int x);
	bool getinTuition() const;
	void setinTuition();
	void leaveTuition();
	int getnumResidence() const;
	void setnumResidence(int x);
	int getnumAthletic() const;
	void setnumAthletic(int x);
	//this function to be able to associates
	int numBuildingsinBlock(const std::string &block) const;
	void setnumofbuildingblocks(const std::string &block, int count);
	int playersTotalWorth() const;
	Player *getPersonOwed() const;
	void setPersonOwed(Player *to_owed);
	bool inDebt() const;
	bool oweToSomeone() const;
	void noMoreDebt();
	void setDebt(int amount, Player *owed);
	void addDebt(int amount, Player *owed);
	void decreaseDebt(int amount);

	
};
#endif
