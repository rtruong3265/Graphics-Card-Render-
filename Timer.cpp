/*
Author: Randy Truong
Class: ECE4122
Last Date Modified: 11/30/2025
Description:
Implementation of the Timer class used to track delta time and FPS
*/

#include "Timer.h"

/*
Constructs the timer and initializes the timing state

@param None
@return None
*/
Timer::Timer()
    : last(std::chrono::high_resolution_clock::now()),
      frameCount(0),
      fps(0.0f),
      elapsedForFPS(0.0f)
{
}

/*
Updates the internal time tracking, computes frame delta time,
and updates FPS once per second

@param None
@return float Delta time in seconds since the last tick call
*/
float Timer::tick()
{
    auto now = std::chrono::high_resolution_clock::now();
    std::chrono::duration<float> delta = now - last;
    last = now;

    float dt = delta.count();
    frameCount++;
    elapsedForFPS += dt;

    if (elapsedForFPS >= 1.0f)
    {
        fps = frameCount / elapsedForFPS;
        frameCount = 0;
        elapsedForFPS = 0.0f;
    }

    return dt;
}

/*
Returns the most recently computed frames per second value

@param None
@return float Frames per second averaged over the last second
*/
float Timer::getFPS() const
{
    return fps;
}
