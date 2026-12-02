#include <string>
#include <iostream>
#include <cstdlib>
#include <vector>
#include <fstream>
#include <sstream>
#include <map>
#include <memory>
#include "Subject.h"
#include "Game.h"
#include "Player.h"
#include "Board.h"
#include "Bank.h"
#include "Property.h"
#include "Building.h"
#include "Residence.h"
#include "Athletic.h"
#include "Square.h"
#include "Tuition.h"
using namespace std;


//default constructors for board and bank and called.
//we start with 0 active rollRimCups
Game::Game() : capacity{8}, size{0}, numBankrupt{0}, players{}, currentPlayer{0}, numRollCups{0}, gameBoard{}, bank{}, rolled{false}, doubleRolls{0}, endGame{false}, dice1{0}, dice2{0} {}
//UPDATE CONSTRUCTOR
Game::Game(int size, std::vector<std::unique_ptr<Player>> &&players) : capacity{8}, size{size}, numBankrupt{0}, players{std::move(players)}, currentPlayer{0}, numRollCups{0}, gameBoard{}, bank{}, rolled{false}, doubleRolls{0}, endGame{false}, dice1{0}, dice2{0} {}

std::vector<Player*> Game::getPlayersInGame() const{
    std::vector<Player*> curplayers;
    for(auto &p:players){
        curplayers.push_back(p.get());
    }
    return curplayers;
}

bool Game::load(const string &filename){
    ifstream file{filename};
    if(!file){
        cerr<<"Can not open the file "<< filename<< ".\n";
        return false;
    }
    int numplayers=0;
    if(!(file >>numplayers) || numplayers<2 || numplayers>8){
        cerr<<"Number of players is not valid.\n";
        return false;
    }
    string lines;
    getline(file,lines);
    for(auto &temp:players){
        if(temp){
            dettach(temp.get());
        }
    }
    players.clear();
    numRollCups=0;
    //as we took care of invalid file cases now we can loop over the players
    for(int x=0;x<numplayers; ++x){
        string line;
        if(!getline(file,line)||line.empty()){
            cerr<<"No player information\n";
            return false;
        }
        istringstream iss{line};
        string name;
        char piece;
        int numcups=0;
        int money=0;
        int position=0;
        if(!(iss>> name>> piece>> numcups>> money>> position)){
            cerr<<"Invalid defined player.\n";
            return false;
        }
        auto player=std::make_unique<Player>(name,piece,money);
        player->setRollUpRimCup(numcups);
        player->setPosition(position);
        numRollCups+=numcups;

        if(position==10){ //so player in timsline
            int intims=0;
            if(iss>>intims && intims==1){
                int timturns=0;
                iss>>timturns;
                player->goToTims();
                player->setTimLineTurn(timturns);
            }
        }
        attach(player.get());
        players.push_back(std::move(player));
    }
        //as after the players the properties and the improvements are read
    string line2;
    while(getline(file,line2)){
        if(line2.empty()){
             continue;
        }
    
        istringstream iss{line2};
        string property;
        string owner;
        int numimprovement=0;
        if(!(iss>>property>>owner>>numimprovement)){
            cerr<<"Invalid defined properties.\n";
            return false;
        }
        Property *property_o=gameBoard.findPropertyByName(property);  //buna bak
        if(!property_o){
            cerr<<"This is a wrong property\n";
            return false;
        }
        property_o->setOwner(nullptr);
        property_o->setMortgaged(false);  //var mı bak
        if(Building *temp=dynamic_cast<Building*>(property_o)){
            temp->setNumImprovements(0);
        }//bak buna
        if(owner!="BANK"){
            Player *player_owner=nullptr;
            for(auto &it:players){
                if(it && it->getName()==owner){
                    player_owner=it.get();
                    break;
                }
            }
             if(!player_owner){
                cerr<<owner<<" is not a valid owner for property.\n";
                return false;
            }
            property_o->setOwner(player_owner);
            player_owner->addProperty(property_o);

            if(numimprovement<0){
                property_o->setMortgaged(true);
            }
            else if(Building *t=dynamic_cast<Building*>(property_o)){
                t->setNumImprovements(numimprovement);
            }
            
          }
        }
        
    for(auto &t:players){
        gameBoard.updateBlocksOwnedByPlayer(t.get());
        int numresidences=0;
         int numathletic=0;
        for(Property *p:t->getProperties()){
            if(dynamic_cast<Residence*>(p)){
                ++numresidences;
            }
            else if(dynamic_cast<Athletic*>(p)){
                ++numathletic;
            }
            
        }
        t->setnumResidence(numresidences);
        t->setnumAthletic(numathletic);
    }
        
    currentPlayer=0;
    rolled=false;
    doubleRolls=0;
    notifyObservers();
    return true;
    
}

void Game::end(){
    cout << "The winner is: " << players[0]->getName() << "!!!" << endl;
    cout << "Game over" << endl;
}


