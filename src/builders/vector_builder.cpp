
#include <GL/glew.h>
#include <GLFW/glfw3.h>

#include "vector_builder.h"
 


#include <typeinfo>

#include "shader_utils.h"

#include <array>
#include <string>

#include <iostream>
#include <limits>  // for infinity
#include <cmath>   // for isinf()


static inline float length2d(float x, float y){
    return std::sqrt(x*x + y*y);
}

static inline void normalize2d(float& x, float& y){
    float L = length2d(x,y);
    if (L > 0.0f)
    {
        x /= L;
        y /= L;
    }
}

float prependicularSlope(float m){

    if(m ==0.0f){
        return std::numeric_limits<float>::infinity();
    }
    if (std::isinf(m)){
        return 0.0f;
    }
    return -1.0f/m;

}


Triangle arrowHeadAtTip(const Vector& v, float arrowLen, float arrowWidth){

    float dx = v.head[0] - v.tail[0];
    float dy = v.head[1] - v.tail[1];
    float L = length2d(dx, dy);

    Triangle tri{};

    if(L ==0)
    {
        tri.tip[0] = tri.left[0] = tri.right[0] = v.head[0];
        tri.tip[1] = tri.left[1] = tri.right[1] = v.head[1];
        return tri;
    }

    float ux = dx/ L, uy = dy/ L;
    float px = -uy, py = ux;


    tri.tip[0] = v.head[0];
    tri.tip[1] = v.head[1];

    float baseCX = tri.tip[0] - arrowLen * ux;
    float baseCY = tri.tip[1] - arrowLen * uy;

    float halfW = 0.5f * arrowWidth;

    tri.left[0] = baseCX + halfW * px;
    tri.left[1] = baseCY + halfW * py;

    tri.right[0] = baseCX - halfW * px;
    tri.right[1] = baseCY - halfW * py;

    return tri;

}


Mesh VectorBuilder::drawVectors(){

    Mesh vectorVisualizer;

    Triangle tipOfArrow = arrowHeadAtTip(mvec1,0.03, 0.03);

    vectorVisualizer.vertices.push_back(mvec1.tail[0]);
    vectorVisualizer.vertices.push_back(mvec1.tail[1]);
    vectorVisualizer.vertices.push_back(0.0f);

    vectorVisualizer.vertices.push_back(mvec1.head[0]);
    vectorVisualizer.vertices.push_back(mvec1.head[1]);
    vectorVisualizer.vertices.push_back(0.0f);

    vectorVisualizer.vertices.push_back(tipOfArrow.left[0]);
    vectorVisualizer.vertices.push_back(tipOfArrow.left[1]);
    vectorVisualizer.vertices.push_back(0.0f);
    
    vectorVisualizer.vertices.push_back(tipOfArrow.right[0]);
    vectorVisualizer.vertices.push_back(tipOfArrow.right[1]);
    vectorVisualizer.vertices.push_back(0.0f);

    vectorVisualizer.vertices.push_back(tipOfArrow.tip[0]);
    vectorVisualizer.vertices.push_back(tipOfArrow.tip[1]);
    vectorVisualizer.vertices.push_back(0.0f);

    // To draw the Vector
    vectorVisualizer.indices.push_back(0);
    vectorVisualizer.indices.push_back(1);

    // To draw the Arrow head
    vectorVisualizer.indices.push_back(4);
    vectorVisualizer.indices.push_back(3);

    vectorVisualizer.indices.push_back(3);
    vectorVisualizer.indices.push_back(2);

    vectorVisualizer.indices.push_back(2);
    vectorVisualizer.indices.push_back(4);

    return vectorVisualizer;




}
