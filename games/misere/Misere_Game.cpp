#include "Misere_Game.h"
#include <algorithm>

// ==================== MisereBoard ====================

MisereBoard::MisereBoard()
    : bgf::Board<char>(3, 3, BLANK)
{
}

bool MisereBoard::update_board(const bgf::Move<char> &move)
{
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK)
    {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool MisereBoard::undo_move(const bgf::Move<char> &move)
{
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK)
    {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}
bool MisereBoard::is_win(const bgf::Player<char> &player) const
{
    return false;
}
bool MisereBoard::is_lose(const bgf::Player<char> &player) const
{
    char s = player.get_symbol();

    for (int i = 0; i < 3; ++i)
    {
        if ((board[i][0] == s && board[i][1] == s && board[i][2] == s) ||
            (board[0][i] == s && board[1][i] == s && board[2][i] == s))
        {
            return true;
        }
    }

    return (board[0][0] == s && board[1][1] == s && board[2][2] == s) ||
           (board[0][2] == s && board[1][1] == s && board[2][0] == s);
}

bool MisereBoard::is_draw(const bgf::Player<char> &player) const
{
    return n_moves == 9 && !is_lose(player);
}

std::unique_ptr<bgf::Board<char>> MisereBoard::clone() const
{
    return std::make_unique<MisereBoard>(*this);
}

std::vector<bgf::Move<char>> MisereBoard::get_valid_moves(char symbol) const
{
    std::vector<bgf::Move<char>> moves;
    moves.reserve(9 - n_moves);

    for (int i = 0; i < rows; ++i)
    {
        for (int j = 0; j < columns; ++j)
        {
            if (board[i][j] == BLANK)
            {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

//=====================MisereMinimaxPlayer======================

MisereMinimaxPlayer::MisereMinimaxPlayer(std::string name,
                                         char self_symbol, char oppo_symbol) : MinimaxPlayer(name, self_symbol, oppo_symbol) {}
