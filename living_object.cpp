#include "living_object.h"

LivingObject::LivingObject(std::unique_ptr<IModel> model)
{
    setModel(std::move(model));
    rotation = glm::quat(0.0f, 0.0f, 0.0f, 0.0f);
    position = glm::vec3(0,0,0);
}

LivingObject& LivingObject::getChild(const std::string& name)
{
    return *children.at(name);
}

void LivingObject::moveChildren(LivingObject* newParent)
{
    for (auto& child : children)
    {
        newParent->addChild(child.first, std::move(child.second));
    }
}

void LivingObject::addChild(const std::string& name, std::unique_ptr<LivingObject> object)
{
    object->parent = this;
    children.insert(std::pair(name, std::move(object)));
}

void LivingObject::removeChild(const std::string& name)
{
    children.at(name)->moveChildren(this);
    children.erase(name);
}

glm::vec3 LivingObject::getRotationEuler()
{
    return glm::eulerAngles(rotation);
}