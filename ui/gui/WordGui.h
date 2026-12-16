#pragma once

#include "../framework/GameWindow.h"

// Players are '1' and '2'; the letter being placed is chosen from the palette.
class WordGui : public gui::GameWindow<char>
{
public:
    using gui::GameWindow<char>::GameWindow;

protected:
    std::string title() const override;
    std::string hint() const override;
    std::shared_ptr<bgf::Board<char>> make_board() const override;
    std::array<char, 2> symbols() const override;
    PlayerPtr make_smart_ai(const std::string &name, char self, char opponent) const override;

    std::vector<std::string> palette() const override;
    std::optional<bgf::Move<char>> make_move(int row, int col) override;
    std::string player_label(const bgf::Player<char> &player) const override;
};

std::unique_ptr<gui::WindowBase> create_word_gui(HWND menu);
