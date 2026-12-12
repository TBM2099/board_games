#include "FiveByFive_Game.h"
#include <algorithm>
#include <iostream>
#include <limits>



// ==================== FiveByFiveBoard ====================

FiveByFiveBoard::FiveByFiveBoard()
    : bgf::Board<char>(5, 5, BLANK) {
}

bool FiveByFiveBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool FiveByFiveBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}


int FiveByFiveBoard::count_sequences(char symbol) const
{
    int sequences = 0;
    int count = 0;

    // Horizontal
    for (int i = 0; i < 5; i++)
    {
        count = 0;

        for (int j = 0; j < 5; j++)
        {
            if (board[i][j] == symbol)
                count++;
            else
            {
                if (count >= 3)
                    sequences++;

                count = 0;
            }
        }

        if (count >= 3)
            sequences++;
    }

    // Vertical
    for (int i = 0; i < 5; i++)
    {
        count = 0;

        for (int j = 0; j < 5; j++)
        {
            if (board[j][i] == symbol)
                count++;
            else
            {
                if (count >= 3)
                    sequences++;

                count = 0;
            }
        }

        if (count >= 3)
            sequences++;
    }

    // Diagonal (top-left to bottom-right)
    for (int start_col = 0; start_col < 5; start_col++)
    {
        int i = 0;
        int j = start_col;
        count = 0;

        while (i < 5 && j < 5)
        {
            if (board[i][j] == symbol)
                count++;
            else
            {
                if (count >= 3)
                    sequences++;

                count = 0;
            }

            i++;
            j++;
        }

        if (count >= 3)
            sequences++;
    }

    for (int start_row = 1; start_row < 5; start_row++)
    {
        int i = start_row;
        int j = 0;
        count = 0;

        while (i < 5 && j < 5)
        {
            if (board[i][j] == symbol)
                count++;
            else
            {
                if (count >= 3)
                    sequences++;

                count = 0;
            }

            i++;
            j++;
        }

        if (count >= 3)
            sequences++;
    }

    // Diagonal (top-right to bottom-left)
    for (int start_col = 0; start_col < 5; start_col++)
    {
        int i = 0;
        int j = start_col;
        count = 0;

        while (i < 5 && j >= 0)
        {
            if (board[i][j] == symbol)
                count++;
            else
            {
                if (count >= 3)
                    sequences++;

                count = 0;
            }

            i++;
            j--;
        }

        if (count >= 3)
            sequences++;
    }

    for (int start_row = 1; start_row < 5; start_row++)
    {
        int i = start_row;
        int j = 4;
        count = 0;

        while (i < 5 && j >= 0)
        {
            if (board[i][j] == symbol)
                count++;
            else
            {
                if (count >= 3)
                    sequences++;

                count = 0;
            }

            i++;
            j--;
        }

        if (count >= 3)
            sequences++;
    }

    return sequences;
}


bool FiveByFiveBoard::is_win(const bgf:: Player<char>& player) const
{
    if (n_moves != 24)
        return false;

    char symbol = player.get_symbol();
    char opponent_symbol;

    if (symbol == 'X')
        opponent_symbol = 'O';
    else
        opponent_symbol = 'X';

    int player_sequences = count_sequences(symbol);
    int opponent_sequences = count_sequences(opponent_symbol);

    return player_sequences > opponent_sequences;
}

bool FiveByFiveBoard::is_lose(const bgf::Player<char>& player) const
{
    if (n_moves != 24)
        return false;

    char symbol = player.get_symbol();
    char opponent_symbol;

    if (symbol == 'X')
        opponent_symbol = 'O';
    else
        opponent_symbol = 'X';

    int player_sequences = count_sequences(symbol);
    int opponent_sequences = count_sequences(opponent_symbol);

    return player_sequences < opponent_sequences;
}

bool FiveByFiveBoard::is_draw(const bgf::Player<char>& player) const
{
    if (n_moves != 24)
        return false;

    return !is_win(player) && !is_lose(player);
}

std::unique_ptr<bgf::Board<char>>FiveByFiveBoard::clone() const {
    return std::make_unique<FiveByFiveBoard>(*this);
}

std::vector<bgf::Move<char>> FiveByFiveBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(24 - n_moves);

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

// ==================== FiveByFiveConsoleUI ====================

 FiveByFiveConsoleUI:: FiveByFiveConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2>  FiveByFiveConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<FiveByFiveAIPlayer>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
        };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>> FiveByFiveConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 4): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 4 || y < 0 || y > 4) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 4: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}

// ==================== FiveByFiveAIPlayer ====================


FiveByFiveAIPlayer::FiveByFiveAIPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI)
{
}

char FiveByFiveAIPlayer::opponent_symbol() const
{
    if (this->symbol == 'X')
        return 'O';
    else
        return 'X';
}

