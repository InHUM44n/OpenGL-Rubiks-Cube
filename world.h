#pragma once

#include <string>
#include <map>

#include "living_object.h"

class World
{
public:
    World() {}
    void addObject(const std::string& name, const LivingObject& object);
    void removeObject(const std::string& name);
    LivingObject& getObject(const std::string& name);
private:
    std::map<std::string, LivingObject> objects;
};