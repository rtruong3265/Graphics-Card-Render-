/*
Author: Randy Truong
Class: ECE4122
Last Date Modified: 11/30/2025
Description:
Declaration of the Timer class used for frame timing and FPS calculation
*/

#pragma once

#include <chrono>

/*
Tracks time between frames and computes FPS for the main loop
*/
class Timer
{
public:
    /*
    Constructs the timer and initializes the timing state

    @param None
    @return None
    */
    Timer();

    /*
    Returns delta time in seconds since the last tick and updates FPS

    @param None
    @return float Delta time in seconds since last tick
    */
    float tick();

    /*
    Gets the most recently computed frames per second value

    @param None
    @return float Frames per second averaged over the last interval
    */
    float getFPS() const;

private:
    std::chrono::time_point<std::chrono::high_resolution_clock> last;
    int frameCount;
    float fps;
    float elapsedForFPS;
};
