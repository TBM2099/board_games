#include "SusGui.h"
#include "../../../games/sus_xo/SUS_Game.h"

std::string SusGui::title() const
{
    return "SUS";
}

std::string SusGui::hint() const
{
    return "Player S places S, player U places U. Each S-U-S line scores a point.";
}

std::shared_ptr<bgf::Board<char>> SusGui::make_board() const
{
    return std::make_shared<SusBoard>();
}

std::array<char, 2> SusGui::symbols() const
{
    return {'S', 'U'};
}

std::unique_ptr<gui::WindowBase> create_sus_gui(HWND menu)
{
    return gui::launch<SusGui>(menu);
}
