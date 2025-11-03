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
    yellowHighlightTexture->loadFromFile("textures/HighlightYellow.png");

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

    // set Key Callback
    glfwSetKeyCallback(getWindow(), staticKeyCallback);

    shader = ShaderUtil::CreateShaderProgram("shaders/shader.vert", "shaders/shader.frag");
}

void RubiksCubeGame::Initialize(GLFWwindow* window)
{
    this->setWindow(window);
    glfwSetWindowUserPointer(window, this);
    Initialize();
}

void RubiksCubeGame::rotate(std::vector<std::unique_ptr<LivingObject>*> cubeletsToRotate, const glm::vec3& rotationDirection)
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
    double cursorDifferenceX = currentCursorPosition[0] - lastCursorPosition[0];
    double cursorDifferenceY = currentCursorPosition[1] - lastCursorPosition[1];
    if ((cursorDifferenceX > 0.0f || cursorDifferenceY > 0.0f) && hoveredCubelet != "")
    {
        // code for mouse cube highlighting
    }
    // Cube rotation
    if (glfwGetMouseButton(getWindow(), GLFW_MOUSE_BUTTON_RIGHT) == GLFW_PRESS)
    {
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
    // rotate cubeFaceNormals to align with Object
    glm::quat cubeRotation = world.getObject("Rubiks Cube").getRotation();
    for (auto& n : cubeFaceNormals)
        n = cubeRotation * n;
    // Cube is always at (0,0,0), so just use camera position
    glm::vec3 cubeToCamera = glm::normalize(world.getCamera().getPosition());
    // greatest dot product of normal = face pointing toward camera
    float biggestDot = -1.0f;
    visibleFaceIndex = -1;
    for (int i = 0; i < cubeFaceNormals.size(); ++i)
    {
        if (glm::dot(cubeFaceNormals[i], cubeToCamera) > biggestDot)
        {
            biggestDot = glm::dot(cubeFaceNormals[i], cubeToCamera);
            visibleFaceIndex = i+1;
            visibleFaceNormal = cubeFaceNormals[i];
        }
    }
    // Debug
    // std::cout << "visible Face: " << visibleFaceIndex << std::endl;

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
    selectedCubelet = "";
}

void RubiksCubeGame::staticKeyCallback(GLFWwindow* window, int key, int scancode, int action, int mods)
{
    RubiksCubeGame* instance = static_cast<RubiksCubeGame*>(glfwGetWindowUserPointer(window));
    if (instance)
    {
        instance->keyCallback(key, scancode, action, mods);
    }
    else
        std::cout << "no instance of RubiksCubeGame found" << std::endl;
}

void RubiksCubeGame::keyCallback(int key, int scancode, int action, int mods)
{
    if (action == GLFW_PRESS)
    {
        std::string newSelection;
        glm::vec3 rotationDirection;
        bool setNewSelection = false, startRotation=false;
        switch (key)
        {
            case GLFW_KEY_KP_1:
                setNewSelection = true;
                newSelection = getCubeletFromKeyPad(0, 0);
                break;
            case GLFW_KEY_KP_2:
                setNewSelection = true;
                newSelection = getCubeletFromKeyPad(1, 0);
                break;
            case GLFW_KEY_KP_3:
                setNewSelection = true;
                newSelection = getCubeletFromKeyPad(2, 0);
                break;
            case GLFW_KEY_KP_4:
                setNewSelection = true;
                newSelection = getCubeletFromKeyPad(0, 1);
                break;
            case GLFW_KEY_KP_5:
                setNewSelection = true;
                newSelection = getCubeletFromKeyPad(1, 1);
                break;
            case GLFW_KEY_KP_6:
                setNewSelection = true;
                newSelection = getCubeletFromKeyPad(2, 1);
                break;
            case GLFW_KEY_KP_7:
                setNewSelection = true;
                newSelection = getCubeletFromKeyPad(0, 2);
                break;
            case GLFW_KEY_KP_8:
                setNewSelection = true;
                newSelection = getCubeletFromKeyPad(1, 2);
                break;
            case GLFW_KEY_KP_9:
                setNewSelection = true;
                newSelection = getCubeletFromKeyPad(2, 2);
                break;
            case GLFW_KEY_UP:
                glm::vec3 cameraRight = glm::cross(world.getCamera().getPointingDirection(), World::Up);
                rotationDirection = glm::cross(world.getCamera().getPointingDirection(), cameraRight);
                startRotation=true;
                break;
            case GLFW_KEY_DOWN:
                cameraRight = glm::cross(world.getCamera().getPointingDirection(), World::Up);
                glm::vec3 cameraUp = glm::cross(world.getCamera().getPointingDirection(), cameraRight);
                rotationDirection = -cameraUp;
                startRotation=true;
                break;
            case GLFW_KEY_LEFT:
                cameraRight = glm::cross(world.getCamera().getPointingDirection(), World::Up);
                rotationDirection = -cameraRight;
                startRotation=true;
                break;
            case GLFW_KEY_RIGHT:
                rotationDirection = glm::cross(world.getCamera().getPointingDirection(), World::Up);
                startRotation=true;
                break;
        }
        if (setNewSelection == true)
        {
            if (selectedCubelet != "")
                deselectCubelet(selectedCubelet);
            std::unique_ptr<LivingObject> selectionHighlightObj = std::make_unique<LivingObject>(std::make_unique<Cube>(7/18.0f));
            selectionHighlightObj->getModel().setTexture(yellowHighlightTexture);
            world.getObject("Rubiks Cube").getChild(newSelection).addChild("highlight", std::move(selectionHighlightObj));
            selectedCubelet = newSelection;
        }
        if (startRotation == true)
        {
            if (selectedCubelet != "")
            {
                std::vector<std::unique_ptr<LivingObject>*> cubeletsToRotate;
                std::cout << selectedCubelet[4] << std::endl;
                rotate(cubeletsToRotate, rotationDirection);
            }
        }
    }
}

