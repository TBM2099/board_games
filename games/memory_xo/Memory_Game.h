#pragma once

#include "../../core/BoardGame_Framework.h"
#include "../common/MinimaxPlayer.h"

#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

// ==================== MemoryXOBoard ====================
class MemoryXOBoard : public bgf::Board<char>
{
private:
    static constexpr char BLANK = ' ';
    static constexpr char HIDDEN = '#';

public:
    MemoryXOBoard();

    bool update_board(const bgf::Move<char> &move) override;
    bool undo_move(const bgf::Move<char> &move) override;
    bool is_win(const bgf::Player<char> &player) const override;
    bool is_draw(const bgf::Player<char> &player) const override;

    std::vector<std::vector<char>> get_display_matrix() const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

// ==================== MemoryMinimaxPlayer ====================
class MemoryMinimaxPlayer : public MinimaxPlayer<char>
{
public:
    MemoryMinimaxPlayer(std::string name, char symbol);
    MemoryMinimaxPlayer(std::string name, char self_symbol, char oppo_symbol);
};