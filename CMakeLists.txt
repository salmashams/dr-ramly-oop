cmake_minimum_required(VERSION 3.16)
project(dr_ramly_oop LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)
include_directories(.)

# Shared game logic for all 12 games (no main)
add_library(game_logic STATIC
        BoardGame_Framework.h
        SUS.cpp                SUS.h
        XO_Game.cpp            XO_Game.h
        FourInARow.cpp         FourInARow.h
        Game5x5.cpp            Game5x5.h
        Word.cpp               Word.h
        Misere_Game.cpp        Misere_Game.h
        TicTacToe4x4.cpp       TicTacToe4x4.h
        Pyramid_Game.cpp       Pyramid_Game.h
        numerical.cpp          numerical.h
        Diamond_Game.cpp       Diamond_Game.h
        Memory_Game.cpp        Memory_Game.h
        ObstaclesTTT.cpp       ObstaclesTTT.h
)

# Qt GUI executable
add_executable(BoardGamesGUI
        main.cpp
        mainwindow.cpp
        mainwindow.h
        mainwindow.ui
        sustab.cpp
        sustab.h
        sustab.ui
        fourtabe.cpp
        fourtabe.h
        fourtabe.ui
        numericaltab.cpp
        numericaltab.h
        numericaltab.ui
        xotab.cpp
        xotab.h
        xotab.ui
        pyramidtab.cpp
        pyramidtab.h
        pyramidtab.ui
        fourbyfourtab.cpp
        fourbyfourtab.h
        fourbyfourtab.ui
        miseretab.cpp
        miseretab.h
        miseretab.ui
        diamondtab.cpp
        diamondtab.h
        diamondtab.ui
        obstaclestab.cpp
        obstaclestab.h
        obstaclestab.ui
        game5x5tab.cpp
        game5x5tab.h
        game5x5tab.ui
        wordtab.cpp
        wordtab.h
        wordtab.ui
        memorytab.cpp
        memorytab.h
        memorytab.ui
)
target_link_libraries(BoardGamesGUI PRIVATE game_logic Qt6::Widgets)

# Console executable (old menu)
add_executable(BoardGamesConsole
        console.cpp
)
target_link_libraries(BoardGamesConsole PRIVATE game_logic)
