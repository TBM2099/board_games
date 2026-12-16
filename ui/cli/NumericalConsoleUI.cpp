#include "NumericalConsoleUI.h"
#include "../../games/numerical/Numerical_Game.h"
#include <iostream>
#include <limits>
#include <string>

NumericalConsoleUI::NumericalConsoleUI()
    : bgf::ConsoleUI<int>(3)
{
}

std::array<std::shared_ptr<bgf::Player<int>>, 2> NumericalConsoleUI::setup_players()
{
    auto create_player = [this](const std::string &label, int symbol, int opp_symbol) -> std::shared_ptr<bgf::Player<int>>
    {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type)
        {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<int>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<NumericalMinimaxPlayer>(name, symbol, opp_symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<int>>(name, symbol, bgf::PlayerType::HUMAN);
        }
    };

    return {
        create_player("Player 1 (Odd: 1, 3, 5, 7, 9)", 1, 2),
        create_player("Player 2 (Even: 2, 4, 6, 8)", 2, 1)};
}

std::optional<bgf::Move<int>> NumericalConsoleUI::get_human_move(const bgf::Player<int> &player)
{
    int x, y, num;

    if (player.get_symbol() == 1)
    {
        std::cout << "\n"
                  << player.get_name() << " (Odd: 1, 3, 5, 7, 9), enter row (0-2), col (0-2), and number: ";
    }
    else
    {
        std::cout << "\n"
                  << player.get_name() << " (Even: 2, 4, 6, 8), enter row (0-2), col (0-2), and number: ";
    }

    while (!(std::cin >> x >> y >> num))
    {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter row (0-2), col (0-2), and number: ";
    }

    return bgf::Move<int>(x, y, num);
}