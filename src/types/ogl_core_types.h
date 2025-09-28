#ifndef OGL_CORE_TYPES_H
#define OGL_CORE_TYPES_H

#include <vector>
#include <cstdint>


struct Mesh{
    std::vector<float> vertices;
    std::vector<uint32_t> indices;
};

struct ColorRgba{
    float r;
    float g;
    float b;
    float a;
};

struct GLMesh {
    GLuint vao = 0;
    GLuint vbo = 0;
    GLuint ebo = 0;
};


#endif // OGL_CORE_TYPES_H