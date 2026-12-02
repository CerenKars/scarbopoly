#include "Subject.h"
#include "Observer.h"
#include <vector>

Subject::Subject() {}
Subject::~Subject() {}
void Subject::attach(Observer *o){
    if(o){
        observers.push_back(o);
    }
}
void Subject::dettach(Observer *o){
    for(auto it=observers.begin();it!=observers.end();++it){
        if(*it==o){
            observers.erase(it);
            break;
        }
    }
}
void Subject::notifyObservers(){
    for(auto *o:observers){
        if(o){
            o->notify();
        }
    }
}