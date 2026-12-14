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
