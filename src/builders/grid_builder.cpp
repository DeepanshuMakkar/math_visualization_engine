
#include <GL/glew.h>
#include <GLFW/glfw3.h>

#include "grid_builders.h"


#include <typeinfo>

#include "shader_utils.h"

#include <array>
#include <string>

#include <iostream>



Mesh GridBuilder::drawGrid()
{
    Mesh gridMesh;

    // Define the vertices for the grid 
    // Vertices needs to be define in the normalized device coordinates
    // i.e. -1.0 to 1.0 

    // For tomrrow - complete the Grid rendering using openGL
    
    // Define vertices top bottom and move from x0,y0 -- > x0 + delta, y0 and so on 
    // Define vertices left right and move from x0,y0 -- > x0 + delta, y0 and so on 

    // Define indices 
    //          (x0 , yo) 1 - (x0, yMax) 2  
    //          (x0 + delta , yo) 3 - (x0 + delta, yMax) 4

    // How to define the Max number of lines (should they be defined by the screen resolution?)
    // Should they be just defined as the max, which is the normalized screen corrdinates because that
    // is what we see 

    float min_ndc = -1.0f;
    float max_ndc = 1.0f;

    // bool is_first_iteration_done = true;
    int counter=0;

    // How to normalize (-1.0 - 1.0)
    //  spcing should define the lower and upper limit 
    // 1000 spacing - so that means  -( upper -lower/ range )

    // Normalize first into unit box [0,1] i.e 

    //         x - xmin             x - 0                    x
    // Z =  --------------   =  --------------   =  z =   -------
    //       xmax - xmin           1000 - 0                 1000

    // So here 0 --> 0
    //  500 --> 0.5 
    //  1000 --> 1 


    //  Strech and shift to [-1,1]

    //  [0, 1] -- has length 1
    //  [-1, 1] -- has length 2, and it's centered around 0

    // Stretch by 2 -- > multiply by 2 
    //   Z' = 2 (Z)
    
    //  Shift left by 1 --> subtract 1     
    //  Y = 2 (Z) -1

    //           x
    //  Y = 2 (-----)  - 1 
    //         1000

    std::cout << "Num Vertical Divisions" << mVerticalDivisions << std::endl;
    std::cout << "Num Horizontal Divisions" << mHorizontalDivisions << std::endl;


    float vert_value_x;
    for(float x = 0; x < mVerticalDivisions; ++x)
    {
                
        vert_value_x = (2 * ( x / mVerticalDivisions)) - 1;


        // X0, Y0
        // X coordinate should be top left that is -0.5
        gridMesh.vertices.push_back(vert_value_x);
        // Y coordinate should also top left that is -0.5
        gridMesh.vertices.push_back(min_ndc);
        gridMesh.vertices.push_back(0.0f);

        // X0, Y0
        // X coordinate should be top left that is -0.5
        gridMesh.vertices.push_back(vert_value_x);
        // Y coordinate should also top left that is -0.5
        gridMesh.vertices.push_back(max_ndc);
        gridMesh.vertices.push_back(0.0f);
        
        // std::cout << "counter value: " << counter << std::endl;
        gridMesh.indices.push_back(counter);
        gridMesh.indices.push_back(counter+1);
        counter +=2;

    }

    float vert_value_y;
    for(float y = 0; y < mHorizontalDivisions; ++y)
    {
                
        vert_value_y = (2 * ( y / mVerticalDivisions)) - 1;


        // X0, Y0
        // X coordinate should be top left that is -0.5
        gridMesh.vertices.push_back(min_ndc);
        // Y coordinate should also top left that is -0.5
        gridMesh.vertices.push_back(vert_value_y);
        gridMesh.vertices.push_back(0.0f);

        // X0, Y0
        // X coordinate should be top left that is -0.5
        gridMesh.vertices.push_back(max_ndc);
        // Y coordinate should also top left that is -0.5
        gridMesh.vertices.push_back(vert_value_y);
        gridMesh.vertices.push_back(0.0f);
        
        // std::cout << "counter value: " << counter << std::endl;
        gridMesh.indices.push_back(counter);
        gridMesh.indices.push_back(counter+1);
        counter +=2;

    }



    return gridMesh;
}


