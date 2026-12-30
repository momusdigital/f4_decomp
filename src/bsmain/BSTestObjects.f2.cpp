// Functions of bsmain/BSTestObjects in the original source (src: PDB 1.10.155).
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiBound.h"
#include "NiPoint3.h"
#include "NiPoint2.h"
#include "NiRefObject.h"
#include "NiTransform.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <math.h>
#include <string.h>
#include "NiPointer.h"
#include "NiAVObject.h"

// @f4 0x141cdef00  bsmain/BSTestObjects.cpp:252
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSTestObjects_CreateBox_float_2 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS


class NiColorA {
public:
    NiColorA() : r(0.0f), g(0.0f), b(0.0f), a(0.0f) {}

    float r;
    float g;
    float b;
    float a;
};


class BSTriShape;

class NiProperty : public NiRefObject {
public:
    virtual void GetRTTI() {}
    virtual void VFunc03() {}
    virtual void VFunc04() {}
    virtual void IsSwitchNode() {}
    virtual void IsFadeNode() {}
    virtual void IsMultiBoundNode() {}
    virtual void IsGeometry() {}
    virtual void IsTriStrips() {}
    virtual void IsTriShape() {}
    virtual void IsDynamicTriShape() {}
    virtual void IsSegmentedTriShape() {}
    virtual void IsSubIndexTriShape() {}
    virtual void IsNiGeometry() {}
    virtual void IsNiTriBasedGeom() {}
    virtual void IsNiTriShape() {}
    virtual void IsParticlesGeom() {}
    virtual void IsParticleSystem() {}
    virtual void IsLinesGeom() {}
    virtual void IsLight() {}
    virtual void IsBhkNiCollisionObject() {}
    virtual void IsBhkBlendCollisionObject() {}
    virtual void IsBhkRigidBody() {}
    virtual void IsBhkLimitedHingeConstraint() {}
    virtual void IsbhkNPCollisionObject() {}
    virtual void CreateClone() {}
    virtual void LoadBinary() {}
    virtual void LinkObject() {}
    virtual void RegisterStreamables() {}
    virtual void SaveBinary() {}
    virtual void IsEqual() {}
    virtual void ProcessClone() {}
    virtual void PostLinkObject() {}
    virtual void StreamCanSkip() {}
    virtual void GetStreamableRTTI() {}
    virtual void GetBlockAllocationSize() {}
    virtual void GetGroup() {}
    virtual void SetGroup() {}
    virtual void IsNiControllerManager() {}
    virtual void Type() {}
    virtual void Update() {}
    virtual void SetupGeometry(BSTriShape* apGeometry);
};



class BSTriShape : public NiAVObject {
public:
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    NiPointer<NiProperty> m_spShaderProperty;
};

class BSShaderResourceManager {
public:
    virtual void VFunc00() {}
    virtual void VFunc01() {}
    virtual BSTriShape* CreateTriShape(uint32_t auiNumTriangles, uint32_t auiNumVertices,
                                       const NiPoint3* apVertices, const NiPoint2* apUVs,
                                       const NiColorA* apColors, uint16_t* apIndices);
    virtual void VFunc03() {}
    virtual void CreateTriShapeRendererData() {}
    virtual void CreateSubIndexTriShape() {}
    virtual void IncRefTriShape() {}
    virtual void DecRefTriShape() {}
    virtual void VFunc08() {}
    virtual void VFunc09() {}
    virtual void IncRefDynamicTriShape() {}
    virtual void DecRefDynamicTriShape() {}
    virtual void ConvertBSTriShapeToBSDynamicTriShape() {}
    virtual void ApplyMaterials() {}
    virtual void SetTriShapeStreamDynamicFlags() {}
    virtual void CreateParticleShape() {}
    virtual void IncRefParticleShape() {}
    virtual void DecRefParticleShape() {}
    virtual void CreateLineShape() {}
    virtual void VFunc19() {}
    virtual void VFunc20() {}
    virtual void VFunc21() {}
    virtual void IncRefLines() {}
    virtual void DecRefLines() {}
    virtual void IncRefDynamicLines() {}
    virtual void DecRefDynamicLines() {}
    virtual void LoadTexture() {}
    virtual void CreateStreamingTexture() {}
    virtual void ReadStreamingTextureData() {}
    virtual void CreateStreamingTextureArraySlice() {}
    virtual void ReadStreamingTextureDataToArraySlice() {}
    virtual void FinishStreamingTexture() {}
    virtual void IncRefTexture() {}
    virtual void DecRefTexture() {}
    virtual void GetTextureWidthHeight() {}
    virtual void GetTextureFormat() {}
    virtual void UpdateTextureToDesiredMipLevel() {}
    virtual void LoadUpgradeTextureData() {}
    virtual void UpdateStreamingTextureToDesiredMipLevel() {}
    virtual void FinishStreamingTextureUpgade() {}
    virtual void CreateVertexBuffer() {}
    virtual void DecRefVertexBuffer() {}
    virtual NiProperty* CreateEffectShaderProperty(bool abFlag1, bool abFlag2);
};

