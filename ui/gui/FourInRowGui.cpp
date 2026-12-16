#include "FourInRowGui.h"
#include "../../../games/four_in_row/FourInRow_Game.h"

std::string FourInRowGui::title() const
{
    return "Four in a Row";
}

std::string FourInRowGui::hint() const
{
    return "Click a column to drop your disc. Connect four to win.";
}

std::shared_ptr<bgf::Board<char>> FourInRowGui::make_board() const
{
    return std::make_shared<FourInRowBoard>();
}

gui::CellView FourInRowGui::cell_view(int, int, const char &value) const
{
    gui::CellView view;
    view.disc = true;
    view.bg = gui::theme::BOARD_BLUE;
    view.fg = gui::theme::BG; // an empty hole
    if (value == 'X')
        view.fg = gui::theme::X_COLOR;
    else if (value == 'O')
        view.fg = gui::theme::YELLOW;
    return view;
}

std::optional<bgf::Move<char>> FourInRowGui::make_move(int, int col)
{
    // The row is only a placeholder; the board computes the real one.
    return bgf::Move<char>(0, col, current_symbol());
}

std::string FourInRowGui::player_label(const bgf::Player<char> &player) const
{
    return player.get_name() + (player.get_symbol() == 'X' ? " - red" : " - yellow");
}

std::unique_ptr<gui::WindowBase> create_four_in_row_gui(HWND menu)
{
    return gui::launch<FourInRowGui>(menu);
}
