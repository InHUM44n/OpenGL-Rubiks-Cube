#include "rubiks_cube_game.h"

#include <memory>

#include "world.h"
#include "living_object.h"
#include "empty.h"
#include "cube.h"
#include "iostream"

void RubiksCube::Initialize()
{
    std::unique_ptr<LivingObject> cube = std::make_unique<LivingObject>(std::make_unique<Cube>(1.0f));
    world.addObject("testCube", std::move(cube));
    
    shader = ShaderUtil::CreateShaderProgram("shaders/shader.vert", "shaders/shader.frag");
}

void RubiksCube::rotate(Face facing, Selection selected, Direction direction)
{
    
}

void RubiksCube::Update(const double& deltaTime)
{
    
}

void RubiksCube::ClearResources()
{
    
}

void RubiksCube::Render(const float& aspectRatio)
{
    Camera* camera = &getWorld().getCamera();
    glm::vec3 cameraForward = camera->getRotation() * glm::vec3(0, 0, -1);
    glm::vec3 cameraUp = camera->getRotation() * World::Up;
    glm::mat4 view = glm::lookAt(camera->getPosition(), camera->getPosition() + cameraForward, cameraUp);
    glm::mat4 projection = glm::perspective(glm::radians(camera->getFov()), aspectRatio, camera->getNearPlane(), camera-> getFarPlane());
    glm::mat4 viewProjection = projection * view;

    glUseProgram(shader);
    GLuint mvpLoc = glGetUniformLocation(shader, "uMVP");

    for (const auto& pair : getWorld().getObjects())
    {
        const auto& object = pair.second;
        glm::mat4 model = glm::translate(glm::mat4(1.0f), object->getPosition());
        model *= glm::mat4_cast(object->getRotation());
        glm::mat4 mvp = viewProjection * model;

        glUniformMatrix4fv(mvpLoc, 1, GL_FALSE, glm::value_ptr(mvp));
        
        GLsizei vertCount = static_cast<GLsizei>(object->getModel().getVerts().size() / 3);

        object->getModel().bind();
        glDrawArrays(GL_TRIANGLES, 0, vertCount);
        object->getModel().unbind();
    }
    GLenum error = glGetError();
    if (error != GL_NO_ERROR) {
        std::cout << "OpenGL Error: " << error << std::endl;
    }
}