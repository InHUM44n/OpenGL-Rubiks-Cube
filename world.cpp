#include "world.h"

#include "living_object.h"
#include "camera.h"

World::World()
{
    camera = Camera();
    camera.setPosition(glm::vec3(7.0f, -2.0f, 2.0f));
    camera.pointAt(glm::vec3(0.0f, 0.0f, 0.0f));
}

void World::addObject(const std::string& name, std::unique_ptr<LivingObject> object)
{
    objects.insert(std::pair(name, std::move(object)));
}

void World::removeObject(const std::string& name)
{
    objects.erase(name);
}

LivingObject& World::getObject(const std::string& name)
{
    return *objects.at(name);
}