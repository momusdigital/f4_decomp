// Functions of gamebryo/corelibs/niparticle/NiPSysBoundUpdateModifier in the original source (src: PDB 1.10.155).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include "NiTransform.h"
#include <xmmintrin.h>
#include "NiObject.h"
#include <float.h>
#include <math.h>
#include <cmath>
#include "shared/NiTFlags.h"
#include "shared/NiQuaternion.h"
#include "NiPointer.h"
#include "NiObjectNET.h"
#include "NiAVObject.h"
#include "shared/NiColorA.h"
#include "NiPoint3.h"
#include "types/NiNode.h"
#include "types/BSFadeNode.h"
#include "types/BSMultiBoundNode.h"
#include "types/BSTriShape.h"
#include "types/BSDynamicTriShape.h"
#include "types/BSSegmentedTriShape.h"
#include "types/BSSubIndexTriShape.h"
#include "types/NiGeometry.h"
#include "types/BSLines.h"
#include "types/NiControllerManager.h"
#include "types/NiCloningProcess.h"
#include "types/NiObjectGroup.h"
#include "types/NiExtraDataContainer.h"
#include "types/NiCollisionObject.h"
#include "types/NiParticleInfo.h"
#include "types/NiSwitchNode.h"
#include "types/BSGeometry.h"
#include "types/NiTriStrips.h"
#include "types/NiTriBasedGeom.h"
#include "types/NiTriShape.h"
#include "types/NiParticles.h"
#include "types/NiParticleSystem.h"
#include "types/bhkNPCollisionObject.h"
#include "types/NiStream.h"
#include "types/NiTimeController.h"
#include "types/NiProperty.h"
#include "types/NiRTTI.h"

