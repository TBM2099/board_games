#include "InfinityGui.h"
#include "../../../games/infinity_xo/InfinityBoard.h"
#include "../../../games/infinity_xo/InfinityMinimaxPlayer.h"

std::string InfinityGui::title() const
{
    return "Infinity X-O";
}

std::string InfinityGui::hint() const
{
    return "Only your last 3 marks stay on the board - the oldest one disappears.";
}

std::shared_ptr<bgf::Board<char>> InfinityGui::make_board() const
{
    return std::make_shared<InfinityBoard>();
}

InfinityGui::PlayerPtr InfinityGui::make_smart_ai(const std::string &name, char self, [[maybe_unused]] char opponent) const
{
    return std::make_shared<InfinityMinimaxPlayer>(name, self);
}

std::unique_ptr<gui::WindowBase> create_infinity_gui(HWND menu)
{
    return gui::launch<InfinityGui>(menu);
}
