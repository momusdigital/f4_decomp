// Functions of Umbra/Frustum in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <math.h>
#include <string.h>
#include <atomic>

// @f4 0x1428a76b0
namespace Umbra
{
class Frustum
{
 public:
    Frustum(float fovY, float aspect, float zNear, float zFar);

    float left;
    float right;
    float top;
    float bottom;
    float zNear;
    float zFar;
    int type;
};

// src: PDB 1.10.155 0x1428a76b0 (Umbra::Frustum::Frustum(float, float, float, float))
Frustum::Frustum(float fovY, float aspect, float zNear_, float zFar_)
    : left(0.0f), right(0.0f), top(0.0f), bottom(0.0f), zNear(0.0f), zFar(0.0f), type(0)
{
    if (zNear_ > 0.0f && zFar_ > zNear_ && fovY > 0.0f && fovY < 3.1415925f && aspect > 0.0f)
    {
        float h = tanf(fovY * 0.5f) * zNear_;
        zNear = zNear_;
        zFar = zFar_;
        top = h;
        bottom = -h;
        right = h * aspect;
        left = -right;
    }
}
}
