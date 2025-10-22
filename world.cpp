#include "world.h"

#include "living_object.h"
#include "camera.h"
#include "empty.h"

World::World()
{
    root = std::make_unique<LivingObject>(std::make_unique<Empty>());
    camera = Camera();
    camera.setPosition(glm::vec3(3.0f, 3.0f, 3.0f));
    camera.pointAt(glm::vec3(0.0f, 0.0f, 0.0f));
}

void World::addObject(const std::string& name, std::unique_ptr<LivingObject> object)
{
    root->addChild(name, std::move(object));
}

void World::removeObject(const std::string& name)
{
    root->removeChild(name);
}

LivingObject& World::getObject(const std::string& name)
{
    return root->getChild(name);
}