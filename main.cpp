#include <GL/glew.h>
#include <GLFW/glfw3.h>

#include "model.h"
#include "cube.h"
#include "ShaderUtil.h"
#include "game_interface.h"
#include "rubiks_cube_game.h"

GameInterface* gUsedInterface;

// Collection of test programs

GLFWwindow* InitializeSystem()
{
    // Window erstellen
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_DEBUG_CONTEXT, true);
    GLFWwindow* window = glfwCreateWindow(1024, 768, "Rubik's Cube", NULL, NULL);
    glfwMakeContextCurrent(window);
    
    glewExperimental = GL_TRUE;
    glewInit();

    glEnable(GL_DEPTH_TEST);
    glDisable(GL_CULL_FACE);
    glDepthFunc(GL_LEQUAL);
    // nearest neighbor texture filtering
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    // 4xMSAA
    glfwWindowHint(GLFW_SAMPLES, 4);
    // enable alpha testing
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    
    return window;
}

void RunCoreLoop(GLFWwindow* window)
{
    double lastTime = glfwGetTime();
    double timeDifference = 0.0;
    while (!glfwWindowShouldClose(window))
    {
        glfwPollEvents();
        int screenWidth, screenHeight;
        glfwGetFramebufferSize(window, &screenWidth, &screenHeight);
        const float aspectRatio = static_cast<float>(screenWidth) / static_cast<float>(screenHeight);
        
        gUsedInterface->Update(timeDifference);
        
        glViewport(0, 0, screenWidth, screenHeight);
        // background color
        glClearColor(0.0f, 0.1f, 0.2f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        
        gUsedInterface->Render(aspectRatio);

        glfwSwapBuffers(window);

        double newTime = glfwGetTime();
        timeDifference = newTime - lastTime;
        lastTime = newTime;
        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
            glfwSetWindowShouldClose(window, GL_TRUE);
    }
}

void CleanUp(GLFWwindow* window)
{
    gUsedInterface->ClearResources();
    glfwDestroyWindow(window);
    glfwTerminate();
}

int main()
{
    RubiksCubeGame game;
    gUsedInterface = &game;
    GLFWwindow* window = InitializeSystem();
    
    gUsedInterface->Initialize();
    gUsedInterface->setWindow(window);
    
    RunCoreLoop(window);
    
    CleanUp(window);
    return 0;
}
