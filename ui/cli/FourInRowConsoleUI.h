#pragma once
#include "../../core/BoardGame_Framework.h"

class FourInRowConsoleUI : public bgf::ConsoleUI<char>
{
private:
    // creates one player human or computer
    std::shared_ptr<bgf::Player<char>> create_one_player(const std::string &label, char letter);

public:
    FourInRowConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char> &player) override;
};