void Game::save(const string &fileName){
//should write to a file
    ofstream gameProgress{fileName};
    //ig we could actually call print on each property here. Instead of cout it should
    //write directly into the file.
    if(!gameProgress){
        cerr<<"Cannot open file "<<fileName<<" to save."<<endl;
        return;
    }
    gameProgress << size << endl;


    for(auto &p : players){
        gameProgress << p->getName() << " " << p->getPiece() << " " << p->getRollUpRimCup() << " " << p->getMoney() << " " << p->getPosition();
        if(p->getPosition() == 10){
            if(p->getInTims()){
                gameProgress << " 1 " <<  p->getTimLineTurn() << endl;
            }
            else{
                gameProgress << " 0 " << endl;
            }
        }
        gameProgress<<'\n';
    }
    vector<Property*> properties = gameBoard.getProperties();
    for(auto &p : properties){
        if(!p){
            continue;
        }
        if(Building *b=dynamic_cast<Building*>(p)){
            b->print(gameProgress);
        }
        else if(Residence *r=dynamic_cast<Residence *>(p)){
            r->print(gameProgress);
        }
        else if(Athletic *a=dynamic_cast<Athletic *>(p)){
            a->print(gameProgress);
        }
        //p->print(gameProgress);
        gameProgress<<endl;
    }  
}


void Game::roll(int d1, int d2){
    if(rolled){
        std::cout<<"Already rolled."<<endl;
        return;
    }
    Player *curPlayer= getCurrentPlayer();
    if(curPlayer==nullptr){
        return;
    }
    
    if(curPlayer->inDebt()){
        std::cout<<"You are in debt please deal with your debt."<<endl;
        rolled=false;
        return;
    }
    dice1=d1;
    dice2=d2;
    if(dice1<=0 || dice2<=0){
        std::cout<<"You rolled "<<dice1<<" and "<<dice2<< ". They must be nonnegative. Please roll again"<<std::endl;
        return;
    }
    std::cout<<"You rolled "<<dice1<<" and "<<dice2<< ". Sum of the dices rolled is: "<< dice1+dice2<<std::endl;
    //there are two cases for timsline
    //either they were in tims and rolled doubles or they rolled 3 doubles and send to timsline
    if(curPlayer->getInTims()){
        if(dice1==dice2){
            std::cout<<curPlayer->getName()<<" rolled doubles and left TimsLine.\n";
            curPlayer->leaveTims();
            rolled=true;
            doubleRolls=0;
            move(dice1+dice2);
            return;
        }
        int turn=curPlayer->getTimLineTurn() +1;
        curPlayer->setTimLineTurn(turn);
        doubleRolls=0;
        rolled=true;
        if(turn<3){
            std::cout<<curPlayer->getName()<<" did not roll doubles. This is your turn number "<< turn<<"\n";
        }
        else{
            std::cout<< curPlayer->getName()<<" did not roll doubles, must exit the TimsLine"<<std::endl;
        }
        notifyObservers();
        return;
    }
    //if the player was not in timsline but rolled third double
    if(dice1==dice2){
        ++doubleRolls;
        if(doubleRolls==3){
            std::cout<<curPlayer->getName()<<" rolled 3 times doubles and is now in TimsLine.\n";
            curPlayer->goToTims();
            doubleRolls=0;
            rolled=true;
            notifyObservers();
            return;
        }
        rolled=false;
        move(dice1+dice2);
        if(!curPlayer->getInTims()){
            std::cout<< "Rolled doubles. You must roll again"<<std::endl;
        }
        else{
            rolled=true;
            doubleRolls=0;
        }
        return;
    }
    
    doubleRolls=0;
    rolled=true;
    move(dice1+dice2);
}

//handles tim line and roll.
//single dice roll for now.
void Game::rollDice(){
    this->dice1 = rand() % 6 + 1;
    this->dice2 = rand() % 6 + 1;
}

void Game::roll(){
    rollDice();
    roll(this->dice1, this->dice2);
}

Player *Game::getCurrentPlayer(){
    if(players.empty()|| currentPlayer<0 || currentPlayer>= static_cast<int>(players.size())){
        return nullptr;
    }
    return players[currentPlayer].get();
}


//these are helpers to be able to handle the timsline cases
void Game::TimsLinePayment(){
    Player *current_player=getCurrentPlayer();
    if(!current_player){
        return;
    }
    if(!current_player->getInTims()){
        std::cout<<current_player->getName()<<" not in Tims Line\n";
        return;
    }
    if(rolled){//look at the name of the field
        std::cout<<"Already rolled dice.\n";
        return;
    }
    if(current_player->getMoney() <50){
        std::cout<<"You dont have enough money ($50) to make a payment for the Tims Line.\n";
        return;
    }
    current_player->payMoney(50);
    bank.addMoney(50);
    current_player->leaveTims();
    std::cout<<current_player->getName()<<" paid $50 and left Tims Line.\n";
}


