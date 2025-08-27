#include <vector>
#include <cstdint>


struct Mesh{
    std::vector<float> vertices;
    std::vector<uint32_t> indices;
    int stride = 3;
};