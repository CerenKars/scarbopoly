#include "Controller.h"
#include "Game.h"
#include "Property.h"
#include "Building.h"
#include <iostream>
#include <string>
using namespace std;


Controller::Controller() : game{std::make_unique<Game>()}, test{false}, rolled{false} {}


Controller::~Controller() {}


// rolls dice normally
void Controller::roll() {
    game->roll();
}


// rolls rigged die
void Controller::roll(int dice1, int dice2) {
    game->roll(dice1, dice2);
}


// Goes to the next player
void Controller::next() {
    game->next();
    action();
}


// 4 Trade overrload functions
void Controller::trade(const string &name, const string &prop1, const string &prop2) {
    game->trade(name, prop1, prop2);
}
void Controller::trade(const string &name, int money1, const string &prop1) {
    game->trade(name, money1, prop1);
}
void Controller::trade(const string &name, const string &prop1, int money1) {
    game->trade(name, prop1, money1);
}
void Controller::trade(const string &name, int money1, int money2) {
    game->trade(name, money1, money2);
}


// improves property
void Controller::improve(const string &build, const string &buyOrSell) {
    if (buyOrSell == "buy") {
        game->improve(build);
    }
    else {
        game->unimprove(build);
    }
}


// mortgages
void Controller::mortgage(const string &build) {
    game->mortgage(build);
}


// unmortgages
void Controller::unmortgage(const string &build) {
    Property *p= dynamic_cast<Property*>(game->getBoard().getSquareName(build));
    if(p && p->getOwner()){
        game->unmortgage(build, p->getOwner()->getName());
    }
    else{
        std::cout<<"You dont own this property. You can not unmortgage."<<std::endl;
    }
}


// sets player as bankrupt if applicable
void Controller::bankrupt() {
    game->bankrupt();
}


// prints assets of current player
void Controller::assets() {
    game->assets();
}


// print assets of all players
void Controller::all() {
    game->all();
}


// saves the current game
void Controller::save(const string &filename) {
    game->save(filename);
}

bool Controller::isValidPiece(char piece) const{
    return game->isValidPiece(piece);
}

bool Controller::findPiece(char piece) const{
    return game->findPiece(piece);
}
bool Controller::isPlayerExist(const string &name) const{
    return game->isPlayerExist(name);
}

void Controller::addPlayer(const string &name, const string &piece) {
    std::string playerPiece=piece;
    while(true){
        if(name.empty()){
            cerr<<"Invalid name (empty)"<<endl;
            return;
        }
        if(name == "BANK"){
            cerr << "Invalid name. Player cannot name themself 'BANK'" << endl;
            return;
        }
        if(playerPiece.size()!=1){
            cerr<<"Piece must be a single character. Please choose from following: RBDPS$LH"<<endl;
            return;
        }
        if(!isValidPiece(playerPiece[0])){
            std::cerr<<"Invalid piece: "<<playerPiece<<". Please choose a piece from the following: RBDPS$LH\n";
            return;
        }
        if(findPiece(playerPiece[0])){
            std::cerr<<"Piece already is chosen by another player. Please choose a piece from the following: RBDPS$LH\n";
            return;
        }
        else{
            break;
        }
        std::cout<<"Choose a piece: "<<std::endl;
        if(!getline(cin,playerPiece)){
            return;
        }
    }
    game->addPlayer(name, playerPiece[0]);
}

void Controller::endGame() {
    game->end();
}
bool Controller::getEndGame() const{
    return game->getEndGame();
}


int Controller::getNumPlayers() const{
    return game->getSize();
}

void Controller::printBoard(std::ostream &out) const{
    game->printBoard(out);
}

void Controller::playerOnSquare(){
    game->playerOnSquare();
}

void Controller::incrementRollCup(){
    game->incrementRollCup();
}

void Controller::load(istream &in) {
    string file;
    if(!(in>>file)){
        cerr << "You did not enter a file name.\n";
        return;
    }
    if(!game){
        return;
    }
    if(!game->load(file)){
        cerr << "Couldnt load the game\n";
    }
}

void Controller::debt() {
    string input;
    Player *p = game->getCurrentPlayer();
    if (p == nullptr) {
        return;
    }
    if(p->inDebt()) {
        cout << "Oh no! You owe more money than you own! Select an option to how you want to proceed: " << endl;
        cout << "1. Mortgage properties" << endl;
        cout << "2. Sell your improvements" << endl;
        cout << "3. Trade your properties for money" << endl;
        cout << "4. Apply for bankruptcy" << endl;
        while (getline(cin, input)) {
            if (input == "1") {
                cout << "Please type mortgage <building>" << endl;
                return;
            }
            else if (input == "2") {
                cout << "Please type improve <building> sell" << endl;
                return;
            }
            else if (input == "3") {
                cout << "Please type trade <name> <property> <money>" << endl;
                return;
            }
            else if (input == "4") {
                game->bankrupt();
                return;
            }
            else {
                cout << "Invalid option. Please choose 1, 2, 3, or 4" << endl;
            }
        }
    }
}


