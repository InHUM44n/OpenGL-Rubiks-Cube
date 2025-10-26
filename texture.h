#pragma once

#include <GL/glew.h>
#include <string>

class Texture
{
public:
    Texture() : id(0) {}
    ~Texture() {
        if (id != 0) glDeleteTextures(1, &id);
    }

    Texture(const Texture&) = delete;
    Texture& operator=(const Texture&) = delete;

    Texture(Texture&& other) noexcept : id(other.id) {
        other.id = 0;
    }
    Texture& operator=(Texture&& other) noexcept {
        if (this != &other) {
            if (id != 0) glDeleteTextures(1, &id);
            id = other.id;
            other.id = 0;
        }
        return *this;
    }

    GLuint id;

    void loadFromFile(const std::string& path);
};