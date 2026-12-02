#include "Board.h"
#include "Square.h"
#include "SL.h"
#include "AA.h"
#include "Athletic.h" 
#include "Residence.h" 
#include "Building.h" 
#include "Board.h" 
#include "NonProperty.h" 
#include "TimsLine.h" 
#include "CollectOSAP.h" 
#include "GoToTims.h" 
#include "RaccoonRaid.h" 
#include "Tuition.h" 
#include "CoopFee.h" 
#include "SL.h" 
#include "AA.h" 
#include "Property.h"
#include "Player.h"
#include <iostream>
#include <vector>
#include <string>
#include <memory>

using namespace std;
//constructor
//we first create 40 squares, and have a map for each of the square - prop., non.property
//we chose vectors and maps as they are dynamic arrays
//collect OSAP is square 0, other indexes accordingly
Board::Board() : squares(40){
    //for properties
    squares[1]= std::make_unique<Building>("CH", 1, 40, "Heritage", 50, std::vector<int>{2,10,30,90,160,250});
    squares[3]= std::make_unique<Building>("HH",3, 60, "Heritage", 50, std::vector<int>{4,20,60,180,320,450});
    squares[6]= std::make_unique<Building>("LLB",6, 100, "Culture", 50, std::vector<int>{6,30,90,270,400,550});
    squares[8]= std::make_unique<Building>("DMG",8, 100, "Culture", 50, std::vector<int>{6,30,90,270,400,550});
    squares[9]= std::make_unique<Building>("ML",9, 120,"Culture", 50, std::vector<int>{8,40,100,300,450,600});
    squares[11]= std::make_unique<Building>("CF",11, 140, "Outdoors", 100, std::vector<int>{10,50,150,450,625,750});
    squares[13]= std::make_unique<Building>("UMG",13, 140, "Outdoors",100, std::vector<int>{10,50,150,450,625,750});
    squares[14]= std::make_unique<Building>("BD",14, 160, "Outdoors", 100, std::vector<int>{12,60,180,500,700,900});
    squares[16]= std::make_unique<Building>("HW",16, 180,"Core", 100, std::vector<int>{14,70,200,550,750,950});
    squares[18]= std::make_unique<Building>("BV",18, 180, "Core", 100, std::vector<int>{14,70,200,550,750,950});
    squares[19]= std::make_unique<Building>("AC",19, 200,"Core", 100, std::vector<int>{16,80,220,600,800,1000});
    squares[21]= std::make_unique<Building>("IC",21, 220, "Learning", 150, std::vector<int>{18,90,250,700,875,1050});
    squares[23]= std::make_unique<Building>("HL",23, 220, "Learning", 150, std::vector<int>{18,90,250,700,875,1050});
    squares[24]= std::make_unique<Building>("IA",24, 240,"Learning", 150, std::vector<int>{20,100,300,750,925,1100});
    squares[26]= std::make_unique<Building>("EV",26, 260, "North", 150, std::vector<int>{22,110,330,800,975,1150});
    squares[27]= std::make_unique<Building>("SY",27,260, "North",  150, std::vector<int>{22,110,330,800,975,1150});
    squares[29]= std::make_unique<Building>("ETP",29, 280, "North", 150, std::vector<int>{24,120,360,850,1025,1200});
    squares[31]= std::make_unique<Building>("IH",31, 300, "Community", 200, std::vector<int>{26,130,390,900,1100,1275});
    squares[32]= std::make_unique<Building>("KW",32, 300, "Community", 200, std::vector<int>{26,130,390,900,1100,1275});
    squares[34]= std::make_unique<Building>("AM",34, 320, "Community", 200, std::vector<int>{28,150,450,1000,1200,1400});
    squares[37]= std::make_unique<Building>("SW",37, 350, "Flagship", 200, std::vector<int>{35,175,500,1100,1300,1500});
    squares[39]= std::make_unique<Building>("MP",39, 400, "Flagship", 200, std::vector<int>{50,200,600,1400,1700,2000});


    squares[5]= std::make_unique<Residence>("JF",5,200);
    squares[15]=std::make_unique<Residence>("HC", 15,200);
    squares[25]=std::make_unique<Residence>("ASP", 25,200);
    squares[35]=std::make_unique<Residence>("KOA", 35,200);

    squares[12]=std::make_unique<Athletic>("AQ",12,150);
    squares[28]=std::make_unique<Athletic>("TC",28,150);

    //for non-properties
    //they are square , they have name and position fields, some have fee
    squares[0]=std::make_unique<CollectOSAP>("COLLECT OSAP",0);
    squares[2]=std::make_unique<SL>("SL",2);
    squares[4]=std::make_unique<Tuition>("TUITION",4,300);
    squares[7]=std::make_unique<AA>("ARTS & ADMIN",7);
    squares[10]=std::make_unique<TimsLine>("Tims Line",10,50);
    squares[17]=std::make_unique<SL>("SL",17);
    squares[20]=std::make_unique<RaccoonRaid>("Raccoon Raid", 20);
    squares[22]=std::make_unique<AA>("ARTS & ADMIN", 22);
    squares[30]=std::make_unique<GoToTims>("GO TO TIMS", 30);
    squares[33]=std::make_unique<SL>("SL", 33);
    squares[36]=std::make_unique<AA>("ARTS & ADMIN", 36);
    squares[38]=std::make_unique<CoopFee>("CO-OP FEE",38,150);
    
}

