#include "memory_xo.h"
#include <iostream>
#include <limits>

// ==================== MemoryXOBoard ====================

MemoryXOBoard::MemoryXOBoard()
    : bgf::Board<char>(3, 3, BLANK) {
}

bool MemoryXOBoard::update_board(const bgf::Move<char>& move) {
    int row_number = move.get_x();
    int column_number = move.get_y();

    if (!in_bounds(row_number, column_number) || board[row_number][column_number] != BLANK) {
        return false;
    }

    board[row_number][column_number] = move.get_symbol();
    ++n_moves;
    return true;
}

bool MemoryXOBoard::is_win(const bgf::Player<char>& player) const {
    char player_symbol = player.get_symbol();

    for (int line_index = 0; line_index < 3; ++line_index) {
        bool row_is_complete = board[line_index][0] == player_symbol &&
                               board[line_index][1] == player_symbol &&
                               board[line_index][2] == player_symbol;
        bool column_is_complete = board[0][line_index] == player_symbol &&
                                  board[1][line_index] == player_symbol &&
                                  board[2][line_index] == player_symbol;
        if (row_is_complete || column_is_complete) {
            return true;
        }
    }

    bool main_diagonal_is_complete = board[0][0] == player_symbol &&
                                     board[1][1] == player_symbol &&
                                     board[2][2] == player_symbol;
    bool second_diagonal_is_complete = board[0][2] == player_symbol &&
                                       board[1][1] == player_symbol &&
                                       board[2][0] == player_symbol;
    return main_diagonal_is_complete || second_diagonal_is_complete;
}

bool MemoryXOBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !is_win(player);
}

// The real symbols stay in `board`; only the copy sent to the screen is hidden.
std::vector<std::vector<char>> MemoryXOBoard::get_display_matrix() const {
    std::vector<std::vector<char>> display_matrix = board;

    for (std::vector<char>& row_cells : display_matrix) {
        for (char& cell_value : row_cells) {
            if (cell_value != BLANK) {
                cell_value = HIDDEN;
            }
        }
    }
    return display_matrix;
}

std::vector<bgf::Move<char>> MemoryXOBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> available_moves;

    for (int row_number = 0; row_number < rows; ++row_number) {
        for (int column_number = 0; column_number < columns; ++column_number) {
            if (board[row_number][column_number] == BLANK) {
                available_moves.emplace_back(row_number, column_number, symbol);
            }
        }
    }
    return available_moves;
}

// ==================== MemoryXOConsoleUI ====================

MemoryXOConsoleUI::MemoryXOConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> MemoryXOConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string player_name = prompt_player_name(label);
        bgf::PlayerType player_type = prompt_player_type(label);

        if (player_type == bgf::PlayerType::RANDOM) {
            return std::make_shared<bgf::RandomPlayer<char>>(player_name, symbol);
        }
        // Smart AI is not written yet, so choosing AI also gives a human player.
        return std::make_shared<bgf::Player<char>>(player_name, symbol, bgf::PlayerType::HUMAN);
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>> MemoryXOConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int row_number;
    int column_number;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
              << "), enter row and column (0 to 2): ";

    while (!(std::cin >> row_number >> column_number) ||
           row_number < 0 || row_number > 2 || column_number < 0 || column_number > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }

    return bgf::Move<char>(row_number, column_number, player.get_symbol());
}