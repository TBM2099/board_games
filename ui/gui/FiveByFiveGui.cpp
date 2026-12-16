#include "FiveByFiveGui.h"
#include "../../../games/five_by_five_xo/FiveByFive_Game.h"

std::string FiveByFiveGui::title() const
{
    return "5x5 X-O";
}

std::string FiveByFiveGui::hint() const
{
    return "24 moves are played. The player with more 3-in-a-row lines wins.";
}

std::shared_ptr<bgf::Board<char>> FiveByFiveGui::make_board() const
{
    return std::make_shared<FiveByFiveBoard>();
}

FiveByFiveGui::PlayerPtr FiveByFiveGui::make_smart_ai(const std::string &name, char self, [[maybe_unused]] char opponent) const
{
    return std::make_shared<FiveByFiveAIPlayer>(name, self);
}

std::unique_ptr<gui::WindowBase> create_five_by_five_gui(HWND menu)
{
    return gui::launch<FiveByFiveGui>(menu);
}
