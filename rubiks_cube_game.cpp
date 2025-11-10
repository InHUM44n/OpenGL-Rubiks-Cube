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
        if ((cursorDifferenceX > 0.0f || cursorDifferenceY > 0.0f) && selectedCubelet != "")
        {
            deselectCubelet(selectedCubelet);
        }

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
    std::vector<glm::vec3> cubeFaceNormalsTransformed = cubeFaceNormals;
    // rotate cubeFaceNormals to align with Object
    glm::quat cubeRotation = world.getObject("Rubiks Cube").getRotation();
    for (auto& n : cubeFaceNormalsTransformed)
        n = cubeRotation * n;
    // Cube is always at (0,0,0), so just use camera position
    glm::vec3 cubeToCamera = glm::normalize(world.getCamera().getPosition());
    // greatest dot product of normal = face pointing toward camera
    float biggestDot = -1.0f;
    visibleFaceIndex = -1;
    for (int i = 0; i < cubeFaceNormalsTransformed.size(); ++i)
    {
        if (glm::dot(cubeFaceNormalsTransformed[i], cubeToCamera) > biggestDot)
        {
            biggestDot = glm::dot(cubeFaceNormalsTransformed[i], cubeToCamera);
            visibleFaceIndex = i+1;
            visibleFaceNormal = cubeFaceNormalsTransformed[i];
        }
    }
    // Debug
    // std::cout << "visible Face: " << visibleFaceIndex << std::endl;

    // rotation Animation
    if (isRotating)
    {
        double currentTime = glfwGetTime();
        double timeSpentOnAnimation = currentTime - rotationStartTime;
        if (timeSpentOnAnimation < ROTATION_DURATION)
        {
            // interpolate cubelet rotation
            for (LivingObject*& cubelet : rotatingCubelets)
            {
                cubelet->setRotation(glm::normalize(glm::lerp(rotationStart[cubelet], rotationEnd[cubelet], static_cast<float>(timeSpentOnAnimation/ROTATION_DURATION))));
                glm::vec3 position;
                if (glm::distance(positionStart[cubelet], positionEnd[cubelet]) > 0.01f)
                {
                    if (rotationAxis == 'x')
                    {
                        glm::vec2 start2D = glm::vec2(positionStart[cubelet].y, positionStart[cubelet].z);
                        glm::vec2 end2D = glm::vec2(positionEnd[cubelet].y, positionEnd[cubelet].z);
                        glm::vec2 lerp2D = glm::normalize(glm::mix(start2D, end2D, static_cast<float>(timeSpentOnAnimation / ROTATION_DURATION)));
                        lerp2D = distanceFromAxis[cubelet] * lerp2D;
                        position = glm::vec3(positionStart[cubelet].x, lerp2D.x, lerp2D.y);
                    }
                    else if (rotationAxis == 'y')
                    {
                        glm::vec2 start2D = glm::vec2(positionStart[cubelet].x, positionStart[cubelet].z);
                        glm::vec2 end2D = glm::vec2(positionEnd[cubelet].x, positionEnd[cubelet].z);
                        glm::vec2 lerp2D = glm::normalize(glm::mix(start2D, end2D, static_cast<float>(timeSpentOnAnimation / ROTATION_DURATION)));
                        lerp2D = distanceFromAxis[cubelet] * lerp2D;
                        position = glm::vec3(lerp2D.x, positionStart[cubelet].y, lerp2D.y);
                    }
                    else
                    {
                        glm::vec2 start2D = glm::vec2(positionStart[cubelet].x, positionStart[cubelet].y);
                        glm::vec2 end2D = glm::vec2(positionEnd[cubelet].x, positionEnd[cubelet].y);
                        glm::vec2 lerp2D = glm::normalize(glm::mix(start2D, end2D, static_cast<float>(timeSpentOnAnimation / ROTATION_DURATION)));
                        lerp2D = distanceFromAxis[cubelet] * lerp2D;
                        position = glm::vec3(lerp2D.x, lerp2D.y, positionStart[cubelet].z);
                    }
                }
                else
                    position = positionEnd[cubelet];
                
                cubelet->setPosition(position);
            }
        }
        else
        {
            for (LivingObject*& cubelet : rotatingCubelets)
            {
                cubelet->setRotation(rotationEnd[cubelet]);
                cubelet->setPosition(positionEnd[cubelet]);
            }
            isRotating = false;
            rotatingCubelets.clear();
            rotationStart.clear();
            rotationEnd.clear();
            positionStart.clear();
            positionEnd.clear();
            distanceFromAxis.clear();
            refreshCubelets();
            cubeletsToRefresh.clear();
            selectCubelet(rememberSelectedCubelet);
        } 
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
    GLuint modelLoc = glGetUniformLocation(shader, "uModel");
    GLuint normalMatrixLoc = glGetUniformLocation(shader, "uNormalMatrix");
    GLuint lightPosLoc = glGetUniformLocation(shader, "uLightPos");
    GLuint viewPosLoc = glGetUniformLocation(shader, "uViewPos");
    GLuint lightColorLoc = glGetUniformLocation(shader, "uLightColor");
    GLuint objectColorLoc = glGetUniformLocation(shader, "uObjectColor");
    GLuint mvpLoc = glGetUniformLocation(shader, "uMVP");
    
    glm::vec3 lightPos = glm::vec3(3.0f, -1.0f, 2.0f);
    glm::vec3 lightColor = glm::vec3(1.0f, 0.9f, 0.8f);
    glm::vec3 viewPos = camera->getPosition();
    
    glUniform3fv(lightPosLoc, 1, glm::value_ptr(lightPos));
    glUniform3fv(lightColorLoc, 1, glm::value_ptr(lightColor));
    glUniform3fv(viewPosLoc, 1, glm::value_ptr(viewPos));

    for (auto& pair : getWorld().getObjects())
    {
        renderObjectsRecursively(aspectRatio, pair.second, viewProjection, mvpLoc, modelLoc, normalMatrixLoc);
    }
    GLenum error = glGetError();
    if (error != GL_NO_ERROR)
        std::cout << "OpenGL Error: " << error << std::endl;
}

