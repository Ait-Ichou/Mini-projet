#pragma once

#include <string>
#include <vector>

#include "Platform.hpp"

namespace runner
{
class ResourceManager;

enum class MenuAction
{
    None,
    Play,
    About,
    Quit
};

class Menu
{
public:
    Menu();

    void moveUp();
    void moveDown();
    void reset();

    MenuAction confirmSelection() const;
    void drawMain(HDC deviceContext, const ResourceManager& resources) const;
    void drawAbout(HDC deviceContext, const ResourceManager& resources) const;

private:
    std::vector<std::string> m_entries;
    std::size_t m_selected { 0 };
};
} // namespace runner
