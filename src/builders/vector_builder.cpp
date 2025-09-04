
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


void VectorBuilder::drawVectors(){
    if (!mvectorMesh) return;


    Triangle tipOfArrow = arrowHeadAtTip(mvec1,0.03, 0.03);
    constexpr uint32_t kFloatsPerVertex = 7;
    const uint32_t base = static_cast<uint32_t>(mvectorMesh->vertices.size() / kFloatsPerVertex);

    auto pushVC = [&](float x, float y, float z) {
        mvectorMesh->vertices.push_back(x);
        mvectorMesh->vertices.push_back(y);
        mvectorMesh->vertices.push_back(z);
        mvectorMesh->vertices.push_back(mvecColor.r);
        mvectorMesh->vertices.push_back(mvecColor.g);
        mvectorMesh->vertices.push_back(mvecColor.b);
        mvectorMesh->vertices.push_back(mvecColor.a);
    };


    // 5 vertices: tail(0), head(1), left(2), right(3), tip(4)
    pushVC(mvec1.tail[0],     mvec1.tail[1],     0.0f); // base+0
    pushVC(mvec1.head[0],     mvec1.head[1],     0.0f); // base+1
    pushVC(tipOfArrow.left[0],       tipOfArrow.left[1],       0.0f); // base+2
    pushVC(tipOfArrow.right[0],      tipOfArrow.right[1],      0.0f); // base+3
    pushVC(tipOfArrow.tip[0],        tipOfArrow.tip[1],        0.0f); // base+4

        // Shaft (line)
    mvectorMesh->indices.push_back(base + 0);
    mvectorMesh->indices.push_back(base + 1);

    // Arrowhead outline (lines)
    mvectorMesh->indices.push_back(base + 4);
    mvectorMesh->indices.push_back(base + 3);
    mvectorMesh->indices.push_back(base + 3);
    mvectorMesh->indices.push_back(base + 2);
    mvectorMesh->indices.push_back(base + 2);
    mvectorMesh->indices.push_back(base + 4);


}
