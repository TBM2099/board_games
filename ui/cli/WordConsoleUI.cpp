#include "WordConsoleUI.h"
#include "../../games/word_xo/word_xo.h"
#include <cctype>
#include <iostream>
#include <limits>
#include <string>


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

