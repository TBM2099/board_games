#include "PyramidGui.h"
#include "../../../games/pyramid/Pyramidboard.h"
#include "../../../games/common/MinimaxPlayer.h"

std::string PyramidGui::title() const
{
    return "Pyramid X-O";
}

std::string PyramidGui::hint() const
{
    return "Make three in a row on the pyramid (horizontal, vertical or diagonal).";
}

std::shared_ptr<bgf::Board<char>> PyramidGui::make_board() const
{
    return std::make_shared<PyramidBoard>();
}

PyramidGui::PlayerPtr PyramidGui::make_smart_ai(const std::string &name, char self, char opponent) const
{
    return std::make_shared<MinimaxPlayer<char>>(name, self, opponent);
}

gui::CellView PyramidGui::cell_view(int row, int col, const char &value) const
{
    gui::CellView view = gui::GameWindow<char>::cell_view(row, col, value);
    if (value == '#')
    {
        view.visible = false; // wall: not part of the board shape
    }
    return view;
}

std::unique_ptr<gui::WindowBase> create_pyramid_gui(HWND menu)
{
    return gui::launch<PyramidGui>(menu);
}
