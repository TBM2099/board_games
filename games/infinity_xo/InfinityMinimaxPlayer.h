#pragma once

#include "../../core/BoardGame_Framework.h"
#include "../common/MinimaxPlayer.h"
#include <string>

class InfinityMinimaxPlayer : public MinimaxPlayer<char>
{
private:
    static constexpr int MAX_DEPTH = 7;

protected:
    int get_max_depth() const override;
    int evaluate_heuristic(const bgf::Board<char> &board) const override;

public:
    InfinityMinimaxPlayer(std::string name, char symbol);
};