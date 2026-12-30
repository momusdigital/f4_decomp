// Functions of bsmain/BSOcclusionBox in the original source (src: PDB 1.10.155).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiAVObject.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "BSFixedString.h"
#include "NiTransform.h"
#include <float.h>
#include <xmmintrin.h>
#include "NiPoint3A.h"
#include <string.h>
#include "shared/NiFrustum.h"
#include "shared/NiTFlags.h"
#include "shared/NiRect.h"
#include "types/NiNode.h"
#include "types/NiObjectGroup.h"
#include "types/NiStream.h"
#include "types/NiControllerManager.h"
#include "types/NiCollisionObject.h"
#include "types/NiTimeController.h"
#include "types/NiExtraDataContainer.h"
#include "types/BSMultiBound.h"
#include "types/NiSwitchNode.h"
#include "types/BSFadeNode.h"
#include "types/BSMultiBoundNode.h"
#include "types/BSGeometry.h"
#include "types/NiTriStrips.h"
#include "types/BSTriShape.h"
#include "types/BSDynamicTriShape.h"
#include "types/BSSegmentedTriShape.h"
#include "types/BSSubIndexTriShape.h"
#include "types/NiGeometry.h"
#include "types/NiTriBasedGeom.h"
#include "types/NiTriShape.h"
#include "types/NiParticles.h"
#include "types/NiParticleSystem.h"
#include "types/BSLines.h"
#include "types/bhkNPCollisionObject.h"
#include "types/NiRTTI.h"
#include "types/NiCloningProcess.h"
#include "types/NiCamera.h"
#include "types/BSOcclusionShape.h"

