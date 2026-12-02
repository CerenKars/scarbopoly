#ifndef CONTROLLER_H
#define CONTROLLER_H
#include "Game.h"
#include <iostream>
#include <string>
#include <memory>
using namespace std;


class Controller {
  unique_ptr<Game> game;  // instantiates a game
  bool test;              // sets testing mode
  bool rolled;            // determines if current user has rolled or not
  public:
    Controller();
    ~Controller();
    // command interpreter
    void roll();                                                                // player rolls the dice
    void roll(int dice1, int dice2);                                             // player rolls the dice (rigged)
    void next();                                                                // switches turn to next player
    void trade(const string &name, const string &prop1, const string &prop2);   // 1) offers a trade prop for prop
    void trade(const string &name,int money1, const string &prop1);             // 2) offers trade money for prop
    void trade(const string &name, const string &prop1, int money1);             // 3) offers trade prop for money
    void trade(const string &name, int money1, int money2);                       // 4) offers money for money
    void improve(const string &build, const string &buyOrSell);    
    void mortgage(const string &build);                                         // mortgage property
    void unmortgage(const string &build);              // unmortgage property
    void bankrupt();                                                            // player in bankrupt
    void assets();                                                              // displays assets of current player
    void all();                                                                 // displays assets of all players
    void save(const string &filename);                                          // saves game
    // internal functions
    void addPlayer(const string &name, const string &piece);                   // adds players to start the game
    void endGame();                                                             // ends the game if one person is left standing
    bool getEndGame() const;                        // gets the bool to end the game
    bool isValidPiece(char piece) const;
    bool findPiece(char piece) const;
    bool isPlayerExist(const string &name) const;
    int getNumPlayers() const;
    void load(istream &in);                                                     // loads up the file
    // game progression
    void action();      
    void debt();                                       // after roll is excecuted, based on position, user may need to choose what happens next
    void printBoard(std::ostream &out) const;
    void playerOnSquare();
    void incrementRollCup();
};


#endif
