#pragma once

#include "../../core/BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>

class PyramidConsoleUI : public bgf::ConsoleUI<char>
{
public:
    PyramidConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char> &player) override;
};