#pragma once
#include "Common.h"

class Piece {
private:
    Color color;
    int position;
    bool inGame;

public:
    Piece() : color(Color::White), position(-1), inGame(false) {}

    void activate(Color c, int p);
    void moveTo(int p);
    void remove();

    Color getColor() const;
    int getPosition() const;
    bool isInGame() const;
};