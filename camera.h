#pragma once

#include "living_object.h"
#include "empty.h"
#include "rubiks_cube_game.h"

class Camera : public LivingObject
{
public:
    Camera() : Camera(90.0f) {}
    Camera(const float& fov) : LivingObject(Empty()) {this->fov = fov;}
    void setFov(const float& fov) {this->fov = fov;}
    const float& getFov() {return fov;}
    void pointAt(const glm::vec3& position);
    RubiksCube::Direction getDirection();
private:
    float fov;
};