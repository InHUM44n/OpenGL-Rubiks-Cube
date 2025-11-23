#include "rubiks_cube_game.h"

#include <memory>
#include <cmath>
#include <iostream>
#include <vector>
#include <thread>

#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/string_cast.hpp>

#include "world.h"
#include "living_object.h"
#include "empty.h"
#include "rubiks_cube_part.h"
#include "cube.h"
#include "keypadRotation.h"
#include "sound.h"

void RubiksCubeGame::Initialize()
{
    world.getCamera().setPosition(glm::vec3(3.0f, 2.0f, 1.5f));
    world.getCamera().pointAt(glm::vec3(0.0f, 0.0f, 0.0f));

    // Shared Texture for all cubelets
    rubiksTexture = std::make_shared<Texture>();
    rubiksTexture->loadFromFile("textures/Texture.jpg");
    // highlight for mouse hover
    highlightTexture = std::make_shared<Texture>();
    highlightTexture->loadFromFile("textures/Highlight.png");
    // yellow Highlight for selection
    yellowHighlightTexture = std::make_shared<Texture>();
    yellowHighlightTexture->loadFromFile("textures/HighlightYellow.png");

    // The Livingobject rubiksCubeHandle is the Parent of all cubelets in the inheritance tree.
    std::unique_ptr<LivingObject> rubiksCubeHandle = std::make_unique<LivingObject>(std::make_unique<Empty>());
    // add cubelets to the handle, set their Position relative to the handle and set their texture.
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
    
    // add cube to the world
    world.addObject("Rubiks Cube", std::move(rubiksCubeHandle));

    // set Key Callback
    glfwSetKeyCallback(window, staticKeyCallback);
    glfwSetMouseButtonCallback(window, staticMouseCallback);

    // load shader files
    shader = ShaderUtil::CreateShaderProgram("shaders/shader.vert", "shaders/shader.frag");
}

// initialize with window pointer to access that window later
void RubiksCubeGame::Initialize(GLFWwindow* window)
{
    this->window = window;
    glfwSetWindowUserPointer(window, this);
    this->Initialize();
}

