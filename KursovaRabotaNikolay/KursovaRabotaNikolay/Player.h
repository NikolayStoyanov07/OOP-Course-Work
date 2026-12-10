#pragma once
#include <string>
#include "Piece.h"

class Player {
private:
    std::string name;
    Color color;
    Piece pieces[9];
    int piecesOnBoard;
    int piecesPlaced;

public:
    Player(const std::string& n, Color c);

    std::string getName() const;
    Color getColor() const;
    int getPiecesOnBoard() const;
    bool hasPiecesToPlace() const;

    bool placePiece(int position, Piece* board[]);

    Piece* findPiece(int position);

    bool movePiece(
        int from,
        int to,
        Piece* board[],
        const bool connections[24][24]
    );

    bool removePiece(int position, Piece* board[]);
};