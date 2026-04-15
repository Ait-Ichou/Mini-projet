#include "Player.hpp"

#include <algorithm>

#include "Constants.hpp"
#include "DrawUtils.hpp"

namespace
{
constexpr COLORREF HealthyFill = RGB(74, 156, 103);
constexpr COLORREF HealthyOutline = RGB(20, 70, 52);
constexpr COLORREF InjuredFill = RGB(240, 170, 64);
constexpr COLORREF InjuredOutline = RGB(140, 65, 10);
constexpr COLORREF DeadFill = RGB(95, 95, 95);
constexpr COLORREF DeadOutline = RGB(40, 40, 40);
} // namespace

namespace runner
{
Player::Player()
{
    reset();
}

void Player::reset()
{
    m_position = { constants::PlayerStartX, constants::GroundY };
    m_velocity = {};
    m_onGround = true;
    m_crouching = false;
    m_hitPoints = 2;
    m_invincibilityTimer = 0.0F;
}

void Player::update(const float deltaTime)
{
    if (m_invincibilityTimer > 0.0F)
    {
        m_invincibilityTimer = std::max(0.0F, m_invincibilityTimer - deltaTime);
    }

    if (!m_onGround)
    {
        m_velocity.y += constants::Gravity * deltaTime;
    }

    m_position.y += m_velocity.y * deltaTime;

    if (m_position.y >= constants::GroundY)
    {
        m_position.y = constants::GroundY;
        m_velocity.y = 0.0F;
        m_onGround = true;
    }
}

void Player::draw(HDC deviceContext) const
{
    const bool blinking = isInvincible() && (static_cast<int>(m_invincibilityTimer * 12.0F) % 2 == 0);
    if (blinking)
    {
        return;
    }

    const FloatRect bounds = getBounds();
    const RECT bodyRect = draw::makeRect(static_cast<int>(bounds.left),
                                         static_cast<int>(bounds.top),
                                         static_cast<int>(bounds.left + bounds.width),
                                         static_cast<int>(bounds.top + bounds.height));

    COLORREF fillColor = HealthyFill;
    COLORREF outlineColor = HealthyOutline;
    if (!isAlive())
    {
        fillColor = DeadFill;
        outlineColor = DeadOutline;
    }
    else if (isInjured())
    {
        fillColor = InjuredFill;
        outlineColor = InjuredOutline;
    }

    draw::fillRoundRect(deviceContext, bodyRect, 20, fillColor, outlineColor, 3);

    if (!m_crouching)
    {
        const RECT headRect = draw::makeRect(bodyRect.left + 16, bodyRect.top - 24, bodyRect.right - 16, bodyRect.top + 12);
        draw::fillEllipse(deviceContext, headRect, fillColor, outlineColor, 3);
    }

    draw::line(deviceContext, bodyRect.left + 18, bodyRect.bottom - 18, bodyRect.left + 5, bodyRect.bottom + 6, outlineColor, 4);
    draw::line(deviceContext, bodyRect.right - 18, bodyRect.bottom - 18, bodyRect.right - 5, bodyRect.bottom + 6, outlineColor, 4);
}

void Player::moveHorizontally(const float direction, const float deltaTime)
{
    const float nextX = m_position.x + (direction * constants::PlayerHorizontalSpeed * deltaTime);
    m_position.x = std::clamp(nextX, constants::PlayerMinX, constants::PlayerMaxX);
}

bool Player::tryJump()
{
    if (!m_onGround)
    {
        return false;
    }

    m_velocity.y = constants::JumpVelocity;
    m_onGround = false;
    return true;
}

void Player::setCrouching(const bool crouching)
{
    m_crouching = m_onGround && crouching;
}

bool Player::takeDamage(const int amount)
{
    if (amount <= 0 || isInvincible() || !isAlive())
    {
        return false;
    }

    m_hitPoints = std::max(0, m_hitPoints - amount);
    if (m_hitPoints > 0)
    {
        m_invincibilityTimer = constants::InvincibilitySeconds;
    }

    return true;
}

bool Player::isAlive() const
{
    return m_hitPoints > 0;
}

bool Player::isInjured() const
{
    return m_hitPoints == 1;
}

bool Player::isInvincible() const
{
    return m_invincibilityTimer > 0.0F;
}

bool Player::isOnGround() const
{
    return m_onGround;
}

int Player::hitPoints() const
{
    return m_hitPoints;
}

FloatRect Player::getBounds() const
{
    return { m_position.x - (constants::PlayerWidth * 0.5F), m_position.y - currentHeight(), constants::PlayerWidth, currentHeight() };
}

Vector2 Player::getPosition() const
{
    return m_position;
}

float Player::currentHeight() const
{
    return m_crouching ? constants::PlayerCrouchHeight : constants::PlayerHeight;
}
} // namespace runner
