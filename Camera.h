/*
Author: Randy Truong
Class: ECE4122
Last Date Modified: 11/30/2025
Description:
Declaration of the Camera class that provides view and projection matrices
*/

#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <GLFW/glfw3.h>

/*
Description:
Simple camera that supports movement and rotation using keyboard controls
*/
class Camera
{
public:
    /*
   Constructs a camera at the provided position

    @param pos Initial world space position of the camera
    @return None
    */
    Camera(glm::vec3 pos = glm::vec3(0.0f, 2.0f, 8.0f));

    /*
    Computes the view matrix based on current position and orientation

    @param None
    @return glm::mat4 View matrix for the camera
    */
    glm::mat4 getViewMatrix() const;

    /*
    Computes the perspective projection matrix for a given aspect ratio

    @param aspect Aspect ratio of the framebuffer width over height
    @return glm::mat4 Perspective projection matrix
    */
    glm::mat4 getProjectionMatrix(float aspect) const;

    /*
    Processes keyboard input to move and rotate the camera

    @param window Pointer to the GLFW window for key state queries
    @param dt Delta time in seconds since last frame
    @return None
    */
    void processInput(GLFWwindow* window, float dt);

private:
    glm::vec3 position;
    float yaw;
    float pitch;
    float fov;
};