extern BSShaderResourceManager* IRendererResourceManager_pInstance;
extern const uint16_t Box_BSTestObjects_BSTestObjects_CreateBox[36];

class BSTestObjects {
public:
    static NiAVObject* CreateBox(const NiPoint3& arLeftCorner, const NiPoint3& arRightCorner,
                                 float afForwardDepth, float afBackwardDepth,
                                 float afUpwardHeight, float afDownwardHeight,
                                 const NiColorA* apLeftColor, const NiColorA* apRightColor);
};

// src: PC_PDB_2019 0x141cdef00
NiAVObject* BSTestObjects::CreateBox(const NiPoint3& arLeftCorner, const NiPoint3& arRightCorner,
                                     float afForwardDepth, float afBackwardDepth,
                                     float afUpwardHeight, float afDownwardHeight,
                                     const NiColorA* apLeftColor, const NiColorA* apRightColor)
{
    NiPoint3 kForward = (arLeftCorner - arRightCorner).Cross(NiPoint3(0.0f, 0.0f, 1.0f));
    kForward.z = 0.0f;
    // Q14: addition order for length computation in unitization
    float fLength = sqrtf(kForward.y * kForward.y + kForward.x * kForward.x);
    if (fLength > 1e-06f) {
        float fRecip = 1.0f / fLength;
        kForward *= fRecip;
    } else {
        kForward = NiPoint3(0.0f, 0.0f, 0.0f);
    }

    NiPoint3 kForwardOffset = kForward * afForwardDepth;
    NiPoint3 kBackwardOffset = -afBackwardDepth * kForward;
    NiPoint3 kUpOffset(0.0f, 0.0f, afUpwardHeight);
    NiPoint3 kDownOffset(0.0f, 0.0f, -afDownwardHeight);

    NiPoint3 vertices[8];
    vertices[0] = arRightCorner + kBackwardOffset + kUpOffset;
    vertices[1] = arRightCorner + kForwardOffset + kUpOffset;
    vertices[2] = arRightCorner + kBackwardOffset + kDownOffset;
    vertices[3] = arRightCorner + kForwardOffset + kDownOffset;
    vertices[4] = arLeftCorner + kBackwardOffset + kUpOffset;
    vertices[5] = arLeftCorner + kForwardOffset + kUpOffset;
    vertices[6] = arLeftCorner + kBackwardOffset + kDownOffset;
    vertices[7] = arLeftCorner + kForwardOffset + kDownOffset;

    NiColorA colors[8];
    if (apLeftColor || apRightColor) {
        if (!apLeftColor || !apRightColor) {
            if (!apLeftColor)
                apLeftColor = apRightColor;
            else
                apRightColor = apLeftColor;
        }

        colors[0] = *apRightColor;
        colors[1] = *apRightColor;
        colors[2] = *apRightColor;
        colors[3] = *apRightColor;
        colors[4] = *apLeftColor;
        colors[5] = *apLeftColor;
        colors[6] = *apLeftColor;
        colors[7] = *apLeftColor;
    }

    uint16_t* pusIndices = static_cast<uint16_t*>(MemoryManager::Instance().Allocate(sizeof(Box_BSTestObjects_BSTestObjects_CreateBox), 0, false));
    memcpy(pusIndices, Box_BSTestObjects_BSTestObjects_CreateBox, sizeof(Box_BSTestObjects_BSTestObjects_CreateBox));

    BSTriShape* pkShape = IRendererResourceManager_pInstance->CreateTriShape(
        12, 8, vertices, 0, (apLeftColor || apRightColor) ? colors : 0, pusIndices);
    NiProperty* pkProp = IRendererResourceManager_pInstance->CreateEffectShaderProperty(false, false);
    if (pkProp)
        pkProp->SetupGeometry(pkShape);
    pkShape->m_spShaderProperty = pkProp;
    return pkShape;
}
}   // namespace ns_BSTestObjects_CreateBox_float_2
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x141cdf350  bsmain/BSTestObjects.cpp:332
namespace ns_BSTestObjects_CreateTexturedBox {
struct NiPoint3 {
  float x, y, z;

