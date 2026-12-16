#include "SUS_Game.h"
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
            number_of_sus_lines++; // row i reads S-U-S
        }
        if (board[0][i] == 'S' && board[1][i] == 'U' && board[2][i] == 'S')
        {
            number_of_sus_lines++; // column i reads S-U-S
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
bool SusBoard::update_board(const bgf::Move<char> &move)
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
bool SusBoard::is_win(const bgf::Player<char> &player) const
{
    if (n_moves != 9)
    {
        return false; // the game is not over yet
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
bool SusBoard::is_lose(const bgf::Player<char> &player) const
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
bool SusBoard::is_draw(const bgf::Player<char> &player) const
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
