// Functions of shared/pathfinding/obstacle/NavMeshObstacleManager in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiPoint4.h"
#include "NiMatrix3.h"
#include "NiTransform.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include <math.h>
#include <float.h>
#include <DirectXMath.h>
#include "hknpCollisionTypes.h"
#include "types/BSNavmeshObstacleCoverData.h"
#include "types/BSNavmeshInfo.h"
#include "types/BSDynamicTriShape.h"
#include "types/bhkNPCollisionObject.h"

// @f4 0x14075bf80  shared/pathfinding/obstacle/NavMeshObstacleManager.cpp:927
#pragma push_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT4_SPECIAL_MEMBERS")
#define NIPOINT3COPY_SPECIAL_MEMBERS
// src: PC_PDB_2019 0x14075bf80
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS

using namespace DirectX;






class BSNavmeshObstacleData : public NiRefObject {
public:
    NiPointer<bhkNPCollisionObject> pColObj;              // 0x10
    BSNavmeshObstacleCoverData* spCoverData;              // 0x18
    NiPoint3A Center;                                     // 0x20
    hkQuaternionf hkRot;                                  // 0x30
    NiMatrix3 OriginalOrientation;                        // 0x40
    NiMatrix3 Orientation;                                // 0x70
    NiPoint3A OriginalMin;                                // 0xa0
    NiPoint3A OriginalMax;                                // 0xb0
    NiPoint3A BoxMin;                                     // 0xc0
    NiPoint3A BoxMax;                                     // 0xd0
    NiPoint3A aabbMin;                                    // 0xe0
    NiPoint3A aabbMax;                                    // 0xf0
    NiPoint3A Rotation;                                   // 0x100
    unsigned __int64 iLastUpdateTime;                     // 0x110
    unsigned int SourceFormID;                            // 0x118
    float SourceScale;                                    // 0x11c
    bool bActive;                                         // 0x120
    bool bExterior;                                       // 0x121
    bool bExternallyControlled;                           // 0x122
};

class NavMeshObstacleManager {
private:
    static bool UpdateObstacleData(BSNavmeshObstacleData* apObstacle);
};

extern __m128 vHk2BSScaleSC_NavMeshObstacleManager;
extern unsigned __int64 appTimer_uiLastTime;

// Q14: our helper, a Havok transform as a scene graph transform (scale one, the rotation masked, the translation in game units)
inline void HK2NI(const hkTransformf& arhkT, NiTransform& arNiT)
{
    arNiT.m_fScale = 1.0f;
    _mm_store_ps(arNiT.m_Rotate.m_pEntry[0].m_pt, XMVectorAndInt(arhkT.getRotation().getColumn<0>().m_quad, g_XMMask3));
    _mm_store_ps(arNiT.m_Rotate.m_pEntry[1].m_pt, XMVectorAndInt(arhkT.getRotation().getColumn<1>().m_quad, g_XMMask3));
    _mm_store_ps(arNiT.m_Rotate.m_pEntry[2].m_pt, XMVectorAndInt(arhkT.getRotation().getColumn<2>().m_quad, g_XMMask3));
    _mm_store_ps(&arNiT.m_Translate.x, XMVectorOrInt(XMVectorAndInt(_mm_load_ps(&arNiT.m_Translate.x), g_XMMaskW), _mm_mul_ps(arhkT.getTranslation().m_quad, vHk2BSScaleSC_NavMeshObstacleManager)));
}

// Q14: our helper, a matrix's rows as a DirectXMath matrix
inline XMMATRIX ToXMMatrix(const NiMatrix3& arMatrix)
{
    return XMMATRIX(_mm_load_ps(arMatrix.m_pEntry[0].m_pt), _mm_load_ps(arMatrix.m_pEntry[1].m_pt),
                    _mm_load_ps(arMatrix.m_pEntry[2].m_pt), g_XMIdentityR3);
}

// Q14: our helper, a rotation from its right, forward and up axes (the right axis negated)
inline void SetBasis(NiMatrix3& arMatrix, const NiPoint3& arRight, const NiPoint3& arForward, const NiPoint3& arUp)
{
    arMatrix.m_pEntry[0].v.y = -arRight.y;
    arMatrix.m_pEntry[0].v.x = -arRight.x;
    arMatrix.m_pEntry[0].v.z = -arRight.z;
    arMatrix.m_pEntry[0].v.w = 0.0f;
    arMatrix.m_pEntry[1].Set(arForward.x, arForward.y, arForward.z, 0.0f);
    arMatrix.m_pEntry[2].Set(arUp.x, arUp.y, arUp.z, 0.0f);
}

