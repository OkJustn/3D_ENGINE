#pragma once
#include <vector>
#include <cmath>
#include <vector>
#include <cmath>
#include <sstream>
#include <fstream>
#include <iostream>
#include <algorithm>

struct Point
{
    float x;
    float y;
    float z;

};

struct Triangle
{
    Point p[3];
};

struct Mat4x4
{
    float m[4][4] = { 0 };

};

void multiplyMatrixVector(Point &i, Point &o, Mat4x4 m)
{
    o.x = i.x * m.m[0][0] + i.y * m.m[1][0] + i.z * m.m[2][0] + m.m[3][0];
    o.y = i.x * m.m[0][1] + i.y * m.m[1][1] + i.z * m.m[2][1] + m.m[3][1];
    o.z = i.x * m.m[0][2] + i.y * m.m[1][2] + i.z * m.m[2][2] + m.m[3][2];
    float w = i.x * m.m[0][3] + i.y * m.m[1][3] + i.z * m.m[2][3] + m.m[3][3];

    if (w != 0.0f)
    {
        o.x /= w; 
        o.y /= w; 
        o.z /= w;
    }
}

struct Mesh3D
{
    std::vector<Triangle> triangles;
    std::vector<Triangle> sortedTriangles;
    unsigned char shade = '0';
    
    float degRot = 0;
    Point coords = {0, 0, 0};

    Mat4x4 getMatRotz() {
        Mat4x4 matRotZ = {{
        {std::cos(degRot),  std::sin(degRot), 0.0f, 0.0f},
        {-std::sin(degRot), std::cos(degRot), 0.0f, 0.0f},
        {0.0f, 0.0f, 1.0f, 0.0f},
        {0.0f, 0.0f, 0.0f, 1.0f}
        }};
        return matRotZ;
    }

     Mat4x4 getMatRoty() {
        Mat4x4 matRotY = {{
        {std::cos(degRot), 0.0f, std::sinf(degRot), 0.0f},
        {0.0f, 1.0f, 0.0f, 0.0f},
        {-std::sinf(degRot),0.0f, std::cosf(degRot), 0.0f},
        {0.0f, 0.0f, 0.0f, 1.0f}
        }};
        return matRotY;
    }

    void parseObj (const std::string &path) 
    {
        std::ifstream file(path);
        std::string line;
        std::vector<Point> vecPool;

        if (!file.is_open())
        {
            std::cout << "Cannot load obj file" << path;
            return;
        }

        while (std::getline(file, line)) 
        {
            std::stringstream ss(line);
            
            char type = '\0';

            ss >> type;

            if (type == 'v') 
            { // place vector in the temp vector pool
                Point point;
                ss >> point.x >> point.y >> point.z;
                vecPool.push_back(point);
                
            } else if (type == 'f') {
                // generate a triangle based on indices defined by faces
                Triangle triangle;
                int index = 0;
                for (int i = 0; i<3; i++) 
                {
                    ss >> index;
                    index--;
                    triangle.p[i] = vecPool[index]; 
                }
                triangles.push_back(triangle);
            } 
        }
    }


};

struct Camera3d
{
    Point coords = {0, 0, 0};
};

struct Light
{
    Point direction = {0, 0, 1};
};
