#pragma once

#include "../../core/BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

// ==================== The board: the rules of the game ====================
class SusBoard : public bgf::Board<char>
{
private:
    static constexpr char BLANK = ' ';
    int ScorePlayer_S = 0;
    int ScorePlayer_U = 0;

    // Our own helper: counts how many S-U-S lines exist on the whole board right now.
    int count_all_sus_lines() const;

public:
    SusBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_lose(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

// ==================== The screen: talks to the human ====================
class SusConsoleUI : public bgf::ConsoleUI<char>
{
private:
    // Our own helper: creates one player (human or computer).
    std::shared_ptr<bgf::Player<char>> create_one_player(const std::string& label, char letter);

public:
    SusConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};