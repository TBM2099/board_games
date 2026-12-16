#pragma once

#include "../framework/GameWindow.h"

class SusGui : public gui::GameWindow<char>
{
public:
    using gui::GameWindow<char>::GameWindow;

protected:
    std::string title() const override;
    std::string hint() const override;
    std::shared_ptr<bgf::Board<char>> make_board() const override;
    std::array<char, 2> symbols() const override;
};

std::unique_ptr<gui::WindowBase> create_sus_gui(HWND menu);
