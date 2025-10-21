#pragma once

#include <glm/glm.hpp>
#include <glm/ext.hpp>

#include "game_interface.h"
#include "ShaderUtil.h"
#include "world.h"

class RubiksCube : public GameInterface
{
public:
    RubiksCube() {};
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
    World world;
    void rotate(RubiksCube::Face facing, RubiksCube::Selection selected, RubiksCube::Direction direction);
    // Test Triangle
    float vertices[9] = {
        -0.5f, -0.5f, 0.0f, // left  
         0.5f, -0.5f, 0.0f, // right 
         0.0f,  0.5f, 0.0f  // top   
    };
    unsigned int VBO;
    unsigned int VAO;
    unsigned int shader;
};