// @f4 0x141cc8a50  bsmain/BSOcclusionBox.cpp:530
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSOcclusionBox_WithinFrustum {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
// src: PC_PDB_2019 0x141cc8a50 (Mathisto edec9b8); WithinFrustum geometry, PC 1.10.163.
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
// src: CommonLibF4 NiObject family; PC OBB and sphere tables independently place GetPointWithin at slot 0x2F.
// src: NiAVObject, PC PDB; fields after m_kWorld also determine the camera-frustum offset.
static_assert(sizeof(NiBound)==0x10 && sizeof(NiAVObject)==0x120,"PC base scene layout");
class NiPlane {
public:
    NiPoint3 m_kNormal;
    float m_fConstant;
    int WhichSide(const NiPoint3& kPt) const {
        float fDistance = m_kNormal.Dot(kPt) - m_fConstant;
        if (fDistance < 0.0f) return 2;
        return fDistance > 0.0f ? 1 : 0;
    }
};
class NiFrustumPlanes {
public:
    NiPlane m_akCullingPlanes[6];
    unsigned m_uiActivePlanes, m_uiBasePlaneStates, m_Pad[2];
};
// src: PC PDB: the geometric Checks receive const references; the const receiver is significant.
class BSMultiBoundShape : public NiObject {
public:
    enum BSMBShapeType { kInvalid, kAABB, kOBB, kSphere, kCapsule };
    enum BSMBIntersectResult { kNone, kPartial, kContainsTarget };
    enum BSMBCullResult { kUntested, kVisible, kCulled, kOccluded };
    // Names of unused neighboring slots follow CommonLibF4; this function calls only GetPointWithin.
    virtual BSMBShapeType QType();
    virtual float QMultiBoundRadius();
    virtual BSMBIntersectResult CheckBound(const NiBound&) const;
    virtual BSMBIntersectResult CheckBound(const BSMultiBound&) const;
    virtual bool WithinFrustum(const NiFrustumPlanes&) const;
    virtual bool CompletelyWithinFrustum(const NiFrustumPlanes&) const;
    virtual bool GetNiBound(NiBound*);
    virtual bool GetPointWithin(const NiPoint3&) const;
    virtual void SetCenter(const NiPoint3&);
    virtual bool MoveToWorld(const NiTransform&);
    BSMBCullResult kCullResult;
};
static_assert(sizeof(BSMultiBoundShape)==0x18, "PC bound shape");
class BSOcclusionBox : public BSOcclusionShape {
public:
    NiPoint3A kHalfExtents;
    NiFrustumPlanes kCachedPlanes[2];
    NiPoint3A kCachedVertices[8];
    BSMultiBoundShape* pMBShape;
    bool bDisabledPlanes[12];
    int iSecondaryFacePlanes[6];
    unsigned uiHullIndex[8];
    unsigned uiHullLength;
    void UpdateVertices();
    bool WithinFrustum(const NiCamera& aCamera, const NiFrustumPlanes& aPlanes);
};
static_assert(sizeof(BSOcclusionBox) == 544 && sizeof(NiCamera) == 416, "PDB layouts");
static inline __m128 Axis(const NiPoint4& row) {
    return _mm_load_ps(row.m_pt);
}
// src: PC_PDB_2019 0x140187530 NiMatrix3::GetCol, full padded column
static __forceinline void GetCol(const NiMatrix3& matrix, unsigned i, NiPoint3A& col) {
    _mm_store_ps(&col.x, _mm_load_ps(matrix.m_pEntry[i].m_pt));
}
static __forceinline __m128 AlignedPoint(const NiPoint3& p) {
    __declspec(align(16)) NiPoint3A result(p);
    return _mm_load_ps(&result.x);
}
static inline float Project(const NiPoint3A& point, const NiPoint4& row) {
    __m128 p = _mm_mul_ps(_mm_load_ps(&point.x), Axis(row));
    // src: PC_PDB_2019 0x140022d50 NiPoint3A::Dot
    __m128 yz = _mm_shuffle_ps(p, p, 0x99);
    p = _mm_add_ss(p, yz);
    p = _mm_add_ss(p, _mm_shuffle_ps(yz, yz, 0x55));
    return _mm_cvtss_f32(p);
}

// Keep the vector operations in single precision throughout corner construction.
static __forceinline NiPoint3A mul(const NiPoint3A& a, const NiPoint3A& b) {
    NiPoint3A r;
    r = _mm_mul_ps(a, b);
    return r;
}

static __forceinline NiPoint3A add(const NiPoint3A& a, const NiPoint3A& b) {
    NiPoint3A r;
    r = _mm_add_ps(a, b);
    return r;
}

static __forceinline NiPoint3A sub(const NiPoint3A& a, const NiPoint3A& b) {
    NiPoint3A r;
    r = _mm_sub_ps(a, b);
    return r;
}

static __forceinline NiPoint3A scaled(const NiPoint3A& axis, float length) {
    return NiPoint3A(_mm_mul_ps(axis, _mm_set1_ps(length)));
}
static __forceinline NiPoint3A scaled(float length, const NiPoint3A& axis) {
    return NiPoint3A(_mm_mul_ps(_mm_set1_ps(length), axis));
}
static __forceinline NiPoint3A translate(const NiPoint3A& a, const NiPoint3A& b) {
    __declspec(align(16)) NiPoint3A r;
    _mm_store_ps(&r.x, _mm_add_ps(a, b));
    return r;
}

static __forceinline NiPoint3A leftSlope(const NiPoint3A& axis, float right) {
    return sub(_mm_setzero_ps(), scaled(axis, right));
}

bool BSOcclusionBox::WithinFrustum(const NiCamera& aCamera, const NiFrustumPlanes& aPlanes)
{
    bool visible = true;
    UpdateVertices();
    // A volume containing the camera cannot act as an occluder.
    if (pMBShape->GetPointWithin(aCamera.m_kWorld.m_Translate))
        return false;

    // An active plane rejects the box only if all eight vertices are outside it.
    unsigned mask = 1;
    for (unsigned i = 0; i < 6 && visible; ++i, mask <<= 1) {
        if (aPlanes.m_uiActivePlanes & mask) {
            bool outside = true;
            for (unsigned j = 0; j < 8 && outside; ++j)
                outside = aPlanes.m_akCullingPlanes[i].WhichSide(kCachedVertices[j]) == 2;
            visible = !outside;
        }
    }

    if (visible) {
        const NiTransform& cameraWorld = aCamera.m_kWorld;
        NiPoint3 P = NiPoint3A(_mm_sub_ps(AlignedPoint(cameraWorld.m_Translate), kCenter));
        __declspec(align(16)) NiPoint3A V(NiPoint3::ZERO);
        __declspec(align(16)) NiPoint3A U(NiPoint3::ZERO);
        __declspec(align(16)) NiPoint3A R(NiPoint3::ZERO);
        GetCol(aCamera.m_kWorld.m_Rotate, 0, V);
        GetCol(aCamera.m_kWorld.m_Rotate, 1, U);
        GetCol(cameraWorld.m_Rotate, 2, R);

        // V points forward, U up and R right. Each corner is relative to the box center.
        // The game uses symmetric perspective slopes even for an orthographic camera.
        const NiFrustum kfrustum = aCamera.m_kViewFrustum;
        __declspec(align(16)) NiPoint3A pfrustumpt[8];
        __declspec(align(16)) NiPoint3A kproj;
        const __m128 offsetU = scaled(aCamera.m_kViewFrustum.m_fTop, U);
        const __m128 offsetR = scaled(aCamera.m_kViewFrustum.m_fRight, R);

        // Far plane, in upper-right, upper-left, lower-right, lower-left order.
        {
            pfrustumpt[0] = mul(_mm_load_ps(&V.x), _mm_set1_ps(kfrustum.m_fFar));
            pfrustumpt[0] += add(scaled(kfrustum.m_fFar, offsetR), scaled(kfrustum.m_fFar, offsetU));
            pfrustumpt[0] = translate(AlignedPoint(P), pfrustumpt[0]);
        }
        {
            __declspec(align(16)) NiPoint3A center(P);
            pfrustumpt[1] = scaled(kfrustum.m_fFar, offsetU);
            pfrustumpt[1] += scaled(leftSlope(R, aCamera.m_kViewFrustum.m_fRight), kfrustum.m_fFar);
            pfrustumpt[1] = add(mul(_mm_load_ps(&V.x), _mm_set1_ps(kfrustum.m_fFar)), pfrustumpt[1]);
            center += pfrustumpt[1];
            pfrustumpt[1] = _mm_load_ps(&center.x);
        }
        {
            const NiPoint3A lowerRight = sub(scaled(kfrustum.m_fFar, offsetR),
                                            scaled(kfrustum.m_fFar, offsetU));
            pfrustumpt[2] = AlignedPoint(P);
            pfrustumpt[2] += add(mul(_mm_load_ps(&V.x), _mm_set1_ps(kfrustum.m_fFar)), lowerRight);
        }
        {
            NiPoint3A corner;
            corner = add(
                mul(_mm_load_ps(&V.x), _mm_set1_ps(kfrustum.m_fFar)),
                sub(scaled(leftSlope(R, aCamera.m_kViewFrustum.m_fRight), kfrustum.m_fFar),
                    scaled(kfrustum.m_fFar, offsetU)));
            pfrustumpt[3] = add(AlignedPoint(P), corner);
        }

        // Near plane, in the same order.
        {
            pfrustumpt[4] = mul(_mm_load_ps(&V.x), _mm_set1_ps(kfrustum.m_fNear));
            pfrustumpt[4] += add(
                mul(_mm_set1_ps(kfrustum.m_fNear), offsetU),
                scaled(kfrustum.m_fNear, scaled(R, aCamera.m_kViewFrustum.m_fRight)));
            pfrustumpt[4] = translate(AlignedPoint(P), pfrustumpt[4]);
        }
        {
            __declspec(align(16)) NiPoint3A center(P);
            pfrustumpt[5] = mul(_mm_set1_ps(kfrustum.m_fNear), offsetU);
            pfrustumpt[5] += mul(leftSlope(R, aCamera.m_kViewFrustum.m_fRight), _mm_set1_ps(kfrustum.m_fNear));
            pfrustumpt[5] = add(mul(_mm_load_ps(&V.x), _mm_set1_ps(kfrustum.m_fNear)), pfrustumpt[5]);
            center += pfrustumpt[5];
            pfrustumpt[5] = _mm_load_ps(&center.x);
        }
        {
            pfrustumpt[6] = AlignedPoint(P);
            pfrustumpt[6] += add(
                mul(_mm_load_ps(&V.x), _mm_set1_ps(kfrustum.m_fNear)),
                sub(scaled(kfrustum.m_fNear, scaled(R, aCamera.m_kViewFrustum.m_fRight)),
                    mul(_mm_set1_ps(kfrustum.m_fNear), offsetU)));
        }
        {
            NiPoint3A corner;
            corner = add(
                mul(_mm_load_ps(&V.x), _mm_set1_ps(kfrustum.m_fNear)),
                sub(mul(leftSlope(R, aCamera.m_kViewFrustum.m_fRight), _mm_set1_ps(kfrustum.m_fNear)),
                    mul(_mm_set1_ps(kfrustum.m_fNear), offsetU)));
            pfrustumpt[7] = add(AlignedPoint(P), corner);
        }

        // Project onto the three box axes. An interval touching a face still intersects.
        __declspec(align(16)) NiPoint3A kmin = NiPoint3(FLT_MAX, FLT_MAX, FLT_MAX);
        __declspec(align(16)) NiPoint3A kmax = NiPoint3(-FLT_MAX, -FLT_MAX, -FLT_MAX);
        const NiMatrix3 kRot = kRotation;
        for (unsigned j = 0; j < 8; ++j) {
            kproj = NiPoint3(Project(pfrustumpt[j], kRot.m_pEntry[0]),
                             Project(pfrustumpt[j], kRot.m_pEntry[1]),
                             Project(pfrustumpt[j], kRot.m_pEntry[2]));
            kmin = _mm_min_ps(kmin, kproj);
            kmax = _mm_max_ps(kmax, kproj);
        }
        if (kmin.x > kHalfExtents.x || kmax.x < -kHalfExtents.x ||
            kmin.y > kHalfExtents.y || kmax.y < -kHalfExtents.y ||
            kmin.z > kHalfExtents.z || kmax.z < -kHalfExtents.z)
            return false;
    }
    return visible;
}
}   // namespace ns_BSOcclusionBox_WithinFrustum
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x141cc90f0  bsmain/BSOcclusionBox.cpp:679
// A plane equation: normal and offset.  src: reasoned name
struct Plane
{
    float m_fX;
    float m_fY;
    float m_fZ;
    float m_fW;
};

