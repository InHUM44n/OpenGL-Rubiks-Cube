#include "rubiks_cube_part.h"

RubiksCubePart::RubiksCubePart(const float& size)
{
    float texelSize = 0.125f;
    // TODO: find out why the texels are always offset by 1
    float currentTexelOffset = -0.125f;

    // helper function
    auto pushVertex = [&](const glm::vec3& position, const glm::vec2& uv)
    {
        triangleCoordinates.push_back(position.x);
        triangleCoordinates.push_back(position.y);
        triangleCoordinates.push_back(position.z);
        triangleCoordinates.push_back(uv.x);
        triangleCoordinates.push_back(uv.y);
    };
    // Up (Z+)
    pushVertex(glm::vec3(size, size, size), glm::vec2(currentTexelOffset, 0.0f));
    pushVertex(glm::vec3(-size, size, size), glm::vec2(currentTexelOffset, texelSize));
    pushVertex(glm::vec3(size, -size, size), glm::vec2(currentTexelOffset + texelSize, 0.0f));

    pushVertex(glm::vec3(-size, -size, size), glm::vec2(currentTexelOffset + texelSize, texelSize));
    pushVertex(glm::vec3(-size, size, size), glm::vec2(currentTexelOffset, texelSize));
    pushVertex(glm::vec3(size, -size, size), glm::vec2(currentTexelOffset + texelSize, 0.0f));

    currentTexelOffset += texelSize;

    // Right (Y+)
    pushVertex(glm::vec3(size, size, size), glm::vec2(currentTexelOffset, 0.0f));
    pushVertex(glm::vec3(-size, size, size), glm::vec2(currentTexelOffset, texelSize));
    pushVertex(glm::vec3(size, size, -size), glm::vec2(currentTexelOffset + texelSize, 0.0f));
    
    pushVertex(glm::vec3(-size, size, -size), glm::vec2(currentTexelOffset + texelSize, texelSize));
    pushVertex(glm::vec3(-size, size, size), glm::vec2(currentTexelOffset, texelSize));
    pushVertex(glm::vec3(size, size, -size), glm::vec2(currentTexelOffset + texelSize, 0.0f));

    currentTexelOffset += texelSize;

    // Front (X+)
    pushVertex(glm::vec3(size, size, size), glm::vec2(currentTexelOffset, 0.0f));
    pushVertex(glm::vec3(size, -size, size), glm::vec2(currentTexelOffset, texelSize));
    pushVertex(glm::vec3(size, size, -size), glm::vec2(currentTexelOffset + texelSize, 0.0f));
    
    pushVertex(glm::vec3(size, -size, -size), glm::vec2(currentTexelOffset + texelSize, texelSize));
    pushVertex(glm::vec3(size, -size, size), glm::vec2(currentTexelOffset, texelSize));
    pushVertex(glm::vec3(size, size, -size), glm::vec2(currentTexelOffset + texelSize, 0.0f));

    currentTexelOffset += texelSize;

    // Down (Z-)
    pushVertex(glm::vec3(size, size, -size), glm::vec2(currentTexelOffset, 0.0f));
    pushVertex(glm::vec3(-size, size, -size), glm::vec2(currentTexelOffset, texelSize));
    pushVertex(glm::vec3(size, -size, -size), glm::vec2(currentTexelOffset + texelSize, 0.0f));

    pushVertex(glm::vec3(-size, -size, -size), glm::vec2(currentTexelOffset + texelSize, texelSize));
    pushVertex(glm::vec3(-size, size, -size), glm::vec2(currentTexelOffset, texelSize));
    pushVertex(glm::vec3(size, -size, -size), glm::vec2(currentTexelOffset + texelSize, 0.0f));

    currentTexelOffset += texelSize;

    // Left (Y-)
    pushVertex(glm::vec3(size, -size, size), glm::vec2(currentTexelOffset, 0.0f));
    pushVertex(glm::vec3(-size, -size, size), glm::vec2(currentTexelOffset, texelSize));
    pushVertex(glm::vec3(size, -size, -size), glm::vec2(currentTexelOffset + texelSize, 0.0f));

    pushVertex(glm::vec3(-size, -size, -size), glm::vec2(currentTexelOffset + texelSize, texelSize));
    pushVertex(glm::vec3(-size, -size, size), glm::vec2(currentTexelOffset, texelSize));
    pushVertex(glm::vec3(size, -size, -size), glm::vec2(currentTexelOffset + texelSize, 0.0f));

    currentTexelOffset += texelSize;

    // Back (X-)
    pushVertex(glm::vec3(-size, size, size), glm::vec2(currentTexelOffset, 0.0f));
    pushVertex(glm::vec3(-size, -size, size), glm::vec2(currentTexelOffset, texelSize));
    pushVertex(glm::vec3(-size, size, -size), glm::vec2(currentTexelOffset + texelSize, 0.0f));

    pushVertex(glm::vec3(-size, -size, -size), glm::vec2(currentTexelOffset + texelSize, texelSize));
    pushVertex(glm::vec3(-size, -size, size), glm::vec2(currentTexelOffset, texelSize));
    pushVertex(glm::vec3(-size, size, -size), glm::vec2(currentTexelOffset + texelSize, 0.0f));
    
    setup(triangleCoordinates);
}