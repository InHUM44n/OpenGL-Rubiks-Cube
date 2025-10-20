#include "rubiks_cube_game.h"

void RubiksCube::Initialize()
{
    IModel cube = Cube(1.0f);
    
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glBindVertexArray(VAO);
    
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
    
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
    
    shader = ShaderUtil::CreateShaderProgram("shaders/shader.vert", "shaders/shader.frag");
}

void RubiksCube::rotate(Face facing, Selection selected, Direction direction)
{
    
}

void RubiksCube::Update(double deltaTime)
{
    
}

void RubiksCube::ClearResources()
{
    
}

void RubiksCube::Render(float aspectRatio)
{
    glUseProgram(shader);
    glBindVertexArray(VAO);
    glDrawArrays(GL_TRIANGLES, 0, 3);
}