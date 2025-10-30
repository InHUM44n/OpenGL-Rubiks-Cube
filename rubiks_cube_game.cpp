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
    rubiksTexture = std::make_shared<Texture>();
    rubiksTexture->loadFromFile("textures/Texture.jpg");
    highlightTexture = std::make_shared<Texture>();
    highlightTexture->loadFromFile("textures/Highlight.png");
    yellowHighlightTexture = std::make_shared<Texture>();
    highlightTexture->loadFromFile("textures/HighlightYellow.png");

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
    // debug transforms
    // world.getObject("Rubiks Cube").getChild("cube222").setRotation(glm::normalize(glm::quat(glm::vec3(0, 0, sin(glfwGetTime())))));
    // debug for cursor position
    // std::cout << "Cursor Position: " << lastCursorPosition[0] << ", " << lastCursorPosition[1] << std::endl;
    double currentCursorPosition[2];
    glfwGetCursorPos(getWindow(), &currentCursorPosition[0], &currentCursorPosition[1]);
    // Cube rotation
    if (glfwGetMouseButton(getWindow(), GLFW_MOUSE_BUTTON_RIGHT) == GLFW_PRESS)
    {
        double cursorDifferenceX = currentCursorPosition[0] - lastCursorPosition[0];
        double cursorDifferenceY = currentCursorPosition[1] - lastCursorPosition[1];
        if ((cursorDifferenceX > 0.0f || cursorDifferenceY > 0.0f) && lastSelected != "")
            deselectCubelet(lastSelected);
        int windowWidth, windowHeight;
        glfwGetFramebufferSize(getWindow(), &windowWidth, &windowHeight);

        double cursorDifferencePercentageX = cursorDifferenceX / (double)windowWidth;
        double cursorDifferencePercentageY = cursorDifferenceY / (double)windowHeight;

        glm::vec3 cameraLookAt = world.getCamera().getPointingDirection();
        glm::vec3 rightVector = glm::normalize(glm::cross(cameraLookAt, World::Up));
        glm::vec3 upVector = glm::normalize(glm::cross(rightVector, cameraLookAt));
        glm::vec3 rotationAngles = rotationFactor * (static_cast<float>(cursorDifferencePercentageY) * rightVector + static_cast<float>(cursorDifferencePercentageX) * upVector);
        /* DEBUG
        std::cout << "cursor Difference Percentage X: " << cursorDifferencePercentageX << std::endl;
        std::cout << "Cursor Difference Percentage Y: " << cursorDifferencePercentageY << std::endl;
        std::cout << "camera look at Vector: " << glm::to_string(cameraLookAt) << std::endl;
        std::cout << "right Vector: " << glm::to_string(rightVector) << std::endl;
        std::cout << "up Vector: " << glm::to_string(upVector) << std::endl;
        std::cout << "rotation Angles: " << glm::to_string(rotationAngles) << std::endl;*/
        world.getObject("Rubiks Cube").rotate(rotationAngles);
    }

    // looking at face detection
    std::vector<glm::vec3> cubeFaceNormals =
    {
        { 0, 0, 1 },  // +Z: Face 1
        { 0, 1, 0 },  // +Y: Face 2
        { 1, 0, 0 },  // +X: Face 3
        { 0, 0,-1 },  // -Z: Face 4
        { 0,-1, 0 },  // -Y: Face 5
        {-1, 0, 0 }   // -X: Face 6
    };
    // convert cubeFaceNormals to world space
    glm::quat cubeRotation = world.getObject("Rubiks Cube").getRotation();
    for (auto& n : cubeFaceNormals)
        n = cubeRotation * n;
    // Cube is always at (0,0,0)
    glm::vec3 cubeToCamera = glm::normalize(world.getCamera().getPosition());
    // greatest dot product of normal = face pointing toward camera
    float biggestDot = -1.0f;
    int visibleFaceIndex = -1;
    for (int i = 0; i < cubeFaceNormals.size(); ++i)
    {
        if (glm::dot(cubeFaceNormals[i], cubeToCamera) > biggestDot)
        {
            biggestDot = glm::dot(cubeFaceNormals[i], cubeToCamera);
            visibleFaceIndex = i+1;
        }
    }
    // Debug
    // std::cout << "visible Face: " << visibleFaceIndex << std::endl;
    
    if (glfwGetKey(getWindow(), GLFW_KEY_KP_5) == GLFW_PRESS)
    {
        if (lastSelected != "")
        {
            deselectCubelet(lastSelected);
        }
        //testing
        std::unique_ptr<LivingObject> highlight = std::make_unique<LivingObject>(std::make_unique<Cube>(7/18.0f));
        highlight->getModel().setTexture(highlightTexture);
        world.getObject("Rubiks Cube").getChild("cube211").addChild("highlight", std::move(highlight));
    }

    lastCursorPosition[0] = currentCursorPosition[0];
    lastCursorPosition[1] = currentCursorPosition[1];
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

void RubiksCubeGame::deselectCubelet(const std::string& cubelet)
{
    world.getObject("Rubiks Cube").getChild(cubelet).removeChild("highlight");
    lastSelected = "";
}