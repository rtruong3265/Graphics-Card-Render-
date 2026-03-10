/*
Author: Randy Truong
Class: ECE4122
Last Date Modified: 11/30/2025
Description:
Implementation of the Renderer class and helper functions for OpenGL rendering
*/

#include "Renderer.h"

#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <algorithm>
#include <vector>
#include <string>
#include <iostream>

namespace
{

/*
Compiles a GLSL shader of the given type from the provided source code string

@param type OpenGL shader type such as GL_VERTEX_SHADER or GL_FRAGMENT_SHADER
@param src Pointer to the null terminated GLSL source code
@return GLuint Handle to the compiled shader object
*/
GLuint compileShader(GLenum type, const char* src)
{
    GLuint shader = glCreateShader(type);
    glShaderSource(shader, 1, &src, nullptr);
    glCompileShader(shader);

    GLint success = 0;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        GLint len = 0;
        glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &len);
        std::string log(len, '\0');
        glGetShaderInfoLog(shader, len, nullptr, log.data());
        std::cerr << "Shader compile error: " << log << std::endl;
    }

    return shader;
}

/*
Links a vertex and fragment shader into a shader program

@param vs Pointer to the vertex shader GLSL source
@param fs Pointer to the fragment shader GLSL source
@return GLuint Handle to the linked shader program
*/
GLuint createProgram(const char* vs, const char* fs)
{
    GLuint vsId = compileShader(GL_VERTEX_SHADER, vs);
    GLuint fsId = compileShader(GL_FRAGMENT_SHADER, fs);

    GLuint prog = glCreateProgram();
    glAttachShader(prog, vsId);
    glAttachShader(prog, fsId);
    glLinkProgram(prog);

    GLint success = 0;
    glGetProgramiv(prog, GL_LINK_STATUS, &success);
    if (!success)
    {
        GLint len = 0;
        glGetProgramiv(prog, GL_INFO_LOG_LENGTH, &len);
        std::string log(len, '\0');
        glGetProgramInfoLog(prog, len, nullptr, log.data());
        std::cerr << "Program link error: " << log << std::endl;
    }

    glDeleteShader(vsId);
    glDeleteShader(fsId);

    return prog;
}

} // anonymous namespace

/*
Default constructor that initializes all OpenGL handles to safe values

@param None
@return None
*/
Renderer::Renderer()
    : particleProgram(0),
      particleVAO(0),
      particleVBO(0),
      hudProgram(0),
      hudVAO(0),
      hudVBO(0),
      baseProgram(0),
      baseVAO(0),
      baseVBO(0),
      baseVertexCount(0),
      groundVertexCount(0)
{
}

/*
Destructor that releases all OpenGL resources owned by the renderer

@param None
@return None
*/
Renderer::~Renderer()
{
    if (particleVBO)
    {
        glDeleteBuffers(1, &particleVBO);
    }
    if (particleVAO)
    {
        glDeleteVertexArrays(1, &particleVAO);
    }
    if (particleProgram)
    {
        glDeleteProgram(particleProgram);
    }

    if (hudVBO)
    {
        glDeleteBuffers(1, &hudVBO);
    }
    if (hudVAO)
    {
        glDeleteVertexArrays(1, &hudVAO);
    }
    if (hudProgram)
    {
        glDeleteProgram(hudProgram);
    }

    if (baseVBO)
    {
        glDeleteBuffers(1, &baseVBO);
    }
    if (baseVAO)
    {
        glDeleteVertexArrays(1, &baseVAO);
    }
    if (baseProgram)
    {
        glDeleteProgram(baseProgram);
    }
}

/*
Initializes all sub renderers used by the class

@param None
@return None
*/
void Renderer::init()
{
    initParticleRenderer();
    initBaseRenderer();
    initHUDRenderer();
}

// ---------- Particles ----------

