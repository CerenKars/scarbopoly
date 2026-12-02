#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include "Controller.h"
#include "Game.h"
#include "Bank.h"
#include "Player.h"
#include "Subject.h"
#include "Board.h"
#include "Observer.h"
#include "Property.h"
#include "Square.h"
#include "Athletic.h"
#include "Residence.h"
#include "Building.h"
#include "NonProperty.h"
#include "TimsLine.h"
#include "CollectOSAP.h"
#include "GoToTims.h"
#include "RaccoonRaid.h"
#include "Tuition.h"
#include "CoopFee.h"
#include "SL.h"
#include "AA.h"
#include <ctime>
using namespace std;


// Your program must have the ability to process two command line arguments.
int main(int argc, char *argv[]) {
    //std::srand(static_cast<unsigned int>(std::time(nullptr)));
    Controller ctr;
    bool loaded = false;
    bool test = false;


    // Tries to read loading or testing after executable
    for (int i = 1; i < argc; i++) {
        string arg = argv[i];
        // looks for testing
        if (arg == "-testing") {
            test = true;
        }
        // looks for load + file we need to load
        else if (arg == "-load") {
            if (i + 1 < argc) {
                // returns when file doesn't exist
                string file= argv[++i];
                ifstream loadFile{file};
                if(!loadFile.is_open()){
                    cerr << file << " cannot be opened" << endl;
                    return 0;
                }
                istringstream iss{file};
                ctr.load(iss);
                loaded = true;
            }
            else {
                cerr << "Invalid. File is needed after -load." << endl;
                return 0;
            }
        }
    }
    // Creating a new game only if there isn't a loaded game
    if(!loaded) {
        int playerCount;
        string playerName;
        string playerPiece;
        // 1) user enters player count
        while(true) {
            cout << "WELCOME TO SCARBOPOLY :)" << endl;
            cout<< "Brought to you by C.M.S. GAMES"<<endl;
            cout << "Enter the amount of players (2-8): " << endl;
            string userPlayerInput;
            cin >> userPlayerInput;
            istringstream iss{userPlayerInput};
            // verifies player count (2-8 players, must be int)
            if (iss >> playerCount && playerCount >= 2 && playerCount <= 8) {
                break;
            }
            cerr << "Invalid Input. Please retry." << endl;
        }
        cout << "The player count is set to " << playerCount << endl;
        cin.ignore();
        
        // 2) user enters the individual players
        int count = 1;
        while (count <= playerCount) {
            cout << "Input player name: " << endl;
            while(getline(cin, playerName)) {
               
                if(playerName.empty()){
                    cout<<"Invalid name. Name cannot be empty."<<endl;
                }
                else if(playerName=="BANK"){
                    cout<<"Invalid name. Cannot have BANK as a name."<<endl;
                }
                else if(ctr.isPlayerExist(playerName)){
                    cout << "Invalid player already exists. Please choose another name." << endl;
                }
                else{
                    break;
                }
                cout << "Input player name: " << endl;
            }
            while(true){
                cout << "Choose a piece: " << endl;
                if(!getline(cin,playerPiece)){
                    break;
                }
                ctr.addPlayer(playerName,playerPiece);
                if(ctr.isPlayerExist(playerName)){
                    break;
                }
                
            }
            count++;
        }
    }
    ctr.printBoard(cout);
    // Regular command interpreter after loading/starting game
    string cmdLine;
    cout << "Enter a valid command: " << endl;
    cout << "If you don't know the commands input \"help\"" << endl;

    while (getline(cin, cmdLine)) {
        // return early when all but one person is left in the game
        int dice1;
        int dice2;
        string tradeName;
        string property1;
        string property2;
        int money1;
        int money2;
        string build;
        string newSave;
        string buyOrSell;
        //string playerName;
       
        // reads cmd given(roll can have more than 1 args)
        istringstream iss {cmdLine};
        string cmd;
        iss >> cmd; // reads first word
        if(cmd == "roll") {
            // if read 2 die in the line, rig the dice, otherwise normal dice
            if (test) {
                if (iss >> dice1) {
                    if (iss >> dice2) {
                        ctr.roll(dice1, dice2);
                        ctr.action();
                    } else {
                        cerr << "Invalid command for roll." << endl;
                    }
                } else {
                    ctr.roll();
                    ctr.action();
                    //cerr << "Invalid command for roll." << endl;
                }
            }
            else if (!test) {
                ctr.roll();
                ctr.action();
            }
        } else if (cmd == "next") {
            ctr.next();
        }else if (cmd == "trade") {
            if(!(iss>>tradeName>>property1>>property2)){
                cerr<<"Invalid input."<<endl;
            }
            else if(!ctr.isPlayerExist(tradeName)){
                cout<<"Invalid input. Player must exist to trade with" << endl;
            }
            else{
                //before we had a problem with parsing so we had to be sure about int and string
                string after_int;
                istringstream a1{property1};
                istringstream a2{property2};
                //if it is an int it will return true, if string false, so we can call trade fnc. accordingly
                //without any parsing problem
                bool int1=(a1>>money1) && !(a1>>after_int);
                bool int2=(a2>>money2) && !(a2>>after_int);
                if(!int1 && !int2){
                    ctr.trade(tradeName, property1, property2);
                }
                else if(!int1 && int2){
                    ctr.trade(tradeName,property1, money2);
                }
                else if(int1 && !int2){
                    ctr.trade(tradeName, money1, property2);
                }
                else{
                    ctr.trade(tradeName, money1,money2);
                }
            }
            // Must check if player actually exists
            
        } else if (cmd == "improve") {
            if (iss >> build >> buyOrSell && (buyOrSell == "buy" || buyOrSell == "sell")) {
                ctr.improve(build, buyOrSell);
            }
            else {
                cerr << "Invalid input. Must buy/sell improvements." << endl;
            }
        } else if (cmd == "mortgage") {
            if (iss >> build) {
                ctr.mortgage(build);
            }
            else {
                cerr << "Invalid input." << endl;
            }
        } else if (cmd == "unmortgage") {
            if(iss >> build) {
                ctr.unmortgage(build);
            }
            else {
                cerr << "Invalid input." << endl;;
            }
        } else if (cmd == "bankrupt") {
            ctr.bankrupt();
        } else if (cmd == "assets") {
            ctr.assets();
        } else if (cmd == "all") {
            ctr.all();
        } else if (cmd == "save") {
            if (iss >> newSave) {
                ctr.save(newSave);
            }
            else {
                cout << "Invalid. Name your save file." << endl;
            }
        } else if(cmd=="board"){
            ctr.printBoard(cout);
        }else if(cmd=="help"){
            cout<<"roll"<<endl;
            cout<<"next"<<endl;
            cout<<"trade <name> <give> <receive>"<<endl;
            cout<< "improve <property> buy/sell"<<endl;
            cout<<"mortgage <property>"<<endl;
            cout<<"unmortgage <property>"<<endl;
            cout<<"bankrupt"<<endl;
            cout<<"assets"<<endl;
            cout<<"all"<<endl;
            cout<<"save <filename>"<<endl;
            cout<<"board - to print the Game Board"<<endl;
            if(test){
                cout<<"cup - to increment Roll Up Rim Cups"<<endl;
            }
        }else if(test){
            if(cmd=="cup"){
                ctr.incrementRollCup();
            }
        }
        else {
            cerr << "Invalid command." << endl;
        }
        if (ctr.getEndGame()) {
            ctr.endGame();
            return 0;
        }
        cout << "What's your next move?" << endl;
    }
}