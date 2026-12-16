#include "WindowBase.h"
#include "GuiPaint.h"
#include <algorithm>

namespace gui
{
    namespace
    {
        const char *const CLASS_NAME = "BGFWindow";
    }

    WindowBase::WindowBase()
        : font_ui_(theme::make_font(17, false)),
          font_bold_(theme::make_font(20, true)),
          font_title_(theme::make_font(34, true))
    {
    }

    WindowBase::~WindowBase()
    {
        if (hwnd_ && IsWindow(hwnd_))
        {
            // Detach first so the window procedure never calls a half-destroyed object.
            SetWindowLongPtrA(hwnd_, GWLP_USERDATA, 0);
            DestroyWindow(hwnd_);
        }
        DeleteObject(font_ui_);
        DeleteObject(font_bold_);
        DeleteObject(font_title_);
    }

    void WindowBase::register_class()
    {
        static bool done = false;
        if (done)
            return;

        WNDCLASSA wc = {};
        wc.lpfnWndProc = &WindowBase::wnd_proc;
        wc.hInstance = GetModuleHandleA(nullptr);
        wc.hCursor = LoadCursorA(nullptr, reinterpret_cast<LPCSTR>(IDC_ARROW));
        wc.hbrBackground = theme::bg_brush();
        wc.lpszClassName = CLASS_NAME;
        RegisterClassA(&wc);
        done = true;
    }

    bool WindowBase::create_window(const std::string &title, int client_width, int client_height)
    {
        register_class();

        const DWORD style = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX;
        RECT rc = {0, 0, client_width, client_height};
        AdjustWindowRect(&rc, style, FALSE);

        const int width = rc.right - rc.left;
        const int height = rc.bottom - rc.top;
        const int x = std::max(0, (GetSystemMetrics(SM_CXSCREEN) - width) / 2);
        const int y = std::max(0, (GetSystemMetrics(SM_CYSCREEN) - height) / 2);

        hwnd_ = CreateWindowA(CLASS_NAME, title.c_str(), style, x, y, width, height,
                              nullptr, nullptr, GetModuleHandleA(nullptr), this);
        return hwnd_ != nullptr;
    }

    void WindowBase::show(int command)
    {
        ShowWindow(hwnd_, command);
        UpdateWindow(hwnd_);
    }

    HWND WindowBase::add_control(const char *window_class, const char *text, DWORD style,
                                 int x, int y, int width, int height, int id)
    {
        HWND control = CreateWindowA(window_class, text, WS_CHILD | WS_VISIBLE | style,
                                     x, y, width, height, hwnd_,
                                     reinterpret_cast<HMENU>(static_cast<INT_PTR>(id)),
                                     GetModuleHandleA(nullptr), nullptr);
        SendMessageA(control, WM_SETFONT, reinterpret_cast<WPARAM>(font_ui_), TRUE);
        return control;
    }

    COLORREF WindowBase::static_color(HWND) const
    {
        return theme::INK;
    }

    LRESULT WindowBase::on_message(UINT msg, WPARAM wp, LPARAM lp)
    {
        switch (msg)
        {
        case WM_CLOSE:
            DestroyWindow(hwnd_);
            return 0;

        case WM_CTLCOLORSTATIC:
        {
            HDC dc = reinterpret_cast<HDC>(wp);
            SetBkMode(dc, OPAQUE); // opaque, so changing text never leaves ghosts
            SetBkColor(dc, theme::BG);
            SetTextColor(dc, static_color(reinterpret_cast<HWND>(lp)));
            return reinterpret_cast<LRESULT>(theme::bg_brush());
        }
        }
        return DefWindowProcA(hwnd_, msg, wp, lp);
    }

    void WindowBase::draw_button(const DRAWITEMSTRUCT &dis, COLORREF fill, COLORREF text, HFONT font)
    {
        const bool pressed = (dis.itemState & ODS_SELECTED) != 0;
        const COLORREF body = pressed ? shade(fill, -25) : fill;

        char label[128] = {0};
        GetWindowTextA(dis.hwndItem, label, sizeof(label));

        fill_background(dis.hDC, dis.rcItem, theme::BG);
        draw_tile(dis.hDC, dis.rcItem, body, shade(fill, -35), 12);
        draw_label(dis.hDC, dis.rcItem, label, font, text);
    }

    LRESULT CALLBACK WindowBase::wnd_proc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp)
    {
        WindowBase *self = nullptr;

        if (msg == WM_NCCREATE)
        {
            auto *create = reinterpret_cast<CREATESTRUCTA *>(lp);
            self = static_cast<WindowBase *>(create->lpCreateParams);
            SetWindowLongPtrA(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(self));
            if (self)
                self->hwnd_ = hwnd;
        }
        else
        {
            self = reinterpret_cast<WindowBase *>(GetWindowLongPtrA(hwnd, GWLP_USERDATA));
        }

        if (!self)
            return DefWindowProcA(hwnd, msg, wp, lp);

        const LRESULT result = self->on_message(msg, wp, lp);

        if (msg == WM_NCDESTROY)
        {
            self->hwnd_ = nullptr;
            SetWindowLongPtrA(hwnd, GWLP_USERDATA, 0);
        }
        return result;
    }
} // namespace gui
