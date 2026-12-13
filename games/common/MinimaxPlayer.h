// File: common/MinimaxPlayer.h
#pragma once
#include "../../core/BoardGame_Framework.h"
#include <algorithm>
#include <limits>
#include <optional>
#include <string>
#include <vector>

template <typename T>
class MinimaxPlayer : public bgf::Player<T>
{
protected:
    static constexpr int WIN_SCORE = 10000;
    T opp_symbol;
    bgf::Player<T> self_probe;
    bgf::Player<T> opp_probe;

    // --- 4 virtual hooks to customize any game without modifying the Minimax algorithm ---

    // 1. Generate candidate moves (default: calls get_valid_moves on the board)
    
    virtual std::vector<bgf::Move<T>> get_candidate_moves(
        const bgf::Board<T> &board, bool is_maximizing) const
    {
        return board.get_valid_moves(is_maximizing ? this->symbol : opp_symbol);
    }

    // 2. Check for terminal game state and compute the final score
    virtual std::optional<int> evaluate_terminal(
        const bgf::Board<T> &board, int depth) const
    {
        if (board.is_win(self_probe))
            return WIN_SCORE - depth;
        if (board.is_win(opp_probe) || board.is_lose(self_probe))
            return depth - WIN_SCORE;
        if (board.is_lose(opp_probe))
            return WIN_SCORE - depth;
        if (board.is_draw(self_probe))
            return 0;
        return std::nullopt; // Game is still in progress
    }

    // 3. Maximum search depth (default: full search suitable for small games)
    virtual int get_max_depth() const
    {
        return 64;
    }

    // 4. Heuristic evaluation function when the maximum depth is reached
    virtual int evaluate_heuristic(const bgf::Board<T> &board) const
    {
        return 0;
    }

private:
    // Fixed core algorithm: implemented once here and reused across all games
    int minimax(bgf::Board<T> &sim_board, int depth, int alpha, int beta, bool is_maximizing) const
    {
        if (auto term_score = evaluate_terminal(sim_board, depth))
        {
            return *term_score;
        }
        if (depth >= get_max_depth())
        {
            return evaluate_heuristic(sim_board);
        }

        auto moves = get_candidate_moves(sim_board, is_maximizing);
        if (moves.empty())
        {
            return evaluate_heuristic(sim_board);
        }

        if (is_maximizing)
        {
            int best = std::numeric_limits<int>::min();
            for (const auto &move : moves)
            {
                sim_board.update_board(move);
                best = std::max(best, minimax(sim_board, depth + 1, alpha, beta, false));
                sim_board.undo_move(move);

                alpha = std::max(alpha, best);
                if (beta <= alpha)
                    break;
            }
            return best;
        }
        else
        {
            int best = std::numeric_limits<int>::max();
            for (const auto &move : moves)
            {
                sim_board.update_board(move);
                best = std::min(best, minimax(sim_board, depth + 1, alpha, beta, true));
                sim_board.undo_move(move);

                beta = std::min(beta, best);
                if (beta <= alpha)
                    break;
            }
            return best;
        }
    }

public:
    MinimaxPlayer(std::string name, T symbol, T opponent_symbol)
        : bgf::Player<T>(std::move(name), symbol, bgf::PlayerType::AI),
          opp_symbol(opponent_symbol),
          self_probe("self", symbol, bgf::PlayerType::AI),
          opp_probe("opp", opponent_symbol, bgf::PlayerType::AI) {}

    std::optional<bgf::Move<T>> choose_move() override
    {
        auto sim_board = this->boardPtr->clone();
        auto moves = get_candidate_moves(*sim_board, true);
        if (moves.empty())
            return std::nullopt;

        int best_score = std::numeric_limits<int>::min();
        bgf::Move<T> best_move = moves[0];
        int alpha = std::numeric_limits<int>::min();
        int beta = std::numeric_limits<int>::max();

        for (const auto &move : moves)
        {
            sim_board->update_board(move);
            int score = minimax(*sim_board, 0, alpha, beta, false);
            sim_board->undo_move(move);

            if (score > best_score)
            {
                best_score = score;
                best_move = move;
            }
            alpha = std::max(alpha, best_score);
        }
        return best_move;
    }
};