#pragma once

#include <glm/glm.hpp>
#include <glm/ext.hpp>

#include "game_interface.h"
#include "ShaderUtil.h"
#include "world.h"
#include "line_trace.h"

class RubiksCubeGame : public GameInterface
{
public:
    RubiksCubeGame() {};
    enum class Face
    {
        Top=1,
        Right=2,
        Front=3,
        Down=4,
        Left=5,
        Back=6
    };
    std::map<Face, std::string> faceStrings = {
        { Face::Top, "Top"},
        { Face::Right, "Right"},
        { Face::Front, "Front"},
        { Face::Down, "Down"},
        { Face::Left, "Left"},
        { Face::Back, "Back"}
    };
    enum class Direction
    {
        Up,
        Right,
        Down,
        Left
    };
    std::map<Direction, std::string> directionStrings = {
        { Direction::Up, "Up"},
        { Direction::Down, "Down"},
        { Direction::Left, "Left"},
        { Direction::Right, "Right"}
    };
    // normal vector for each face, in the correct order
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
    virtual void Initialize() override;
    // initialize with window pointer to access that window later
    virtual void Initialize(GLFWwindow* window) override;
    virtual void Update(const double& deltaTime) override;
    virtual void ClearResources() override;
    // draw to window
    virtual void Render(const float& aspectRatio) override;
protected:
    void deselectCubelet(const std::string& cubelet);
    // set selection and mark the corresponding cubelet with a yellow highlight
    void selectCubelet(const std::string& cubelet);
    // key callback function has to be static.
    // the static function sends the keyCallback event to the non-static member function
    static void staticKeyCallback(GLFWwindow* window, int key, int scancode, int action, int mods);
    // keyboard press functions
    void keyCallback(int key, int scancode, int action, int mods);
    static void staticMouseCallback(GLFWwindow* window, int button, int action, int mods);
    void mouseCallback(int button, int action, int mods);
    // first draw the object, then its children
    void renderObjectsRecursively(const float& aspectRatio, const std::unique_ptr<LivingObject>& object, const glm::mat4& viewProjection, const GLuint& mvpLoc, const GLuint& modelLoc, const GLuint& normalMatrixLoc) const;
    // apply rotation to keypad to align with face's up vector
    // then return the cubeXYZ string depending on keypad selection
    std::string getCubeletFromKeyPad(const int& x, const int& y);
    // update the cube handle's rotation quaternion from mouse movement
    void updateCubeRotation(const double& cursorDifferenceX, const double& cursorDifferenceY);
    // update the cubelets' names, depending on where they are in local space
    void refreshCubelets();
    // called each frame during rotation animation
    void updateAnimation();
    void updateRotationStepsForKeyPad();
    // rotate the selected cubelet toward the given direction of the given face
    void rotate(const Face& face, const Direction& rotationDirection);
    void updateCursorDirection(double currentCursorPosition[2]);
    
// face selection and rotation using left click

    // normalized vector pointing away from the camera, in the direction where the cursor is in screen-space
    glm::vec3 cursorDir{};
    // id of the cubelet the mouse is hovering over
    std::string hoveredCubelet = "";
    // remember click position in screen space
    // used to later check the distance from the click position
    double clickPosition[2];
    // updates each frame to highlight the cubelet the cursor is hovering over
    LineTrace::TraceResult currentTraceResult{};
    // remember where the origin of the left click was
    LineTrace::TraceResult clickTraceResult{};
    // remembers whether the left click should be held down right now
    // when dragging with left click, this is used to simulate automatically releasing after a certain distance from the click's origin
    bool leftClickRegistered = false;

// texture data is shared between models

    // Texture for cubelets
    std::shared_ptr<Texture> rubiksTexture;
    // Texture for hovering over cubelets
    std::shared_ptr<Texture> highlightTexture;
    // Texture for highlighting selected cubelets
    std::shared_ptr<Texture> yellowHighlightTexture;

// stuff to remember across frames for rotations

    // List of cubelets that remembers which ones have to be refreshed by the end of a rotation
    std::vector<std::string> cubeletsToRefresh;
    // Whether any side of the cube is rotating right now
    bool isRotating = false;
    // Start time of the current rotation
    double rotationStartTime;
    // Remembers which axis the face is rotating around.
    // this is used to ignore that axis when executing 2D normalized lerp.
    char rotationAxis;
    // rotation Steps to align the keypad with the face's up vector, or the angle between the mouse drag direction and the face's up vector
    int faceRotationSteps;
    // the currently visible Face of the Rubik's Cube
    int visibleFaceIndex;
    // id of the currently selected cubelet
    std::string selectedCubelet = "";
    // during animation the cubelet is deselected.
    std::string rememberSelectedCubelet = "";

// Rotation data for each cubelet
// Used to interpolate between animation start and end

    // pointers for the rotating cubelets
    std::vector<LivingObject*> rotatingCubelets;
    // starting Rotation Quaternions of the rotation
    std::map<LivingObject*, glm::quat> rotationStart;
    // end Rotation Quaternions of the rotation
    std::map<LivingObject*, glm::quat> rotationEnd;
    // starting Positions of the rotation
    std::map<LivingObject*, glm::vec3> positionStart;
    // ending Positions of the rotation
    std::map<LivingObject*, glm::vec3> positionEnd;
    // distances from the Axis that is being rotated around.
    // multiplied with the normalized 2D vector
    std::map<LivingObject*, float> distanceFromAxis;

// General data

    // The world conains all scene data, including a camera
    World world;
    // current aspect Ratio
    float aspectRatio;
    // TODO: add ability to manage multiple shaders
    unsigned int shader;
    // remembers where in screen space the cursor was in the last frame
    double lastCursorPosition[2];

// Constant values

    // duration of rotation animation, in seconds
    constexpr static double ROTATION_DURATION = .2;
    // sensitivity for right click rotation
    constexpr static float RIGHT_CLICK_ROTATION_SPEED = 5.f;
};