#ifndef SUBJECT_H
#define SUBJECT_H
#include "Observer.h"
#include <vector>

class Subject{
    std::vector<Observer*> observers;
public:
    Subject();
    virtual ~Subject()=0;
    void attach(Observer *o);
    void dettach(Observer *o);
    void notifyObservers();
};

#endif
