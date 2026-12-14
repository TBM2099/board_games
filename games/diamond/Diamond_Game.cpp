#include "Diamond_Game.h"
#include <cstdlib>
#include <vector>
#include <memory>

DiamondBoard::DiamondBoard() : bgf::Board<char>(DIM_, DIM_, BLANK) {};

bool DiamondBoard::update_board(const bgf::Move<char> &move)
{
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!is_diamond(x, y) || board[x][y] != BLANK)
    {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool DiamondBoard::is_diamond(int x, int y) const
{

    if (!in_bounds(x, y))
    {
        return false;
    }

    int center = DIM_ / 2;
    if (!(std::abs(center - x) + std::abs(center - y) <= center))
    {
        return false;
    }

    return true;
}

bool DiamondBoard::undo_move(const bgf::Move<char> &move)
{
    int x = move.get_x();
    int y = move.get_y();

    if (!(is_diamond(x, y)) || board[x][y] == BLANK)
    {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

bool DiamondBoard::is_diamond(int x, int y) const
{
    if (!in_bounds(x, y))
        return false;

    int center = DIM_ / 2;
    return (std::abs(center - x) + std::abs(center - y)) <= center;
}

bool DiamondBoard::check_line_from(int x, int y, Direction dir, char symbol, int target_len) const
{
    auto [dx, dy] = DIR_STEPS[static_cast<int>(dir)];

    for (int step = 0; step < target_len; ++step)
    {
        int nx = x + step * dx;
        int ny = y + step * dy;

        if (!is_diamond(nx, ny) || board[nx][ny] != symbol)
        {
            return false;
        }
    }
    return true;
}

std::array<bool, 4> DiamondBoard::get_line_directions(char symbol, int target_len) const
{
    std::array<bool, 4> found_dirs = {false, false, false, false};
    if (symbol == BLANK)
        return found_dirs;

    for (int x = 0; x < DIM_; ++x)
    {
        for (int y = 0; y < DIM_; ++y)
        {
            if (!is_diamond(x, y) || board[x][y] != symbol)
                continue;

            for (int d = 0; d < 4; ++d)
            {
                if (found_dirs[d])
                    continue;

                auto dir = static_cast<Direction>(d);
                if (check_line_from(x, y, dir, symbol, target_len))
                {
                    found_dirs[d] = true;
                }
            }
        }
    }
    return found_dirs;
}

bool DiamondBoard::is_win(const bgf::Player<char> &player) const
{
    char sym = player.get_symbol();
    std::array<bool, 4> dirs4 = get_line_directions(sym, 4);
    std::array<bool, 4> dirs3 = get_line_directions(sym, 3);

    for (int i = 0; i < 4; ++i)
    {
        if (!dirs4[i])
            continue;

        for (int j = 0; j < 4; ++j)
        {
            if (i != j && dirs3[j])
            {
                return true;
            }
        }
    }
    return false;
}

bool DiamondBoard::is_draw(const bgf::Player<char> &player) const
{
    return n_moves == MAX_MOVES;
}

std::vector<bgf::Move<char>> DiamondBoard::get_valid_moves(char symbol) const
{
    std::vector<bgf::Move<char>> moves;
    moves.reserve(MAX_MOVES - n_moves);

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

std::unique_ptr<bgf::Board<char>> DiamondBoard::clone() const
{
    return std::make_unique<DiamondBoard>(*this);
}

//======================= DiamondMinimaxPlayer ========================

DiamondMinimaxPlayer::DiamondMinimaxPlayer(std::string name, char self_symbol, char oppo_symbol)
    : MinimaxPlayer<char>(std::move(name), self_symbol, oppo_symbol)
{
}

int DiamondMinimaxPlayer::get_max_depth() const
{
    // Depth 5 balances strong lookahead with fast response on a 13-cell board
    return 5;
}

int DiamondMinimaxPlayer::evaluate_heuristic(const bgf::Board<char> &board) const
{
    const auto *d_board = dynamic_cast<const DiamondBoard *>(&board);
    if (!d_board)
        return 0;

    auto score_for = [&](char sym) -> int
    {
        int score = 0;

        // 1. Center cell (2, 2) is the only cell shared by both 5-cell lines and both diagonals
        int center = DiamondBoard::DIM_ / 2;
        if (d_board->get_cell(center, center) == sym)
        {
            score += 40;
        }

        // 2. Count distinct directions containing lines of length 3 and length 2
        std::array<bool, 4> dirs3 = d_board->get_line_directions(sym, 3);
        std::array<bool, 4> dirs2 = d_board->get_line_directions(sym, 2);

        int count3 = 0;
        int count2 = 0;
        for (int d = 0; d < 4; ++d)
        {
            if (dirs3[d])
                ++count3;
            if (dirs2[d])
                ++count2;
        }

        score += count3 * 120;
        score += count2 * 25;

        // 3. Having 3-in-a-row in at least two different directions is one step away from winning
        if (count3 >= 2)
        {
            score += 200;
        }

        return score;
    };

    return score_for(this->symbol) - score_for(opp_symbol);
}