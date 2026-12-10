#include "Piece.h"

void Piece::activate(Color c, int p) {
    color = c;
    position = p;
    inGame = true;
}

void Piece::moveTo(int p) {
    position = p;
}

void Piece::remove() {
    inGame = false;
    position = -1;
}

Color Piece::getColor() const {
    return color;
}

int Piece::getPosition() const {
    return position;
}

bool Piece::isInGame() const {
    return inGame;
}