#include <iostream>
#include <string>
#include "core/emulator.h"
#include "core/chip8.h"
#include "frontend/frontend.h"
#include <thread>
#include <chrono>
#include <limits>

namespace DefaultValues
{
    constexpr std::size_t inputCode{ 120 };
}

// converts user's keyboard inputs to the corresponding keypad's hex adress
std::size_t getInputState()
{
    static const bool* pressedButton = SDL_GetKeyboardState(nullptr);

    if (pressedButton[SDL_SCANCODE_1]) return 0x1u;
    else if (pressedButton[SDL_SCANCODE_2]) return 0x2u;
    else if (pressedButton[SDL_SCANCODE_3]) return 0x3u;
    else if (pressedButton[SDL_SCANCODE_4]) return 0xCu;
    else if (pressedButton[SDL_SCANCODE_Q]) return 0x4u;
    else if (pressedButton[SDL_SCANCODE_W]) return 0x5u;
    else if (pressedButton[SDL_SCANCODE_E]) return 0x6u;
    else if (pressedButton[SDL_SCANCODE_R]) return 0xDu;
    else if (pressedButton[SDL_SCANCODE_A]) return 0x7u;
    else if (pressedButton[SDL_SCANCODE_S]) return 0x8u;
    else if (pressedButton[SDL_SCANCODE_D]) return 0x9u;
    else if (pressedButton[SDL_SCANCODE_F]) return 0xEu;
    else if (pressedButton[SDL_SCANCODE_Z]) return 0xAu;
    else if (pressedButton[SDL_SCANCODE_X]) return 0x0u;
    else if (pressedButton[SDL_SCANCODE_C]) return 0xBu;
    else if (pressedButton[SDL_SCANCODE_V]) return 0xFu;
    else return DefaultValues::inputCode;

}

int main(int argc, char* argv[])
{

    // create the emulator
    Emulator emulator{};

    std::string romPath{};

    // get rom path
    while (true)
    {
        std::cout << "Enter the full path of a chip8 rom in your PC (e.g. 'D:\\Roms\\IBM Logo.ch8'):\n";
        std::getline(std::cin >> std::ws, romPath);

        // handling unextracted user input:
        if (!std::cin)
        {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        // break if the user provided a succesfull path
        if (emulator.readRomPath(romPath))
            break;
    }

    // create SDL3 Window
    SDLWindow window{};
    // beep sound object
    BeepSound beepSound{};

    // our timer class for managing the speed of execution, use via namespace Timing
    Timer timerInstructions{};
    bool shouldRunCh8{ true };
    Timer timerDecrementCh8Timers{};
    bool shouldDecrementCh8Timer{false};

    bool shouldDrawFlag{};
    SDL_Event sdlEvent;
    bool mainLoopFlag{ true };

    // main emulation loop
    timerInstructions.start();
    timerDecrementCh8Timers.start();
    while (mainLoopFlag)
    {
        
        //Handle events on queue
        while (SDL_PollEvent(&sdlEvent) != 0)
        {
            //User requests quit
            if (sdlEvent.type == SDL_EVENT_QUIT)
            {
                mainLoopFlag = false;
            }

        }

        // fetch, decode, execure and display
        if (shouldRunCh8) {
            // fetch and decode
            emulator.readOpcode();

            //execute
            emulator.execute(getInputState());

            // drawing 
            shouldDrawFlag = emulator.getShouldDraw();
            if (shouldDrawFlag)
            {
                window.updateAndRenderTexture(emulator.getDisplay());
            }

            // sounds
            if (emulator.getSoundTimer() > 0u)
            {
                if (beepSound.isNotPlaying())
                {
                    beepSound.play();
                }
            }
        }

        // decrement ch8 timers
        if (shouldDecrementCh8Timer)
        {
            emulator.decrementTimers();
        }



        // code for timing our instruction and chip 8 timers's speed via our custom Timer objects
        // changes associated boolean flags depending on time
        timerInstructions.recordEndPoint();
        if (timerInstructions.getPassedTime() < Timing::eachCh8Instruction)
        {
            shouldRunCh8 = false;
        }
        else if (timerInstructions.getPassedTime() > Timing::eachCh8Instruction)
        {
            shouldRunCh8 = true;
            timerInstructions.reset();
        }
        timerDecrementCh8Timers.recordEndPoint();
        if (timerDecrementCh8Timers.getPassedTime() < Timing::timerShouldDecrement)
        {
            shouldDecrementCh8Timer = false;
        }
        else if (timerDecrementCh8Timers.getPassedTime() > Timing::timerShouldDecrement)
        {
            shouldDecrementCh8Timer = true;
            timerDecrementCh8Timers.reset();
        }

    } 

    return 0;
}