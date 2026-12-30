// Functions of shared/misc/Workshop in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiTransform.h"
#include "hkPlanarPrelude.h"
#include "TESObjectREFR.h"

// @f4 0x1401fc910  shared/misc/Workshop.cpp:619
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#define NIPOINT3COPY_SPECIAL_MEMBERS

class NiAVObject;
struct ReferenceBoundsMethods {
    void* beforeGet3D[140];
    NiAVObject* (*get3D)(const TESObjectREFR*);
    void* beforeBounds[6];
    // Both by-value point returns use caller storage in the second argument.
    NiPoint3* (*getBoundMin)(const TESObjectREFR*, NiPoint3*);
    NiPoint3* (*getBoundMax)(const TESObjectREFR*, NiPoint3*);
};
struct BodyBoundsVisitor {
    hkAabb& body;
    hkAabb& bounds;
};
extern float TESObjectREFR_GetModelBoundSize(const TESObjectREFR*);
extern unsigned BSVisit_TraverseScenegraphNPCollision_lambda_a927b49a(NiAVObject*, const BodyBoundsVisitor&);
extern const __m128 xmm_00000000bf800000bf800000bf800000, xmm_000000003f8000003f8000003f800000, g_vectorfConstants_18_m128_f32_0, vBS2HkScaleSC_Workshop;
extern float fBS2HkScaleSC_Workshop;
extern const __m128 DirectX_g_XMMask3;
extern const __m128i DirectX_g_XMIdentityR3;
static inline void SetMagPoint(hkVector4f &curPoint, hkVector4f &out, float x, float y) {
    curPoint(0) = x;
    curPoint(1) = y;
    out = curPoint;
}

// src: PC_PDB_2019 0x1401fc910
void BuildMagPoints(TESObjectREFR& arRefr, const NiPoint3& arCurLoc, const NiPoint3& arCurRot,
                    unsigned auiMagPointASize, hkVector4f* arMagPointA) {
    hkAabb aabb;
    aabb.m_min.m_quad = xmm_00000000bf800000bf800000bf800000;
    aabb.m_max.m_quad = xmm_000000003f8000003f8000003f800000;
    const ReferenceBoundsMethods* const* methods = reinterpret_cast<const ReferenceBoundsMethods* const*>(&arRefr);
    if (TESObjectREFR_GetModelBoundSize(&arRefr) > 0.0f) {
        NiPoint3 result;
        const NiPoint3& lo = *(*methods)->getBoundMin(&arRefr, &result);
        aabb.m_min(0) = fBS2HkScaleSC_Workshop * lo.x;
        aabb.m_min(1) = fBS2HkScaleSC_Workshop * lo.y;
        aabb.m_min(2) = fBS2HkScaleSC_Workshop * lo.z;
        aabb.m_min(3) = 0.0f;
        const NiPoint3& hi = *(*methods)->getBoundMax(&arRefr, &result);
        aabb.m_max(0) = fBS2HkScaleSC_Workshop * hi.x;
        aabb.m_max(1) = fBS2HkScaleSC_Workshop * hi.y;
        aabb.m_max(2) = fBS2HkScaleSC_Workshop * hi.z;
        aabb.m_max(3) = 0.0f;
    } else {
        hkAabb body;
        BodyBoundsVisitor transformBodyAABB = {body, aabb};
        BSVisit_TraverseScenegraphNPCollision_lambda_a927b49a((*methods)->get3D(&arRefr), transformBodyAABB);
    }
    hkVector4f mid;
    mid.m_quad = _mm_mul_ps(_mm_add_ps(aabb.m_max.m_quad, aabb.m_min.m_quad), g_vectorfConstants_18_m128_f32_0);
    const hkVector4f& lo = aabb.m_min;
    const hkVector4f& hi = aabb.m_max;
    hkVector4f curPoint;
    curPoint(2) = hi(2);
    SetMagPoint(curPoint, arMagPointA[0], hi(0), hi(1));
    SetMagPoint(curPoint, arMagPointA[1], hi(0), mid(1));
    SetMagPoint(curPoint, arMagPointA[2], hi(0), lo(1));
    SetMagPoint(curPoint, arMagPointA[3], lo(0), hi(1));
    SetMagPoint(curPoint, arMagPointA[4], mid(0), hi(1));
    SetMagPoint(curPoint, arMagPointA[5], mid(0), lo(1));
    SetMagPoint(curPoint, arMagPointA[6], lo(0), mid(1));
    SetMagPoint(curPoint, arMagPointA[7], lo(0), lo(1));
    SetMagPoint(curPoint, arMagPointA[8], mid(0), mid(1));
    curPoint(2) = mid(2);
    SetMagPoint(curPoint, arMagPointA[9], hi(0), hi(1));
    SetMagPoint(curPoint, arMagPointA[10], hi(0), mid(1));
    SetMagPoint(curPoint, arMagPointA[11], hi(0), lo(1));
    SetMagPoint(curPoint, arMagPointA[12], lo(0), hi(1));
    SetMagPoint(curPoint, arMagPointA[13], mid(0), hi(1));
    SetMagPoint(curPoint, arMagPointA[14], mid(0), lo(1));
    SetMagPoint(curPoint, arMagPointA[15], lo(0), mid(1));
    SetMagPoint(curPoint, arMagPointA[16], lo(0), lo(1));
    curPoint(2) = lo(2);
    SetMagPoint(curPoint, arMagPointA[17], hi(0), hi(1));
    SetMagPoint(curPoint, arMagPointA[18], hi(0), mid(1));
    SetMagPoint(curPoint, arMagPointA[19], hi(0), lo(1));
    SetMagPoint(curPoint, arMagPointA[20], lo(0), hi(1));
    SetMagPoint(curPoint, arMagPointA[21], mid(0), hi(1));
    SetMagPoint(curPoint, arMagPointA[22], mid(0), lo(1));
    SetMagPoint(curPoint, arMagPointA[23], lo(0), mid(1));
    SetMagPoint(curPoint, arMagPointA[24], lo(0), lo(1));
    SetMagPoint(curPoint, arMagPointA[25], mid(0), mid(1));
    NiTransform nitransf;
    nitransf.m_fScale = 1.0f;
    nitransf.m_Translate = arCurLoc;
    nitransf.m_Rotate.FromEulerAnglesZXY(arCurRot.z, arCurRot.x, arCurRot.y);
    hkTransformf hktransf;
    hktransf.getColumn(0).m_quad = _mm_and_ps(_mm_load_ps(nitransf.m_Rotate.m_pEntry[0].m_pt), DirectX_g_XMMask3);
    hktransf.getColumn(1).m_quad = _mm_and_ps(_mm_load_ps(nitransf.m_Rotate.m_pEntry[1].m_pt), DirectX_g_XMMask3);
    hktransf.getColumn(2).m_quad = _mm_and_ps(_mm_load_ps(nitransf.m_Rotate.m_pEntry[2].m_pt), DirectX_g_XMMask3);
    nitransf.m_fScale = 1.0f;
    __m128 scaled = _mm_mul_ps(_mm_load_ps(&nitransf.m_Translate.x), vBS2HkScaleSC_Workshop);
    _mm_store_si128(reinterpret_cast<__m128i*>(&hktransf.getTranslation()),
                    _mm_or_si128(_mm_castps_si128(scaled), DirectX_g_XMIdentityR3));
    for (unsigned i = 0; i < auiMagPointASize; ++i)
        arMagPointA[i].setTransformedPos(hktransf, arMagPointA[i]);
}
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
