#pragma once

#include "../../core/BoardGame_Framework.h"
#include "../common/MinimaxPlayer.h"

#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

class MisereBoard : public bgf::Board<char>
{
private:
    static constexpr char BLANK = ' ';

public:
    MisereBoard();

    bool update_board(const bgf::Move<char> &move) override;
    bool undo_move(const bgf::Move<char> &move) override;
    bool is_win(const bgf::Player<char> &player) const override;
    bool is_lose(const bgf::Player<char> &player) const override;
    bool is_draw(const bgf::Player<char> &player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

// ===================MisereMinimaxPlayer =========================

class MisereMinimaxPlayer : public MinimaxPlayer<char>
{
public:
    MisereMinimaxPlayer(std::string name, char self_symbol, char oppo_symbol);
};