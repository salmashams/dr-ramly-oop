#include "Diamond_Game.h"
#include <cmath>
#include <iostream>
#include <limits>


DiamondBoard::DiamondBoard() : bgf::Board<char>(5, 5, ' ') {
   
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            if (!is_inside_diamond(i, j)) {
                board[i][j] = '#';
            }
        }
    }
}

bool DiamondBoard::is_inside_diamond(int x, int y) const {
    return (std::abs(x - 2) + std::abs(y - 2)) <= 2;
}

bool DiamondBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] != ' ') {
        return false;
    }

    board[x][y] = move.get_symbol();
    n_moves++;
    return true;
}

bool DiamondBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || !is_inside_diamond(x, y) || board[x][y] == ' ') {
        return false;
    }

    board[x][y] = ' ';
    n_moves--;
    return true;
}


bool DiamondBoard::has_line_of_length(char sym, int target_len, int dir_type) const {
    int dx[4] = { 0, 1, 1, 1 };
    int dy[4] = { 1, 0, 1, -1 };

    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            if (board[i][j] != sym) continue;

            int count = 0;
            for (int step = 0; step < target_len; step++) {
                int nx = i + step * dx[dir_type];
                int ny = j + step * dy[dir_type];

                if (in_bounds(nx, ny) && board[nx][ny] == sym) {
                    count++;
                } else {
                    break;
                }
            }

            if (count == target_len) return true;
        }
    }
    return false;
}

bool DiamondBoard::is_win(const bgf::Player<char>& player) const {
    char sym = player.get_symbol();


    for (int dir3 = 0; dir3 < 4; dir3++) {
        if (!has_line_of_length(sym, 3, dir3)) continue;

        for (int dir4 = 0; dir4 < 4; dir4++) {
            if (dir3 == dir4) continue; 
            if (has_line_of_length(sym, 4, dir4)) {
                return true;
            }
        }
    }
    return false;
}

bool DiamondBoard::is_draw(const bgf::Player<char>& player) const {

    return (n_moves == 13 && !is_win(player));
}

std::unique_ptr<bgf::Board<char>> DiamondBoard::clone() const {
    return std::make_unique<DiamondBoard>(*this);
}

std::vector<bgf::Move<char>> DiamondBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            if (board[i][j] == ' ') {
                moves.push_back(bgf::Move<char>(i, j, symbol));
            }
        }
    }
    return moves;
}

DiamondAIPlayer::DiamondAIPlayer(std::string name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {}

std::optional<bgf::Move<char>> DiamondAIPlayer::choose_move() {
    const bgf::Board<char>* current_board = this->get_board_ptr();
    if (!current_board) return std::nullopt;

    auto temp_board = current_board->clone();
    auto valid_moves = temp_board->get_valid_moves(this->symbol);
    if (valid_moves.empty()) return std::nullopt;

    char opp_sym = (this->symbol == 'X') ? 'O' : 'X';
    bgf::Player<char> ai_player("AI", this->symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp_player("Opp", opp_sym, bgf::PlayerType::HUMAN);

    for (const auto& m : valid_moves) {
        temp_board->update_board(m);
        if (temp_board->is_win(ai_player)) return m;
        temp_board->undo_move(m);
    }

   
    for (const auto& m : valid_moves) {
        bgf::Move<char> opp_move(m.get_x(), m.get_y(), opp_sym);
        temp_board->update_board(opp_move);
        if (temp_board->is_win(opp_player)) return m;
        temp_board->undo_move(opp_move);
    }

  
    for (const auto& m : valid_moves) {
        if (m.get_x() == 2 && m.get_y() == 2) return m;
    }

   
    return valid_moves[0];
}



DiamondUI::DiamondUI() : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> DiamondUI::setup_players() {
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    char symbols[2] = { 'X', 'O' };

    for (int i = 0; i < 2; i++) {
        std::string label = (i == 0) ? "Player X" : "Player O";
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::RANDOM) {
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, symbols[i]);
        } else if (type == bgf::PlayerType::AI) {
            players[i] = std::make_shared<DiamondAIPlayer>(name, symbols[i]);
        } else {
            players[i] = std::make_shared<bgf::Player<char>>(name, symbols[i], bgf::PlayerType::HUMAN);
        }
    }

    return players;
}

std::optional<bgf::Move<char>> DiamondUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
              << "), enter row and col (0 to 4): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 4 || y < 0 || y > 4) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input! Enter two numbers from 0 to 4: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}