std::vector<std::unique_ptr<Square>> &Board::getSquare(){
    return squares;
}
Square *Board::getSquarePosition(int position){
    if(0<=position && position<40){
        return squares[position].get();
    }
    return nullptr;
}

Square *Board::getSquareName(const std::string &name_of_square){
    for(auto &temp:squares){
        if(temp && temp->getName()==name_of_square){
            return temp.get();
        }
    }
    return nullptr;
}
std::vector<Property*> Board::getProperties(){
    std::vector<Property*> properties;
    for(auto &temp:squares){
        Property *prop=dynamic_cast<Property*>(temp.get());
        if(prop){
            properties.push_back(prop);
        }
    }
    return properties;
}

Property *Board::findPropertyByName(const std::string &name) const{
    for(auto &temp:squares){
        Property *prop=dynamic_cast<Property*>(temp.get());
        if(prop && prop->getName()==name){  //property is also a square so will use that method
            return prop;
        }
    }
    return nullptr;
}

bool Board::blockHasImprovements(const std::string &block) const{
    //because only building has improvements
    if(block.empty() || block=="Residence" || block=="Athletic"){
        return false;
    }
    for(auto &temp:squares){
        Building *building=dynamic_cast<Building*>(temp.get());
        if(building && building->getMonopolyBlock()==block){ //look at the name of these methods
            if(building->getNumImprovements()>0){
                return true;
            }
        }
    }
    return false;
}

//this function is to cound how many monoply blocks a player owns from the specified block
int Board::numofOwnedMonopolyBlock(const Player *player, const std::string &block) const{
    if(player ==nullptr || block.empty()){
        return 0;
    }
    int total=0;
    for(auto &temp:squares){
        Building *building=dynamic_cast<Building*>(temp.get());
        if(building && building->getMonopolyBlock()==block && building->getOwner()==player){
            ++total;
        }
    }
    return total;
}

//this fnc. to be able to update the number of blocks a player has based on the name of the blocks
void Board::updateBlocksOwnedByPlayer(Player *player) const{
    if(player==nullptr){
        return;
    }
    std::vector<std::string> monopolyblocknames={"Heritage", "Culture", "Outdoors", "Core", "Learning","North","Community", "Flagship"};
   //for each of the block names we look if the player has them
   //if they have any property from this block we change the number in the map field of the player
    for(auto &temp:monopolyblocknames){
        player->setnumofbuildingblocks(temp, numofOwnedMonopolyBlock(player,temp));
    }
}

int Board::numofBuildingsforBlock(const std::string &block) const{
    if(block=="Heritage" || block=="Flagship"){
        return 2;
    }
    else if(block=="Culture" || block=="Outdoors"||block=="Core"|| block=="Learning"||block=="North"||block=="Community"){
        return 3;
    }
    return 0;
}

//helper functions for printing board

