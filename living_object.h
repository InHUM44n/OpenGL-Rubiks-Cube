#pragma once

#include <glm/glm.hpp>
#include <map>
#include <string>

#include "model.h"

class LivingObject
{
public:
    LivingObject(IModel model);
    glm::vec3 getPosition() {return position;}
    glm::vec4 getRotation() {return rotation;}
private:
    std::map<std::string, LivingObject> children;
    glm::vec3 position; // XYZ
    glm::vec4 rotation; // XYZW
    IModel model;
};