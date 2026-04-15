#pragma once

#include <random>
#include <string>
#include <vector>

#include "Menu.hpp"
#include "Obstacle.hpp"
#include "Platform.hpp"
#include "Player.hpp"
#include "ResourceManager.hpp"

namespace runner
{
enum class Scene
{
    MainMenu,
    About,
    Playing,
    Victory,
    Defeat
};

class Game
{
public:
    Game();
    ~Game();

    int run();

private:
    static LRESULT CALLBACK windowProc(HWND windowHandle, UINT message, WPARAM wordParam, LPARAM longParam);
    LRESULT handleWindowMessage(UINT message, WPARAM wordParam, LPARAM longParam);

    void registerWindowClass();
    void createWindow();
    void createBackBuffer();
    void destroyBackBuffer();
    void toggleFullscreen();
    void playSound(SoundEffect effect);

    void handleKeyPress(int virtualKey);
    void update(float deltaTime);
    void updatePlaying(float deltaTime);
    void render();

    void startGame();
    void spawnObstacle();
    void handleCollisions();

    void drawBackground(HDC deviceContext);
    void drawHud(HDC deviceContext);
    void drawOverlay(HDC deviceContext, const std::string& title, const std::string& subtitle);
    void drawBunker(HDC deviceContext, float progress);

    float nextSpawnDelay();

    HINSTANCE m_instance { nullptr };
    HWND m_windowHandle { nullptr };
    HDC m_backBufferContext { nullptr };
    HBITMAP m_backBufferBitmap { nullptr };
    HGDIOBJ m_oldBackBufferBitmap { nullptr };
    RECT m_windowedBounds { 120, 120, 120 + 1280, 120 + 720 };
    DWORD m_windowedStyle { 0 };
    DWORD m_windowedExStyle { 0 };
    bool m_running { true };
    bool m_fullscreen { false };

    ResourceManager& m_resources;
    Menu m_menu;
    Player m_player;
    std::vector<Obstacle> m_obstacles;
    std::mt19937 m_randomEngine;

    Scene m_scene { Scene::MainMenu };
    float m_countdown { 0.0F };
    float m_distanceCovered { 0.0F };
    float m_worldSpeed { 0.0F };
    float m_spawnTimer { 0.0F };
    float m_nextSpawnAt { 1.0F };
    float m_statusTimer { 0.0F };

    std::string m_statusMessage;
    std::string m_endSubtitle;
};
} // namespace runner
