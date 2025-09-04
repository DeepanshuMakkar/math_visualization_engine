
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <opencv2/opencv.hpp>
#include <opencv2/core.hpp>
#include <opencv2/imgcodecs.hpp>
#include <opencv2/highgui.hpp>

#include "shader_utils.h"

#include "grid_builders.h"
#include "vector_builder.h"

#include "shader_utils.h"


#include <iostream>

void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void processInput(GLFWwindow *window);

// settings
const unsigned int SCR_WIDTH = 1920;
const unsigned int SCR_HEIGHT = 1280;



int main()
{
    // GLFW initalize 
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    // glfw window creation
    // --------------------
    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "Grid", NULL, NULL);
    if (window == NULL)
    {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }

    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    glfwMakeContextCurrent(window);

    // Some drivers need this to expose core profiles via GLEW
    glewExperimental = GL_TRUE;

    GLenum err = glewInit();
    if (err != GLEW_OK) {
        std::cerr << "Failed to initialize GLEW: "
                << reinterpret_cast<const char*>(glewGetErrorString(err))
                << std::endl;
        return -1;
    }
 

    // Initate Shader Program
    // -------------------------------------------------------------

    GLuint gridProgram = ogl::core::createShaderProgramFromFiles(
        "../src/ogl/shader/transform.vert",
        "../src/ogl/shader/transform.frag");

    GLuint vectorProgram = ogl::core::createShaderProgramFromFiles(
        "../src/ogl/shader/vector.vert",
        "../src/ogl/shader/vector.frag");

    
    GridConfig gridConfigBackground{
        .gridColor  = {0.5f, 0.5f, 0.5f, 0.4f},
        .verticalDivisions = 60,
        .horizontalDivisions = 60, 
        .dim    = Dim::twoDim

    };
    GridConfig gridConfigForeground{
        .gridColor  = {0.0f, 0.0f, 1.0f, 1.0f},
        .verticalDivisions = 30,
        .horizontalDivisions = 30, 
        .dim    = Dim::twoDim

    };

    Vector vecOne{
        .tail = {0.0f, 0.0f},
        .head = {0.04f, 0.5f}
    };

    Vector vecTwo{
        .tail = {0.0f, 0.0f},
        .head = {0.05f, 0.2f}
    };



    Vector vecThree{
        .tail = {vecOne.tail[0] + vecTwo.tail[0], vecOne.tail[1] + vecTwo.tail[1]},
        .head = {vecOne.head[0] + vecTwo.head[0], vecOne.head[1] + vecTwo.head[1]},
    };





    GridBuilder gridRenderBackground(gridConfigBackground);
    GridBuilder gridRenderForeground(gridConfigForeground);

    Mesh vectorMesh;
    ColorRgba vec1Color{1.0f, 0.0f, 0.0f, 1.0f};
    ColorRgba vec2Color{0.0f, 1.0f, 0.0f, 1.0f};
    ColorRgba vec3Color{0.6f, 0.9f, 0.0f, 1.0f};


    VectorBuilder vec1Mesh(vecOne, vec1Color, &vectorMesh);
    vec1Mesh.drawVectors();

    VectorBuilder vec2Mesh(vecTwo, vec2Color, &vectorMesh);
    vec2Mesh.drawVectors();

    VectorBuilder vec3Mesh(vecThree, vec3Color, &vectorMesh);
    vec3Mesh.drawVectors();



    Mesh gridLineMeshBackground = gridRenderBackground.drawGrid();
    Mesh gridLineMeshForeground = gridRenderForeground.drawGrid();

    unsigned int VBO_fg, VAO_fg, EBO_fg;
    glGenVertexArrays(1, &VAO_fg);
    glGenBuffers(1, &VBO_fg);
    glGenBuffers(1, &EBO_fg);
    glBindVertexArray(VAO_fg);

    glBindBuffer(GL_ARRAY_BUFFER, VBO_fg);
    glBufferData(GL_ARRAY_BUFFER, gridLineMeshForeground.vertices.size() * sizeof(float), gridLineMeshForeground.vertices.data(), GL_STATIC_DRAW);
    
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO_fg);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, gridLineMeshForeground.indices.size() * sizeof(uint32_t), gridLineMeshForeground.indices.data(), GL_STATIC_DRAW);


    // Attribute 0 -> Position Attribute
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);


    unsigned int VBO_bg, VAO_bg, EBO_bg;
    glGenVertexArrays(1, &VAO_bg);
    glGenBuffers(1, &VBO_bg);
    glGenBuffers(1, &EBO_bg);
    glBindVertexArray(VAO_bg);

    glBindBuffer(GL_ARRAY_BUFFER, VBO_bg);
    glBufferData(GL_ARRAY_BUFFER, gridLineMeshBackground.vertices.size() * sizeof(float), gridLineMeshBackground.vertices.data(), GL_STATIC_DRAW);
    
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO_bg);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, gridLineMeshBackground.indices.size() * sizeof(uint32_t), gridLineMeshBackground.indices.data(), GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);


    unsigned int VBO_vec, VAO_vec, EBO_vec;
    glGenVertexArrays(1, &VAO_vec);
    glGenBuffers(1, &VBO_vec);
    glGenBuffers(1, &EBO_vec);
    glBindVertexArray(VAO_vec);

    glBindBuffer(GL_ARRAY_BUFFER, VBO_vec);
    glBufferData(GL_ARRAY_BUFFER, vectorMesh.vertices.size() * sizeof(float), vectorMesh.vertices.data(), GL_STATIC_DRAW);
    
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO_vec);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, vectorMesh.indices.size() * sizeof(uint32_t), vectorMesh.indices.data(), GL_STATIC_DRAW);


    // Attribute 0 -> Position Attribute
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 7 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, 7 * sizeof(float), (void*)(3* sizeof(float)));
    glEnableVertexAttribArray(1);


    // render loop
    // -------------------------------------------------------------------------------
    while (!glfwWindowShouldClose(window))
    {

        processInput(window);

        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        glDisable(GL_DEPTH_TEST);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

        glUseProgram(gridProgram);

        glUniform4f(glGetUniformLocation(gridProgram, "uColor"), 
                                        gridConfigBackground.gridColor[0], 
                                        gridConfigBackground.gridColor[1], 
                                        gridConfigBackground.gridColor[2], 
                                        gridConfigBackground.gridColor[3]);
        glBindVertexArray(VAO_bg);
        glDrawElements(GL_LINES, (GLsizei)gridLineMeshBackground.indices.size(), GL_UNSIGNED_INT, 0);
        
        glUniform4f(glGetUniformLocation(gridProgram, "uColor"), 
                                        gridConfigForeground.gridColor[0], 
                                        gridConfigForeground.gridColor[1], 
                                        gridConfigForeground.gridColor[2], 
                                        gridConfigForeground.gridColor[3]);

        glBindVertexArray(VAO_fg);
        glDrawElements(GL_LINES, (GLsizei)gridLineMeshForeground.indices.size(), GL_UNSIGNED_INT, 0);


        glUniform4f(glGetUniformLocation(gridProgram, "uColor"), 
                                        1.0f, 
                                        1.0f, 
                                        1.0f, 
                                        1.0f);

        glUseProgram(vectorProgram);
        glBindVertexArray(VAO_vec);
        glDrawElements(GL_LINES, vectorMesh.indices.size(), GL_UNSIGNED_INT, 0);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }
    // End of render loop
    // ----------------------------------------------------------------------------------

    // de-allocate all resources once they've outlived their purpose:
    // ------------------------------------------------------------------------
    glDeleteVertexArrays(1, &VAO_bg);
    glDeleteBuffers(1, &VBO_bg);
    glDeleteBuffers(1, &EBO_bg);

    glDeleteVertexArrays(1, &VAO_fg);
    glDeleteBuffers(1, &VBO_fg);
    glDeleteBuffers(1, &EBO_fg);

    glDeleteVertexArrays(1, &VAO_vec);
    glDeleteBuffers(1, &VBO_vec);
    glDeleteBuffers(1, &EBO_vec);

    glDeleteProgram(gridProgram);
    glDeleteProgram(vectorProgram);

    // glfw: terminate, clearing all previously allocated GLFW resources.
    // ------------------------------------------------------------------
    glfwTerminate();
    return 0;
}

// process all input: query GLFW whether relevant keys are pressed/released this frame and react accordingly
// ---------------------------------------------------------------------------------------------------------
void processInput(GLFWwindow *window)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
}

// glfw: whenever the window size changed (by OS or user resize) this callback function executes
// ---------------------------------------------------------------------------------------------
void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    // make sure the viewport matches the new window dimensions; note that width and 
    // height will be significantly larger than specified on retina displays.
    glViewport(0, 0, width, height);
}