//this function returns the players in the current square
std::string Board::PlayerPieces(int pos, const std::vector<Player*> &players) const{
    std::string pieces;
    for(int x=0; x<static_cast<int>(players.size()); ++x){
        if(players[x] && players[x]->getPosition()==pos){
            pieces += players[x]->getPiece();
        }
    }
    return string_to_7length(pieces);
}

//this function is to split the word in lengths of 7 as that is the max width of square
std::string Board::string_to_7length (const std::string &name) const{
    if(static_cast<int>(name.size())>=7){
        return name.substr(0,7);  //found in cppreference, to take a substring strating from 0 with length 7
    }
    return name + std::string(7-static_cast<int>(name.size()), ' '); //found in cppreference - another way of the constructor - first size, then char
    //as we need rest to be filled with spaces
}



std::string Board::startLine(int pos) const{
    const Building *building=dynamic_cast<Building*>(squares[pos].get());
    if(building){
        return "       ";
    }
    const std::string &name=squares[pos]->getName();
    if(static_cast<int>(name.size()<=7)){
        return string_to_7length(name);
    }

    std::string::size_type space=name.rfind(' ',7); //found in cppreference rfind looks for the occurence from back and returns size_type
    if(space!=std::string::npos && space>0){
        return string_to_7length(name.substr(0,space));
    }
    return string_to_7length(name.substr(0,7));

}
//to return the first line - if there is improvements adds I
std::string Board::nameLine(int pos) const{
    Building *building=dynamic_cast<Building*>(squares[pos].get());
    if(building){
        int num_improvements= building->getNumImprovements();  //look at the fnc name
        if(num_improvements>0 && num_improvements<=5){
            std::string improvm(num_improvements,'I');
            return string_to_7length(improvm + std::string(7-num_improvements, '-'));
        }
        return "-------";
    }
    std::string name=squares[pos]->getName();
    if(static_cast<int>(name.size())<=7){
        return "       ";
    }
    std::string::size_type space=name.rfind(' ',7); //found in cppreference rfind looks for the occurence from back and returns size_type
    if(space!=std::string::npos && space>0){
        return string_to_7length(name.substr(space+1));
    }
    return string_to_7length(name.substr(7));
    
}


std::string Board::namenextLine(int pos) const{
    Building *building=dynamic_cast<Building*>(squares[pos].get());
    if(building){
        return string_to_7length(squares[pos]->getName());
    }
    return "       ";
}
void Board::printRow(std::ostream &out, int start, int end, int width, const std::vector<Player*> &players) const{
    for(int x=start; x!=end + width; x+=width){
        out<<"|"<<startLine(x);
    }
    out<<"|\n";
    for(int x=start; x!=end + width; x+=width){
        out<<"|"<<nameLine(x);
    }
    out<<"|\n";
    for(int x=start; x!=end + width; x+=width){
        out<<"|"<<namenextLine(x);
    }
    out<<"|\n";
    for(int x=start; x!=end + width; x+=width){
        out<<"|"<<PlayerPieces(x,players);
    }
    out<<"|\n";
    for(int x=start; x!=end + width; x+=width){
        out<<"|_______";
    }
    out<<"|\n";
}

std::string Board::printPlayerPieces(int position, std::vector<Player*> &players){
    std::string pieces;
    for(int x=0; x< static_cast<int>(players.size()); ++x){
        if(players[x] && players[x]->getPosition()==position){
            pieces+=players[x]->getPiece();
        }
    }
    return string_to_7length(pieces);
}

void Board::printmiddles(std::ostream &out,int lhs, int rhs, const std::vector<Player*> &players, const std::string &line1, const std::string &line2, const std::string &line3, const std::string &line4, const std::string &line5) const{
    out<<"|"<<startLine(lhs)<<"|"<<line1<<"|"<<startLine(rhs)<<"|\n";
    out<<"|"<<nameLine(lhs)<<"|"<<line2<<"|"<<nameLine(rhs)<<"|\n";
    out<<"|"<<namenextLine(lhs)<<"|"<<line3<<"|"<<namenextLine(rhs)<<"|\n";
    out<<"|"<<PlayerPieces(lhs,players)<<"|"<<line4<<"|"<<PlayerPieces(rhs,players)<<"|\n";
    out<<"|"<<"_______"<<"|"<<line5<<"|"<<"_______|\n";
}

