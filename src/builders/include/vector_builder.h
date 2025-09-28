
#include <GL/glew.h>
#include <GLFW/glfw3.h>

#include "shader_utils.h"
#include "math_types.h"
#include "ogl_core_types.h"

#include <array>
#include <string>

#include <iostream>

// What is the plan for today?
// I have already created a grid. Next, I wanted to draw a white line in the middle to show the coordinate system
// Next I want to have atleast different types of vector manipulation done on atleast two vectors

// That means in the constructor i have to give two vectors as an input. Vector is nothing but an array of x0,y0  
// x1,y1 - so it has magnitude and direction 
// probably it will be a good idea to define an array with x0,y0,x1,y1 


class VectorBuilder
{
    public:
    explicit VectorBuilder(const Vector& vec1, ColorRgba vecColor,  Mesh* vectorMesh = nullptr): 
    mvec1 (vec1),
    mvecColor (vecColor),
    mvectorMesh (vectorMesh)
    {

    }

    void drawVectors();
    


    private:
    Vector mvec1;
    Mesh* mvectorMesh;
    ColorRgba mvecColor;







};



