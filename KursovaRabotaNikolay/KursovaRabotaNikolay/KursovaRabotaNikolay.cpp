
#include <iostream>
#include <string>
#include <cctype>
using namespace std;

enum class Color { White, Black };

struct Position {
    int index;
};

class Piece {
private:
    Color color;
    int position;
    bool inGame;

public:
    Piece() : color(Color::White), position(-1), inGame(false) {}

    void activate(Color c, int p) {
        color = c;
        position = p;
        inGame = true;
    }

    void moveTo(int p) {
        position = p;
    }

    void remove() {
        inGame = false;
        position = -1;
    }

    Color getColor() const {
        return color;
    }

    int getPosition() const {
        return position;
    }

    bool isInGame() const {
        return inGame;
    }
};

class Player {
private:
    string name;
    Color color;
    Piece pieces[9];
    int piecesOnBoard;
    int piecesPlaced;

public:
    Player(const string& n, Color c)
        : name(n), color(c), piecesOnBoard(0), piecesPlaced(0) {}

    string getName() const {
        return name;
    }

    Color getColor() const {
        return color;
    }

    int getPiecesOnBoard() const {
        return piecesOnBoard;
    }

    bool hasPiecesToPlace() const {
        return piecesPlaced < 9;
    }

    bool placePiece(int position, Piece* board[]) {
        if (!hasPiecesToPlace() || board[position] != nullptr)
            return false;

        pieces[piecesPlaced].activate(color, position);
        board[position] = &pieces[piecesPlaced];

        ++piecesPlaced;
        ++piecesOnBoard;

        return true;
    }

    Piece* findPiece(int position) {
        for (int i = 0; i < 9; ++i) {
            if (pieces[i].isInGame() &&
                pieces[i].getPosition() == position) {
                return &pieces[i];
            }
        }

        return nullptr;
    }

    bool movePiece(int from, int to, Piece* board[],
        const bool connections[24][24]) {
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

    bool removePiece(int position, Piece* board[]) {
        Piece* piece = findPiece(position);

        if (piece == nullptr)
            return false;

        piece->remove();
        board[position] = nullptr;
        --piecesOnBoard;

        return true;
    }
};

class HumanPlayer : public Player {
public:
    HumanPlayer(const string& n, Color c)
        : Player(n, c) {}
};

class GameBoard {
private:
    Piece* cells[24];
    bool connections[24][24];

    const string labels[24] = {
        "a1", "d1", "g1", "g4", "g7", "d7", "a7", "a4",
        "b2", "d2", "f2", "f4", "f6", "d6", "b6", "b4",
        "c3", "d3", "e3", "e4", "e5", "d5", "c5", "c4"
    };

    const int mills[16][3] = {
        {0,1,2}, {2,3,4}, {4,5,6}, {6,7,0},
        {8,9,10}, {10,11,12}, {12,13,14}, {14,15,8},
        {16,17,18}, {18,19,20}, {20,21,22}, {22,23,16},
        {1,9,17}, {3,11,19}, {5,13,21}, {7,15,23}
    };

public:
    GameBoard() {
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

    Piece** getCells() {
        return cells;
    }

    const bool(*getConnections() const)[24]{
        return connections;
    }

        int positionFromText(string text) const {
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

    bool isMill(int position) const {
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

    bool canCapture(int position, Color opponentColor) const {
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

    bool hasLegalMove(const Player& player) const {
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



    void print() const {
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

};

class Game {
private:
    HumanPlayer player1;
    HumanPlayer player2;

    HumanPlayer* current;
    HumanPlayer* opponent;

    GameBoard board;

    int readPosition() {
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

    void switchPlayers() {
        HumanPlayer* temp = current;
        current = opponent;
        opponent = temp;
    }

    void capturePiece() {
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

    void playTurn() {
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
                from, to, board.getCells(), board.getConnections())) {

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

public:
    Game()
        : player1("Player 1", Color::White),
        player2("Player 2", Color::Black),
        current(&player1),
        opponent(&player2) {}

    void start() {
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
};

void showInfo(Piece& piece) {
    cout << "Piece position: "
        << piece.getPosition() << '\n';
}

void showInfo(Player& player) {
    cout << "Player: " << player.getName()
        << ", pieces on board: "
        << player.getPiecesOnBoard() << '\n';
}

int main() {
    Game game;
    game.start();

    return 0;
}