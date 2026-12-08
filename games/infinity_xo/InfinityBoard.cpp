#include "InfinityBoard.h"
#include <optional>

InfinityBoard::InfinityBoard() : bgf::Board<char>(3, 3, BLANK) {}

bool InfinityBoard::update_board(const bgf::Move<char> &move)
{
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK)
        return false;
    if (sym != 'X' && sym != 'O')
        return false;

    auto &pieces = (sym == 'X') ? x_pieces : o_pieces;

    if (pieces.size() >= MAX_PIECES)
    {
        const auto &oldest = pieces.front();
        board[oldest.get_x()][oldest.get_y()] = BLANK;
        pieces.pop_front();
    }

    board[x][y] = sym;
    pieces.push_back(move);
    history.push_back(move);
    ++n_moves;
    return true;
}

bool InfinityBoard::undo_move(const bgf::Move<char> &move)
{
    if (history.empty())
        return false;

    const bgf::Move<char> last = history.back();

    if (last.get_x() != move.get_x() ||
        last.get_y() != move.get_y() ||
        last.get_symbol() != move.get_symbol())
        return false;

    char sym = last.get_symbol();
    auto &pieces = (sym == 'X') ? x_pieces : o_pieces;

    std::optional<bgf::Move<char>> removed;
    std::size_t count = 0;
    for (auto it = history.rbegin(); it != history.rend(); ++it)
    {
        if (it->get_symbol() == sym && ++count == MAX_PIECES + 1)
        {
            removed = *it;
            break;
        }
    }

    board[last.get_x()][last.get_y()] = BLANK;
    pieces.pop_back();

    if (removed)
    {
        board[removed->get_x()][removed->get_y()] = sym;
        pieces.push_front(*removed);
    }

    history.pop_back();
    --n_moves;
    return true;
}

bool InfinityBoard::is_win(const bgf::Player<char> &player) const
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

bool InfinityBoard::is_draw(const bgf::Player<char> &player) const
{
    return false;
}

std::unique_ptr<bgf::Board<char>> InfinityBoard::clone() const
{
    return std::make_unique<InfinityBoard>(*this);
}

std::vector<bgf::Move<char>> InfinityBoard::get_valid_moves(char symbol) const
{
    std::vector<bgf::Move<char>> moves;
    moves.reserve(rows * columns);

    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < columns; ++j)
            if (board[i][j] == BLANK)
                moves.emplace_back(i, j, symbol);

    return moves;
}
