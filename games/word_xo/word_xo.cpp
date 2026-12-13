#include "word_xo.h"
#include <algorithm>
#include <iostream>
#include <limits>
#include <cctype>
#include <fstream> 
#include <iostream>


// ==================== WordBoard ====================

std::unordered_set<std::string> WordBoard::dictionary;

WordBoard::WordBoard()
    : bgf::Board<char>(3, 3, BLANK) {
      
    if (dictionary.empty()) load_dictionary();

}

void WordBoard::load_dictionary() {
   
    std::ifstream file("data/dic.txt");

    if (!file.is_open()) return;
    

    std::string word;
    while (std::getline(file, word)) {
        dictionary.insert(word); 
    }
}


bool WordBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

   if (!in_bounds(x, y) || board[x][y] != BLANK) return false;
   if (sym < 'A' || sym > 'Z') return false;
    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool WordBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

std::vector<std::string> WordBoard::extract_words() const {
    std::vector<std::string> words;

    for (int i = 0; i < 3; i++) {
        std::string word = "";

        for (int j = 0; j < 3; j++) {
            word += board[i][j];
        }

        if (word.find(' ') == std::string::npos) {
            words.push_back(word);
        }
    }

    for (int j = 0; j < 3; j++) {
        std::string word = "";

        for (int i = 0; i < 3; i++) {
            word += board[i][j];
        }

        if (word.find(' ') == std::string::npos) {
            words.push_back(word);
        }
    }

    std::string word = "";

    for (int i = 0; i < 3; i++) {
        word += board[i][i];
    }

    if (word.find(' ') == std::string::npos) {
        words.push_back(word);
    }

    word = "";

    for (int i = 0; i < 3; i++) {
        word += board[i][2 - i];
    }

    if (word.find(' ') == std::string::npos) {
        words.push_back(word);
    }

    return words;
}

bool WordBoard::is_valid_word(const std::string& word) {
    return dictionary.count(word) == 1;
}


std::vector<std::string> WordBoard::find_valid_words() const {
    std::vector<std::string> valid_words;

    std::vector<std::string> all_words = extract_words();

    for (const std::string& word : all_words) {
        if (  is_valid_word(word)) {
            valid_words.push_back(word);
         }
    }

    return valid_words;
}


bool WordBoard::is_win(const bgf::Player<char>& player) const {
    (void)player;
    return !find_valid_words().empty();
}

bool WordBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !is_win(player);
}

std::unique_ptr<bgf::Board<char>> WordBoard::clone() const {
    return std::make_unique<WordBoard>(*this);
}

std::vector<bgf::Move<char>> WordBoard::get_valid_moves(char symbol) const {
    (void)symbol; // intentionally unused: in Word game the letter comes from the move, not the player
    std::vector<bgf::Move<char>> moves;
    moves.reserve((9 - n_moves)*26);

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                for (char letter = 'A'; letter <= 'Z'; ++letter) {
                moves.emplace_back(i, j,letter);
                }
            }
        }
    }
    return moves;
}



// ==================== WordMinimaxPlayer ====================

WordMinimaxPlayer::WordMinimaxPlayer(std::string name, char symbol, int max_depth)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI),
      max_depth(max_depth) {
}

int WordMinimaxPlayer::minimax(bgf::Board<char>& sim_board, int depth_left, bool ai_turn) const {
    if (depth_left == 0) return 0;

    std::vector<bgf::Move<char>> moves = sim_board.get_valid_moves(this->symbol);
    if (moves.empty()) return 0;

    int best_score = ai_turn ? -1000 : 1000;

    for (const auto& move : moves) {
        sim_board.update_board(move);

        int score;
        if (sim_board.is_win(*this)) {
            score = ai_turn ? (10 + depth_left) : -(10 + depth_left);
        } else {
            score = minimax(sim_board, depth_left - 1, !ai_turn);
        }

        sim_board.undo_move(move);

        if (ai_turn) best_score = std::max(best_score, score);
        else         best_score = std::min(best_score, score);

        if (ai_turn && score > 10) break;
        if (!ai_turn && score < -10) break;
    }
    return best_score;
}

std::optional<bgf::Move<char>> WordMinimaxPlayer::choose_move() {
    const bgf::Board<char>* board = this->get_board_ptr();
    if (!board) return std::nullopt;

    std::unique_ptr<bgf::Board<char>> sim_board = board->clone();
    if (!sim_board) return std::nullopt;

    std::vector<bgf::Move<char>> candidates = sim_board->get_valid_moves(this->symbol);
    if (candidates.empty()) return std::nullopt;

    int depth = max_depth;
    int empty_cells = 9 - sim_board->get_n_moves();
    if (empty_cells > 6 && depth > 2) depth = 2;

    int best_score = -1000;
    std::vector<bgf::Move<char>> best_moves;

    for (const auto& move : candidates) {
        sim_board->update_board(move);

        int score;
        if (sim_board->is_win(*this)) score = 10 + depth;
        else                          score = minimax(*sim_board, depth - 1, false);

        sim_board->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_moves.clear();
            best_moves.push_back(move);
        } else if (score == best_score) {
            best_moves.push_back(move);
        }
    }

    static std::mt19937 rng{ std::random_device{}() };
    std::uniform_int_distribution<size_t> pick(0, best_moves.size() - 1);
    return best_moves[pick(rng)];
}