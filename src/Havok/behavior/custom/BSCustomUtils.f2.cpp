// Functions of Havok/behavior/custom/BSCustomUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <math.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x142008b00  Havok/behavior/custom/BSCustomUtils.cpp:20
namespace ns_BSCustomUtils_CalcTimeDeltaAdjustedGain {
// float BSCustomUtils::CalcTimeDeltaAdjustedGain(float aGain, float aTimeStep)
// src: PC_PDB_2019 0x142008b00
inline float Clamp(const float& value, const float& low, const float& high)
{
    return _mm_cvtss_f32(_mm_min_ss(_mm_max_ss(_mm_load_ss(&value), _mm_load_ss(&low)), _mm_load_ss(&high)));
}

namespace BSCustomUtils {

// src: PC_PDB_2019 0x142008b00
float CalcTimeDeltaAdjustedGain(float aGain, float aTimeStep)
{
    if (aGain == 1.0f)
        return aGain;
    return Clamp(aGain * aTimeStep * 30.0f, 0.0f, 1.0f);
}

}
}   // namespace ns_BSCustomUtils_CalcTimeDeltaAdjustedGain

// @f4 0x142008b50  Havok/behavior/custom/BSCustomUtils.cpp:31
struct Object;

struct Object
{
    float m0; // +0x0
};

float fmodf_2(float, float);

void BSCustomUtils_Wrap(Object* apArg1, float apArg2, float apArg3)
{
    if (apArg2 <= apArg3)
    {
        float value3;
        if (apArg1->m0 > apArg3)
        {
            float result = fmodf_2(apArg1->m0 - apArg2, apArg3 - apArg2);
            value3 = result + apArg2;
        }
        else
        {
            if (apArg1->m0 >= apArg2)
            {
                return;
            }
            float result2 = fmodf_2(apArg1->m0 - apArg2, apArg3 - apArg2);
            value3 = result2 + apArg3;
        }
        apArg1->m0 = value3;
    }
}

// @f4 0x142008c40  Havok/behavior/custom/BSCustomUtils.cpp:64
namespace ns_BSCustomUtils_ComputeYawOffsetBetweenVectors {

namespace BSCustomUtils
{
float ComputeYawOffsetBetweenVectors(const hkVector4f& arVectorFrom, const hkVector4f& arVectorTo);
}

float BSCustomUtils::ComputeYawOffsetBetweenVectors(const hkVector4f& arVectorFrom, const hkVector4f& arVectorTo)
{
    float fOffset = atan2f(arVectorTo(0), arVectorTo(1)) - atan2f(arVectorFrom(0), arVectorFrom(1));
    if (fOffset < -3.14159274f)
        fOffset += 6.28318548f;
    if (fOffset > 3.14159274f)
        fOffset += -6.28318548f;
    return fOffset;
}
}   // namespace ns_BSCustomUtils_ComputeYawOffsetBetweenVectors

// @f4 0x142008cb0  Havok/behavior/custom/BSCustomUtils.cpp:82
namespace ns_BSCustomUtils_ComputePitchOffsetBetweenVectors {
extern "C" float atan2f(float y, float x);
// src: PC_PDB_2019 0x142008cb0
extern "C" float real_c0490fdb;
extern "C" float real_40c90fdb;
extern "C" float real_40490fdb;
extern "C" float real_c0c90fdb;
struct hkVector4f { float x, y, z; };
float BSCustomUtils_ComputePitchOffsetBetweenVectors(const hkVector4f& self, const hkVector4f* arVectorTo)
{
    float len2 = arVectorTo->x * arVectorTo->x + arVectorTo->y * arVectorTo->y;
    __m128 sv = _mm_load_ss(&len2);
    sv = _mm_sqrt_ss(sv);
    float len = _mm_cvtss_f32(sv);
    float a = atan2f(arVectorTo->z, len);
    float b = atan2f(self.z, len);
    float d = a - b;
    if (d < real_c0490fdb) d = real_40c90fdb + d;
    if (d > real_40490fdb) d += real_c0c90fdb;
    return d;
}
}   // namespace ns_BSCustomUtils_ComputePitchOffsetBetweenVectors
