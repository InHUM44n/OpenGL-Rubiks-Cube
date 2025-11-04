#include "living_object.h"

#define GLM_ENABLE_EXPERIMENTAL
#include <iostream>
#include <glm/gtx/string_cast.hpp>

LivingObject::LivingObject(std::unique_ptr<IModel> model)
{
    setModel(std::move(model));
    rotation = glm::quat(1.0f, 0.0f, 0.0f, 0.0f);
    position = glm::vec3(0,0,0);
    parent = nullptr;
}

glm::vec3 LivingObject::getWorldPosition() const
{
    if (parent == nullptr)
        return position;
    glm::vec3 rotatedLocal = parent->getWorldRotation() * position;
    return parent->getWorldPosition() + rotatedLocal;
}

glm::quat LivingObject::getWorldRotation() const
{
    if (parent == nullptr)
        return rotation;
    return parent->getWorldRotation() * rotation;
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

std::unique_ptr<LivingObject> LivingObject::moveChild(const std::string& childName)
{
    auto node = children.extract(childName);
    return std::move(node.mapped());
}

glm::vec3 LivingObject::getRotationEuler()
{
    return glm::eulerAngles(rotation);
}

void LivingObject::rotate(const glm::vec3& eulerAngles)
{
    rotation = glm::normalize(glm::quat(eulerAngles) * rotation);
}

void LivingObject::printDebug() const
{
    std::cout << "Local Position: " << glm::to_string(position) << std::endl;
    std::cout << "World Position " << glm::to_string(getWorldPosition()) << std::endl;
    std::cout << "Local Rotation Euler: " << glm::to_string(glm::degrees(glm::eulerAngles(rotation))) << std::endl;
    std::cout << "World Rotation Euler: " << glm::to_string(glm::degrees(glm::eulerAngles(getWorldRotation()))) << std::endl;
    std::cout << "Children:" << std::endl;
    for (const auto& child : children)
    {
        std::cout << "    " << child.first << std::endl;
    }
}