/*
Author: Randy Truong
Class: ECE4122
Last Date Modified: 11/30/2025
Description: main for the fountain particle simulation using OpenGL and GLFW
*/

#include <GL/glew.h>
#include <GLFW/glfw3.h>

#include <iostream>
#include <sstream>
#include <chrono>

#include "Timer.h"
#include "Camera.h"
#include "Emitter.h"
#include "Renderer.h"
#include "PerfMetrics.h"

/*
Callback used by GLFW whenever the framebuffer size changes

@param window Pointer to the GLFW window that triggered the callback
@param width New width of the framebuffer in pixels
@param height New height of the framebuffer in pixels
@return None
*/
static void framebufferSizeCallback(GLFWwindow* window, int width, int height)
{
    // Adjust OpenGL viewport to match the new framebuffer size
    glViewport(0, 0, width, height);
}

/*
Main entry point that initializes the window, sets up the simulation objects,
and runs the main render loop

@param None
@return int Exit status code for the application
*/
int main()
{
    // Initialize GLFW
    if (!glfwInit())
    {
        std::cerr << "Failed to init GLFW\n";
        return -1;
    }

    // Request an OpenGL 3.3 core profile context
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

    int width = 1280;
    int height = 720;

    // Create a windowed mode window and its OpenGL context
    GLFWwindow* window = glfwCreateWindow(width, height, "Fountain Simulation", nullptr, nullptr);
    if (!window)
    {
        std::cerr << "Failed to create window\n";
        glfwTerminate();
        return -1;
    }

    // Make the window's context current
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebufferSizeCallback);

    // Enable vertical sync
    glfwSwapInterval(1);

    // Initialize GLEW after creating an OpenGL context
    glewExperimental = GL_TRUE;
    if (glewInit() != GLEW_OK)
    {
        std::cerr << "Failed to initialize GLEW\n";
        glfwTerminate();
        return -1;
    }

    // Enable depth testing for proper 3D rendering
    glEnable(GL_DEPTH_TEST);

    // Core simulation components
    Timer timer;
    Camera camera;
    Emitter emitter(glm::vec3(0.0f, 1.0f, 0.0f), 50000, 20000.0f, 2.0f);
    Renderer renderer;
    renderer.init();
    PerfMetrics metrics;

    std::cout << "Controls:\n"
              << "  WASD + QE   - Move camera\n"
              << "  Arrow keys  - Rotate camera\n"
              << "  Z/X         - Decrease/Increase spawn rate\n"
              << "  C/V         - Decrease/Increase particle lifetime\n"
              << "  Esc         - Quit\n";

    using clock = std::chrono::high_resolution_clock;
    const double emaAlpha = 0.1;

    // Main render loop
    while (!glfwWindowShouldClose(window))
    {
        // Compute delta time and FPS
        float dt = timer.tick();
        metrics.fps = timer.getFPS();

        // Poll for and process events
        glfwPollEvents();

        // Close window on Escape
        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        {
            glfwSetWindowShouldClose(window, GL_TRUE);
        }

        // Adjust emitter spawn rate
        if (glfwGetKey(window, GLFW_KEY_Z) == GLFW_PRESS)
        {
            emitter.increaseSpawnRate(-5000.0f * dt);
        }
        if (glfwGetKey(window, GLFW_KEY_X) == GLFW_PRESS)
        {
            emitter.increaseSpawnRate(5000.0f * dt);
        }

        // Adjust particle lifetime
        if (glfwGetKey(window, GLFW_KEY_C) == GLFW_PRESS)
        {
            emitter.increaseLifetime(-1.0f * dt);
        }
        if (glfwGetKey(window, GLFW_KEY_V) == GLFW_PRESS)
        {
            emitter.increaseLifetime(1.0f * dt);
        }

        // Process camera movement and rotation input
        camera.processInput(window, dt);

        // Measure update step time
        auto tUpdateStart = clock::now();
        emitter.update(dt);
        auto tUpdateEnd = clock::now();

        std::chrono::duration<double, std::milli> updMs = tUpdateEnd - tUpdateStart;
        double updVal = updMs.count();

        // Exponential moving average for update time
        if (metrics.updateMsAvg < 0.0)
        {
            metrics.updateMsAvg = updVal;
        }
        else
        {
            metrics.updateMsAvg = emaAlpha * updVal + (1.0 - emaAlpha) * metrics.updateMsAvg;
        }

        // Clear the screen and set viewport
        glViewport(0, 0, width, height);
        glClearColor(0.02f, 0.02f, 0.06f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // Measure render step time
        auto tRenderStart = clock::now();

        // Render static fountain base
        renderer.renderFountainBase(camera, width, height);

        // Render all active particles
        renderer.renderParticles(emitter.getParticles(), camera, width, height);

        // Render HUD overlay
        renderer.renderHUD(metrics, width, height);

        auto tRenderEnd = clock::now();
        std::chrono::duration<double, std::milli> rndMs = tRenderEnd - tRenderStart;
        double rndVal = rndMs.count();

        // Exponential moving average for render time
        if (metrics.renderMsAvg < 0.0)
        {
            metrics.renderMsAvg = rndVal;
        }
        else
        {
            metrics.renderMsAvg = emaAlpha * rndVal + (1.0 - emaAlpha) * metrics.renderMsAvg;
        }

        // Track maximum alive particles while maintaining 60 FPS
        size_t alive = emitter.getAliveCount();
        if (metrics.fps >= 59.5f)
        {
            if (alive > metrics.maxParticlesAt60)
            {
                metrics.maxParticlesAt60 = alive;
            }
        }

        // Build window title string with live metrics
        std::ostringstream title;
        title.setf(std::ios::fixed);

        title.precision(1);
        float spawnRate = emitter.getSpawnRate();
        float lifetime = emitter.getParticleLifetime();

        title << "Fountain Simulation"
              << " | FPS: " << metrics.fps
              << " | Alive: " << alive
              << " | Spawn: " << spawnRate << "/s"
              << " | Lifetime: " << lifetime << " s";

        title.precision(3);
        title << " | Update: " << metrics.updateMsAvg << " ms"
              << " | Render: " << metrics.renderMsAvg << " ms";

        title.precision(0);
        title << " | Max@60FPS: " << metrics.maxParticlesAt60;

        glfwSetWindowTitle(window, title.str().c_str());

        // Swap front and back buffers
        glfwSwapBuffers(window);

        // Keep track of the latest framebuffer size
        int newW;
        int newH;
        glfwGetFramebufferSize(window, &newW, &newH);
        width = newW > 0 ? newW : width;
        height = newH > 0 ? newH : height;
    }

    // Clean up GLFW resources
    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}