void RubiksCubeGame::Update(const double& deltaTime)
{
    // DEBUG transforms
    // world.getObject("Rubiks Cube").getChild("cube222").setRotation(glm::normalize(glm::quat(glm::vec3(0, 0, sin(glfwGetTime())))));
    // DEBUG cursor position
    // std::cout << "Cursor Position: " << lastCursorPosition[0] << ", " << lastCursorPosition[1] << std::endl;
// retrieve cursor Position
    double currentCursorPosition[2];
    glfwGetCursorPos(window, &currentCursorPosition[0], &currentCursorPosition[1]);
    updateCursorDirection(currentCursorPosition);
    double cursorDifferenceX = currentCursorPosition[0] - lastCursorPosition[0];
    double cursorDifferenceY = currentCursorPosition[1] - lastCursorPosition[1];
    if ((cursorDifferenceX != 0.0 || cursorDifferenceY != 0.0) && !isRotating)
    {
    // code for highlighting the cubelet the cursor is hovering over
        /* DEBUG to visualize cursor Direction
        if (world.getObjects().find("testCube") != world.getObjects().end())
            world.removeObject("testCube");
        world.addObject("testCube", std::make_unique<LivingObject>(std::make_unique<Cube>(0.1f)));
        world.getObject("testCube").getModel().setTexture(highlightTexture);
        world.getObject("testCube").setPosition(world.getCamera().getPosition() + cursorDir);*/
        
        // perform line trace on each cubelet's vertex data
        std::pair<std::string, LineTrace::TraceResult> shortestHitCubelet{};
        for (int x=0; x<3; x++)
            for (int y=0; y<3; y++)
                for (int z=0; z<3; z++)
                {
                    std::string cubeletName = std::string("cube")+std::to_string(x)+std::to_string(y)+std::to_string(z);
                    LivingObject* cubelet = &world.getObject("Rubiks Cube").getChild(cubeletName);
                    const std::vector<float>& cubeletVertexData = cubelet->getModel().getVerts();
                    glm::vec3 cubeletPosition = cubelet->getWorldPosition();
                    glm::quat cubeletRotation = cubelet->getWorldRotation();
                    LineTrace::TraceResult result = LineTrace::testRayOnObject(world.getCamera().getPosition(), cursorDir, cubeletVertexData, cubeletPosition, cubeletRotation);
                    if (result.hit && (shortestHitCubelet.first=="" || result.distance < shortestHitCubelet.second.distance))
                        shortestHitCubelet = std::pair<std::string, LineTrace::TraceResult>(cubeletName, result);
                }
        if (hoveredCubelet != "")
                world.getObject("Rubiks Cube").getChild(hoveredCubelet).removeChild("hoverHighlight");
        if (shortestHitCubelet.first != "")
        {
            hoveredCubelet = shortestHitCubelet.first;
            world.getObject("Rubiks Cube").getChild(hoveredCubelet).addChild("hoverHighlight", std::make_unique<LivingObject>(std::make_unique<Cube>(7/20.f)));
            world.getObject("Rubiks Cube").getChild(hoveredCubelet).getChild("hoverHighlight").getModel().setTexture(highlightTexture);
            currentTraceResult = shortestHitCubelet.second;
        }
        else
            hoveredCubelet = "";
    }
// Left Mouse Button -> Sides rotation
    if (leftClickRegistered)
    {
        glm::vec2 cursorDifferenceToClick;
        cursorDifferenceToClick.x = static_cast<float>(clickPosition[0] - currentCursorPosition[0]);
        cursorDifferenceToClick.y = static_cast<float>(clickPosition[1] - currentCursorPosition[1]);
        
        if (glm::length(cursorDifferenceToClick) > 30.0f)
        {
            glm::vec3 faceNormalLocal = glm::inverse(world.getObject("Rubiks Cube").getRotation()) * glm::normalize(clickTraceResult.normal);
            //std::cout << "faceNormalLocal: " << glm::to_string(faceNormalLocal) << std::endl;
            int selectedFaceIndex = 0;
            float bestDot = -std::numeric_limits<float>::infinity();
            for (int i = 0; i < cubeFaceNormals.size(); ++i)
            {
                float d = glm::dot(faceNormalLocal, cubeFaceNormals[i]);
                if (d > bestDot)
                {
                    bestDot = d;
                    selectedFaceIndex = i;
                }
            }
            selectedFaceIndex++;
            //std::cout << "selected face: " << faceStrings[static_cast<Face>(selectedFaceIndex)] << std::endl;
            
            glm::vec3 referenceUpLocal = localUp[static_cast<Face>(selectedFaceIndex)];
            //std::cout << "referenceUpLocal: " << glm::to_string(referenceUpLocal) << std::endl;
            glm::vec3 referenceUpWorld = world.getObject("Rubiks Cube").getRotation() * referenceUpLocal;
            //std::cout << "referenceUpWorld: " << glm::to_string(referenceUpWorld) << std::endl;
            glm::vec3 referenceRightLocal = glm::cross(referenceUpLocal, faceNormalLocal);
            //std::cout << "referenceRightLocal: " << glm::to_string(referenceRightLocal) << std::endl;
            glm::vec3 referenceRightWorld = world.getObject("Rubiks Cube").getRotation() * referenceRightLocal;
            //std::cout << "referenceRightWorld: " << glm::to_string(referenceRightWorld) << std::endl;
            
            LineTrace::TraceResult result = LineTrace::testRayOnPlane(world.getCamera().getPosition(), cursorDir, clickTraceResult.position, std::pair<glm::vec3, glm::vec3>(referenceUpWorld, referenceRightWorld));
            glm::vec3 cursorMovementInWorldSpace = result.position - clickTraceResult.position;
            std::cout << "clickTraceResult.position: " << glm::to_string(clickTraceResult.position) << std::endl;
            std::cout << "result.position: " << glm::to_string(result.position) << std::endl;
            std::cout << "normalized cursorMovementInWorldSpace: " << glm::to_string(glm::normalize(cursorMovementInWorldSpace)) << std::endl;
            
            // project it, just in case
            // TODO: see if this works without projecting
            glm::vec3 projectedMovementInWorldSpace = cursorMovementInWorldSpace - glm::dot(cursorMovementInWorldSpace, result.normal) * result.normal;
            projectedMovementInWorldSpace = glm::normalize(projectedMovementInWorldSpace);
            
            // compute angle between referenceUpWorld and the cursor movement
            float rotationAngle = -glm::degrees(atan2f(
                glm::dot(glm::cross(referenceUpWorld, projectedMovementInWorldSpace), result.normal),
                glm::dot(referenceUpWorld, projectedMovementInWorldSpace)
            ));
            //std::cout << "rotation: " << std::to_string(rotationAngle) << std::endl;
            
            // which 90° cone is the rotation angle in?
            faceRotationSteps = static_cast<int>(round(rotationAngle / 90.0f)) % 4;
            if (faceRotationSteps < 0)
                faceRotationSteps+=4;
            std::cout << "rotation Steps: " << std::to_string(faceRotationSteps) << std::endl;
            
            Direction dir = static_cast<Direction>(faceRotationSteps);
            faceRotationSteps = 0;
            std::cout << directionStrings[dir] << std::endl;
            rotate(static_cast<Face>(selectedFaceIndex), dir);
            leftClickRegistered = false;
        }
    }
    
// Right Mouse Button -> Cube rotation
    if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_RIGHT) == GLFW_PRESS)
    {
        updateCubeRotation(cursorDifferenceX, cursorDifferenceY);
    }

