/*
Author: Randy Truong
Class: ECE4122
Last Date Modified: 11/30/2025
Description:
Definition of the Particle struct used by the emitter and renderer
*/

#pragma once

#include <glm/glm.hpp>

/*
Represents a single particle with position, velocity, and lifetime state
*/
struct Particle
{
    glm::vec3 position;
    glm::vec3 velocity;
    float life;
    float maxLife;
    bool alive;
};
