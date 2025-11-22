cmake_minimum_required(VERSION 3.10)
project(OGLRubiksCube)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_POLICY_VERSION_MINIMUM 3.10)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")

include_directories(SYSTEM # SYSTEM disables compiler warnings for included libaries
    ${CMAKE_SOURCE_DIR}/ExternalResources/glew/include
    ${CMAKE_SOURCE_DIR}/ExternalResources/glfw/include
    ${CMAKE_SOURCE_DIR}/ExternalResources/glm
    ${CMAKE_SOURCE_DIR}/ExternalResources/stb
    ${CMAKE_SOURCE_DIR}/ExternalResources/portaudio/include
    ${CMAKE_SOURCE_DIR}/ExternalResources/dr_libs
)

add_subdirectory("ExternalResources/portaudio" "ExternalResources/portaudio_build" EXCLUDE_FROM_ALL)

# disable compiler warnings for portaudio
target_compile_options(portaudio PRIVATE -w)

# Platform-specific settings
if(WIN32)
    message(STATUS "Configuring for Windows")

    link_directories(
        ${CMAKE_SOURCE_DIR}/ExternalResources/glew/lib/Release/x64
        ${CMAKE_SOURCE_DIR}/ExternalResources/glfw/lib-vc2019
    )

    set(PLATFORM_LIBS
        opengl32
        glfw3
        glew32
    )

elseif(UNIX)
    message(STATUS "Configuring for Linux")

    link_directories(
        ${CMAKE_SOURCE_DIR}/ExternalResources/glfw/lib-linux
    )

    set(PLATFORM_LIBS
        GL
        glfw
        GLEW
        m
        pthread
    )
endif()

file(GLOB SRC_FILES "*.cpp")

# Copy shaders
add_custom_target(copy_shaders ALL
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    "${CMAKE_SOURCE_DIR}/shaders"
    "$<TARGET_FILE_DIR:OGLRubiksCube>/shaders"
)

# Copy textures
add_custom_target(copy_textures ALL
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    "${CMAKE_SOURCE_DIR}/textures"
    "$<TARGET_FILE_DIR:OGLRubiksCube>/textures"
)

# Copy sounds
add_custom_target(copy_sounds ALL
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    "${CMAKE_SOURCE_DIR}/sounds"
    "$<TARGET_FILE_DIR:OGLRubiksCube>/sounds"
)

add_executable(OGLRubiksCube ${SRC_FILES})

# Enable warnings cross-platform
if (MSVC)
    target_compile_options(OGLRubiksCube PRIVATE
        /W4            # High warnings
        /permissive-   # Stricter standard conformance
    )
else()
    target_compile_options(OGLRubiksCube PRIVATE
        -Wall          # All common warnings
        -Wpedantic     # Enforce strict ISO C++
        -Wconversion   # Warn about implicit type conversions
    )
endif()

target_link_libraries(OGLRubiksCube
    ${PLATFORM_LIBS}
    portaudio
)

# On Windows, we have to copy the dll files.
if(WIN32)
# Copy glfw3 dll
    add_custom_command(TARGET OGLRubiksCube POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${CMAKE_SOURCE_DIR}/ExternalResources/glew/bin/Release/x64/glew32.dll"
        "$<TARGET_FILE_DIR:OGLRubiksCube>")
    
# Copy portaudio dll
add_custom_command(TARGET OGLRubiksCube POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
    $<TARGET_FILE:portaudio>
    $<TARGET_FILE_DIR:OGLRubiksCube>
)

endif()