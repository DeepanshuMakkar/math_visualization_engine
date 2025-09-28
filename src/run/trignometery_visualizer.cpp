#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <opencv2/opencv.hpp>
#include <opencv2/core.hpp>
#include <opencv2/imgcodecs.hpp>
#include <opencv2/highgui.hpp>

#include "shader_utils.h"

#include "grid_builders.h"
#include "vector_builder.h"

#include "vector_operations.h"

#include "shader_utils.h"

#include "imgui.h"
#include "backends/imgui_impl_glfw.h"
#include "backends/imgui_impl_opengl3.h"

#include <iostream>
#include <cmath> 

void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void processInput(GLFWwindow *window);

// settings
const unsigned int SCR_WIDTH = 1920;
const unsigned int SCR_HEIGHT = 1280;

struct GridMeshes {
    GLMesh foreground;
    GLMesh background;
};

struct AppState {
    Vector a, b, c;        // c = result
    int  operation = 0;    // 0=Add, 1=Subtract, 2=Dot, 3=Cross
    bool needsRecompute = true;
};


GLFWwindow* initialize_glfw(const unsigned int SCR_WIDTH, const unsigned int SCR_HEIGHT, const char* windowTitle){

    // Initialize GLFW
    if (!glfwInit()) {
        std::cerr << "Failed to initialize GLFW" << std::endl;
        return nullptr;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    // glfw window creation
    // --------------------
    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, windowTitle, NULL, NULL);
    if (window == NULL)
    {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return nullptr;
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
        return nullptr;
    }
    return window;

}


void initalize_imgui(GLFWwindow* window){

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO(); (void)io;
    // io.ConfigFlags |= ImGuiConfigFlags_DockingEnable; // optional
    ImGui::StyleColorsDark();

    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 330");

}


std::pair<Mesh, Mesh> build_grid_mesh()
{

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

    GridBuilder gridRenderBackground(gridConfigBackground);
    GridBuilder gridRenderForeground(gridConfigForeground);

    Mesh gridLineMeshBackground = gridRenderBackground.drawGrid();
    Mesh gridLineMeshForeground = gridRenderForeground.drawGrid();

    return {gridLineMeshBackground, gridLineMeshForeground};

}



GLMesh upload_mesh(const std::vector<float>& vertices,
                                    const std::vector<uint32_t>& indices)
{
    GLMesh m;

    glGenVertexArrays(1, &m.vao);
    glGenBuffers(1, &m.vbo);
    glGenBuffers(1, &m.ebo);

    glBindVertexArray(m.vao);

    glBindBuffer(GL_ARRAY_BUFFER, m.vbo);
    glBufferData(GL_ARRAY_BUFFER,
                 vertices.size() * sizeof(float),
                 vertices.data(),
                 GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m.ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER,
                 indices.size() * sizeof(uint32_t),
                 indices.data(),
                 GL_STATIC_DRAW);

    // layout(location=0) -> vec3 position
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);

    glBindVertexArray(0); 

    return m;
}

GLMesh upload_vector_mesh(const std::vector<float>& vertices,
                                    const std::vector<uint32_t>& indices)
{
    GLMesh m;

    glGenVertexArrays(1, &m.vao);
    glGenBuffers(1, &m.vbo);
    glGenBuffers(1, &m.ebo);
    glBindVertexArray(m.vao);

    glBindBuffer(GL_ARRAY_BUFFER, m.vbo);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW);
    
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m.ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(uint32_t), indices.data(), GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 7 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, 7 * sizeof(float), (void*)(3* sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindVertexArray(0); 

    return m;
}

void render_circle(AppState& inputVector, float theta){
    
    // x(theta) = h + r * cos(theta), y(theta) = h + r * sin(theta)

    float radius = std::sqrt(std::pow((inputVector.a.head[0] - inputVector.a.tail[0]), 2.0) + std::pow((inputVector.a.head[1] - inputVector.a.tail[1]), 2.0));
    inputVector.a.head[0] = inputVector.a.tail[0] + radius * cos(theta);
    inputVector.a.head[1] = inputVector.a.tail[1] + radius * sin(theta);
}

void render_projections(AppState& inputVector) {
    // projection of a onto x-axis
    inputVector.b = projection_of_vector_on_vector(
        inputVector.a,
        {{0,0}, {1,0}}
    );

    // projection of a onto y-axis
    inputVector.c = projection_of_vector_on_vector(
        inputVector.a,
        {{0,0}, {0,1}}
    );
}