  NiPoint3() {}
  NiPoint3(float px, float py, float pz) : x(px), y(py), z(pz) {}
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 operator+(const NiPoint3 &p) const {
    return NiPoint3(x + p.x, y + p.y, z + p.z);
  }
  NiPoint3 operator-(const NiPoint3 &p) const {
    return NiPoint3(x - p.x, y - p.y, z - p.z);
  }
  NiPoint3 operator*(float f) const { return NiPoint3(x * f, y * f, z * f); }
  NiPoint3 cross(const NiPoint3 &p) const {
    return NiPoint3(y * p.z - z * p.y, z * p.x - x * p.z, x * p.y - y * p.x);
  }
  void normalize() {
    float length = sqrtf(x * x + y * y + z * z);
    if (length > 1.0e-6f)
      *this = *this * (1.0f / length);
    else
      *this = NiPoint3(0, 0, 0);
  }
};

struct NiPoint2 {
  float u, v;
  NiPoint2() {}
  NiPoint2(float x, float y) : u(x), v(y) {}
};

struct NiColorA {
  float r, g, b, a;
  NiColorA() : r(0), g(0), b(0), a(0) {}
};

extern const unsigned short Box_BSTestObjects_BSTestObjects_CreateTexturedBox[36];

struct BSTriShape;
struct NiProperty;
struct NiPropertyMethods {
  void *destructor;
  void (*deleteThis)(NiProperty *);
  void *inherited[40];
  void (*attach)(NiProperty *, BSTriShape *);
};
struct NiProperty {
  const NiPropertyMethods *methods;
  long refCount;
};
struct BSEffectShaderProperty : NiProperty {};

struct NiPropertyPtr {
  NiProperty *value;

  NiPropertyPtr &operator=(NiProperty *next) {
    NiProperty *old = value;
    if (old != next) {
      if (next)
        _InterlockedIncrement(&next->refCount);
      value = next;
      if (old && _InterlockedDecrement(&old->refCount) == 0)
        old->methods->deleteThis(old);
    }
    return *this;
  }
};
struct BSTriShape {
  char geometryData[0x130];
  NiPropertyPtr properties[2];
};

struct BSShaderResourceManager;
struct BSShaderResourceManagerMethods {
  void *destructor;
  void *createMesh;
  BSTriShape *(*createShape)(BSShaderResourceManager *, unsigned, unsigned,
                             const NiPoint3 *, const NiPoint2 *,
                             const NiColorA *, unsigned short *);
  void *inherited[39];
  BSEffectShaderProperty *(*createEffectProperty)(BSShaderResourceManager *,
                                                  bool, bool);
};
struct BSShaderResourceManager {
  const BSShaderResourceManagerMethods *methods;
};
extern BSShaderResourceManager *IRendererResourceManager_pInstance;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager *, int *);
extern void *MemoryManager_Allocate(MemoryManager *, size_t, size_t, bool);

