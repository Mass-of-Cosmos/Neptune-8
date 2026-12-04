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
    using MicroSeconds = std::chrono::microseconds;

    inline constexpr MicroSeconds eachCh8Instruction{ 1000000 / 700 };
    inline constexpr MicroSeconds timerShouldDecrement{ 1000000 / 60 };
    inline constexpr MicroSeconds oneSecond{ 1000000 };
}

class Timer 
{
    using MicroSeconds = std::chrono::microseconds;
    
    std::chrono::steady_clock::time_point m_startPoint{};
    std::chrono::steady_clock::time_point m_endPoint{};

public:
    Timer() = default;
    void start() { m_startPoint = std::chrono::steady_clock::now(); }
    void reset() { start(); m_endPoint = std::chrono::steady_clock::time_point{}; }
    void recordEndPoint() { m_endPoint = std::chrono::steady_clock::now();}
    // get passed time in milliseconds, between recorded end time and start time
    MicroSeconds getPassedTime()
    { 
        assert(m_endPoint >= m_startPoint && "recordEndPoint() must be called after start()");
        return std::chrono::duration_cast<std::chrono::microseconds>(m_endPoint - m_startPoint);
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

class BeepSound
{
    SDL_AudioSpec m_audioSpec{};
    uint8_t* m_audioBuffer{};
    uint32_t m_audioLength{};
    SDL_AudioStream* m_audioStream{};
    std::string m_path{ std::string{SDL_GetBasePath()} + std::string{ "/sound/beep-02.wav"}};

public:
    BeepSound()
    {
        SDL_Init(SDL_INIT_AUDIO); // setup sound sub-system

        // loading the audio file:
        if (!SDL_LoadWAV(m_path.c_str(), &m_audioSpec, &m_audioBuffer, &m_audioLength))
        {
            std::cout << "Couldnt load the WAV sound\n";
        }
        
        m_audioStream = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &m_audioSpec, nullptr, nullptr);
        if (!m_audioStream)
        {
            std::cout << "failed to open audio stream\n" << SDL_GetError() << '\n';
            
        }

    }

    void play() {
        SDL_ClearAudioStream(m_audioStream);
        if (!SDL_PutAudioStreamData(m_audioStream, m_audioBuffer, m_audioLength))
            std::cout << "failed to put audio in the stream data\n" << SDL_GetError() << '\n';
        SDL_FlushAudioStream(m_audioStream);
        SDL_ResumeAudioStreamDevice(m_audioStream); }

    bool isNotPlaying() { 
        return !SDL_GetAudioStreamQueued(m_audioStream);
    }
    void stop() { SDL_PauseAudioStreamDevice(m_audioStream); }

    ~BeepSound()
    {
        SDL_DestroyAudioStream(m_audioStream);
        SDL_free(m_audioBuffer);
    }
    BeepSound(const BeepSound& bs) = delete;
    BeepSound& operator=(const BeepSound& bs) = delete;
};


#endif