// Q14: our helper, a Havok vector in game units
inline __m128 HavokToGame(hkVector4f aVector)
{
    return _mm_mul_ps(aVector.m_quad, vHk2BSScaleSC_NavMeshObstacleManager);
}

// Q14: our helper, rotate a local corner and translate to world space (the x sum is built up term by term)
inline NiPoint3A TransformCornerToWorld(const NiMatrix3& rot, const NiPoint3A& trans, const NiPoint3& pt)
{
    __declspec(align(16)) NiPoint3A a;
    a.x = rot.m_pEntry[1].v.x * pt.y;
    a.x += rot.m_pEntry[0].v.x * pt.x;
    a.x += rot.m_pEntry[2].v.x * pt.z;
    a.y = rot.m_pEntry[0].v.y * pt.x + rot.m_pEntry[1].v.y * pt.y + rot.m_pEntry[2].v.y * pt.z;
    a.z = rot.m_pEntry[0].v.z * pt.x + rot.m_pEntry[1].v.z * pt.y + rot.m_pEntry[2].v.z * pt.z;
    return NiPoint3A(_mm_add_ps(_mm_load_ps(&a.x), _mm_load_ps(&trans.x)));
}

// Q14: our helper, the smaller and larger of two values
inline float MinValue(float a, float b) { return a < b ? a : b; }
inline float MaxValue(float a, float b) { return a > b ? a : b; }

// Q14: our helper, a point's offset from a centre, component by component
inline void OffsetFrom(const NiPoint3& arPoint, const NiPoint3A& arCenter, NiPoint3A& arOffset)
{
    arOffset.x = arPoint.x - arCenter.x;
    arOffset.y = arPoint.y - arCenter.y;
    arOffset.z = arPoint.z - arCenter.z;
}

