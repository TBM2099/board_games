#Pragma once

#include "../../core/BoardGame_Framework.h"

class InfinityMinimaxPlayer : public bgf::Player<char>
{
private:
    char opponent_symbol() const;
    static constexpr int MAX_DEPTH = 7;
    bgf::Player<char> self_probe;
    bgf::Player<char> opp_probe;
    int minimax(bgf::Board<char> &sim_board, int depth, bool is_maximizing) const;

public:
    InfinityMinimaxPlayer(std::string name, char symbol);

    std::optional<bgf::Move<char>> choose_move() override;
};