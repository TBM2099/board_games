#include "four_X_fourConsoleUI.h"
#include "../../games/four_X_four_xo/four_X_fourBoard.h"

#include <cstdlib>
#include <iostream>
#include <limits>

four_X_fourConsoleUI::four_X_fourConsoleUI() : bgf::ConsoleUI<char>(3)
{
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> four_X_fourConsoleUI::setup_players()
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
            return std::make_shared<four_X_fourMinimaxPlayer>(name, symbol, (symbol == 'X') ? 'O' : 'X');
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')};
}

std::optional<bgf::Move<char>> four_X_fourConsoleUI::get_human_move(const bgf::Player<char> &player)
{
    int from_x, from_y, x, y;
    std::cout << "\n"
              << player.get_name() << " (" << player.get_symbol()
              << "), enter: from_row from_col to_row to_col (0 to 3): ";

    while (!(std::cin >> from_x >> from_y >> x >> y))
    {
        if (std::cin.eof())
            std::exit(0);

        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter four numbers: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol(), from_x, from_y);
}