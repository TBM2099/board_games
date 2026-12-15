#pragma once

#include "../../core/BoardGame_Framework.h"
#include "../common/MinimaxPlayer.h"

#include <array>
#include <memory>
#include <vector>

class four_X_fourBoard : public bgf::Board<char>
{
private:
    static constexpr char BLANK = ' ';
    static constexpr int SIZE = 4;
    static constexpr int MAX_MOVES = 100;

    bool is_legal(const bgf::Move<char> &move) const;

public:
    four_X_fourBoard();

    bool update_board(const bgf::Move<char> &move) override;
    bool undo_move(const bgf::Move<char> &move) override;
    bool is_win(const bgf::Player<char> &player) const override;
    bool is_draw(const bgf::Player<char> &player) const override;
    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

    // All groups of 3 adjacent cells (used by is_win and by the AI)
    std::vector<std::array<char, 3>> get_lines() const;
};
//~~~~~~~~~*** MINIMAX_PLAYER *** ~~~~~~~~~//
class four_X_fourMinimaxPlayer : public MinimaxPlayer<char>
{
protected:
    int get_max_depth() const override;
    int evaluate_heuristic(const bgf::Board<char> &board) const override;

public:
    four_X_fourMinimaxPlayer(std::string name, char symbol, char opponent_symbol);
};