#pragma once

#include "../framework/WindowBase.h"
#include <cstddef>
#include <memory>

// Main window: a grid of game tiles. Opening a game hides the menu;
// closing the game brings it back.
class MenuWindow : public gui::WindowBase
{
public:
    bool open();

protected:
    LRESULT on_message(UINT msg, WPARAM wp, LPARAM lp) override;
    COLORREF static_color(HWND control) const override;

private:
    void launch(std::size_t index);
    void draw_game_tile(const DRAWITEMSTRUCT &dis, std::size_t index);

    std::unique_ptr<gui::WindowBase> game_; // the game currently open (if any)
    HWND title_label_ = nullptr;
    HWND subtitle_label_ = nullptr;
};
