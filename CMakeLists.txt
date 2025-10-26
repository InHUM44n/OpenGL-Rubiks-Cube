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
    ${CMAKE_SOURCE_DIR}/ExternalResources/glfw/lib-linux  # Linux Builds
)

file(GLOB SRC_FILES "*.cpp")

file(GLOB SHADERS "*.vert" "*.frag")
add_custom_target(copy_shaders ALL
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    "${CMAKE_SOURCE_DIR}/shaders"
    "${CMAKE_BINARY_DIR}/shaders"
)

file(GLOB TEXTURES "*.jpg" "*.png")
add_custom_target(copy_textures ALL
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    "${CMAKE_SOURCE_DIR}/textures"
    "${CMAKE_BINARY_DIR}/textures"
)

add_executable(OGLRubiksCube ${SRC_FILES})

target_link_libraries(OGLRubiksCube
    GL
    glfw
    GLEW
    m
    pthread
)
