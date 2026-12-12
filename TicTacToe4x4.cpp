#include "TicTacToe4x4.h"
#include <iostream>
#include <limits>
#include <algorithm>
#include <cmath>

namespace ttt_4x4 {

    bool Board4x4::in_bounds(int r, int c) const {
        return (r >= 0 && r < 4 && c >= 0 && c < 4);
    }

    bool Board4x4::is_adjacent(int r1, int c1, int r2, int c2) const {
        return (std::abs(r1 - r2) + std::abs(c1 - c2)) == 1;
    }

    Board4x4::Board4x4() : bgf::Board<char>(4, 4, BLANK) {
       
        board[0] = { 'O', 'X', 'O', 'X' };
        board[3] = { 'X', 'O', 'X', 'O' };
    }

    bool Board4x4::update_board(const bgf::Move<char>& move) {
        int from_idx = move.get_x();
        int to_idx = move.get_y();

        if (from_idx < 0 || from_idx >= 16 || to_idx < 0 || to_idx >= 16) return false;

        int r1 = from_idx / 4, c1 = from_idx % 4;
        int r2 = to_idx / 4, c2 = to_idx % 4;

        if (!in_bounds(r1, c1) || !in_bounds(r2, c2)) return false;
        if (board[r1][c1] != move.get_symbol()) return false;
        if (board[r2][c2] != BLANK) return false;
        if (!is_adjacent(r1, c1, r2, c2)) return false;

        board[r1][c1] = BLANK;
        board[r2][c2] = move.get_symbol();
        ++n_moves;
        return true;
    }

    bool Board4x4::undo_move(const bgf::Move<char>& move) {
        int from_idx = move.get_x();
        int to_idx = move.get_y();

        int r1 = from_idx / 4, c1 = from_idx % 4;
        int r2 = to_idx / 4, c2 = to_idx % 4;

        if (!in_bounds(r1, c1) || !in_bounds(r2, c2)) return false;
        if (board[r2][c2] != move.get_symbol() || board[r1][c1] != BLANK) return false;

        board[r2][c2] = BLANK;
        board[r1][c1] = move.get_symbol();
        --n_moves;
        return true;
    }

    bool Board4x4::is_win(const bgf::Player<char>& player) const {
        char s = player.get_symbol();

        
        for (int r = 0; r < 4; ++r) {
            for (int c = 0; c <= 1; ++c) {
                if (board[r][c] == s && board[r][c + 1] == s && board[r][c + 2] == s)
                    return true;
            }
        }

        
        for (int c = 0; c < 4; ++c) {
            for (int r = 0; r <= 1; ++r) {
                if (board[r][c] == s && board[r + 1][c] == s && board[r + 2][c] == s)
                    return true;
            }
        }

        
        for (int r = 0; r <= 1; ++r) {
            for (int c = 0; c <= 1; ++c) {
                if (board[r][c] == s && board[r + 1][c + 1] == s && board[r + 2][c + 2] == s)
                    return true;
            }
            for (int c = 2; c < 4; ++c) {
                if (board[r][c] == s && board[r + 1][c - 1] == s && board[r + 2][c - 2] == s)
                    return true;
            }
        }

        return false;
    }

    bool Board4x4::is_draw(const bgf::Player<char>& player) const {
      
        return (n_moves >= 100 && !is_win(player));
    }

    std::unique_ptr<bgf::Board<char>> Board4x4::clone() const {
        return std::make_unique<Board4x4>(*this);
    }

    std::vector<bgf::Move<char>> Board4x4::get_valid_moves(char symbol) const {
        std::vector<bgf::Move<char>> moves;
        const int dr[4] = { -1, 1, 0, 0 };
        const int dc[4] = { 0, 0, -1, 1 };

        for (int r = 0; r < 4; ++r) {
            for (int c = 0; c < 4; ++c) {
                if (board[r][c] == symbol) {
                    for (int d = 0; d < 4; ++d) {
                        int nr = r + dr[d];
                        int nc = c + dc[d];
                        if (in_bounds(nr, nc) && board[nr][nc] == BLANK) {
                            moves.emplace_back(r * 4 + c, nr * 4 + nc, symbol);
                        }
                    }
                }
            }
        }
        return moves;
    }

    // ==================== Smart AI (Minimax + Alpha-Beta) ====================

    SmartPlayer4x4::SmartPlayer4x4(const std::string& name, char symbol)
        : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {}

    char SmartPlayer4x4::opponent_symbol() const {
        return (this->symbol == 'X') ? 'O' : 'X';
    }

