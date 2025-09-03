cmake_minimum_required(VERSION 3.17)
project(grid)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(GLEW REQUIRED)
find_package(glfw3 REQUIRED)
find_package(OpenCV REQUIRED)



add_executable(${PROJECT_NAME}
    src/run/main.cpp
    src/ogl/core/shader_utils.cpp
    src/builders/grid_builder.cpp
    src/builders/vector_builder.cpp
    
)

target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/src/ogl/core/include
    ${CMAKE_SOURCE_DIR}/src/types/
    ${CMAKE_SOURCE_DIR}/src/builders/include
    ${OpenCV_INCLUDE_DIRS}
)

target_link_libraries(${PROJECT_NAME}
    PRIVATE
    GLEW::GLEW    
    glfw
    GL
    dl
    ${OpenCV_LIBS}
)