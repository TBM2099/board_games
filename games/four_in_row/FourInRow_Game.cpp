#include "FourInRow_Game.h"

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
bool FourInRowBoard::update_board(const bgf::Move<char> &move)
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
bool FourInRowBoard::is_win(const bgf::Player<char> &player) const
{
    char letter = player.get_symbol();

    // Direction 1: horizontal (a row of 4 going right).
    for (int row = 0; row < 6; row++)
    {
        for (int column = 0; column <= 3; column++)
        {
            if (board[row][column] == letter && board[row][column + 1] == letter && board[row][column + 2] == letter && board[row][column + 3] == letter)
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
            if (board[row][column] == letter && board[row + 1][column] == letter && board[row + 2][column] == letter && board[row + 3][column] == letter)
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
            if (board[row][column] == letter && board[row + 1][column + 1] == letter && board[row + 2][column + 2] == letter && board[row + 3][column + 3] == letter)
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
            if (board[row][column] == letter && board[row + 1][column - 1] == letter && board[row + 2][column - 2] == letter && board[row + 3][column - 3] == letter)
            {
                return true;
            }
        }
    }

    return false;
}

// Draw: the board is full (6 x 7 = 42 pieces) and nobody won.
bool FourInRowBoard::is_draw(const bgf::Player<char> &player) const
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
