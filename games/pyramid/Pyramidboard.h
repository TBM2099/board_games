#pragma once

#include "../../core/BoardGame_Framework.h"
#include <memory>
#include <vector>

class PyramidBoard : public bgf::Board<char>
{
private:
    static constexpr char BLANK = ' ';
    static constexpr char WALL = '#';
    static constexpr int PLAYABLE_CELLS = 9;

public:
    PyramidBoard();

    bool update_board(const bgf::Move<char> &move) override;
    bool is_win(const bgf::Player<char> &player) const override;
    bool is_draw(const bgf::Player<char> &player) const override;
    virtual bool undo_move(const bgf::Move<char> &move) override;
    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};
