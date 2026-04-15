#include "Obstacle.hpp"

#include <array>
#include <cmath>

#include "Constants.hpp"
#include "DrawUtils.hpp"

namespace
{
struct ObstacleSpec
{
    float width;
    float height;
    float baseY;
    int damage;
    float speedMultiplier;
    COLORREF color;
    const char* label;
    bool oscillates;
};

ObstacleSpec obstacleSpec(const runner::ObstacleType type)
{
    using runner::ObstacleType;
    using runner::constants::GroundY;

    switch (type)
    {
    case ObstacleType::Mine:
        return { 44.0F, 34.0F, GroundY, 2, 1.0F, RGB(148, 61, 53), "une mine", false };
    case ObstacleType::RazorWire:
        return { 88.0F, 42.0F, GroundY, 1, 1.0F, RGB(120, 120, 125), "des barbeles", false };
    case ObstacleType::Snake:
        return { 70.0F, 26.0F, GroundY, 1, 1.12F, RGB(63, 117, 54), "un serpent", false };
    case ObstacleType::Bird:
        return { 78.0F, 30.0F, GroundY - 106.0F, 1, 1.16F, RGB(71, 87, 131), "un oiseau", true };
    case ObstacleType::Drone:
        return { 96.0F, 34.0F, GroundY - 118.0F, 2, 1.22F, RGB(57, 68, 84), "un drone", true };
    case ObstacleType::Explosion:
        return { 58.0F, 62.0F, GroundY, 2, 1.08F, RGB(224, 106, 30), "une explosion", false };
    }

    return { 48.0F, 48.0F, GroundY, 1, 1.0F, RGB(255, 255, 255), "un obstacle", false };
}
} // namespace

