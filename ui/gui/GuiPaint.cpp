#include "GuiPaint.h"
#include <algorithm>

namespace gui
{
    void fill_background(HDC dc, const RECT &rc, COLORREF color)
    {
        HBRUSH brush = CreateSolidBrush(color);
        FillRect(dc, &rc, brush);
        DeleteObject(brush);
    }

    void draw_tile(HDC dc, const RECT &rc, COLORREF fill, COLORREF border, int radius)
    {
        HBRUSH brush = CreateSolidBrush(fill);
        HPEN pen = CreatePen(PS_SOLID, 1, border);
        HGDIOBJ old_brush = SelectObject(dc, brush);
        HGDIOBJ old_pen = SelectObject(dc, pen);

        RoundRect(dc, rc.left, rc.top, rc.right, rc.bottom, radius, radius);

        SelectObject(dc, old_brush);
        SelectObject(dc, old_pen);
        DeleteObject(brush);
        DeleteObject(pen);
    }

    void draw_label(HDC dc, RECT rc, const std::string &text, HFONT font, COLORREF color, UINT format)
    {
        HGDIOBJ old_font = SelectObject(dc, font);
        SetBkMode(dc, TRANSPARENT);
        SetTextColor(dc, color);
        DrawTextA(dc, text.c_str(), -1, &rc, format);
        SelectObject(dc, old_font);
    }

    void draw_disc(HDC dc, const RECT &rc, COLORREF color, int margin)
    {
        HBRUSH brush = CreateSolidBrush(color);
        HGDIOBJ old_brush = SelectObject(dc, brush);
        HGDIOBJ old_pen = SelectObject(dc, GetStockObject(NULL_PEN));

        Ellipse(dc, rc.left + margin, rc.top + margin, rc.right - margin, rc.bottom - margin);

        SelectObject(dc, old_brush);
        SelectObject(dc, old_pen);
        DeleteObject(brush);
    }

    COLORREF shade(COLORREF color, int delta)
    {
        auto clamp = [](int v)
        { return std::max(0, std::min(255, v)); };
        return RGB(clamp(GetRValue(color) + delta),
                   clamp(GetGValue(color) + delta),
                   clamp(GetBValue(color) + delta));
    }
} // namespace gui
