#include "FourByFourGui.h"
#include "../../../games/four_by_four_xo/FourByFour_Game.h"

std::string FourByFourGui::title() const
{
    return "4x4 X-O";
}

std::string FourByFourGui::hint() const
{
    return "Click one of your pieces, then an empty cell next to it. Three in a row wins.";
}

std::shared_ptr<bgf::Board<char>> FourByFourGui::make_board() const
{
    return std::make_shared<FourByFourBoard>();
}

FourByFourGui::PlayerPtr FourByFourGui::make_smart_ai(const std::string &name, char self, char opponent) const
{
    return std::make_shared<FourByFourMinimaxPlayer>(name, self, opponent);
}

gui::CellView FourByFourGui::cell_view(int row, int col, const char &value) const
{
    gui::CellView view = gui::GameWindow<char>::cell_view(row, col, value);
    if (picked_ && picked_->first == row && picked_->second == col)
        view.bg = gui::theme::PICKED; // highlight the selected piece
    return view;
}

std::optional<bgf::Move<char>> FourByFourGui::make_move(int row, int col)
{
    const char me = current_symbol();

    // Clicking one of your own pieces (re)selects it.
    if (board().get_cell(row, col) == me)
    {
        picked_ = std::make_pair(row, col);
        return std::nullopt;
    }

    if (!picked_)
    {
        set_message("Select one of your pieces first.");
        return std::nullopt;
    }

    // Move(to_x, to_y, symbol, from_x, from_y)
    return bgf::Move<char>(row, col, me, picked_->first, picked_->second);
}

void FourByFourGui::on_new_game()
{
    picked_.reset();
}

void FourByFourGui::on_move_applied()
{
    picked_.reset();
}

std::unique_ptr<gui::WindowBase> create_four_by_four_gui(HWND menu)
{
    return gui::launch<FourByFourGui>(menu);
}
