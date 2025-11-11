#pragma once

#include "living_object.h"

class Camera : public LivingObject
{
public:
    Camera() : Camera(90.0f, 0.01f, 100.0f) {}
    Camera(const float& fov, const float& nearPlane, const float& farPlane);

    void setFov(const float& fov) {this->fov = fov;}
    const float& getFov() {return fov;}

    void setNearPlane(const float& newNearPlane) {this->nearPlane = newNearPlane;}
    const float& getNearPlane() {return nearPlane;}
    
    void setFarPlane(const float& newFarPlane) {this->farPlane = newFarPlane;}
    const float& getFarPlane() {return farPlane;}

    void pointAt(const glm::vec3& targetPosition);
    glm::vec3 getPointingDirection() const;

    glm::vec3 getRight() const;
    glm::vec3 getUp() const;
    
    void printDebug() const override;
private:
    static inline glm::vec3 localForward = glm::vec3(0.0f, -1.0f, 0.0f);
    float fov, nearPlane, farPlane;
};