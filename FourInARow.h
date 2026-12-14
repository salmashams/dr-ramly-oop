#pragma once
#ifndef FOUR_IN_A_ROW_H
#define FOUR_IN_A_ROW_H

#include "BoardGame_Framework.h"

#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

namespace four_in_a_row {

    class FourBoard : public bgf::Board<char> {
    private:
        static constexpr char Blank = ' ';
        int lowest_empty_row(int col) const;
        bool has_four(char symbol) const;

    public:
        FourBoard();
        ~FourBoard() override = default;

        bool update_board(const bgf::Move<char>& move) override;

        bool is_win(const bgf::Player<char>& player) const override;
        bool is_draw(const bgf::Player<char>& player) const override;

        std::unique_ptr<bgf::Board<char>> clone() const override;
        std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
    };

    class FourSimpleAI : public bgf::Player<char> {
    public:
        FourSimpleAI(const std::string& name, char symbol);
        std::optional<bgf::Move<char>> choose_move() override;
    };

    class FourUI : public bgf::ConsoleUI<char> {
    private:
        std::shared_ptr<bgf::Player<char>> make_player(const std::string& name,
                                                       char symbol,
                                                       bgf::PlayerType type);

    public:
        FourUI();

        std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
        std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
    };


}

#endif
