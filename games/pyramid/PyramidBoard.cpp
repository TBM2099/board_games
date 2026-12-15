//*cpp .
#include "PyramidBoard.h"

PyramidBoard::PyramidBoard()
    : bgf::Board<char>(3, 5, BLANK)
{
    board[0][0] = WALL;
    board[0][1] = WALL;
    board[0][3] = WALL;
    board[0][4] = WALL;
    board[1][0] = WALL;
    board[1][4] = WALL;
}
bool PyramidBoard::update_board(const bgf::Move<char> &move)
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

std::vector<bgf::Move<char>> PyramidBoard::get_valid_moves(char symbol) const
{
    std::vector<bgf::Move<char>> moves;

    for (int i = 0; i < rows; ++i)
    {
        for (int j = 0; j < columns; ++j)
        {
            if (board[i][j] == BLANK)
            {
                moves.push_back(bgf::Move<char>(i, j, symbol));
            }
        }
    }

    return moves;
}
bool PyramidBoard::undo_move(const bgf::Move<char> &move)
{
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK || board[x][y] == WALL)
    {
        return false;
    }

    board[x][y] = BLANK;
    ++n_moves;
    return true;
}

std::unique_ptr<bgf::Board<char>> PyramidBoard::clone() const
{
    return std::make_unique<PyramidBoard>(*this);
}

bool PyramidBoard::is_win(const bgf::Player<char> &player) const
{
    char s = player.get_symbol();

    return (board[1][1] == s && board[1][2] == s && board[1][3] == s) ||
           (board[2][0] == s && board[2][1] == s && board[2][2] == s) ||
           (board[2][1] == s && board[2][2] == s && board[2][3] == s) ||
           (board[2][2] == s && board[2][3] == s && board[2][4] == s) ||
           (board[0][2] == s && board[1][2] == s && board[2][2] == s) ||
           (board[0][2] == s && board[1][1] == s && board[2][0] == s) ||
           (board[0][2] == s && board[1][3] == s && board[2][4] == s);
}

bool PyramidBoard::is_draw(const bgf::Player<char> &player) const
{
    return n_moves == 9 && !is_win(player);
}
