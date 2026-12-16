#include "MisereGui.h"
#include "../../../games/misere/Misere_Game.h"

std::string MisereGui::title() const
{
    return "Misere X-O";
}

std::string MisereGui::hint() const
{
    return "Avoid making three in a row - whoever completes a line loses!";
}

std::shared_ptr<bgf::Board<char>> MisereGui::make_board() const
{
    return std::make_shared<MisereBoard>();
}

MisereGui::PlayerPtr MisereGui::make_smart_ai(const std::string &name, char self, char opponent) const
{
    return std::make_shared<MisereMinimaxPlayer>(name, self, opponent);
}

std::unique_ptr<gui::WindowBase> create_misere_gui(HWND menu)
{
    return gui::launch<MisereGui>(menu);
}
