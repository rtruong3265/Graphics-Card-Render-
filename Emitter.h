/*
Author: Randy Truong
Class: ECE4122
Last Date Modified: 11/30/2025
Description:
Declaration of the Emitter class that manages particle spawning and updates
*/

#pragma once

#include "Particle.h"
#include <glm/glm.hpp>
#include <vector>
#include <random>

/*
Simulates a particle emitter that spawns and updates particles over time
*/
class Emitter
{
public:
    /*
    Constructs an emitter at a given origin with configurable limits

    @param origin World space origin where particles are spawned
    @param maxParticles Maximum number of particles that can be alive
    @param spawnRate Number of particles spawned per second
    @param particleLifetime Base lifetime in seconds for new particles
    @return None
    */
    Emitter(
        glm::vec3 origin,
        size_t maxParticles = 50000,
        float spawnRate = 5000.0f,
        float particleLifetime = 2.5f
    );

    /*
    Advances the simulation by a time step, spawning and updating particles

    @param dt Delta time in seconds since the last update
    @return None
    */
    void update(float dt);

    /*
    Returns a const reference to the internal particle container

    @param None
    @return const std::vector<Particle>& Read only vector of particles
    */
    const std::vector<Particle>& getParticles() const;

    /*
    Counts the number of currently alive particles

    @param None
    @return size_t Number of alive particles
    */
    size_t getAliveCount() const;

    /*
    Adjusts the particle spawn rate by the given delta

    @param delta Amount to add to the current spawn rate
    @return None
    */
    void increaseSpawnRate(float delta);

    /*
    Adjusts the base particle lifetime by the given delta and updates
    the lifetime distribution

    @param delta Amount to add to the base particle lifetime
    @return None
    */
    void increaseLifetime(float delta);

    /*
    Gets the current spawn rate

    @param None
    @return float Current particles per second spawn rate
    */
    float getSpawnRate() const;

    /*
    Gets the current base particle lifetime

    @param None
    @return float Lifetime in seconds
    */
    float getParticleLifetime() const;

private:
    /*
    Attempts to spawn a single new particle into the container

    @param None
    @return None
    */
    void spawnParticle();

    /*
    Resets a particle to a newly spawned state with randomized parameters

    @param p Reference to the particle to reset
    @return None
    */
    void resetParticle(Particle& p);

    glm::vec3 origin;
    size_t maxParticles;
    float spawnRate;
    float particleLifetime;

    float timeAccumulator;
    std::vector<Particle> particles;

    std::mt19937 generator;
    std::uniform_real_distribution<float> distAngle;
    std::uniform_real_distribution<float> distSpeed;
    std::uniform_real_distribution<float> distLife;
    std::uniform_real_distribution<float> distSpread;
};
