#ifndef GAME_H
#define GAME_H
#include <string>
#include <iostream>
#include <random>
#include <vector>
#include <fstream>
#include <cstdlib>
#include "Player.h"
#include "Board.h"
#include "Bank.h"
#include "Subject.h"


using namespace std;
class Building;
class Property;
class Bank;
class Player;

class Game :public Subject{
    //capacity stores the number of players a game can support (up to 8)
    int capacity;
    //size stores the number of players currently playing the game
    int size;
    //bankrupt stores the number of players that have gone bankrupt and left the game
    int numBankrupt;
    //players is a vector array of players
    std::vector<std::unique_ptr<Player>> players;
    //currentPlayer is the index of the player whose turn it currently is
    int currentPlayer;//might change to pointer to player.
    //the current number of rollUpCups in the game
    int numRollCups;
    //Board is the gameboard creted when we initialize a game
    Board gameBoard;
    //bank is the bank created when we initialize a game
    Bank bank;
    bool rolled;
    int doubleRolls;
    bool endGame;
    int dice1;
    int dice2;

public:
    Game();
    Game(int size, std::vector<std::unique_ptr<Player>> &&players);
    virtual ~Game() = default;
    std::vector<Player*> getPlayersInGame() const;
    bool load(const string &filename);
    void end();//
    void save(const string &filename);//
    void rollDice(); //-
    void roll();
    void roll(int d1, int d2);//for testing command.
    void addPlayer(const string &name, char piece);
    void removePlayer(const string &name);
    void next();
    void assets();
    void all();
    int getCapacity() const;
    int getSize() const;
    int getBankrupt() const;
    int getNumRollCups() const;
    bool getEndGame();
    int getDice1() const;
    int getDice2() const;
    Bank &getBank() ;
    Board &getBoard() ;
    void auction(Property &property);
    void mortgage(const string &property);
    void unmortgage(const string &property, const std::string &name);
    void improve(const string &building);
    void unimprove(const string &building);
    void Update(Property *prop, Player *player);
    void removeUpdate(Property *prop, Player *player);
    void trade(const string &name, const string &property1, const string &property2);
    void trade(const string &name, int amount, const string &property);
    void trade(const string &name, const string &property, int amount);
    void trade(const string &name, int amount1, int amount2);
    void rollups();///////
    void move(int steps);
    Player *getCurrentPlayer();
    void TimsLinePayment();
    void TimsLineCupUsage();
    bool isValidPiece(char piece) const;
    bool findPiece(char Piece) const;
    bool isPlayerExist(const std::string &name) const;
    void useRollUpRimCup();
    void bankrupt();
    void buyProperty(const string &property);
    void recalcTuition( Player *player,Building *building);
    void playerInTimsLine(int to_move, bool pay_with_cup);
    int getDoubleRolls() const;
    void addRollUpRimCup();
    void playerInTuitionSquare(bool pay_by_total_worth);
    void printBoard(std::ostream &out) const;
    //this function was needed so that the isonsquare functions of square can be executed
    void playerOnSquare();
    void incrementRollCup();  //for testing - to increment roll up rim cup without any random problems
};


#endif
