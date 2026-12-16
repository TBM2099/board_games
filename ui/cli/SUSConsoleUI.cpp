#include "SUSConsoleUI.h"

#include <iostream>
#include <memory>
#include <limits>
#include <optional>

// ==================== SusConsoleUI ====================

// The constructor: tells the parent class each cell is 3 characters wide.
SusConsoleUI::SusConsoleUI() : bgf::ConsoleUI<char>(3)
{
}

// Creates one player: asks for the name and the type, then builds the right kind.
std::shared_ptr<bgf::Player<char>> SusConsoleUI::create_one_player(const std::string &label, char letter)
{
    std::string player_name = prompt_player_name(label);
    bgf::PlayerType player_type = prompt_player_type(label);

    if (player_type == bgf::PlayerType::HUMAN)
    {
        return std::make_shared<bgf::Player<char>>(player_name, letter, bgf::PlayerType::HUMAN);
    }

    // Random computer, or Smart AI (not written yet, so it also plays randomly).
    if (player_type == bgf::PlayerType::AI)
    {
        std::cout << "Smart AI is not available yet, using a random computer player.\n";
    }
    return std::make_shared<bgf::RandomPlayer<char>>(player_name, letter);
}

// Creates both players. The first plays S and the second plays U.
std::array<std::shared_ptr<bgf::Player<char>>, 2> SusConsoleUI::setup_players()
{
    std::shared_ptr<bgf::Player<char>> first_player = create_one_player("Player 1 (plays S)", 'S');
    std::shared_ptr<bgf::Player<char>> second_player = create_one_player("Player 2 (plays U)", 'U');

    return {first_player, second_player};
}

// Asks the human for a row and a column, and keeps asking until they are valid.
std::optional<bgf::Move<char>> SusConsoleUI::get_human_move(const bgf::Player<char> &player)
{
    int row_entered;
    int column_entered;

    std::cout << "\n"
              << player.get_name() << " (" << player.get_symbol()
              << "), enter row and column (0 to 2): ";

    // The loop repeats while the input is not two numbers between 0 and 2.
    while (!(std::cin >> row_entered >> column_entered) || row_entered < 0 || row_entered > 2 || column_entered < 0 || column_entered > 2)
    {
        std::cin.clear();                                                   // clear the error
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // throw away the bad input
        std::cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }

    return bgf::Move<char>(row_entered, column_entered, player.get_symbol());
}