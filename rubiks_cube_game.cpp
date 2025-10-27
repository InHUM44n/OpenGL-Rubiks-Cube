#include "rubiks_cube_game.h"

#include <memory>
#include <cmath>
#include <iostream>
#include <vector>

#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/string_cast.hpp>

#include "world.h"
#include "living_object.h"
#include "empty.h"
#include "rubiks_cube_part.h"
#include "cube.h"

void RubiksCubeGame::Initialize()
{
    world.getCamera().setPosition(glm::vec3(3.0f, 2.0f, 1.5f));
    world.getCamera().pointAt(glm::vec3(0.0f, 0.0f, 0.0f));

    // Shared Texture for all cubelets
    std::shared_ptr<Texture> rubiksTexture = std::make_shared<Texture>();
    rubiksTexture->loadFromFile("textures/Texture.jpg");
    std::shared_ptr<Texture> highlightTexture = std::make_shared<Texture>();
    highlightTexture->loadFromFile("textures/Highlight.png");
    std::shared_ptr<Texture> yellowHighlightTexture = std::make_shared<Texture>();
    highlightTexture->loadFromFile("textures/HighlightYellow");

    std::unique_ptr<LivingObject> rubiksCubeHandle = std::make_unique<LivingObject>(std::make_unique<Empty>());
    for (int x = 0; x < 3; ++x)
        for (int y = 0; y < 3; ++y)
            for (int z = 0; z < 3; ++z)
            {
                rubiksCubeHandle->addChild("cube"+std::to_string(x)+std::to_string(y)+std::to_string(z), std::make_unique<LivingObject>(std::make_unique<RubiksCubePart>(1.0f/3.0f)));
                rubiksCubeHandle->getChild("cube"+std::to_string(x)+std::to_string(y)+std::to_string(z)).setPosition(glm::vec3(static_cast<float>(x-1) * 2/3.f, static_cast<float>(y-1) * 2/3.f, static_cast<float>(z-1) * 2/3.f));
                rubiksCubeHandle->getChild("cube"+std::to_string(x)+std::to_string(y)+std::to_string(z)).getModel().setTexture(rubiksTexture);
            }
    /* DEBUG for highlighting functionality
    rubiksCubeHandle->getChild("cube222").addChild("highlight", std::make_unique<LivingObject>(std::make_unique<Cube>(13/36.f)));
    rubiksCubeHandle->getChild("cube222").getChild("highlight").getModel().setTexture(highlightTexture);
    rubiksCubeHandle->getChild("cube222").getChild("highlight").printDebug();*/
    
    world.addObject("Rubiks Cube", std::move(rubiksCubeHandle));

    shader = ShaderUtil::CreateShaderProgram("shaders/shader.vert", "shaders/shader.frag");
}

void RubiksCubeGame::rotate(Face facing, Selection selected, Direction direction)
{

}

void RubiksCubeGame::Update(const double& deltaTime)
{
    // for testing
    // world.getObject("Rubiks Cube").getChild("cube222").setRotation(glm::normalize(glm::quat(glm::vec3(0, 0, sin(glfwGetTime())))));
}

void RubiksCubeGame::ClearResources()
{

}

void RubiksCubeGame::Render(const float& aspectRatio)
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

void RubiksCubeGame::renderObjectsRecursively(const float& aspectRatio, const std::unique_ptr<LivingObject>& object, const glm::mat4& viewProjection, const GLuint& mvpLoc) const
{
    GLsizei vertCount = static_cast<GLsizei>(object->getModel().getVerts().size() / 5);

    // don't bother drawing empties
    if (vertCount > 0)
    {
        glm::mat4 model = glm::translate(glm::mat4(1.0f), object->getWorldPosition());
        model *= glm::mat4_cast(object->getWorldRotation());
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