// src: PC_PDB_2019 0x14075bf80
bool NavMeshObstacleManager::UpdateObstacleData(BSNavmeshObstacleData* apObstacle)
{
    bhkNPCollisionObject* pColObj = apObstacle->pColObj;
    if (!pColObj || !pColObj->GetBodyId().isValid())
        return false;
    const hknpBody* pBody = pColObj->GetBody();
    if (!pBody)
        return false;

    NiTransform wTransform;
    HK2NI(pBody->m_transform, wTransform);
    hkAabb aabb;
    pBody->m_shape->calcAabb(hkTransformf::getIdentity(), aabb);
    wTransform.m_Rotate.ToEulerAnglesXYZ(apObstacle->Rotation.x, apObstacle->Rotation.y, apObstacle->Rotation.z);

    apObstacle->OriginalMin = HavokToGame(aabb.m_min);
    apObstacle->OriginalMax = HavokToGame(aabb.m_max);
    __m128 size = _mm_sub_ps(apObstacle->OriginalMax, apObstacle->OriginalMin);
    if (size.m128_f32[0] < 5.0f) {
        float fCenter = size.m128_f32[0] * 0.5f + apObstacle->OriginalMin.x;
        apObstacle->OriginalMin.x = fCenter - 5.0f;
        apObstacle->OriginalMax.x = fCenter + 5.0f;
    }
    if (size.m128_f32[1] < 5.0f) {
        float fCenter = size.m128_f32[1] * 0.5f + apObstacle->OriginalMin.y;
        apObstacle->OriginalMin.y = fCenter - 5.0f;
        apObstacle->OriginalMax.y = fCenter + 5.0f;
    }

    apObstacle->Center = wTransform.m_Translate;
    apObstacle->hkRot.set(pBody->m_transform.getRotation());

    const NiPoint4* pRows = wTransform.m_Rotate.m_pEntry;
    NiPoint3 up, side, forward;
    if (fabsf(pRows[0].v.z) > fabsf(pRows[1].v.z)) {
        if (fabsf(pRows[0].v.z) > fabsf(pRows[2].v.z)) {
            up = NiPoint3(pRows[0].v.x, pRows[0].v.y, pRows[0].v.z);
            side = NiPoint3(pRows[1].v.x, pRows[1].v.y, pRows[1].v.z);
            forward = NiPoint3(pRows[2].v.x, pRows[2].v.y, pRows[2].v.z);
        } else {
            up = NiPoint3(pRows[2].v.x, pRows[2].v.y, pRows[2].v.z);
            side = NiPoint3(pRows[0].v.x, pRows[0].v.y, pRows[0].v.z);
            forward = NiPoint3(pRows[1].v.x, pRows[1].v.y, pRows[1].v.z);
        }
    } else if (fabsf(pRows[1].v.z) > fabsf(pRows[2].v.z)) {
        up = NiPoint3(pRows[1].v.x, pRows[1].v.y, pRows[1].v.z);
        side = NiPoint3(pRows[2].v.x, pRows[2].v.y, pRows[2].v.z);
        forward = NiPoint3(pRows[0].v.x, pRows[0].v.y, pRows[0].v.z);
    } else {
        up = NiPoint3(pRows[2].v.x, pRows[2].v.y, pRows[2].v.z);
        side = NiPoint3(pRows[0].v.x, pRows[0].v.y, pRows[0].v.z);
        forward = NiPoint3(pRows[1].v.x, pRows[1].v.y, pRows[1].v.z);
    }
    if (up.z < 0.0f) {
        up = -up;
        side = -side;
    }
    SetBasis(apObstacle->OriginalOrientation, side, forward, up);

    // Q14: the axis variables are reused for the level orientation (up becomes the world up axis)
    up = NiPoint3::UNIT_Z;
    {
        NiPoint3 kC(up.y * side.z - up.z * side.y, up.z * side.x - up.x * side.z, up.x * side.y - up.y * side.x);
        float fLen = kC.Length();
        if (fLen > 1e-06f) { float fInv = 1.0f / fLen; forward.x = kC.x * fInv; forward.y = kC.y * fInv; forward.z = kC.z * fInv; }
        else { forward = NiPoint3(0.0f, 0.0f, 0.0f); }
    }
    side = forward.Cross(up);
    apObstacle->Orientation.m_pEntry[0].Set(-side.x, -side.y, -side.z, 0.0f);
    apObstacle->Orientation.m_pEntry[1].Set(forward.x, forward.y, forward.z, 0.0f);
    apObstacle->Orientation.m_pEntry[2].Set(up.x, up.y, up.z, 0.0f);

    // Q14: the orientation transposed (its three axes as rows), written out
    const XMMATRIX orientationMatrix = ToXMMatrix(apObstacle->Orientation);
    const XMVECTOR xy = _mm_shuffle_ps(orientationMatrix.r[0], orientationMatrix.r[1], 0x44);
    const XMVECTOR zw = _mm_shuffle_ps(orientationMatrix.r[0], orientationMatrix.r[1], 0xee);
    const XMVECTOR xy2 = _mm_shuffle_ps(orientationMatrix.r[2], orientationMatrix.r[3], 0x44);
    const XMVECTOR zw2 = _mm_shuffle_ps(orientationMatrix.r[2], orientationMatrix.r[3], 0xee);
    const XMVECTOR axis0 = _mm_shuffle_ps(xy, xy2, 0x88);
    const XMVECTOR axis1 = _mm_shuffle_ps(xy, xy2, 0xdd);
    const XMVECTOR axis2 = _mm_shuffle_ps(zw, zw2, 0x88);
    // Q14: the product of the transposed orientation and the world rotation, written out row by row; the first two rows
    // start from their Y term, to which the X and Z terms are added
    NiMatrix3 localRotation;
    const XMVECTOR vRow0 = _mm_load_ps(wTransform.m_Rotate.m_pEntry[0].m_pt);
    const XMVECTOR vRow1 = _mm_load_ps(wTransform.m_Rotate.m_pEntry[1].m_pt);
    _mm_store_ps(localRotation.m_pEntry[0].m_pt, XMVectorMultiply(XMVectorSplatY(vRow0), axis1));
    _mm_store_ps(localRotation.m_pEntry[0].m_pt, XMVectorAdd(
        XMVectorAdd(_mm_load_ps(localRotation.m_pEntry[0].m_pt), XMVectorMultiply(XMVectorSplatX(vRow0), axis0)),
        XMVectorMultiply(XMVectorSplatZ(vRow0), axis2)));
    const XMVECTOR vRow2 = _mm_load_ps(wTransform.m_Rotate.m_pEntry[2].m_pt);
    _mm_store_ps(localRotation.m_pEntry[1].m_pt, XMVectorMultiply(XMVectorSplatY(vRow1), axis1));
    _mm_store_ps(localRotation.m_pEntry[1].m_pt, XMVectorAdd(
        XMVectorAdd(_mm_load_ps(localRotation.m_pEntry[1].m_pt), XMVectorMultiply(XMVectorSplatX(vRow1), axis0)),
        XMVectorMultiply(XMVectorSplatZ(vRow1), axis2)));
    _mm_store_ps(localRotation.m_pEntry[2].m_pt, XMVectorAdd(
        XMVectorAdd(XMVectorMultiply(XMVectorSplatX(vRow2), axis0), XMVectorMultiply(XMVectorSplatY(vRow2), axis1)),
        XMVectorMultiply(XMVectorSplatZ(vRow2), axis2)));

    const NiPoint3A& kMin = apObstacle->OriginalMin;
    const NiPoint3A& kMax = apObstacle->OriginalMax;
    NiPoint3 newLocalSpaceCorners[8];
    newLocalSpaceCorners[0] = localRotation * NiPoint3(kMin.x, kMin.y, kMin.z);
    newLocalSpaceCorners[1] = localRotation * NiPoint3(kMax.x, kMin.y, kMin.z);
    newLocalSpaceCorners[2] = localRotation * NiPoint3(kMin.x, kMax.y, kMin.z);
    newLocalSpaceCorners[3] = localRotation * NiPoint3(kMax.x, kMax.y, kMin.z);
    newLocalSpaceCorners[4] = localRotation * NiPoint3(kMin.x, kMin.y, kMax.z);
    newLocalSpaceCorners[5] = localRotation * NiPoint3(kMax.x, kMin.y, kMax.z);
    newLocalSpaceCorners[6] = localRotation * NiPoint3(kMin.x, kMax.y, kMax.z);
    newLocalSpaceCorners[7] = localRotation * NiPoint3(kMax.x, kMax.y, kMax.z);

    NiPoint3 worldspaceCorners[8];
    for (unsigned __int64 i = 0; i < 8; ++i) {
        worldspaceCorners[i] = TransformCornerToWorld(apObstacle->Orientation, apObstacle->Center, newLocalSpaceCorners[i]);
    }

    if (apObstacle->bExterior) {
        const XMMATRIX orientation = ToXMMatrix(apObstacle->Orientation);
        XMMATRIX inverseOrientation = XMMatrixTranspose(orientation);
        for (unsigned __int64 i = 0; i < 8; ++i) {
            if (fabsf(fmodf(worldspaceCorners[i].x, 4096.0f)) < 15.0f) {
                worldspaceCorners[i].x += 30.0f;
                __declspec(align(16)) NiPoint3A kOffset;
                OffsetFrom(worldspaceCorners[i], apObstacle->Center, kOffset);
                newLocalSpaceCorners[i] = NiPoint3A(XMVector3TransformNormal(_mm_load_ps(&kOffset.x), inverseOrientation));
            }
            if (fabsf(fmodf(worldspaceCorners[i].y, 4096.0f)) < 15.0f) {
                worldspaceCorners[i].y += 30.0f;
                __declspec(align(16)) NiPoint3A kOffset;
                OffsetFrom(worldspaceCorners[i], apObstacle->Center, kOffset);
                newLocalSpaceCorners[i] = NiPoint3A(XMVector3TransformNormal(_mm_load_ps(&kOffset.x), inverseOrientation));
            }
        }
    }

    apObstacle->BoxMin = NiPoint3(FLT_MAX, FLT_MAX, FLT_MAX);
    apObstacle->BoxMax = NiPoint3(-FLT_MAX, -FLT_MAX, -FLT_MAX);
    for (unsigned __int64 i = 0; i < 8; ++i) {
        apObstacle->BoxMin.x = MinValue(apObstacle->BoxMin.x, newLocalSpaceCorners[i].x);
        apObstacle->BoxMin.y = MinValue(apObstacle->BoxMin.y, newLocalSpaceCorners[i].y);
        apObstacle->BoxMin.z = MinValue(apObstacle->BoxMin.z, newLocalSpaceCorners[i].z);
        apObstacle->BoxMax.x = MaxValue(apObstacle->BoxMax.x, newLocalSpaceCorners[i].x);
        apObstacle->BoxMax.y = MaxValue(apObstacle->BoxMax.y, newLocalSpaceCorners[i].y);
        apObstacle->BoxMax.z = MaxValue(apObstacle->BoxMax.z, newLocalSpaceCorners[i].z);
    }
    apObstacle->aabbMin = NiPoint3(FLT_MAX, FLT_MAX, FLT_MAX);
    apObstacle->aabbMax = NiPoint3(-FLT_MAX, -FLT_MAX, -FLT_MAX);
    for (unsigned __int64 i = 0; i < 8; ++i) {
        apObstacle->aabbMin.x = MinValue(apObstacle->aabbMin.x, worldspaceCorners[i].x);
        apObstacle->aabbMin.y = MinValue(apObstacle->aabbMin.y, worldspaceCorners[i].y);
        apObstacle->aabbMin.z = MinValue(apObstacle->aabbMin.z, worldspaceCorners[i].z);
        apObstacle->aabbMax.x = MaxValue(apObstacle->aabbMax.x, worldspaceCorners[i].x);
        apObstacle->aabbMax.y = MaxValue(apObstacle->aabbMax.y, worldspaceCorners[i].y);
        apObstacle->aabbMax.z = MaxValue(apObstacle->aabbMax.z, worldspaceCorners[i].z);
    }

    apObstacle->iLastUpdateTime = appTimer_uiLastTime;
    return true;
}
#pragma pop_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT4_SPECIAL_MEMBERS")