// looking at face detection
    // rotate the default cubeFaceNormals to align with cube
    std::vector<glm::vec3> cubeFaceNormalsTransformed = cubeFaceNormals;
    glm::quat cubeRotation = world.getObject("Rubiks Cube").getRotation();
    for (auto& n : cubeFaceNormalsTransformed)
        n = cubeRotation * n;
    
    // Cube is always at (0,0,0), so just use camera position for cubeToCamera
    glm::vec3 cubeToCamera = glm::normalize(world.getCamera().getPosition());
    // greatest dot product of faceNormal and cubeToCamera = face pointing toward camera
    float biggestDot = -1.0f;
    visibleFaceIndex = -1;
    for (size_t i = 0; i < cubeFaceNormalsTransformed.size(); ++i)
    {
        if (glm::dot(cubeFaceNormalsTransformed[i], cubeToCamera) > biggestDot)
        {
            biggestDot = glm::dot(cubeFaceNormalsTransformed[i], cubeToCamera);
            visibleFaceIndex = static_cast<int>(i+1);
        }
    }
    // Debug
    // std::cout << "visible Face: " << visibleFaceIndex << std::endl;

    // only update Animation when rotating
    if (isRotating)
    {
        updateAnimation();
    }

    // update last cursor Position for next Tick
    lastCursorPosition[0] = currentCursorPosition[0];
    lastCursorPosition[1] = currentCursorPosition[1];
}

void RubiksCubeGame::ClearResources()
{

}

