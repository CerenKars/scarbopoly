#ifndef NONPROPERTY_H
#define NONPROPERTY_H
#include "Square.h"
#include <iostream>
//based on our uml nonproperties have inheritence with square

class NonProperty: public Square{
public:
    NonProperty(std::string name_of_square, int position);
    virtual ~NonProperty()=default;
};

#endif
