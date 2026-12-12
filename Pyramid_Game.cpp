#include "Pyramid_Game.h"
#include <iostream>
#include<limits>
#include<algorithm>
namespace pyramid_ttt {

    bool PyramidBoard::is_valid_pyramid_cell(int r, int c) const {
        if (r == 0) return c == 2;
        if (r == 1) return (c >= 1 && c <= 3);
        if (r == 2) return (c >= 0 && c <= 4);
        return false;
    }

    PyramidBoard::PyramidBoard() : bgf::Board<char>(3, 5, Invalid_Cell) {
        for (int r = 0; r < rows; ++r) {
            for (int c = 0; c < columns; ++c) {
                if (is_valid_pyramid_cell(r, c)) {
                    board[r][c] = Blank;
                }
            }
        }
    }

    bool PyramidBoard::update_board(const bgf::Move<char>& move) {
        int r = move.get_x();
        int c = move.get_y();
        if (!is_valid_pyramid_cell(r, c)) return false;
        if (board[r][c] != Blank) return false;

        board[r][c] = move.get_symbol();
        ++n_moves;
        return true;
    }

    bool PyramidBoard::undo_move(const bgf::Move<char>& move) {
        int r = move.get_x();
        int c = move.get_y();
        if (!is_valid_pyramid_cell(r, c)) return false;
        if (board[r][c] != move.get_symbol()) return false;

        board[r][c] = Blank;
        --n_moves;
        return true;
    }

    bool PyramidBoard::is_win(const bgf::Player<char>& player) const {
        char s = player.get_symbol();

        
        if (board[0][2] == s && board[1][2] == s && board[2][2] == s) return true;
        if (board[1][1] == s && board[1][2] == s && board[1][3] == s) return true;

        if (board[2][0] == s && board[2][1] == s && board[2][2] == s) return true;
        if (board[2][1] == s && board[2][2] == s && board[2][3] == s) return true;
        if (board[2][2] == s && board[2][3] == s && board[2][4] == s) return true;

        if (board[0][2] == s && board[1][1] == s && board[2][0] == s) return true;
        if (board[0][2] == s && board[1][3] == s && board[2][4] == s) return true;

        return false;
    }

    bool PyramidBoard::is_draw(const bgf::Player<char>& player) const {
        return (n_moves == 9 && !is_win(player));
    }

    std::unique_ptr<bgf::Board<char>> PyramidBoard::clone() const {
        return std::make_unique<PyramidBoard>(*this);
    }

    std::vector<bgf::Move<char>> PyramidBoard::get_valid_moves(char symbol) const {
        std::vector<bgf::Move<char>> moves;
        for (int r = 0; r < rows; ++r) {
            for (int c = 0; c < columns; ++c) {
                if (is_valid_pyramid_cell(r, c) && board[r][c] == Blank) {
                    moves.emplace_back(r, c, symbol);
                }
            }
        }
        return moves;
    }

    // ==================== Smart AI (Minimax) ====================

    PyramidMinimaxPlayer::PyramidMinimaxPlayer(const std::string& name, char symbol)
        : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {}

    char PyramidMinimaxPlayer::opponent_symbol() const {
        return (symbol == 'X') ? 'O' : 'X';
    }

    int PyramidMinimaxPlayer::minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) {
        bgf::Player<char> ai_dummy("AI", symbol, bgf::PlayerType::AI);
        bgf::Player<char> opp_dummy("Opp", opponent_symbol(), bgf::PlayerType::HUMAN);

        if (sim_board.is_win(ai_dummy)) return 10 - depth;
        if (sim_board.is_win(opp_dummy)) return depth - 10;
        if (sim_board.is_draw(ai_dummy)) return 0;

        if (is_maximizing) {
            int best = std::numeric_limits<int>::min();
            for (const auto& m : sim_board.get_valid_moves(symbol)) {
                sim_board.update_board(m);
                best = std::max(best, minimax(sim_board, depth + 1, false));
                sim_board.undo_move(m);
            }
            return best;
        }
        else {
            int best = std::numeric_limits<int>::max();
            for (const auto& m : sim_board.get_valid_moves(opponent_symbol())) {
                sim_board.update_board(m);
                best = std::min(best, minimax(sim_board, depth + 1, true));
                sim_board.undo_move(m);
            }
            return best;
        }
    }

    std::optional<bgf::Move<char>> PyramidMinimaxPlayer::choose_move() {
        if (!boardPtr) return std::nullopt;
        auto sim_board = boardPtr->clone();
        int best_score = std::numeric_limits<int>::min();
        std::optional<bgf::Move<char>> best_move = std::nullopt;

        for (const auto& m : sim_board->get_valid_moves(symbol)) {
            sim_board->update_board(m);
            int score = minimax(*sim_board, 0, false);
            sim_board->undo_move(m);
            if (score > best_score) {
                best_score = score;
                best_move = m;
            }
        }
        return best_move;
    }

    // ==================== Console UI ====================

    PyramidUI::PyramidUI() : bgf::ConsoleUI<char>(3) {}

    std::array<std::shared_ptr<bgf::Player<char>>, 2> PyramidUI::setup_players() {
        std::cout << "\n=== Pyramid Tic-Tac-Toe ===\n";
        std::cout << "Valid cells: Row 0: (2) | Row 1: (1..3) | Row 2: (0..4)\n";
        std::cout << "'#' indicates blocked out-of-pyramid cells.\n\n";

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
                players[i] = std::make_shared<PyramidMinimaxPlayer>(name, symbols[i]);
            }
        }
        return players;
    }

    std::optional<bgf::Move<char>> PyramidUI::get_human_move(const bgf::Player<char>& player) {
        int r, c;
        std::cout << player.get_name() << " (" << player.get_symbol() << "), enter row and column: ";
        if (!(std::cin >> r >> c)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return std::nullopt;
        }
        return bgf::Move<char>(r, c, player.get_symbol());
    }

} 