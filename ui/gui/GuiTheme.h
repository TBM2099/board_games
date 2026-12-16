#pragma once

// Shared colours, fonts and the Windows include settings for the whole GUI.

#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>

namespace gui
{
    namespace theme
    {
        constexpr COLORREF BG = RGB(241, 244, 249);     // window background
        constexpr COLORREF PAPER = RGB(255, 255, 255);  // cells, tiles
        constexpr COLORREF EDGE = RGB(203, 211, 226);   // thin borders
        constexpr COLORREF INK = RGB(36, 44, 62);       // main text
        constexpr COLORREF MUTED = RGB(118, 128, 148);  // secondary text
        constexpr COLORREF ACCENT = RGB(66, 115, 240);  // buttons, selection
        constexpr COLORREF DANGER = RGB(214, 69, 65);   // error messages
        constexpr COLORREF GOOD = RGB(32, 156, 92);     // winner banner
        constexpr COLORREF PICKED = RGB(255, 232, 160); // selected piece
        constexpr COLORREF WHITE = RGB(255, 255, 255);
        constexpr COLORREF BOARD_BLUE = RGB(38, 84, 176);

        constexpr COLORREF X_COLOR = RGB(226, 70, 60);
        constexpr COLORREF O_COLOR = RGB(36, 122, 200);
        constexpr COLORREF S_COLOR = RGB(32, 156, 92);
        constexpr COLORREF U_COLOR = RGB(138, 70, 176);
        constexpr COLORREF YELLOW = RGB(250, 204, 21);

        inline HFONT make_font(int pixels, bool bold)
        {
            return CreateFontA(-pixels, 0, 0, 0, bold ? FW_BOLD : FW_NORMAL, FALSE, FALSE, FALSE,
                               DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                               CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
        }

        inline HBRUSH bg_brush()
        {
            static HBRUSH brush = CreateSolidBrush(BG);
            return brush;
        }
    } // namespace theme
} // namespace gui