//this is for the logo - as it is at the center and we have it as a vector
std::string Board::middleLogo(const std::string &name) const{
    if(static_cast<int>(name.size())>=71){
        return name.substr(0,71);
    }
    int total=71-static_cast<int>(name.size());
    int lhs=total/2;
    int rhs=total-lhs;
    return std::string(lhs,' ') + name + std::string(rhs, ' ');
}

void Board::print(std::ostream &out, const std::vector<std::unique_ptr<Player>> &players) const{
   
    std::vector<Player*> tempplayers;
    tempplayers.reserve(players.size());
    for(auto &temp:players){
        if(temp){
            tempplayers.push_back(temp.get());
        }
    }
    
    std::string space_in_between(71, ' ');
    const std::vector<std::string> game_logo={
        "____________________________________________________",
        "|                                                    |",
        "|  ###  ###  ##   ###  ###   ##  ###   ##  #    #  # |",
        "| #    #    #  #  #  # #  # #  # #  # #  # #    #  # |",
        "|  ##  #    ####  ###  ###  #  # ###  #  # #     ##  |",
        "|    # #    #  #  # #  #  # #  # #    #  # #     ##  |",
        "| ###   ### #  #  #  # ###   ##  #     ##  ####  ##  |",
        "|____________________________________________________|",};
    out<<std::string(89, '_')<<"\n";
    printRow(out,20,30,1,tempplayers);
    //at the top of the board there is squares from 20-30
    
    //middle parts with the logo
    printmiddles(out,19,31,tempplayers,space_in_between, space_in_between, space_in_between, space_in_between, space_in_between);
    printmiddles(out,18,32,tempplayers,space_in_between, space_in_between, space_in_between, space_in_between, space_in_between);
    printmiddles(out,17,33,tempplayers,space_in_between, space_in_between, space_in_between, space_in_between, space_in_between);
    
    //logo
    //as between positions 11-19 and 31-39 the center is space and logo is in between them 
    //the logo was between the on the left hand side HW which was in 16 and BD 14
    //and on the right hand side it was betweeen AM 34 and Arts and admin 36
    printmiddles(out,16,34,tempplayers,space_in_between, space_in_between, space_in_between, space_in_between, middleLogo(game_logo[0]));
    printmiddles(out,15,35,tempplayers,middleLogo(game_logo[1]), middleLogo(game_logo[2]), middleLogo(game_logo[3]), middleLogo(game_logo[4]),middleLogo(game_logo[5]) );
    printmiddles(out,14,36,tempplayers,middleLogo(game_logo[6]), middleLogo(game_logo[7]), space_in_between, space_in_between, space_in_between);
    printmiddles(out,13,37,tempplayers,space_in_between, space_in_between, space_in_between, space_in_between,space_in_between);
    printmiddles(out,12,38,tempplayers,space_in_between, space_in_between, space_in_between, space_in_between, space_in_between);
    out<<"|"<<startLine(11)<<"|"<<space_in_between<<"|"<<startLine(39)<<"|\n";
    out<<"|"<<nameLine(11)<<"|"<<space_in_between<<"|"<<nameLine(39)<<"|\n";
    out<<"|"<<namenextLine(11)<<"|"<<space_in_between<<"|"<<namenextLine(39)<<"|\n";
    out<<"|"<<PlayerPieces(11,tempplayers)<<"|"<<space_in_between<<"|"<<PlayerPieces(39,tempplayers)<<"|\n";
    out<<"|_______|";
    for(int x=0;x<10;++x){
        out<<"_______";
    }
    out<<"_|_______|";
    out<<"\n";
    printRow(out,10,0,-1,tempplayers);


}

//this is so that we can even print the board when we have no players i.e. the game did not start
void Board::print(std::ostream &out) const{
    std::vector<std::unique_ptr<Player>> players;
    print(out, players);
}

std::ostream &operator<<(std::ostream &out, const Board &board){
    board.print(out);
    return out;
} //really similar to a2-3 logic