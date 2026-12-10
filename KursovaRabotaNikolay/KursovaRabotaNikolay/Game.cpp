#include "Game.h"
#include <iostream>

using namespace std;

int Game::readPosition() {
    string input;

    while (true) {
        cout << "Enter position (example a1, d1, g4): ";
        cin >> input;

        int p = board.positionFromText(input);

        if (p != -1)
            return p;

        cout << "Invalid position. Try again.\n";
    }
}

void Game::switchPlayers() {
    HumanPlayer* temp = current;

    current = opponent;
    opponent = temp;
}

void Game::capturePiece() {
    while (true) {
        cout << current->getName()
            << ", choose an opponent piece to remove.\n";

        int position = readPosition();

        if (board.canCapture(position, opponent->getColor())) {
            opponent->removePiece(position, board.getCells());

            cout << "Piece removed.\n";
            return;
        }

        cout << "You cannot remove that piece. Try again.\n";
    }
}

void Game::playTurn() {
    board.print();

    cout << current->getName() << "'s turn.\n";

    if (current->hasPiecesToPlace()) {
        cout << "Choose where to place a piece.\n";

        int to = readPosition();

        while (!current->placePiece(to, board.getCells())) {
            cout << "That position is occupied. Choose another.\n";
            to = readPosition();
        }

        if (board.isMill(to)) {
            cout << "You made a mill!\n";
            capturePiece();
        }
    }
    else {
        cout << "Choose the piece you want to move.\n";

        int from = readPosition();

        cout << "Choose its destination.\n";

        int to = readPosition();

        while (!current->movePiece(
            from,
            to,
            board.getCells(),
            board.getConnections()
        )) {
            cout << "Invalid move. Try again.\n";

            cout << "Choose the piece you want to move.\n";
            from = readPosition();

            cout << "Choose its destination.\n";
            to = readPosition();
        }

        if (board.isMill(to)) {
            cout << "You made a mill!\n";
            capturePiece();
        }
    }
}

Game::Game()
    : player1("Player 1", Color::White),
    player2("Player 2", Color::Black),
    current(&player1),
    opponent(&player2) {}

void Game::start() {
    cout << " DAMA \n";

    cout << "Valid positions:\n";

    cout << "a1, d1, g1, g4, g7, d7, a7, a4,\n";
    cout << "b2, d2, f2, f4, f6, d6, b6, b4,\n";
    cout << "c3, d3, e3, e4, e5, d5, c5, c4.\n";

    while (true) {
        playTurn();

        bool placingPhase =
            player1.hasPiecesToPlace() ||
            player2.hasPiecesToPlace();

        if (!placingPhase) {
            if (player1.getPiecesOnBoard() < 3) {
                cout << player2.getName() << " wins!\n";
                break;
            }

            if (player2.getPiecesOnBoard() < 3) {
                cout << player1.getName() << " wins!\n";
                break;
            }
        }

        switchPlayers();

        if (!placingPhase && !board.hasLegalMove(*current)) {
            cout << current->getName() << " has no legal moves.\n";
            cout << opponent->getName() << " wins!\n";
            break;
        }
    }

    board.print();
}