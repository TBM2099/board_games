#pragma once

#include "GuiTheme.h"
#include <string>

// Small GDI helpers used by every owner-drawn control.

namespace gui
{
    void fill_background(HDC dc, const RECT &rc, COLORREF color);
    void draw_tile(HDC dc, const RECT &rc, COLORREF fill, COLORREF border, int radius);
    void draw_label(HDC dc, RECT rc, const std::string &text, HFONT font, COLORREF color,
                    UINT format = DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    void draw_disc(HDC dc, const RECT &rc, COLORREF color, int margin = 7);

    // Makes a colour lighter (delta > 0) or darker (delta < 0).
    COLORREF shade(COLORREF color, int delta);
} // namespace gui