// @f4 0x141c6b950  gamebryo/corelibs/niparticle/NiPSysBoundUpdateModifier.cpp:53
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_NiPSysBoundUpdateModifier_Update {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS

class BSGeometry;
class NiTriStrips;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class NiParticlesData;
class NiPSysData;
class NiPSysModifier;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiTimeController;
namespace BSSkin
{
class Instance;
}


// src: PC_PDB_2019 NiObject
class NiObject : public NiRefObject
{
  public:
    virtual const NiRTTI *GetRTTI() const;
    virtual NiNode *IsNode();
    virtual const NiNode *IsNode() const;
    virtual NiSwitchNode *IsSwitchNode();
    virtual BSFadeNode *IsFadeNode();
    virtual BSMultiBoundNode *IsMultiBoundNode();
    virtual BSGeometry *IsGeometry();
    virtual NiTriStrips *IsTriStrips();
    virtual BSTriShape *IsTriShape();
    virtual BSDynamicTriShape *IsDynamicTriShape();
    virtual BSSegmentedTriShape *IsSegmentedTriShape();
    virtual BSSubIndexTriShape *IsSubIndexTriShape();
    virtual NiGeometry *IsNiGeometry();
    virtual NiTriBasedGeom *IsNiTriBasedGeom();
    virtual NiTriShape *IsNiTriShape();
    virtual NiParticles *IsParticlesGeom();
    virtual NiParticleSystem *IsParticleSystem();
    virtual BSLines *IsLinesGeom();
    virtual NiLight *IsLight();
    virtual bhkNiCollisionObject *IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject *IsBhkBlendCollisionObject();
    virtual bhkRigidBody *IsBhkRigidBody() const;
    virtual bhkLimitedHingeConstraint *IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject *IsbhkNPCollisionObject();
    virtual NiObject *CreateClone(NiCloningProcess &);
    virtual void LoadBinary(NiStream &);
    virtual void LinkObject(NiStream &);
    virtual bool RegisterStreamables(NiStream &);
    virtual void SaveBinary(NiStream &);
    virtual bool IsEqual(NiObject *);
    virtual void ProcessClone(NiCloningProcess &);
    virtual void PostLinkObject(NiStream &);
    virtual bool StreamCanSkip();
    virtual const NiRTTI *GetStreamableRTTI() const;
    virtual unsigned int GetBlockAllocationSize() const;
    virtual NiObjectGroup *GetGroup() const;
    virtual void SetGroup(NiObjectGroup *);
    virtual NiControllerManager *IsNiControllerManager();
    bool IsKindOf(const NiRTTI *type) const
    {
        for (const NiRTTI *current = GetRTTI(); current; current = current->m_pkBaseRTTI)
            if (current == type)
                return true;
        return false;
    }
};


extern const __m128 DirectX_g_XMInfinity;

// src: PC_PDB_2019 NiBound
class NiBound
{
  public:
    NiBound() : m_kCenter(NiPoint3::ZERO), m_fRadius(0.0f)
    {
    }
    void SetCenterAndRadius(const NiPoint3 &center, float radius)
    {
        m_kCenter = center;
        m_fRadius = radius;
    }
    void Merge(const NiBound *);
    void SetCenter(const NiPoint3 &center)
    {
        m_kCenter = center;
    }
    void SetRadius(float radius)
    {
        m_fRadius = radius;
    }
    NiPoint3 m_kCenter;
    union {
        float m_fRadius;
        int m_iRadiusAsInt;
    };
};
// src: PC_PDB_2019 BSGeometry
class BSGeometry : public NiAVObject
{
  public:
    NiBound kModelBound;
    NiPointer<NiProperty> spProperties[2];
    NiPointer<BSSkin::Instance> spSkinInstance;
    void *pRendererData;
    unsigned __int64 uiVertexDesc;
    unsigned char ucType;
    bool Registered;
};
// src: PC_PDB_2019 NiParticles
class NiParticles : public BSGeometry
{
  public:
    NiPointer<NiParticlesData> m_spModelData;
    unsigned short sFarFadeBegin, sFarFadeEnd, sNearFadeBegin, sNearFadeEnd;
};
// src: PC_PDB_2019 NiParticleSystem
// Only inherited state is needed through the particle-system pointer.
class NiParticleSystem : public NiParticles
{
};
// src: PC_PDB_2019 NiParticlesData
class NiParticlesData : public NiObject
{
  public:
    bool m_bIsOldRotatingParticlesObject;
    unsigned short m_usVertices, m_usActive;
    __declspec(align(16)) NiBound m_kBound;
    NiQuaternion *m_pkRotations;
    NiPoint3 *pPositions;
    NiColorA *pColors;
    float *m_pfRadii;
    float *m_pfSizes;
    float *m_pfRotationAngles;
    NiPoint3 *m_pkRotationAxes;
    NiColorA *m_pkSubTextureOffsets;
    unsigned char *m_pucTextureIndices;
    unsigned int m_uiSubTextureOffsetCount;
    float fAspectRatio, fSpeedToAspectAspect2, fSpeedToAspectSpeed1, fSpeedToAspectSpeed2;
    unsigned short usFlags;
};
// src: PC_PDB_2019 NiPSysData
class NiPSysData : public NiParticlesData
{
  public:
    NiParticleInfo *m_pkParticleInfo;
    float *m_pfRotationSpeeds;
    unsigned short m_usNumAddedParticles, m_usAddedParticlesBase;
};
// src: PC_PDB_2019 NiMeshPSysData
class NiMeshPSysData : public NiPSysData
{
};
// src: PC_PDB_2019 BSStripPSysData
class BSStripPSysData : public NiPSysData
{
};

// src: PC_PDB_2019 NiPSysModifier
class NiPSysModifier : public NiObject
{
  public:
    virtual bool Update(float, NiPSysData *, NiPoint3 *, NiPoint3 *, NiColorA *) = 0;
    BSFixedString m_kName;
    unsigned int m_uiOrder;
    NiParticleSystem *m_pkTarget;
    bool m_bActive;
};
// src: PC_PDB_2019 NiPSysBoundUpdateModifier
class NiPSysBoundUpdateModifier : public NiPSysModifier
{
  public:
    virtual bool Update(float, NiPSysData *, NiPoint3 *, NiPoint3 *, NiColorA *);
    void SetUpdateSkip(short);
    short m_sUpdateSkip;
    unsigned short m_usUpdateCount;
    NiBound *m_pkSkipBounds;

  protected:
    void UpdateMeshBounds(float, NiMeshPSysData *);
    void UpdateStripBounds(float, BSStripPSysData *, NiPoint3 *);
};
extern const NiRTTI NiMeshPSysData_ms_RTTI, BSStripPSysData_ms_RTTI;

inline float MinFloat(float a, float b)
{
    return a >= b ? b : a;
}
inline float MaxFloat(float a, float b)
{
    return a > b ? a : b;
}
// Length of the x, y, z lanes, splatted to all four lanes (the SSE2 form of the vector library's 3-vector length).
inline __m128 Vector3Length(__m128 v)
{
    __m128 lengthSq = _mm_mul_ps(v, v);
    __m128 temp = _mm_shuffle_ps(lengthSq, lengthSq, _MM_SHUFFLE(1, 2, 1, 2));
    lengthSq = _mm_add_ss(lengthSq, temp);
    temp = _mm_shuffle_ps(temp, temp, _MM_SHUFFLE(1, 1, 1, 1));
    lengthSq = _mm_add_ss(lengthSq, temp);
    lengthSq = _mm_shuffle_ps(lengthSq, lengthSq, _MM_SHUFFLE(0, 0, 0, 0));
    return _mm_sqrt_ps(lengthSq);
}

inline void StorePoint(NiPoint3 &destination, __m128 point)
{
    __m128 y = _mm_shuffle_ps(point, point, _MM_SHUFFLE(1, 1, 1, 1));
    __m128 z = _mm_shuffle_ps(point, point, _MM_SHUFFLE(2, 2, 2, 2));
    _mm_store_ss(&destination.x, point);
    destination.y = y.m128_f32[0];
    destination.z = _mm_cvtss_f32(z);
}
inline float PointLength(__m128 point)
{
    // Infinite lengths are discarded before the bound radius is stored.
    __m128 length = Vector3Length(point);
    length = _mm_and_ps(length, _mm_cmpneq_ps(length, DirectX_g_XMInfinity));
    return _mm_cvtss_f32(length);
}

static_assert(sizeof(NiObject) == 16, "NiObject");
static_assert(sizeof(NiObjectNET) == 40, "NiObjectNET");
static_assert(sizeof(NiPoint3) == 12, "NiPoint3");
static_assert(sizeof(NiPoint3A) == 16, "NiPoint3A");
static_assert(sizeof(NiBound) == 16, "NiBound");
static_assert(sizeof(NiAVObject) == 288, "NiAVObject");
static_assert(sizeof(BSGeometry) == 352, "BSGeometry");
static_assert(sizeof(NiParticles) == 368, "NiParticles");
static_assert(offsetof(BSGeometry, kModelBound) == 288, "model bound");
static_assert(sizeof(NiParticlesData) == 144, "NiParticlesData");
static_assert(sizeof(NiPSysData) == 176, "NiPSysData");
static_assert(offsetof(NiParticlesData, m_kBound) == 32, "particle bound");
static_assert(offsetof(NiParticlesData, m_pfRadii) == 72, "radii");
static_assert(offsetof(NiParticlesData, m_pfSizes) == 80, "sizes");
static_assert(sizeof(NiPSysModifier) == 48, "NiPSysModifier");
static_assert(sizeof(NiPSysBoundUpdateModifier) == 64, "NiPSysBoundUpdateModifier");
static_assert(offsetof(NiPSysBoundUpdateModifier, m_sUpdateSkip) == 48, "skip");
static_assert(offsetof(NiPSysBoundUpdateModifier, m_usUpdateCount) == 50, "count");
static_assert(offsetof(NiPSysBoundUpdateModifier, m_pkSkipBounds) == 56, "saved bounds");

// src: PC_PDB_2019 0x141c6b950
bool NiPSysBoundUpdateModifier::Update(float fTime, NiPSysData *pkData, NiPoint3 *apVerts, NiPoint3 *, NiColorA *)
{
    unsigned short active = pkData->m_usActive;
    if (!active)
    {
        pkData->m_kBound.SetCenter(NiPoint3::ZERO);
        pkData->m_kBound.SetRadius(0.0f);
        m_usUpdateCount = 0;
    }
    else if (pkData->IsKindOf(&NiMeshPSysData_ms_RTTI))
        UpdateMeshBounds(fTime, static_cast<NiMeshPSysData *>(pkData));
    else if (pkData->IsKindOf(&BSStripPSysData_ms_RTTI))
        UpdateStripBounds(fTime, static_cast<BSStripPSysData *>(pkData), apVerts);
    else
    {
        if (m_sUpdateSkip == -1)
            SetUpdateSkip(static_cast<short>(pkData->m_usVertices / 50 + 1));
        const float *radii = pkData->m_pfRadii;
        const float *sizes = pkData->m_pfSizes;
        int step = active / 50 + 1;
        if (m_sUpdateSkip < step)
            step = m_sUpdateSkip;
        step = step > 1 ? step : 1;
        NiPoint3 kMin = apVerts[0];
        NiPoint3 kMax = kMin;
        for (int i = m_usUpdateCount; i < active; i += step)
        {
            float radius = sizes[i] * radii[i];
            kMin.x = MinFloat(kMin.x, apVerts[i].x - radius);
            kMax.x = MaxFloat(kMax.x, apVerts[i].x + radius);
            kMin.y = MinFloat(kMin.y, apVerts[i].y - radius);
            kMax.y = MaxFloat(kMax.y, apVerts[i].y + radius);
            kMin.z = MinFloat(kMin.z, apVerts[i].z - radius);
            kMax.z = MaxFloat(kMax.z, apVerts[i].z + radius);
        }
        __declspec(align(16)) NiPoint3A minimumCopy(kMin);
        __declspec(align(16)) NiPoint3A maximumCopy(kMax);
        const __m128 &minimum = *reinterpret_cast<const __m128 *>(&minimumCopy);
        const __m128 &maximum = *reinterpret_cast<const __m128 *>(&maximumCopy);
        __m128 center = _mm_mul_ps(_mm_add_ps(minimum, maximum), _mm_set1_ps(0.5f));
        __m128 extent = _mm_sub_ps(maximum, minimum);
        StorePoint(m_pkSkipBounds[m_usUpdateCount].m_kCenter, center);
        m_pkSkipBounds[m_usUpdateCount].m_fRadius = PointLength(extent) * 0.5f;
        for (int i = step; i < m_sUpdateSkip; ++i)
        {
            m_pkSkipBounds[i].SetCenter(NiPoint3::ZERO);
            m_pkSkipBounds[i].SetRadius(0.0f);
        }
        NiBound kTotal;
        kTotal.SetCenter(m_pkSkipBounds[m_usUpdateCount].m_kCenter);
        kTotal.SetRadius(m_pkSkipBounds[m_usUpdateCount].m_fRadius);
        for (int i = 1; i < step; ++i)
            if (m_pkSkipBounds[i].m_fRadius != 0.0f && m_pkSkipBounds[i].m_fRadius == m_pkSkipBounds[i].m_fRadius)
                kTotal.Merge(&m_pkSkipBounds[i]);
        pkData->m_kBound.SetCenter(kTotal.m_kCenter);
        pkData->m_kBound.SetRadius(kTotal.m_fRadius);
        if (pkData->m_kBound.m_fRadius == 0.0f || pkData->m_kBound.m_fRadius != pkData->m_kBound.m_fRadius)
            pkData->m_kBound.m_fRadius = pkData->m_pfRadii[0] * pkData->m_pfSizes[0];
        ++m_usUpdateCount;
        if (m_usUpdateCount >= step)
            m_usUpdateCount = 0;
    }
    m_pkTarget->kModelBound.SetCenterAndRadius(pkData->m_kBound.m_kCenter, pkData->m_kBound.m_fRadius);
    return true;
}
}   // namespace ns_NiPSysBoundUpdateModifier_Update
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x141c6be50  gamebryo/corelibs/niparticle/NiPSysBoundUpdateModifier.cpp:171
namespace ns_NiPSysBoundUpdateModifier_UpdateMeshBounds {
extern const NiPoint3 NiPoint3_ZERO;
struct NiBound {
  NiPoint3 center;
  union {
    float radius;
    int radiusBits;
  };

