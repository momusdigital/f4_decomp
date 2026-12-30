// Functions of bsmain/BSOcclusionPlane in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiBound.h"
#include <math.h>
#include <string.h>
#include "NiObject.h"
#include "NiPoint3.h"
#include "NiMatrix3.h"
#include "NiPoint3A.h"
#include "NiRefObject.h"
#include "NiPoint2.h"
#include "NiPoint4.h"
#include "stddef.h"
#include "types/NiRTTI.h"
#include "types/BSOcclusionShape.h"
#include "types/NiFrustumPlanes.h"

// @f4 0x141cca4e0  bsmain/BSOcclusionPlane.cpp:266
namespace ns_BSOcclusionPlane_WithinFrustum {


class BSOcclusionShape {
public:
  virtual ~BSOcclusionShape() throw();
  static bool TestQuadVisible(const NiFrustumPlanes &aViewPlanes, NiPoint3 *apQuadPoints, bool *apEdgeDisabled) throw();
  // The unused count and padding occupy Clang's aligned vfptr prefix.
  unsigned int m_uiRefCount;
  unsigned int pad_000c;
  NiPoint3 kCenter;
  float kCenterW;
  NiMatrix3 kRotation;
  int kCullResult;
  bool bDirtyVertices;
  char pad_0055[0xb];
};

class BSOcclusionPlane : public BSOcclusionShape {
public:
  void UpdateVertices() throw();
  bool WithinFrustum(const NiFrustumPlanes &aPlanes, bool abViewHitPlane, const NiPoint3 &akViewIntersection) throw();
  float kHalfExtents[2];
  NiFrustumPlanes kCachedPlanes;
  NiPoint3 kCachedVertices[4];
  bool bDisabledPlanes[4];
  bool bTwoSided;
};

// src: PC_PDB_2019 0x141cca4e0
bool BSOcclusionPlane::WithinFrustum(const NiFrustumPlanes &aPlanes, bool abViewHitPlane, const NiPoint3 &akViewIntersection) throw() {
  static_assert(offsetof(BSOcclusionPlane, kCenter) == 0x10, "center");
  static_assert(offsetof(BSOcclusionPlane, kHalfExtents) == 0x60, "extents");
  static_assert(offsetof(BSOcclusionPlane, kCachedVertices) == 0xd8, "vertices");
  static_assert(offsetof(BSOcclusionPlane, bDisabledPlanes) == 0x108, "planes");
  UpdateVertices();
  NiPoint3 kpoints[4];
  memcpy_s(kpoints, sizeof(kpoints), kCachedVertices, sizeof(kpoints));
  bool bVisible = TestQuadVisible(aPlanes, kpoints, bDisabledPlanes);
  if (bVisible || !abViewHitPlane)
    return bVisible;
  NiPoint3 kDiff;
  kDiff.x = akViewIntersection.x - kCenter.x;
  kDiff.y = akViewIntersection.y - kCenter.y;
  kDiff.z = akViewIntersection.z - kCenter.z;
  NiPoint3 kAxis;
  kAxis.x = kRotation.m_pEntry[0].v.y;
  kAxis.y = kRotation.m_pEntry[1].v.y;
  kAxis.z = kRotation.m_pEntry[2].v.y;
  float fDotX = kAxis.Dot(kDiff);
  kAxis.x = kRotation.m_pEntry[0].v.z;
  kAxis.y = kRotation.m_pEntry[1].v.z;
  kAxis.z = kRotation.m_pEntry[2].v.z;
  if (fabsf(fDotX) <= kHalfExtents[0] && fabsf(kAxis.Dot(kDiff)) <= kHalfExtents[1])
    return true;
  return false;
}
}   // namespace ns_BSOcclusionPlane_WithinFrustum

