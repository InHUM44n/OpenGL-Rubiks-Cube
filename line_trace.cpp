#include "line_trace.h"

#include <glm/gtx/quaternion.hpp>

LineTrace::TraceResult LineTrace::testRayOnObject(const glm::vec3& origin, const glm::vec3& direction, const std::vector<float>& vertexData, const glm::vec3& position, const glm::quat& rotation)
{
    TraceResult result;
    const size_t vertexCount = vertexData.size() / 8;
    for (size_t i = 0; i + 2 < vertexCount; i += 3)
    {
        std::vector<glm::vec3> currentTriangleVerticesInWorldSpace;
        currentTriangleVerticesInWorldSpace.push_back(position + (rotation * glm::vec3(vertexData.at(i * 8), vertexData.at(i * 8 + 1), vertexData.at(i * 8 + 2))));
        currentTriangleVerticesInWorldSpace.push_back(position + (rotation * glm::vec3(vertexData.at((i + 1) * 8), vertexData.at((i + 1) * 8 + 1), vertexData.at((i + 1) * 8 + 2))));
        currentTriangleVerticesInWorldSpace.push_back(position + (rotation * glm::vec3(vertexData.at((i + 2) * 8), vertexData.at((i + 2) * 8 + 1), vertexData.at((i + 2) * 8 + 2))));
        
        TraceResult newResult = testRayOnTriangle(origin, direction, currentTriangleVerticesInWorldSpace);
        if (newResult.hit)
        {
            if (!result.hit || newResult.distance < result.distance)
                result = newResult;
        }
    }
    return result;
}

// Ray-Triangle intersection C++ code adapted from:
// https://en.wikipedia.org/wiki/M%C3%B6ller%E2%80%93Trumbore_intersection_algorithm
LineTrace::TraceResult LineTrace::testRayOnTriangle(const glm::vec3& origin, const glm::vec3& direction, const std::vector<glm::vec3>& triangle)
{
    constexpr float epsilon = std::numeric_limits<float>::epsilon();
    glm::vec3 edge1 = triangle.at(1) - triangle.at(0);
    glm::vec3 edge2 = triangle.at(2) - triangle.at(0);
    glm::vec3 ray_cross_e2 = glm::cross(direction, edge2);
    float det = glm::dot(edge1, ray_cross_e2);
    
    if (det > -epsilon && det < epsilon)
        return {};    // This ray is parallel to this triangle.
    
    float inv_det = 1.0f / det;
    glm::vec3 s = origin - triangle.at(0);
    float u = inv_det * glm::dot(s, ray_cross_e2);
    
    if ((u < 0 && std::abs(u) > epsilon) || (u > 1 && std::abs(u-1) > epsilon))
        return {};
    
    glm::vec3 s_cross_e1 = glm::cross(s, edge1);
    float v = inv_det * glm::dot(direction, s_cross_e1);
    
    if ((v < 0 && std::abs(v) > epsilon) || (u + v > 1 && std::abs(u + v - 1) > epsilon))
        return {};
    
    // At this stage we can compute t to find out where the intersection point is on the line.
    float t = inv_det * glm::dot(edge2, s_cross_e1);
    
    if (t > epsilon) // ray intersection
    {
        glm::vec3 normal = glm::cross(edge1, edge2);
        // ensure the normal is always pointing toward origin
        if (glm::dot(normal, direction) > 0.f)
            normal = -normal;
        return {true, t, normal, origin + t * direction};
    }
    else // This means that there is a line intersection but not a ray intersection.
        return {};
}

LineTrace::TraceResult LineTrace::testRayOnPlane(const glm::vec3& origin, const glm::vec3& direction, const glm::vec3& planeOrigin, const std::pair<glm::vec3, glm::vec3>& axes)
{
    constexpr float epsilon = std::numeric_limits<float>::epsilon();

    // Build a plane normal from the two in-plane axes
    const glm::vec3& a = axes.first;
    const glm::vec3& b = axes.second;

    glm::vec3 normal = glm::cross(a, b);
    float normalLenSq = glm::dot(normal, normal);

    // Degenerate plane axes → no valid plane
    if (normalLenSq < epsilon)
        return {};

    // Use the raw (not normalized) normal for intersection math
    float denom = glm::dot(direction, normal);

    // Ray is parallel (or very close to it)
    if (denom > -epsilon && denom < epsilon)
        return {};

    float t = glm::dot(planeOrigin - origin, normal) / denom;

    // Only accept forward intersections
    if (t <= epsilon)
        return {};

    glm::vec3 hit = origin + direction * t;

    // Ensure normal faces opposite the ray direction,
    // matching the triangle intersection logic
    if (glm::dot(normal, direction) > 0.f)
        normal = -normal;

    return { true, t, glm::normalize(normal), hit };
}