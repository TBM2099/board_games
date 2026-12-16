#pragma once

#include "../framework/GameWindow.h"

class MemoryGui : public gui::GameWindow<char>
{
public:
    using gui::GameWindow<char>::GameWindow;

protected:
    std::string title() const override;
    std::string hint() const override;
    std::shared_ptr<bgf::Board<char>> make_board() const override;
    gui::CellView cell_view(int row, int col, const char &value) const override;
};

std::unique_ptr<gui::WindowBase> create_memory_gui(HWND menu);
