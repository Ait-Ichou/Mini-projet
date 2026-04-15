#pragma once

#include "Geometry.hpp"
#include "Platform.hpp"

namespace runner
{
class Player
{
public:
    Player();

    void reset();
    void update(float deltaTime);
    void draw(HDC deviceContext) const;

    void moveHorizontally(float direction, float deltaTime);
    bool tryJump();
    void setCrouching(bool crouching);

    bool takeDamage(int amount);
    bool isAlive() const;
    bool isInjured() const;
    bool isInvincible() const;
    bool isOnGround() const;
    int hitPoints() const;

    FloatRect getBounds() const;
    Vector2 getPosition() const;

private:
    float currentHeight() const;

    Vector2 m_position {};
    Vector2 m_velocity {};
    bool m_onGround { true };
    bool m_crouching { false };
    int m_hitPoints { 2 };
    float m_invincibilityTimer { 0.0F };
};
} // namespace runner
