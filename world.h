#pragma once

#include <string>
#include <map>
#include <glm/glm.hpp>
#include "camera.h"

class LivingObject;

class World
{
public:
    // Notiz an selbst: vor Abgabe fragen ob C++17 features wie inline erlaubt sind.
    // World is right-handed Z-up.
    static inline const glm::vec3 Up = glm::vec3(0.0f, 0.0f, 1.0f);
    World();
    void addObject(const std::string& name, std::unique_ptr<LivingObject> object);
    void removeObject(const std::string& name);
    LivingObject& getObject(const std::string& name);
    const std::map<std::string, std::shared_ptr<LivingObject>>& getObjects() {return objects;};
    Camera& getCamera() {return camera;}
private:
    Camera camera;
    std::map<std::string, std::shared_ptr<LivingObject>> objects;
};