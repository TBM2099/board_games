#ifndef NUMERICAL_GAME_H
#define NUMERICAL_GAME_H

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <random>
#include <set>
#include <string>
#include <vector>

class numerical : public bgf::Board<int>
{
private:
    static constexpr int Blank = 0;
    std::set<int> TheUsed_Number;

    bool odd_turn() const;
    bool AllowrdNumber(int num) const;

public:
    numerical();

    bool update_board(const bgf::Move<int> &move) override;
    bool is_win(const bgf::Player<int> &player) const override;
    bool is_draw(const bgf::Player<int> &player) const override;
    std::vector<bgf::Move<int>> get_valid_moves(int symbol) const override;
};

class The_Random_Player : public bgf::Player<int>
{
private:
    std::mt19937 rng{std::random_device{}()};

public:
    The_Random_Player(std::string name, int symbol);
    std::optional<bgf::Move<int>> choose_move() override;
};

#endif
