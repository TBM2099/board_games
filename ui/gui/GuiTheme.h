#pragma once

// Shared colours, fonts and the Windows include settings for the whole GUI.
// Dark theme.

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
        constexpr COLORREF BG = RGB(24, 27, 34);        // window background
        constexpr COLORREF PAPER = RGB(38, 43, 54);     // cells, tiles, input boxes
        constexpr COLORREF EDGE = RGB(66, 74, 92);      // thin borders
        constexpr COLORREF INK = RGB(231, 235, 243);    // main text
        constexpr COLORREF MUTED = RGB(140, 150, 168);  // secondary text
        constexpr COLORREF ACCENT = RGB(80, 130, 245);  // buttons, selection
        constexpr COLORREF DANGER = RGB(255, 107, 107); // error messages
        constexpr COLORREF GOOD = RGB(74, 205, 128);    // winner banner
        constexpr COLORREF PICKED = RGB(96, 82, 34);    // selected piece
        constexpr COLORREF WHITE = RGB(255, 255, 255);
        constexpr COLORREF BOARD_BLUE = RGB(30, 66, 146);

        constexpr COLORREF X_COLOR = RGB(255, 99, 90);
        constexpr COLORREF O_COLOR = RGB(86, 170, 255);
        constexpr COLORREF S_COLOR = RGB(74, 205, 128);
        constexpr COLORREF U_COLOR = RGB(190, 120, 235);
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

        // Background of text boxes and drop-down lists.
        inline HBRUSH paper_brush()
        {
            static HBRUSH brush = CreateSolidBrush(PAPER);
            return brush;
        }
    } // namespace theme
} // namespace gui