void RubiksCubeGame::renderObjectsRecursively(const float& aspectRatio, const std::unique_ptr<LivingObject>& object, const glm::mat4& viewProjection, const GLuint& mvpLoc, const GLuint& modelLoc, const GLuint& normalMatrixLoc) const
{
    GLsizei vertCount = static_cast<GLsizei>(object->getModel().getVerts().size() / 8);

    // don't bother drawing empties
    if (vertCount > 0)
    {
        glm::mat4 model = glm::translate(glm::mat4(1.0f), object->getWorldPosition());
        model *= glm::mat4_cast(object->getWorldRotation());
        glm::mat4 modelViewProjection = viewProjection * model;

        glUniformMatrix4fv(mvpLoc, 1, GL_FALSE, glm::value_ptr(modelViewProjection));
        
        glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
        glm::mat4 normalMatrix = glm::transpose(glm::inverse(model));
        glUniformMatrix4fv(normalMatrixLoc, 1, GL_FALSE, glm::value_ptr(normalMatrix));

        object->getModel().bind();
        glDrawArrays(GL_TRIANGLES, 0, vertCount);
        object->getModel().unbind();
    }

    for (auto& childPair : object->getChildren())
    {
        renderObjectsRecursively(aspectRatio, childPair.second, viewProjection, mvpLoc, modelLoc, normalMatrixLoc);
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
        bool setNewSelection = false;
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
                if (selectedCubelet != "" && !isRotating)
                    rotate(Direction::Up);
                break;
            case GLFW_KEY_DOWN:
                if (selectedCubelet != "" && !isRotating)
                    rotate(Direction::Down);
                break;
            case GLFW_KEY_LEFT:
                if (selectedCubelet != "" && !isRotating)
                    rotate(Direction::Left);
                break;
            case GLFW_KEY_RIGHT:
                if (selectedCubelet != "" && !isRotating)
                    rotate(Direction::Right);
                break;
        }
        if (setNewSelection == true)
        {
            if (selectedCubelet != "")
                deselectCubelet(selectedCubelet);
            selectCubelet(newSelection);
        }
    }
}