inline void recompute_result(AppState& S) {
    switch (S.operation) {
        case 0: 
            S.c = vector_addition(S.a, S.b); 
        break;

    }
}

inline void rebuild_vector_mesh(const AppState& S, Mesh& vectorMesh) {

    vectorMesh.vertices.clear();
    vectorMesh.indices.clear();
    VectorBuilder vbA(S.a,  {1,0,0,1}, &vectorMesh);     vbA.drawVectors();
    VectorBuilder vbB(S.b,  {0,1,0,1}, &vectorMesh);     vbB.drawVectors();
    VectorBuilder vbC(S.c,  {0.6f,0.9f,0,1}, &vectorMesh); vbC.drawVectors();
}

int main()
{
    GLFWwindow* window = initialize_glfw(1920, 1280, "Grid");
    
    if (!window) {
        return -1; // initialization failed
    }

    initalize_imgui(window);

    GLuint gridProgram = ogl::core::createShaderProgramFromFiles(
        "../src/ogl/shader/transform.vert",
        "../src/ogl/shader/transform.frag");

    GLuint vectorProgram = ogl::core::createShaderProgramFromFiles(
        "../src/ogl/shader/vector.vert",
        "../src/ogl/shader/vector.frag");

    auto [gridLineMeshBackground, gridLineMeshForeground] = build_grid_mesh();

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

    GLMesh foregroundGridMesh = upload_mesh(gridLineMeshForeground.vertices,
                                    gridLineMeshForeground.indices);

    GLMesh backgroundGridMesh = upload_mesh(gridLineMeshBackground.vertices,
                                    gridLineMeshBackground.indices);

    Mesh vectorMesh;
    ColorRgba vec1Color{1.0f, 0.0f, 0.0f, 1.0f};
    ColorRgba vec2Color{0.0f, 1.0f, 0.0f, 1.0f};
    ColorRgba vec3Color{0.6f, 0.9f, 0.0f, 1.0f};

    AppState S;
    S.a = {{0.0f,0.0f}, {0.04f,0.5f}};
    S.b = {{0.0f,0.0f}, {0.05f,0.2f}};

    VectorBuilder vbA(S.a,  vec1Color, &vectorMesh);     
    vbA.drawVectors();
    
    VectorBuilder vbB(S.b,  vec2Color, &vectorMesh);     
    vbB.drawVectors();

    // int numberOfLines = 100;
    // std::vector<VectorBuilder> vectorList;
    // vectorList.reserve(numberOfLines);

    // for(int i = 0; i < numberOfLines; ++i){
    //     glm::vec3 sa(i* 0.1f, 0.0f, 0.0f);

    // }




    
    // int numberofPoints = 100;





    
    // FIX: keep GL handles for the vector mesh and use them when drawing
    GLMesh glVectorMesh = upload_vector_mesh(vectorMesh.vertices, vectorMesh.indices);

    // FIX: remove these calls (no VAO bound here, they were corrupting state)
    // glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 7 * sizeof(float), (void*)0);
    // glEnableVertexAttribArray(0);
    // glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, 7 * sizeof(float), (void*)(3* sizeof(float)));
    // glEnableVertexAttribArray(1);

    const float MIN_V = -1.0f;
    const float MAX_V =  1.0f;

    double prevTime = glfwGetTime();
    static float theta = 0.0f;

    // render loop
    // -------------------------------------------------------------------------------
    while (!glfwWindowShouldClose(window))
    {
        processInput(window);

        // --- ImGui begin-frame (PUT AT TOP OF LOOP)
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        ImGui::Begin("Vector Ops");
        S.needsRecompute |= ImGui::SliderFloat2("A tail", S.a.tail.data(), MIN_V, MAX_V);
        S.needsRecompute |= ImGui::SliderFloat2("A head", S.a.head.data(), MIN_V, MAX_V);
        ImGui::Separator();
        S.needsRecompute |= ImGui::SliderFloat2("B tail", S.b.tail.data(), MIN_V, MAX_V);
        S.needsRecompute |= ImGui::SliderFloat2("B head", S.b.head.data(), MIN_V, MAX_V);
        ImGui::Separator();
        const char* ops[] = {"Add", "Subtract", "Dot", "Cross"};
        S.needsRecompute |= ImGui::Combo("Operation", &S.operation, ops, IM_ARRAYSIZE(ops));

        // Scalar outputs (still inside the window)
        float ax = S.a.head[0] - S.a.tail[0], ay = S.a.head[1] - S.a.tail[1];
        float bx = S.b.head[0] - S.b.tail[0], by = S.b.head[1] - S.b.tail[1];
        if (S.operation == 2) ImGui::Text("Dot(A,B) = %.4f", ax*bx + ay*by);
        if (S.operation == 3) ImGui::Text("Cross(A,B) z = %.4f", ax*by - ay*bx);
        ImGui::End();

        // time step
        double now = glfwGetTime();
        float dt = float(now - prevTime);
        prevTime = now;

        // advance angle (adjust speed as you like)
        theta += 1.5f * dt;               // radians/sec
        if (theta > 2.0f * (float)M_PI)   // wrap
            theta -= 2.0f * (float)M_PI;

        // update the vector head from theta
        render_circle(S, theta);
        render_projections(S);

        // rebuild CPU mesh for vectors (A/B/C) and re-upload to GPU
        vectorMesh.vertices.clear();
        vectorMesh.indices.clear();
        {
            // vector_coordinates - variable, color can be a variable 
            VectorBuilder vbA(S.a,  {1,0,0,1}, &vectorMesh); vbA.drawVectors();
            VectorBuilder vbB(S.b,  {0,1,0,1}, &vectorMesh); vbB.drawVectors();

            VectorBuilder vbC(S.c, {0.6f,0.9f,0,1}, &vectorMesh); vbC.drawVectors();
        }

        // update existing GL buffers (no re-creating VAOs every frame)
        glBindVertexArray(glVectorMesh.vao);
        glBindBuffer(GL_ARRAY_BUFFER, glVectorMesh.vbo);
        glBufferData(GL_ARRAY_BUFFER,
                    vectorMesh.vertices.size() * sizeof(float),
                    vectorMesh.vertices.data(),
                    GL_DYNAMIC_DRAW);

        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, glVectorMesh.ebo);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER,
                    vectorMesh.indices.size() * sizeof(uint32_t),
                    vectorMesh.indices.data(),
                    GL_DYNAMIC_DRAW);
        glBindVertexArray(0);

        // viewport + clear BEFORE drawing
        int display_w, display_h;
        glfwGetFramebufferSize(window, &display_w, &display_h);
        glViewport(0, 0, display_w, display_h);

        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        glDisable(GL_DEPTH_TEST);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

        // draw grids
        glUseProgram(gridProgram);
        glUniform4f(glGetUniformLocation(gridProgram, "uColor"),
                    gridConfigBackground.gridColor[0],
                    gridConfigBackground.gridColor[1],
                    gridConfigBackground.gridColor[2],
                    gridConfigBackground.gridColor[3]);
        glBindVertexArray(backgroundGridMesh.vao);
        glDrawElements(GL_LINES, (GLsizei)gridLineMeshBackground.indices.size(), GL_UNSIGNED_INT, 0);

        glUniform4f(glGetUniformLocation(gridProgram, "uColor"),
                    gridConfigForeground.gridColor[0],
                    gridConfigForeground.gridColor[1],
                    gridConfigForeground.gridColor[2],
                    gridConfigForeground.gridColor[3]);
        glBindVertexArray(foregroundGridMesh.vao);
        glDrawElements(GL_LINES, (GLsizei)gridLineMeshForeground.indices.size(), GL_UNSIGNED_INT, 0);

        // draw vectors
        glUseProgram(vectorProgram);
        glBindVertexArray(glVectorMesh.vao);
        glDrawElements(GL_LINES, (GLsizei)vectorMesh.indices.size(), GL_UNSIGNED_INT, 0);
        glBindVertexArray(0);


        // --- ImGui render
        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        glfwSwapBuffers(window);
        glfwPollEvents();
    }
    // End of render loop
    // ----------------------------------------------------------------------------------

    // de-allocate all resources once they've outlived their purpose:
    // ------------------------------------------------------------------------
    glDeleteVertexArrays(1, &backgroundGridMesh.vao);
    glDeleteBuffers(1, &backgroundGridMesh.vbo);
    glDeleteBuffers(1, &backgroundGridMesh.ebo);

    glDeleteVertexArrays(1, &foregroundGridMesh.vao);
    glDeleteBuffers(1, &foregroundGridMesh.vbo);
    glDeleteBuffers(1, &foregroundGridMesh.ebo);

    // FIX: delete vector mesh GL objects too
    glDeleteVertexArrays(1, &glVectorMesh.vao);
    glDeleteBuffers(1, &glVectorMesh.vbo);
    glDeleteBuffers(1, &glVectorMesh.ebo);

    glDeleteProgram(gridProgram);
    glDeleteProgram(vectorProgram);

    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();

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
