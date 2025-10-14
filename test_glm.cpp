#include "test_glm.h"

#include <glm/glm.hpp>
#include <glm/ext.hpp>

void TestGlm::Initialize()
{
    glm::mat4 test = glm::mat4(1.0f);
    
    glm::mat4 second = glm::rotate(test, glm::radians(90.0f), glm::vec3(1.0f, 0.0f, 0.0f));
    
    glm::mat4 third = glm::translate(test, glm::vec3(1.0f, 0.0f, 0.0f));
    
    glm::mat4 combo = second * third;
    
    glm::mat4 look = glm::lookAt(glm::vec3(0.0f, 0.0f, -1.0f), glm::vec3(0.0f), glm::vec3(0.0f, 1.0f, 0.0f));
    
    glm::mat4 perspective = glm::perspective(glm::radians(45.0f), 1.0f, 0.1f, 10.0f);
    
    glm::mat4 totalMat = perspective * look * combo;
}

void TestGlm::Update(double deltaTime)
{
    int bla=0;
}

void TestGlm::ClearResources()
{
    
}