std::string RubiksCubeGame::getCubeletFromKeyPad(const int& x, const int& y)
{
    glm::vec3 cameraPointAt = world.getCamera().getPointingDirection();
    glm::vec3 cameraRight = glm::cross(cameraPointAt, World::Up);
    glm::vec3 cameraUp = glm::cross(cameraRight, cameraPointAt);
    glm::vec3 cubeToCameraDirection = glm::normalize(world.getCamera().getPosition());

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
    rotationSteps = static_cast<int>(round(rotationAngle / 90.0f)) % 4;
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

void RubiksCubeGame::rotate(const Direction& rotationDirection)
{
    // Debug
    rememberSelectedCubelet = selectedCubelet;
    std::cout << "Visible face: " << visibleFaceIndex << std::endl;
    std::cout << "Selected Cubelet: " << selectedCubelet << std::endl;
    std::cout << "Rotation Steps: " << rotationSteps << std::endl;
    std::cout << "This Face's Normal Vector: " << glm::to_string(cubeFaceNormals[visibleFaceIndex-1]) << std::endl;
    std::cout << "This Face's \"Up\" Vector: " << glm::to_string(localUp[static_cast<Face>(visibleFaceIndex)]) << std::endl;
    glm::quat rotationQuat = glm::angleAxis(glm::radians(-90.0f * (rotationSteps+static_cast<int>(rotationDirection))), cubeFaceNormals[visibleFaceIndex - 1]);
    glm::vec3 rotatingTowardsVector = rotationQuat * localUp[static_cast<Face>(visibleFaceIndex)];
    std::cout << "Rotated Up Vector: " << glm::to_string(rotatingTowardsVector) << std::endl;
    std::cout << "Rotating in camera space: " << directionStrings[rotationDirection] << std::endl;
    std::cout << "Rotating in local space towards: " << glm::to_string(rotatingTowardsVector) << std::endl;

    std::vector<LivingObject*> cubeletsToRotate;
    glm::vec3 rotateAround = glm::cross(rotatingTowardsVector, cubeFaceNormals[visibleFaceIndex-1]);
    std::cout << "rotating around: " << glm::to_string(rotateAround) << std::endl;
    if (rotateAround.x > .9f || rotateAround.x < -.9f)
    {
        // rotate around X-Axis
        rotationAxis = 'x';
        for (int i=0; i<3; i++)
            for (int j=0;j<3;j++)
            {
                LivingObject* currentCube = &world.getObject("Rubiks Cube").getChild(std::string("cube")+selectedCubelet[4]+std::to_string(i)+std::to_string(j));
                cubeletsToRefresh.push_back(std::string("cube") + selectedCubelet[4] + std::to_string(i) + std::to_string(j));
                cubeletsToRotate.push_back(currentCube);
                rotationStart[currentCube] = currentCube->getRotation();
                rotationEnd[currentCube] = glm::angleAxis(glm::radians(-90.0f), rotateAround) * rotationStart[currentCube];
                positionStart[currentCube] = currentCube->getPosition();
                positionEnd[currentCube] = glm::angleAxis(glm::radians(-90.0f), rotateAround) * positionStart[currentCube];
                distanceFromAxis[currentCube] = glm::distance(glm::vec3(currentCube->getPosition().x, 0.0f, 0.0f), currentCube->getPosition());
            }
    }
    else if (rotateAround.y > 0.9f || rotateAround.y < -.9f)
    {
        // rotate around Y-Axis
        rotationAxis = 'y';
        for (int i=0; i<3; i++)
            for (int j=0;j<3;j++)
            {
                LivingObject* currentCube = &world.getObject("Rubiks Cube").getChild(std::string("cube")+std::to_string(i)+selectedCubelet[5]+std::to_string(j));
                cubeletsToRefresh.push_back(std::string("cube")+std::to_string(i)+selectedCubelet[5]+std::to_string(j));
                cubeletsToRotate.push_back(currentCube);
                rotationStart[currentCube] = currentCube->getRotation();
                rotationEnd[currentCube] = glm::angleAxis(glm::radians(-90.0f), rotateAround) * rotationStart[currentCube];
                positionStart[currentCube] = currentCube->getPosition();
                positionEnd[currentCube] = glm::angleAxis(glm::radians(-90.0f), rotateAround) * positionStart[currentCube];
                distanceFromAxis[currentCube] = glm::distance(glm::vec3(0.0f, currentCube->getPosition().y, 0.0f), currentCube->getPosition());
            }
    }
    else
    {
        //rotate around Z-Axis
        rotationAxis = 'z';
        for (int i=0; i<3; i++)
            for (int j=0;j<3;j++)
            {
                LivingObject* currentCube = &world.getObject("Rubiks Cube").getChild(std::string("cube")+std::to_string(i)+std::to_string(j)+selectedCubelet[6]);
                cubeletsToRefresh.push_back(std::string("cube") + std::to_string(i) + std::to_string(j) + selectedCubelet[6]);
                cubeletsToRotate.push_back(currentCube);
                rotationStart[currentCube] = currentCube->getRotation();
                rotationEnd[currentCube] = glm::angleAxis(glm::radians(-90.0f), rotateAround) * rotationStart[currentCube];
                positionStart[currentCube] = currentCube->getPosition();
                positionEnd[currentCube] = glm::angleAxis(glm::radians(-90.0f), rotateAround) * positionStart[currentCube];
                distanceFromAxis[currentCube] = glm::distance(glm::vec3(0.0f, 0.0f, currentCube->getPosition().z), currentCube->getPosition());
            }
    }
    
    //this might go wrong
    deselectCubelet(selectedCubelet);
    isRotating = true;
    rotationStartTime = glfwGetTime();
    rotatingCubelets = cubeletsToRotate;
}

void RubiksCubeGame::refreshCubelets()
{
    LivingObject* rubiksCube = &world.getObject("Rubiks Cube");
    std::unique_ptr<LivingObject> temporaryContainer = std::make_unique<LivingObject>(std::make_unique<Empty>());
    for (std::string& cubeletName : cubeletsToRefresh)
    {
        std::unique_ptr<LivingObject> newCubelet = rubiksCube->moveChild(cubeletName);
        int x,y,z;
        x = newCubelet->getPosition().x > 0.1f ? 2 : (newCubelet->getPosition().x > -0.1f) ? 1 : 0;
        y = newCubelet->getPosition().y > 0.1f ? 2 : (newCubelet->getPosition().y > -0.1f) ? 1 : 0;
        z = newCubelet->getPosition().z > 0.1f ? 2 : (newCubelet->getPosition().z > -0.1f) ? 1 : 0;
        std::string newCubeletName = std::string("cube")+std::to_string(x)+std::to_string(y)+std::to_string(z);
        temporaryContainer->addChild(newCubeletName, std::move(newCubelet));
        //std::cout << "cubelet " << cubeletName << " moved to "<< newCubeletName << " because it moved to " << glm::to_string(temporaryContainer->getChild(newCubeletName).getPosition()) << std::endl;
    }
    std::vector<std::string> newChildNames;
    for (auto& child : temporaryContainer->getChildren())
    {
        newChildNames.push_back(child.first);
    }
    for (auto& name : newChildNames)
    {
        std::unique_ptr<LivingObject> extractedContainerCubelet = temporaryContainer->moveChild(name);
        rubiksCube->addChild(name, std::move(extractedContainerCubelet));
    }
}

void RubiksCubeGame::selectCubelet(const std::string& newSelection)
{
    std::unique_ptr<LivingObject> selectionHighlightObj = std::make_unique<LivingObject>(std::make_unique<Cube>(7 / 18.0f));
    selectionHighlightObj->getModel().setTexture(yellowHighlightTexture);
    world.getObject("Rubiks Cube").getChild(newSelection).addChild("highlight", std::move(selectionHighlightObj));
    selectedCubelet = newSelection;
}