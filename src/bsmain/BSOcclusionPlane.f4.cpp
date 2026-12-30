// Functions of bsmain/BSOcclusionPlane in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "NiPoint2.h"
#include "NiPoint4.h"
#include "NiMatrix3.h"
#include "NiObject.h"
#include "types/NiCloningProcess.h"

// @f4 0x141cc9af0  bsmain/BSOcclusionPlane.cpp:39
namespace ns_BSOcclusionPlane_ctor {
class NiRTTI;

class NiPoint2 {
public:
  float x, y;
  NiPoint2() {}
  NiPoint2(float fX, float fY) : x(fX), y(fY) {}
};

class NiPoint4 {
public:
  float x, y, z, w;
  void Set(float fX, float fY, float fZ, float fW) {
    x = fX;
    y = fY;
    z = fZ;
    w = fW;
  }
  NiPoint4 &operator=(const NiPoint4 &kPoint) {
    Set(kPoint.x, kPoint.y, kPoint.z, kPoint.w);
    return *this;
  }
};

class NiMatrix3 {
public:
  NiPoint4 m_pEntry[3];
};

class NiPlane {
public:
  NiPlane();
  NiPoint3 m_kNormal;
  float m_fConstant;
};

class NiFrustumPlanes {
public:
  NiFrustumPlanes() : m_uiActivePlanes(0x3f), m_uiBasePlaneStates(0x3f) {}
  NiPlane m_akCullingPlanes[6];
  unsigned int m_uiActivePlanes;
  unsigned int m_uiBasePlaneStates;
  unsigned int m_Pad[2];
};

class NiObject {
public:
  virtual ~NiObject();
  virtual const NiRTTI *GetRTTI() const;
  unsigned int uiRefCount;
};

class BSOcclusionShape : public NiObject {
public:
  BSOcclusionShape();
  NiPoint3 kCenter;
  unsigned int pad_001c;
  NiMatrix3 kRotation;
  unsigned int kCullResult;
  bool bDirtyVertices;
  unsigned char pad_0055[0xb];
};

extern const NiPoint3 NiPoint3_ZERO;
extern const NiMatrix3 NiMatrix3_IDENTITY;

class BSOcclusionPlane : public BSOcclusionShape {
public:
  BSOcclusionPlane();
  virtual ~BSOcclusionPlane();
  virtual const NiRTTI *GetRTTI() const;
  NiPoint2 kHalfExtents;
  NiFrustumPlanes kCachedPlanes;
  NiPoint3 kCachedVertices[4];
  bool bDisabledPlanes[4];
  bool bTwoSided;
  BSOcclusionPlane *pLinkedPlanes[4];
};

// src: PC_PDB_2019 0x141cc9af0
BSOcclusionPlane::BSOcclusionPlane() {
  kCenter.x = NiPoint3_ZERO.x;
  kCenter.y = NiPoint3_ZERO.y;
  kCenter.z = NiPoint3_ZERO.z;
  kHalfExtents = NiPoint2(50.0f, 50.0f);
  kRotation = NiMatrix3_IDENTITY;
  kCullResult = 0;
  bTwoSided = true;
  for (unsigned int i = 0; i < 4; ++i)
    pLinkedPlanes[i] = 0;
}
}   // namespace ns_BSOcclusionPlane_ctor

// @f4 0x141cc9c70  bsmain/BSOcclusionPlane.cpp:61
namespace ns_BSOcclusionPlane_ctor_NiPoint3 {


class NiPlane
{
public:
    NiPlane();
    NiPoint3 m_kNormal;
    float m_fConstant;
};

class NiFrustumPlanes
{
public:
    NiFrustumPlanes() : m_uiActivePlanes(0x3f), uiUnknown64(0x3f) {}
    NiPlane m_akPlanes[6]; // One plane per frustum face.
    unsigned int m_uiActivePlanes; // Name inferred from DisablePlane.
    unsigned int uiUnknown64; // meaning unknown
    unsigned __int64 uiUnknown68; // meaning unknown
};



class BSOcclusionShape : public NiObject
{
public:
    BSOcclusionShape(const NiPoint3& arCenter, const NiMatrix3& arRotation);
    NiPoint3 kCenter; // Name inferred from the constructor parameter.
    NiMatrix3 kRotation; // Name inferred from the constructor parameter.
    unsigned int uiUnknown50; // meaning unknown
    bool bUnknown54; // meaning unknown
};

class BSOcclusionPlane : public BSOcclusionShape
{
public:
    BSOcclusionPlane(const NiPoint3& arCenter, const NiPoint2& arHalfExtents, const NiMatrix3& arRotation);
    NiPoint2 kHalfExtents;
    NiFrustumPlanes kCachedPlanes;
    NiPoint3 kCachedVertices[4];
    bool bDisabledPlanes[4];
    bool bTwoSided;
    BSOcclusionPlane* pLinkedPlanes[4];
};

// src: PC_PDB_2019 0x141cc9c70
BSOcclusionPlane::BSOcclusionPlane(const NiPoint3& arCenter, const NiPoint2& arHalfExtents, const NiMatrix3& arRotation)
    : BSOcclusionShape(arCenter, arRotation), kHalfExtents(arHalfExtents), bTwoSided(true)
{
    uiUnknown50 = 0;
    for (int i = 0; i < 4; ++i)
        pLinkedPlanes[i] = 0;
}
}   // namespace ns_BSOcclusionPlane_ctor_NiPoint3
