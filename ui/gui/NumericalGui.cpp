#include "NumericalGui.h"
#include "../../games/numerical/numerical_game.h"

std::string NumericalGui::title() const
{
    return "Numerical X-O";
}

std::string NumericalGui::hint() const
{
    return "Player 1 uses odd numbers, Player 2 even. Pick a number, then a cell. A line that adds up to 15 wins.";
}

std::shared_ptr<bgf::Board<int>> NumericalGui::make_board() const
{
    return std::make_shared<NumericalBoard>();
}

NumericalGui::PlayerPtr NumericalGui::make_smart_ai(const std::string &name, int self, int opponent) const
{
    return std::make_shared<NumericalMinimaxPlayer>(name, self, opponent);
}

std::vector<std::string> NumericalGui::palette() const
{
    std::vector<std::string> numbers;
    for (int n = 1; n <= 9; ++n)
        numbers.push_back(std::to_string(n));
    return numbers;
}

bool NumericalGui::palette_enabled(int index, const Matrix &matrix) const
{
    const int number = index + 1;

    // A number can be used only once.
    for (const auto &row : matrix)
        for (int cell : row)
            if (cell == number)
                return false;

    // Player 1 (symbol 1) plays odd numbers, player 2 plays even numbers.
    const bool odd_turn = (current_symbol() == 1);
    return (number % 2 == 1) == odd_turn;
}

std::optional<bgf::Move<int>> NumericalGui::make_move(int row, int col)
{
    if (selected_palette() < 0)
    {
        set_message("Pick a number first.");
        return std::nullopt;
    }
    return bgf::Move<int>(row, col, selected_palette() + 1);
}

std::string NumericalGui::player_label(const bgf::Player<int> &player) const
{
    return player.get_name() + (player.get_symbol() == 1 ? " (odd numbers)" : " (even numbers)");
}

std::unique_ptr<gui::WindowBase> create_numerical_gui(HWND menu)
{
    return gui::launch<NumericalGui>(menu);
}
