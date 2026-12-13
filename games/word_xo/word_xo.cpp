#include "word_xo.h"
#include <algorithm>
#include <iostream>
#include <limits>
#include <cctype>
#include <fstream> 
#include <iostream>


// ==================== WordBoard ====================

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
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<WordMinimaxPlayer>(name, symbol);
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


