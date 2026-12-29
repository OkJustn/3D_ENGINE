#pragma once
#include "objects.hpp"
#include <cmath>

Point addVector(const Point &v1, const Point &v2) 
{
    return Point {v1.x+v2.x, v1.y+v2.y, v1.z+v2.z,};
}

Point subtVector(const Point &v1, const Point &v2) 
{
    return Point {v1.x-v2.x, v1.y-v2.y, v1.z-v2.z,};
}

float dotProdVec(const Point &v1, const Point &v2) 
{
    return v1.x*v2.x + v1.y*v2.y + v1.z*v2.z;
}

Point crossProdVec(const Point &v1, const Point &v2) 
{
    Point cross = {v1.y*v2.z - v1.z*v2.y, 
           -(v1.x*v2.z - v1.z*v2.x), 
             v1.x*v2.y - v1.y*v2.x};

    return cross;
}

void normalizeVec(Point &v)
{
    float mag = sqrt(v.x*v.x + v.y*v.y + v.z*v.z);

    if (mag != 0.0f) {
        v.x /= mag;
        v.y /= mag;
        v.z /= mag;
    }
}

Mat4x4 Mat4x4Multiply(const Mat4x4 &m1, const Mat4x4 &m2)
{
    Mat4x4 resultant;
    for (int r = 0; r < 4; r++)        
    {
        for (int c = 0; c < 4; c++)    
        {
            float dot = 0.0f;
            for (int k = 0; k < 4; k++) 
            {
                dot += m1.m[r][k] * m2.m[k][c];
            }
            resultant.m[r][c] = dot;
        }
    }
    return resultant;
}