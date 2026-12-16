#pragma once

#include "../framework/GameWindow.h"

class PyramidGui : public gui::GameWindow<char>
{
public:
    using gui::GameWindow<char>::GameWindow;

protected:
    std::string title() const override;
    std::string hint() const override;
    std::shared_ptr<bgf::Board<char>> make_board() const override;
    PlayerPtr make_smart_ai(const std::string &name, char self, char opponent) const override;
    gui::CellView cell_view(int row, int col, const char &value) const override;
};

std::unique_ptr<gui::WindowBase> create_pyramid_gui(HWND menu);