void Game::TimsLineCupUsage(){
    Player *current_player=getCurrentPlayer();
    if(!current_player){
        return;
    }
    if(!current_player->getInTims()){
        std::cout<<current_player->getName()<<" not in Tims Line\n";
        return;
    }
    if(rolled){//look at the name of the field
        std::cout<<"Already rolled dice.\n";
        return;
    }
    if(current_player->getRollUpRimCup() <=0){
        std::cout<<"You dont have enough Roll Up Rim Cup to make a payment for the Tims Line.\n";
        return;
    }
    current_player->useRollUpRimCup();
    if(numRollCups>0){//look at name of field
        --numRollCups;
    }
    current_player->leaveTims();
    std::cout<<current_player->getName()<<" used Roll Up Rim Cup and left Tims Line.\n";
}


void Game::playerInTimsLine(int to_move, bool pay_with_cup){
    Player *curPlayer=getCurrentPlayer();
    if(curPlayer==nullptr|| !curPlayer->getInTims()){
        return;
    }
    if(pay_with_cup && curPlayer->getRollUpRimCup()>0){
        curPlayer->useRollUpRimCup();
        if(numRollCups>0){
            --numRollCups;
        }
        std::cout<<curPlayer->getName()<<" left the TimsLine by paying with Roll Rim Up Cup.\n";
    }
    else{
        if(curPlayer->getMoney()>=50){
            curPlayer->payMoney(50);
            bank.addMoney(50);
            std::cout<<curPlayer->getName()<<" left the TimsLine by paying $50.\n";
        }
        else{
            curPlayer->setDebt(50,nullptr);
            std::cout<< curPlayer->getName()<<" owed $50 to be able to leave the TimsLine.\n";
        }
        
    }
    curPlayer->leaveTims();
    if(to_move>0){
        move(to_move);
    }
    else{
        notifyObservers();
    }
}


bool Game::isValidPiece(char piece) const{
    std::string pieces_available="RBDPS$LH";
    return pieces_available.find(piece)!=std::string::npos;  //this is the output we will get if the piece is not valid

}

//to check if the piece is already taken by someone else
bool Game::findPiece(char piece) const{
    for(auto &temp:players){
        if(temp && temp->getPiece()==piece){
            return true;
        }
    }
    return false;
}

bool Game::isPlayerExist(const std::string &name) const{
    for(auto &p:players){
        if(p && p->getName()==name && p->getName()!="BANK"){
            return true;
        }
    }
    return false;
}

//changing player to player name.
void Game::addPlayer(const string &name, char piece){
    if(static_cast<int>(players.size())>=capacity){
        std::cout<<"Can not get any more players. In the game there is already "<< capacity<< " players.\n";
        return;
    }
    if(name.empty()){
        cerr<<"Invalid name (empty)\n";
        return;
    }
    if(name == "BANK"){
        cerr << "Invalid name. Player cannot name themself 'BANK'" << endl;
        return;
    }
    for(auto &player : players){
        if(player && player->getName() == name){
            cerr << "Name taken: " << name << ". Please choose a different name." << endl;
            return;
        }
    }

    if(!isValidPiece(piece)){
        
        return;
    }
    if(findPiece(piece)){
        
        return ;
    }


    players.push_back(std::make_unique<Player>(name, piece));
    size=static_cast<int>(players.size());  //we learned about these castings in tutorial
   
    attach(players.back().get());
}


//changing player object to player name
void Game::removePlayer(const string &name){
    for(auto it = players.begin(); it!=players.end();++it){
        if(*it && (*it)->getName() == name){
            dettach(it->get());
            players.erase(it);
            size=static_cast<int>(players.size());

            if(size == 1){
                endGame = true;
            }
            if(size==0){
                currentPlayer=0;
                endGame=true;
            }
            return;
        }
    }


    //otherwise name was not found
    cerr << "Player " << name << " does not exist." << endl;
    return;
}


void Game::next(){
    if(players.empty()){return; }
    Player *cur=getCurrentPlayer();
    if(cur ==nullptr){
        return;
    }
    if(cur->inDebt()){
        std::cout<<"You are in debt please deal with your debt."<<endl;
        //rolled=false;
        return;
    }
    if(cur->getInTims() && !rolled){
        int turn=cur->getTimLineTurn()+1;
        cur->setTimLineTurn(turn);
    }
    else if(!rolled){
        std::cout<<"Previous player's turn has not ended yet"<<std::endl;
        return;
    }
    doubleRolls = 0;
    rolled = false;
    currentPlayer= (currentPlayer +1) %static_cast<int>(players.size());
    //as we can not always increment it fully it has to be between 2-8
    std::cout<<"It is now "<<getCurrentPlayer()->getName()<<"'s turn to play."<<std::endl;
    notifyObservers();
}


void Game::assets(){
    Player *current=getCurrentPlayer();
    if(!current){
        return;
    }
    getCurrentPlayer()->assets();
}


