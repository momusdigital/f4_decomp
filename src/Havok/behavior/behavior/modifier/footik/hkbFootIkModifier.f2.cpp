// Functions of Havok/behavior/behavior/modifier/footik/hkbFootIkModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141edc4b0  Havok/behavior/behavior/modifier/footik/hkbFootIkModifier.cpp:987
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#undef hkSse_floatThree
#undef hkSse_floatHalf

class hkbFootIkModifier
{
    bool computePlaneForward(const hkVector4f points[], int numPoints, const hkVector4f& forward,
                             const hkVector4f& up, hkVector4f& planeForward);
};

// src: 1.10.163 symbol map
bool hkbFootIkModifier::computePlaneForward(const hkVector4f points[], int numPoints,
                                          const hkVector4f& forward, const hkVector4f& up,
                                          hkVector4f& planeForward)
{
    // Fit the up coordinate to the forward coordinate by least squares.
    const float count = static_cast<float>(numPoints);
    float xy = 0.0f;
    float y = 0.0f;
    float xx = 0.0f;
    float x = 0.0f;
    float xTranspose = 0.0f;
    for (ptrdiff_t i = 0; i < numPoints; ++i) {
        const float xCoord = points[i].dot<3>(forward).getReal();
        const float yCoord = points[i].dot<3>(up).getReal();
        x += xCoord;
        xy += yCoord * xCoord;
        y += yCoord;
        xx += xCoord * xCoord;
        xTranspose += xCoord;
    }

    const float diagonal = static_cast<float>(numPoints) * xx;
    const float offDiagonal = xTranspose * x;
    const float determinant = diagonal - offDiagonal;
    if (determinant == 0.0f) {
        return false;
    }

    const float invDet = 1.0f / determinant;
    const float inv11 = invDet * xx;
    const float inv10 = -(invDet * xTranspose);
    const float inv01 = -(invDet * x);
    const float inv00 = invDet * count;
    const float intercept = inv10 * xy + inv11 * y;
    const float slope = inv01 * y + inv00 * xy;

    hkVector4f pointAtZero;
    pointAtZero.setMul(up, hkSimdFloat32::convert(_mm_set1_ps(intercept)));
    const float heightAtOne = slope + intercept;
    hkVector4f pointAtOne;
    pointAtOne.setAddMul(forward, up, hkSimdFloat32::convert(_mm_set1_ps(heightAtOne)));
    planeForward.setSub(pointAtOne, pointAtZero);
    planeForward.normalize<3>();
    if (planeForward.dot<3>(forward).getReal() < 0.0f) {
        planeForward.mul(hkSimdFloat32::convert(_mm_set1_ps(-1.0f)));
    }
    return true;
}
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
