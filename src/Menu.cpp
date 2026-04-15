#include "Menu.hpp"

#include "DrawUtils.hpp"
#include "ResourceManager.hpp"

namespace runner
{
Menu::Menu()
    : m_entries { "Jouer", "A propos", "Quitter" }
{
}

void Menu::moveUp()
{
    if (m_selected == 0)
    {
        m_selected = m_entries.size() - 1;
        return;
    }

    --m_selected;
}

void Menu::moveDown()
{
    m_selected = (m_selected + 1) % m_entries.size();
}

void Menu::reset()
{
    m_selected = 0;
}

MenuAction Menu::confirmSelection() const
{
    switch (m_selected)
    {
    case 0:
        return MenuAction::Play;
    case 1:
        return MenuAction::About;
    case 2:
        return MenuAction::Quit;
    default:
        return MenuAction::None;
    }
}

void Menu::drawMain(HDC deviceContext, const ResourceManager& resources) const
{
    draw::text(deviceContext,
               draw::makeRect(0, 112, 1280, 180),
               "BUNKER RUN",
               resources.font(FontRole::Title),
               RGB(30, 52, 78),
               DT_CENTER | DT_VCENTER | DT_SINGLELINE);

    draw::text(deviceContext,
               draw::makeRect(0, 184, 1280, 220),
               "Atteindre le bunker avant la fin du chrono",
               resources.font(FontRole::Subtitle),
               RGB(55, 76, 95),
               DT_CENTER | DT_VCENTER | DT_SINGLELINE);

    draw::fillRoundRect(deviceContext, draw::makeRect(410, 260, 870, 540), 22, RGB(255, 255, 255), RGB(222, 222, 222), 2);

    for (std::size_t index = 0; index < m_entries.size(); ++index)
    {
        const bool selected = index == m_selected;
        draw::text(deviceContext,
                   draw::makeRect(440, 292 + static_cast<int>(index) * 78, 840, 344 + static_cast<int>(index) * 78),
                   m_entries[index],
                   resources.font(FontRole::Menu),
                   selected ? RGB(232, 146, 34) : RGB(38, 38, 38),
                   DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    }

    draw::text(deviceContext,
               draw::makeRect(220, 582, 1060, 620),
               "Fleches pour naviguer, Entree pour confirmer, F11 pour le plein ecran",
               resources.font(FontRole::Small),
               RGB(48, 68, 82),
               DT_CENTER | DT_VCENTER | DT_SINGLELINE);
}

void Menu::drawAbout(HDC deviceContext, const ResourceManager& resources) const
{
    draw::fillRoundRect(deviceContext, draw::makeRect(175, 110, 1105, 580), 18, RGB(255, 255, 255), RGB(218, 218, 218), 2);

    draw::text(deviceContext,
               draw::makeRect(0, 142, 1280, 192),
               "A propos",
               resources.font(FontRole::Overlay),
               RGB(32, 52, 76),
               DT_CENTER | DT_VCENTER | DT_SINGLELINE);

    const std::string aboutText =
        "Bunker Run est un mini-jeu 2D oriente objet en C++.\r\n\r\n"
        "Methodologie :\r\n"
        "- boucle de jeu temps reel\r\n"
        "- separation entre menu, logique, joueur, obstacles et ressources\r\n"
        "- obstacles proceduraux au sol et en l'air\r\n"
        "- collision, chrono et progression jusqu'au bunker\r\n"
        "- rendu 2D Win32 / GDI sans dependance externe\r\n\r\n"
        "Commandes :\r\n"
        "Droite = accelerer et avancer\r\n"
        "Gauche = ralentir\r\n"
        "Espace ou Haut = sauter\r\n"
        "Bas = se baisser\r\n"
        "F11 = plein ecran\r\n"
        "Echap = retour au menu";

    draw::text(deviceContext,
               draw::makeRect(230, 232, 1020, 500),
               aboutText,
               resources.font(FontRole::Body),
               RGB(44, 54, 60),
               DT_LEFT | DT_TOP | DT_WORDBREAK);

    draw::text(deviceContext,
               draw::makeRect(250, 528, 1030, 560),
               "Appuyez sur Entree ou Echap pour revenir",
               resources.font(FontRole::Small),
               RGB(67, 84, 98),
               DT_CENTER | DT_VCENTER | DT_SINGLELINE);
}
} // namespace runner
