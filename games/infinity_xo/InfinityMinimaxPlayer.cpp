#include "InfinityMinimaxPlayer.h"
#include <array>
#include <utility>

InfinityMinimaxPlayer::InfinityMinimaxPlayer(std::string name, char symbol)
    : MinimaxPlayer<char>(std::move(name), symbol, (symbol == 'X') ? 'O' : 'X')
{
}

int InfinityMinimaxPlayer::get_max_depth() const
{
    return MAX_DEPTH;
}

int InfinityMinimaxPlayer::evaluate_heuristic(const bgf::Board<char> &board) const
{
    int score = 0;

    // 1. Center cell control
    if (board.get_cell(1, 1) == this->symbol)
        score += 4;
    else if (board.get_cell(1, 1) == this->opp_symbol)
        score -= 4;

    // 2. Evaluate all 8 lines for 2-in-a-row threats with 1 open cell
    constexpr int lines[8][3][2] = {
        {{0, 0}, {0, 1}, {0, 2}},
        {{1, 0}, {1, 1}, {1, 2}},
        {{2, 0}, {2, 1}, {2, 2}},
        {{0, 0}, {1, 0}, {2, 0}},
        {{0, 1}, {1, 1}, {2, 1}},
        {{0, 2}, {1, 2}, {2, 2}},
        {{0, 0}, {1, 1}, {2, 2}},
        {{0, 2}, {1, 1}, {2, 0}}};

    for (const auto &line : lines)
    {
        int mine = 0;
        int theirs = 0;
        int empty = 0;

        for (const auto &cell : line)
        {
            char c = board.get_cell(cell[0], cell[1]);
            if (c == this->symbol)
                ++mine;
            else if (c == this->opp_symbol)
                ++theirs;
            else
                ++empty;
        }

        if (mine == 2 && empty == 1)
            score += 12;
        else if (theirs == 2 && empty == 1)
            score -= 12;
    }

    return score;
}