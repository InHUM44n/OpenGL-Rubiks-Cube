#pragma once

#include <string>
#include <vector>
#include <glm/glm.hpp>

class LineTrace
{
public:
    struct TraceResult
    {
        bool hit = false;
        float distance = 0.0f;
        glm::vec3 normal = glm::vec3();
        glm::vec3 position = glm::vec3();
    };
    static TraceResult testRayOnObject(const glm::vec3& origin, const glm::vec3& direction, const std::vector<float>& vertexData, const glm::vec3& position, const glm::quat& rotation);
    static TraceResult testRayOnTriangle(const glm::vec3& origin, const glm::vec3& direction, const std::vector<glm::vec3>& triangle);
    static TraceResult testRayOnPlane(const glm::vec3& origin, const glm::vec3& direction, const glm::vec3& planeOrigin, const std::pair<glm::vec3, glm::vec3>& axes);
};