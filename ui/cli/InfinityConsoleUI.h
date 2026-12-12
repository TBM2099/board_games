#include "../../core/BoardGame_Framework.h"

class InfinityConsoleUI : public bgf::ConsoleUI<char>
{
public:
    InfinityConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char> &player) override;
};