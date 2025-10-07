#include <GL/glew.h>
#include <GLFW/glfw3.h>

int main()
{
    // Window erstellen
    // Code basiert auf Spieleprogrammierung 1/Zettel 3
    if (!glfwInit())
        return -1;
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_DEBUG_CONTEXT, true);
    GLFWwindow* window = glfwCreateWindow(1024, 768, "Rubik's Cube", NULL, NULL);
    if (!window)
    {
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    
    glewExperimental = GL_TRUE;
    if (glewInit() != GLEW_OK)
        return -1;
    
    double lastTime = glfwGetTime();
    double timeDifference = 0.0f;
    while (!glfwWindowShouldClose(window))
    {
        glfwPollEvents();
        int screenWidth, screenHeight;
        glfwGetFramebufferSize(window, &screenWidth, &screenHeight);
        float aspectRatio = (float)screenWidth / (float)screenHeight;
        glViewport(0, 0, screenWidth, screenHeight);
        glEnable(GL_DEPTH_TEST);
        glDepthFunc(GL_LEQUAL);
        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        
        glfwSwapBuffers(window);
        
        double newTime = glfwGetTime();
        timeDifference = newTime - lastTime;
        lastTime = newTime;
        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
            glfwSetWindowShouldClose(window, GL_TRUE);
        
    }
    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}