// draw to window
void RubiksCubeGame::Render(const float& aspectRatio)
{
    // build view projection matrix
    Camera* camera = &world.getCamera();
    glm::mat4 rotation = glm::mat4_cast(glm::conjugate(camera->getRotation())); // inverse rotation
    glm::mat4 translation = glm::translate(glm::mat4(1.0f), -camera->getPosition());
    glm::mat4 view = rotation * translation;
    glm::mat4 projection = glm::perspective(glm::radians(camera->getFov()), aspectRatio, camera->getNearPlane(), camera->getFarPlane());
    glm::mat4 viewProjection = projection * view;
    this->aspectRatio = aspectRatio;

    // set up shader and parameters
    glUseProgram(shader);
    GLuint modelLoc = glGetUniformLocation(shader, "uModel");
    GLuint normalMatrixLoc = glGetUniformLocation(shader, "uNormalMatrix");
    GLuint lightPosLoc = glGetUniformLocation(shader, "uLightPos");
    GLuint viewPosLoc = glGetUniformLocation(shader, "uViewPos");
    GLuint lightColorLoc = glGetUniformLocation(shader, "uLightColor");
    GLuint mvpLoc = glGetUniformLocation(shader, "uMVP");
    
    glm::vec3 lightPos = glm::vec3(3.0f, -1.0f, 2.0f);
    glm::vec3 lightColor = glm::vec3(1.0f, 0.9f, 0.8f);
    glm::vec3 viewPos = camera->getPosition();
    
    glUniform3fv(lightPosLoc, 1, glm::value_ptr(lightPos));
    glUniform3fv(lightColorLoc, 1, glm::value_ptr(lightColor));
    glUniform3fv(viewPosLoc, 1, glm::value_ptr(viewPos));

    // draw all objects in the world, and their children
    for (auto& pair : world.getObjects())
    {
        renderObjectsRecursively(aspectRatio, pair.second, viewProjection, mvpLoc, modelLoc, normalMatrixLoc);
    }
    // print errors, if anything went wrong
    GLenum error = glGetError();
    if (error != GL_NO_ERROR)
        std::cout << "OpenGL Error: " << error << std::endl;
}

