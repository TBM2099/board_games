#pragma once

#include "../../core/BoardGame_Framework.h"
#include "../common/MinimaxPlayer.h"
#include <array>
#include <memory>
#include <optional>
#include <set>
#include <string>
#include <vector>

class NumericalBoard : public bgf::Board<int>
{
    friend class NumericalMinimaxPlayer;

private:
    static constexpr int Blank = 0;
    std::set<int> TheUsed_Number;

    bool odd_turn() const;
    bool AllowrdNumber(int num) const;

public:
    NumericalBoard();

    bool update_board(const bgf::Move<int> &move) override;
    bool undo_move(const bgf::Move<int> &move) override;
    bool is_win(const bgf::Player<int> &player) const override;
    bool is_draw(const bgf::Player<int> &player) const override;

    std::unique_ptr<bgf::Board<int>> clone() const override;
    std::vector<bgf::Move<int>> get_valid_moves(int symbol) const override;
};

class NumericalMinimaxPlayer : public MinimaxPlayer<int>
{
protected:
    std::vector<bgf::Move<int>> get_candidate_moves(
        const bgf::Board<int> &board, bool is_maximizing) const override;
    int get_max_depth() const override;
    int evaluate_heuristic(const bgf::Board<int> &board) const override;

public:
    NumericalMinimaxPlayer(std::string name, int self_symbol, int oppo_symbol);
};