namespace runner
{
Obstacle::Obstacle(const ObstacleType type, const float startX)
    : m_type(type),
      m_x(startX)
{
    configure();
}

void Obstacle::update(const float deltaTime, const float worldSpeed)
{
    const float horizontalSpeed = worldSpeed * m_speedMultiplier;
    m_x -= horizontalSpeed * deltaTime;
    m_floatPhase += deltaTime * 4.0F;
}

void Obstacle::draw(HDC deviceContext) const
{
    const FloatRect bounds = getBounds();
    const RECT rectangle = draw::makeRect(static_cast<int>(bounds.left),
                                          static_cast<int>(bounds.top),
                                          static_cast<int>(bounds.left + bounds.width),
                                          static_cast<int>(bounds.top + bounds.height));

    switch (m_type)
    {
    case ObstacleType::Mine:
        draw::fillEllipse(deviceContext, rectangle, m_fillColor, RGB(50, 25, 25), 3);
        draw::line(deviceContext, rectangle.left + 8, rectangle.top + 2, rectangle.left + 2, rectangle.top - 6, RGB(50, 25, 25), 2);
        draw::line(deviceContext, rectangle.right - 8, rectangle.top + 2, rectangle.right - 2, rectangle.top - 6, RGB(50, 25, 25), 2);
        break;

    case ObstacleType::RazorWire:
        draw::fillRoundRect(deviceContext, rectangle, 8, RGB(210, 210, 212), RGB(105, 105, 110), 2);
        for (int offset = rectangle.left; offset < rectangle.right; offset += 18)
        {
            draw::line(deviceContext, offset, rectangle.bottom - 8, offset + 12, rectangle.top + 6, RGB(95, 95, 100), 2);
        }
        break;

    case ObstacleType::Snake:
        draw::fillRoundRect(deviceContext, rectangle, 16, m_fillColor, RGB(35, 72, 28), 2);
        draw::fillEllipse(deviceContext,
                          draw::makeRect(rectangle.right - 18, rectangle.top + 4, rectangle.right - 2, rectangle.top + 18),
                          RGB(235, 235, 210),
                          RGB(35, 72, 28),
                          1);
        break;

    case ObstacleType::Bird:
        draw::fillEllipse(deviceContext, rectangle, m_fillColor, RGB(43, 55, 86), 2);
        draw::line(deviceContext, rectangle.left + 8, rectangle.top + 18, rectangle.left + 30, rectangle.top + 6, RGB(43, 55, 86), 3);
        draw::line(deviceContext, rectangle.right - 8, rectangle.top + 18, rectangle.right - 30, rectangle.top + 6, RGB(43, 55, 86), 3);
        break;

    case ObstacleType::Drone:
        draw::fillRoundRect(deviceContext, rectangle, 10, m_fillColor, RGB(34, 43, 56), 3);
        draw::line(deviceContext, rectangle.left - 12, rectangle.top + 8, rectangle.left + 8, rectangle.top + 8, RGB(34, 43, 56), 3);
        draw::line(deviceContext, rectangle.right - 8, rectangle.top + 8, rectangle.right + 12, rectangle.top + 8, RGB(34, 43, 56), 3);
        draw::line(deviceContext, rectangle.left - 12, rectangle.top + 8, rectangle.left - 6, rectangle.top - 8, RGB(34, 43, 56), 2);
        draw::line(deviceContext, rectangle.right + 12, rectangle.top + 8, rectangle.right + 6, rectangle.top - 8, RGB(34, 43, 56), 2);
        break;

    case ObstacleType::Explosion:
    {
        POINT points[8] {
            { rectangle.left + 12, rectangle.top + 22 },
            { rectangle.left + 26, rectangle.top + 4 },
            { rectangle.left + 30, rectangle.top + 24 },
            { rectangle.right - 6, rectangle.top + 10 },
            { rectangle.right - 20, rectangle.top + 34 },
            { rectangle.right - 4, rectangle.bottom - 4 },
            { rectangle.left + 22, rectangle.bottom - 16 },
            { rectangle.left + 6, rectangle.bottom - 4 }
        };
        draw::fillPolygon(deviceContext, points, 8, m_fillColor, RGB(120, 48, 0), 3);
        break;
    }
    }
}

FloatRect Obstacle::getBounds() const
{
    const float y = currentY();
    return { m_x - (m_width * 0.5F), y - m_height, m_width, m_height };
}

bool Obstacle::isOffScreen() const
{
    const FloatRect bounds = getBounds();
    return (bounds.left + bounds.width) < -20.0F;
}

bool Obstacle::isFatal() const
{
    return m_damage >= 2;
}

int Obstacle::damage() const
{
    return m_damage;
}

const std::string& Obstacle::label() const
{
    return m_label;
}

bool Obstacle::isHandled() const
{
    return m_handled;
}

void Obstacle::markHandled()
{
    m_handled = true;
}

Obstacle Obstacle::createRandom(float startX, std::mt19937& randomEngine)
{
    static constexpr std::array<ObstacleType, 6> obstacleTypes {
        ObstacleType::Mine,
        ObstacleType::RazorWire,
        ObstacleType::Snake,
        ObstacleType::Bird,
        ObstacleType::Drone,
        ObstacleType::Explosion
    };

    static std::discrete_distribution<int> typeDistribution { 14, 18, 17, 18, 14, 12 };
    return Obstacle(obstacleTypes.at(static_cast<std::size_t>(typeDistribution(randomEngine))), startX);
}

void Obstacle::configure()
{
    const ObstacleSpec spec = obstacleSpec(m_type);
    m_width = spec.width;
    m_height = spec.height;
    m_baseY = spec.baseY;
    m_damage = spec.damage;
    m_speedMultiplier = spec.speedMultiplier;
    m_fillColor = spec.color;
    m_label = spec.label;
    m_oscillates = spec.oscillates;
}

float Obstacle::currentY() const
{
    if (!m_oscillates)
    {
        return m_baseY;
    }

    return m_baseY + (std::sin(m_floatPhase) * 10.0F);
}
} // namespace runner