//shouldn't work if player is deciding how to pay tuition
void Game::all(){
    for(auto &player:players){
        if(player){
            player->assets();
        }
    }
}


int Game::getCapacity() const{
    return capacity;
}
int Game::getSize() const{
    return size;
}
int Game::getBankrupt() const{
    return numBankrupt;
}


int Game::getNumRollCups() const{
    return numRollCups;
}


int Game::getDoubleRolls() const{
    return doubleRolls;
}

int Game::getDice1() const{
    return dice1;
}
int Game::getDice2() const{
    return dice2;
}

bool Game::getEndGame (){
    return endGame; //ask this
}


Bank &Game::getBank(){
    return bank;
}

Board &Game::getBoard(){
    return gameBoard;
}


void Game::auction(Property &property){
    if(players.empty()){
        return;
    }
    //crate the vector of pointers to players (these are the candidates for the auction)
    int currentBid = 0;
    vector<Player*> bidders;
    for(auto &player : players){
        bidders.emplace_back(&(*player));
    }

    while(bidders.size() > 1){
        for(auto it = bidders.begin();it!=bidders.end();){
            if(bidders.size() == 1){//added this check at the beginning of every players turn to bid in case they were the only ones left
                break;
            }
            char choice;
            cout << (*it)->getName() <<", Enter W if you would like to withdraw from the bid or R if you would like to raise the current bid: " << endl;
            cin >> choice;
            if(choice == 'W'){
                cout << (*it)->getName() << " has withdrawed from the auction." << endl;
                it = bidders.erase(it);
                if(bidders.size()==1){
                    break;
                }
            }
            else if(choice == 'R'){
                int newBid;
                cout << "Enter a bid: " << endl;
                cin >> newBid;
                 //when the most recent bid is greater than the amount of money player owns they must be withdrawed.
                
                if(newBid<=currentBid){
                    cerr<<"The new Bid is not high enough."<<endl;
                }
                
                if(currentBid > (*it)->getMoney()){
                    cerr << (*it)->getName() << " no longer has enough money to place a higher bid than the current one. withdrawed player." << endl;
                    it = bidders.erase(it);
                }
                //when a player tries bidding an amount larger than they own
                else if(newBid > (*it)->getMoney()){
                    cerr << (*it)->getName() << " does not have enough money to place a bid this high." << endl;
                    ++it;
                }
                else if(newBid > currentBid){
                    cout << "The bid is now " << newBid << endl;
                    currentBid = newBid;
                    ++it;
                }
                else{
                    ++it;
                }
            }
            else{
                cerr << "Invalid input, please enter either W or R" << endl;
            }
        }
        cin.ignore();
    }
    
    cout << bidders[0]->getName() << " won the auction and is now the owner of " << property.getName() << "!" << endl;

    bidders[0]->payMoney(currentBid);
    bank.addMoney(currentBid);
    removeUpdate(&property, getCurrentPlayer());
    property.setOwner(bidders[0]);
    bidders[0]->addProperty(&property);
    Update(&property, bidders[0]);
}


void Game::mortgage(const string &property){
    //does the building exist?
    Player *current=getCurrentPlayer();
    if(!current){
        return;
    }
    Square *s=gameBoard.getSquareName(property); //grab the square associated with the property name
    Property *prop = dynamic_cast<Property*>(s); //make sure its a valid property.
    if(!prop){
        cerr << "Property " << property<< " does not exist." << endl;
        return;
    }
    if(!prop->getOwner() || prop->getOwner() != current){
        cerr << current->getName()<< " does not have "<< property <<" as a property."<<endl;
        return;
    }
    if(prop->getMortgaged()){
        cerr << "This property is already mortgaged." << endl;
        return;
    }
    Building *b = dynamic_cast<Building*>(prop);

    if(b){
        if(b->getNumImprovements() >= 1){
            cerr << "Building improvements must be sold before it can be mortgaged." << endl;
            return;
        }
        b->setNumImprovements(-1);//when mortaged, building improvements should be set to -1
    }

    //at this point, all improvements must be sold.
    int halfCost = (prop->getPurchaseCost())/2;
    getCurrentPlayer()->addMoney(halfCost);
    bank.removeMoney(halfCost);
    prop->setMortgaged(true);
    cout << property << " is now mortgaged" << endl;

}


