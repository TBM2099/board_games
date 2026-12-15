#include "four_X_fourBoard.h"
#include <cstdlib>

four_X_fourBoard::four_X_fourBoard() : bgf::Board<char>(SIZE, SIZE, BLANK)
{
    board[0] = {'O', 'X', 'O', 'X'};
    board[3] = {'X', 'O', 'X', 'O'};
}

bool four_X_fourBoard::is_legal(const bgf::Move<char> &move) const
{
    if (!move.has_origin())
        return false;

    int from_x = *move.get_from_x();
    int from_y = *move.get_from_y();
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(from_x, from_y) || !in_bounds(x, y))
        return false;
    if (board[from_x][from_y] != move.get_symbol() || board[x][y] != BLANK)
        return false;

    // Exactly one step, horizontal or vertical
    return std::abs(x - from_x) + std::abs(y - from_y) == 1;
}

bool four_X_fourBoard::update_board(const bgf::Move<char> &move)
{
    if (!is_legal(move))
        return false;

    board[*move.get_from_x()][*move.get_from_y()] = BLANK;
    board[move.get_x()][move.get_y()] = move.get_symbol();
    ++n_moves;
    return true;
}

bool four_X_fourBoard::undo_move(const bgf::Move<char> &move)
{
    if (!move.has_origin() || !in_bounds(move.get_x(), move.get_y()) ||
        board[move.get_x()][move.get_y()] != move.get_symbol())
        return false;

    board[move.get_x()][move.get_y()] = BLANK;
    board[*move.get_from_x()][*move.get_from_y()] = move.get_symbol();
    --n_moves;
    return true;
}

std::vector<std::array<char, 3>> four_X_fourBoard::get_lines() const
{
    // right, down, down-right, down-left
    const int steps[4][2] = {{0, 1}, {1, 0}, {1, 1}, {1, -1}};
    std::vector<std::array<char, 3>> lines;

    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < columns; ++j)
            for (const auto &step : steps)
            {
                int dx = step[0];
                int dy = step[1];

                if (in_bounds(i + 2 * dx, j + 2 * dy))
                    lines.push_back({board[i][j],
                                     board[i + dx][j + dy],
                                     board[i + 2 * dx][j + 2 * dy]});
            }

    return lines;
}

bool four_X_fourBoard::is_win(const bgf::Player<char> &player) const
{
    char s = player.get_symbol();

    for (const auto &line : get_lines())
        if (line[0] == s && line[1] == s && line[2] == s)
            return true;

    return false;
}

bool four_X_fourBoard::is_draw(const bgf::Player<char> &player) const
{
    if (is_win(player))
        return false;

    char opponent = (player.get_symbol() == 'X') ? 'O' : 'X';

    // Move limit stops endless games; a blocked opponent cannot play
    return n_moves >= MAX_MOVES || get_valid_moves(opponent).empty();
}

std::unique_ptr<bgf::Board<char>> four_X_fourBoard::clone() const
{
    return std::make_unique<four_X_fourBoard>(*this);
}

std::vector<bgf::Move<char>> four_X_fourBoard::get_valid_moves(char symbol) const
{
    const int steps[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
    std::vector<bgf::Move<char>> moves;

    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < columns; ++j)
            for (const auto &step : steps)
            {
                // Move(to_x, to_y, symbol, from_x, from_y)
                bgf::Move<char> move(i + step[0], j + step[1], symbol, i, j);

                if (is_legal(move))
                    moves.push_back(move);
            }

    return moves;
}

// ==================== minimax ====================

four_X_fourMinimaxPlayer::four_X_fourMinimaxPlayer(std::string name, char symbol, char opponent_symbol)
    : MinimaxPlayer<char>(name, symbol, opponent_symbol)
{
}

int four_X_fourMinimaxPlayer::get_max_depth() const
{
    // Pieces can move back and forth forever, so the search must stop somewhere
    return 5;
}

int four_X_fourMinimaxPlayer::evaluate_heuristic(const bgf::Board<char> &board) const
{
    const auto *game_board = dynamic_cast<const four_X_fourBoard *>(&board);
    if (!game_board)
        return 0;

    int score = 0;

    for (const auto &line : game_board->get_lines())
    {
        int mine = 0;
        int theirs = 0;

        for (char cell : line)
        {
            if (cell == this->symbol)
                ++mine;
            else if (cell == this->opp_symbol)
                ++theirs;
        }

        if (theirs == 0 && mine == 2)
            score += 10;
        if (mine == 0 && theirs == 2)
            score -= 10;
    }

    return score;
}