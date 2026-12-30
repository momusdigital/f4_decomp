// Functions of bspathfinding/IPathFollowerState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x142567960  bspathfinding/IPathFollowerState.cpp:105
extern const float real_7f7fffff;  // the "to the end" marker

float BSPathingSolution_ComputeDistanceBetweenParameters(void* path, float start, float end);

// Measures the path (+0x28) from the position at +0x48 to `end` (BSPathingSolution_ComputeDistanceBetweenParameters); the marker real_7f7fffff means its
// last point. Returns 0 when the position is already past the end.
float IPathFollowerStateUtils_GetDistanceToParameter(char* arDataC, float afNextNodeParameter)
{
    char* path = *reinterpret_cast<char**>(arDataC + 0x28);
    if (afNextNodeParameter == real_7f7fffff) {
        afNextNodeParameter = static_cast<float>(*reinterpret_cast<uint32_t*>(path + 0xA0) - 1);
    }
    float start = *reinterpret_cast<float*>(arDataC + 0x48);
    if (start < afNextNodeParameter) {
        return BSPathingSolution_ComputeDistanceBetweenParameters(*reinterpret_cast<char**>(arDataC + 0x28), start, afNextNodeParameter);
    }
    return 0.0f;
}
