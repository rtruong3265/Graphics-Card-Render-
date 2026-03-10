/*
Author: Randy Truong
Class: ECE4122
Last Date Modified: 11/30/2025
Description:
Implementation of the Emitter class used to simulate fountain particles
*/

#include "Emitter.h"
#include <algorithm>
#include <cmath>

/*
Constructs an emitter and initializes random distributions for particle
attributes

@param origin World space origin where particles are spawned
@param maxParticles Maximum number of particles that can be alive
@param spawnRate Number of particles spawned per second
@param particleLifetime Base lifetime in seconds for new particles
@return None
*/
Emitter::Emitter(
    glm::vec3 origin,
    size_t maxParticles,
    float spawnRate,
    float particleLifetime
)
    : origin(origin),
      maxParticles(maxParticles),
      spawnRate(spawnRate),
      particleLifetime(particleLifetime),
      timeAccumulator(0.0f),
      generator(std::random_device{}()),
      distAngle(0.0f, 2.0f * 3.1415926f),
      distSpeed(5.0f, 8.0f),
      distLife(0.8f * particleLifetime, 1.2f * particleLifetime),
      distSpread(-0.4f, 0.4f)
{
    // Initialize all particles as dead
    particles.resize(maxParticles);
    for (auto& p : particles)
    {
        p.alive = false;
    }
}

/*
Updates particle positions and spawns new particles according to the
elapsed time

@param dt Delta time in seconds since the last update
@return None
*/
void Emitter::update(float dt)
{
    // Accumulate time and compute how many particles to spawn
    timeAccumulator += dt;
    float particlesToSpawn = spawnRate * timeAccumulator;
    int count = static_cast<int>(particlesToSpawn);

    if (count > 0)
    {
        timeAccumulator -= static_cast<float>(count) / spawnRate;
        for (int i = 0; i < count; ++i)
        {
            spawnParticle();
        }
    }

    // Apply simple physics to all alive particles
    const glm::vec3 gravity(0.0f, -9.81f, 0.0f);
    const float drag = 0.2f;

    for (auto& p : particles)
    {
        if (!p.alive)
        {
            continue;
        }

        glm::vec3 accel = gravity - drag * p.velocity;
        p.velocity += accel * dt;
        p.position += p.velocity * dt;

        p.life -= dt;
        if (p.life <= 0.0f)
        {
            p.alive = false;
        }
    }
}

/*
Returns a const reference to the vector of particles managed by the emitter

@param None
@return const std::vector<Particle>& Read only particle container
*/
const std::vector<Particle>& Emitter::getParticles() const
{
    return particles;
}

/*
Counts how many particles are currently alive

@param None
@return size_t Number of alive particles
*/
size_t Emitter::getAliveCount() const
{
    size_t c = 0;
    for (const auto& p : particles)
    {
        if (p.alive)
        {
            c++;
        }
    }
    return c;
}

/*
Adjusts the spawn rate by a delta while preventing negative values

@param delta Amount to add to the current spawn rate
@return None
*/
void Emitter::increaseSpawnRate(float delta)
{
    spawnRate = std::max(0.0f, spawnRate + delta);
}

/*
Adjusts the base particle lifetime by a delta while keeping a minimum
and updates the random lifetime distribution

@param delta Amount to add to the base particle lifetime
@return None
*/
void Emitter::increaseLifetime(float delta)
{
    particleLifetime = std::max(0.1f, particleLifetime + delta);
    distLife = std::uniform_real_distribution<float>(
        0.8f * particleLifetime, 1.2f * particleLifetime
    );
}

/*
Gets the current spawn rate

@param None
@return float Current spawn rate in particles per second
*/
float Emitter::getSpawnRate() const
{
    return spawnRate;
}

/*
Gets the current base particle lifetime

@param None
@return float Lifetime in seconds
*/
float Emitter::getParticleLifetime() const
{
    return particleLifetime;
}

/*
Finds a free particle slot and resets it, or does nothing if at capacity

@param None
@return None
*/
void Emitter::spawnParticle()
{
    for (auto& p : particles)
    {
        if (!p.alive)
        {
            resetParticle(p);
            return;
        }
    }
    // At capacity, new particle is skipped
}

/*
Initializes a particle with randomized direction, speed, and lifetime

@param p Reference to the particle being reset
@return None
*/
void Emitter::resetParticle(Particle& p)
{
    p.alive = true;
    p.position = origin;

    float angle = distAngle(generator);
    (void)angle; // Currently unused, kept for potential future use

    float speed = distSpeed(generator);
    float spreadX = distSpread(generator);
    float spreadZ = distSpread(generator);

    glm::vec3 dir(spreadX, 1.0f, spreadZ);
    dir = glm::normalize(dir);
    p.velocity = dir * speed;

    p.maxLife = distLife(generator);
    p.life = p.maxLife;
}
