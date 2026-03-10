/*
Author: Randy Truong
Class: ECE4122
Last Date Modified: 11/30/2025
Description: Declaration of the Renderer class that draws particles, fountain base, and HUD
*/

#pragma once

#include <GL/glew.h>
#include <glm/glm.hpp>
#include <vector>
#include "Particle.h"
#include "Camera.h"
#include "PerfMetrics.h"

/*
Encapsulates all OpenGL rendering logic for the fountain scene,
including particles, fountain base geometry, and HUD overlay
*/
class Renderer
{
public:
    Renderer();
    ~Renderer();

    /* 
    Initializes all OpenGL resources and shader programs required
    for rendering

    @param None
    @return None
    */
    void init();

    /*
    Renders all alive particles in the scene as point sprites

    @param particles Vector of simulated particles
    @param camera Reference to the camera for view and projection matrices
    @param width Current framebuffer width in pixels
    @param height Current framebuffer height in pixels
    @return None
    */
    void renderParticles(const std::vector<Particle>& particles,
                         const Camera& camera,
                         int width,
                         int height);

    /*
    Renders the fountain base and ground plane geometry

    @param camera Reference to the camera for view and projection matrices
    @param width Current framebuffer width in pixels
    @param height Current framebuffer height in pixels
    @return None
    */
    void renderFountainBase(const Camera& camera,
                            int width,
                            int height);

    /*
    Renders the HUD overlay displaying performance metrics

    @param metrics Structure containing timing and FPS metrics
    @param width Current framebuffer width in pixels
    @param height Current framebuffer height in pixels
    @return None
    */
    void renderHUD(const PerfMetrics& metrics,
                   int width,
                   int height);

private:
    /*
    Initializes VAO, VBO, and shaders for particle rendering

    @param None
    @return None
    */
    void initParticleRenderer();

    /*
    Builds the static geometry and shaders for the ground and fountain base

    @param None
    @return None
    */
    void initBaseRenderer();

    /*
    Initializes the HUD rendering pipeline for drawing 2D panels and bars

    @param None
    @return None
    */
    void initHUDRenderer();

    GLuint particleProgram;
    GLuint particleVAO;
    GLuint particleVBO;

    static constexpr size_t maxParticleBufferBytes = sizeof(float) * 4 * 100000;

    GLuint hudProgram;
    GLuint hudVAO;
    GLuint hudVBO;

    GLuint baseProgram;
    GLuint baseVAO;
    GLuint baseVBO;
    GLsizei baseVertexCount;
    GLsizei groundVertexCount;
};
