cmake_minimum_required(VERSION 3.17)
project(grid)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(GLEW REQUIRED)
find_package(glfw3 REQUIRED)
find_package(OpenCV REQUIRED)

# --- ImGui paths
set(IMGUI_DIR ${CMAKE_SOURCE_DIR}/external_dependencies/imgui)

# ImGui core sources
set(IMGUI_SOURCES
    ${IMGUI_DIR}/imgui.cpp
    ${IMGUI_DIR}/imgui_draw.cpp
    ${IMGUI_DIR}/imgui_tables.cpp
    ${IMGUI_DIR}/imgui_widgets.cpp
)

# ImGui backends (GLFW + OpenGL3)
list(APPEND IMGUI_SOURCES
    ${IMGUI_DIR}/backends/imgui_impl_glfw.cpp
    ${IMGUI_DIR}/backends/imgui_impl_opengl3.cpp
)

add_executable(${PROJECT_NAME}
    #src/run/main.cpp
    src/run/trignometery_visualizer.cpp
    src/ogl/core/shader_utils.cpp
    src/builders/grid_builder.cpp
    src/builders/vector_builder.cpp
    ${IMGUI_SOURCES}
)

target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/src/math/include
    ${CMAKE_SOURCE_DIR}/src/ogl/core/include
    ${CMAKE_SOURCE_DIR}/src/types/
    ${CMAKE_SOURCE_DIR}/src/builders/include
    ${OpenCV_INCLUDE_DIRS}

    # ImGui includes
    ${IMGUI_DIR}
    ${IMGUI_DIR}/backends
)

# Using GLEW as the OpenGL loader:
target_compile_definitions(${PROJECT_NAME} PRIVATE IMGUI_IMPL_OPENGL_LOADER_GLEW)

target_link_libraries(${PROJECT_NAME}
    PRIVATE
    GLEW::GLEW
    glfw
    GL
    dl
    ${OpenCV_LIBS}
)

