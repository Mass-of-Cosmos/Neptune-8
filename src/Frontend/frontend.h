#ifndef SDLWINDOW_H
#define SDLWINDOW_H
#include <SDL3/SDL.h>
#include <vector>
#include <filesystem>
#include <iostream>
#include <chrono>
#include <cassert>

namespace Timing
{
    using MiliSeconds = std::chrono::milliseconds;

    inline constexpr MiliSeconds eachCh8Instruction{ 1000 / 700 };
    inline constexpr MiliSeconds timerShouldDecrement{ 1000 / 60 };
    inline constexpr MiliSeconds oneSecond{ 1000 };
}

class Timer 
{
    using MiliSeconds = std::chrono::milliseconds;
    
    std::chrono::steady_clock::time_point m_startPoint{};
    std::chrono::steady_clock::time_point m_endPoint{};

public:
    Timer() = default;
    void start() { m_startPoint = std::chrono::steady_clock::now(); }
    void reset() { start(); m_endPoint = std::chrono::steady_clock::time_point{}; }
    void recordEndPoint() { m_endPoint = std::chrono::steady_clock::now();}
    // get passed time in milliseconds, between recorded end time and start time
    MiliSeconds getPassedTime() 
    { 
        assert(m_endPoint >= m_startPoint && "recordEndPoint() must be called after start()");
        return std::chrono::duration_cast<std::chrono::milliseconds>(m_endPoint - m_startPoint);
    }

};

class SDLWindow
{
private:
    SDL_Window* m_window{nullptr};
    SDL_Renderer* m_renderer{nullptr};
    SDL_Texture* m_texture{nullptr};
    void initilizeSDL();
    void CreateTexture();
public:
    SDLWindow(const SDLWindow&) = delete;
    SDLWindow& operator=(const SDLWindow&) = delete;
    SDLWindow();
    ~SDLWindow();

    void updateAndRenderTexture(const std::vector<uint8_t>& TextureData );
    void clearScreen();
    void renderPresent();
};


#endif
