#include "../../games/memory_xo/Memory_Game.h"
#include "MemoryConsoleUI.h"

// ==================== MemoryConsoleUI ====================

MemoryConsoleUI::MemoryConsoleUI()
    : bgf::ConsoleUI<char>(3)
{
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> MemoryConsoleUI::setup_players()
{
    auto create_player = [this](const std::string &label, char symbol) -> std::shared_ptr<bgf::Player<char>>
    {
        std::string player_name = prompt_player_name(label);
        bgf::PlayerType player_type = prompt_player_type(label);

        switch (player_type)
        {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(player_name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<MemoryMinimaxPlayer>(player_name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(player_name, symbol, bgf::PlayerType::HUMAN);
        }
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')};
}

std::optional<bgf::Move<char>> MemoryConsoleUI::get_human_move(const bgf::Player<char> &player)
{
    int row_number;
    int column_number;
    std::cout << "\n"
              << player.get_name() << " (" << player.get_symbol()
              << "), enter row and column (0 to 2): ";

    while (!(std::cin >> row_number >> column_number) ||
           row_number < 0 || row_number > 2 || column_number < 0 || column_number > 2)
    {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }

    return bgf::Move<char>(row_number, column_number, player.get_symbol());
}