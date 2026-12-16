#pragma once

#include "../framework/WindowBase.h"
#include <memory>
#include <string>
#include <vector>

// One line of the main menu: a name, a short rule and a factory.
struct GameEntry
{
    std::string name;
    std::string description;
    std::unique_ptr<gui::WindowBase> (*create)(HWND menu);
};

// To add a game: write its XxxGui.h/.cpp and add one line in GameCatalog.cpp.
const std::vector<GameEntry> &game_catalog();
