#include "5.5_xo.h"
#include <algorithm>
#include <iostream>
#include <limits>

// ==================== FiveByFiveBoard ====================

FiveByFiveBoard::FiveByFiveBoard()
    : bgf::Board<char>(5, 5, BLANK) {
}

bool FiveByFiveBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool FiveByFiveBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}


int FiveByFiveBoard::count_sequences(char symbol) const
{
    int sequences = 0;
    int count = 0;

    // Horizontal
    for (int i = 0; i < 5; i++)
    {
        count = 0;

        for (int j = 0; j < 5; j++)
        {
            if (board[i][j] == symbol)
                count++;
            else
            {
                if (count >= 3)
                    sequences++;

                count = 0;
            }
        }

        if (count >= 3)
            sequences++;
    }

    // Vertical
    for (int i = 0; i < 5; i++)
    {
        count = 0;

        for (int j = 0; j < 5; j++)
        {
            if (board[j][i] == symbol)
                count++;
            else
            {
                if (count >= 3)
                    sequences++;

                count = 0;
            }
        }

        if (count >= 3)
            sequences++;
    }

    // Diagonal (top-left to bottom-right)
    for (int start_col = 0; start_col < 5; start_col++)
    {
        int i = 0;
        int j = start_col;
        count = 0;

        while (i < 5 && j < 5)
        {
            if (board[i][j] == symbol)
                count++;
            else
            {
                if (count >= 3)
                    sequences++;

                count = 0;
            }

            i++;
            j++;
        }

        if (count >= 3)
            sequences++;
    }

    for (int start_row = 1; start_row < 5; start_row++)
    {
        int i = start_row;
        int j = 0;
        count = 0;

        while (i < 5 && j < 5)
        {
            if (board[i][j] == symbol)
                count++;
            else
            {
                if (count >= 3)
                    sequences++;

                count = 0;
            }

            i++;
            j++;
        }

        if (count >= 3)
            sequences++;
    }

    // Diagonal (top-right to bottom-left)
    for (int start_col = 0; start_col < 5; start_col++)
    {
        int i = 0;
        int j = start_col;
        count = 0;

        while (i < 5 && j >= 0)
        {
            if (board[i][j] == symbol)
                count++;
            else
            {
                if (count >= 3)
                    sequences++;

                count = 0;
            }

            i++;
            j--;
        }

        if (count >= 3)
            sequences++;
    }

    for (int start_row = 1; start_row < 5; start_row++)
    {
        int i = start_row;
        int j = 4;
        count = 0;

        while (i < 5 && j >= 0)
        {
            if (board[i][j] == symbol)
                count++;
            else
            {
                if (count >= 3)
                    sequences++;

                count = 0;
            }

            i++;
            j--;
        }

        if (count >= 3)
            sequences++;
    }

    return sequences;
}


bool FiveByFiveBoard::is_win(const Player<char>& player) const
{
    if (n_moves != 24)
        return false;

    char symbol = player.get_symbol();
    char opponent_symbol;

    if (symbol == 'X')
        opponent_symbol = 'O';
    else
        opponent_symbol = 'X';

    int player_sequences = count_sequences(symbol);
    int opponent_sequences = count_sequences(opponent_symbol);

    return player_sequences > opponent_sequences;
}

bool FiveByFiveBoard::is_lose(const Player<char>& player) const
{
    if (n_moves != 24)
        return false;

    char symbol = player.get_symbol();
    char opponent_symbol;

    if (symbol == 'X')
        opponent_symbol = 'O';
    else
        opponent_symbol = 'X';

    int player_sequences = count_sequences(symbol);
    int opponent_sequences = count_sequences(opponent_symbol);

    return player_sequences < opponent_sequences;
}

bool FiveByFiveBoard::is_draw(const Player<char>& player) const
{
    if (n_moves != 24)
        return false;

    return !is_win(player) && !is_lose(player);
}

std::unique_ptr<bgf::Board<char>>FiveByFiveBoard::clone() const {
    return std::make_unique<FiveByFiveBoard>(*this);
}

std::vector<bgf::Move<char>> FiveByFiveBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(24 - n_moves);

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