// first draw the object, then its children
void RubiksCubeGame::renderObjectsRecursively(const float& aspectRatio, const std::unique_ptr<LivingObject>& object, const glm::mat4& viewProjection, const GLuint& mvpLoc, const GLuint& modelLoc, const GLuint& normalMatrixLoc) const
{
    GLsizei vertCount = static_cast<GLsizei>(object->getModel().getVerts().size() / 8);

    // don't bother drawing empties
    if (vertCount > 0)
    {
        // build model view projection
        glm::mat4 model = glm::translate(glm::mat4(1.0f), object->getWorldPosition());
        model *= glm::mat4_cast(object->getWorldRotation());
        glm::mat4 modelViewProjection = viewProjection * model;

        glUniformMatrix4fv(mvpLoc, 1, GL_FALSE, glm::value_ptr(modelViewProjection));
        
        glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
        glm::mat4 normalMatrix = glm::transpose(glm::inverse(model));
        glUniformMatrix4fv(normalMatrixLoc, 1, GL_FALSE, glm::value_ptr(normalMatrix));

        // draw call
        object->getModel().bind();
        glDrawArrays(GL_TRIANGLES, 0, vertCount);
        object->getModel().unbind();
    }

    // now, render all children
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

// key callback function has to be static. the static function calls the keyCallback function on the game instance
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

void RubiksCubeGame::staticMouseCallback(GLFWwindow* window, int button, int action, int mods)
{
    RubiksCubeGame* instance = static_cast<RubiksCubeGame*>(glfwGetWindowUserPointer(window));
    if (instance)
    {
        instance->mouseCallback(button, action, mods);
    }
    else
        std::cout << "no instance of RubiksCubeGame found" << std::endl;
}

// keyboard press functions
void RubiksCubeGame::keyCallback(int key, int scancode, int action, int mods)
{
    if (action == GLFW_PRESS)
    {
        std::string newSelection;
        bool setNewSelection = false;
        switch (key)
        {
            // keypad keys set a new "selected Cubelet"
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
            // arrow keys rotate the selected cubelet towards the corresponding direction
            case GLFW_KEY_UP:
                if (selectedCubelet != "" && !isRotating)
                    rotate(static_cast<Face>(visibleFaceIndex), Direction::Up);
                break;
            case GLFW_KEY_DOWN:
                if (selectedCubelet != "" && !isRotating)
                    rotate(static_cast<Face>(visibleFaceIndex), Direction::Down);
                break;
            case GLFW_KEY_LEFT:
                if (selectedCubelet != "" && !isRotating)
                    rotate(static_cast<Face>(visibleFaceIndex), Direction::Left);
                break;
            case GLFW_KEY_RIGHT:
                if (selectedCubelet != "" && !isRotating)
                    rotate(static_cast<Face>(visibleFaceIndex), Direction::Right);
                break;
        }
        // if a keypad button was pressed to select a new cubelet, update the selection highlight.
        if (setNewSelection == true)
        {
            if (selectedCubelet != "")
                deselectCubelet(selectedCubelet);
            selectCubelet(newSelection);
        }
    }
}

void RubiksCubeGame::mouseCallback(int button, int action, int mods)
{
    if (button == GLFW_MOUSE_BUTTON_LEFT)
    {
        if (action == GLFW_PRESS)
        {
            if (!isRotating && hoveredCubelet != "")
            {
                if (selectedCubelet != "")
                    deselectCubelet(selectedCubelet);
                selectCubelet(hoveredCubelet);
                clickTraceResult = currentTraceResult;
                updateRotationStepsForKeyPad();
                glfwGetCursorPos(window, &clickPosition[0], &clickPosition[1]);
                leftClickRegistered = true;
            }
        }
        else if (action == GLFW_RELEASE)
        {
            leftClickRegistered = false;
        }
    }
}

// apply rotation to keypad to align with face's up vector
// then return the cubeXYZ string depending on keypad selection
std::string RubiksCubeGame::getCubeletFromKeyPad(const int& x, const int& y)
{
// determine rotation
    // keypad Rotation Steps determine how many times the x,y values have to be rotated around (1,1) to align with the cube
    updateRotationStepsForKeyPad();
    if (faceRotationSteps < 0)
        faceRotationSteps+=4;
    //std::cout << std::to_string(faceRotationSteps) << std::endl;

    int rotatedX=x, rotatedY=y;
    //std::cout << "rotating ("+std::to_string(rotatedX)+","+std::to_string(rotatedY)+") around (1,1)" << std::endl;
    // rotate around (1,1)
    KeypadRotation::apply(faceRotationSteps, rotatedX, rotatedY);
    //std::cout << rotatedX << rotatedY << std::endl;

// return "cubeXYZ" based on visible face and rotated keypad XY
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

// rotate the selected cubelet toward the given direction, relative to the camera
void RubiksCubeGame::rotate(const Face& face, const Direction& rotationDirection)
{
    // Play rotation sound on a seperate thread
    std::thread t(SoundManager::playSound, "click.wav");
    t.detach();
    
    // remember the selected cubelet, so it can be highlighted again, after the animation finishes.
    rememberSelectedCubelet = selectedCubelet;
    
    // determine the axis to rotate around
    float rotationAngle = -90.0f * float(faceRotationSteps+static_cast<int>(rotationDirection));
    //std::cout << std::to_string(rotationAngle) << std::endl;
    glm::quat rotationQuat = glm::angleAxis(glm::radians(rotationAngle), cubeFaceNormals[static_cast<int>(face)- 1]);
    glm::vec3 rotatingTowardsVector = rotationQuat * localUp[face];
    glm::vec3 rotateAround = glm::cross(rotatingTowardsVector, cubeFaceNormals[static_cast<int>(face)-1]);
    std::vector<LivingObject*> cubeletsToRotate;
    /* DEBUG
    std::cout << "Rotating face: " << faceStrings[face] << std::endl;
    std::cout << "Selected Cubelet: " << selectedCubelet << std::endl;
    std::cout << "Rotating Face's Normal Vector: " << glm::to_string(cubeFaceNormals[static_cast<int>(face)-1]) << std::endl;
    std::cout << "Rotating Face's \"Up\" Vector: " << glm::to_string(localUp[static_cast<Face>(face)]) << std::endl;
    std::cout << "Rotated Up Vector: " << glm::to_string(rotatingTowardsVector) << std::endl;
    std::cout << "Rotating in camera space: " << directionStrings[rotationDirection] << std::endl;
    std::cout << "Rotating in local space towards: " << glm::to_string(rotatingTowardsVector) << std::endl;
    std::cout << "rotating around: " << glm::to_string(rotateAround) << std::endl;*/
    
    // set the corresponding cubes up for the rotation animation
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
    
    deselectCubelet(selectedCubelet);
    if (hoveredCubelet != "")
    {
        world.getObject("Rubiks Cube").getChild(hoveredCubelet).removeChild("hoverHighlight");
        hoveredCubelet = "";
    }
    isRotating = true;
    rotationStartTime = glfwGetTime();
    rotatingCubelets = cubeletsToRotate;
}

// update the cubelets' names, depending on where they are in local space
void RubiksCubeGame::refreshCubelets()
{
    // move the cubelets into a temporary container, with corrected names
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
    // move the cubelets back into the world
    for (auto& name : newChildNames)
    {
        std::unique_ptr<LivingObject> extractedContainerCubelet = temporaryContainer->moveChild(name);
        rubiksCube->addChild(name, std::move(extractedContainerCubelet));
    }
}

// set selection and mark the corresponding cubelet with a yellow highlight
void RubiksCubeGame::selectCubelet(const std::string& newSelection)
{
    std::unique_ptr<LivingObject> selectionHighlightObj = std::make_unique<LivingObject>(std::make_unique<Cube>(7 / 20.0f));
    selectionHighlightObj->getModel().setTexture(yellowHighlightTexture);
    world.getObject("Rubiks Cube").getChild(newSelection).addChild("highlight", std::move(selectionHighlightObj));
    selectedCubelet = newSelection;
}

// update the cube handle's rotation quaternion from mouse movement
void RubiksCubeGame::updateCubeRotation(const double& cursorDifferenceX, const double& cursorDifferenceY)
{
    int windowWidth, windowHeight;
    glfwGetFramebufferSize(window, &windowWidth, &windowHeight);

    double cursorDifferencePercentageX = cursorDifferenceX / (double)windowWidth;
    double cursorDifferencePercentageY = cursorDifferenceY / (double)windowHeight;
    if ((cursorDifferenceX > 0.0f || cursorDifferenceY > 0.0f) && selectedCubelet != "")
    {
        deselectCubelet(selectedCubelet);
    }

    glm::vec3 rotationAngles = rotationFactor * (static_cast<float>(cursorDifferencePercentageY) * -world.getCamera().getRight() + static_cast<float>(cursorDifferencePercentageX) * world.getCamera().getUp());
    /* DEBUG
    std::cout << "cursor Difference Percentage X: " << cursorDifferencePercentageX << std::endl;
    std::cout << "Cursor Difference Percentage Y: " << cursorDifferencePercentageY << std::endl;
    std::cout << "camera look at Vector: " << glm::to_string(cameraLookAt) << std::endl;
    std::cout << "right Vector: " << glm::to_string(rightVector) << std::endl;
    std::cout << "up Vector: " << glm::to_string(upVector) << std::endl;
    std::cout << "rotation Angles: " << glm::to_string(rotationAngles) << std::endl;*/
    world.getObject("Rubiks Cube").rotate(rotationAngles);
}

// called each frame during rotation animation
void RubiksCubeGame::updateAnimation()
{
    double currentTime = glfwGetTime();
    double timeSpentOnAnimation = currentTime - rotationStartTime;
    if (timeSpentOnAnimation < ROTATION_DURATION)
    {
        // use normalized linear interpolation around the axis
        for (LivingObject*& cubelet : rotatingCubelets)
        {
            // interpolation of rotation is simple:
            cubelet->setRotation(glm::normalize(glm::lerp(rotationStart[cubelet], rotationEnd[cubelet], static_cast<float>(timeSpentOnAnimation / ROTATION_DURATION))));
            // interpolation of position requires knowledge of rotation axis and cubelet's distance from the axis.
            glm::vec3 position;
            // this check is so the position of the cubelets doesn't get normalized when cubelet lies on an axis.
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
    // rotation animation is finished
    {
        for (LivingObject*& cubelet : rotatingCubelets)
        {
            cubelet->setRotation(rotationEnd[cubelet]);
            cubelet->setPosition(positionEnd[cubelet]);
        }
        isRotating = false;
        // clean up
        rotatingCubelets.clear();
        rotationStart.clear();
        rotationEnd.clear();
        positionStart.clear();
        positionEnd.clear();
        distanceFromAxis.clear();
        // update the names of the cubelets, depending on where they ended up in local space after the rotation.
        refreshCubelets();
        cubeletsToRefresh.clear();
        // reapply the yellow highlight to the selected cubelet
        selectCubelet(rememberSelectedCubelet);
    }
}

void RubiksCubeGame::updateRotationStepsForKeyPad()
{
    // Face Normal
    glm::vec3 faceNormalLocal = cubeFaceNormals[visibleFaceIndex-1];
    glm::vec3 faceNormalWorld = glm::normalize(world.getObject("Rubiks Cube").getRotation() * faceNormalLocal);
    //std::cout << "face normal: " << glm::to_string(faceNormalWorld) << std::endl;
    // arbitrary Up Vector per face; baseline for 0° rotation;
    glm::vec3 referenceUpLocal = localUp[static_cast<Face>(visibleFaceIndex)];
    glm::vec3 referenceUpWorld = glm::normalize(world.getObject("Rubiks Cube").getRotation() * referenceUpLocal);
    //std::cout << "face reference up vector: " << glm::to_string(referenceUpWorld) << std::endl;
    glm::vec3 cameraUp = world.getCamera().getUp();
    glm::vec3 projectedCameraUp = cameraUp - glm::dot(cameraUp, faceNormalWorld) * faceNormalWorld;
    projectedCameraUp = glm::normalize(projectedCameraUp);
    //std::cout << "projected camera up: " << glm::to_string(projectedCameraUp) << std::endl;
    float rotationAngle = -glm::degrees(atan2f(
        glm::dot(glm::cross(referenceUpWorld, projectedCameraUp), faceNormalWorld),
        glm::dot(referenceUpWorld, projectedCameraUp)
    ));
    //std::cout << "rotation: " << std::to_string(rotationAngle) << std::endl;
    // number of 90° rotations to apply to the keypad
    faceRotationSteps = static_cast<int>(round(rotationAngle / 90.0f)) % 4;
}

void RubiksCubeGame::updateCursorDirection(double currentCursorPosition[2])
{
    // determine cursor's Position relative to the edges
    int windowSize[2];
    glfwGetWindowSize(window, &windowSize[0], &windowSize[1]);
    double cursorPositionScreenPercentage[2];
    cursorPositionScreenPercentage[0] = currentCursorPosition[0] / windowSize[0];
    cursorPositionScreenPercentage[1] = currentCursorPosition[1] / windowSize[1];
    
    // convert to normalized device coordinates
    float ndcX = aspectRatio * (float(cursorPositionScreenPercentage[0]) * 2.0f - 1.0f);
    float ndcY = (1.0f - float(cursorPositionScreenPercentage[1]) * 2.0f);
    
    // create vector from camera in direction of the cursor
    cursorDir = world.getCamera().getRotation() * glm::normalize(glm::vec3(ndcX, ndcY, -1.0));
}