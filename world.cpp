#include "world.h"

void World::addObject(const std::string& name, const LivingObject& object)
{
    objects.insert(std::pair(name, object));
}

void World::removeObject(const std::string& name)
{
    objects.erase(name);
}

LivingObject& World::getObject(const std::string& name)
{
    return objects.at(name);
}