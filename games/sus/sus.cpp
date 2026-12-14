#include "sus.h"
#include <iostream>
#include <limits>

// ==================== SusBoard ====================


SusBoard::SusBoard() : bgf::Board<char>(3, 3, BLANK)
{
}

// Counts every S-U-S line currently on the board (3 rows, 3 columns, 2 diagonals).
int SusBoard::count_all_sus_lines() const
{
    int number_of_sus_lines = 0;

    // Check the 3 rows and the 3 columns.
    for (int i = 0; i < 3; i++)
    {
        if (board[i][0] == 'S' && board[i][1] == 'U' && board[i][2] == 'S')
        {
            number_of_sus_lines++;   // row i reads S-U-S
        }
        if (board[0][i] == 'S' && board[1][i] == 'U' && board[2][i] == 'S')
        {
            number_of_sus_lines++;   // column i reads S-U-S
        }
    }

    // Check the 2 diagonals.
    if (board[0][0] == 'S' && board[1][1] == 'U' && board[2][2] == 'S')
    {
        number_of_sus_lines++;
    }
    if (board[0][2] == 'S' && board[1][1] == 'U' && board[2][0] == 'S')
    {
        number_of_sus_lines++;
    }

    return number_of_sus_lines;
}

// Puts a letter on the board and gives points to the player who made the move.
bool SusBoard::update_board(const bgf::Move<char>& move)
{
    int row = move.get_x();
    int column = move.get_y();
    char letter = move.get_symbol();

    // Reject the move if the cell is outside the board or already taken.
    if (!in_bounds(row, column) || board[row][column] != BLANK)
    {
        return false;
    }
    // Reject the move if the letter is not S or U.
    if (letter != 'S' && letter != 'U')
    {
        return false;
    }

    // Count the lines BEFORE and AFTER placing the letter.
    // The difference is how many new S-U-S lines this move created.
    int lines_before = count_all_sus_lines();

    board[row][column] = letter;
    n_moves++;

    int lines_after = count_all_sus_lines();
    int points_gained = lines_after - lines_before;

    if (letter == 'S')
    {
        ScorePlayer_S = ScorePlayer_S + points_gained;
    }
    else
    {
        ScorePlayer_U = ScorePlayer_U + points_gained;
    }

    return true;
}


// Only decided when the board is full.
bool SusBoard::is_win(const bgf::Player<char>& player) const
{
    if (n_moves != 9)
    {
        return false;   // the game is not over yet
    }

    if (player.get_symbol() == 'S')
    {
        return ScorePlayer_S > ScorePlayer_U;
    }
    else
    {
        return ScorePlayer_U > ScorePlayer_S;
    }
}

//  Only decided when the board is full.
bool SusBoard::is_lose(const bgf::Player<char>& player) const
{
    if (n_moves != 9)
    {
        return false;
    }

    if (player.get_symbol() == 'S')
    {
        return ScorePlayer_S < ScorePlayer_U;
    }
    else
    {
        return ScorePlayer_U < ScorePlayer_S;
    }
}

// Is it a draw? The board is full and both scores are equal.
bool SusBoard::is_draw(const bgf::Player<char>& player) const
{
    return n_moves == 9 && ScorePlayer_S == ScorePlayer_U;
}

// Makes a full copy of this board (used by the smart player later).
std::unique_ptr<bgf::Board<char>> SusBoard::clone() const
{
    return std::make_unique<SusBoard>(*this);
}

// Returns every empty cell as a possible move (used by the random computer player).
std::vector<bgf::Move<char>> SusBoard::get_valid_moves(char symbol) const
{
    std::vector<bgf::Move<char>> valid_moves;

    for (int row = 0; row < 3; row++)
    {
        for (int column = 0; column < 3; column++)
        {
            if (board[row][column] == BLANK)
            {
                bgf::Move<char> possible_move(row, column, symbol);
                valid_moves.push_back(possible_move);
            }
        }
    }

    return valid_moves;
}

// ==================== SusConsoleUI ====================

// The constructor: tells the parent class each cell is 3 characters wide.
SusConsoleUI::SusConsoleUI() : bgf::ConsoleUI<char>(3)
{
}

// Creates one player: asks for the name and the type, then builds the right kind.
std::shared_ptr<bgf::Player<char>> SusConsoleUI::create_one_player(const std::string& label, char letter)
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

    return { first_player, second_player };
}

// Asks the human for a row and a column, and keeps asking until they are valid.
std::optional<bgf::Move<char>> SusConsoleUI::get_human_move(const bgf::Player<char>& player)
{
    int row_entered;
    int column_entered;

    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
              << "), enter row and column (0 to 2): ";

    // The loop repeats while the input is not two numbers between 0 and 2.
    while (!(std::cin >> row_entered >> column_entered)
           || row_entered < 0 || row_entered > 2
           || column_entered < 0 || column_entered > 2)
    {
        std::cin.clear();                                                    // clear the error
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // throw away the bad input
        std::cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }

    return bgf::Move<char>(row_entered, column_entered, player.get_symbol());
}