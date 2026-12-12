#include "Word.h"
#include <iostream>
#include <fstream>
#include <cctype>
#include <limits>

WordBoard::WordBoard()
    : bgf::Board<char>(3, 3, BLANK) {
    load_dictionary("dic.txt");
}

void WordBoard::load_dictionary(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cout << "Error: Could not open " << filename << "\n";
        return;
    }

    std::string word;
    while (file >> word) {
        for (int i = 0; i < word.length(); i++) {
            word[i] = toupper(word[i]);
        }
        if (word.length() == 3) {
            dictionary.insert(word);
        }
    }
}

bool WordBoard::is_word_valid(const std::string& word) const {
    return dictionary.find(word) != dictionary.end();
}

bool WordBoard::has_winning_word() const {
    for (int r = 0; r < 3; r++) {
        if (board[r][0] != BLANK && board[r][1] != BLANK && board[r][2] != BLANK) {
            std::string w = "";
            w += board[r][0];
            w += board[r][1];
            w += board[r][2];
            if (is_word_valid(w)) return true;
        }
    }

    for (int c = 0; c < 3; c++) {
        if (board[0][c] != BLANK && board[1][c] != BLANK && board[2][c] != BLANK) {
            std::string w = "";
            w += board[0][c];
            w += board[1][c];
            w += board[2][c];
            if (is_word_valid(w)) return true;
        }
    }

    if (board[0][0] != BLANK && board[1][1] != BLANK && board[2][2] != BLANK) {
        std::string w = "";
        w += board[0][0];
        w += board[1][1];
        w += board[2][2];
        if (is_word_valid(w)) return true;
    }

    if (board[0][2] != BLANK && board[1][1] != BLANK && board[2][0] != BLANK) {
        std::string w = "";
        w += board[0][2];
        w += board[1][1];
        w += board[2][0];
        if (is_word_valid(w)) return true;
    }

    return false;
}

bool WordBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char letter = toupper(move.get_symbol());

    if (!in_bounds(x, y) || board[x][y] != BLANK || !isalpha(letter)) {
        return false;
    }

    board[x][y] = letter;
    n_moves++;
    return true;
}

bool WordBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    n_moves--;
    return true;
}

bool WordBoard::is_win(const bgf::Player<char>& player) const {
    return has_winning_word();
}

bool WordBoard::is_draw(const bgf::Player<char>& player) const {
    return (n_moves == 9 && !has_winning_word());
}

std::unique_ptr<bgf::Board<char>> WordBoard::clone() const {
    return std::make_unique<WordBoard>(*this);
}

std::vector<bgf::Move<char>> WordBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> valid_moves;

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            if (board[i][j] == BLANK) {
                for (char ch = 'A'; ch <= 'Z'; ch++) {
                    valid_moves.push_back(bgf::Move<char>(i, j, ch));
                }
            }
        }
    }
    return valid_moves;
}
WordAIPlayer::WordAIPlayer(std::string name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {
}

std::optional<bgf::Move<char>> WordAIPlayer::choose_move() {
    auto* board_ptr = get_board_ptr();
    if (!board_ptr) return std::nullopt;

    auto moves = board_ptr->get_valid_moves(symbol);
    if (moves.empty()) return std::nullopt;

    for (const auto& move : moves) {
        auto sim = board_ptr->clone();
        sim->update_board(move);
        if (sim->is_win(*this)) {
            return move;
        }
    }

    char opp_sym = (symbol == '1') ? '2' : '1';
    bgf::Player<char> opponent("Opp", opp_sym, bgf::PlayerType::HUMAN);

    std::string common_letters = "AEIOURSTLN";
    std::vector<bgf::Move<char>> safe_moves;

    for (const auto& move : moves) {
        if (common_letters.find(move.get_symbol()) == std::string::npos) {
            continue;
        }

        auto sim = board_ptr->clone();
        sim->update_board(move);

        bool opp_can_win = false;
        auto opp_moves = sim->get_valid_moves(opp_sym);
        for (const auto& opp_move : opp_moves) {
            auto sim2 = sim->clone();
            sim2->update_board(opp_move);
            if (sim2->is_win(opponent)) {
                opp_can_win = true;
                break;
            }
        }

        if (!opp_can_win) {
            if (move.get_x() == 1 && move.get_y() == 1) {
                return move;
            }
            safe_moves.push_back(move);
        }
    }

    if (!safe_moves.empty()) {
        return safe_moves[rand() % safe_moves.size()];
    }

    return moves[rand() % moves.size()];
}

WordConsoleUI::WordConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> WordConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<WordAIPlayer>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
        };

    return {
        create_player("Player 1", '1'),
        create_player("Player 2", '2')
    };
}

std::optional<bgf::Move<char>> WordConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    char letter;

    std::cout << "\n" << player.get_name() << ", enter x, y (0 to 2) and a letter: ";

    while (!(std::cin >> x >> y >> letter) || x < 0 || x > 2 || y < 0 || y > 2 || !isalpha(letter)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter x, y (0 to 2) and a valid letter: ";
    }

    return bgf::Move<char>(x, y, toupper(letter));
}
