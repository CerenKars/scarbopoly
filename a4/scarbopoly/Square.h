#ifndef SQUARE_H
#define SQUARE_H
#include <string>

class Player;
class Game;

class Square{
    std::string name_of_square;
    int position;
public:
    Square( std::string name, int position);
    std::string getName() const;
    int getPosition() const;
    virtual ~Square()=default;
    virtual void isOnSquare(Player &Player, Game &game) =0; //pure virtual method

};
#endif
