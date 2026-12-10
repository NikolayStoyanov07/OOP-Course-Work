#include "Info.h"
#include <iostream>

void showInfo(Piece& piece) {
    std::cout << "Piece position: "
        << piece.getPosition() << '\n';
}

void showInfo(Player& player) {
    std::cout << "Player: "
        << player.getName()
        << ", pieces on board: "
        << player.getPiecesOnBoard()
        << '\n';
}