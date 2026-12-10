#include "GameBoard.h"

#include <iostream>
#include <algorithm>
#include <cctype>

using namespace std;

GameBoard::GameBoard() {
    for (int i = 0; i < 24; ++i) {
        cells[i] = nullptr;

        for (int j = 0; j < 24; ++j)
            connections[i][j] = false;
    }

    const int edges[32][2] = {
        {0,1},{1,2},{2,3},{3,4},
        {4,5},{5,6},{6,7},{7,0},

        {8,9},{9,10},{10,11},{11,12},
        {12,13},{13,14},{14,15},{15,8},

        {16,17},{17,18},{18,19},{19,20},
        {20,21},{21,22},{22,23},{23,16},

        {1,9},{9,17},{3,11},{11,19},
        {5,13},{13,21},{7,15},{15,23}
    };

    for (int i = 0; i < 32; ++i) {
        int a = edges[i][0];
        int b = edges[i][1];

        connections[a][b] = true;
        connections[b][a] = true;
    }
}

Piece** GameBoard::getCells() {
    return cells;
}

const bool(*GameBoard::getConnections() const)[24]{
    return connections;
}

int GameBoard::positionFromText(string text) const {
    if (text.size() != 2)
        return -1;

    text[0] = static_cast<char>(
        tolower(static_cast<unsigned char>(text[0]))
        );

    for (int i = 0; i < 24; ++i) {
        if (labels[i] == text)
            return i;
    }

    return -1;
}

bool GameBoard::isMill(int position) const {
    if (position < 0 || position >= 24 ||
        cells[position] == nullptr)
        return false;

    Color color = cells[position]->getColor();

    for (int i = 0; i < 16; ++i) {
        bool contains = false;
        bool complete = true;

        for (int j = 0; j < 3; ++j) {
            int p = mills[i][j];

            if (p == position)
                contains = true;

            if (cells[p] == nullptr ||
                cells[p]->getColor() != color)
                complete = false;
        }

        if (contains && complete)
            return true;
    }

    return false;
}

bool GameBoard::canCapture(
    int position,
    Color opponentColor
) const {
    if (position < 0 || position >= 24 ||
        cells[position] == nullptr ||
        cells[position]->getColor() != opponentColor)
        return false;

    if (!isMill(position))
        return true;

    for (int i = 0; i < 24; ++i) {
        if (cells[i] != nullptr &&
            cells[i]->getColor() == opponentColor &&
            !isMill(i))
            return false;
    }

    return true;
}

bool GameBoard::hasLegalMove(const Player& player) const {
    if (player.getPiecesOnBoard() == 3) {
        for (int i = 0; i < 24; ++i) {
            if (cells[i] == nullptr)
                return true;
        }

        return false;
    }

    for (int i = 0; i < 24; ++i) {
        if (cells[i] != nullptr &&
            cells[i]->getColor() == player.getColor()) {

            for (int j = 0; j < 24; ++j) {
                if (connections[i][j] &&
                    cells[j] == nullptr)
                    return true;
            }
        }
    }

    return false;
}

void GameBoard::print() const {
    const int x[24] = {
        0, 12, 24, 24, 24, 12, 0, 0,
        4, 12, 20, 20, 20, 12, 4, 4,
        8, 12, 16, 16, 16, 12, 8, 8
    };

    const int y[24] = {
        0, 0, 0, 6, 12, 12, 12, 6,
        2, 2, 2, 6, 10, 10, 10, 6,
        4, 4, 4, 6, 8, 8, 8, 6
    };

    const int edges[32][2] = {
        {0,1},{1,2},{2,3},{3,4},
        {4,5},{5,6},{6,7},{7,0},

        {8,9},{9,10},{10,11},{11,12},
        {12,13},{13,14},{14,15},{15,8},

        {16,17},{17,18},{18,19},{19,20},
        {20,21},{21,22},{22,23},{23,16},

        {1,9},{9,17},{3,11},{11,19},
        {5,13},{13,21},{7,15},{15,23}
    };

    string canvas[13];

    for (int i = 0; i < 13; i++)
        canvas[i] = string(25, ' ');

    for (int i = 0; i < 32; i++) {
        int a = edges[i][0];
        int b = edges[i][1];

        int x1 = x[a];
        int y1 = 12 - y[a];

        int x2 = x[b];
        int y2 = 12 - y[b];

        if (y1 == y2) {
            for (int j = min(x1, x2) + 1;
                j < max(x1, x2); j++)
                canvas[y1][j] = '-';
        }
        else {
            for (int j = min(y1, y2) + 1;
                j < max(y1, y2); j++)
                canvas[j][x1] = '|';
        }
    }

    for (int i = 0; i < 24; i++) {
        char symbol = '+';

        if (cells[i] != nullptr) {
            if (cells[i]->getColor() == Color::White)
                symbol = 'W';
            else
                symbol = 'B';
        }

        canvas[12 - y[i]][x[i]] = symbol;
    }

    cout << "\n             Dama\n\n";

    for (int i = 0; i < 13; i++) {
        int coordinate = (12 - i) / 2 + 1;

        if (i % 2 == 0)
            cout << " " << coordinate << "   ";
        else
            cout << "     ";

        cout << canvas[i] << '\n';
    }

    cout << "\n     A   B   C   D   E   F   G\n\n";
    cout << "    W = White    B = Black    + = Empty\n\n";
}