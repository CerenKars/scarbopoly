#include "Square.h"

Square::Square( std::string name, int position) :  name_of_square{name} , position{position}{}
std::string Square::getName() const {return name_of_square; }
int Square::getPosition() const {return position; }
