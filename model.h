#pragma once

#include <GL/glew.h>
#include <glm/glm.hpp>
#include <vector>
#include <GLFW/glfw3.h>

class IModel
{
public:
    IModel() : VAO(0), VBO(0), EBO(0), indexCount(0) {}
    virtual ~IModel();

    IModel(const IModel&) = delete; // prevent copying
    IModel& operator=(const IModel&) = delete; //prevent reassigning

    IModel(IModel&& other) noexcept; // allow moving
    IModel& operator=(IModel&& other) noexcept;

    GLuint VAO, VBO, EBO;
    GLsizei indexCount;

    void setup(const std::vector<float>& vertices,
               const std::vector<unsigned int>& indices);

    void bind() const {glBindVertexArray(VAO);}
    void unbind() const {glBindVertexArray(0);}

    GLsizei getIndexCount() const { return indexCount; }

    const std::vector<glm::vec3>& getVerts() const {return triangleCoordinates;};
protected:
    std::vector<glm::vec3> triangleCoordinates;
};