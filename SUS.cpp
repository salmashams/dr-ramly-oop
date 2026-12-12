#include "SUS.h"

#include <cctype>
#include <iostream>
#include <limits>

namespace sus {

const SUS_Board* SUS_Board::current = nullptr;

SUS_Board::SUS_Board() : bgf::Board<char>(3, 3, ' ') {
    scores[0] = 0;
    scores[1] = 0;
    current = this;
}

SUS_Board::~SUS_Board() {
    if (current == this) current = nullptr;
}

int SUS_Board::index_of(char c) {
    if (c == 'S') return 0;
    return 1;
}

char SUS_Board::other(char c) {
    if (c == 'S') return 'U';
    return 'S';
}

int SUS_Board::count_all() const {
    const int lines[8][3][2] = {
        {{0,0},{0,1},{0,2}},
        {{1,0},{1,1},{1,2}},
        {{2,0},{2,1},{2,2}},
        {{0,0},{1,0},{2,0}},
        {{0,1},{1,1},{2,1}},
        {{0,2},{1,2},{2,2}},
        {{0,0},{1,1},{2,2}},
        {{0,2},{1,1},{2,0}}
    };

    int total = 0;
    for (int i = 0; i < 8; i++) {
        char a = board[lines[i][0][0]][lines[i][0][1]];
        char b = board[lines[i][1][0]][lines[i][1][1]];
        char c = board[lines[i][2][0]][lines[i][2][1]];
        if (a == 'S' && b == 'U' && c == 'S')
            total++;
    }
    return total;
}

bool SUS_Board::is_full() const {
    return n_moves == 9;
}

int SUS_Board::get_score(char symbol) const {
    return scores[index_of(symbol)];
}

bool SUS_Board::update_board(const bgf::Move<char>& move) {
    int r = move.get_x();
    int c = move.get_y();
    char letter = move.get_symbol();

    if (letter != 'S' && letter != 'U') return false;
    if (!in_bounds(r, c)) return false;
    if (board[r][c] != ' ') return false;

    int before = count_all();
    board[r][c] = letter;
    n_moves++;
    scores[index_of(letter)] += count_all() - before;
    return true;
}

bool SUS_Board::is_win(const bgf::Player<char>& player) const {
    if (!is_full()) return false;
    char mine = player.get_symbol();
    return get_score(mine) > get_score(other(mine));
}

bool SUS_Board::is_lose(const bgf::Player<char>& player) const {
    if (!is_full()) return false;
    char mine = player.get_symbol();
    return get_score(mine) < get_score(other(mine));
}

bool SUS_Board::is_draw(const bgf::Player<char>& player) const {
    if (!is_full()) return false;
    char mine = player.get_symbol();
    return get_score(mine) == get_score(other(mine));
}

std::unique_ptr<bgf::Board<char>> SUS_Board::clone() const {
    return std::make_unique<SUS_Board>(*this);
}

std::vector<bgf::Move<char>> SUS_Board::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (board[i][j] == ' ')
                moves.emplace_back(i, j, symbol);
    return moves;
}

SUS_AI_Player::SUS_AI_Player(std::string name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {}

std::optional<bgf::Move<char>> SUS_AI_Player::choose_move() {
    const bgf::Board<char>* real = get_board_ptr();
    if (!real) return std::nullopt;

    std::vector<bgf::Move<char>> moves = real->get_valid_moves(get_symbol());
    if (moves.empty()) return std::nullopt;

    bgf::Move<char> best = moves[0];
    int bestScore = -1;

    for (const auto& m : moves) {
        std::unique_ptr<bgf::Board<char>> copy = real->clone();
        SUS_Board* sim = static_cast<SUS_Board*>(copy.get());
        sim->update_board(m);
        int s = sim->get_score(get_symbol());
        if (s > bestScore) {
            bestScore = s;
            best = m;
        }
    }
    return best;
}

SUS_UI::SUS_UI() : bgf::ConsoleUI<char>(1) {}

char SUS_UI::prompt_letter(const std::string& name) {
    char ch = ' ';
    while (ch != 'S' && ch != 'U') {
        std::cout << name << ", choose your letter (S or U): ";
        std::cin >> ch;
        ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
        if (ch != 'S' && ch != 'U') {
            std::cout << "Invalid letter.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    }
    return ch;
}

std::shared_ptr<bgf::Player<char>> SUS_UI::make_player(const std::string& name,
                                                       char symbol,
                                                       bgf::PlayerType type) {
    if (type == bgf::PlayerType::RANDOM)
        return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
    if (type == bgf::PlayerType::AI)
        return std::make_shared<SUS_AI_Player>(name, symbol);
    return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> SUS_UI::setup_players() {
    std::string n1 = prompt_player_name("Player 1");
    bgf::PlayerType t1 = prompt_player_type("Player 1");
    char l1 = prompt_letter(n1);
    char l2 = (l1 == 'S') ? 'U' : 'S';

    std::string n2 = prompt_player_name("Player 2");
    bgf::PlayerType t2 = prompt_player_type("Player 2");

    std::cout << n1 << " plays " << l1 << ", " << n2 << " plays " << l2 << "\n";
    return { make_player(n1, l1, t1), make_player(n2, l2, t2) };
}

std::optional<bgf::Move<char>> SUS_UI::get_human_move(const bgf::Player<char>& player) {
    int r, c;
    std::cout << player.get_name() << " (" << player.get_symbol()
              << ") enter row and column (0-2): ";
    if (!(std::cin >> r >> c)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }
    return bgf::Move<char>(r, c, player.get_symbol());
}

void SUS_UI::display_board_matrix(const std::vector<std::vector<char>>& matrix) const {
    bgf::ConsoleUI<char>::display_board_matrix(matrix);
    if (SUS_Board::current)
        std::cout << "Scores -> S: " << SUS_Board::current->get_score('S')
                  << " | U: " << SUS_Board::current->get_score('U') << "\n";
}

}

