#pragma once

#include <string>

#include "Platform.hpp"

namespace runner::draw
{
inline RECT makeRect(const int left, const int top, const int right, const int bottom)
{
    RECT rectangle { left, top, right, bottom };
    return rectangle;
}

inline void fillRect(HDC deviceContext,
                     const RECT& rectangle,
                     const COLORREF fillColor,
                     const COLORREF outlineColor,
                     const int outlineThickness = 1)
{
    const HBRUSH brush = CreateSolidBrush(fillColor);
    const HPEN pen = CreatePen(PS_SOLID, outlineThickness, outlineColor);

    const HGDIOBJ oldBrush = SelectObject(deviceContext, brush);
    const HGDIOBJ oldPen = SelectObject(deviceContext, pen);
    Rectangle(deviceContext, rectangle.left, rectangle.top, rectangle.right, rectangle.bottom);
    SelectObject(deviceContext, oldPen);
    SelectObject(deviceContext, oldBrush);

    DeleteObject(pen);
    DeleteObject(brush);
}

inline void fillRoundRect(HDC deviceContext,
                          const RECT& rectangle,
                          const int radius,
                          const COLORREF fillColor,
                          const COLORREF outlineColor,
                          const int outlineThickness = 1)
{
    const HBRUSH brush = CreateSolidBrush(fillColor);
    const HPEN pen = CreatePen(PS_SOLID, outlineThickness, outlineColor);

    const HGDIOBJ oldBrush = SelectObject(deviceContext, brush);
    const HGDIOBJ oldPen = SelectObject(deviceContext, pen);
    RoundRect(deviceContext,
              rectangle.left,
              rectangle.top,
              rectangle.right,
              rectangle.bottom,
              radius,
              radius);
    SelectObject(deviceContext, oldPen);
    SelectObject(deviceContext, oldBrush);

    DeleteObject(pen);
    DeleteObject(brush);
}

inline void fillEllipse(HDC deviceContext,
                        const RECT& rectangle,
                        const COLORREF fillColor,
                        const COLORREF outlineColor,
                        const int outlineThickness = 1)
{
    const HBRUSH brush = CreateSolidBrush(fillColor);
    const HPEN pen = CreatePen(PS_SOLID, outlineThickness, outlineColor);

    const HGDIOBJ oldBrush = SelectObject(deviceContext, brush);
    const HGDIOBJ oldPen = SelectObject(deviceContext, pen);
    Ellipse(deviceContext, rectangle.left, rectangle.top, rectangle.right, rectangle.bottom);
    SelectObject(deviceContext, oldPen);
    SelectObject(deviceContext, oldBrush);

    DeleteObject(pen);
    DeleteObject(brush);
}

inline void fillPolygon(HDC deviceContext,
                        POINT* points,
                        const int pointCount,
                        const COLORREF fillColor,
                        const COLORREF outlineColor,
                        const int outlineThickness = 1)
{
    const HBRUSH brush = CreateSolidBrush(fillColor);
    const HPEN pen = CreatePen(PS_SOLID, outlineThickness, outlineColor);

    const HGDIOBJ oldBrush = SelectObject(deviceContext, brush);
    const HGDIOBJ oldPen = SelectObject(deviceContext, pen);
    Polygon(deviceContext, points, pointCount);
    SelectObject(deviceContext, oldPen);
    SelectObject(deviceContext, oldBrush);

    DeleteObject(pen);
    DeleteObject(brush);
}

inline void line(HDC deviceContext,
                 const int x1,
                 const int y1,
                 const int x2,
                 const int y2,
                 const COLORREF color,
                 const int thickness = 1)
{
    const HPEN pen = CreatePen(PS_SOLID, thickness, color);
    const HGDIOBJ oldPen = SelectObject(deviceContext, pen);
    MoveToEx(deviceContext, x1, y1, nullptr);
    LineTo(deviceContext, x2, y2);
    SelectObject(deviceContext, oldPen);
    DeleteObject(pen);
}

inline void text(HDC deviceContext,
                 const RECT& rectangle,
                 const std::string& value,
                 HFONT font,
                 const COLORREF color,
                 const UINT format)
{
    const HGDIOBJ oldFont = SelectObject(deviceContext, font);
    const int oldMode = SetBkMode(deviceContext, TRANSPARENT);
    const COLORREF oldColor = SetTextColor(deviceContext, color);

    RECT mutableRect = rectangle;
    DrawTextA(deviceContext, value.c_str(), static_cast<int>(value.size()), &mutableRect, format);

    SetTextColor(deviceContext, oldColor);
    SetBkMode(deviceContext, oldMode);
    SelectObject(deviceContext, oldFont);
}
} // namespace runner::draw
