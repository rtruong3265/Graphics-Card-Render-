/*
Author: Randy Truong
Class: ECE4122
Last Date Modified: 11/30/2025
Description:
Implementation of the Camera class and its movement logic
*/

#include "Camera.h"

/*
Constructs a camera with a starting position and default orientation

@param pos Initial world space position of the camera
@return None
*/
Camera::Camera(glm::vec3 pos)
    : position(pos),
      yaw(-90.0f),
      pitch(-20.0f),
      fov(45.0f)
{
}

/*
Computes the view matrix based on current yaw, pitch, and position

@param None
@return glm::mat4 View matrix for the current camera orientation
*/
glm::mat4 Camera::getViewMatrix() const
{
    glm::vec3 front;
    front.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
    front.y = sin(glm::radians(pitch));
    front.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));

    glm::vec3 center = position + glm::normalize(front);

    return glm::lookAt(position, center, glm::vec3(0.0f, 1.0f, 0.0f));
}

/*
Computes the perspective projection matrix using the camera field of view

@param aspect Aspect ratio of the framebuffer width over height
@return glm::mat4 Perspective projection matrix
*/
glm::mat4 Camera::getProjectionMatrix(float aspect) const
{
    return glm::perspective(glm::radians(fov), aspect, 0.1f, 100.0f);
}

/*
Reads keyboard input from GLFW and updates the camera position and orientation

@param window Pointer to the GLFW window for key state queries
@param dt Delta time in seconds since last frame
@return None
*/
void Camera::processInput(GLFWwindow* window, float dt)
{
    const float moveSpeed = 5.0f;
    const float rotSpeed = 60.0f;

    // Move camera in world space using WASD and QE
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
    {
        position.z -= moveSpeed * dt;
    }
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
    {
        position.z += moveSpeed * dt;
    }
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
    {
        position.x -= moveSpeed * dt;
    }
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
    {
        position.x += moveSpeed * dt;
    }
    if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS)
    {
        position.y -= moveSpeed * dt;
    }
    if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS)
    {
        position.y += moveSpeed * dt;
    }

    // Rotate camera with arrow keys
    if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS)
    {
        yaw -= rotSpeed * dt;
    }
    if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS)
    {
        yaw += rotSpeed * dt;
    }
    if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS)
    {
        pitch += rotSpeed * dt;
    }
    if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS)
    {
        pitch -= rotSpeed * dt;
    }

    // Clamp pitch to avoid gimbal lock
    if (pitch > 89.0f)
    {
        pitch = 89.0f;
    }
    if (pitch < -89.0f)
    {
        pitch = -89.0f;
    }
}
