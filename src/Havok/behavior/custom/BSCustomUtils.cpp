// Functions of Havok/behavior/custom/BSCustomUtils in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include "shared/Vector4.h"

// @f4 0x142008aa0  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:104
// Reciprocal square root of four values with one Newton-Raphson refinement step.
__m128 hkMath_quadReciprocalSquareRoot_BSCustomUtils(const Vector4* vector)
{
    const __m128 estimate = _mm_rsqrt_ps(vector->value);
    const __m128 squared = _mm_mul_ps(_mm_mul_ps(vector->value, estimate), estimate);
    const __m128 residual = _mm_sub_ps(_mm_set1_ps(3.0f), squared);
    return _mm_mul_ps(residual, _mm_mul_ps(_mm_set1_ps(0.5f), estimate));
}

// @f4 0x142008ad0  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:220
float hkMath_sqrt_BSCustomUtils(const float r)
{
    __m128 value = _mm_load_ss(&r);
    return _mm_cvtss_f32(_mm_sqrt_ss(value));
}

// @f4 0x142008af0  Havok/common/base/math/functions/hkmathfuncs.h:280
void atan2f_2();

void hkMath_atan2(void)
{
    atan2f_2();
    return;
}

// @f4 0x142008bc0  Havok/behavior/custom/BSCustomUtils.cpp:52
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace ns_BSCustomUtils_GetVectorRotation {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2


namespace BSCustomUtils {
void GetVectorRotation(const hkQuaternionf &arQuat, const hkVector4f &arInVector, hkVector4f &arOutVector);
}

// src: PC_PDB_2019 0x142008bc0
void BSCustomUtils::GetVectorRotation(const hkQuaternionf &arQuat, const hkVector4f &arInVector, hkVector4f &arOutVector) {
    arOutVector.setRotatedDir(arQuat, arInVector);
    arOutVector.normalize<3>();
}
}   // namespace ns_BSCustomUtils_GetVectorRotation
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x142008d50  Havok/behavior/custom/BSCustomUtils.cpp:98
namespace ns_BSCustomUtils_Lerp {
// src: PC_PDB_2019 0x142008d50

namespace BSCustomUtils
{
    // Linear interpolation from aValue1 to aValue2, aPct of the way.
    // src: PC_PDB_2019 0x142008d50
    float Lerp(float aValue1, float aValue2, float aPct)
    {
        return aValue1 + (aValue2 - aValue1) * aPct;
    }
}
}   // namespace ns_BSCustomUtils_Lerp

// @f4 0x142008d70  Havok/behavior/custom/BSCustomUtils.cpp:108
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace ns_BSCustomUtils_Slerp {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2


namespace BSCustomUtils {
float Lerp(float aStart, float aEnd, float aPct);
void Slerp(const hkQuaternionf &aQuat1C, const hkQuaternionf &aQuat2C, float aPct, hkQuaternionf &arResult);
}

// src: PC_PDB_2019 0x142008d70
void BSCustomUtils::Slerp(const hkQuaternionf &aQuat1C, const hkQuaternionf &aQuat2C, float aPct, hkQuaternionf &arResult) {
    arResult.m_vec(0) = Lerp(aQuat1C.m_vec(0), aQuat2C.m_vec(0), aPct);
    arResult.m_vec(1) = Lerp(aQuat1C.m_vec(1), aQuat2C.m_vec(1), aPct);
    arResult.m_vec(2) = Lerp(aQuat1C.m_vec(2), aQuat2C.m_vec(2), aPct);
    arResult.m_vec(3) = Lerp(aQuat1C.m_vec(3), aQuat2C.m_vec(3), aPct);
    arResult.normalize();
}
}   // namespace ns_BSCustomUtils_Slerp
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x142008e50  Havok/behavior/custom/BSCustomUtils.cpp:124
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace ns_BSCustomUtils_DrawDebugVector {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2


class hkDebugDisplay : public hkReferencedObject
{
public:
    void displayLine(const hkVector4f& start, const hkVector4f& end, unsigned int color, int id, int tag);
    void displayArrow(const hkVector4f& from, const hkVector4f& dir, unsigned int color, int id, int tag);
};
extern hkDebugDisplay* hkSingleton_hkDebugDisplay_s_instance;   // hkSingleton<hkDebugDisplay>::s_instance
extern int hkDebugDisplayProcess_m_tag;               // debug display tag

namespace BSCustomUtils {
void DrawDebugVector(const hkVector4f &arVectorC, const hkVector4f &arPosC, float aScale, int aiColor);
}

// src: PC_PDB_2019 0x142008e50
void BSCustomUtils::DrawDebugVector(const hkVector4f &arVectorC, const hkVector4f &arPosC, float aScale, int aiColor) {
    hkVector4f vecEnd;
    vecEnd.setAddMul(arPosC, arVectorC, hkSimdFloat32(aScale));
    hkSingleton_hkDebugDisplay_s_instance->displayLine(arPosC, vecEnd, aiColor, 0, hkDebugDisplayProcess_m_tag);
    hkVector4f vec;
    vec.setMul(arVectorC, hkSimdFloat32(10.0f));
    hkSingleton_hkDebugDisplay_s_instance->displayArrow(vecEnd, vec, aiColor, 0, hkDebugDisplayProcess_m_tag);
}
}   // namespace ns_BSCustomUtils_DrawDebugVector
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x142008ef0  Havok/behavior/custom/BSCustomUtils.cpp:146
namespace ns_BSCustomUtils_DrawDebugTripod {




namespace BSCustomUtils {
void DrawDebugVector(const hkVector4f& arVector, const hkVector4f& arOrigin, float aScale, int aiColor);
void DrawDebugTripod(const hkQsTransformf& arTransC, float aScale);

// src: PC_PDB_2019 0x142008ef0
void DrawDebugTripod(const hkQsTransformf& arTransC, float aScale) {
    if (arTransC.isOk(1e-3f)) {
        hkRotationf rot;
        rot.set(arTransC.m_rotation);
        DrawDebugVector(rot.getColumn(0), arTransC.m_translation, aScale, static_cast<int>(0xFFB84949));
        DrawDebugVector(rot.getColumn(1), arTransC.m_translation, aScale, static_cast<int>(0xFF49B84B));
        DrawDebugVector(rot.getColumn(2), arTransC.m_translation, aScale, static_cast<int>(0xFF4982B8));
    }
}
} // namespace BSCustomUtils
}   // namespace ns_BSCustomUtils_DrawDebugTripod
