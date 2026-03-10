cmake_minimum_required(VERSION 3.10)
project(FinalProject)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Source file for your project
add_executable(FinalProject
    src/main.cpp
    src/Timer.cpp
    src/Camera.cpp
    src/Emitter.cpp
    src/Renderer.cpp
)


# Include paths (same as tutorial)
include_directories(
    ${CMAKE_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}/glm
    ${CMAKE_SOURCE_DIR}/common
    ${CMAKE_SOURCE_DIR}/GL
    ${CMAKE_SOURCE_DIR}/GLFW
)

# Find OpenGL
find_package(OpenGL REQUIRED)

# GLEW (from GL/)
find_package(GLEW REQUIRED)

# GLFW (from GLFW/)
find_package(glfw3 REQUIRED)

# Link libraries
if (APPLE)
    target_link_libraries(FinalProject PRIVATE
        OpenGL::GL
        GLEW::GLEW
        glfw
    )
elseif (UNIX)
    target_link_libraries(FinalProject PRIVATE
        OpenGL::GL
        GLEW::GLEW
        glfw
        dl
        pthread
        X11
        Xrandr
        Xi
    )
elseif (WIN32)
    target_link_libraries(FinalProject PRIVATE
        OpenGL::GL
        GLEW::GLEW
        glfw
        opengl32
    )
endif()