int FiveByFiveAIPlayer::evaluate_three_cells(char a, char b, char c) const
{
    int ai_count = 0;
    int opponent_count = 0;

    if (a == this->symbol)
        ai_count++;

    if (b == this->symbol)
        ai_count++;

    if (c == this->symbol)
        ai_count++;

    char opponent = opponent_symbol();

    if (a == opponent)
        opponent_count++;

    if (b == opponent)
        opponent_count++;

    if (c == opponent)
        opponent_count++;

    if (ai_count > 0 && opponent_count > 0)
        return 0;

    if (ai_count == 3)
        return 100;

    if (ai_count == 2)
        return 10;

    if (ai_count == 1)
        return 1;

    if (opponent_count == 3)
        return -100;

    if (opponent_count == 2)
        return -10;

    if (opponent_count == 1)
        return -1;

    return 0;
}

int FiveByFiveAIPlayer::evaluate_board(const FiveByFiveBoard& sim_board) const

{
    int score = 0;

    // Horizontal
    for (int i = 0; i < 5; i++)
    {
        for (int j = 0; j <= 2; j++)
        {
            char a = sim_board.get_cell(i, j);
            char b = sim_board.get_cell(i, j + 1);
            char c = sim_board.get_cell(i, j + 2);

            score += evaluate_three_cells(a, b, c);
        }
    }

    // Vertical
    for (int i = 0; i <= 2; i++)
    {
        for (int j = 0; j < 5; j++)
        {
            char a = sim_board.get_cell(i, j);
            char b = sim_board.get_cell(i + 1, j);
            char c = sim_board.get_cell(i + 2, j);

            score += evaluate_three_cells(a, b, c);
        }
    }

    // Diagonal: top-left to bottom-right
    for (int i = 0; i <= 2; i++)
    {
        for (int j = 0; j <= 2; j++)
        {
            char a = sim_board.get_cell(i, j);
            char b = sim_board.get_cell(i + 1, j + 1);
            char c = sim_board.get_cell(i + 2, j + 2);

            score += evaluate_three_cells(a, b, c);
        }
    }

    // Diagonal: top-right to bottom-left
    for (int i = 0; i <= 2; i++)
    {
        for (int j = 2; j < 5; j++)
        {
            char a = sim_board.get_cell(i, j);
            char b = sim_board.get_cell(i + 1, j - 1);
            char c = sim_board.get_cell(i + 2, j - 2);

            score += evaluate_three_cells(a, b, c);
        }
    }

    // Final board evaluation
    if (sim_board.get_n_moves() == 24)
    {
        int ai_sequences = sim_board.count_sequences(this->symbol);
        int opponent_sequences = sim_board.count_sequences(opponent_symbol());

        return (ai_sequences - opponent_sequences) * 1000;
    }

    return score;
}

int FiveByFiveAIPlayer::minimax(
    FiveByFiveBoard& sim_board,
    int depth,
    bool is_maximizing
) const
{
    if (sim_board.get_n_moves() == 24)
        return evaluate_board(sim_board);

    if (depth == MAX_DEPTH)
        return evaluate_board(sim_board);

    if (is_maximizing)
    {
        int best_score = std::numeric_limits<int>::min();

        std::vector<bgf::Move<char>> moves =
            sim_board.get_valid_moves(this->symbol);

        for (const auto& move : moves)
        {
            sim_board.update_board(move);

            int score = minimax(sim_board, depth + 1, false);

            sim_board.undo_move(move);

            best_score = std::max(best_score, score);
        }

        return best_score;
    }
    else
    {
        int best_score = std::numeric_limits<int>::max();

        std::vector<bgf::Move<char>> moves =
            sim_board.get_valid_moves(opponent_symbol());

        for (const auto& move : moves)
        {
            sim_board.update_board(move);

            int score = minimax(sim_board, depth + 1, true);

            sim_board.undo_move(move);

            best_score = std::min(best_score, score);
        }

        return best_score;
    }
}


std::optional<bgf::Move<char>>
FiveByFiveAIPlayer::choose_move()
{
    const bgf::Board<char>* board = this->get_board_ptr();

    if (board == nullptr)
        return std::nullopt;

    std::unique_ptr<bgf::Board<char>> cloned_board = board->clone();

    FiveByFiveBoard* sim_board =
        dynamic_cast<FiveByFiveBoard*>(cloned_board.get());

    if (sim_board == nullptr)
        return std::nullopt;

    std::vector<bgf::Move<char>> moves =
        sim_board->get_valid_moves(this->symbol);

    int best_score = std::numeric_limits<int>::min();

    std::optional<bgf::Move<char>> best_move = std::nullopt;

    for (const auto& move : moves)
    {
        sim_board->update_board(move);

        int score = minimax(*sim_board, 0, false);

        sim_board->undo_move(move);

        if (score > best_score)
        {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}