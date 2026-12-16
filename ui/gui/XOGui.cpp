#include "XOGui.h"
#include "../../../games/xo/XO_Game.h"

std::string XOGui::title() const
{
    return "Classic X-O";
}

std::string XOGui::hint() const
{
    return "Get three in a row to win.";
}

std::shared_ptr<bgf::Board<char>> XOGui::make_board() const
{
    return std::make_shared<XOBoard>();
}

XOGui::PlayerPtr XOGui::make_smart_ai(const std::string &name, char self, [[maybe_unused]] char opponent) const
{
    return std::make_shared<XOMinimaxPlayer>(name, self);
}

std::unique_ptr<gui::WindowBase> create_xo_gui(HWND menu)
{
    return gui::launch<XOGui>(menu);
}
