# Building

> [!tip]
> On Windows, it is recommended to use Git Bash, instead of the built-in PowerShell. \

> [!important]
> CMake and Git are required for building.

## Cloning the Repository

    git clone https://gitlab.rob.vodka/InHUM44n/ogl-rubiks-cube

## Inserting External Resources

Create a folder called ExternalResources

    mkdir ogl-rubiks-cube/ExternalResources

### glfw

### glew

### glm

### stb

### PortAudio

https://files.portaudio.com/download.html

Download the latest stable release, extract it and move the portaudio folder into ExternalResources

### dr_wav (wav file loader)

https://github.com/mackron/dr_libs/blob/master/dr_wav.h

create a folder "dr_libs" inside ExternalResources.

    mkdir ogl-rubiks-cube/ExternalResources/dr_libs

Insert dr_wav.h into this folder.

## Running the build process

    cd ogl-rubiks-cube
    cmake -S . -B build
    cmake --build "build"
    
## Running the program

### Linux

    build/bin/OGLRubiksCube

### Windows

    build\bin\OGLRubiksCube.exe

# Attributions

## rotation Sound effect

https://freesound.org/people/florian_reinke/sounds/63532/

## Rubik's Cube texture + ShaderUtil

https://www.hochschule-trier.de/informatik/christoph-luerig/page