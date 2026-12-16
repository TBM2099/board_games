#pragma once

#include "../framework/GameWindow.h"

// Click any cell of a column: the board finds the landing row by itself.
class FourInRowGui : public gui::GameWindow<char>
{
public:
    using gui::GameWindow<char>::GameWindow;

protected:
    std::string title() const override;
    std::string hint() const override;
    std::shared_ptr<bgf::Board<char>> make_board() const override;

    gui::CellView cell_view(int row, int col, const char &value) const override;
    std::optional<bgf::Move<char>> make_move(int row, int col) override;
    std::string player_label(const bgf::Player<char> &player) const override;
};

std::unique_ptr<gui::WindowBase> create_four_in_row_gui(HWND menu);
