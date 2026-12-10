#pragma once
#include "HumanPlayer.h"
#include "GameBoard.h"

class Game {
private:
    HumanPlayer player1;
    HumanPlayer player2;

    HumanPlayer* current;
    HumanPlayer* opponent;

    GameBoard board;

    int readPosition();

    void switchPlayers();

    void capturePiece();

    void playTurn();

public:
    Game();

    void start();
};