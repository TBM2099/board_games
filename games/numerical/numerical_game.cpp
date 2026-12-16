#include "Numerical_Game.h"
#include <algorithm>
#include <iostream>
#include <utility>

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

bool NumericalBoard::undo_move(const bgf::Move<int> &move)
{
    int x = move.get_x();
    int y = move.get_y();
    int num = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] == Blank || board[x][y] != num)
    {
        return false;
    }

    board[x][y] = Blank;
    TheUsed_Number.erase(num);
    --n_moves;
    return true;
}

bool NumericalBoard::is_win(const bgf::Player<int> &player) const
{
    if (n_moves == 0)
        return false;

    // Player 1 (odd = 1) plays on odd move counts (1,3,5,7,9); Player 2 (even = 2) on even counts
    int last_mover_symbol = (n_moves % 2 == 1) ? 1 : 2;
    if (player.get_symbol() != last_mover_symbol)
    {
        return false;
    }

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

std::unique_ptr<bgf::Board<int>> NumericalBoard::clone() const
{
    return std::make_unique<NumericalBoard>(*this);
}

std::vector<bgf::Move<int>> NumericalBoard::get_valid_moves(int symbol) const
{
    (void)symbol;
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

// ==================== NumericalMinimaxPlayer ====================

NumericalMinimaxPlayer::NumericalMinimaxPlayer(std::string name, int self_symbol, int oppo_symbol)
    : MinimaxPlayer<int>(std::move(name), self_symbol, oppo_symbol)
{
}

std::vector<bgf::Move<int>> NumericalMinimaxPlayer::get_candidate_moves(
    const bgf::Board<int> &board, bool is_maximizing) const
{
    auto moves = board.get_valid_moves(is_maximizing ? this->symbol : opp_symbol);

    // Order center and corners first so Alpha-Beta pruning cuts branches faster
    auto cell_priority = [](const bgf::Move<int> &m) -> int
    {
        int x = m.get_x();
        int y = m.get_y();
        if (x == 1 && y == 1)
            return 0;
        if ((x == 0 || x == 2) && (y == 0 || y == 2))
            return 1;
        return 2;
    };

    std::stable_sort(moves.begin(), moves.end(), [&](const auto &a, const auto &b)
                     { return cell_priority(a) < cell_priority(b); });

    return moves;
}

int NumericalMinimaxPlayer::get_max_depth() const
{
    if (!this->boardPtr)
        return 4;

    int played = this->boardPtr->get_n_moves();
    if (played >= 4)
        return 9; // Exact full-tree search from move 5 onward
    if (played >= 2)
        return 5;
    return 4; // Fast lookahead on opening moves
}

int NumericalMinimaxPlayer::evaluate_heuristic(const bgf::Board<int> &board) const
{
    const auto *n_board = dynamic_cast<const NumericalBoard *>(&board);
    if (!n_board)
        return 0;

    int score = 0;
    bool next_is_odd = n_board->odd_turn();

    // 1. Center control bonus (participates in 4 lines)
    int center_val = n_board->get_cell(1, 1);
    if (center_val != NumericalBoard::Blank)
    {
        int owner = (center_val % 2 == 1) ? 1 : 2;
        int bonus = (center_val == 5) ? 35 : 20;
        score += (owner == this->symbol) ? bonus : -bonus;
    }

    // 2. Check all 8 lines for 2-filled + 1-empty cells where the needed number is still unused
    constexpr int lines[8][3][2] = {
        {{0, 0}, {0, 1}, {0, 2}},
        {{1, 0}, {1, 1}, {1, 2}},
        {{2, 0}, {2, 1}, {2, 2}},
        {{0, 0}, {1, 0}, {2, 0}},
        {{0, 1}, {1, 1}, {2, 1}},
        {{0, 2}, {1, 2}, {2, 2}},
        {{0, 0}, {1, 1}, {2, 2}},
        {{0, 2}, {1, 1}, {2, 0}}};

    for (const auto &line : lines)
    {
        int filled = 0;
        int sum = 0;

        for (const auto &cell : line)
        {
            int v = n_board->get_cell(cell[0], cell[1]);
            if (v != NumericalBoard::Blank)
            {
                ++filled;
                sum += v;
            }
        }

        if (filled == 2)
        {
            int needed = 15 - sum;
            if (needed >= 1 && needed <= 9 && n_board->TheUsed_Number.count(needed) == 0)
            {
                int threat_owner = (needed % 2 == 1) ? 1 : 2;
                bool immediate_turn = (threat_owner == 1 && next_is_odd) ||
                                      (threat_owner == 2 && !next_is_odd);
                int weight = immediate_turn ? 400 : 75;
                score += (threat_owner == this->symbol) ? weight : -weight;
            }
        }
    }

    return score;
}