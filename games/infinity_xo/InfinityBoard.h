#pragma once

#include "../../core/BoardGame_Framework.h"
#include <deque>
#include <vector>
#include <memory>
#include <cstddef>

class InfinityBoard : public bgf::Board<char>
{
private:
    static constexpr char BLANK = ' ';
    static constexpr std::size_t MAX_PIECES = 3;
    std::deque<bgf::Move<char>> x_pieces;
    std::deque<bgf::Move<char>> o_pieces;
    std::vector<bgf::Move<char>> history;

public:
    InfinityBoard();

    bool update_board(const bgf::Move<char> &move) override;
    bool is_win(const bgf::Player<char> &player) const override;
    bool undo_move(const bgf::Move<char> &move) override;
    bool is_draw(const bgf::Player<char> &player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};
