#pragma once

#include <GL/glew.h>

// so müssen wir kein include verwenden.
// funktioniert nur weil wir nur einen POINTER auf ein GLFWwindow brauchen.
struct GLFWwindow;

class GameInterface
{
public:
    virtual void Initialize() {}
    virtual void Initialize(GLFWwindow* window) {Initialize(); this->window=window;}
    
    virtual void Update(const double& deltaTime) {}
    virtual void Render(const float& aspectRatio) {}
    
    virtual void ClearResources() {}

    virtual void setWindow(GLFWwindow* window) {this->window = window;}
    GLFWwindow* getWindow() {return window;}
private:
    GLFWwindow* window;
};