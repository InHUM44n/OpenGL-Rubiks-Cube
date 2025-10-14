#pragma once

#include <GL/glew.h>

// so müssen wir kein include verwenden.
// funktioniert nur weil wir nur einen POINTER auf ein GLFWwindow brauchen.
struct GLFWwindow;

class GameInterface
{
public:
    virtual void Initialize() {}
    virtual void Initialize(GLFWwindow* window) {Initialize();}
    
    virtual void Update(double deltaTime) {}
    virtual void Render(float aspectRatio) {}
    
    virtual void ClearResources() {}
};