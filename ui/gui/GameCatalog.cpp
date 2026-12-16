#include "GameCatalog.h"

#include "../games/XOGui.h"
#include "../games/InfinityGui.h"
#include "../games/NumericalGui.h"
#include "../games/MemoryGui.h"
#include "../games/MisereGui.h"
#include "../games/FiveByFiveGui.h"
#include "../games/WordGui.h"
#include "../games/DiamondGui.h"
#include "../games/FourByFourGui.h"
#include "../games/FourInRowGui.h"
#include "../games/PyramidGui.h"
#include "../games/SusGui.h"

const std::vector<GameEntry> &game_catalog()
{
    static const std::vector<GameEntry> games = {
        {"Classic X-O", "3x3 - three in a row wins", create_xo_gui},
        {"Infinity X-O", "Only your last 3 marks stay", create_infinity_gui},
        {"Numerical X-O", "Odd vs even - make a line of 15", create_numerical_gui},
        {"Memory X-O", "Marks are hidden - remember!", create_memory_gui},
        {"Misere X-O", "Three in a row loses!", create_misere_gui},
        {"5x5 X-O", "Most 3-in-a-rows after 24 moves", create_five_by_five_gui},
        {"Word X-O", "Complete a valid 3-letter word", create_word_gui},
        {"Diamond X-O", "A line of 4 plus a line of 3", create_diamond_gui},
        {"4x4 X-O", "Move your pieces, make three", create_four_by_four_gui},
        {"Four in a Row", "Drop discs, connect four", create_four_in_row_gui},
        {"Pyramid X-O", "Three in a row on the pyramid", create_pyramid_gui},
        {"SUS", "Score points by spelling S-U-S", create_sus_gui},
    };
    return games;
}
