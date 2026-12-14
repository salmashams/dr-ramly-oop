#ifndef OBSTACLES_TTT_H
#define OBSTACLES_TTT_H

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <random>
#include <string>
#include <vector>

namespace obstacles_ttt {

    class ObstacleBoard : public bgf::Board<char> {
        static constexpr char Blank = ' ';
        static constexpr char Obstacle = '#';
        std::mt19937 rng;
        bool has_four(char symbol) const;
        bool has_blank() const;
        void add_obstacles(int count);

    public:
        ObstacleBoard();
        bool update_board(const bgf::Move<char>& move) override;
        bool is_win(const bgf::Player<char>& player) const override;
        bool is_draw(const bgf::Player<char>& player) const override;
        std::unique_ptr<bgf::Board<char>> clone() const override;
        std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
    };

    class ObstacleSimpleAI : public bgf::Player<char> {
    public:
        ObstacleSimpleAI(const std::string& name, char symbol);
        std::optional<bgf::Move<char>> choose_move() override;
    };

    class ObstacleUI : public bgf::ConsoleUI<char> {
    public:
        ObstacleUI();
        std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
        std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
        void display_board_matrix(const std::vector<std::vector<char>>& matrix) const override;
    };

}

#endif
