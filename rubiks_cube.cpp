#include "rubiks_cube.h"

void RubiksCube::Initialize()
{
    IModel cube = Cube(1.0f);

    unsigned int VBO;
    glGenBuffers(1, &VBO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    
    // Test triangle
    float vertices[] = { 1, 1, 1, 1, 1, 0, 1, 0, 1 };

    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    unsigned int shader = ShaderUtil::CreateShaderProgram("shaders/shader.vert", "shaders/shader.frag");
}

void RubiksCube::rotate(Face facing, Selection selected, Direction direction)
{
    
}