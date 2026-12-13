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


// ==================== WordConsoleUI ====================
WordConsoleUI::WordConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> WordConsoleUI::setup_players() {

    auto ask_difficulty = []() -> int {
    std::cout << "Choose difficulty:\n"
              << "1. Easy\n"
              << "2. Medium\n"
              << "3. Hard\n> ";
    int choice = 0;
    while (!(std::cin >> choice) || choice < 1 || choice > 3) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid choice. Enter 1, 2, or 3: ";
    }
    return choice;
    };

    auto create_player = [this,&ask_difficulty](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<WordMinimaxPlayer>(name, symbol ,ask_difficulty());
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
        };

    return {
        create_player("Player 1", '1'),
        create_player("Player 2", '2')
    };
}

std::optional<bgf::Move<char>> WordConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    char letter_chosen = ' ';

    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 2): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }

    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    std::string input;
    std::cout << "Enter a letter (A-Z): ";
    while (true) {
        if (std::getline(std::cin, input) &&
            input.size() == 1 &&
            std::isalpha(static_cast<unsigned char>(input[0]))) {
            letter_chosen = static_cast<char>(
                std::toupper(static_cast<unsigned char>(input[0])));
            break;
        }
        if (std::cin.eof()) return std::nullopt;  
        std::cin.clear();
        std::cout << "Invalid input. Please enter exactly one English letter: ";
    }

    return bgf::Move<char>(x, y, letter_chosen);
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