    int SmartPlayer4x4::evaluate_board(const bgf::Board<char>& sim_board) const {
      
        int score = 0;
        const auto& grid = sim_board.get_board_matrix();
        for (int r = 1; r <= 2; ++r) {
            for (int c = 1; c <= 2; ++c) {
                if (grid[r][c] == this->symbol) score += 2;
                else if (grid[r][c] == opponent_symbol()) score -= 2;
            }
        }
        return score;
    }

    int SmartPlayer4x4::minimax(bgf::Board<char>& sim_board, int depth, int alpha, int beta, bool is_maximizing) {
        bgf::Player<char> ai_dummy("AI", this->symbol, bgf::PlayerType::AI);
        bgf::Player<char> opp_dummy("Opp", opponent_symbol(), bgf::PlayerType::HUMAN);

        if (sim_board.is_win(ai_dummy)) return 100 - depth;
        if (sim_board.is_win(opp_dummy)) return depth - 100;
        if (depth >= MAX_DEPTH || sim_board.is_draw(ai_dummy)) {
            return evaluate_board(sim_board);
        }

        if (is_maximizing) {
            int max_eval = std::numeric_limits<int>::min();
            for (const auto& m : sim_board.get_valid_moves(this->symbol)) {
                sim_board.update_board(m);
                int eval = minimax(sim_board, depth + 1, alpha, beta, false);
                sim_board.undo_move(m);
                max_eval = std::max(max_eval, eval);
                alpha = std::max(alpha, eval);
                if (beta <= alpha) break;
            }
            return max_eval;
        }
        else {
            int min_eval = std::numeric_limits<int>::max();
            for (const auto& m : sim_board.get_valid_moves(opponent_symbol())) {
                sim_board.update_board(m);
                int eval = minimax(sim_board, depth + 1, alpha, beta, true);
                sim_board.undo_move(m);
                min_eval = std::min(min_eval, eval);
                beta = std::min(beta, eval);
                if (beta <= alpha) break;
            }
            return min_eval;
        }
    }

    std::optional<bgf::Move<char>> SmartPlayer4x4::choose_move() {
        if (!this->boardPtr) return std::nullopt;
        auto sim_board = this->boardPtr->clone();
        int best_score = std::numeric_limits<int>::min();
        std::optional<bgf::Move<char>> best_move = std::nullopt;

        for (const auto& m : sim_board->get_valid_moves(this->symbol)) {
            sim_board->update_board(m);
            int score = minimax(*sim_board, 0, std::numeric_limits<int>::min(), std::numeric_limits<int>::max(), false);
            sim_board->undo_move(m);
            if (score > best_score) {
                best_score = score;
                best_move = m;
            }
        }
        return best_move;
    }

    // ==================== Console UI ====================

    UI4x4::UI4x4() : bgf::ConsoleUI<char>(3) {}

    std::array<std::shared_ptr<bgf::Player<char>>, 2> UI4x4::setup_players() {
        std::cout << "\n=== 4x4 Moving Tic-Tac-Toe ===\n";
        std::cout << "Move one of your tokens to an adjacent empty cell (up, down, left, right).\n";
        std::cout << "First to align 3 tokens horizontally, vertically, or diagonally wins!\n\n";

        std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
        char symbols[2] = { 'X', 'O' };

        for (int i = 0; i < 2; ++i) {
            std::string label = "Player " + std::to_string(i + 1) + " (" + symbols[i] + ")";
            std::string name = prompt_player_name(label);
            bgf::PlayerType type = prompt_player_type(label);

            if (type == bgf::PlayerType::HUMAN) {
                players[i] = std::make_shared<bgf::Player<char>>(name, symbols[i], type);
            }
            else if (type == bgf::PlayerType::RANDOM) {
                players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, symbols[i]);
            }
            else {
                players[i] = std::make_shared<SmartPlayer4x4>(name, symbols[i]);
            }
        }
        return players;
    }

    std::optional<bgf::Move<char>> UI4x4::get_human_move(const bgf::Player<char>& player) {
        int r1, c1, r2, c2;
        std::cout << player.get_name() << " (" << player.get_symbol()
            << "), enter FROM (row col) and TO (row col): ";
        if (!(std::cin >> r1 >> c1 >> r2 >> c2)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return std::nullopt;
        }
        if (r1 < 0 || r1 >= 4 || c1 < 0 || c1 >= 4 || r2 < 0 || r2 >= 4 || c2 < 0 || c2 >= 4) {
            return std::nullopt;
        }
        return bgf::Move<char>(r1 * 4 + c1, r2 * 4 + c2, player.get_symbol());
    }

} 