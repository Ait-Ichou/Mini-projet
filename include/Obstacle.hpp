#pragma once

#include <random>
#include <string>

#include "Geometry.hpp"
#include "Platform.hpp"

namespace runner
{
enum class ObstacleType
{
    Mine,
    RazorWire,
    Snake,
    Bird,
    Drone,
    Explosion
};

class Obstacle
{
public:
    Obstacle(ObstacleType type, float startX);

    void update(float deltaTime, float worldSpeed);
    void draw(HDC deviceContext) const;

    FloatRect getBounds() const;
    bool isOffScreen() const;
    bool isFatal() const;
    int damage() const;
    const std::string& label() const;

    bool isHandled() const;
    void markHandled();

    static Obstacle createRandom(float startX, std::mt19937& randomEngine);

private:
    void configure();
    float currentY() const;

    ObstacleType m_type;
    std::string m_label;
    float m_x { 0.0F };
    float m_width { 0.0F };
    float m_height { 0.0F };
    float m_speedMultiplier { 1.0F };
    float m_baseY { 0.0F };
    float m_floatPhase { 0.0F };
    int m_damage { 1 };
    COLORREF m_fillColor { RGB(255, 255, 255) };
    bool m_oscillates { false };
    bool m_handled { false };
};
} // namespace runner
