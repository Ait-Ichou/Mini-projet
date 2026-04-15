#pragma once

#include <array>
#include <cstddef>

#include "Platform.hpp"

namespace runner
{
enum class FontRole : std::size_t
{
    Title = 0,
    Subtitle,
    Menu,
    Body,
    Small,
    Hud,
    Overlay,
    Count
};

enum class SoundEffect : std::size_t
{
    UiMove = 0,
    UiSelect,
    Jump,
    Hit,
    Victory,
    Defeat,
    ToggleDisplay
};

class ResourceManager
{
public:
    static ResourceManager& instance();
    ~ResourceManager();

    void load();
    HFONT font(FontRole role) const;
    void playSound(SoundEffect effect) const;

private:
    void createFonts();
    void createFont(FontRole role, int pixelHeight, int weight);

    ResourceManager() = default;

    std::array<HFONT, static_cast<std::size_t>(FontRole::Count)> m_fonts {};
    bool m_loaded { false };
};
} // namespace runner
