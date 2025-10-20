#include "living_object.h"

LivingObject::LivingObject(IModel model)
{
    this->model = model;
    rotation = glm::vec4(0,0,0,0);
    position = glm::vec3(0,0,0);
}