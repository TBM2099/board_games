#pragma once

#include "GuiTheme.h"
#include <string>

namespace gui
{
    // Posted to the menu window when a game window is closed.
    constexpr UINT WM_GAME_CLOSED = WM_APP + 10;

    // Thin wrapper around a Win32 window: class registration, the window
    // procedure and a few helpers. Subclasses just override on_message().
    class WindowBase
    {
    public:
        WindowBase();
        virtual ~WindowBase();
        WindowBase(const WindowBase &) = delete;
        WindowBase &operator=(const WindowBase &) = delete;

        HWND hwnd() const { return hwnd_; }
        void show(int command = SW_SHOWNORMAL);

    protected:
        // Creates a fixed-size window centred on the screen.
        bool create_window(const std::string &title, int client_width, int client_height);

        // Creates a child control that already uses the UI font.
        HWND add_control(const char *window_class, const char *text, DWORD style,
                         int x, int y, int width, int height, int id);

        virtual LRESULT on_message(UINT msg, WPARAM wp, LPARAM lp);

        // Text colour for STATIC labels (the background is always theme::BG).
        virtual COLORREF static_color(HWND control) const;

        // Draws a flat rounded button (for BS_OWNERDRAW buttons).
        static void draw_button(const DRAWITEMSTRUCT &dis, COLORREF fill, COLORREF text, HFONT font);

        HWND hwnd_ = nullptr;
        HFONT font_ui_;
        HFONT font_bold_;
        HFONT font_title_;

    private:
        static void register_class();
        static LRESULT CALLBACK wnd_proc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp);
    };
} // namespace gui
