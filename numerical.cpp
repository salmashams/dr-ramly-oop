#include "numerical.h"
#include <iostream>
#include <limits>

namespace numerical_ttt {

    NumericalBoard::NumericalBoard() : Board<int>(3, 3, 0) {
        for (int i = 1; i <= 9; ++i) {
            available_numbers.insert(i);
        }
    }

    bool NumericalBoard::is_number_available(int num) const {
        return available_numbers.find(num) != available_numbers.end();
    }

    bool NumericalBoard::update_board(const bgf::Move<int>& move) {
        int x = move.get_x();
        int y = move.get_y();
        int num = move.get_symbol();

        if (!in_bounds(x, y) || board[x][y] != 0 || !is_number_available(num)) {
            return false;
        }

        board[x][y] = num;
        available_numbers.erase(num);
        n_moves++;
        return true;
    }

    bool NumericalBoard::is_win(const bgf::Player<int>& player) const {
        for (int i = 0; i < 3; ++i) {
            if (board[i][0] != 0 && board[i][1] != 0 && board[i][2] != 0) {
                if (board[i][0] + board[i][1] + board[i][2] == 15) return true;
            }
            if (board[0][i] != 0 && board[1][i] != 0 && board[2][i] != 0) {
                if (board[0][i] + board[1][i] + board[2][i] == 15) return true;
            }
        }

        if (board[0][0] != 0 && board[1][1] != 0 && board[2][2] != 0) {
            if (board[0][0] + board[1][1] + board[2][2] == 15) return true;
        }
        if (board[0][2] != 0 && board[1][1] != 0 && board[2][0] != 0) {
            if (board[0][2] + board[1][1] + board[2][0] == 15) return true;
        }

        return false;
    }

    bool NumericalBoard::is_draw(const bgf::Player<int>& player) const {
        return n_moves == 9 && !is_win(player);
    }

    std::unique_ptr<bgf::Board<int>> NumericalBoard::clone() const {
        auto cloned = std::make_unique<NumericalBoard>();
        cloned->board = this->board;
        cloned->n_moves = this->n_moves;
        cloned->available_numbers = this->available_numbers;
        return cloned;
    }

    std::vector<bgf::Move<int>> NumericalBoard::get_valid_moves(int symbol) const {
        std::vector<bgf::Move<int>> valid_moves;
        bool is_odd_turn = (symbol % 2 != 0);

        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < 3; ++j) {
                if (board[i][j] == 0) {
                    for (int num : available_numbers) {
                        if ((is_odd_turn && num % 2 != 0) || (!is_odd_turn && num % 2 == 0)) {
                            valid_moves.emplace_back(i, j, num);
                        }
                    }
                }
            }
        }
        return valid_moves;
    }

    std::array<std::shared_ptr<bgf::Player<int>>, 2> NumericalUI::setup_players() {
        std::cout << "--- Numerical Tic-Tac-Toe ---\n";

        std::string name1 = prompt_player_name("Player 1 (Odd)");
        bgf::PlayerType type1 = prompt_player_type("Player 1 (Odd)");

        std::shared_ptr<bgf::Player<int>> p1;
        if (type1 == bgf::PlayerType::HUMAN) p1 = std::make_shared<bgf::Player<int>>(name1, 1, type1);
        else if (type1 == bgf::PlayerType::RANDOM) p1 = std::make_shared<bgf::RandomPlayer<int>>(name1, 1);

        std::string name2 = prompt_player_name("Player 2 (Even)");
        bgf::PlayerType type2 = prompt_player_type("Player 2 (Even)");

        std::shared_ptr<bgf::Player<int>> p2;
        if (type2 == bgf::PlayerType::HUMAN) p2 = std::make_shared<bgf::Player<int>>(name2, 2, type2);
        else if (type2 == bgf::PlayerType::RANDOM) p2 = std::make_shared<bgf::RandomPlayer<int>>(name2, 2);

        return { p1, p2 };
    }

    std::optional<bgf::Move<int>> NumericalUI::get_human_move(const bgf::Player<int>& player) {
        int x, y, num;
        bool is_odd_turn = (player.get_symbol() == 1);

        std::cout << player.get_name() << " (" << (is_odd_turn ? "Odd" : "Even")
            << "), enter your move (row col number): ";

        if (!(std::cin >> x >> y >> num)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return std::nullopt;
        }

        if ((is_odd_turn && num % 2 == 0) || (!is_odd_turn && num % 2 != 0)) {
            std::cout << "Invalid number! You must choose an "
                << (is_odd_turn ? "odd" : "even") << " number.\n";
            return std::nullopt;
        }

        return bgf::Move<int>(x, y, num);
    }

}