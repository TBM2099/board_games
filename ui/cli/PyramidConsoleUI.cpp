#include "PyramidConsoleUI.h"
#include "../../games/common/MinimaxPlayer.h"

#include <iostream>
#include <limits>

PyramidConsoleUI::PyramidConsoleUI() : bgf::ConsoleUI<char>(3)
{
}

std::optional<bgf::Move<char>> PyramidConsoleUI::get_human_move(const bgf::Player<char> &player)
{
    int x, y;
    std::cout << "\n"
              << player.get_name() << " (" << player.get_symbol() << "), enter row (0-2) and column (0-4): ";

    while (!(std::cin >> x >> y))
    {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> PyramidConsoleUI::setup_players()
{
    auto create_player = [this](const std::string &label, char symbol) -> std::shared_ptr<bgf::Player<char>>
    {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type)
        {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<MinimaxPlayer<char>>(name, symbol, (symbol == 'X') ? 'O' : 'X');
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')};
}
