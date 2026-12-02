#ifndef BOARD_H
#define BOARD_H
#include <vector>
#include <string>
#include <memory>
#include <iostream>
#include "Square.h"

class Square;
class Property;
class Player;
class Game;

class Board{
    std::vector<std::unique_ptr<Square>> squares;
    //these are the helper functions we created in order to be able to print the board easily
    //as these are only used in printing the board they will not be seen by the other classes
    //thats why it is in the private part of the declaration
    
    //this function returns the players in the current square
    std::string PlayerPieces(int pos, const std::vector<Player*> &players) const;
    //this function is to split the word in lengths of 7 as that is the max width of square
    std::string string_to_7length (const std::string &s) const;
    //to return the first line - if there is improvements adds I
    std::string startLine(int pos) const;
    //to get the first line with name of the square
    std::string nameLine(int pos) const;
    //if the name was longer than 7 for example racoon raid etc. the second part of the name
    std::string namenextLine(int pos) const;
    std::string printPlayerPieces(int position, std::vector<Player*> &players);
    //as in the middle parts there is both left and right side- so to print both at same time
    void printmiddles(std::ostream &out,int lhs, int rhs, const std::vector<Player*> &players, const std::string &line1, const std::string &line2, const std::string &line3, const std::string &line4, const std::string &line5) const;
    void printRow(std::ostream &out, int start, int end, int width, const std::vector<Player*> &players) const;
    //this is for the logo - as it is at the center and we have it as a vector
    std::string middleLogo(const std::string &name) const;
public:
    Board();
    ~Board() = default;
    std::vector<std::unique_ptr<Square>> &getSquare();
    Square *getSquarePosition(int position);
    Square *getSquareName(const std::string &name_of_square);
    Property *findPropertyByName(const std::string &name) const;   
    std::vector<Property*> getProperties();
    //this function is to cound how many monoply blocks a player owns from the specified block
    int numofOwnedMonopolyBlock(const Player *player, const std::string &block) const;
    //this fnc. to be able to update the number of blocks a player has based on the name of the blocks
    void updateBlocksOwnedByPlayer(Player *player) const;
    bool blockHasImprovements(const std::string &block) const;
    int numofBuildingsforBlock(const std::string &block) const;
   //this function is so that we can print when we have players
    void print(std::ostream &out, const std::vector<std::unique_ptr<Player>> &players) const;
    //this fnc. is for that we can print before the game to see the board
    void print(std::ostream &out) const;
};
std::ostream &operator<<(std::ostream &out, const Board &board);

#endif
