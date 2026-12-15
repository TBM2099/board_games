#pragma once

#include "../../core/BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>

class FourByFourConsoleUI : public bgf::ConsoleUI<char>
{
public:
    FourByFourConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char> &player) override;
};