#include <GL/glew.h>
#include <GLFW/glfw3.h>

#include <fstream>
#include <sstream>
#include <iostream>
#include <string>
#include "shader_utils.h"



namespace ogl{

    namespace core{

        std::string loadShaderSource(const char* filePath)
        {
            std::ifstream file(filePath);
        
            if(!file.is_open()){
                std::cerr << " Error: Could not open shader file " << filePath << std::endl;
                return "";
                }
            std::stringstream buffer;
            buffer << file.rdbuf();
            return buffer.str();
        }

        static void checkCompileErrors(GLuint shader, std::string type)
        {
            GLint success;
            GLchar infoLog[1024];

            if(type != "PROGRAM")
            {
                glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
                if(!success)
                {
                    glGetShaderInfoLog(shader, 1024, nullptr, infoLog);
                    std::cerr << "ERROR: SHADER_COMPILATION_ERROR of type: " << type << "\n" << infoLog << "\n";
                }
            }
            else
            {
                glGetShaderiv(shader, GL_LINK_STATUS, &success);
                if(!success){
                    glGetShaderInfoLog(shader, 1024, nullptr, infoLog);
                    std::cerr << "ERROR: PROGRAM_LINKING_ERROR of type: " << type << "\n" << infoLog << "\n";
                }
            

            }
        }
        GLuint createShaderProgramFromFiles(const char* vertexPath, const char* fragmentPath)
        {
            std::string vertexCode = loadShaderSource(vertexPath);
            std::string fragmentCode = loadShaderSource(fragmentPath);

            const char* vShaderCode = vertexCode.c_str();
            const char* fShaderCode = fragmentCode.c_str();

            GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);
            glShaderSource(vertexShader, 1, &vShaderCode, nullptr);
            glCompileShader(vertexShader);
            checkCompileErrors(vertexShader, "VERTEX");

            GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
            glShaderSource(fragmentShader, 1, &fShaderCode, nullptr);
            glCompileShader(fragmentShader);
            checkCompileErrors(fragmentShader, "FRAGMENT");

            GLuint shaderProgram = glCreateProgram();
            glAttachShader(shaderProgram, vertexShader);
            glAttachShader(shaderProgram, fragmentShader);
            glLinkProgram(shaderProgram);
            checkCompileErrors(shaderProgram, "PROGRAM");

            glDeleteShader(vertexShader);
            glDeleteShader(fragmentShader);
            return shaderProgram;


        }

    
    }// end namespace core

}// end namespace ogl


