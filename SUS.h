#ifndef SUS_H
#define SUS_H

#include "BoardGame_Framework.h"

#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

namespace sus {

    class SUS_Board : public bgf::Board<char> {
        int scores[2];

        static int index_of(char c);
        static char other(char c);
        int count_all() const;

    public:
        static const SUS_Board* current;

        SUS_Board();
        ~SUS_Board() override;

        bool is_full() const;
        int get_score(char symbol) const;

        bool update_board(const bgf::Move<char>& move) override;
        bool is_win(const bgf::Player<char>& player) const override;
        bool is_lose(const bgf::Player<char>& player) const override;
        bool is_draw(const bgf::Player<char>& player) const override;

        std::unique_ptr<bgf::Board<char>> clone() const override;
        std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
    };

    class SUS_AI_Player : public bgf::Player<char> {
    public:
        SUS_AI_Player(std::string name, char symbol);
        std::optional<bgf::Move<char>> choose_move() override;
    };

    class SUS_UI : public bgf::ConsoleUI<char> {
        char prompt_letter(const std::string& name);
        std::shared_ptr<bgf::Player<char>> make_player(const std::string& name,
                                                       char symbol,
                                                       bgf::PlayerType type);

    public:
        SUS_UI();

        std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
        std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
        void display_board_matrix(const std::vector<std::vector<char>>& matrix) const override;
    };

}

#endif
