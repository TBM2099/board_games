#include "WordGui.h"
#include "../../../games/word_xo/word_xo.h"

std::string WordGui::title() const
{
    return "Word X-O";
}

std::string WordGui::hint() const
{
    return "Pick a letter, then a cell. Whoever completes a valid 3-letter word wins.";
}

std::shared_ptr<bgf::Board<char>> WordGui::make_board() const
{
    return std::make_shared<WordBoard>();
}

std::array<char, 2> WordGui::symbols() const
{
    return {'1', '2'};
}

WordGui::PlayerPtr WordGui::make_smart_ai(const std::string &name, char self, [[maybe_unused]] char opponent) const
{
    const int difficulty = 2; // 1 = easy, 2 = medium, 3 = hard (slow)
    return std::make_shared<WordMinimaxPlayer>(name, self, difficulty);
}

std::vector<std::string> WordGui::palette() const
{
    std::vector<std::string> letters;
    for (char letter = 'A'; letter <= 'Z'; ++letter)
        letters.push_back(std::string(1, letter));
    return letters;
}

std::optional<bgf::Move<char>> WordGui::make_move(int row, int col)
{
    if (selected_palette() < 0)
    {
        set_message("Pick a letter first.");
        return std::nullopt;
    }
    return bgf::Move<char>(row, col, static_cast<char>('A' + selected_palette()));
}

std::string WordGui::player_label(const bgf::Player<char> &player) const
{
    return player.get_name();
}

std::unique_ptr<gui::WindowBase> create_word_gui(HWND menu)
{
    return gui::launch<WordGui>(menu);
}
