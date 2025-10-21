#include "camera.h"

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
    
    glm::mat3 rotationMatrix(right, cameraUp, -forward);
    setRotation(glm::quat_cast(rotationMatrix));
}

glm::vec3 Camera::getPointingDirection()
{
    glm::vec3 forward = getRotation() * forward;
    return glm::normalize(forward);
}