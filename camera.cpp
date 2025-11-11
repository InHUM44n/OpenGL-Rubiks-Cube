#include "camera.h"

#define GLM_ENABLE_EXPERIMENTAL
#include <iostream>
#include <glm/gtx/string_cast.hpp>

#include "rubiks_cube_game.h"
#include "world.h"
#include "empty.h"

Camera::Camera(const float& fov, const float& nearPlane, const float& farPlane) : LivingObject(std::make_unique<Empty>()), fov(fov), nearPlane(nearPlane), farPlane(farPlane) {}

void Camera::pointAt(const glm::vec3& targetPosition)
{
    glm::vec3 forward = glm::normalize(targetPosition - this->getPosition());
    glm::vec3 worldUp = World::Up;
    
    glm::vec3 right = glm::normalize(glm::cross(forward, worldUp));
    glm::vec3 cameraUp = glm::normalize(glm::cross(right, forward));
    
    glm::mat3 rotationMatrix = glm::mat3(right, cameraUp, -forward);
    setRotation(glm::quat_cast(rotationMatrix));
}

glm::vec3 Camera::getPointingDirection() const
{
    glm::vec3 forward = this->getRotation() * glm::vec3(0.0f, 0.0f, -1.0f);
    return glm::normalize(forward);
}

glm::vec3 Camera::getRight() const
{
    return glm::normalize(glm::cross(World::Up, getPointingDirection()));
}

glm::vec3 Camera::getUp() const
{
    return -glm::cross(getRight(), getPointingDirection());
}

void Camera::printDebug() const
{
    LivingObject::printDebug();
    std::cout << "Camera pointing towards: " << glm::to_string(getPointingDirection()) << std::endl;
}