// Six planes and the mask of active ones.  src: reasoned name
struct PlaneSet
{
    Plane m_akPlanes[6];   // 0x00
    uint32_t m_uiMask;     // 0x60
};

// One volume vertex (only x, y, z are used).  src: reasoned name
struct Vertex
{
    float m_fX;
    float m_fY;
    float m_fZ;
    float m_fPad;
};

// The volume with its eight vertices.  src: reasoned name
struct Volume
{
    uint8_t m_auUnk000[0x150];
    Vertex m_akVertices[8];  // 0x150
};

// Tests whether every vertex is inside all active planes.  src: reasoned name
bool BSOcclusionBox_CompletelyWithinFrustum(Volume* pVolume, PlaneSet* pPlanes)
{
    uint32_t uiMask = pPlanes->m_uiMask;
    for (int i = 0; i < 6; ++i)
    {
        if ((uiMask & (1u << i)) == 0)
            continue;

        const Plane& plane = pPlanes->m_akPlanes[i];
        for (int j = 0; j < 8; ++j)
        {
            const Vertex& vertex = pVolume->m_akVertices[j];
            float fDot = plane.m_fX * vertex.m_fX + plane.m_fY * vertex.m_fY +
                         plane.m_fZ * vertex.m_fZ - plane.m_fW;
            if (fDot < 0.0f)
                return false;
        }
    }
    return true;
}