void Game::unmortgage(const string &property, const std::string &name){
     //does the building exist?
    Player *currentplayer=getCurrentPlayer();
    for(auto &player:players){
        if(player && player->getName()==name){
            currentplayer=player.get();
        }
    }
    
    if(!currentplayer){return; }

    Square *s=gameBoard.getSquareName(property);
    Property *prop = dynamic_cast<Property*>(s);
    if(!prop){
        cerr << "Property " << property << " does not exist." << endl;
        return;
    }
    if(!prop->getOwner() || prop->getOwner() !=currentplayer){
        cerr<< currentplayer->getName()<<" does not have "<<property<<" as a property."<<endl;
        return;
    }
    if(!(prop->getMortgaged())){
        cerr<< "This property is already unmortgaged."<<endl;
        return;
    }
    int payment=(prop->getPurchaseCost()) * 0.6;
    if(currentplayer->getMoney() <payment){
        cerr<< currentplayer->getName()<< " does not have enough money to unmortgage "<<property<<endl;
        return;
    }
    Building *b = dynamic_cast<Building*>(prop);
    if(!(b)){
        cerr << "Building " << b->getName() << " does not exist." << endl;
        return;
    }

    if(b->getNumImprovements() != -1){
        cerr << "This building is already unmortgaged." << endl;
        return;
    }
    b->setNumImprovements(0);
    currentplayer->payMoney(payment);
    bank.addMoney(payment);
    cout << property << " is now unmortgaged";
    //the following relates to unmortgage later
    if(prop->getUnmortLater()){
        currentplayer->payMoney(payment/6);//additional 10%
        bank.addMoney(payment/6);
        cout << " and since " << currentplayer->getName() << " decided to unmortgage later, they paid an additional 10%.";
        prop->setUnmortLater(false);
    }
    prop->setMortgaged(false);
    cout << '\n';

}


//game or board should have a map of every monopoly block and the number of buildings from that block
void Game::improve(const string &building){
    //does the building exist?
    Player *currentplayer=getCurrentPlayer();
    if(!currentplayer){return; }

    Building *b = dynamic_cast<Building*>(gameBoard.getSquareName(building));
    if(!(b)){
        cerr << "Building " << building << " does not exist." << endl;
        return;
    }
    if(!b->getOwner() || b->getOwner() !=currentplayer){
        cerr<< currentplayer->getName()<<" does not have "<<building<<" as a property."<<endl;
        return;
    }
///check if all properties of a monopoly are owned by the player
    if(gameBoard.numofOwnedMonopolyBlock(getCurrentPlayer(), b->getMonopolyBlock()) != gameBoard.numofBuildingsforBlock(b->getMonopolyBlock())){
        cerr << "Player does not own the monopoly. Building cannot be improved." << endl;
        return;
    }
    if(b->getNumImprovements() == -1){
        cerr << "This building is currently being mortgaged and cannot be improved." << endl;
        return;
    }
    else if(b->getNumImprovements() >= 5){
        cerr << "This building cannot be further improved. Maximum improvements reached." << endl;
        return;
    }
    
    int ImprovementCost = b->getImprovementCost();
    if(ImprovementCost >getCurrentPlayer()->getMoney()){
        cerr<<getCurrentPlayer()->getName()<<" does not have enough money to improve "<<building<<endl;
        return;
    }
    cout << "An improvement was bought for " << building << endl;
    b->increaseFee();//updates the tuitionFee and updates the number of improvmenets
    getCurrentPlayer()->payMoney(ImprovementCost);
    bank.addMoney(ImprovementCost);
    recalcTuition(getCurrentPlayer(), b);
    cout<<"The new Tuition Fee for "<<b->getName()<<" is now "<<b->getTuitionFee()<<"."<<endl;
}


void Game::unimprove(const string &building){
    //does the building exist?
    Player *currentplayer=getCurrentPlayer();
    if(!currentplayer){return; }

    Building *b = dynamic_cast<Building*>(gameBoard.getSquareName(building));
    if(!(b)){
        cerr << "Building " << building << " does not exist." << endl;
        return;
    }
    if(!b->getOwner() || b->getOwner() !=currentplayer){
        cerr<< currentplayer->getName()<<" does not have "<<building<<" as a property."<<endl;
        return;
    }
    if(b->getNumImprovements() <=0){
        cerr << "Building does not have any improvements. Cannot be unimproved." << endl;
        return;
    }
    cout << "An improvement from " << building << " was sold" << endl;
    b->decreaseFee();
    int gain = (b->getImprovementCost())/2;
    getCurrentPlayer()->addMoney(gain);
    bank.removeMoney(gain);
    recalcTuition(getCurrentPlayer(), b);
}


void Game::Update(Property *prop, Player *player){
    if(prop->getMortgaged()){       //the following are related to unmortgage later
        char choice;
        cout << "Enter U if you want to unmortgage now or L if you want to unmortgage later" << endl;
        cin >> choice;
        if(choice == 'U'){
            cout << player->getName() << " chose to unmortgage " << prop->getName() << " right now" << endl;
            unmortgage(prop->getName(), prop->getOwner()->getName());
            prop->setUnmortLater(false);//since they unmortgaged right now
        }
        else if(choice == 'L'){
            prop->setUnmortLater(true);//since they want to unmortgage later
            cout << player->getName() << " chose to unmortgage " << prop->getName() << " later" << endl;
        }
        else{
            cerr << "Invalid input. Please enter either U or L" << endl;
        }
        cin.ignore();
        
    }

    Building *building = dynamic_cast<Building *>(prop);
    if(building){
        int numInBlock = player->numBuildingsinBlock(building->getMonopolyBlock());
        player->setnumofbuildingblocks(building->getMonopolyBlock(), numInBlock+1);
        recalcTuition(player, building);
    }
    Athletic *athletic = dynamic_cast<Athletic *>(prop);
    if(athletic){
        int numAth = player->getnumAthletic();
        player->setnumAthletic(numAth+1);
    }
    Residence *residence = dynamic_cast<Residence *>(prop);
    if(residence){
        int numRes = player->getnumResidence();
        player->setnumResidence(numRes + 1);
    }
}

