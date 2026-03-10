/*
Author: Randy Truong
Class: ECE4122
Last Date Modified: 11/30/2025
Description:
Structure used to store performance metrics for the simulation
*/

#pragma once

#include <cstddef>

/*
Holds averaged timing and FPS information for the simulation loop
*/
struct PerfMetrics
{
    double updateMsAvg = -1.0;
    double renderMsAvg = -1.0;
    double fps = 0.0;
    size_t maxParticlesAt60 = 0;
};
