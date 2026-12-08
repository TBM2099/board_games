#include "../../core/BoardGame_Framework.h"
#include "../../games/xo/XO_Game.h"
#include "../../games/infinity_xo/InfinityBoard.h"
#include "../../games/infinity_xo/InfinityMinimaxPlayer.h"
#include "InfinityConsolUI.h"

#include <iostream>

void play_xo()
{
    auto ui = std::make_shared<XOConsoleUI>();
    auto board = std::make_shared<XOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_infinty()
{
    auto ui = std::make_shared<InfinityConsoleUI>();
    auto board = std::make_shared<InfinityBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
// void play_memory()
// {
//     auto ui = std::make_shared<XOConsoleUI>();
//     auto board = std::make_shared<XOBoard>();
//     auto players = ui->setup_players();

//     bgf::GameEngine<char> game(board, players, ui);
//     game.run();
// }
// void play_numerical()
// {
//     auto ui = std::make_shared<XOConsoleUI>();
//     auto board = std::make_shared<XOBoard>();
//     auto players = ui->setup_players();

//     bgf::GameEngine<char> game(board, players, ui);
//     game.run();
// }

int main()
{
    while (true)
    {
        std::cout << "\n==============================\n"
                  << "   FCAI Board Games Menu\n"
                  << "==============================\n"
                  << "1. Classic X-O (3x3)\n"
                  << "2. Infinity X-O (3x3)\n"
                  << "0. Exit\n"
                  << "Choose a game: ";

        int choice;
        if (!(std::cin >> choice))
        {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        if (choice == 0)
            break;

        switch (choice)
        {
        case 1:
            play_xo();
            break;
        case 2:
            play_infinty();
            break;
        default:
            std::cout << "Invalid choice. Try again.\n";
            break;
        }
    }
    return 0;
}