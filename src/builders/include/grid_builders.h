
#pragma once
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include "ogl_core_types.h"
#include "shader_utils.h"
#include <array>
#include <string>
#include <iostream>

enum class Dim { twoDim, threeDim };

struct GridConfig {
    std::array<float, 4> gridColor;
    int verticalDivisions;
    int horizontalDivisions; 
    Dim dim;
};

class GridBuilder{

    public: 
        
    explicit GridBuilder(const GridConfig& gridconfig):
            mgridDim(gridconfig.dim),
            mgridColor(gridconfig.gridColor),
            mVerticalDivisions(gridconfig.verticalDivisions),
            mHorizontalDivisions(gridconfig.horizontalDivisions)
            {
            }                 
    Mesh drawGrid();

    private:
    Dim mgridDim;
    std::array<float, 4> mgridColor;
    int mVerticalDivisions;
    int mHorizontalDivisions; 

};