// @f4 0x141cca980  bsmain/BSOcclusionPlane.cpp:379
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSOcclusionPlane_WithinFrustumDistFirst {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS



class NiPlane {
public:
    NiPoint3 m_kNormal;
    float m_fConstant;

    float DistanceTo(const NiPoint3 &point) const {
        return m_kNormal.Dot(point) - m_fConstant;
    }
};

class NiFrustumPlanes {
public:
    NiPlane m_akCullingPlanes[6];
    unsigned int m_uiActivePlanes, m_uiBasePlaneStates, m_Pad[2];
};


class BSOcclusionPlane : public BSOcclusionShape {
public:
    NiPoint2 kHalfExtents;
    NiFrustumPlanes kCachedPlanes;
    NiPoint3 kCachedVertices[4];
    bool bDisabledPlanes[4];
    bool bTwoSided;
    BSOcclusionPlane *pLinkedPlanes[4];

    void UpdateVertices();
    bool WithinFrustum(const NiFrustumPlanes &aPlanes, bool abViewHitPlane, const NiPoint3 &akViewIntersection);
    bool WithinFrustumDistFirst(const NiFrustumPlanes &aPlanes, const NiPoint3 &aViewPos);
};

extern void NiPlane_ctor_NiPoint3_2(NiPlane &plane, const NiPoint3 &a, const NiPoint3 &b, const NiPoint3 &c);
extern const NiRTTI BSPortal_ms_RTTI;
extern bool bFadePortals_uValue_str;
extern float fPortalFadeMultiplier_uValue_str;

// src: PC_PDB_2019 0x141cca980
bool BSOcclusionPlane::WithinFrustumDistFirst(const NiFrustumPlanes &aPlanes, const NiPoint3 &aViewPos) {
    UpdateVertices();
    NiPoint3 kPoints[4];
    memcpy_s(kPoints, sizeof(kPoints), kCachedVertices, sizeof(kCachedVertices));
    NiPlane koccplane;
    NiPlane_ctor_NiPoint3_2(koccplane, kPoints[0], kPoints[1], kPoints[2]);
    float distance = koccplane.DistanceTo(aViewPos);
    if (this && GetRTTI() == &BSPortal_ms_RTTI && bFadePortals_uValue_str) {
        NiPoint3 delta = kCenter - aViewPos;
        if (delta.Dot(delta) > kHalfExtents.SqrLength() * fPortalFadeMultiplier_uValue_str)
            return false;
    }

    NiPoint3 kintersect = aViewPos + koccplane.m_kNormal * -distance;
    const NiPlane &clip = aPlanes.m_akCullingPlanes[0];
    float clipDistance = clip.DistanceTo(aViewPos);
    distance += clipDistance;
    if (distance >= -5.0f && distance < 5.0f) {
        const NiPoint2 &extents = kHalfExtents;
        NiPoint3 offset;
        offset.x = kintersect.x - kCenter.x;
        offset.y = kintersect.y - kCenter.y;
        offset.z = kintersect.z - kCenter.z;
        NiPoint3 axis;
        axis.x = kRotation.m_pEntry[0].v.y;
        axis.y = kRotation.m_pEntry[1].v.y;
        axis.z = kRotation.m_pEntry[2].v.y;
        float horizontalDistance = axis.Dot(offset);
        axis.x = kRotation.m_pEntry[0].v.z;
        axis.y = kRotation.m_pEntry[1].v.z;
        axis.z = kRotation.m_pEntry[2].v.z;
        if (fabsf(horizontalDistance) <= extents.x && fabsf(axis.Dot(offset)) <= extents.y)
            return GetRTTI() == &BSPortal_ms_RTTI;
    }
    return WithinFrustum(aPlanes, clip.DistanceTo(kintersect) > clipDistance, kintersect);
}
}   // namespace ns_BSOcclusionPlane_WithinFrustumDistFirst
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x141ccacc0  bsmain/BSOcclusionPlane.cpp:466
namespace ns_BSOcclusionPlane_TestIntersection {

class NiMatrix3 {
public:
  float m_pEntry[3][4];
};

class BSOcclusionShape {
public:
  virtual ~BSOcclusionShape();
  unsigned int m_uiRefCount;
  unsigned int pad_000c;
  NiPoint3 kCenter;
  float kCenterW;
  NiMatrix3 kRotation;
  int kCullResult;
  bool bDirtyVertices;
  char pad_0055[0xb];
};

class BSOcclusionPlane : public BSOcclusionShape {
public:
  float kHalfExtents[2];
  bool TestIntersection(const NiBound &aBound);
};

// src: PC_PDB_2019 0x141ccacc0
bool BSOcclusionPlane::TestIntersection(const NiBound &aBound) {
  NiPoint3 kDiff;
  kDiff.x = aBound.m_kCenter.x - kCenter.x;
  kDiff.y = aBound.m_kCenter.y - kCenter.y;
  kDiff.z = aBound.m_kCenter.z - kCenter.z;
  NiPoint3 kLocal;
  kLocal.x = kRotation.m_pEntry[0][0] * kDiff.x + kRotation.m_pEntry[0][1] * kDiff.y + kRotation.m_pEntry[0][2] * kDiff.z;
  kLocal.y = kRotation.m_pEntry[1][0] * kDiff.x + kRotation.m_pEntry[1][1] * kDiff.y + kRotation.m_pEntry[1][2] * kDiff.z;
  kLocal.z = kRotation.m_pEntry[2][0] * kDiff.x + kRotation.m_pEntry[2][1] * kDiff.y + kRotation.m_pEntry[2][2] * kDiff.z;
  float r = aBound.m_fRadius;
  NiPoint3 kExcess;
  kExcess.x = fabsf(kLocal.x) - r;
  kExcess.z = fabsf(kLocal.z) - r;
  kExcess.y = fabsf(kLocal.y) - r;
  if (kExcess.x > kHalfExtents[0] || kExcess.z > kHalfExtents[1] || kExcess.y > 0.0f)
    return false;
  float fScale = cosf(fabsf(kExcess.y) / r) * r;
  return fabsf(kLocal.x) - fScale <= kHalfExtents[0] && fabsf(kLocal.y) - fScale <= kHalfExtents[1];
}
}   // namespace ns_BSOcclusionPlane_TestIntersection

