#include "ObstaclesTTT.h"

namespace obstacles_ttt { // <- kol haga hena


    ObstacleBoard::ObstacleBoard()
        : bgf::Board<char>(6, 6, Blank), rng(std::random_device{}()) {}

    bool ObstacleBoard::has_blank() const {
        for (int r = 0; r < rows; ++r) {
            for (int c = 0; c < columns; ++c) {
                if (board[r][c] == Blank) return true;
            }
        }
        return false;
    }


    

}
