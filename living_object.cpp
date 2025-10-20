#include "living_object.h"

LivingObject::LivingObject(IModel model)
{
    this->model = model;
    rotation = glm::vec4(0,0,0,0);
    position = glm::vec3(0,0,0);
}

LivingObject& LivingObject::getChild(const std::string& name)
{
    return children.at(name);
}

void LivingObject::addChild(const std::string& name, const LivingObject& object)
{
    children.insert(std::pair(name, object));
}

void LivingObject::removeChild(const std::string& name)
{
    children.erase(name);
}