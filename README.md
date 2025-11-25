# Building

> [!tip]
> On Windows, I recommend using Git Bash, instead of the built-in PowerShell.

> [!important]
> CMake and Git are required.

## Cloning the Repository

    git clone https://gitlab.rob.vodka/InHUM44n/ogl-rubiks-cube

## Inserting External Resources

Create a folder called ExternalResources.

    mkdir ogl-rubiks-cube/ExternalResources

### glfw

https://www.glfw.org/download

Download the source package, extract it and move the glfw folder into ExternalResources.

### glew

https://glew.sourceforge.net/

Download the source, extract it and move the glew folder into ExternalResources.

### glm

https://github.com/g-truc/glm

Download the latest release, extract it and move the glm folder into ExternalResources.

### stb

https://github.com/nothings/stb/blob/master/stb_image.h

create a folder "stb" inside ExternalResources.

    mkdir ogl-rubiks-cube/ExternalResources/dr_libs

Download and insert stb_image.h into this folder.

### PortAudio

https://files.portaudio.com/download.html

Download the latest stable release, extract it and move the portaudio folder into ExternalResources.

### dr_wav (wav file loader)

https://github.com/mackron/dr_libs/blob/master/dr_wav.h

create a folder "dr_libs" inside ExternalResources.

    mkdir ogl-rubiks-cube/ExternalResources/dr_libs

Download and insert dr_wav.h into this folder.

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