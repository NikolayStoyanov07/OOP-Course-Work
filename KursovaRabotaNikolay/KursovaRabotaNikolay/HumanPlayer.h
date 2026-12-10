#pragma once
#include "Player.h"

class HumanPlayer : public Player {
public:
    HumanPlayer(const std::string& n, Color c)
        : Player(n, c) {}
};