  void Merge(const NiBound &other);
};
struct ParticleMesh {
  char sceneData[0xb0];
  NiBound worldBound;
};
struct NiNode : ParticleMesh {
  char nodeData[0x128 - 0xc0];
  ParticleMesh **m_kChildren_m_pBase;
};
struct NiMeshPSysData {
  char objectFields[0x12];
  unsigned short capacity, active;
  char particleFields[0x48 - 0x16];
  float *radii, *m_pfSizes;
  char meshFields[0xb0 - 0x58];
  NiNode *m_spParticleMeshes;
};
struct NiPSysBoundUpdateModifier {
  char modifierData[0x30];
  short updateSkip;
  unsigned short updateIndex;
  NiBound *bounds;
  void SetUpdateSkip(short);
  void UpdateMeshBounds(float, const NiMeshPSysData &data);
};
void NiPSysBoundUpdateModifier::UpdateMeshBounds(float,
                                              const NiMeshPSysData &pkMeshData) {
  unsigned short active = pkMeshData.active;
  NiNode *node = pkMeshData.m_spParticleMeshes;
  if (updateSkip == -1)
    SetUpdateSkip(static_cast<short>(pkMeshData.capacity / 20 + 1));
  int requested = active / 20 + 1;
  int capped = updateSkip < requested ? updateSkip : requested;
  int stride = capped > 1 ? capped : 1;
  NiBound kTotal = node->m_kChildren_m_pBase[0]->worldBound;
  for (unsigned short index = updateIndex; index < active;
       index += static_cast<unsigned short>(stride)) {
    kTotal.Merge(node->m_kChildren_m_pBase[index]->worldBound);
  }
  bounds[updateIndex].center = kTotal.center;
  bounds[updateIndex].radius = kTotal.radius;
  for (int index = stride; index < updateSkip; ++index) {
    bounds[index].center = NiPoint3_ZERO;
    bounds[index].radius = 0;
  }
  for (int index = 1; index < stride; ++index) {
    if (bounds[index].radius != 0.0f)
      kTotal.Merge(bounds[index]);
  }
  float radius = kTotal.radius;
  if (radius == 0.0f)
    radius = pkMeshData.radii[0] * pkMeshData.m_pfSizes[0];
  node->worldBound.center = kTotal.center;
  node->worldBound.radius = radius;
  if (++updateIndex >= stride)
    updateIndex = 0;
}
}   // namespace ns_NiPSysBoundUpdateModifier_UpdateMeshBounds