// to handle the stuff for game we need to give choice to user for timsLine, auction, tuition, and buy
void Controller::action() {
    // 1) If we are in Tims line
    string input;
    Player *p = game->getCurrentPlayer();
    if (p == nullptr) {
        return;
    }
    if(p->inDebt()) {
        debt();
        return;
    }
    // 1) If we are in Tims line
    if(p->getInTims()) {
        // may need to use square method
        
        int dice1 = game->getDice1();
        int dice2 = game->getDice2();
        // Loops for input
        
        if(p->getTimLineTurn() >= 2) {
            cout << "This is your 3rd turn at Tims, you must leave with option 1 (cups) or 2 (pay $50)" << endl;
            cout << "1. Use a roll up cup to exit Tims" << endl;
            cout << "2. Pay 50$ to exit Tims" << endl;
            if(p->getRollUpRimCup()>0||p->getMoney()>=50){
                while (getline(cin, input)) {
                    if (input == "1") {
                    // player uses a cup
                        if (p->getRollUpRimCup() > 0) {
                            game->playerInTimsLine(dice1+dice2, true);
                            return;
                        }
                        cout << "You don't have enough cups!" << endl;
                    }
                    else if (input == "2") {
                        if (p->getMoney() >= 50) {
                            game->playerInTimsLine(dice1+dice2, false);
                            return;
                        }
                        cout << "You don't have enough money!" << endl;
                    }
                    else {
                        cout << "Invalid choice. Please choose 1, or 2." << endl;
                    }
                }
            }
            else {
                cout << "You have no money or roll up rims to get out of Tims!" << endl;
                cout << "Please mortgage properties, sell improvements, trade or apply for bankruptcy." << endl;
                //game->playerInTimsLine(dice1+dice2,false);
            }
            return;
        }
        cout << "Insert 1, 2, or 3 to continue: " << endl;
        cout << "1. Use a roll up cup to exit Tims" << endl;
        cout << "2. Pay 50$ to exit Tims" << endl;
        cout << "3. Skip your turn" << endl;
        cout << "After 3 turns at Tims, you must exit" << endl;
        if(p->getRollUpRimCup() > 0 || p->getMoney() >= 50) {
            while(getline(cin, input)) {
                if (input == "1") {
                    // player uses a cup
                    if (p->getRollUpRimCup() > 0) {
                        game->playerInTimsLine(0, true);
                        return;
                    }
                    cout << "You don't have enough cups!" << endl;
                }
                else if (input == "2") {
                    // player uses money
                    if (p->getMoney() >= 50) {
                        game->playerInTimsLine(0, false);
                        return;
                    }
                    cout << "You don't have enough money!" << endl;
                }
                else if (input == "3") {
                    // if we reached 3 tim turns
                    // haven't reached 3 tim turns yet
                    return;
                }
                else {
                    cout << "Invalid choice. Please choose 1, 2, or 3." << endl;
                }
            }
        }
        else {
            cout << "You have no money or roll up rims to get out of Tims!" << endl;
            cout << "Please mortgage properties, sell improvements, trade or apply for bankruptcy." << endl;
        }
        return;
    }
    // 2) Tuition
    if (p->getinTuition()) {
        //game->getBoard().getSquareName("TUITION")->isOnSquare(*p, *game);
        cout << "Insert 1 or 2 to continue: " << endl;
        cout << "1. Pay 10"<<"%"<<" of your total worth" << endl;
        cout << "2. Pay 300$ of your tuition" << endl;
        while (getline(cin, input)) {
            // player chooses to pay 10%
            if (input == "1") {
                game->playerInTuitionSquare(true);
                return;
            }
            // player chooses to pay 300
            else if (input == "2") {
                game->playerInTuitionSquare(false);
                return;
            }
            else {
                cout << "Invalid choice. Please choose 1 or 2." << endl;
            }
        }
        p->leaveTuition(); //
        // if paying makes player in debt, must to following objections
        if (p->inDebt()) {
            debt();
            return;
        }
    }


    // 3) Buying property (2 cases: we buy OR don't buy -> auction)
    int position = p->getPosition();
    Square *curSquare = game->getBoard().getSquarePosition(position);
    // if the square actually exists we can buy/auction
    if (curSquare != nullptr) {
        vector<Property*> properties = game->getBoard().getProperties();
        Property *propertyFound = nullptr;
        for (auto &prop : properties) {
            // property appears in the list of properties
            if (prop->getName() == curSquare->getName()) {
                propertyFound = prop;
                break;
            }
        }
        // regular choice based code where we loop the options
        if (propertyFound != nullptr && propertyFound->getOwner() == nullptr) {
            cout << "Select an option for buying or auctioning " << curSquare->getName() << " for " << propertyFound->getPurchaseCost() << "$" << endl;
            cout << "1. Buy the property" << endl;
            cout << "2. Auction the property" << endl;
            while(getline(cin, input)) {
                if (input == "1") {
                    game->buyProperty(curSquare->getName());
                    return;
                }
                else if (input == "2") {
                    game->auction(*propertyFound);
                    return;
                }
                else {
                    cout << "Invalid option. Please choose 1 or 2." << endl;
                }
            }
        }
    }
}