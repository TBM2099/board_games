#pragma once

#include "../../core/BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

class FourInRowBoard : public bgf::Board<char>
{
private:
    static constexpr char BLANK = ' ';

    // returns the lowest empty row in a column, or -1 if the column is full.
    int find_lowest_empty_row(int column) const;

public:
    FourInRowBoard();

    bool update_board(const bgf::Move<char> &move) override;
    bool is_win(const bgf::Player<char> &player) const override;
    bool is_draw(const bgf::Player<char> &player) const override;

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};
