#pragma once

#include "GameWindow.h"

// Board<int>: the "symbol" of a move is the number being placed.
class NumericalGui : public gui::GameWindow<int>
{
public:
    using gui::GameWindow<int>::GameWindow;

protected:
    std::string title() const override;
    std::string hint() const override;
    std::shared_ptr<bgf::Board<int>> make_board() const override;
    PlayerPtr make_smart_ai(const std::string &name, int self, int opponent) const override;

    std::vector<std::string> palette() const override;
    bool palette_enabled(int index, const Matrix &matrix) const override;
    std::optional<bgf::Move<int>> make_move(int row, int col) override;
    std::string player_label(const bgf::Player<int> &player) const override;
};

std::unique_ptr<gui::WindowBase> create_numerical_gui(HWND menu);
