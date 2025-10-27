#pragma once

#include <glm/glm.hpp>
#include <glm/ext.hpp>

#include "game_interface.h"
#include "ShaderUtil.h"
#include "world.h"

class RubiksCubeGame : public GameInterface
{
public:
    RubiksCubeGame() {};
    enum class Face
    {
        Top,
        Bottom,
        Front,
        Back,
        Left,
        Right
    };
    enum class Selection
    {
        Left,
        Right,
        Top,
        Bottom,
        Mid
    };
    enum class Direction
    {
        Up,
        Down,
        Left,
        Right
    };
    virtual void Initialize() override;
    virtual void Update(const double& deltaTime) override;
    virtual void ClearResources() override;
    virtual void Render(const float& aspectRatio) override;
    World& getWorld() {return world;}
private:
    virtual void renderObjectsRecursively(const float& aspectRatio, const std::unique_ptr<LivingObject>& object, const glm::mat4& viewProjection, const GLuint& mvpLoc) const;
    World world;
    void rotate(RubiksCubeGame::Face facing, RubiksCubeGame::Selection selected, RubiksCubeGame::Direction direction);
    unsigned int shader;
    float rotationFactor = 5.f;
    double lastCursorPosition[2];
};