// @f4 0x141c6c0e0  gamebryo/corelibs/niparticle/NiPSysBoundUpdateModifier.cpp:231
namespace ns_NiPSysBoundUpdateModifier_UpdateStripBounds {
class NiParticlesData;
class NiPSysData;
class NiPSysModifier;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
namespace BSSkin
{
class Instance;
}
namespace BSStringPool
{
struct Entry;
}


// src: PC_PDB_2019 NiObject
// src: PC_PDB_2019 NiPoint3
class NiPoint3
{
  public:
    NiPoint3()
    {
    }
    NiPoint3(float a, float b, float c) : x(a), y(b), z(c)
    {
    }
    NiPoint3(const NiPoint3 &other) : x(other.x), y(other.y), z(other.z)
    {
    }
    NiPoint3 &operator=(const NiPoint3 &other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
    NiPoint3 &operator+=(const NiPoint3 &other)
    {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }
    NiPoint3 &operator*=(float scale)
    {
        x *= scale;
        y *= scale;
        z *= scale;
        return *this;
    }
    float x, y, z;
};
extern const NiPoint3 NiPoint3_ZERO;
// src: PC_PDB_2019 NiBound
// Alignment inferred from bound placement in containing objects.
class __declspec(align(16)) NiBound
{
  public:
    NiBound() : m_kCenter(NiPoint3_ZERO), m_iRadiusAsInt(0)
    {
    }
    void Merge(const NiBound *);
    void SetCenter(const NiPoint3 &center)
    {
        m_kCenter = center;
    }
    void SetRadius(float radius)
    {
        m_fRadius = radius;
    }
    NiPoint3 m_kCenter;
    union {
        float m_fRadius;
        int m_iRadiusAsInt;
    };
};
// src: PC_PDB_2019 NiParticlesData
class NiParticlesData : public NiObject
{
  public:
    bool m_bIsOldRotatingParticlesObject;
    unsigned short m_usVertices, m_usActive;
    NiBound m_kBound;
    NiQuaternion *m_pkRotations;
    NiPoint3 *pPositions;
    NiColorA *pColors;
    float *m_pfRadii;
    float *m_pfSizes;
    float *m_pfRotationAngles;
    NiPoint3 *m_pkRotationAxes;
    NiColorA *m_pkSubTextureOffsets;
    unsigned char *m_pucTextureIndices;
    unsigned int m_uiSubTextureOffsetCount;
    float fAspectRatio, fSpeedToAspectAspect2, fSpeedToAspectSpeed1, fSpeedToAspectSpeed2;
    unsigned short usFlags;
};
// src: PC_PDB_2019 NiPSysData
class NiPSysData : public NiParticlesData
{
  public:
    NiParticleInfo *m_pkParticleInfo;
    float *m_pfRotationSpeeds;
    unsigned short m_usNumAddedParticles, m_usAddedParticlesBase;
};
// src: PC_PDB_2019 BSStripPSysData
class BSStripPSysData : public NiPSysData
{
  public:
    struct PointData
    {
        NiPoint3 kPoint;
        NiPoint3 kVertex[4];
        NiPoint3 kStartVertex[4];
        NiPoint3 kDir;
        NiPoint3 kNormal[2];
        NiPoint3 kVelocity;
        NiColorA kColor;
        float fSize, fRadii, fBirthTime;
    };
    struct StripData
    {
        PointData *pPointList;
        int usPointCount, usHighestPointCount, usMaxPointCount, iFirstIndex, iLastIndex;
        float fLastTime, fTimeOfLastNewSegment;
    };
    const NiPoint3 *GetPointVerts(unsigned short, unsigned short) const;
    float GetPointRadii(unsigned short, unsigned short) const;
    float GetPointSize(unsigned short, unsigned short) const;
    unsigned short GetPointCount(unsigned short) const;
    StripData *pStripList;
    float fStartCapSize, fEndCapSize, fPointAge;
    unsigned short usMaxPointCount;
    bool bDoZPrePass;
};
// src: PC_PDB_2019 NiPSysModifier
class NiPSysModifier : public NiObject
{
  public:
    virtual bool Update(float, NiPSysData *, NiPoint3 *, NiPoint3 *, NiColorA *) = 0;
    BSFixedString m_kName;
    unsigned int m_uiOrder;
    NiParticleSystem *m_pkTarget;
    bool m_bActive;
};
// src: PC_PDB_2019 NiPSysBoundUpdateModifier
class NiPSysBoundUpdateModifier : public NiPSysModifier
{
  public:
    virtual bool Update(float, NiPSysData *, NiPoint3 *, NiPoint3 *, NiColorA *);
    void SetUpdateSkip(short);
    short m_sUpdateSkip;
    unsigned short m_usUpdateCount;
    NiBound *m_pkSkipBounds;

