#pragma once

#include "../../core/BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

// ==================== MemoryXOBoard ====================
// Same rules as classic X-O, but every placed mark is hidden on screen.
// The board still stores the REAL symbols, so is_win works normally.
class MemoryXOBoard : public bgf::Board<char>
{
private:
    static constexpr char BLANK = ' ';  // empty cell
    static constexpr char HIDDEN = '#'; // what the players see for a filled cell

public:
    MemoryXOBoard();

    // The 3 mandatory blanks
    bool update_board(const bgf::Move<char> &move) override;
    bool is_win(const bgf::Player<char> &player) const override;
    bool is_draw(const bgf::Player<char> &player) const override;

    // The special function of this game: what the players SEE (not what is stored)
    std::vector<std::vector<char>> get_display_matrix() const override;

    // Optional: needed only for the Random Computer player
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

// ==================== MemoryXOConsoleUI ====================
class MemoryXOConsoleUI : public bgf::ConsoleUI<char>
{
public:
    MemoryXOConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char> &player) override;
};