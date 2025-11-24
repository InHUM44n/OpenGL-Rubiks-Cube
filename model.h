#pragma once

#include <GL/glew.h>
#include <glm/glm.hpp>
#include <vector>
#include <GLFW/glfw3.h>
#include <memory>

#include "texture.h"

// IModel serves as a parent class for all models
class IModel
{
public:
    IModel() : VAO(0), VBO(0) {}
    virtual ~IModel();

    IModel(const IModel&) = delete; // prevent copying
    IModel& operator=(const IModel&) = delete; //prevent reassigning
    IModel(IModel&& other) noexcept; // allow moving
    IModel& operator=(IModel&& other) noexcept;

    GLuint VAO, VBO;
    unsigned int shader;

    void setup(const std::vector<float>& vertices);

    void bind() const {glBindVertexArray(VAO); glBindTexture(GL_TEXTURE_2D, texture->id);}
    void unbind() const {glBindVertexArray(0); glBindTexture(GL_TEXTURE_2D, 0);}

    const std::vector<float>& getVerts() const {return triangleCoordinates;}

    void setTexture(const std::shared_ptr<Texture>& tex) { texture = tex; }
    std::shared_ptr<Texture> getTexture() const { return texture; }
protected:
    std::vector<float> triangleCoordinates;
    std::shared_ptr<Texture> texture;
};