BSTriShape *BSTestObjects_CreateTexturedBox(const NiPoint3 &arLeftCorner, const NiPoint3 &arRightCorner,
                          float afForwardDepth, float afBackwardDepth, float afUpwardHeight, float afDownwardHeight,
                          const NiColorA *apLeftColor,
                          const NiColorA *apRightColor) {
  const NiPoint3 up(0, 0, 1);
  NiPoint3 side = (arLeftCorner - arRightCorner).cross(up);
  side.z = 0;
  side.normalize();
  NiPoint3 leftOffset = side * afForwardDepth;
  NiPoint3 rightOffset = side * -afBackwardDepth;
  const float lowerHeight = -afDownwardHeight;
  NiPoint3 vertices[8];
  const NiPoint3 upperStartRightBase = arRightCorner + rightOffset;
  vertices[0] = NiPoint3(upperStartRightBase.x, upperStartRightBase.y,
                         upperStartRightBase.z + afUpwardHeight);
  const NiPoint3 upperStartLeftBase = arRightCorner + leftOffset;
  vertices[1] = NiPoint3(upperStartLeftBase.x, upperStartLeftBase.y,
                         upperStartLeftBase.z + afUpwardHeight);
  const NiPoint3 lowerStartRightBase = arRightCorner + rightOffset;
  vertices[2] = NiPoint3(lowerStartRightBase.x, lowerStartRightBase.y,
                         lowerStartRightBase.z + lowerHeight);
  const NiPoint3 lowerStartLeftBase = arRightCorner + leftOffset;
  vertices[3] = NiPoint3(lowerStartLeftBase.x, lowerStartLeftBase.y,
                         lowerStartLeftBase.z + lowerHeight);
  const NiPoint3 upperEndRightBase = arLeftCorner + rightOffset;
  vertices[4] = NiPoint3(upperEndRightBase.x, upperEndRightBase.y,
                         upperEndRightBase.z + afUpwardHeight);
  const NiPoint3 upperEndLeftBase = arLeftCorner + leftOffset;
  vertices[5] = NiPoint3(upperEndLeftBase.x, upperEndLeftBase.y,
                         upperEndLeftBase.z + afUpwardHeight);
  const NiPoint3 lowerEndRightBase = arLeftCorner + rightOffset;
  vertices[6] = NiPoint3(lowerEndRightBase.x, lowerEndRightBase.y,
                         lowerEndRightBase.z + lowerHeight);
  const NiPoint3 lowerEndLeftBase = arLeftCorner + leftOffset;
  vertices[7] = NiPoint3(lowerEndLeftBase.x, lowerEndLeftBase.y,
                         lowerEndLeftBase.z + lowerHeight);
  NiPoint2 texcoords[8];
  texcoords[0] = NiPoint2(0, 0);
  texcoords[1] = NiPoint2(0, 1);
  texcoords[2] = NiPoint2(1, 1);
  texcoords[3] = NiPoint2(1, 0);
  texcoords[4] = NiPoint2(1, 0);
  texcoords[5] = NiPoint2(1, 1);
  texcoords[6] = NiPoint2(0, 1);
  texcoords[7] = NiPoint2(0, 0);
  NiColorA colors[8];
  if (apLeftColor || apRightColor) {
    if (apLeftColor && !apRightColor)
      apRightColor = apLeftColor;
    else if (!apLeftColor && apRightColor)
      apLeftColor = apRightColor;
    for (int i = 0; i < 4; ++i)
      colors[i] = *apRightColor;
    for (int i = 4; i < 8; ++i)
      colors[i] = *apLeftColor;
  }

  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  unsigned short *indices = static_cast<unsigned short *>(
      MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(Box_BSTestObjects_BSTestObjects_CreateTexturedBox), 0, false));
  memcpy(indices, Box_BSTestObjects_BSTestObjects_CreateTexturedBox, sizeof(Box_BSTestObjects_BSTestObjects_CreateTexturedBox));
  BSTriShape *mesh = IRendererResourceManager_pInstance->methods->createShape(
      IRendererResourceManager_pInstance, 12, 8, vertices, texcoords, apLeftColor || apRightColor ? colors : 0,
      indices);
  BSEffectShaderProperty *property =
      IRendererResourceManager_pInstance->methods->createEffectProperty(IRendererResourceManager_pInstance, false, false);
  if (property)
    property->methods->attach(property, mesh);
  mesh->properties[1] = property;
  return mesh;
}
}   // namespace ns_BSTestObjects_CreateTexturedBox
