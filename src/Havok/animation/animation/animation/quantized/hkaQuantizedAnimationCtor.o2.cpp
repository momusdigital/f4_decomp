// Functions of Havok/animation/animation/animation/quantized/hkaQuantizedAnimationCtor in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkaQuantizedAnimationCtor
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141fa9c50  Havok/animation/animation/animation/quantized/hkaQuantizedAnimationCtor.cpp:491
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkaQuantizedAnimationCtor
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

class hkaQuantizedAnimationBuilder {
public:
    struct Range { hkSimdFloat32 m_minimum, m_span; };
    struct StaticRotation { hkQuaternionf m_value; hkUint16 m_boneElement; };
    struct DynamicRotation { hkUint16 m_trackElement, m_boneElement; };
    static void identifyRotations(hkUint16, hkUint16, const Range*, const float*, float,
        hkArray<StaticRotation>&, hkArray<DynamicRotation>&);
};

// src: PC_PDB_2019 0x141fa9c50
void hkaQuantizedAnimationBuilder::identifyRotations(hkUint16 track, hkUint16 bone, const Range* rangeBase,
    const float* referenceBase, float tol, hkArray<StaticRotation>& staticElementsOut,
    hkArray<DynamicRotation>& dynamicElementsOut) {
    bool isReferencePositive[4] = {false, false, false, false};
    bool isReferenceNegative[4] = {false, false, false, false};
    hkSimdFloat32 tolerance = hkSimdFloat32::fromFloat(tol);
    hkUint16 trackElement = hkUint16(3 * track + 1);
    hkUint16 boneElement = hkUint16(3 * bone + 1);
    hkVector4f vmin, vspan;
    vmin.setZero();
    vspan.setZero();
    for (int i = 0; i < 4; ++i) {
        int element = track * 12 + 4 + i;
        const Range& range = rangeBase[element];
        hkSimdFloat32 ref;
        ref.load<1>(referenceBase + element);
        if (range.m_span.isLessEqual(tolerance + tolerance)) {
            if (range.m_minimum >= ref - tolerance && range.m_minimum + range.m_span <= ref + tolerance)
                isReferencePositive[i] = true;
            if (range.m_minimum >= -ref - tolerance && range.m_minimum + range.m_span <= -ref + tolerance)
                isReferenceNegative[i] = true;
            vmin.setComponent(i, range.m_minimum);
            vspan.setComponent(i, range.m_span);
        } else {
            DynamicRotation d;
            d.m_boneElement = boneElement;
            d.m_trackElement = trackElement;
            dynamicElementsOut.pushBack(d);
            return;
        }
    }
    if (isReferencePositive[0] && isReferencePositive[1] && isReferencePositive[2] && isReferencePositive[3]) return;
    if (isReferenceNegative[0] && isReferenceNegative[1] && isReferenceNegative[2] && isReferenceNegative[3]) return;
    StaticRotation s;
    s.m_boneElement = boneElement;
    s.m_value.m_vec.setAddMul(vmin, vspan, hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
    s.m_value.m_vec.normalize<4>();
    staticElementsOut.pushBack(s);
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
