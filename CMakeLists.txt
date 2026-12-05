cmake_minimum_required(VERSION 3.20)

project(gravity LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# GLFW
add_subdirectory(external/glfw-3.5.1)

# GLAD
add_library(glad STATIC
    external/glad/src/glad.c
)

target_include_directories(glad PUBLIC
    external/glad/include
)

# GLM
add_library(glm INTERFACE)

target_include_directories(glm INTERFACE
    external/glm
)

# OpenGL
find_package(OpenGL REQUIRED)

# Executable
add_executable(${PROJECT_NAME}
    src/main.cpp
    src/renderer/Shader.cpp
    src/renderer/Cube.cpp
    src/renderer/Camera.cpp
    src/physics/Body.h
    src/physics/Gravity.cpp
)

target_link_libraries(${PROJECT_NAME} PRIVATE
    glfw
    glad
    glm
    OpenGL::GL
)
