#pragma once
#ifndef TICTACTOE4X4_H
#define TICTACTOE4X4_H
#include"BoardGame_Framework.h"
#include <vector>
#include <memory>
#include <optional>
#include <string>
#include <array>

namespace ttt_4x4 {

    class Board4x4 : public bgf::Board<char> {
    private:
        static constexpr char BLANK = ' ';

        bool in_bounds(int r, int c) const;
        bool is_adjacent(int r1, int c1, int r2, int c2) const;

    public:
        Board4x4();
        ~Board4x4() override = default;

        bool update_board(const bgf::Move<char>& move) override;
        bool undo_move(const bgf::Move<char>& move) override;
        bool is_win(const bgf::Player<char>& player) const override;
        bool is_draw(const bgf::Player<char>& player) const override;
        std::unique_ptr<bgf::Board<char>> clone() const override;
        std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
    };

    class SmartPlayer4x4 : public bgf::Player<char> {
    private:
        static constexpr int MAX_DEPTH = 4; // عمق مناسب وسريع جداً لبورد 4x4

        char opponent_symbol() const;
        int evaluate_board(const bgf::Board<char>& sim_board) const;
        int minimax(bgf::Board<char>& sim_board, int depth, int alpha, int beta, bool is_maximizing);

    public:
        SmartPlayer4x4(const std::string& name, char symbol);
        std::optional<bgf::Move<char>> choose_move() override;
    };

    class UI4x4 : public bgf::ConsoleUI<char> {
    public:
        UI4x4();
        std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
        std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
    };

}
#endif