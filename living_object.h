#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>
#include <map>
#include <string>
#include <memory>

#include "model.h"

// LivingObjects are placed in the world.
// They can have child LivingObjects and remember a pointer to their parent.
class LivingObject
{
public:
    LivingObject(std::unique_ptr<IModel> model);
    virtual ~LivingObject() = default;

    LivingObject(const LivingObject&) = delete;
    LivingObject& operator=(const LivingObject&) = delete;
    LivingObject(LivingObject&&) = default;
    LivingObject& operator=(LivingObject&&) = default;

    const glm::vec3& getPosition() const {return position;}
    void setPosition(const glm::vec3& newPosition) {this->position = newPosition;}
    glm::vec3 getWorldPosition() const;

    const glm::quat& getRotation() const {return rotation;}
    void setRotation(const glm::quat& newRotation) {this->rotation = newRotation;}
    glm::vec3 getRotationEuler();
    glm::quat getWorldRotation() const;
    void rotate(const glm::vec3& euler_rotation);

    void moveChildren(LivingObject* newParent);
    const std::map<std::string, std::unique_ptr<LivingObject>>& getChildren() {return children;}
    LivingObject& getChild(const std::string& name);
    void removeChild(const std::string& name);
    std::unique_ptr<LivingObject> moveChild(const std::string& childName);
    void addChild(const std::string& name, std::unique_ptr<LivingObject> object);

    void setModel(std::unique_ptr<IModel> model) {
        this->model = std::move(model);
    }
    IModel& getModel() const {return *model;}
    LivingObject* getParent() {return parent;}
    virtual void printDebug() const;
private:
    LivingObject* parent;
    std::map<std::string, std::unique_ptr<LivingObject>> children;
    glm::vec3 position; // XYZ
    glm::quat rotation; // WXYZ Quaternion
    std::unique_ptr<IModel> model;
};