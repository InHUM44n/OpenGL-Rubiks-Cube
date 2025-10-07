cmake_minimum_required(VERSION 3.10)
project(OGLRubiksCube)

set(CMAKE_CXX_STANDARD 17)

include_directories(
    ${CMAKE_SOURCE_DIR}/ExternalResources/glew/include
    ${CMAKE_SOURCE_DIR}/ExternalResources/glfw/include
    ${CMAKE_SOURCE_DIR}/ExternalResources/glm
    ${CMAKE_SOURCE_DIR}/ExternalResources/stb
)

link_directories(
    ${CMAKE_SOURCE_DIR}/ExternalResources/glew/lib/Release/x64
    ${CMAKE_SOURCE_DIR}/ExternalResources/glfw/lib-linux  # Use correct path on Linux
)

add_executable(OGLRubiksCube main.cpp)

target_link_libraries(OGLRubiksCube
    GL
    glfw
    GLEW
    m
    pthread
)
