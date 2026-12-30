// Functions of gamebryo/corelibs/nimain/NiMath in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>

// @f4 0x141ba8930  gamebryo/corelibs/nimain/NiMath.cpp:22
extern float NI_HALF_PI_NiMath;

// A polynomial arc tangent of y/x, placed in the quadrant given by the signs of x and y.
float NiFastATan2(float fY, float fX)
{
    if (fX == 0.0f && fY == 0.0f) {
        return 0.0f;
    }
    float base = 0.0f;
    float ratio;
    if (fabsf(fY) > fabsf(fX)) {
        ratio = fX / fY;
        if (ratio > 0.0f) {
            base = NI_HALF_PI_NiMath;
        } else if (ratio < 0.0f) {
            base = -NI_HALF_PI_NiMath;
        } else {
            return fY > 0.0f ? NI_HALF_PI_NiMath : -NI_HALF_PI_NiMath;
        }
    } else {
        ratio = fY / fX;
        if (ratio == 0.0f) {
            return fX > 0.0f ? 0.0f : 3.14159274f;
        }
    }
    float square = ratio * ratio;
    float result = ((((square * 0.0208351f - 0.085133f) * square + 0.180141f) * square - 0.3302995f) * square + 0.999866f) * ratio;
    if (base != 0.0f) {
        result = base - result;
    }
    if (fY < 0.0f && fX < 0.0f) {
        result += -3.14159274f;
    }
    if (fY > 0.0f && fX < 0.0f) {
        result += 3.14159274f;
    }
    return result;
}
