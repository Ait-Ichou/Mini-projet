#include "Game.hpp"

#include <exception>
#include <string>

#include "Platform.hpp"

int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int)
{
    try
    {
        runner::Game game;
        return game.run();
    }
    catch (const std::exception& exception)
    {
        MessageBoxA(nullptr, exception.what(), "Bunker Run - Erreur fatale", MB_OK | MB_ICONERROR);
        return 1;
    }
}
