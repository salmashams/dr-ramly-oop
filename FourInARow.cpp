#include "FourInARow.h"
#include <algorithm>
#include <iostream>
#include <limits>
#include <string>

namespace four_in_a_row {
    FourBoard::FourBoard() : bgf::Board<char>(6, 7, Blank) {}

    int FourBoard::lowest_empty_row(int col) const {
        for (int r = rows - 1; r >= 0; --r) {
            if (board[r][col] == Blank) return r;  //mohema
        }
        return -1;
    }



    bool four_in_a_row::FourBoard::update_board(const bgf::Move<char> &move) {
        int col = move.get_y();
        char letter= move.get_symbol();
        if(col < 0 || col >= columns) return false;
        int row = lowest_empty_row(col);
        if (row==-1) return false;
        board[row][col] = letter;
        ++n_moves;

        return true;

    };

    std::vector<bgf::Move<char>> FourBoard::get_valid_moves(char symbol) const {
        std::vector<bgf::Move<char>> moves;
        for (int col = 0; col < columns; ++col) {
            int row = lowest_empty_row(col);
            if (row != -1) {
                moves.emplace_back(row, col, symbol);
            }
        }
        return moves;
    }

    std::unique_ptr<bgf::Board<char>> FourBoard::clone() const {
        return std::make_unique<FourBoard>(*this);
    };








    bool FourBoard::has_four(char symbol) const {
        const int dirs[4][2] = { {0,1}, {1,0}, {1,1}, {1,-1} };
        for (int r = 0; r < rows; ++r) {
            for (int c = 0; c < columns; ++c) {
                for (int d = 0; d < 4; ++d) {
                    bool all_match = true;
                    for (int k = 0; k < 4; ++k) {
                        int rr = r + k * dirs[d][0];
                        int cc = c + k * dirs[d][1];
                        if (!in_bounds(rr, cc) || board[rr][cc] != symbol) {
                            all_match = false;
                            break;
                        }
                    }
                    if (all_match) return true;
                }
            }
        }
        return false;
    }

    bool FourBoard::is_win(const bgf::Player<char>& player) const {
        return has_four(player.get_symbol());
    }

    bool FourBoard::is_draw(const bgf::Player<char>& player) const {
        return n_moves == rows * columns && !has_four(player.get_symbol());
    }


    FourSimpleAI::FourSimpleAI(const std::string& name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {}

    std::optional<bgf::Move<char>> FourSimpleAI::choose_move() {
        if (!boardPtr) return std::nullopt;
        auto moves = boardPtr->get_valid_moves(symbol);
        if (moves.empty()) return std::nullopt;

        for (const auto& m : moves) {
            auto sim = boardPtr->clone();
            sim->update_board(m);
            if (sim->is_win(*this)) return m;
        }
        return moves[moves.size() / 2];
    }


    FourUI::FourUI() : bgf::ConsoleUI<char>(1) {}

    std::shared_ptr<bgf::Player<char>> FourUI::make_player(const std::string& name,
                                                           char symbol,
                                                           bgf::PlayerType type) {
        if (type == bgf::PlayerType::RANDOM)
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        if (type == bgf::PlayerType::AI)
            return std::make_shared<FourSimpleAI>(name, symbol);
        return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
    }

    std::array<std::shared_ptr<bgf::Player<char>>, 2> FourUI::setup_players() {
        std::string n1 = prompt_player_name("Player 1");
        bgf::PlayerType t1 = prompt_player_type("Player 1");

        std::string n2 = prompt_player_name("Player 2");
        bgf::PlayerType t2 = prompt_player_type("Player 2");

        std::cout << n1 << " plays X, " << n2 << " plays O\n";
        return { make_player(n1, 'X', t1), make_player(n2, 'O', t2) };
    }

    std::optional<bgf::Move<char>> FourUI::get_human_move(const bgf::Player<char>& player) {
        int col;
        std::cout << player.get_name() << " (" << player.get_symbol()
                  << ") enter column (0-6): ";
        if (!(std::cin >> col)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return std::nullopt;
        }
        return bgf::Move<char>(0, col, player.get_symbol());
    }


}