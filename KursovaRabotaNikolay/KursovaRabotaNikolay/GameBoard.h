#pragma once
#include <string>
#include "Piece.h"
#include "Player.h"

class GameBoard {
private:
    Piece* cells[24];
    bool connections[24][24];

    const std::string labels[24] = {
        "a1", "d1", "g1", "g4",
        "g7", "d7", "a7", "a4",
        "b2", "d2", "f2", "f4",
        "f6", "d6", "b6", "b4",
        "c3", "d3", "e3", "e4",
        "e5", "d5", "c5", "c4"
    };

    const int mills[16][3] = {
        {0,1,2}, {2,3,4}, {4,5,6}, {6,7,0},
        {8,9,10}, {10,11,12}, {12,13,14}, {14,15,8},
        {16,17,18}, {18,19,20}, {20,21,22}, {22,23,16},
        {1,9,17}, {3,11,19}, {5,13,21}, {7,15,23}
    };

public:
    GameBoard();

    Piece** getCells();

    const bool(*getConnections() const)[24];

    int positionFromText(std::string text) const;

    bool isMill(int position) const;

    bool canCapture(
        int position,
        Color opponentColor
    ) const;

    bool hasLegalMove(const Player& player) const;

    void print() const;
};