#include "f4_common.h"
#include <float.h>
#include <math.h>
#include <xmmintrin.h>
#include "NiPoint3.h"
#include "MemoryManager.h"
#include "stddef.h"
#include "shared/NiFrustum.h"
#include "shared/BSTPointDefaultOps.h"
#include "types/BSMultiBoundShape.h"
#include "types/ScrapHeap.h"


class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
  float w;
  NiPoint3A() {}
  NiPoint3A(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
  }
  NiPoint3A(__m128 v) { _mm_store_ps(&x, v); }
  NiPoint3A(const NiPoint3A &o) { _mm_store_ps(&x, _mm_load_ps(&o.x)); }
  operator __m128() const { return _mm_load_ps(&x); }
  NiPoint3A operator+(const NiPoint3A &b) const { return _mm_add_ps(*this, b); }
  NiPoint3A operator-(const NiPoint3A &b) const { return _mm_sub_ps(*this, b); }
  __m128 DotVector(const NiPoint3A &o) const {
    __m128 m = _mm_mul_ps(*this, o);
    __m128 yz = _mm_shuffle_ps(m, m, 0x99);
    m = _mm_add_ss(m, yz);
    yz = _mm_shuffle_ps(yz, yz, 0x55);
    m = _mm_add_ss(m, yz);
    return _mm_shuffle_ps(m, m, 0);
  }
  float Dot(const NiPoint3A &o) const { return _mm_cvtss_f32(DotVector(o)); }
  static float Dot(NiPoint3A a, NiPoint3A b) { return a.Dot(b); }
};

