#include "MenuWindow.h"
#include "GameCatalog.h"
#include "../framework/GuiPaint.h"

namespace
{
    constexpr int COLUMNS = 3;
    constexpr int TILE_W = 210;
    constexpr int TILE_H = 84;
    constexpr int GAP = 12;
    constexpr int MARGIN = 20;
    constexpr int HEADER = 110;
    constexpr int ID_TITLE = 1;
    constexpr int ID_SUBTITLE = 2;
    constexpr int ID_TILE0 = 100;
} // namespace

bool MenuWindow::open()
{
    const int count = static_cast<int>(game_catalog().size());
    const int rows = (count + COLUMNS - 1) / COLUMNS;

    const int client_w = 2 * MARGIN + COLUMNS * TILE_W + (COLUMNS - 1) * GAP;
    const int client_h = HEADER + rows * TILE_H + (rows - 1) * GAP + MARGIN;

    if (!create_window("FCAI Board Games", client_w, client_h))
        return false;

    title_label_ = add_control("STATIC", "FCAI Board Games", SS_CENTER,
                               MARGIN, 18, client_w - 2 * MARGIN, 46, ID_TITLE);
    SendMessageA(title_label_, WM_SETFONT, reinterpret_cast<WPARAM>(font_title_), TRUE);

    subtitle_label_ = add_control("STATIC", "Choose a game to play", SS_CENTER,
                                  MARGIN, 66, client_w - 2 * MARGIN, 26, ID_SUBTITLE);

    for (int i = 0; i < count; ++i)
    {
        const int x = MARGIN + (i % COLUMNS) * (TILE_W + GAP);
        const int y = HEADER + (i / COLUMNS) * (TILE_H + GAP);
        add_control("BUTTON", game_catalog()[i].name.c_str(), BS_OWNERDRAW,
                    x, y, TILE_W, TILE_H, ID_TILE0 + i);
    }
    return true;
}

void MenuWindow::launch(std::size_t index)
{
    if (game_)
        return;

    game_ = game_catalog()[index].create(hwnd_);
    if (!game_)
    {
        MessageBoxA(hwnd_, "Could not open this game.", "Error", MB_OK | MB_ICONERROR);
        return;
    }

    ShowWindow(hwnd_, SW_HIDE);
    game_->show();
}

void MenuWindow::draw_game_tile(const DRAWITEMSTRUCT &dis, std::size_t index)
{
    const GameEntry &entry = game_catalog()[index];
    const RECT rc = dis.rcItem;
    const bool pressed = (dis.itemState & ODS_SELECTED) != 0;

    gui::fill_background(dis.hDC, rc, gui::theme::BG);
    gui::draw_tile(dis.hDC, rc,
                   pressed ? gui::shade(gui::theme::PAPER, -12) : gui::theme::PAPER,
                   gui::theme::EDGE, 16);

    // Accent bar on the left.
    const RECT bar = {rc.left + 12, rc.top + 16, rc.left + 16, rc.bottom - 16};
    gui::fill_background(dis.hDC, bar, gui::theme::ACCENT);

    const RECT name_rc = {rc.left + 28, rc.top + 10, rc.right - 10, rc.top + 38};
    gui::draw_label(dis.hDC, name_rc, entry.name, font_bold_, gui::theme::INK,
                    DT_LEFT | DT_VCENTER | DT_SINGLELINE);

    const RECT desc_rc = {rc.left + 28, rc.top + 40, rc.right - 10, rc.bottom - 8};
    gui::draw_label(dis.hDC, desc_rc, entry.description, font_ui_, gui::theme::MUTED,
                    DT_LEFT | DT_TOP | DT_WORDBREAK);
}

LRESULT MenuWindow::on_message(UINT msg, WPARAM wp, LPARAM lp)
{
    switch (msg)
    {
    case WM_COMMAND:
    {
        const int id = LOWORD(wp);
        const int count = static_cast<int>(game_catalog().size());
        if (HIWORD(wp) == BN_CLICKED && id >= ID_TILE0 && id < ID_TILE0 + count)
            launch(static_cast<std::size_t>(id - ID_TILE0));
        return 0;
    }

    case WM_DRAWITEM:
    {
        const auto *dis = reinterpret_cast<const DRAWITEMSTRUCT *>(lp);
        const int index = static_cast<int>(dis->CtlID) - ID_TILE0;
        if (index >= 0 && index < static_cast<int>(game_catalog().size()))
            draw_game_tile(*dis, static_cast<std::size_t>(index));
        return TRUE;
    }

    case gui::WM_GAME_CLOSED:
        game_.reset(); // the game window is already gone
        ShowWindow(hwnd_, SW_SHOW);
        SetForegroundWindow(hwnd_);
        return 0;

    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }
    return WindowBase::on_message(msg, wp, lp);
}

COLORREF MenuWindow::static_color(HWND control) const
{
    return control == subtitle_label_ ? gui::theme::MUTED : gui::theme::INK;
}
