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
    virtual void Initialize(GLFWwindow* window) override;
    virtual void Update(const double& deltaTime) override;
    virtual void ClearResources() override;
    virtual void Render(const float& aspectRatio) override;
    std::string getCubeletFromKeyPad(const int& x, const int& y);
protected:
    void deselectCubelet(const std::string& cubelet);
    void selectCubelet(const std::string& cubelet);
    static void staticKeyCallback(GLFWwindow* window, int key, int scancode, int action, int mods);
    void keyCallback(int key, int scancode, int action, int mods);
    static void staticMouseCallback(GLFWwindow* window, int button, int action, int mods);
    void mouseCallback(int button, int action, int mods);
    void renderObjectsRecursively(const float& aspectRatio, const std::unique_ptr<LivingObject>& object, const glm::mat4& viewProjection, const GLuint& mvpLoc, const GLuint& modelLoc, const GLuint& normalMatrixLoc) const;
    void updateCubeRotation(const double& cursorDifferenceX, const double& cursorDifferenceY);
    void refreshCubelets();
    void updateAnimation();
    void updateRotationStepsForKeyPad();
    void rotate(const Face& face, const Direction& rotationDirection);
    void updateCursorDirection(double currentCursorPosition[2]);
    unsigned int shader;
    float rotationFactor = 5.f;
    double lastCursorPosition[2];
    float aspectRatio;
    // id of the currently selected cubelet
    std::string selectedCubelet = "";
    // during animation the cubelet is deselected.
    std::string rememberSelectedCubelet = "";
    // id of the cubelet the mouse is hovering over
    std::string hoveredCubelet = "";
    glm::vec3 cursorDir{};
    double clickPosition[2];
    LineTrace::TraceResult clickTraceResult{};
    LineTrace::TraceResult currentTraceResult{};
    bool leftClickRegistered = false;
    // textures
    std::shared_ptr<Texture> rubiksTexture;
    std::shared_ptr<Texture> highlightTexture;
    std::shared_ptr<Texture> yellowHighlightTexture;
    // the visible Face
    int visibleFaceIndex;
    // rotation Steps for the keypad, to align it with the face's up vector
    int faceRotationSteps;
    // information about the current rotation, carried over frames
    std::vector<LivingObject*> rotatingCubelets;
    std::map<LivingObject*, glm::quat> rotationStart;
    std::map<LivingObject*, glm::quat> rotationEnd;
    std::map<LivingObject*, glm::vec3> positionStart;
    std::map<LivingObject*, glm::vec3> positionEnd;
    std::map<LivingObject*, float> distanceFromAxis;
    char rotationAxis;
    bool isRotating = false;
    double rotationStartTime;
    std::vector<std::string> cubeletsToRefresh;
    // duration of rotation animation, in seconds
    constexpr static double ROTATION_DURATION = .2;
    World world;
};