/*
Initializes buffers and shaders needed for particle rendering

@param None
@return None
*/
void Renderer::initParticleRenderer()
{
    const char* vsSrc = R"(
        #version 330 core
        layout(location = 0) in vec3 aPos;
        layout(location = 1) in float aLife;

        uniform mat4 uView;
        uniform mat4 uProj;

        out float vLife;

        void main() {
            vLife = aLife;
            gl_Position = uProj * uView * vec4(aPos, 1.0);
            gl_PointSize = 20.0;
        }
    )";

    const char* fsSrc = R"(
        #version 330 core
        in float vLife;
        out vec4 FragColor;

        void main() {
            vec2 uv = gl_PointCoord * 2.0 - 1.0;
            float r = dot(uv, uv);
            if (r > 1.0) discard;

            float alpha = (1.0 - r) * clamp(vLife, 0.0, 1.0);
            vec3 color = vec3(0.2, 0.5, 1.0);
            FragColor = vec4(color * (0.5 + 0.5 * vLife), alpha);
        }
    )";

    // Create shader program used for drawing particles
    particleProgram = createProgram(vsSrc, fsSrc);

    // Allocate VAO and VBO for particle point data
    glGenVertexArrays(1, &particleVAO);
    glGenBuffers(1, &particleVBO);

    glBindVertexArray(particleVAO);
    glBindBuffer(GL_ARRAY_BUFFER, particleVBO);
    glBufferData(GL_ARRAY_BUFFER, maxParticleBufferBytes, nullptr, GL_DYNAMIC_DRAW);

    // Attribute 0: particle position
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(float) * 4, (void*)0);

    // Attribute 1: normalized life value
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 1, GL_FLOAT, GL_FALSE, sizeof(float) * 4, (void*)(sizeof(float) * 3));

    glBindVertexArray(0);
}

/*
Renders all alive particles as additive blended point sprites

@param particles Vector containing all particles
@param camera Camera used to compute view and projection matrices
@param width Current framebuffer width in pixels
@param height Current framebuffer height in pixels
@return None
*/
void Renderer::renderParticles(const std::vector<Particle>& particles,
                               const Camera& camera,
                               int width,
                               int height)
{
    glUseProgram(particleProgram);

    glm::mat4 view = camera.getViewMatrix();
    glm::mat4 proj = camera.getProjectionMatrix(static_cast<float>(width) / height);

    GLint locView = glGetUniformLocation(particleProgram, "uView");
    GLint locProj = glGetUniformLocation(particleProgram, "uProj");
    glUniformMatrix4fv(locView, 1, GL_FALSE, glm::value_ptr(view));
    glUniformMatrix4fv(locProj, 1, GL_FALSE, glm::value_ptr(proj));

    // Pack alive particle attributes into a flat float array
    std::vector<float> data;
    data.reserve(particles.size() * 4);

    for (const auto& p : particles)
    {
        if (!p.alive)
        {
            continue;
        }

        float lifeNorm = p.life / p.maxLife;
        data.push_back(p.position.x);
        data.push_back(p.position.y);
        data.push_back(p.position.z);
        data.push_back(lifeNorm);
    }

    size_t aliveCount = data.size() / 4;
    if (aliveCount == 0)
    {
        glUseProgram(0);
        return;
    }

    glBindVertexArray(particleVAO);
    glBindBuffer(GL_ARRAY_BUFFER, particleVBO);
    glBufferSubData(GL_ARRAY_BUFFER, 0, data.size() * sizeof(float), data.data());

    // Enable additive blending for glowing particles
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE);
    glDisable(GL_DEPTH_TEST);

    glDrawArrays(GL_POINTS, 0, static_cast<GLsizei>(aliveCount));

    glDisable(GL_BLEND);
    glEnable(GL_DEPTH_TEST);
    glBindVertexArray(0);
    glUseProgram(0);
}

// ---------- Base (ground + pedestal) ----------

