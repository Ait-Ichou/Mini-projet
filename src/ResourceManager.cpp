#include "ResourceManager.hpp"

#include <stdexcept>
#include <thread>
#include <vector>

#include "GameException.hpp"

namespace
{
struct Tone
{
    DWORD frequency;
    DWORD durationMs;
    DWORD pauseMs;
};

std::vector<Tone> tonesForEffect(const runner::SoundEffect effect)
{
    using runner::SoundEffect;

    switch (effect)
    {
    case SoundEffect::UiMove:
        return { { 740, 24, 0 } };
    case SoundEffect::UiSelect:
        return { { 660, 35, 5 }, { 880, 45, 0 } };
    case SoundEffect::Jump:
        return { { 420, 45, 4 }, { 560, 55, 0 } };
    case SoundEffect::Hit:
        return { { 250, 70, 2 }, { 180, 80, 0 } };
    case SoundEffect::Victory:
        return { { 520, 70, 10 }, { 660, 80, 10 }, { 860, 120, 0 } };
    case SoundEffect::Defeat:
        return { { 300, 90, 8 }, { 220, 110, 8 }, { 160, 130, 0 } };
    case SoundEffect::ToggleDisplay:
        return { { 500, 45, 4 }, { 620, 45, 0 } };
    }

    return {};
}
} // namespace

namespace runner
{
ResourceManager& ResourceManager::instance()
{
    static ResourceManager manager;
    return manager;
}

ResourceManager::~ResourceManager()
{
    for (HFONT fontHandle : m_fonts)
    {
        if (fontHandle != nullptr)
        {
            DeleteObject(fontHandle);
        }
    }
}

void ResourceManager::load()
{
    if (m_loaded)
    {
        return;
    }

    createFonts();
    m_loaded = true;
}

HFONT ResourceManager::font(const FontRole role) const
{
    return m_fonts.at(static_cast<std::size_t>(role));
}

void ResourceManager::playSound(const SoundEffect effect) const
{
    const std::vector<Tone> tones = tonesForEffect(effect);
    std::thread(
        [tones]()
        {
            for (const Tone& tone : tones)
            {
                if (tone.frequency == 0)
                {
                    Sleep(tone.durationMs);
                }
                else if (!Beep(tone.frequency, tone.durationMs))
                {
                    MessageBeep(MB_OK);
                }

                if (tone.pauseMs > 0)
                {
                    Sleep(tone.pauseMs);
                }
            }
        })
        .detach();
}

void ResourceManager::createFonts()
{
    createFont(FontRole::Title, 58, FW_HEAVY);
    createFont(FontRole::Subtitle, 24, FW_NORMAL);
    createFont(FontRole::Menu, 34, FW_BOLD);
    createFont(FontRole::Body, 24, FW_NORMAL);
    createFont(FontRole::Small, 20, FW_NORMAL);
    createFont(FontRole::Hud, 22, FW_BOLD);
    createFont(FontRole::Overlay, 44, FW_BOLD);
}

void ResourceManager::createFont(const FontRole role, const int pixelHeight, const int weight)
{
    const HFONT fontHandle =
        CreateFontA(-pixelHeight, 0, 0, 0, weight, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_OUTLINE_PRECIS,
                    CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, VARIABLE_PITCH, "Segoe UI");

    if (fontHandle == nullptr)
    {
        throw GameException("Impossible de creer les polices GDI du projet.");
    }

    m_fonts.at(static_cast<std::size_t>(role)) = fontHandle;
}
} // namespace runner
