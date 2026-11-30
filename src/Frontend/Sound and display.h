#ifndef SDLWINDOW_H
#define SDLWINDOW_H
#include <SDL3/SDL.h>
#include <vector>
#include <filesystem>
#include <iostream>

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
    uint8_t* m_audioBuffer{nullptr};
    uint32_t m_audioLen{};
    SDL_AudioStream* m_stream{ nullptr };
public:
    BeepSound()
    {
        if (!SDL_Init(SDL_INIT_AUDIO))
        {
            std::cout << "Couldnt Initialize SDL Audio\n";
            std::cerr << SDL_GetError() << '\n';
        }
        
        // path to where the program's .exe is
        std::filesystem::path rawPath{SDL_GetBasePath()};
        // convert it to where the sound is
        std::filesystem::path soundPath{ rawPath / "sounds" / "beep-02.wav" };

        if (!SDL_LoadWAV( soundPath.string().c_str(),&m_audioSpec, &m_audioBuffer, &m_audioLen))
        {
            std::cout << "Coudlnt load audio sound\n";
            std::cerr << SDL_GetError() << '\n';
        }

        m_stream = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &m_audioSpec, nullptr, nullptr);

        if (m_stream == nullptr)
        {
            std::cout << "Couldnt open audio device\n";
            std::cerr << SDL_GetError();
        }
        
    }
    ~BeepSound()
    {
        SDL_free(m_audioBuffer);
        SDL_QuitSubSystem(SDL_INIT_AUDIO);
    }
    BeepSound(const BeepSound&) = delete;
    BeepSound& operator=(const BeepSound&) = delete;

    void play()
    {
        // Refill only if the queue is running low so calling play() at 60 Hz
        if (SDL_GetAudioStreamQueued(m_stream) < static_cast<int>(m_audioLen))
        {
            SDL_PutAudioStreamData(m_stream, m_audioBuffer, static_cast<int>(m_audioLen));
        }

        SDL_ResumeAudioStreamDevice(m_stream);
    }

    void pause()
    {
        SDL_PauseAudioStreamDevice(m_stream);
        SDL_ClearAudioStream(m_stream);
      }
};


#endif
