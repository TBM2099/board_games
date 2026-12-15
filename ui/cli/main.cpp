#include "../../core/BoardGame_Framework.h"
#include "../../games/xo/XO_Game.h"
#include "../../games/infinity_xo/InfinityBoard.h"
#include "../../games/memory_xo/memory_xo.h"
#include "../../games/numerical/numerical_game.h"
#include "../../games/misere/Misere_Game.h"
#include "../../games/infinity_xo/InfinityMinimaxPlayer.h"
#include "../../games/five_by_five_xo/FiveByFive_Game.h"
#include "../../games/word_xo/word_xo.h"
#include "../../games/pyramid/PyramidBoard.h"
#include "../../games/diamond/Diamond_Game.h"
#include "../../games/four_X_four_xo/four_X_fourBoard.h"

#include "PyramidConsoleUI.h"
#include "numerical_console_ui.h"
#include "InfinityConsoleUI.h"
#include "MisereConsoleUI.h"
#include "WordConsoleUI.h"
#include "DiamondConsoleUI.h"
#include "four_X_fourConsoleUI.h"

#include <iostream>
#include <limits>
#include <memory>

void play_xo()
{
    auto ui = std::make_shared<XOConsoleUI>();
    auto board = std::make_shared<XOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_diamond()
{
    auto ui = std::make_shared<DiamondConsoleUI>();
    auto board = std::make_shared<DiamondBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_misere()
{
    auto ui = std::make_shared<MisereConsoleUI>();
    auto board = std::make_shared<MisereBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_infinity()
{
    auto ui = std::make_shared<InfinityConsoleUI>();
    auto board = std::make_shared<InfinityBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_memory()
{
    auto ui = std::make_shared<MemoryXOConsoleUI>();
    auto board = std::make_shared<MemoryXOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_numerical()
{
    auto ui = std::make_shared<NumericalConsoleUI>();
    auto board = std::make_shared<NumericalBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<int> game(board, players, ui);
    game.run();
}

void play_five_by_five()
{
    auto ui = std::make_shared<FiveByFiveConsoleUI>();
    auto board = std::make_shared<FiveByFiveBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_word()
{
    auto ui = std::make_shared<WordConsoleUI>();
    auto board = std::make_shared<WordBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_Pyraimd()
{
    auto ui = std::make_shared<PyramidConsoleUI>();
    auto board = std::make_shared<PyramidBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_four_X_four()
{
    auto ui = std::make_shared<four_X_fourConsoleUI>();
    auto board = std::make_shared<four_X_fourBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
int main()
{
    while (true)
    {
        std::cout << "\n==============================\n"
                  << "   FCAI Board Games Menu\n"
                  << "==============================\n"
                  << "1. Classic X-O (3x3)\n"
                  << "2. Infinity X-O (3x3)\n"
                  << "3. Numerical X-O (3x3)\n"
                  << "4. Memory X-O (3x3)\n"
                  << "5. Misere X-O (3x3)\n"
                  << "6. five by five X-O (5x5)\n"
                  << "7. Word X-O (3x3)\n"
                  << "8. Pyramid X-O (3x5)\n"
                  << "9. Diamond X-O (5x5)\n"
                  << "10. Four X Four X-O (4x4)\n"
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
        {
            std::cout << "Program ended.";
            break;
        }

        switch (choice)
        {
        case 1:
            play_xo();
            break;
        case 2:
            play_infinity();
            break;
        case 3:
            play_numerical();
            break;
        case 4:
            play_memory();
            break;
        case 5:
            play_misere();
            break;
        case 6:
            play_five_by_five();
            break;
        case 7:
            play_word();
            break;
        case 8:
            play_Pyraimd();
            break;
        case 9:
            play_diamond();
            break;

        case 10:
            play_four_X_four();
            break;

        default:
            std::cout << "Invalid choice. Try again.\n";
            break;
        }
    }
    return 0;
}