// @f4 0x141ccae00  bsmain/BSOcclusionPlane.cpp:633
namespace ns_BSOcclusionPlane_ViewerOnCorrectSide {



// src: PC_PDB_2019 (class NiPlane, 16 bytes)
class NiPlane
{
public:
    enum Side
    {
        NO_SIDE,
        POSITIVE_SIDE,
        NEGATIVE_SIDE
    };

    NiPlane();
    NiPlane(const NiPoint3& kP0, const NiPoint3& kP1, const NiPoint3& kP2);

    Side WhichSide(const NiPoint3& point) const
    {
        float distance = m_kNormal.x * point.x + m_kNormal.y * point.y + m_kNormal.z * point.z - m_fConstant;
        if (distance < 0.0f)
            return NEGATIVE_SIDE;
        if (distance > 0.0f)
            return POSITIVE_SIDE;
        return NO_SIDE;
    }

    NiPoint3 m_kNormal;
    float m_fConstant;
};

// src: PC_PDB_2019 (class NiFrustumPlanes)
class NiFrustumPlanes
{
public:
    NiFrustumPlanes() : m_uiActivePlanes(63), m_uiBasePlaneStates(63) {}

    NiPlane m_akCullingPlanes[6];
    unsigned int m_uiActivePlanes;
    unsigned int m_uiBasePlaneStates;
    unsigned int m_Pad[2];
};


// src: PC_PDB_2019 (class BSOcclusionPlane, 304 bytes)
class BSOcclusionPlane : public BSOcclusionShape
{
public:
    void GetFrustumPlanes(const NiPoint3& akViewPoint, NiFrustumPlanes& arPlanes);
    void UpdateVertices();
    bool ViewerOnCorrectSide(const NiPoint3& akViewPoint);

    NiPoint2 kHalfExtents;                  // 60
    NiFrustumPlanes kCachedPlanes;          // 68
    NiPoint3 kCachedVertices[4];            // D8
    bool bDisabledPlanes[4];                // 108
    bool bTwoSided;                         // 10C
    BSOcclusionPlane* pLinkedPlanes[4];     // 110
};

// src: PC_PDB_2019 0x141ccae00
bool BSOcclusionPlane::ViewerOnCorrectSide(const NiPoint3& akViewPoint)
{
    bool bResult = true;
    if (!bTwoSided)
    {
        NiFrustumPlanes ktempplanes;
        GetFrustumPlanes(akViewPoint, ktempplanes);
        UpdateVertices();
        NiPoint3 kPoints[4];
        memcpy_s(kPoints, sizeof(kPoints), kCachedVertices, sizeof(kCachedVertices));
        NiPlane koccplane(kPoints[0], kPoints[1], kPoints[2]);
        bResult = koccplane.WhichSide(akViewPoint) == NiPlane::NEGATIVE_SIDE;
    }
    return bResult;
}
}   // namespace ns_BSOcclusionPlane_ViewerOnCorrectSide
