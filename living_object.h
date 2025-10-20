#pragma once

#include <glm/glm.hpp>
#include <map>
#include <string>

#include "model.h"

class LivingObject
{
public:
    LivingObject(IModel model);
    const glm::vec3& getPosition() {return position;}
    const glm::vec4& getRotation() {return rotation;}
    LivingObject& getChild(const std::string& name);
    void removeChild(const std::string& name);
    void addChild(const std::string& name, const LivingObject& object);
private:
    std::map<std::string, LivingObject> children;
    glm::vec3 position; // XYZ
    glm::vec4 rotation; // XYZW
    IModel model;
};