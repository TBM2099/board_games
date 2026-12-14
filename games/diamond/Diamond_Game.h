#pragma once

#include "../../core/BoardGame_Framework.h"
#include "../common/MinimaxPlayer.h"

#include <vector>
#include <memory>
#include <string>
#include <utility>
#include <array>

class DiamondBoard : public bgf::Board<char>
{
    friend class DiamondMinimaxPlayer;

private:
    static constexpr char BLANK = ' ';
    static constexpr int DIM_ = 5; // must be an odd number
    static constexpr int MAX_MOVES = (DIM_ * DIM_ + 1) / 2;

    enum class Direction
    {
        HORIZONTAL = 0,
        VERTICAL = 1,
        MAIN_DIAG = 2,
        ANTI_DIAG = 3
    };

    static constexpr std::array<std::pair<int, int>, 4> DIR_STEPS = {{
        {0, 1}, // HORIZONTAL
        {1, 0}, // VERTICAL
        {1, 1}, // MAIN_DIAG
        {1, -1} // ANTI_DIAG
    }};

    bool check_line_from(int x, int y, Direction dir, char symbol, int target_len) const;
    std::array<bool, 4> get_line_directions(char symbol, int target_len) const;

public:
    DiamondBoard();

    bool update_board(const bgf::Move<char> &move) override;

    bool is_win(const bgf::Player<char> &player) const override;
    bool is_lose(const bgf::Player<char> &player) const override;
    bool is_draw(const bgf::Player<char> &player) const override;

    bool is_diamond(int x, int y) const;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
    bool undo_move(const bgf::Move<char> &move) override;
};

//======================= DiamondMinimaxPlayer ========================

//======================= DiamondMinimaxPlayer ========================

class DiamondMinimaxPlayer : public MinimaxPlayer<char>
{
protected:
    // Limit search depth so the AI responds quickly on a 13-cell board
    int get_max_depth() const override;

    // Evaluate non-terminal board states based on partial lines (lengths 2 and 3)
    int evaluate_heuristic(const bgf::Board<char> &board) const override;

public:
    DiamondMinimaxPlayer(std::string name, char self_symbol, char oppo_symbol);
};