  protected:
    void UpdateStripBounds(float, BSStripPSysData *, NiPoint3 *);
};
inline float MinFloat(float a, float b)
{
    return a < b ? a : b;
}
inline float MaxFloat(float a, float b)
{
    return a > b ? a : b;
}
static_assert(sizeof(NiPoint3) == 12, "point");
static_assert(sizeof(NiBound) == 16, "bound");
static_assert(__alignof(NiBound) == 16, "bound alignment");
static_assert(sizeof(NiParticlesData) == 144, "particle data");
static_assert(offsetof(NiParticlesData, m_kBound) == 32, "particle bound");
static_assert(offsetof(NiParticlesData, m_usActive) == 20, "active count");
static_assert(sizeof(NiPSysData) == 176, "system data");
static_assert(sizeof(BSStripPSysData) == 208, "strip data");
static_assert(offsetof(BSStripPSysData, pStripList) == 176, "strip list");
static_assert(sizeof(BSStripPSysData::StripData) == 40, "strip record");
static_assert(offsetof(BSStripPSysData::StripData, usPointCount) == 8, "point count");
static_assert(offsetof(BSStripPSysData::StripData, usMaxPointCount) == 16, "capacity");
static_assert(offsetof(BSStripPSysData::StripData, iFirstIndex) == 20, "first point");
static_assert(sizeof(BSStripPSysData::PointData) == 184, "point record");
static_assert(offsetof(BSStripPSysData::PointData, kVertex) == 12, "vertex");
static_assert(offsetof(BSStripPSysData::PointData, fSize) == 172, "size");
static_assert(offsetof(BSStripPSysData::PointData, fRadii) == 176, "radii");
static_assert(sizeof(NiPSysModifier) == 48, "modifier");
static_assert(sizeof(NiPSysBoundUpdateModifier) == 64, "bounds modifier");
static_assert(offsetof(NiPSysBoundUpdateModifier, m_sUpdateSkip) == 48, "skip");
static_assert(offsetof(NiPSysBoundUpdateModifier, m_usUpdateCount) == 50, "history index");
static_assert(offsetof(NiPSysBoundUpdateModifier, m_pkSkipBounds) == 56, "history bounds");
// src: PC_PDB_2019 0x141c6c0e0
void NiPSysBoundUpdateModifier::UpdateStripBounds(float, BSStripPSysData *pkStripData, NiPoint3 *)
{
    unsigned short active = pkStripData->m_usActive;
    if (m_sUpdateSkip == -1)
        SetUpdateSkip(static_cast<short>(pkStripData->m_usVertices / 10 + 1));
    unsigned short skip = static_cast<unsigned short>(m_sUpdateSkip);
    unsigned short step = static_cast<unsigned short>(active / 10 + 1);
    if (step > 1)
        step = 1;
    else if (step < skip)
        step = skip;
    float minX = FLT_MAX, minY = FLT_MAX, minZ = FLT_MAX;
    float maxX = -FLT_MAX, maxY = -FLT_MAX, maxZ = -FLT_MAX;
    for (unsigned short strip = m_usUpdateCount; strip < active; strip += step)
    {
        unsigned int count = pkStripData->GetPointCount(strip);
        if (count >= 2)
        {
            unsigned short point = static_cast<unsigned short>(pkStripData->pStripList[strip].iFirstIndex);
            for (unsigned short visited = 0; visited < count; ++visited)
            {
                const NiPoint3 *position = pkStripData->GetPointVerts(strip, point);
                float radius = pkStripData->GetPointRadii(strip, point) * pkStripData->GetPointSize(strip, point);
                minX = MinFloat(minX, position->x - radius);
                maxX = MaxFloat(maxX, position->x + radius);
                minY = MinFloat(minY, position->y - radius);
                maxY = MaxFloat(maxY, position->y + radius);
                minZ = MinFloat(minZ, position->z - radius);
                maxZ = MaxFloat(maxZ, position->z + radius);
                int capacity = pkStripData->pStripList[strip].usMaxPointCount;
                int next = (point + 1) % capacity;
                if (next < 0)
                    next += capacity;
                point = static_cast<unsigned short>(next);
            }
        }
    }
    if (minX != FLT_MAX)
    {
        NiPoint3 center(minX, minY, minZ);
        center += NiPoint3(maxX, maxY, maxZ);
        center *= 0.5f;
        m_pkSkipBounds[m_usUpdateCount].SetCenter(center);
        NiPoint3 extent(maxX - minX, maxY - minY, maxZ - minZ);
        m_pkSkipBounds[m_usUpdateCount].SetRadius(
            sqrtf(extent.x * extent.x + extent.y * extent.y + extent.z * extent.z) * 0.5f);
        for (unsigned int clearIndex = step; clearIndex < static_cast<unsigned int>(m_sUpdateSkip); ++clearIndex)
        {
            m_pkSkipBounds[clearIndex].SetCenter(NiPoint3_ZERO);
            m_pkSkipBounds[clearIndex].SetRadius(0.0f);
        }
        NiBound kTotal;
        kTotal.SetCenter(m_pkSkipBounds[m_usUpdateCount].m_kCenter);
        kTotal.SetRadius(m_pkSkipBounds[m_usUpdateCount].m_fRadius);
        for (unsigned int mergeIndex = 1; mergeIndex < step; ++mergeIndex)
            if (m_pkSkipBounds[mergeIndex].m_fRadius != 0.0f)
                kTotal.Merge(&m_pkSkipBounds[mergeIndex]);
        pkStripData->m_kBound.SetCenter(kTotal.m_kCenter);
        pkStripData->m_kBound.SetRadius(kTotal.m_fRadius);
        if (pkStripData->m_kBound.m_fRadius == 0.0f)
            pkStripData->m_kBound.m_fRadius = 1.0f;
    }
    else
    {
        pkStripData->m_kBound.SetCenter(NiPoint3_ZERO);
        pkStripData->m_kBound.SetRadius(0.0f);
    }
    ++m_usUpdateCount;
    if (m_usUpdateCount >= step)
        m_usUpdateCount = 0;
}
}   // namespace ns_NiPSysBoundUpdateModifier_UpdateStripBounds

// @f4 0x142af3010  gamebryo/corelibs/nimain/NiQuaternion.inl:220
namespace ns_init_ISQRT_ADDITIVE_CONSTANT_NiPSysBoundUpdateModifier {
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiPSysBoundUpdateModifier;

void init_ISQRT_ADDITIVE_CONSTANT_NiPSysBoundUpdateModifier()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiPSysBoundUpdateModifier = result;
}
}   // namespace ns_init_ISQRT_ADDITIVE_CONSTANT_NiPSysBoundUpdateModifier

// @f4 0x142af3030  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern const float real_3f758559;
extern const float real_bf000000;
extern const float real_3f800a31;
extern float       ISQRT_FACTOR_NiPSysBoundUpdateModifier;

// Static initialiser: scale / (base * sqrt(base)) * factor.
void init_ISQRT_FACTOR_NiPSysBoundUpdateModifier()
{
    ISQRT_FACTOR_NiPSysBoundUpdateModifier = real_bf000000 / (sqrtf(real_3f758559) * real_3f758559) * real_3f800a31;
}
