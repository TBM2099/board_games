#include "../../core/BoardGame_Framework.h"

#include "../../games/xo/XO_Game.h"
#include "../../games/infinity_xo/InfinityBoard.h"
#include "../../games/memory_xo/Memory_Game.h"
#include "../../games/numerical/numerical_game.h"
#include "../../games/misere/Misere_Game.h"
#include "../../games/infinity_xo/InfinityMinimaxPlayer.h"
#include "../../games/five_by_five_xo/FiveByFive_Game.h"
#include "../../games/four_by_four_xo/FourByFour_Game.h"
#include "../../games/word_xo/word_xo.h"
#include "../../games/diamond/Diamond_Game.h"
#include "../../games/pyramid/Pyramidboard.h"
#include "../../games/sus_xo/SUS_Game.h"
#include "../../games/four_in_row/FourInRow_Game.h"

#include "NumericalConsoleUI.h"
#include "InfinityConsoleUI.h"
#include "MisereConsoleUI.h"
#include "WordConsoleUI.h"
#include "DiamondConsoleUI.h"
#include "MemoryConsoleUI.h"
#include "PyramidConsoleUI.h"
#include "FourByFourConsoleUI.h"
#include "SUSConsoleUI.h"
#include "FourInRowConsoleUI.h"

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
void play_four_by_four()
{
    auto ui = std::make_shared<XOConsoleUI>();
    auto board = std::make_shared<XOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_four_by_four()
{
    auto ui = std::make_shared<FourByFourConsoleUI>();
    auto board = std::make_shared<FourByFourBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_pyramid()
{
    auto ui = std::make_shared<PyramidConsoleUI>();
    auto board = std::make_shared<PyramidBoard>();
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
    auto ui = std::make_shared<MemoryConsoleUI>();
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
void play_sus()
{
    auto ui = std::make_shared<SusConsoleUI>();
    auto board = std::make_shared<SusBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_four_in_row()
{
    auto ui = std::make_shared<FourInRowConsoleUI>();
    auto board = std::make_shared<FourInRowBoard>();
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
                  << "6. Five by five X-O (5x5)\n"
                  << "7. Word X-O (3x3)\n"
                  << "8. Diamond X-O (5x5)\n"
                  << "9. Pyramid X-O \n"
                  << "10. Four by four X-O (4x4) \n"
                  << "11. Four in row X-O \n"
                  << "12. SUS  (3x3) \n"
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
            play_diamond();
            break;
        case 9:
            play_pyramid();
            break;
        case 10:
            play_four_by_four();
            break;
        case 11:
            play_four_in_row();
            break;
        case 12:
            play_sus();
            break;
        default:
            std::cout << "Invalid choice. Try again.\n";
            break;
        }
    }
    return 0;
}
