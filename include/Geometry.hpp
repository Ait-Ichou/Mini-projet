#pragma once

namespace runner
{
struct Vector2
{
    float x { 0.0F };
    float y { 0.0F };
};

struct FloatRect
{
    float left { 0.0F };
    float top { 0.0F };
    float width { 0.0F };
    float height { 0.0F };

    [[nodiscard]] bool intersects(const FloatRect& other) const
    {
        return left < other.left + other.width && left + width > other.left && top < other.top + other.height &&
               top + height > other.top;
    }
};
} // namespace runner
