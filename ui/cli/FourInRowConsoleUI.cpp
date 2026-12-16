#include <iostream>
#include <memory>
#include <optional>
#include <limits>

#include "FourInRowConsoleUI.h"

// The constructor: tells the parent class each cell is 3 characters wide.
FourInRowConsoleUI::FourInRowConsoleUI() : bgf::ConsoleUI<char>(3)
{
}

// Creates one player: asks for the name and the type, then builds the right kind.
std::shared_ptr<bgf::Player<char>> FourInRowConsoleUI::create_one_player(const std::string &label, char letter)
{
    std::string player_name = prompt_player_name(label);

    std::cout << "Choose " << label << " type:\n"
              << "1. Human\n"
              << "2. Random Computer\n> ";

    int choice;
    while (!(std::cin >> choice) || choice < 1 || choice > 2)
    {
        std::cin.clear();                                                   // clear the error
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // throw away the bad input
        std::cout << "Invalid choice. Enter 1 or 2: ";
    }

    if (choice == 1)
    {
        return std::make_shared<bgf::Player<char>>(player_name, letter, bgf::PlayerType::HUMAN);
    }

    // choice == 2: the computer plays randomly.
    return std::make_shared<bgf::RandomPlayer<char>>(player_name, letter);
}

// Creates both players. The first plays X and the second plays O.
std::array<std::shared_ptr<bgf::Player<char>>, 2> FourInRowConsoleUI::setup_players()
{
    std::shared_ptr<bgf::Player<char>> first_player = create_one_player("Player 1 (plays X)", 'X');
    std::shared_ptr<bgf::Player<char>> second_player = create_one_player("Player 2 (plays O)", 'O');

    return {first_player, second_player};
}

// Asks the human for a column only (0 to 6), and keeps asking until it is valid.
std::optional<bgf::Move<char>> FourInRowConsoleUI::get_human_move(const bgf::Player<char> &player)
{
    int column_entered;

    std::cout << "\n"
              << player.get_name() << " (" << player.get_symbol()
              << "), enter a column (0 to 6): ";

    while (!(std::cin >> column_entered) || column_entered < 0 || column_entered > 6)
    {
        std::cin.clear();                                                   // clear the error
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // throw away the bad input
        std::cout << "Invalid input. Please enter a number between 0 and 6: ";
    }

    // The row is 0 here only as a placeholder: the board finds the real row by itself.
    return bgf::Move<char>(0, column_entered, player.get_symbol());
}