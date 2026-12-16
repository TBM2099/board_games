#include "DiamondGui.h"
#include "../../../games/diamond/Diamond_Game.h"

std::string DiamondGui::title() const
{
    return "Diamond X-O";
}

std::string DiamondGui::hint() const
{
    return "Win with a line of 4 plus a line of 3 in a different direction.";
}

std::shared_ptr<bgf::Board<char>> DiamondGui::make_board() const
{
    return std::make_shared<DiamondBoard>();
}

DiamondGui::PlayerPtr DiamondGui::make_smart_ai(const std::string &name, char self, char opponent) const
{
    return std::make_shared<DiamondMinimaxPlayer>(name, self, opponent);
}

gui::CellView DiamondGui::cell_view(int row, int col, const char &value) const
{
    gui::CellView view = gui::GameWindow<char>::cell_view(row, col, value);
    if (value == '#')
    {
        view.visible = false; // wall: not part of the board shape
    }
    return view;
}

std::unique_ptr<gui::WindowBase> create_diamond_gui(HWND menu)
{
    return gui::launch<DiamondGui>(menu);
}
