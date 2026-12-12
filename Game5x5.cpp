#include "Game5x5.h"
#include <algorithm>
#include <iostream>
#include <limits>


Board5x5::Board5x5()
    : bgf::Board<char>(5, 5, BLANK) {
}

bool Board5x5::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();
    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }
    board[x][y] = symbol;
    n_moves++;
    return true;
}
bool Board5x5::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    n_moves--;
    return true;
}
bool Board5x5::is_win(const bgf::Player<char>& player) const {
    if (n_moves < 24) return false;

    char symbol = player.get_symbol();
    char opponent = (symbol == 'X') ? 'O' : 'X';

    return countLines(symbol) > countLines(opponent);
}
bool Board5x5::is_lose(const bgf::Player<char>& player) const {
    if (n_moves < 24) return false;

    char symbol = player.get_symbol();
    char opponent = (symbol == 'X') ? 'O' : 'X';

    return countLines(symbol) < countLines(opponent);
}

bool Board5x5::is_draw(const bgf::Player<char>& player) const {
    if (n_moves < 24) return false;

    char symbol = player.get_symbol();
    char opponent = (symbol == 'X') ? 'O' : 'X';

    return countLines(symbol) == countLines(opponent);
}
std::unique_ptr<bgf::Board<char>> Board5x5::clone() const {
    return std::make_unique<Board5x5>(*this);
}

std::vector<bgf::Move<char>> Board5x5::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> valid_moves;

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            if (board[i][j] == BLANK) {
                valid_moves.push_back(bgf::Move<char>(i, j, symbol));
            }
        }
    }
    return valid_moves;
}
// ==================== Board5x5MinimaxPlayer ====================

Board5x5MinimaxPlayer::Board5x5MinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}

char Board5x5MinimaxPlayer::opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X';
}

int Board5x5MinimaxPlayer::minimax(Board5x5& sim, int depth, bool maximizing,
    int alpha, int beta) const {
    int eval = sim.countLines(this->symbol) - sim.countLines(opponent_symbol());

    
    if (depth == 0 || sim.get_n_moves() >= 24) return eval;

    char current = maximizing ? this->symbol : opponent_symbol();
    std::vector<bgf::Move<char>> moves = sim.get_valid_moves(current);
    if (moves.empty()) return eval;

    if (maximizing) {
        int best = -1000;
        for (const auto& m : moves) {
            sim.update_board(m);
            best = std::max(best, minimax(sim, depth - 1, false, alpha, beta));
            sim.undo_move(m);
            alpha = std::max(alpha, best);
            if (beta <= alpha) break;   
        }
        return best;
    }
    else {
        int best = 1000;
        for (const auto& m : moves) {
            sim.update_board(m);
            best = std::min(best, minimax(sim, depth - 1, true, alpha, beta));
            sim.undo_move(m);
            beta = std::min(beta, best);
            if (beta <= alpha) break;   
        }
        return best;
    }
}

std::optional<bgf::Move<char>> Board5x5MinimaxPlayer::choose_move() {
    const bgf::Board<char>* board = this->get_board_ptr();
    if (!board) return std::nullopt;

    std::unique_ptr<bgf::Board<char>> base = board->clone();
    if (!base) return std::nullopt;

    Board5x5* sim = dynamic_cast<Board5x5*>(base.get());
    if (!sim) return std::nullopt;

    std::vector<bgf::Move<char>> candidates = sim->get_valid_moves(this->symbol);
    if (candidates.empty()) return std::nullopt;

    int best_score = -1000;
    std::vector<bgf::Move<char>> best_moves;

    for (const auto& m : candidates) {
        sim->update_board(m);
        int score = minimax(*sim, MAX_DEPTH - 1, false, -1000, 1000);
        sim->undo_move(m);

        if (score > best_score) {
            best_score = score;
            best_moves.clear();
            best_moves.push_back(m);
        }
        else if (score == best_score) {
            best_moves.push_back(m);
        }
    }

    static std::mt19937 rng{ std::random_device{}() };
    std::uniform_int_distribution<int> dist(0, static_cast<int>(best_moves.size()) - 1);
    return best_moves[dist(rng)];
}

Board5x5UI::Board5x5UI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> Board5x5UI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<Board5x5MinimaxPlayer>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
        };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>> Board5x5UI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 4): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 4 || y < 0 || y > 4) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 4: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}