void Game::removeUpdate(Property *prop, Player *player){
    Building *building = dynamic_cast<Building *>(prop);
    if(building){
        int numInBlock = player->numBuildingsinBlock(building->getMonopolyBlock());
        player->setnumofbuildingblocks(building->getMonopolyBlock(), numInBlock-1);
        recalcTuition(player, building);
    }
    Athletic *athletic = dynamic_cast<Athletic *>(prop);
    if(athletic){
        int numAth = player->getnumAthletic();
        player->setnumAthletic(numAth-1);
    }
    Residence *residence = dynamic_cast<Residence *>(prop);
    if(residence){
        int numRes = player->getnumResidence();
        player->setnumResidence(numRes - 1);
    }
}

void Game::trade(const string &name, const string &property1, const string &property2){
    Player *currentplayer=getCurrentPlayer();
    if(!currentplayer){return; }
    if(name == getCurrentPlayer()->getName()){
        cerr << "Trade rejected. Player cannot trade with themselves." << endl;
        return;
    }
    Property *give = dynamic_cast<Property*>(gameBoard.getSquareName(property1));  //if what we passed cant be parsed as a property...
    Property *recieve = dynamic_cast<Property*>(gameBoard.getSquareName(property2));
    if(!(give) || !(recieve)){
        cerr << "Trade rejected. Either " << property1 << " or " << property2 << " does not exist." << endl;
        return;
    }
    Building *b1 = dynamic_cast<Building *>(give);
    Building *b2 = dynamic_cast<Building *>(recieve);
    if(b1 && b2){
        if(gameBoard.blockHasImprovements(b1->getMonopolyBlock()) || gameBoard.blockHasImprovements(b2->getMonopolyBlock())){
            cerr << "Trade rejected. All properties in the monopoly block must have no improvements." << endl;
            return;
        }
    }
    
    if( !give->getOwner() ||  !recieve->getOwner() || (give->getOwner()->getName() != getCurrentPlayer()->getName())  || (recieve->getOwner()->getName()!=name)){
        cerr << "Trade rejected. Make sure " << getCurrentPlayer()->getName() << " owns " << property1 << " and " << name << " owns " << property2 << "." << endl;
        return;
    }
    cout << "Trade accepted." << endl;
    for(auto &p:players){
        if(p->getName() == name){
            removeUpdate(give, getCurrentPlayer());//
            removeUpdate(recieve, p.get());//
            give->setOwner(p.get());
            recieve->setOwner(getCurrentPlayer());
            Update(give, p.get());//
            Update(recieve, currentplayer);//
            p->addProperty(give);
            getCurrentPlayer()->addProperty(recieve);
            p->removeProperty(recieve);
            getCurrentPlayer()->removeProperty(give);
            cout << property1 << " was given to " << p->getName() << " in return for " << property2 << endl;
            break;
        }
    }
}


//this time current offers MONEY for PROPERTY to NAME
void Game::trade(const string &name, int amount, const string &property){
    Player *currentplayer=getCurrentPlayer();
    if(!currentplayer){return; }
    if(name == getCurrentPlayer()->getName()){
        cerr << "Trade rejected. Player cannot trade properties and money with themselves." << endl;
        return;
    }
    if(amount<0){
        cerr<<"Trade rejected. Amount can not be negative."<<endl;
        return;
    }
    //property does not exist
    Property *recieve = dynamic_cast<Property*>(gameBoard.getSquareName(property));
    if(!(recieve)){
        cerr << "Trade rejected. " <<property << " does not exist." << endl;
        return;
    }
    Building *b = dynamic_cast<Building *>(recieve);
    //properties have improvements
    if(b && gameBoard.blockHasImprovements(b->getMonopolyBlock())){
        cerr << "Trade rejected. All properties in the monopoly block must have no improvements." << endl;
        return;
    }
    //player does not own the property
    if(!recieve->getOwner() || recieve->getOwner()->getName() != name){
        cerr << "Trade rejected. " << name << " does not own " << property<< "." << endl;
        return;
    }
    //currentplayer does not have enough money.
    if(getCurrentPlayer()->getMoney() < amount){
        cerr << "Trade rejected. " << getCurrentPlayer()->getName() << " does not have enough money." << endl;
        return;
    }
    //removee money
    cout << "Trade accepted." << endl;
    getCurrentPlayer()->payMoney(amount); //ask these were remove moeny
    for(auto &player : players){
        if(player->getName() == name){
            cout << "$" << amount << " was given to " << player->getName() << " in return for " << property << endl;
            player->addMoney(amount);
            removeUpdate(recieve, player.get());
            recieve->setOwner(getCurrentPlayer());//set the owner of the property to name
            Update(recieve, getCurrentPlayer());
            getCurrentPlayer()->addProperty(recieve);
            player->removeProperty(recieve);
            break;
        }
    }
}


