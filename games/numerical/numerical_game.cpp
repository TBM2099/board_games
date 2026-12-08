#include "numerical_game.h"
#include <iostream>

// ==================== NumericalBoard ====================

NumericalBoard::NumericalBoard()
    : bgf::Board<int>(3, 3, Blank)
{
}

bool NumericalBoard::odd_turn() const
{
    return (n_moves % 2 == 0);
}

bool NumericalBoard::AllowrdNumber(int num) const
{
    if (num < 1 || num > 9)
    {
        return false;
    }
    if (TheUsed_Number.count(num) > 0)
    {
        return false;
    }

    if (odd_turn())
    {
        return (num % 2 == 1);
    }
    else
    {
        return (num % 2 == 0);
    }
}

bool NumericalBoard::update_board(const bgf::Move<int> &move)
{
    int x = move.get_x();
    int y = move.get_y();
    int num = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != Blank)
    {
        return false;
    }

    if (!AllowrdNumber(num))
    {
        return false;
    }

    board[x][y] = num;
    TheUsed_Number.insert(num);
    ++n_moves;
    return true;
}

bool NumericalBoard::is_win(const bgf::Player<int> &player) const
{
    for (int i = 0; i < 3; ++i)
    {
        if (board[i][0] != Blank && board[i][1] != Blank && board[i][2] != Blank)
        {
            if (board[i][0] + board[i][1] + board[i][2] == 15)
            {
                return true;
            }
        }
        if (board[0][i] != Blank && board[1][i] != Blank && board[2][i] != Blank)
        {
            if (board[0][i] + board[1][i] + board[2][i] == 15)
            {
                return true;
            }
        }
    }

    if (board[0][0] != Blank && board[1][1] != Blank && board[2][2] != Blank)
    {
        if (board[0][0] + board[1][1] + board[2][2] == 15)
        {
            return true;
        }
    }

    if (board[0][2] != Blank && board[1][1] != Blank && board[2][0] != Blank)
    {
        if (board[0][2] + board[1][1] + board[2][0] == 15)
        {
            return true;
        }
    }

    return false;
}

bool NumericalBoard::is_draw(const bgf::Player<int> &player) const
{
    return (n_moves == 9 && !is_win(player));
}

std::vector<bgf::Move<int>> NumericalBoard::get_valid_moves(int symbol) const
{
    std::vector<bgf::Move<int>> moves;

    for (int i = 0; i < rows; ++i)
    {
        for (int j = 0; j < columns; ++j)
        {
            if (board[i][j] == Blank)
            {
                for (int num = 1; num <= 9; ++num)
                {
                    if (AllowrdNumber(num))
                    {
                        moves.emplace_back(i, j, num);
                    }
                }
            }
        }
    }
    return moves;
}

// ==================== The_Random_Player ====================

The_Random_Player::The_Random_Player(std::string name, int symbol)
    : bgf::Player<int>(name, symbol, bgf::PlayerType::RANDOM)
{
}

std::optional<bgf::Move<int>> The_Random_Player::choose_move()
{
    const bgf::Board<int> *board = this->get_board_ptr();
    if (!board)
    {
        return std::nullopt;
    }

    std::vector<bgf::Move<int>> valid_moves = board->get_valid_moves(this->symbol);
    if (valid_moves.empty())
    {
        return std::nullopt;
    }

    std::uniform_int_distribution<int> dist(0, static_cast<int>(valid_moves.size()) - 1);
    return valid_moves[dist(rng)];
}