class NiPlane {
public:
  enum Sides { NO_SIDE, POSITIVE_SIDE, NEGATIVE_SIDE };
  NiPoint3 m_kNormal;
  float m_fConstant;
  NiPlane(const NiPoint3 &kP0, const NiPoint3 &kP1, const NiPoint3 &kP2);
  static float Dot(NiPoint3 a, NiPoint3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
  float Distance(const NiPoint3 &q) const { return Dot(m_kNormal, q) - m_fConstant; }
  int WhichSide(const NiPoint3 &q) const {
    float fDistance = Distance(q);
    if (fDistance < 0.0f)
      return NEGATIVE_SIDE;
    else if (fDistance > 0.0f)
      return POSITIVE_SIDE;
    else
      return NO_SIDE;
  }
};

class NiFrustumPlanes {
public:
  NiPlane m_akCullingPlanes[6];
  unsigned int m_uiActivePlanes;
  unsigned int m_uiBasePlaneStates;
  unsigned int m_Pad[2];
  void EnablePlane(unsigned int i) { m_uiActivePlanes |= 1 << i; }
};

class NiMatrix3 {
public:
  float m_pEntry[3][4];
};

class NiTransform {
public:
  NiMatrix3 m_Rotate;
  NiPoint3 m_Translate;
  float m_fScale;
};


class NiCamera {
public:
  char localAndParent[0x70];
  NiTransform m_kWorld;
  char cameraData[0xb0];
  NiFrustum m_kViewFrustum;
  bool WorldPtToScreenPt3(const NiPoint3 &kPt, float &fBx, float &fBy, float &fBz, float fZeroTolerance) const;
};

template <class T, class Ops = BSTPointDefaultOps<T> > class BSTPoint2 {
public:
  T x, y;
};

class BSUtilities {
public:
  static void GenerateConvexHull2D(ScrapHeap *apScrapHeap, unsigned int auiInCount, const BSTPoint2<int> *apIn,
                                   unsigned int &auiOutCount, unsigned int *apOut);
};


class BSOcclusionShape {
public:
  virtual ~BSOcclusionShape();
  unsigned int m_uiRefCount;
  NiPoint3A kCenter;
  NiMatrix3 kRotation;
  int kCullResult;
  bool bDirtyVertices;
};

extern NiPoint3 NiPoint3_ZERO;
extern const unsigned int BSOcclusionBox_kTriangles[6][6];

class BSOcclusionBox : public BSOcclusionShape {
public:
  NiPoint3A kHalfExtents;
  NiFrustumPlanes kCachedPlanes[2];
  NiPoint3A kCachedVertices[8];
  BSMultiBoundShape *pMBShape;
  bool bDisabledPlanes[12];
  int iSecondaryFacePlanes[6];
  unsigned int uiHullIndex[8];
  unsigned int uiHullLength;
  void UpdateVertices();
  bool UpdateForViewPlanes(const NiPoint3 &aViewPos);
  bool UpdateFrustumPlanes(const NiCamera &aCamera);
};

// src: PC_PDB_2019 0x141cc81d0
bool BSOcclusionBox::UpdateFrustumPlanes(const NiCamera &aCamera) {
  static_assert(offsetof(BSOcclusionBox, kCullResult) == 0x50, "culling");
  static_assert(offsetof(BSOcclusionBox, kCachedVertices) == 0x150, "vertices");
  bool bret = true;
  if (kCullResult == 0) {
    const NiPoint3 &kviewpos = aCamera.m_kWorld.m_Translate;
    UpdateVertices();
    ScrapHeap *pHeap = MemoryManager::Instance().GetThreadScrapHeap();
    BSTPoint2<int> *pPoints = static_cast<BSTPoint2<int> *>(pHeap->Allocate(sizeof(BSTPoint2<int>) * 8, 8));
    NiPoint3 ktransf = NiPoint3_ZERO;
    NiPoint3 kdir;
    kdir.x = aCamera.m_kWorld.m_Rotate.m_pEntry[0][0];
    kdir.y = aCamera.m_kWorld.m_Rotate.m_pEntry[0][1];
    kdir.z = aCamera.m_kWorld.m_Rotate.m_pEntry[0][2];
    float fNearest = FLT_MAX;
    for (unsigned int i = 0; i < 8; i++) {
      aCamera.WorldPtToScreenPt3(kCachedVertices[i], ktransf.x, ktransf.y, ktransf.z, 1e-5f);
      pPoints[i].x = static_cast<int>(ceilf(ktransf.x * 1024.0f));
      pPoints[i].y = static_cast<int>(ceilf(ktransf.y * 1024.0f));
      NiPoint3A kdirA(kdir);
      NiPoint3A knewpoint(kviewpos);
      float fDist = NiPoint3A::Dot(kdirA, kCachedVertices[i] - knewpoint) - aCamera.m_kViewFrustum.m_fNear;
      if (!(fNearest < fDist))
        fNearest = fDist;
    }
    if (fNearest < 0.0f) {
      fNearest *= 1.1f;
      NiPoint3 koffset;
      koffset.x = -(kdir.x * fNearest);
      koffset.y = -(kdir.y * fNearest);
      koffset.z = -(kdir.z * fNearest);
      for (unsigned int i = 0; i < 8; i++) {
        NiPoint3A k2 = kCachedVertices[i] + NiPoint3A(koffset);
        aCamera.WorldPtToScreenPt3(k2, ktransf.x, ktransf.y, ktransf.z, 1e-5f);
        pPoints[i].x = static_cast<int>(ceilf(ktransf.x * 1024.0f));
        pPoints[i].y = static_cast<int>(ceilf(ktransf.y * 1024.0f));
      }
    }
    BSUtilities::GenerateConvexHull2D(pHeap, 8, pPoints, uiHullLength, uiHullIndex);
    if (uiHullLength > 6) {
      pHeap->Deallocate(pPoints);
      return false;
    }
    kCachedPlanes[0].m_uiActivePlanes = 0;
    kCachedPlanes[1].m_uiActivePlanes = 0;
    unsigned int uiSet = 0;
    unsigned int uiPlane = 0;
    for (unsigned int i = 0; i < uiHullLength; i++) {
      NiPoint3A knewpoint(kviewpos);
      const NiPoint3A &kvertex = kCachedVertices[uiHullIndex[i]];
      const NiPoint3A &knext = kCachedVertices[uiHullIndex[(i + 1) % uiHullLength]];
      NiPoint3A k2 = kvertex - knewpoint + kvertex;
      kCachedPlanes[uiSet].EnablePlane(uiPlane);
      kCachedPlanes[uiSet].m_akCullingPlanes[uiPlane] = NiPlane(kvertex, k2, knext);
      uiPlane++;
      if (uiPlane >= 6) {
        uiPlane = 0;
        uiSet++;
      }
    }
    for (unsigned int i = 0; i < 6; i++) {
      NiPlane kplane(kCachedVertices[BSOcclusionBox_kTriangles[i][0]], kCachedVertices[BSOcclusionBox_kTriangles[i][1]],
                     kCachedVertices[BSOcclusionBox_kTriangles[i][2]]);
      if (kplane.WhichSide(kviewpos) == NiPlane::POSITIVE_SIDE) {
        iSecondaryFacePlanes[i] = -1;
      } else {
        kCachedPlanes[uiSet].EnablePlane(uiPlane);
        kCachedPlanes[uiSet].m_akCullingPlanes[uiPlane] = kplane;
        iSecondaryFacePlanes[i] = (uiSet << 8) | uiPlane;
        uiPlane++;
        if (uiPlane >= 6) {
          uiPlane = 0;
          uiSet++;
        }
      }
    }
    pHeap->Deallocate(pPoints);
    bret = UpdateForViewPlanes(kviewpos);
  } else if (kCullResult != 1) {
    bret = false;
  }
  return bret;
}
