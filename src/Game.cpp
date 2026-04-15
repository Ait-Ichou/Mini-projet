#include "Game.hpp"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <iomanip>
#include <sstream>

#include "Constants.hpp"
#include "DrawUtils.hpp"
#include "GameException.hpp"
#include "resource.h"

namespace
{
constexpr char WindowClassName[] = "BunkerRunWindowClass";

std::string formatSeconds(const float seconds)
{
    std::ostringstream stream;
    stream << std::fixed << std::setprecision(1) << std::max(0.0F, seconds) << " s";
    return stream.str();
}

std::string playerStateLabel(const int hitPoints)
{
    if (hitPoints >= 2)
    {
        return "vivant";
    }
    if (hitPoints == 1)
    {
        return "blesse";
    }
    return "mort";
}

COLORREF playerStateColor(const int hitPoints)
{
    if (hitPoints >= 2)
    {
        return RGB(56, 122, 70);
    }
    if (hitPoints == 1)
    {
        return RGB(219, 130, 34);
    }
    return RGB(125, 45, 45);
}
} // namespace

namespace runner
{
Game::Game()
    : m_instance(GetModuleHandleA(nullptr)),
      m_resources(ResourceManager::instance()),
      m_randomEngine(std::random_device {}())
{
    registerWindowClass();
    createWindow();
    createBackBuffer();
    m_resources.load();
    m_menu.reset();
    m_nextSpawnAt = nextSpawnDelay();
}

Game::~Game()
{
    destroyBackBuffer();

    if (m_windowHandle != nullptr && IsWindow(m_windowHandle))
    {
        DestroyWindow(m_windowHandle);
    }

    if (m_instance != nullptr)
    {
        UnregisterClassA(WindowClassName, m_instance);
    }
}

int Game::run()
{
    MSG message {};
    auto previousTick = std::chrono::steady_clock::now();

    while (m_running)
    {
        while (PeekMessageA(&message, nullptr, 0, 0, PM_REMOVE))
        {
            if (message.message == WM_QUIT)
            {
                m_running = false;
                break;
            }

            TranslateMessage(&message);
            DispatchMessageA(&message);
        }

        const auto currentTick = std::chrono::steady_clock::now();
        const float deltaTime =
            std::min(std::chrono::duration<float>(currentTick - previousTick).count(), 0.05F);
        previousTick = currentTick;

        if (!m_running)
        {
            break;
        }

        if (!IsIconic(m_windowHandle))
        {
            update(deltaTime);
            render();
        }

        Sleep(1);
    }

    return static_cast<int>(message.wParam);
}

LRESULT CALLBACK Game::windowProc(HWND windowHandle, UINT message, WPARAM wordParam, LPARAM longParam)
{
    if (message == WM_NCCREATE)
    {
        const CREATESTRUCTA* createStruct = reinterpret_cast<CREATESTRUCTA*>(longParam);
        auto* game = static_cast<Game*>(createStruct->lpCreateParams);
        SetWindowLongPtrA(windowHandle, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(game));
        return TRUE;
    }

    auto* game = reinterpret_cast<Game*>(GetWindowLongPtrA(windowHandle, GWLP_USERDATA));
    if (game != nullptr)
    {
        return game->handleWindowMessage(message, wordParam, longParam);
    }

    return DefWindowProcA(windowHandle, message, wordParam, longParam);
}

LRESULT Game::handleWindowMessage(UINT message, WPARAM wordParam, LPARAM longParam)
{
    switch (message)
    {
    case WM_CLOSE:
        DestroyWindow(m_windowHandle);
        return 0;

    case WM_DESTROY:
        m_running = false;
        m_windowHandle = nullptr;
        PostQuitMessage(0);
        return 0;

    case WM_ERASEBKGND:
        return 1;

    case WM_PAINT:
    {
        PAINTSTRUCT paintStruct {};
        BeginPaint(m_windowHandle, &paintStruct);
        EndPaint(m_windowHandle, &paintStruct);
        return 0;
    }

    case WM_KEYDOWN:
    {
        const bool repeated = (longParam & 0x40000000) != 0;
        if (!repeated || wordParam == VK_ESCAPE || wordParam == VK_F11)
        {
            handleKeyPress(static_cast<int>(wordParam));
        }
        return 0;
    }

    default:
        return DefWindowProcA(m_windowHandle, message, wordParam, longParam);
    }
}

void Game::registerWindowClass()
{
    WNDCLASSEXA windowClass {};
    windowClass.cbSize = sizeof(windowClass);
    windowClass.lpfnWndProc = &Game::windowProc;
    windowClass.hInstance = m_instance;
    windowClass.lpszClassName = WindowClassName;
    windowClass.hCursor = LoadCursor(nullptr, IDC_ARROW);
    windowClass.hIcon = LoadIcon(m_instance, MAKEINTRESOURCEA(IDI_BUNKERRUN_ICON));
    windowClass.hIconSm = LoadIcon(m_instance, MAKEINTRESOURCEA(IDI_BUNKERRUN_ICON));

    if (windowClass.hIcon == nullptr)
    {
        windowClass.hIcon = LoadIcon(nullptr, IDI_APPLICATION);
        windowClass.hIconSm = LoadIcon(nullptr, IDI_APPLICATION);
    }

    if (RegisterClassExA(&windowClass) == 0)
    {
        throw GameException("Impossible d'enregistrer la fenetre Win32 du jeu.");
    }
}

void Game::createWindow()
{
    m_windowedStyle = WS_OVERLAPPEDWINDOW & ~(WS_THICKFRAME | WS_MAXIMIZEBOX);
    m_windowedExStyle = WS_EX_APPWINDOW;

    RECT desiredClientArea { 0, 0, static_cast<LONG>(constants::WindowWidth), static_cast<LONG>(constants::WindowHeight) };
    AdjustWindowRectEx(&desiredClientArea, m_windowedStyle, FALSE, m_windowedExStyle);

    const int windowWidth = desiredClientArea.right - desiredClientArea.left;
    const int windowHeight = desiredClientArea.bottom - desiredClientArea.top;

    m_windowHandle = CreateWindowExA(m_windowedExStyle,
                                     WindowClassName,
                                     "Bunker Run",
                                     m_windowedStyle,
                                     m_windowedBounds.left,
                                     m_windowedBounds.top,
                                     windowWidth,
                                     windowHeight,
                                     nullptr,
                                     nullptr,
                                     m_instance,
                                     this);

    if (m_windowHandle == nullptr)
    {
        throw GameException("Impossible de creer la fenetre principale du jeu.");
    }

    ShowWindow(m_windowHandle, SW_SHOWDEFAULT);
    UpdateWindow(m_windowHandle);
}

void Game::createBackBuffer()
{
    const HDC screenContext = GetDC(nullptr);
    m_backBufferContext = CreateCompatibleDC(screenContext);
    m_backBufferBitmap =
        CreateCompatibleBitmap(screenContext, static_cast<int>(constants::WindowWidth), static_cast<int>(constants::WindowHeight));
    ReleaseDC(nullptr, screenContext);

    if (m_backBufferContext == nullptr || m_backBufferBitmap == nullptr)
    {
        throw GameException("Impossible de creer le back buffer GDI du jeu.");
    }

    m_oldBackBufferBitmap = SelectObject(m_backBufferContext, m_backBufferBitmap);
}

void Game::destroyBackBuffer()
{
    if (m_backBufferContext != nullptr && m_oldBackBufferBitmap != nullptr)
    {
        SelectObject(m_backBufferContext, m_oldBackBufferBitmap);
        m_oldBackBufferBitmap = nullptr;
    }

    if (m_backBufferBitmap != nullptr)
    {
        DeleteObject(m_backBufferBitmap);
        m_backBufferBitmap = nullptr;
    }

    if (m_backBufferContext != nullptr)
    {
        DeleteDC(m_backBufferContext);
        m_backBufferContext = nullptr;
    }
}

void Game::toggleFullscreen()
{
    if (!m_fullscreen)
    {
        GetWindowRect(m_windowHandle, &m_windowedBounds);
        m_windowedStyle = static_cast<DWORD>(GetWindowLongPtrA(m_windowHandle, GWL_STYLE));
        m_windowedExStyle = static_cast<DWORD>(GetWindowLongPtrA(m_windowHandle, GWL_EXSTYLE));

        MONITORINFO monitorInfo {};
        monitorInfo.cbSize = sizeof(monitorInfo);
        GetMonitorInfoA(MonitorFromWindow(m_windowHandle, MONITOR_DEFAULTTONEAREST), &monitorInfo);

        SetWindowLongPtrA(m_windowHandle, GWL_STYLE, WS_POPUP | WS_VISIBLE);
        SetWindowLongPtrA(m_windowHandle, GWL_EXSTYLE, WS_EX_APPWINDOW);
        SetWindowPos(m_windowHandle,
                     HWND_TOP,
                     monitorInfo.rcMonitor.left,
                     monitorInfo.rcMonitor.top,
                     monitorInfo.rcMonitor.right - monitorInfo.rcMonitor.left,
                     monitorInfo.rcMonitor.bottom - monitorInfo.rcMonitor.top,
                     SWP_FRAMECHANGED);
        m_fullscreen = true;
    }
    else
    {
        SetWindowLongPtrA(m_windowHandle, GWL_STYLE, m_windowedStyle);
        SetWindowLongPtrA(m_windowHandle, GWL_EXSTYLE, m_windowedExStyle);
        SetWindowPos(m_windowHandle,
                     nullptr,
                     m_windowedBounds.left,
                     m_windowedBounds.top,
                     m_windowedBounds.right - m_windowedBounds.left,
                     m_windowedBounds.bottom - m_windowedBounds.top,
                     SWP_NOZORDER | SWP_NOOWNERZORDER | SWP_FRAMECHANGED);
        m_fullscreen = false;
    }

    ShowWindow(m_windowHandle, SW_SHOW);
    UpdateWindow(m_windowHandle);

    m_statusMessage = m_fullscreen ? "Plein ecran active. Appuyez sur F11 pour revenir en fenetre."
                                   : "Mode fenetre active. Appuyez sur F11 pour passer en plein ecran.";
    m_statusTimer = 1.8F;
    playSound(SoundEffect::ToggleDisplay);
}

void Game::playSound(const SoundEffect effect)
{
    m_resources.playSound(effect);
}

void Game::handleKeyPress(const int virtualKey)
{
    if (virtualKey == VK_F11)
    {
        toggleFullscreen();
        return;
    }

    switch (m_scene)
    {
    case Scene::MainMenu:
        if (virtualKey == VK_UP)
        {
            m_menu.moveUp();
            playSound(SoundEffect::UiMove);
        }
        else if (virtualKey == VK_DOWN)
        {
            m_menu.moveDown();
            playSound(SoundEffect::UiMove);
        }
        else if (virtualKey == VK_RETURN)
        {
            playSound(SoundEffect::UiSelect);
            switch (m_menu.confirmSelection())
            {
            case MenuAction::Play:
                startGame();
                break;
            case MenuAction::About:
                m_scene = Scene::About;
                break;
            case MenuAction::Quit:
                DestroyWindow(m_windowHandle);
                break;
            case MenuAction::None:
                break;
            }
        }
        break;

    case Scene::About:
        if (virtualKey == VK_ESCAPE || virtualKey == VK_RETURN)
        {
            m_scene = Scene::MainMenu;
            playSound(SoundEffect::UiSelect);
        }
        break;

    case Scene::Playing:
        if (virtualKey == VK_ESCAPE)
        {
            m_scene = Scene::MainMenu;
            playSound(SoundEffect::UiSelect);
        }
        else if ((virtualKey == VK_SPACE || virtualKey == VK_UP) && m_player.tryJump())
        {
            playSound(SoundEffect::Jump);
        }
        break;

    case Scene::Victory:
    case Scene::Defeat:
        if (virtualKey == VK_ESCAPE || virtualKey == VK_RETURN)
        {
            m_scene = Scene::MainMenu;
            m_menu.reset();
            playSound(SoundEffect::UiSelect);
        }
        break;
    }
}

void Game::update(const float deltaTime)
{
    if (m_statusTimer > 0.0F)
    {
        m_statusTimer = std::max(0.0F, m_statusTimer - deltaTime);
    }

    if (m_scene == Scene::Playing)
    {
        updatePlaying(deltaTime);
    }
}

void Game::updatePlaying(const float deltaTime)
{
    const bool rightPressed = (GetAsyncKeyState(VK_RIGHT) & 0x8000) != 0;
    const bool leftPressed = (GetAsyncKeyState(VK_LEFT) & 0x8000) != 0;
    const bool downPressed = (GetAsyncKeyState(VK_DOWN) & 0x8000) != 0;

    float horizontalDirection = 0.0F;
    if (rightPressed)
    {
        horizontalDirection += 1.0F;
        m_worldSpeed += constants::WorldSpeedChange * deltaTime;
    }
    if (leftPressed)
    {
        horizontalDirection -= 1.0F;
        m_worldSpeed -= constants::WorldSpeedChange * deltaTime;
    }

    if (!leftPressed && !rightPressed)
    {
        const float drift = constants::WorldSpeedChange * 0.6F * deltaTime;
        if (m_worldSpeed < constants::BaseWorldSpeed)
        {
            m_worldSpeed = std::min(constants::BaseWorldSpeed, m_worldSpeed + drift);
        }
        else
        {
            m_worldSpeed = std::max(constants::BaseWorldSpeed, m_worldSpeed - drift);
        }
    }

    m_worldSpeed = std::clamp(m_worldSpeed, constants::MinWorldSpeed, constants::MaxWorldSpeed);

    m_player.moveHorizontally(horizontalDirection, deltaTime);
    m_player.setCrouching(downPressed);
    m_player.update(deltaTime);

    m_countdown = std::max(0.0F, m_countdown - deltaTime);
    m_distanceCovered = std::min(constants::TargetDistance, m_distanceCovered + (m_worldSpeed * deltaTime));

    m_spawnTimer += deltaTime;
    if (m_spawnTimer >= m_nextSpawnAt)
    {
        spawnObstacle();
        m_spawnTimer = 0.0F;
        m_nextSpawnAt = nextSpawnDelay();
    }

    for (auto& obstacle : m_obstacles)
    {
        obstacle.update(deltaTime, m_worldSpeed);
    }

    handleCollisions();

    m_obstacles.erase(std::remove_if(m_obstacles.begin(),
                                     m_obstacles.end(),
                                     [](const Obstacle& obstacle)
                                     { return obstacle.isOffScreen() || obstacle.isHandled(); }),
                      m_obstacles.end());

    if (m_countdown <= 0.0F)
    {
        m_endSubtitle = "Le temps est ecoule avant l'arrivee au bunker.";
        m_scene = Scene::Defeat;
        playSound(SoundEffect::Defeat);
    }
    else if (!m_player.isAlive())
    {
        m_scene = Scene::Defeat;
        playSound(SoundEffect::Defeat);
    }
    else if (m_distanceCovered >= constants::TargetDistance)
    {
        m_endSubtitle = "Mission reussie : le joueur a atteint le bunker.";
        m_scene = Scene::Victory;
        playSound(SoundEffect::Victory);
    }
}

void Game::render()
{
    if (m_windowHandle == nullptr || m_backBufferContext == nullptr)
    {
        return;
    }

    drawBackground(m_backBufferContext);

    switch (m_scene)
    {
    case Scene::MainMenu:
        m_menu.drawMain(m_backBufferContext, m_resources);
        break;

    case Scene::About:
        m_menu.drawAbout(m_backBufferContext, m_resources);
        break;

    case Scene::Playing:
        drawBunker(m_backBufferContext, m_distanceCovered / constants::TargetDistance);
        for (const auto& obstacle : m_obstacles)
        {
            obstacle.draw(m_backBufferContext);
        }
        m_player.draw(m_backBufferContext);
        drawHud(m_backBufferContext);
        break;

    case Scene::Victory:
        drawOverlay(m_backBufferContext, "Victoire", m_endSubtitle);
        break;

    case Scene::Defeat:
        drawOverlay(m_backBufferContext, "Partie perdue", m_endSubtitle);
        break;
    }

    const HDC windowContext = GetDC(m_windowHandle);
    RECT clientArea {};
    GetClientRect(m_windowHandle, &clientArea);
    SetStretchBltMode(windowContext, HALFTONE);
    StretchBlt(windowContext,
               0,
               0,
               clientArea.right,
               clientArea.bottom,
               m_backBufferContext,
               0,
               0,
               static_cast<int>(constants::WindowWidth),
               static_cast<int>(constants::WindowHeight),
               SRCCOPY);
    ReleaseDC(m_windowHandle, windowContext);
}

void Game::startGame()
{
    m_player.reset();
    m_obstacles.clear();
    m_scene = Scene::Playing;
    m_countdown = constants::CountdownSeconds;
    m_distanceCovered = 0.0F;
    m_worldSpeed = constants::BaseWorldSpeed;
    m_spawnTimer = 0.0F;
    m_nextSpawnAt = nextSpawnDelay();
    m_statusTimer = 4.0F;
    m_statusMessage = "Courez jusqu'au bunker. F11 pour le plein ecran. Premier choc = blessure, second choc = mort.";
    m_endSubtitle.clear();
}

void Game::spawnObstacle()
{
    const float startX = static_cast<float>(constants::WindowWidth) + 110.0F;
    m_obstacles.push_back(Obstacle::createRandom(startX, m_randomEngine));
}

void Game::handleCollisions()
{
    for (auto& obstacle : m_obstacles)
    {
        if (obstacle.isHandled())
        {
            continue;
        }

        if (!obstacle.getBounds().intersects(m_player.getBounds()))
        {
            continue;
        }

        obstacle.markHandled();

        if (!m_player.takeDamage(obstacle.damage()))
        {
            continue;
        }

        if (m_player.isAlive())
        {
            m_countdown = std::max(0.0F, m_countdown - constants::InjuryTimePenalty);
            m_statusMessage = "Collision avec " + obstacle.label() + " : joueur blesse, temps penalise.";
            m_statusTimer = 2.5F;
            playSound(SoundEffect::Hit);
        }
        else
        {
            m_endSubtitle = "Le joueur a ete neutralise apres une collision avec " + obstacle.label() + ".";
            playSound(SoundEffect::Hit);
        }

        break;
    }
}

void Game::drawBackground(HDC deviceContext)
{
    draw::fillRect(deviceContext,
                   draw::makeRect(0, 0, static_cast<int>(constants::WindowWidth), static_cast<int>(constants::WindowHeight)),
                   RGB(181, 220, 245),
                   RGB(181, 220, 245),
                   1);

    draw::fillEllipse(deviceContext, draw::makeRect(1025, 70, 1125, 170), RGB(255, 219, 117), RGB(230, 190, 80), 2);

    for (int index = 0; index < 3; ++index)
    {
        const int left = -140 + (index * 420);
        const int top = 320 + ((index % 2) * 20);
        draw::fillEllipse(deviceContext,
                          draw::makeRect(left, top, left + 430, top + 180),
                          index % 2 == 0 ? RGB(136, 178, 121) : RGB(120, 164, 111),
                          RGB(112, 150, 103),
                          1);
    }

    draw::fillRect(deviceContext,
                   draw::makeRect(0, static_cast<int>(constants::GroundY), static_cast<int>(constants::WindowWidth), static_cast<int>(constants::WindowHeight)),
                   RGB(168, 144, 96),
                   RGB(168, 144, 96),
                   1);
    draw::fillRect(deviceContext,
                   draw::makeRect(0, static_cast<int>(constants::GroundY), static_cast<int>(constants::WindowWidth), static_cast<int>(constants::GroundY) + 18),
                   RGB(110, 92, 58),
                   RGB(110, 92, 58),
                   1);

    const float stripeOffset = std::fmod(m_distanceCovered * 0.45F, 140.0F);
    for (int index = -1; index < 12; ++index)
    {
        const int left = static_cast<int>(static_cast<float>(index) * 140.0F - stripeOffset);
        draw::fillRect(deviceContext,
                       draw::makeRect(left, static_cast<int>(constants::GroundY) + 72, left + 70, static_cast<int>(constants::GroundY) + 80),
                       RGB(207, 190, 145),
                       RGB(207, 190, 145),
                       1);
    }
}

void Game::drawHud(HDC deviceContext)
{
    draw::fillRoundRect(deviceContext, draw::makeRect(20, 16, 1260, 112), 18, RGB(255, 255, 255), RGB(228, 228, 228), 2);

    draw::text(deviceContext,
               draw::makeRect(42, 30, 160, 56),
               "Chrono",
               m_resources.font(FontRole::Hud),
               RGB(46, 63, 78),
               DT_LEFT | DT_VCENTER | DT_SINGLELINE);
    draw::text(deviceContext,
               draw::makeRect(42, 56, 180, 88),
               formatSeconds(m_countdown),
               m_resources.font(FontRole::Menu),
               RGB(161, 55, 36),
               DT_LEFT | DT_VCENTER | DT_SINGLELINE);

    draw::text(deviceContext,
               draw::makeRect(230, 30, 340, 56),
               "Vitesse",
               m_resources.font(FontRole::Hud),
               RGB(46, 63, 78),
               DT_LEFT | DT_VCENTER | DT_SINGLELINE);
    draw::text(deviceContext,
               draw::makeRect(230, 56, 360, 88),
               std::to_string(static_cast<int>(m_worldSpeed)) + " u/s",
               m_resources.font(FontRole::Body),
               RGB(33, 78, 126),
               DT_LEFT | DT_VCENTER | DT_SINGLELINE);

    draw::text(deviceContext,
               draw::makeRect(510, 28, 860, 56),
               "Distance vers le bunker",
               m_resources.font(FontRole::Hud),
               RGB(46, 63, 78),
               DT_LEFT | DT_VCENTER | DT_SINGLELINE);
    draw::fillRoundRect(deviceContext, draw::makeRect(510, 60, 930, 82), 12, RGB(224, 226, 228), RGB(166, 176, 181), 2);

    const float progress = std::clamp(m_distanceCovered / constants::TargetDistance, 0.0F, 1.0F);
    draw::fillRoundRect(deviceContext,
                        draw::makeRect(510, 60, 510 + static_cast<int>(constants::ProgressBarWidth * progress), 82),
                        12,
                        RGB(77, 142, 92),
                        RGB(77, 142, 92),
                        1);
    draw::fillRect(deviceContext, draw::makeRect(920, 50, 936, 66), RGB(103, 111, 122), RGB(103, 111, 122), 1);

    draw::text(deviceContext,
               draw::makeRect(970, 30, 1100, 56),
               "Etat",
               m_resources.font(FontRole::Hud),
               RGB(46, 63, 78),
               DT_LEFT | DT_VCENTER | DT_SINGLELINE);
    draw::text(deviceContext,
               draw::makeRect(970, 56, 1120, 88),
               playerStateLabel(m_player.hitPoints()),
               m_resources.font(FontRole::Body),
               playerStateColor(m_player.hitPoints()),
               DT_LEFT | DT_VCENTER | DT_SINGLELINE);

    if (m_statusTimer > 0.0F)
    {
        draw::text(deviceContext,
                   draw::makeRect(28, 650, 1252, 690),
                   m_statusMessage,
                   m_resources.font(FontRole::Small),
                   RGB(47, 60, 71),
                   DT_LEFT | DT_VCENTER | DT_SINGLELINE);
    }
    else
    {
        const std::string footerText =
            std::string("F11 = ") + (m_fullscreen ? "retour fenetre" : "plein ecran") + " | Son Win32 actif";
        draw::text(deviceContext,
                   draw::makeRect(28, 652, 1252, 690),
                   footerText,
                   m_resources.font(FontRole::Small),
                   RGB(47, 60, 71),
                   DT_LEFT | DT_VCENTER | DT_SINGLELINE);
    }
}

void Game::drawOverlay(HDC deviceContext, const std::string& title, const std::string& subtitle)
{
    draw::fillRect(deviceContext,
                   draw::makeRect(0, 0, static_cast<int>(constants::WindowWidth), static_cast<int>(constants::WindowHeight)),
                   RGB(30, 45, 58),
                   RGB(30, 45, 58),
                   1);
    draw::fillRoundRect(deviceContext, draw::makeRect(280, 210, 1000, 480), 20, RGB(255, 255, 255), RGB(220, 220, 220), 2);

    draw::text(deviceContext,
               draw::makeRect(320, 248, 960, 304),
               title,
               m_resources.font(FontRole::Title),
               RGB(36, 54, 76),
               DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    draw::text(deviceContext,
               draw::makeRect(330, 330, 950, 380),
               subtitle,
               m_resources.font(FontRole::Body),
               RGB(58, 68, 76),
               DT_CENTER | DT_VCENTER | DT_WORDBREAK);
    draw::text(deviceContext,
               draw::makeRect(330, 404, 950, 438),
               "Entree, Echap ou F11 pour continuer",
               m_resources.font(FontRole::Small),
               RGB(64, 82, 94),
               DT_CENTER | DT_VCENTER | DT_SINGLELINE);
}

void Game::drawBunker(HDC deviceContext, const float progress)
{
    const float bunkerX = static_cast<float>(constants::WindowWidth) + 180.0F - (std::clamp(progress, 0.0F, 1.0F) * 1080.0F);
    const int x = static_cast<int>(bunkerX);

    draw::fillRect(deviceContext,
                   draw::makeRect(x, static_cast<int>(constants::GroundY) - 82, x + 130, static_cast<int>(constants::GroundY)),
                   RGB(115, 117, 120),
                   RGB(70, 70, 72),
                   3);
    draw::fillRect(deviceContext,
                   draw::makeRect(x + 50, static_cast<int>(constants::GroundY) - 44, x + 82, static_cast<int>(constants::GroundY)),
                   RGB(48, 50, 55),
                   RGB(30, 30, 35),
                   2);
    draw::fillEllipse(deviceContext,
                      draw::makeRect(x - 2, static_cast<int>(constants::GroundY) - 145, x + 130, static_cast<int>(constants::GroundY) - 60),
                      RGB(142, 145, 151),
                      RGB(94, 98, 104),
                      3);
}

float Game::nextSpawnDelay()
{
    std::uniform_real_distribution<float> distribution(constants::SpawnDelayMin, constants::SpawnDelayMax);
    return distribution(m_randomEngine);
}
} // namespace runner