//this time current offers PROPERTY for MONEY to NAME
void Game::trade(const string &name, const string &property, int amount){
    Player *currentplayer=getCurrentPlayer();
    if(!currentplayer){return; }
    if(name == getCurrentPlayer()->getName()){
        cerr << "Trade rejected. Player cannot trade properties and money with themselves." << endl;
        return;
    }
    if(amount<0){
        cerr<<"Trade rejected. Amount can not be negative."<<endl;
        return;
    }
    //property does not exist
    Property *give = dynamic_cast<Property*>(gameBoard.getSquareName(property));
    if(!(give)){
        cerr << "Trade rejected. " << property << " does not exist." << endl;
        return;
    }
    //properites have improvements
    Building *b = dynamic_cast<Building *>(give);
    if(b && gameBoard.blockHasImprovements(b->getMonopolyBlock())){
        cerr << "Trade rejected. All properties in the monopoly block must have no improvements." << endl;
        return;
    }
    //player does not own the property
    if(!give->getOwner() || give->getOwner()->getName() != getCurrentPlayer()->getName()){
        cerr << "Trade rejected. " << getCurrentPlayer()->getName() << " does not own " << property<< "." << endl;
        return;
    }
    //check that name has enough money
    for(auto &player : players){
        if(player->getName() == name){
            if(player->getMoney() < amount){
                cerr << "Trade rejected. " << name << " does not have enough money." << endl;
                return;
            }
            cout << "Trade accepted. " << property << " was given to " << player->getName() << " in return for $" << amount << endl;
            removeUpdate(give, getCurrentPlayer());
            give->setOwner(player.get());//set the owner of the property to name
            player->payMoney(amount);//add the money
            getCurrentPlayer()->addMoney(amount);
            Update(give, player.get());
            player->addProperty(give);
            getCurrentPlayer()->removeProperty(give);
            return;
        }
    }
}


void Game::trade(const string &name, int amount1, int amount2){
    cerr << "Trade rejected. Money cannot be traded for money. Please try again." << endl;
    return;
}


void Game::addRollUpRimCup(){
    if(numRollCups+1<=4){
        numRollCups++;
        getCurrentPlayer()->addRollUpRimCup();
    }

    if(numRollCups> 4){
        cerr << "No more roll up cups available." << endl;
        return;
    }
}


void Game::useRollUpRimCup(){
    if(numRollCups==0){
        cerr << "There are no active roll up cups available at the moment." << endl;
        return;
    }
    numRollCups--;
}


void Game::move(int steps){
    Player *current=getCurrentPlayer();
    if(!current){return; }
    int curPosition = getCurrentPlayer()->getPosition();
    getCurrentPlayer()->setPosition(curPosition + steps);
    int newPosition=getCurrentPlayer()->getPosition();//
    if(steps>0 && curPosition+steps>40){//as it says if it also passes of collectosap
        std::cout<<"You passed over Collect OSAP. You earned $200."<<std::endl;
        current->addMoney(200);
        bank.removeMoney(200);
    }//
    Square * sq = dynamic_cast<Square*>(gameBoard.getSquarePosition(newPosition));
    if(sq){
        sq->isOnSquare(*getCurrentPlayer(), *this);
    }
    notifyObservers();
}


