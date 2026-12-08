#include "../../games/numerical/numerical_game.h"
#include "numerical_console_ui.h"
#include <iostream>
#include <limits>
#include <string>

NumericalConsoleUI::NumericalConsoleUI()
    : bgf::ConsoleUI<int>(3)
{
}

std::array<std::shared_ptr<bgf::Player<int>>, 2> NumericalConsoleUI::setup_players()
{
    std::string name1 = prompt_player_name("Player 1 (Odd: 1, 3, 5, 7, 9)");
    bgf::PlayerType type1 = prompt_player_type("Player 1");

    std::shared_ptr<bgf::Player<int>> p1;
    if (type1 == bgf::PlayerType::RANDOM || type1 == bgf::PlayerType::AI)
    {
        p1 = std::make_shared<The_Random_Player>(name1, 1);
    }
    else
    {
        p1 = std::make_shared<bgf::Player<int>>(name1, 1, bgf::PlayerType::HUMAN);
    }

    std::string name2 = prompt_player_name("Player 2 (Even: 2, 4, 6, 8)");
    bgf::PlayerType type2 = prompt_player_type("Player 2");

    std::shared_ptr<bgf::Player<int>> p2;
    if (type2 == bgf::PlayerType::RANDOM || type2 == bgf::PlayerType::AI)
    {
        p2 = std::make_shared<The_Random_Player>(name2, 2);
    }
    else
    {
        p2 = std::make_shared<bgf::Player<int>>(name2, 2, bgf::PlayerType::HUMAN);
    }

    return {p1, p2};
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