/*
Initializes the ground plane and fountain pedestal geometry and shaders

@param None
@return None
*/
void Renderer::initBaseRenderer()
{
    const char* vsSrc = R"(
        #version 330 core
        layout(location = 0) in vec3 aPos;

        uniform mat4 uView;
        uniform mat4 uProj;

        void main() {
            gl_Position = uProj * uView * vec4(aPos, 1.0);
        }
    )";

    const char* fsSrc = R"(
        #version 330 core
        out vec4 FragColor;
        uniform vec3 uColor;

        void main() {
            FragColor = vec4(uColor, 1.0);
        }
    )";

    baseProgram = createProgram(vsSrc, fsSrc);

    std::vector<glm::vec3> verts;

    // Ground quad at y = 0
    float gy = 0.0f;
    float gSize = 6.0f;
    glm::vec3 g0(-gSize, gy, -gSize);
    glm::vec3 g1(gSize, gy, -gSize);
    glm::vec3 g2(gSize, gy, gSize);
    glm::vec3 g3(-gSize, gy, gSize);

    verts.push_back(g0);
    verts.push_back(g1);
    verts.push_back(g2);
    verts.push_back(g0);
    verts.push_back(g2);
    verts.push_back(g3);

    groundVertexCount = static_cast<GLsizei>(verts.size());

    // Pedestal circular prism from y = 0 to y = 1
    float baseY0 = 0.0f;
    float baseY1 = 1.0f;
    float r = 0.6f;
    const int N = 16;

    for (int i = 0; i < N; ++i)
    {
        float a0 = static_cast<float>(i) / N * 2.0f * 3.1415926f;
        float a1 = static_cast<float>(i + 1) / N * 2.0f * 3.1415926f;

        glm::vec3 p0(r * cos(a0), baseY0, r * sin(a0));
        glm::vec3 p1(r * cos(a1), baseY0, r * sin(a1));
        glm::vec3 p2(r * cos(a0), baseY1, r * sin(a0));
        glm::vec3 p3(r * cos(a1), baseY1, r * sin(a1));

        verts.push_back(p0);
        verts.push_back(p1);
        verts.push_back(p2);
        verts.push_back(p2);
        verts.push_back(p1);
        verts.push_back(p3);
    }

    // Top cap of pedestal
    glm::vec3 centerTop(0.0f, baseY1, 0.0f);
    for (int i = 0; i < N; ++i)
    {
        float a0 = static_cast<float>(i) / N * 2.0f * 3.1415926f;
        float a1 = static_cast<float>(i + 1) / N * 2.0f * 3.1415926f;

        glm::vec3 p0(r * cos(a0), baseY1, r * sin(a0));
        glm::vec3 p1(r * cos(a1), baseY1, r * sin(a1));

        verts.push_back(centerTop);
        verts.push_back(p1);
        verts.push_back(p0);
    }

    baseVertexCount = static_cast<GLsizei>(verts.size());

    // Flatten vertex data to float array
    std::vector<float> flat;
    flat.reserve(verts.size() * 3);
    for (auto& v : verts)
    {
        flat.push_back(v.x);
        flat.push_back(v.y);
        flat.push_back(v.z);
    }

    // Create VAO and VBO for base geometry
    glGenVertexArrays(1, &baseVAO);
    glGenBuffers(1, &baseVBO);

    glBindVertexArray(baseVAO);
    glBindBuffer(GL_ARRAY_BUFFER, baseVBO);
    glBufferData(GL_ARRAY_BUFFER, flat.size() * sizeof(float),
                 flat.data(), GL_STATIC_DRAW);

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE,
                          3 * sizeof(float), (void*)0);

    glBindVertexArray(0);
}

/*
Renders the ground and fountain base geometry with simple solid colors

@param camera Camera used for view and projection matrices
@param width Current framebuffer width in pixels
@param height Current framebuffer height in pixels
@return None
*/
void Renderer::renderFountainBase(const Camera& camera, int width, int height)
{
    if (baseVertexCount == 0)
    {
        return;
    }

    glUseProgram(baseProgram);

    glm::mat4 view = camera.getViewMatrix();
    glm::mat4 proj = camera.getProjectionMatrix(static_cast<float>(width) / height);

    GLint locView = glGetUniformLocation(baseProgram, "uView");
    GLint locProj = glGetUniformLocation(baseProgram, "uProj");
    GLint locColor = glGetUniformLocation(baseProgram, "uColor");

    glUniformMatrix4fv(locView, 1, GL_FALSE, glm::value_ptr(view));
    glUniformMatrix4fv(locProj, 1, GL_FALSE, glm::value_ptr(proj));

    glBindVertexArray(baseVAO);
    glDisable(GL_BLEND);
    glEnable(GL_DEPTH_TEST);

    // Draw ground plane
    glUniform3f(locColor, 0.10f, 0.12f, 0.18f);
    glDrawArrays(GL_TRIANGLES, 0, groundVertexCount);

    // Draw fountain pedestal
    glUniform3f(locColor, 0.90f, 0.90f, 0.95f);
    glDrawArrays(GL_TRIANGLES, groundVertexCount,
                 baseVertexCount - groundVertexCount);

    glBindVertexArray(0);
    glUseProgram(0);
}

// ---------- HUD ----------