////////
//this function can only be called if player must pay more money than they currently have
//2 cases: owe the bank vs owe a person
void Game::bankrupt(){
    Player *current=getCurrentPlayer();
    if(!current){return; }

    if(!(getCurrentPlayer()->inDebt())){
        cerr << "Bankruptcy cannot be claimed. " << getCurrentPlayer()->getName() << " has more money than owed." << endl;
        return;
    }
    //so the thing is we need to update when the player actually has more OWED money than they OWN
     if(!(getCurrentPlayer()->inDebt())){
        cerr << "Bankruptcy cannot be claimed. " << getCurrentPlayer()->getName() << " has more money than owed." << endl;
        return;
    }

    int numrolls = getCurrentPlayer()->getRollUpRimCup();
    vector<Property*> properties = getCurrentPlayer()->getProperties();
    //owe to someone case
    //////deal with mortgage
    if(getCurrentPlayer()->oweToSomeone()){
        Player *owed = getCurrentPlayer()->getPersonOwed();
        getCurrentPlayer()->transferMoney(*owed, getCurrentPlayer()->getMoney());
        for(int i=0;i<numrolls;++i){
            owed->addRollUpRimCup();
            getCurrentPlayer()->useRollUpRimCup();
        }
        for(auto &p: properties){
           p->setOwner(owed);
            Update(p, owed);
            owed->addProperty(p);
            getCurrentPlayer()->removeProperty(p);
            Building *b = dynamic_cast<Building *>(p);
            if(b){
                recalcTuition(owed, b);
            }
        }
        cout << owed->getName() << " has receieved all the assets of " << getCurrentPlayer()->getName() << endl;
    }
    //they dont owe a person. They owe the bank.
    else{
        bank.addMoney(getCurrentPlayer()->getMoney());
        for(int i=0;i<numrolls;++i){
            getCurrentPlayer()->useRollUpRimCup();
            this->useRollUpRimCup();
        }
        for(auto &p:properties){
            p->setOwner(nullptr);
            Building *b = dynamic_cast<Building *>(p);
            if(b && b->getMortgaged()){
                b->setNumImprovements(0);
            }
            p->setMortgaged(false);
        }
        cout<<"All of "<<getCurrentPlayer()->getName()<<"'s assets were dissolved."<<endl;
    }
    numBankrupt++;
    cout << getCurrentPlayer()->getName() << " is no longer in the game" << endl;
    removePlayer(getCurrentPlayer()->getName());
    

}


void Game::buyProperty(const string &property){
    Player *current=getCurrentPlayer();
    if(!current){
        return; 
    }
    //property does not exist
    Property *prop = dynamic_cast<Property*>(gameBoard.getSquareName(property));
    if(!(prop)){
        cerr << "Property " <<property << " does not exist." << endl;
        return;
    }
    if(prop->getPurchaseCost() > getCurrentPlayer()->getMoney()){
        cerr << getCurrentPlayer()->getName() << " does not have enough money to purchase " << property << "." << endl;
        return;
    }
    cout << "Congratulations! " << getCurrentPlayer()->getName()<< " is now the owner of " << property << endl;
    prop->setOwner(getCurrentPlayer());//sets the ownership
    //handles the transactions
    getCurrentPlayer()->payMoney(prop->getPurchaseCost());
    bank.addMoney(prop->getPurchaseCost());
    //now update monopoly block info.
    Update(prop, getCurrentPlayer());
    getCurrentPlayer()->addProperty(prop);
    notifyObservers();
}


void Game::recalcTuition( Player *player,Building *building){
    if(building==nullptr){
        return;
    }
    
    vector<Property*> properties = gameBoard.getProperties();
    if(gameBoard.numofOwnedMonopolyBlock(player, building->getMonopolyBlock()) == gameBoard.numofBuildingsforBlock(building->getMonopolyBlock())){
        //loop through all the buildings from that Monopoly
        for(auto& p: properties){
            Building *b = dynamic_cast<Building*>(p);
                if(b && b->getMonopolyBlock() == building->getMonopolyBlock() && b->getNumImprovements() == 0 && b->getTuitionFee() != 2*b->getInitialFee()){
                    b->setTuitionFee(2 * b->getInitialFee());
                }
        }
    }
    //loss of a building from a monopoly
    else{
        for(auto& p: properties){
            Building * b = dynamic_cast<Building *>(p);
            if(b && b->getMonopolyBlock() == building->getMonopolyBlock() && b->getNumImprovements() == 0 && b->getTuitionFee() == 2*b->getInitialFee()){
                b->setTuitionFee(b->getInitialFee());
            }
        }


    }
}

void Game::playerInTuitionSquare(bool pay_by_total_worth){
    Player *curPlayer=getCurrentPlayer();
    if(curPlayer==nullptr || !curPlayer->getinTuition()){
        return;
    }
    Tuition *tuition=dynamic_cast<Tuition*>(gameBoard.getSquarePosition(curPlayer->getPosition()));
    int payment1 = tuition ? tuition->getFee() : 300;
    int payment2= pay_by_total_worth ? (curPlayer->playersTotalWorth()/10) : payment1;
    if(curPlayer->getMoney()>=payment2){
        curPlayer->payMoney(payment2);
        bank.addMoney(payment2);
        curPlayer->leaveTuition();
        std::cout<<curPlayer->getName()<< " left The Tuition and payed $"<< payment2<<"\n";
    }
    else{
        curPlayer->setDebt(payment2,nullptr);
        std::cout<< curPlayer->getName()<<"has to pay $"<<payment2<< " to the Bank, or can declare banktruptcy.\n";
    }
    notifyObservers();
}

void Game::printBoard(std::ostream &out) const{
    gameBoard.print(out,players);
}


void Game::playerOnSquare(){
    auto &every_square=gameBoard.getSquare();
    int position=getCurrentPlayer()->getPosition();
    if(position>=static_cast<int>(every_square.size())){
        return;
    }
    Square *square=every_square[position].get();
    if(square){
        square->isOnSquare(*getCurrentPlayer(), *this);
    }
}

void Game::incrementRollCup(){
    this->addRollUpRimCup();
}