// @f4 0x141cc91a0  bsmain/BSOcclusionBox.cpp:704
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_BSOcclusionBox_UpdateForViewPlanes {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS

static inline __m128 DotVector(__m128 a, __m128 b) {
  __m128 m = _mm_mul_ps(a, b);
  __m128 yz = _mm_shuffle_ps(m, m, 0x99);
  __m128 zz = _mm_shuffle_ps(yz, yz, 0x55);
  m = _mm_add_ss(m, yz);
  m = _mm_add_ss(m, zz);
  return _mm_shuffle_ps(m, m, 0);
}

class NiPlane {
public:
  NiPoint3 m_kNormal;
  float m_fConstant;
  float Distance(const NiPoint3 &q) const {
    return m_kNormal.y * q.y + m_kNormal.x * q.x + m_kNormal.z * q.z -
           m_fConstant;
  }
};

class NiFrustumPlanes {
public:
  NiPlane m_akCullingPlanes[6];
  unsigned m_uiActivePlanes, m_uiBasePlaneStates, m_Pad[2];
  bool IsPlaneActive(unsigned i) const {
    return (m_uiActivePlanes & (1u << i)) != 0;
  }
  void EnablePlane(unsigned i) { m_uiActivePlanes |= 1u << i; }
  void DisablePlane(unsigned i) { m_uiActivePlanes &= ~(1u << i); }
};

class BSMultiBoundShape;

class BSOcclusionShape {
public:
  unsigned char shapeData[0x60];
  static bool TestQuadVisible(const NiFrustumPlanes &aViewPlanes,
                              NiPoint3 *apQuadPoints, bool *apEdgeDisabled);
};

extern NiFrustumPlanes BSOcclusionShape_kAdjustedViewPlanes;
extern const unsigned BSOcclusionBox_kTriangles[6][6];

class BSOcclusionBox : public BSOcclusionShape {
public:
  NiPoint3A kHalfExtents;
  NiFrustumPlanes kCachedPlanes[2];
  __declspec(align(16)) NiPoint3A kCachedVertices[8];
  BSMultiBoundShape *pMBShape;
  bool bDisabledPlanes[12];
  int iSecondaryFacePlanes[6];
  unsigned uiHullIndex[8];
  unsigned uiHullLength;
  bool UpdateForViewPlanes(const NiPoint3 &aViewPos);
};

// src: PC_PDB_2019 0x141cc91a0
bool BSOcclusionBox::UpdateForViewPlanes(const NiPoint3 &aViewPos) {
  __declspec(align(16)) NiPoint3A viewPos(aViewPos);
  __declspec(align(16)) NiPoint3A kadjBoxVertices[8];
  for (unsigned i = 0; i < 8; i++)
    _mm_store_ps(&kadjBoxVertices[i].x,
                 _mm_sub_ps(_mm_load_ps(&kCachedVertices[i].x),
                            _mm_load_ps(&viewPos.x)));

  // Each bit marks a view plane that excludes the hull vertex.
  int ivertNegativeFlag[12];
  memset(static_cast<void *>(ivertNegativeFlag), 0, sizeof(ivertNegativeFlag));
  unsigned planeBit;
  bool culled = false;
  for (unsigned i = 0; i < 6; i++) {
    if (BSOcclusionShape_kAdjustedViewPlanes.IsPlaneActive(i)) {
      bool allOutside = true;
      for (unsigned j = 0; j < uiHullLength; j++) {
        const NiPlane &plane = BSOcclusionShape_kAdjustedViewPlanes.m_akCullingPlanes[i];
        int &negative = ivertNegativeFlag[j];
        if (plane.Distance(kadjBoxVertices[uiHullIndex[j]]) >= 0.0f)
          allOutside = false;
        else {
          planeBit = 1u << i;
          negative |= planeBit;
        }
      }
      if (allOutside) {
        culled = true;
        break;
      }
    }
  }

  if (!culled) {
    for (unsigned i = 0; i < uiHullLength; i++) {
      int iflag = ivertNegativeFlag[i];
      unsigned uiPlane = i % 6;
      unsigned uiSet = i / 6;
      unsigned inext = (i + 1) % uiHullLength;
      int inextFlag = ivertNegativeFlag[inext];
      if (iflag & inextFlag) {
        kCachedPlanes[uiSet].DisablePlane(uiPlane);
        continue;
      }
      int idiff = iflag ^ inextFlag;
      // Only planes that separate the endpoints can cut this edge.
      if (idiff) {
        const NiPoint3A &kstart = kadjBoxVertices[uiHullIndex[i]];
        NiPoint3A kdir = kadjBoxVertices[uiHullIndex[inext]] - kstart;
        bool intersectionVisible = false;
        unsigned edgePlaneBit = 1;
        for (unsigned p = 0; p < 6 && !intersectionVisible;
             p++, edgePlaneBit <<= 1) {
          if ((edgePlaneBit & BSOcclusionShape_kAdjustedViewPlanes.m_uiActivePlanes) &&
              (idiff & edgePlaneBit)) {
            const NiPlane &kplane = BSOcclusionShape_kAdjustedViewPlanes.m_akCullingPlanes[p];
            __declspec(align(16)) NiPoint3A kpnorm(kplane.m_kNormal);
            __declspec(align(16)) NiPoint3A kpoint;
            _mm_store_ps(&kpoint.x,
                         _mm_mul_ps(_mm_load_ps1(&kplane.m_fConstant),
                                    _mm_load_ps(&kpnorm.x)));

            float fdenom =
                _mm_cvtss_f32(DotVector(kdir, _mm_load_ps(&kpnorm.x)));
            if (fdenom != 0.0f) {
              float ft = _mm_cvtss_f32(DotVector(_mm_sub_ps(kpoint, kstart),
                                                 _mm_load_ps(&kpnorm.x))) /
                         fdenom;
              if (ft < 0.0f || ft > 1.0f) {
                intersectionVisible = false;
              } else {
                __declspec(align(16)) NiPoint3A kinters;
                _mm_store_ps(
                    &kinters.x,
                    _mm_add_ps(_mm_mul_ps(_mm_load_ps1(&ft), kdir), kstart));
                planeBit = 1;
                intersectionVisible = true;
                for (unsigned q = 0; q < 6 && intersectionVisible;
                     q++, planeBit <<= 1) {
                  if ((planeBit & BSOcclusionShape_kAdjustedViewPlanes.m_uiActivePlanes) && q != p) {
                    if (BSOcclusionShape_kAdjustedViewPlanes.m_akCullingPlanes[q].Distance(kinters) <
                        0.0f)
                      intersectionVisible = false;
                  }
                }
              }
            }
          }
        }
        if (!intersectionVisible) {
          kCachedPlanes[uiSet].DisablePlane(uiPlane);
          continue;
        }
      }
      kCachedPlanes[uiSet].EnablePlane(uiPlane);
    }
  }

  bool anyVisible = false;
  for (unsigned i = 0; i < 6; i++) {
    int iplane = iSecondaryFacePlanes[i];
    if (iplane != -1) {
      NiPoint3 kcorners[4];
      bool bedges[4];
      kcorners[0] = kadjBoxVertices[BSOcclusionBox_kTriangles[i][0]];
      kcorners[1] = kadjBoxVertices[BSOcclusionBox_kTriangles[i][1]];
      kcorners[2] = kadjBoxVertices[BSOcclusionBox_kTriangles[i][2]];
      kcorners[3] = kadjBoxVertices[BSOcclusionBox_kTriangles[i][5]];
      if (TestQuadVisible(BSOcclusionShape_kAdjustedViewPlanes, kcorners, bedges)) {
        kCachedPlanes[static_cast<unsigned>(iplane >> 8)]
            .EnablePlane(iplane & 0xff);
        anyVisible = true;
      }
    }
  }
  return anyVisible;
}
}   // namespace ns_BSOcclusionBox_UpdateForViewPlanes
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
