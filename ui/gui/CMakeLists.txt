cmake_minimum_required(VERSION 3.16)
project(BoardGamesGUI CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Project root (this file lives in ui/gui)
set(ROOT ${CMAKE_CURRENT_SOURCE_DIR}/../..)

# NOTE: XO-Windows.cpp is NOT listed: it has its own WinMain (old single-game demo).
add_executable(BoardGamesGUI WIN32
    App.cpp

    # GUI framework
    framework/GuiPaint.cpp
    framework/WindowBase.cpp

    # Menu
    menu/GameCatalog.cpp
    menu/MenuWindow.cpp

    # One GUI file per game
    games/XOGui.cpp
    games/InfinityGui.cpp
    games/NumericalGui.cpp
    games/MemoryGui.cpp
    games/MisereGui.cpp
    games/FiveByFiveGui.cpp
    games/WordGui.cpp
    games/DiamondGui.cpp
    games/FourByFourGui.cpp
    games/FourInRowGui.cpp
    games/PyramidGui.cpp
    games/SusGui.cpp

    # Game rules (unchanged)
    ${ROOT}/games/xo/XO_Game.cpp
    ${ROOT}/games/infinity_xo/InfinityBoard.cpp
    ${ROOT}/games/infinity_xo/InfinityMinimaxPlayer.cpp
    ${ROOT}/games/numerical/numerical_game.cpp
    ${ROOT}/games/memory_xo/memory_xo.cpp
    ${ROOT}/games/misere/Misere_Game.cpp
    ${ROOT}/games/five_by_five_xo/FiveByFive_Game.cpp
    ${ROOT}/games/word_xo/word_xo.cpp
    ${ROOT}/games/diamond/Diamond_Game.cpp
    ${ROOT}/games/four_by_four_xo/FourByFour_Game.cpp
    ${ROOT}/games/four_in_row/FourInRow_Game.cpp
    ${ROOT}/games/pyramid/PyramidBoard.cpp
    ${ROOT}/games/sus_xo/sus.cpp
)

target_link_libraries(BoardGamesGUI PRIVATE user32 gdi32)

# Word X-O reads its dictionary from "data/dic.txt" (relative to the working directory).
if(EXISTS ${ROOT}/docs/dic.txt)
    add_custom_command(TARGET BoardGamesGUI POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E make_directory $<TARGET_FILE_DIR:BoardGamesGUI>/data
        COMMAND ${CMAKE_COMMAND} -E copy ${ROOT}/docs/dic.txt $<TARGET_FILE_DIR:BoardGamesGUI>/data/dic.txt)
endif()
