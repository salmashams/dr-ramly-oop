#include "BoardGame_Framework.h"
#include "XO_Game.h"
#include"numerical.h"
#include "Memory_Game.h"
#include "Pyramid_Game.h"
#include "TicTacToe4x4.h"
#include "Game5x5.h"
#include "SUS.h"
#include "Diamond_Game.h"
#include "FourInARow.h"
#include "Misere_Game.h"
#include "Word.h"
#include "ObstaclesTTT.h"
#include <iostream>
#include <limits>
#include <memory>

using namespace std;

template <typename BoardType, typename UIType, typename CellType>
void run_game() {
    auto ui = make_shared<UIType>();
    auto board = make_shared<BoardType>();
    auto players = ui->setup_players();

    bgf::GameEngine<CellType> game(board, players, ui);
    game.run();
}

int main() {
    while (true) {
        cout << "\n========================================\n"
            << "       FCAI Board Games Suite\n"
            << "========================================\n"
            << "1.  Classic X-O (3x3)\n"
            << "2.  SUS Game\n"
            << "3.  Four-in-a-Row\n"
            << "4.  5x5 Tic-Tac-Toe\n"
            << "5.  Word Tic-Tac-Toe\n"
            << "6.  Misere Tic-Tac-Toe\n"
            << "7.  4x4 Moving Tic-Tac-Toe\n"
            << "8.  Pyramid Tic-Tac-Toe\n"
            << "9.  Numerical Tic-Tac-Toe\n"
            << "10. Diamond Tic-Tac-Toe\n"
            << "11. Memory Tic-Tac-Toe\n"
            << "12. Obstcales Tic-Tac-Toe\n"
            << "0.  Exit\n"
            << "----------------------------------------\n"
            << "Choose a game: ";

        int choice;
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter a number.\n";
            continue;
        }

        if (choice == 0) {
            cout << "Exiting program. Goodbye!\n";
            break;
        }

        switch (choice) {
        case 1:
            run_game<XOBoard, XOConsoleUI, char>();
            break;
        case 2:
            run_game<sus::SUS_Board, sus::SUS_UI, char>();
            break;
        case 3:
            run_game<four_in_a_row::FourBoard, four_in_a_row::FourUI, char>();
            break;
        case 4:
            run_game<Board5x5, Board5x5UI, char>();
            break;
        case 5:
            run_game<WordBoard, WordConsoleUI, char>();
            break;
        case 6:
            run_game<MisereBoard, MisereUI, char>();
            break;
        case 7:
            run_game<ttt_4x4::Board4x4, ttt_4x4::UI4x4, char>();
            break;
        case 8:
            run_game<pyramid_ttt::PyramidBoard, pyramid_ttt::PyramidUI, char>();
            break;
        case 9:
            run_game<numerical_ttt::NumericalBoard, numerical_ttt::NumericalUI, int>();
            break;
        case 10:
            run_game<DiamondBoard, DiamondUI, char>();
            break;
        case 11:
            run_game<MemoryBoard, MemoryUI, char>();
            break;
        case 12:
            run_game<obstacles_ttt::ObstacleBoard, obstacles_ttt::ObstacleUI, char>();
            break;
        default:
            cout << "Invalid choice. Please select a valid option.\n";
            break;
       
        }
    }
    return 0;
}
