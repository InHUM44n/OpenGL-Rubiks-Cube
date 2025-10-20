#pragma once

#include <string>
#include <map>

#include "living_object.h"

class World
{
public:
    World() {}
    void addObject(std::string name, LivingObject object);
    void removeObject(std::string name);
private:
    std::map<std::string, LivingObject> objects;
};