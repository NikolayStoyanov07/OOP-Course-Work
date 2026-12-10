#include "Player.h"

Player::Player(const std::string& n, Color c)
    : name(n), color(c), piecesOnBoard(0), piecesPlaced(0) {}

std::string Player::getName() const {
    return name;
}

Color Player::getColor() const {
    return color;
}

int Player::getPiecesOnBoard() const {
    return piecesOnBoard;
}

bool Player::hasPiecesToPlace() const {
    return piecesPlaced < 9;
}

bool Player::placePiece(int position, Piece* board[]) {
    if (!hasPiecesToPlace() || board[position] != nullptr)
        return false;

    pieces[piecesPlaced].activate(color, position);
    board[position] = &pieces[piecesPlaced];

    ++piecesPlaced;
    ++piecesOnBoard;

    return true;
}

Piece* Player::findPiece(int position) {
    for (int i = 0; i < 9; ++i) {
        if (pieces[i].isInGame() &&
            pieces[i].getPosition() == position) {
            return &pieces[i];
        }
    }

    return nullptr;
}

bool Player::movePiece(
    int from,
    int to,
    Piece* board[],
    const bool connections[24][24]
) {
    Piece* piece = findPiece(from);

    if (piece == nullptr || board[to] != nullptr)
        return false;

    if (piecesOnBoard > 3 && !connections[from][to])
        return false;

    board[from] = nullptr;
    board[to] = piece;

    piece->moveTo(to);

    return true;
}

bool Player::removePiece(int position, Piece* board[]) {
    Piece* piece = findPiece(position);

    if (piece == nullptr)
        return false;

    piece->remove();
    board[position] = nullptr;

    --piecesOnBoard;

    return true;
}