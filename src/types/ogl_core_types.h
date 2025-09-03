#ifndef OGL_CORE_TYPES_H
#define OGL_CORE_TYPES_H

#include <vector>
#include <cstdint>


struct Mesh{
    std::vector<float> vertices;
    std::vector<uint32_t> indices;
};

#endif // OGL_CORE_TYPES_H