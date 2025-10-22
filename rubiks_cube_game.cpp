#include "rubiks_cube_game.h"

#include <memory>

#include "world.h"
#include "living_object.h"
#include "empty.h"
#include "cube.h"
#include "iostream"

void RubiksCube::Initialize()
{
    std::unique_ptr<LivingObject> empty = std::make_unique<LivingObject>(std::make_unique<Empty>());
    std::unique_ptr<LivingObject> cube = std::make_unique<LivingObject>(std::make_unique<Cube>(1.0f));
    world.addObject("empty", std::move(empty));
    world.getObject("empty").addChild("testCube", std::move(cube));

    world.removeObject("empty");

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
    glm::mat4 projection = glm::perspective(glm::radians(camera->getFov()), aspectRatio, camera->getNearPlane(), camera->getFarPlane());
    glm::mat4 viewProjection = projection * view;

    glUseProgram(shader);
    GLuint mvpLoc = glGetUniformLocation(shader, "uMVP");

    for (auto& pair : getWorld().getObjects())
    {
        renderObjectsRecursively(aspectRatio, pair.second, viewProjection, mvpLoc);
    }
    GLenum error = glGetError();
    if (error != GL_NO_ERROR)
        std::cout << "OpenGL Error: " << error << std::endl;
}

void RubiksCube::renderObjectsRecursively(const float& aspectRatio, const std::unique_ptr<LivingObject>& object, const glm::mat4& viewProjection, const GLuint& mvpLoc) const
{
    GLsizei vertCount = static_cast<GLsizei>(object->getModel().getVerts().size() / 3);

    // don't bother drawing empties
    if (vertCount > 0)
    {
        glm::mat4 model = glm::translate(glm::mat4(1.0f), object->getPosition());
        model *= glm::mat4_cast(object->getRotation());
        glm::mat4 modelViewProjection = viewProjection * model;

        glUniformMatrix4fv(mvpLoc, 1, GL_FALSE, glm::value_ptr(modelViewProjection));

        object->getModel().bind();
        glDrawArrays(GL_TRIANGLES, 0, vertCount);
        object->getModel().unbind();
    }

    for (auto& childPair : object->getChildren())
    {
        renderObjectsRecursively(aspectRatio, childPair.second, viewProjection, mvpLoc);
    }
}