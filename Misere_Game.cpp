#include "Misere_Game.h"
#include <algorithm>
#include <iostream>
#include <limits>

MisereBoard::MisereBoard() : bgf::Board<char>(3, 3, ' ') {}

bool MisereBoard::has_three(char sym) const {
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == sym && board[i][1] == sym && board[i][2] == sym) return true;
        if (board[0][i] == sym && board[1][i] == sym && board[2][i] == sym) return true;
    }
    if (board[0][0] == sym && board[1][1] == sym && board[2][2] == sym) return true;
    if (board[0][2] == sym && board[1][1] == sym && board[2][0] == sym) return true;
    return false;
}

bool MisereBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    if (!in_bounds(x, y) || board[x][y] != ' ') return false;

    board[x][y] = move.get_symbol();
    n_moves++;
    return true;
}

bool MisereBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    if (!in_bounds(x, y) || board[x][y] == ' ') return false;

    board[x][y] = ' ';
    n_moves--;
    return true;
}

bool MisereBoard::is_win(const bgf::Player<char>& player) const {
    return false;
}

bool MisereBoard::is_lose(const bgf::Player<char>& player) const {
    return has_three(player.get_symbol());
}

bool MisereBoard::is_draw(const bgf::Player<char>& player) const {
    return (n_moves == 9 && !is_lose(player));
}

std::unique_ptr<bgf::Board<char>> MisereBoard::clone() const {
    return std::make_unique<MisereBoard>(*this);
}

std::vector<bgf::Move<char>> MisereBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == ' ') {
                moves.push_back(bgf::Move<char>(i, j, symbol));
            }
        }
    }
    return moves;
}

MisereAIPlayer::MisereAIPlayer(std::string name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {}

int MisereAIPlayer::minimax(bgf::Board<char>& temp_board, int depth, bool is_ai_turn) const {
    char ai_sym = this->symbol;
    char opp_sym = (ai_sym == 'X') ? 'O' : 'X';

    bgf::Player<char> ai_player("AI", ai_sym, bgf::PlayerType::AI);
    bgf::Player<char> opp_player("Opp", opp_sym, bgf::PlayerType::HUMAN);

    if (temp_board.is_lose(ai_player)) return -10 + depth;
    if (temp_board.is_lose(opp_player)) return 10 - depth;
    if (temp_board.get_n_moves() == 9) return 0;

    if (is_ai_turn) {
        int best = -1000;
        for (const auto& m : temp_board.get_valid_moves(ai_sym)) {
            temp_board.update_board(m);
            int score = minimax(temp_board, depth + 1, false);
            temp_board.undo_move(m);
            if (score > best) best = score;
        }
        return best;
    } else {
        int best = 1000;
        for (const auto& m : temp_board.get_valid_moves(opp_sym)) {
            temp_board.update_board(m);
            int score = minimax(temp_board, depth + 1, true);
            temp_board.undo_move(m);
            if (score < best) best = score;
        }
        return best;
    }
}

std::optional<bgf::Move<char>> MisereAIPlayer::choose_move() {
    const bgf::Board<char>* current_board = this->get_board_ptr();
    if (!current_board) return std::nullopt;

    auto temp_board = current_board->clone();
    auto valid_moves = temp_board->get_valid_moves(this->symbol);
    if (valid_moves.empty()) return std::nullopt;

    int best_score = -1000;
    bgf::Move<char> best_move = valid_moves[0];

    for (const auto& m : valid_moves) {
        temp_board->update_board(m);
        int score = minimax(*temp_board, 0, false);
        temp_board->undo_move(m);

        if (score > best_score) {
            best_score = score;
            best_move = m;
        }
    }
    return best_move;
}

MisereUI::MisereUI() : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> MisereUI::setup_players() {
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    char symbols[2] = { 'X', 'O' };

    for (int i = 0; i < 2; i++) {
        std::string label = (i == 0) ? "Player X" : "Player O";
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::RANDOM) {
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, symbols[i]);
        } else if (type == bgf::PlayerType::AI) {
            players[i] = std::make_shared<MisereAIPlayer>(name, symbols[i]);
        } else {
            players[i] = std::make_shared<bgf::Player<char>>(name, symbols[i], bgf::PlayerType::HUMAN);
        }
    }
    return players;
}

std::optional<bgf::Move<char>> MisereUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
              << "), enter row and col (0 to 2): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input! Enter two numbers from 0 to 2: ";
    }
    return bgf::Move<char>(x, y, player.get_symbol());
}