#include <cmath>
#include "objects.hpp"
#include "objectsList.hpp"
#include "raylib-6.2_win32_mingw-w64/include/raylib.h"
#include "operations.hpp"

float fov = 90.0f * (M_PI / 180.0f);
float h = 600.0f;
float w = 800.0f;
float a = h/w;
float znear = 1.0f;
float zfar = 10.0f;

Mat4x4 matProj = {{ 
    {a * (1/std::tan(fov/2)), 0, 0, 0},
    {0,(1/std::tan(fov/2)), 0, 0},
    {0, 0, zfar/(zfar - znear), 1},
    {0, 0, zfar*(-znear/(zfar - znear)), 0}
}};

int main()
{
    int screenWidth = w;
    int screenHeight = h;

    Camera3d cam;
    Light light;
    Mesh3D jet;
    jet.parseObj("jet.obj");

    InitWindow(screenWidth, screenHeight, "3D Engine");
    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(BLACK);

        Triangle transformedTri;
        Mat4x4 transformedMat = Mat4x4Multiply(jet.getMatRotz(), jet.getMatRoty());
        // process cube mesh
        for (Triangle triangle : jet.triangles) 
        {
            for (int i = 0; i<3; i++) 
            {
                // rotate z
                multiplyMatrixVector(triangle.p[i], transformedTri.p[i], transformedMat);

                transformedTri.p[i].z += 5.0f;
                // projection   
            }
            // save current triangles to z sorted array
            jet.sortedTriangles.push_back(transformedTri);
        }

        // sort triangles after proj calculations for painter's alg
        std::sort(jet.sortedTriangles.begin(), jet.sortedTriangles.end(), [](Triangle t1, Triangle t2) 
                    {
                        float zAve1 = (t1.p[0].z + t1.p[1].z + t1.p[2].z)/3;
                        float zAve2 = (t2.p[0].z + t2.p[1].z + t2.p[2].z)/3;

                        return zAve1 > zAve2;
                    }
        ); 

        // render sorted triangles
        for (Triangle triangle: jet.sortedTriangles)
        {
            // create 2 vec to form a normal of a plane
            Point vec1, vec2;
            vec1 = subtVector(triangle.p[1], triangle.p[0]);
            vec2 = subtVector(triangle.p[2], triangle.p[0]);

            // vec2 x vec1, points inwards
            Point crossProd = crossProdVec(vec2, vec1);
            // turn to unit vector
            normalizeVec(crossProd);

            Point camVec = subtVector(triangle.p[0], cam.coords);
            // turn to unit vector
            normalizeVec(camVec);

            float dotProdCam = dotProdVec(crossProd, camVec);
            
            // render if parallel
            if (dotProdCam > 0) 
            {
                Triangle projP;
                for (int i = 0; i<3; i++) 
                {
                    multiplyMatrixVector(triangle.p[i], projP.p[i], matProj);

                    // scale and shift to screen dimensions
                    projP.p[i].x = (projP.p[i].x+1.0f)*0.5f*w;
                    projP.p[i].y = (projP.p[i].y+1.0f)*0.5f*h;
                }

                float lightDotProd = dotProdVec(light.direction, crossProd);
                // map dot product to 0-255
                lightDotProd = (lightDotProd + 1) * (255.0f/2.0f);
                // color uses char
                jet.shade = lightDotProd;
    
                // render
                DrawTriangle({projP.p[0].x, projP.p[0].y},
                            {projP.p[1].x, projP.p[1].y},
                            {projP.p[2].x, projP.p[2].y},
                            {jet.shade, jet.shade, jet.shade, 255});

                // wire frame
                DrawLine(projP.p[0].x, projP.p[0].y, projP.p[1].x, projP.p[1].y, GRAY);
                DrawLine(projP.p[1].x, projP.p[1].y, projP.p[2].x, projP.p[2].y, GRAY);
                DrawLine(projP.p[2].x, projP.p[2].y, projP.p[0].x, projP.p[0].y, GRAY);
                
            }
 
        }

        // update mesh rotations
        jet.degRot += 0.5f*(M_PI/180);

        jet.sortedTriangles.clear();    
        EndDrawing();
    }

    CloseWindow();
    return 0;
}