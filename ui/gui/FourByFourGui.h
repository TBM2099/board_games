#pragma once

#include "../framework/GameWindow.h"
#include <optional>
#include <utility>

// Pieces move one step: click your piece, then an empty neighbouring cell.
class FourByFourGui : public gui::GameWindow<char>
{
public:
    using gui::GameWindow<char>::GameWindow;

protected:
    std::string title() const override;
    std::string hint() const override;
    std::shared_ptr<bgf::Board<char>> make_board() const override;
    PlayerPtr make_smart_ai(const std::string &name, char self, char opponent) const override;

    gui::CellView cell_view(int row, int col, const char &value) const override;
    std::optional<bgf::Move<char>> make_move(int row, int col) override;
    void on_new_game() override;
    void on_move_applied() override;

private:
    std::optional<std::pair<int, int>> picked_; // the piece waiting to move
};

std::unique_ptr<gui::WindowBase> create_four_by_four_gui(HWND menu);
