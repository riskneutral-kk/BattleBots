#include "agent.h"
#include "customLogger.h"
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <utility>

vector<tuple<int,int,int,int>> candidates;
/*
Possible moves for h = 0
r,c-1,0
r,c-1,1
r+1,c-1,1
r,c,1
r+1,c,1
r,c+1,0

Possible moves for h=1;

r-1,c,0
r-1,c,1
r-1,c+1,0
r,c,0
r,c+1,0
r+1,c,1

*/

// Below Function Creates all possibleCandidates for a given move that is just played;
vector<tuple<int,int,int,int>> makePossibleCandidates(int r,int c,int h){
    vector<tuple<int,int,int,int>> possibleCandidates;
    int w = 0;
    if(h==0){
        possibleCandidates.push_back({r,c-1,0,w});
        possibleCandidates.push_back({r,c-1,1,w});
        possibleCandidates.push_back({r+1,c-1,1,w});
        possibleCandidates.push_back({r,c,1,w});
        possibleCandidates.push_back({r+1,c,1,w});
        possibleCandidates.push_back({r,c+1,0,w});

    }else{
        possibleCandidates.push_back({r-1,c,1,w});
        possibleCandidates.push_back({r-1,c,0,w});
        possibleCandidates.push_back({r-1,c+1,0,w});
        possibleCandidates.push_back({r,c,0,w});
        possibleCandidates.push_back({r,c+1,0,w});
        possibleCandidates.push_back({r+1,c,1,w});
    }
    return possibleCandidates;
}





void Agent::init() { srand(time(NULL)); }

// Picks one random move, applies it via Controller, returns {requiresContinuation, move}
std::pair<bool, Move> makeMove(Controller &controller) {
    Log("Hi from makeMove function");
    Log(controller.getTimeMs());
    
    Board board = controller.getCurrentBoard();
    auto validMoves = board.getValidMoves();
    if (validMoves.empty()) {
        return {false, Move{0,0,true}}; // no moves to play
    }

    /*Implementation Here*/


    const Move &m = validMoves[rand() % validMoves.size()];
    bool cont = controller.makeMove(m);
    // log my move
    string logMessage = "Agent made move: " + to_string(m.row) + " " + to_string(m.col) + " " + to_string(m.isHorizontal);
    Log(logMessage);
    return {cont, m};
}

void Agent::run() {
    //play until the board is full or no moves remain.
    while (!controller->getCurrentBoard().isCompleted()) {
        while (true) {
            auto [requiresMoreMoves, move] = makeMove(*controller);
            if (!requiresMoreMoves || controller->getCurrentBoard().isCompleted()) break;
        }
        if (controller->getCurrentBoard().isCompleted()) {
            break;
        }
    }
}
