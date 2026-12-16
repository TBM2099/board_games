#include "MemoryGui.h"
#include "../../games/memory_xo/Memory_Game.h"

std::string MemoryGui::title() const
{
    return "Memory X-O";
}

std::string MemoryGui::hint() const
{
    return "Every mark is hidden after it is placed - remember who played where!";
}

std::shared_ptr<bgf::Board<char>> MemoryGui::make_board() const
{
    return std::make_shared<MemoryXOBoard>();
}

MemoryGui::PlayerPtr MemoryGui::make_smart_ai(const std::string &name, char self, char opponent) const
{
    return std::make_shared<MemoryMinimaxPlayer>(name, self, opponent);
}

gui::CellView MemoryGui::cell_view(int row, int col, const char &value) const
{
    gui::CellView view = gui::GameWindow<char>::cell_view(row, col, value);
    if (value == '#') // a filled cell: the real symbol is hidden
    {
        view.text = "?";
        view.fg = gui::theme::MUTED;
        view.bg = RGB(228, 233, 244);
    }
    return view;
}

std::unique_ptr<gui::WindowBase> create_memory_gui(HWND menu)
{
    return gui::launch<MemoryGui>(menu);
}