/*
Initializes resources required to render the HUD panel and bars

@param None
@return None
*/
void Renderer::initHUDRenderer()
{
    const char* vsSrc = R"(
        #version 330 core
        layout(location = 0) in vec2 aPos;

        uniform mat4 uView;
        uniform mat4 uProj;

        void main() {
            gl_Position = uProj * uView * vec4(aPos, 0.0, 1.0);
        }
    )";

    const char* fsSrc = R"(
        #version 330 core
        out vec4 FragColor;
        uniform vec4 uColor;

        void main() {
            FragColor = uColor;
        }
    )";

    hudProgram = createProgram(vsSrc, fsSrc);

    // Allocate VAO and VBO for drawing HUD rectangles
    glGenVertexArrays(1, &hudVAO);
    glGenBuffers(1, &hudVBO);

    glBindVertexArray(hudVAO);
    glBindBuffer(GL_ARRAY_BUFFER, hudVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(float) * 12, nullptr, GL_DYNAMIC_DRAW);

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(float) * 2, (void*)0);

    glBindVertexArray(0);
}

/*
Renders a HUD panel in the top left corner with bars visualizing FPS,
update time, render time, and maximum particles at 60 FPS

@param metrics Performance metrics to visualize
@param width Current framebuffer width in pixels
@param height Current framebuffer height in pixels
@return None
*/
void Renderer::renderHUD(const PerfMetrics& metrics, int width, int height)
{
    glUseProgram(hudProgram);

    glm::mat4 proj = glm::ortho(0.0f, static_cast<float>(width),
                                0.0f, static_cast<float>(height),
                                -1.0f, 1.0f);
    glm::mat4 view(1.0f);

    GLint locView = glGetUniformLocation(hudProgram, "uView");
    GLint locProj = glGetUniformLocation(hudProgram, "uProj");
    glUniformMatrix4fv(locView, 1, GL_FALSE, glm::value_ptr(view));
    glUniformMatrix4fv(locProj, 1, GL_FALSE, glm::value_ptr(proj));

    // Define panel rectangle in screen space
    float panelWidth = 260.0f;
    float panelHeight = 100.0f;
    float margin = 10.0f;
    float x0 = margin;
    float y0 = height - margin;
    float x1 = x0 + panelWidth;
    float y1 = y0 - panelHeight;

    float panelVertices[12] = {
        x0, y1,
        x0, y0,
        x1, y0,

        x0, y1,
        x1, y0,
        x1, y1
    };

    glBindVertexArray(hudVAO);
    glBindBuffer(GL_ARRAY_BUFFER, hudVBO);
    glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(panelVertices), panelVertices);

    GLint locColor = glGetUniformLocation(hudProgram, "uColor");
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDisable(GL_DEPTH_TEST);

    // Draw translucent background panel
    glUniform4f(locColor, 0.0f, 0.0f, 0.0f, 0.6f);
    glDrawArrays(GL_TRIANGLES, 0, 6);

    // Normalize metrics for bar length
    float maxFps = 120.0f;
    float fpsNorm = static_cast<float>(std::min(metrics.fps / maxFps, 1.0));

    float maxMs = 16.0f; // 16 ms is about 60 FPS
    float updNorm = static_cast<float>(std::min(metrics.updateMsAvg / maxMs, 1.0));
    float rndNorm = static_cast<float>(std::min(metrics.renderMsAvg / maxMs, 1.0));

    float maxParticlesRef = 100000.0f;
    float partNorm = static_cast<float>(
        std::min(static_cast<double>(metrics.maxParticlesAt60) / maxParticlesRef, 1.0));

    // Lambda to draw a colored bar at a vertical offset
    auto drawBar = [&](float norm, float offsetY, float r, float g, float b)
    {
        float innerMargin = 10.0f;
        float bx0 = x0 + innerMargin;
        float bx1 = x0 + innerMargin + (panelWidth - 2.0f * innerMargin) * norm;
        float by0 = y1 + offsetY;
        float by1 = by0 + 12.0f;

        float barVertices[12] = {
            bx0, by0,
            bx0, by1,
            bx1, by1,

            bx0, by0,
            bx1, by1,
            bx1, by0
        };

        glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(barVertices), barVertices);
        glUniform4f(locColor, r, g, b, 0.9f);
        glDrawArrays(GL_TRIANGLES, 0, 6);
    };

    // Draw bars for each metric
    drawBar(fpsNorm, 10.0f, 0.2f, 0.8f, 0.2f);   // FPS
    drawBar(updNorm, 30.0f, 0.8f, 0.8f, 0.2f);   // update time
    drawBar(rndNorm, 50.0f, 0.8f, 0.4f, 0.2f);   // render time
    drawBar(partNorm, 70.0f, 0.2f, 0.5f, 1.0f);  // max particles at 60 FPS

    glDisable(GL_BLEND);
    glEnable(GL_DEPTH_TEST);
    glBindVertexArray(0);
    glUseProgram(0);
}
