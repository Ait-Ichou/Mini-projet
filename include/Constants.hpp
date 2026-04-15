#pragma once

namespace runner::constants
{
inline constexpr unsigned int WindowWidth = 1280;
inline constexpr unsigned int WindowHeight = 720;

inline constexpr float GroundY = 590.0F;
inline constexpr float PlayerStartX = 150.0F;
inline constexpr float PlayerMinX = 100.0F;
inline constexpr float PlayerMaxX = 340.0F;

inline constexpr float PlayerWidth = 72.0F;
inline constexpr float PlayerHeight = 122.0F;
inline constexpr float PlayerCrouchHeight = 76.0F;
inline constexpr float PlayerHorizontalSpeed = 320.0F;

inline constexpr float Gravity = 1850.0F;
inline constexpr float JumpVelocity = -800.0F;

inline constexpr float CountdownSeconds = 50.0F;
inline constexpr float TargetDistance = 14000.0F;
inline constexpr float InjuryTimePenalty = 6.0F;
inline constexpr float InvincibilitySeconds = 1.15F;

inline constexpr float BaseWorldSpeed = 280.0F;
inline constexpr float MinWorldSpeed = 190.0F;
inline constexpr float MaxWorldSpeed = 430.0F;
inline constexpr float WorldSpeedChange = 220.0F;

inline constexpr float SpawnDelayMin = 0.85F;
inline constexpr float SpawnDelayMax = 1.55F;
inline constexpr float ProgressBarWidth = 420.0F;
inline constexpr float ProgressBarHeight = 22.0F;
} // namespace runner::constants
