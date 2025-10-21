#pragma once

#include "living_object.h"

class Camera : public LivingObject
{
public:
    Camera() : Camera(179.0f, 0.01f, 1000.0f) {}
    Camera(const float& fov, const float& nearPlane, const float& farPlane);

    void setFov(const float& fov) {this->fov = fov;}
    const float& getFov() {return fov;}
    void setNearPlane(const float& newNearPlane) {this->nearPlane = newNearPlane;}
    const float& getNearPlane() {return nearPlane;}
    void setFarPlane(const float& newFarPlane) {this->farPlane = newFarPlane;}
    const float& getFarPlane() {return farPlane;}

    void pointAt(const glm::vec3& targetPosition);
    glm::vec3 getPointingDirection();
private:
    float fov, nearPlane, farPlane;
};