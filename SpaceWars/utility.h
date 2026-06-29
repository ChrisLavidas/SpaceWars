#pragma once
#include <cmath>

// AABB collision: checks if two centered rectangles overlap
inline bool checkCollision(float cx1, float cy1, float w1, float h1,
                           float cx2, float cy2, float w2, float h2)
{
    return (fabs(cx1 - cx2) * 2.0f < (w1 + w2)) &&
           (fabs(cy1 - cy2) * 2.0f < (h1 + h2));
}
