#include "ObstaclesTTT.h"
#include <algorithm>
#include <iostream>
#include <limits>

namespace obstacles_ttt {



    ObstacleBoard::ObstacleBoard()
        : bgf::Board<char>(6, 6, Blank), rng(std::random_device{}()) {}

    bool ObstacleBoard::has_blank() const {
        for (int r = 0; r < rows; ++r) {
            for (int c = 0; c < columns; ++c) {
                if (board[r][c] == Blank) return true;
            }
        }
        return false;
    }

    void ObstacleBoard::add_obstacles(int count) {
        std::vector<std::pair<int, int>> blanks;
        for (int r = 0; r < rows; ++r) {
            for (int c = 0; c < columns; ++c) {
                if (board[r][c] == Blank) {
                    blanks.emplace_back(r, c);
                }
            }
        }
        std::shuffle(blanks.begin(), blanks.end(), rng);
        int limit = std::min(count, static_cast<int>(blanks.size()));
        for (int i = 0; i < limit; ++i) {
            board[blanks[i].first][blanks[i].second] = Obstacle;
        }
    }

    bool ObstacleBoard::has_four(char symbol) const {
        const int dr[4] = { 0, 1, 1, 1 };
        const int dc[4] = { 1, 0, 1, -1 };

        for (int r = 0; r < rows; ++r) {
            for (int c = 0; c < columns; ++c) {
                if (board[r][c] != symbol) continue;

                for (int d = 0; d < 4; ++d) {
                    int cnt = 0;
                    for (int step = 0; step < 4; ++step) {
                        int nr = r + step * dr[d];
                        int nc = c + step * dc[d];
                        if (in_bounds(nr, nc) && board[nr][nc] == symbol) {
                            ++cnt;
                        } else {
                            break;
                        }
                    }
                    if (cnt == 4) return true;
                }
            }
        }
        return false;
    }

    bool ObstacleBoard::update_board(const bgf::Move<char>& move) {
        int r = move.get_x();
        int c = move.get_y();

        if (!in_bounds(r, c) || board[r][c] != Blank) {
            return false;
        }

        board[r][c] = move.get_symbol();
        ++n_moves;

       
        if (n_moves % 2 == 0) {
            add_obstacles(2);
        }

        return true;
    }

    bool ObstacleBoard::is_win(const bgf::Player<char>& player) const {
        return has_four(player.get_symbol());
    }

    bool ObstacleBoard::is_draw(const bgf::Player<char>& player) const {
        return !has_blank() && !is_win(player);
    }

    std::unique_ptr<bgf::Board<char>> ObstacleBoard::clone() const {
        return std::make_unique<ObstacleBoard>(*this);
    }

    std::vector<bgf::Move<char>> ObstacleBoard::get_valid_moves(char symbol) const {
        std::vector<bgf::Move<char>> moves;
        for (int r = 0; r < rows; ++r) {
            for (int c = 0; c < columns; ++c) {
                if (board[r][c] == Blank) {
                    moves.emplace_back(r, c, symbol);
                }
            }
        }
        return moves;
    }

    

    ObstacleSimpleAI::ObstacleSimpleAI(const std::string& name, char symbol)
        : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {}

    std::optional<bgf::Move<char>> ObstacleSimpleAI::choose_move() {
        const bgf::Board<char>* current_board = this->get_board_ptr();
        if (!current_board) return std::nullopt;

        auto valid_moves = current_board->get_valid_moves(this->symbol);
        if (valid_moves.empty()) return std::nullopt;

        char opp_symbol = (this->symbol == 'X') ? 'O' : 'X';
        bgf::Player<char> ai_dummy("AI", this->symbol, bgf::PlayerType::AI);
        bgf::Player<char> opp_dummy("Opp", opp_symbol, bgf::PlayerType::HUMAN);


        for (const auto& m : valid_moves) {
            auto sim = current_board->clone();
            sim->update_board(m);
            if (sim->is_win(ai_dummy)) {
                return m;
            }
        }


        for (const auto& m : valid_moves) {
            auto sim = current_board->clone();
            bgf::Move<char> opp_move(m.get_x(), m.get_y(), opp_symbol);
            sim->update_board(opp_move);
            if (sim->is_win(opp_dummy)) {
                return m;
            }
        }

        for (const auto& m : valid_moves) {
            if ((m.get_x() == 2 || m.get_x() == 3) && (m.get_y() == 2 || m.get_y() == 3)) {
                return m;
            }
        }

       
        static std::mt19937 ai_rng(std::random_device{}());
        std::uniform_int_distribution<size_t> dist(0, valid_moves.size() - 1);
        return valid_moves[dist(ai_rng)];
    }

    ObstacleUI::ObstacleUI() : bgf::ConsoleUI<char>(3) {}

    std::array<std::shared_ptr<bgf::Player<char>>, 2> ObstacleUI::setup_players() {
        std::cout << "\n=== Obstacles Tic-Tac-Toe (6x6) ===\n";
        std::cout << "Align 4 of your symbols in a row to win.\n";
        std::cout << "Every round (2 moves), 2 random '#' obstacles appear on the board!\n\n";

        std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
        char symbols[2] = { 'X', 'O' };

        for (int i = 0; i < 2; ++i) {
            std::string label = "Player " + std::to_string(i + 1) + " (" + symbols[i] + ")";
            std::string name = prompt_player_name(label);
            bgf::PlayerType type = prompt_player_type(label);

            if (type == bgf::PlayerType::HUMAN) {
                players[i] = std::make_shared<bgf::Player<char>>(name, symbols[i], type);
            } else if (type == bgf::PlayerType::RANDOM) {
                players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, symbols[i]);
            } else {
                players[i] = std::make_shared<ObstacleSimpleAI>(name, symbols[i]);
            }
        }
        return players;
    }

    std::optional<bgf::Move<char>> ObstacleUI::get_human_move(const bgf::Player<char>& player) {
        int r, c;
        std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
                  << "), enter row and col (0 to 5): ";

        if (!(std::cin >> r >> c)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input! Please enter two integers.\n";
            return std::nullopt;
        }

        if (r < 0 || r >= 6 || c < 0 || c >= 6) {
            std::cout << "Out of bounds! Row and column must be between 0 and 5.\n";
            return std::nullopt;
        }

        return bgf::Move<char>(r, c, player.get_symbol());
    }

    void ObstacleUI::display_board_matrix(const std::vector<std::vector<char>>& matrix) const {
        if (matrix.empty()) return;
        int R = static_cast<int>(matrix.size());
        int C = static_cast<int>(matrix[0].size());

        std::cout << "\n    ";
        for (int c = 0; c < C; ++c) {
            std::cout << " " << c << "  ";
        }
        std::cout << "\n   " << std::string(C * 4 + 1, '-') << "\n";

        for (int r = 0; r < R; ++r) {
            std::cout << " " << r << " |";
            for (int c = 0; c < C; ++c) {
                std::cout << " " << matrix[r][c] << " |";
            }
            std::cout << "\n   " << std::string(C * 4 + 1, '-') << "\n";
        }
        std::cout << "\n";
    }

}