std::string RubiksCubeGame::getCubeletFromKeyPad(const int& x, const int& y)
{
    glm::vec3 cameraPointAt = world.getCamera().getPointingDirection();
    glm::vec3 cameraRight = glm::cross(cameraPointAt, World::Up);
    glm::vec3 cameraUp = glm::cross(cameraRight, cameraPointAt);
    glm::vec3 cubeToCameraDirection = glm::normalize(world.getCamera().getPosition());

    std::vector<glm::vec3> cubeFaceNormals =
    {
        { 0, 0, 1 },  // +Z: Face 1
        { 0, 1, 0 },  // +Y: Face 2
        { 1, 0, 0 },  // +X: Face 3
        { 0, 0,-1 },  // -Z: Face 4
        { 0,-1, 0 },  // -Y: Face 5
        {-1, 0, 0 }   // -X: Face 6
    };
    // reference "up" vector for each face
    std::map<Face, glm::vec3> localUp = {
        { Face::Top, glm::vec3(1.0f, 0.0f, 0.0f) },
        { Face::Right, glm::vec3(0.0f, 0.0f, 1.0f) },
        { Face::Front, glm::vec3(0.0f, 0.0f, 1.0f) },
        { Face::Down, glm::vec3(1.0f, 0.0f, 0.0f) },
        { Face::Left, glm::vec3(0.0f, 0.0f, 1.0f) },
        { Face::Back, glm::vec3(0.0f, 0.0f, 1.0f) }
    };

    // determine rotation
    glm::vec3 faceNormalWorld = glm::normalize(world.getObject("Rubiks Cube").getRotation() * cubeFaceNormals[visibleFaceIndex-1]);
    //std::cout << "face normal: " << glm::to_string(faceNormalWorld) << std::endl;
    glm::vec3 referenceUpLocal = localUp[static_cast<Face>(visibleFaceIndex)];
    glm::vec3 referenceUpWorld = glm::normalize(world.getObject("Rubiks Cube").getRotation() * referenceUpLocal);
    //std::cout << "face reference up vector: " << glm::to_string(referenceUpWorld) << std::endl;
    glm::vec3 projectedCameraUp = cameraUp - glm::dot(cameraUp, faceNormalWorld) * faceNormalWorld;
    projectedCameraUp = glm::normalize(projectedCameraUp);
    //std::cout << "projected camera up: " << glm::to_string(projectedCameraUp) << std::endl;
    float rotationAngle = -glm::degrees(atan2(
        glm::dot(glm::cross(referenceUpWorld, projectedCameraUp), faceNormalWorld),
        glm::dot(referenceUpWorld, projectedCameraUp)
    ));
    //std::cout << "rotation: " << std::to_string(rotationAngle) << std::endl;
    int rotationSteps = static_cast<int>(round(rotationAngle / 90.0f)) % 4;
    if (rotationSteps < 0)
        rotationSteps+=4;
    //std::cout << std::to_string(rotationSteps) << std::endl;

    int rotatedX=x, rotatedY=y;
    //std::cout << "rotating ("+std::to_string(rotatedX)+","+std::to_string(rotatedY)+") around (1,1)" << std::endl;
    // rotate around (1,1)
    for (int remainingRotations=rotationSteps; remainingRotations>0; remainingRotations--)
    {
        switch(rotatedX)
        {
            case 0:
                switch(rotatedY)
                {
                    case 0:
                        rotatedY=2;
                        break;
                    case 1:
                        rotatedX=1;
                        rotatedY=2;
                        break;
                    case 2:
                        rotatedX=2;
                        break;
                }
                break;
            case 1:
                switch(rotatedY)
                {
                    case 0:
                        rotatedX=0;
                        rotatedY=1;
                        break;
                    case 1:
                        rotatedX=1;
                        rotatedY=1;
                        break;
                    case 2:
                        rotatedX=2;
                        rotatedY=1;
                        break;
                }
                break;
            case 2:
                switch(rotatedY)
                {
                    case 0:
                        rotatedX=0;
                        break;
                    case 1:
                        rotatedX=1;
                        rotatedY=0;
                        break;
                    case 2:
                        rotatedY=0;
                        break;
                }
                break;
        }
    }
    //std::cout << rotatedX << rotatedY << std::endl;


    switch(static_cast<Face>(visibleFaceIndex))
    {
        case Face::Front:
            return "cube2"+std::to_string(rotatedX)+std::to_string(rotatedY);
            break;
        case Face::Back:
            return "cube0"+std::to_string(-(rotatedX-2))+std::to_string(rotatedY);
            break;
        case Face::Top:
            return "cube"+std::to_string(rotatedY)+std::to_string(-(rotatedX-2))+"2";
            break;
        case Face::Down:
            return "cube"+std::to_string(rotatedY)+std::to_string(rotatedX)+"0";
            break;
        case Face::Left:
            return "cube"+std::to_string(rotatedX)+"0"+std::to_string(rotatedY);
            break;
        case Face::Right:
            return "cube"+std::to_string(-(rotatedX-2))+"2"+std::to_string(rotatedY);
            break;
        default:
            return "";
    }
}