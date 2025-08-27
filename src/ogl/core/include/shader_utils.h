#ifndef SHADER_UTILS_H
#define SHADER_UTILS_H

#include <GL/glew.h>

namespace ogl{

    namespace core {

        GLuint createShaderProgramFromFiles(const char* vertexPath, const char* fragmentPath);
    }
}
#endif