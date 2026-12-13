#pragma once

#include "../../core/BoardGame_Framework.h" // Your bgf header
#include <array>
#include <unordered_set>
#include <memory>
#include <optional>
#include <string>
#include <vector>


// ==================== WordBoard ====================

class WordBoard : public bgf::Board<char>
{
private:
    static constexpr char BLANK = ' ';
    static std::unordered_set<std::string> dictionary;
    static void load_dictionary();
    std::vector<std::string> extract_words() const;
    static bool is_valid_word(const std::string& word);
    std::vector<std::string> find_valid_words() const;
public:
    WordBoard();

    bool update_board(const bgf::Move<char> &move) override;

    bool undo_move(const bgf::Move<char> &move) override;
    
    
    bool is_win(const bgf::Player<char> &player) const override;
    bool is_draw(const bgf::Player<char> &player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

// ==================== WordConsoleUI ====================

class WordConsoleUI : public bgf::ConsoleUI<char>
{
public:
    WordConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char> &player) override;
};



// ==================== WordMinimaxPlayer ====================
// Smart AI. The difficulty is just "how many turns ahead it thinks" (max_depth):
//   1 = Easy, 2 = Medium, 3 = Hard
class WordMinimaxPlayer : public bgf::Player<char>
{
private:
    int max_depth;

    // Returns a score from the AI's point of view:
    //   positive = good for the AI, negative = good for the opponent, 0 = nothing special
    int minimax(bgf::Board<char>& sim_board, int depth_left, bool ai_turn) const;

public:
    WordMinimaxPlayer(std::string name, char symbol, int max_depth);

    std::optional<bgf::Move<char>> choose_move() override;
};









