#pragma once
#include "BoardGame_Framework.h" 
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

class Board5x5 : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';

public:
    int countLines(char symbol) const {
        int lines = 0;
        for (int r = 0; r < 5; r++) {
            for (int c = 0; c <= 2; c++) {
                if (board[r][c] == symbol && board[r][c + 1] == symbol && board[r][c + 2] == symbol)
                    lines++;
            }
        }
        for (int r = 0; r <= 2; r++) {
            for (int c = 0; c < 5; c++) {
                if (board[r][c] == symbol && board[r + 1][c] == symbol && board[r + 2][c] == symbol)
                    lines++;
            }
        }
        for (int r = 0; r <= 2; r++) {
            for (int c = 0; c <= 2; c++) {
                if (board[r][c] == symbol && board[r + 1][c + 1] == symbol && board[r + 2][c + 2] == symbol)
                    lines++;
            }
        }
        for (int r = 0; r <= 2; r++) {
            for (int c = 2; c < 5; c++) {
                if (board[r][c] == symbol && board[r + 1][c - 1] == symbol && board[r + 2][c - 2] == symbol)
                    lines++;
            }
        }

        return lines;
    }
    Board5x5();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    bool is_lose(const bgf::Player<char>& player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};
class Board5x5MinimaxPlayer : public bgf::Player<char> {
private:
    static constexpr int MAX_DEPTH = 4;

    char opponent_symbol() const;
    int minimax(Board5x5& sim, int depth, bool maximizing, int alpha, int beta) const;

public:
    Board5x5MinimaxPlayer(std::string name, char symbol);

    std::optional<bgf::Move<char>> choose_move() override;
};
class Board5x5UI : public bgf::ConsoleUI<char> {
public:
    Board5x5UI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};