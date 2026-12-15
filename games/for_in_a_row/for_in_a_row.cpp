#include "for_in_a_row.h"
#include <iostream>
#include <limits>




FourInRowBoard::FourInRowBoard() : bgf::Board<char>(6, 7, BLANK)
{
}

// Row 5 is the bottom of the board. We search from the bottom up
// and return the first empty row. If the column is full we return -1.
int FourInRowBoard::find_lowest_empty_row(int column) const
{
    for (int row = 5; row >= 0; row--)
    {
        if (board[row][column] == BLANK)
        {
            return row;
        }
    }
    return -1;
}

// Drops a piece into a column. The player chooses ONLY the column,
// so we ignore move.get_x() and find the row ourselves.
bool FourInRowBoard::update_board(const bgf::Move<char>& move)
{
    int column = move.get_y();
    char letter = move.get_symbol();

    // Reject a column outside the board.
    if (column < 0 || column > 6)
    {
        return false;
    }
    // Reject a letter that is not X or O.
    if (letter != 'X' && letter != 'O')
    {
        return false;
    }

    int landing_row = find_lowest_empty_row(column);

    // Reject if the column is full.
    if (landing_row == -1)
    {
        return false;
    }

    board[landing_row][column] = letter;
    n_moves++;
    return true;
}

// Does this player have four pieces in a row? We check 4 directions.
bool FourInRowBoard::is_win(const bgf::Player<char>& player) const
{
    char letter = player.get_symbol();

    // Direction 1: horizontal (a row of 4 going right).
    for (int row = 0; row < 6; row++)
    {
        for (int column = 0; column <= 3; column++)
        {
            if (board[row][column] == letter && board[row][column + 1] == letter
                && board[row][column + 2] == letter && board[row][column + 3] == letter)
            {
                return true;
            }
        }
    }

    // Direction 2: vertical (a column of 4 going down).
    for (int row = 0; row <= 2; row++)
    {
        for (int column = 0; column < 7; column++)
        {
            if (board[row][column] == letter && board[row + 1][column] == letter
                && board[row + 2][column] == letter && board[row + 3][column] == letter)
            {
                return true;
            }
        }
    }

    // Direction 3: diagonal going down and to the right.
    for (int row = 0; row <= 2; row++)
    {
        for (int column = 0; column <= 3; column++)
        {
            if (board[row][column] == letter && board[row + 1][column + 1] == letter
                && board[row + 2][column + 2] == letter && board[row + 3][column + 3] == letter)
            {
                return true;
            }
        }
    }

    // Direction 4: diagonal going down and to the left.
    for (int row = 0; row <= 2; row++)
    {
        for (int column = 3; column < 7; column++)
        {
            if (board[row][column] == letter && board[row + 1][column - 1] == letter
                && board[row + 2][column - 2] == letter && board[row + 3][column - 3] == letter)
            {
                return true;
            }
        }
    }

    return false;
}

// Draw: the board is full (6 x 7 = 42 pieces) and nobody won.
bool FourInRowBoard::is_draw(const bgf::Player<char>& player) const
{
    return n_moves == 42 && !is_win(player);
}

// Returns one possible move for every column that is not full.
std::vector<bgf::Move<char>> FourInRowBoard::get_valid_moves(char symbol) const
{
    std::vector<bgf::Move<char>> valid_moves;

    for (int column = 0; column < 7; column++)
    {
        int landing_row = find_lowest_empty_row(column);

        if (landing_row != -1)
        {
            bgf::Move<char> possible_move(landing_row, column, symbol);
            valid_moves.push_back(possible_move);
        }
    }

    return valid_moves;
}

// ==================== FourInRowConsoleUI ====================

// The constructor: tells the parent class each cell is 3 characters wide.
FourInRowConsoleUI::FourInRowConsoleUI() : bgf::ConsoleUI<char>(3)
{
}

// Creates one player: asks for the name and the type, then builds the right kind.
std::shared_ptr<bgf::Player<char>> FourInRowConsoleUI::create_one_player(const std::string& label, char letter)
{
    std::string player_name = prompt_player_name(label);

   
    std::cout << "Choose " << label << " type:\n"
              << "1. Human\n"
              << "2. Random Computer\n> ";

    int choice;
    while (!(std::cin >> choice) || choice < 1 || choice > 2)
    {
        std::cin.clear();                                                    // clear the error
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

    return { first_player, second_player };
}

// Asks the human for a column only (0 to 6), and keeps asking until it is valid.
std::optional<bgf::Move<char>> FourInRowConsoleUI::get_human_move(const bgf::Player<char>& player)
{
    int column_entered;

    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
              << "), enter a column (0 to 6): ";

    while (!(std::cin >> column_entered) || column_entered < 0 || column_entered > 6)
    {
        std::cin.clear();                                                    // clear the error
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // throw away the bad input
        std::cout << "Invalid input. Please enter a number between 0 and 6: ";
    }

    // The row is 0 here only as a placeholder: the board finds the real row by itself.
    return bgf::Move<char>(0, column_entered, player.get_symbol());
}