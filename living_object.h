#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>
#include <map>
#include <string>
#include <memory>

#include "model.h"

class LivingObject
{
public:
    LivingObject(std::unique_ptr<IModel> model);

    const glm::vec3& getPosition() const {return position;}
    void setPosition(const glm::vec3& newPosition) {this->position = newPosition;}

    const glm::quat& getRotation() const {return rotation;}
    void setRotation(const glm::quat& newRotation) {this->rotation = newRotation;}
    glm::vec3 getRotationEuler();
    void rotate(glm::vec3 euler_rotation);

    const std::map<std::string, std::shared_ptr<LivingObject>> getChildren() {return children;}
    LivingObject& getChild(const std::string& name);
    void removeChild(const std::string& name);
    void addChild(const std::string& name, std::unique_ptr<LivingObject> object);

    void setModel(std::unique_ptr<IModel> model) {
        this->model = std::move(model);
    }
    IModel& getModel() const {return *model;}
private:
    std::map<std::string, std::shared_ptr<LivingObject>> children;
    glm::vec3 position; // XYZ
    glm::quat rotation; // XYZW Quaternion
    std::unique_ptr<IModel> model;
};