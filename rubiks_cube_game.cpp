#include "rubiks_cube_game.h"

#include <memory>
#include <cmath>
#include <iostream>

#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/string_cast.hpp>

#include "world.h"
#include "living_object.h"
#include "empty.h"
#include "cube.h"

void RubiksCube::Initialize()
{
    std::unique_ptr<LivingObject> empty = std::make_unique<LivingObject>(std::make_unique<Empty>());
    std::unique_ptr<LivingObject> cube121 = std::make_unique<LivingObject>(std::make_unique<Cube>(1/3.f));
    std::unique_ptr<LivingObject> cube221 = std::make_unique<LivingObject>(std::make_unique<Cube>(1/3.f));
    std::unique_ptr<LivingObject> cube321 = std::make_unique<LivingObject>(std::make_unique<Cube>(1/3.f));
    world.addObject("empty", std::move(empty));
    world.getObject("empty").addChild("cube121", std::move(cube121));
    world.getObject("empty").addChild("cube221", std::move(cube221));
    world.getObject("empty").addChild("cube321", std::move(cube321));
    world.getObject("empty").getChild("cube121").setPosition(glm::vec3(-2/3.f, 0.0f, -2/3.0f));
    world.getObject("empty").getChild("cube221").setPosition(glm::vec3(0.0f, 0.0f, -2/3.0f));
    world.getObject("empty").getChild("cube321").setPosition(glm::vec3(2/3.f, 0.0f, -2/3.0f));

    world.removeObject("empty");

    shader = ShaderUtil::CreateShaderProgram("shaders/shader.vert", "shaders/shader.frag");
}

void RubiksCube::rotate(Face facing, Selection selected, Direction direction)
{

}

void RubiksCube::Update(const double& deltaTime)
{
    Camera* camera = &world.getCamera();
    camera->setPosition(glm::vec3(3.0f, 2.0f, 1.0f + (float) std::sin(glfwGetTime())));
    camera->pointAt(glm::vec3(0,0,0));
    camera->printDebug();
}

void RubiksCube::ClearResources()
{

}

void RubiksCube::Render(const float& aspectRatio)
{
    Camera* camera = &getWorld().getCamera();
    glm::mat4 rotation = glm::mat4_cast(glm::conjugate(camera->getRotation())); // inverse rotation
    glm::mat4 translation = glm::translate(glm::mat4(1.0f), -camera->getPosition());
    glm::mat4 view = rotation * translation;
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