#pragma once

#include <string>
#include <map>
#include <glm/glm.hpp>
#include "camera.h"

class LivingObject;

// The World has a root object, to which all Objects in the World are attached to as children.
class World
{
public:
    // TODO: ask about C++17 features like inline.
    
    // World is right-handed Z-up.
    static inline const glm::vec3 Up = glm::vec3(0.0f, 0.0f, 1.0f);
    World();
    void addObject(const std::string& name, std::unique_ptr<LivingObject> object);
    void removeObject(const std::string& name);
    LivingObject& getObject(const std::string& name);
    const std::map<std::string, std::unique_ptr<LivingObject>>& getObjects() {return root->getChildren();}
    Camera& getCamera() {return camera;}
private:
    Camera camera;
    std::unique_ptr<LivingObject> root;
};