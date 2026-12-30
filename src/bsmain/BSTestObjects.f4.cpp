// Functions of bsmain/BSTestObjects in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "shared/XMMATRIX.h"
#include "MemoryManager.h"
#include "shared/NiColorA.h"

// @f4 0x141cdf900  bsmain/BSTestObjects.cpp:896
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool);
extern void DirectX_XMScalarSinCos(float *pSin, float *pCos, float Value);
extern const __m128 DirectX_g_XMIdentityR0; // g_XMIdentityR0
extern const __m128 DirectX_g_XMNegateY; // g_XMNegateY

class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
  NiPoint3 &operator=(const NiPoint3 &o) { x = o.x; y = o.y; z = o.z; return *this; }
};
class NiPoint4 {
public:
  NiPoint4 &operator=(const NiPoint4 &o) {
    float d = o.v.w;
    float c = o.v.z;
    float b = o.v.y;
    float a = o.v.x;
    v.x = a;
    v.y = b;
    v.z = c;
    v.w = d;
    return *this;
  }
  struct NiPoint4Struct {
    float x, y, z, w;
  };
  union {
    NiPoint4Struct v;
    float pt[4];
  };
};
class __declspec(align(16)) NiMatrix3 {
public:
  NiPoint4 entry[3];
};
class NiTransform {
public:
  NiMatrix3 m_Rotate;
  NiPoint3 m_Translate;
  float m_fScale;
};

static inline XMMATRIX XMMatrixRotationX(float Angle) {
  float fSinAngle, fCosAngle;
  DirectX_XMScalarSinCos(&fSinAngle, &fCosAngle, Angle);
  __m128 vSin = _mm_set_ss(fSinAngle);
  __m128 vCos = _mm_set_ss(fCosAngle);
  vCos = _mm_shuffle_ps(vCos, vSin, _MM_SHUFFLE(3, 0, 0, 3));
  XMMATRIX M;
  M.r[0] = DirectX_g_XMIdentityR0;
  M.r[1] = vCos;
  vCos = _mm_shuffle_ps(vCos, vCos, _MM_SHUFFLE(3, 1, 2, 0));
  vCos = _mm_mul_ps(vCos, DirectX_g_XMNegateY);
  M.r[2] = vCos;
  M.r[3] = DirectX_g_XMIdentityR0;
  return M;
}

class NiAVObject {
public:
  virtual ~NiAVObject();
  virtual void DeleteThis();
  virtual void GetRTTI();
  virtual void vf03();
  virtual void vf04();
  virtual void IsSwitchNode();
  virtual void IsFadeNode();
  virtual void IsMultiBoundNode();
  virtual void IsGeometry();
  virtual void IsTriStrips();
  virtual void IsTriShape();
  virtual void IsDynamicTriShape();
  virtual void IsSegmentedTriShape();
  virtual void IsSubIndexTriShape();
  virtual void IsNiGeometry();
  virtual void IsNiTriBasedGeom();
  virtual void IsNiTriShape();
  virtual void IsParticlesGeom();
  virtual void IsParticleSystem();
  virtual void IsLinesGeom();
  virtual void IsLight();
  virtual void IsBhkNiCollisionObject();
  virtual void IsBhkBlendCollisionObject();
  virtual void IsBhkRigidBody();
  virtual void IsBhkLimitedHingeConstraint();
  virtual void IsbhkNPCollisionObject();
  virtual void CreateClone();
  virtual void LoadBinary();
  virtual void LinkObject();
  virtual void RegisterStreamables();
  virtual void SaveBinary();
  virtual void IsEqual();
  virtual void ProcessClone();
  virtual void PostLinkObject();
  virtual void StreamCanSkip();
  virtual void GetStreamableRTTI();
  virtual void GetBlockAllocationSize();
  virtual void GetGroup();
  virtual void SetGroup();
  virtual void IsNiControllerManager();
  virtual void UpdateControllers();
  virtual void PerformOp();
  virtual void AttachProperty();
  virtual void SetMaterialNeedsUpdate();
  virtual void SetDefaultMaterialNeedsUpdateFlag();
  virtual void SetAppCulled();
  virtual void GetObjectByName();
  virtual void SetSelectiveUpdateFlags();
  virtual void UpdateDownwardPass();
  virtual void UpdateSelectedDownwardPass();
  virtual void UpdateRigidDownwardPass();
  virtual void UpdateWorldBound();
  virtual void UpdateWorldData();
  virtual void UpdateTransformAndBounds();
  virtual void UpdateTransforms();
  virtual void PreAttachUpdate();
  virtual void PostAttachUpdate();
  virtual void OnVisible();
  virtual void AttachChild(NiAVObject *apChild, bool abFirstAvail);
  long refCount;
  unsigned char objectState[0x30 - 0xc];
  NiTransform m_kLocal;
  static void *operator new(size_t size) {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer), size, 16, true);
  }
};
class NiNode : public NiAVObject {
public:
  unsigned char nodeState[0x140 - 0x70];
  NiNode(unsigned);
};

class BSTestObjects {
public:
  static NiAVObject *CreateCappedCylinder(float afBaseRadius, float afTopRadius, float afHeight,
                                          unsigned short aiSlices, unsigned short aiStacks,
                                          const NiColorA *apColor);
};

// src: PC_PDB_2019 0x141cdf900
NiAVObject *BSTestObjects::CreateCappedCylinder(float afBaseRadius, float afTopRadius, float afHeight,
                                                unsigned short aiSlices, unsigned short aiStacks,
                                                const NiColorA *apColor) {
  NiNode *pNode = new NiNode(0);
  NiAVObject *pCylinder = 0;
  NiAVObject *pBaseCap = 0;
  NiAVObject *pTopCap = 0;
  XMMATRIX M = XMMatrixRotationX(-3.1415927f);
  pBaseCap->m_kLocal.m_Rotate = reinterpret_cast<const NiMatrix3 &>(M);
  pTopCap->m_kLocal.m_Translate = NiPoint3(0.0f, 0.0f, afHeight);
  pNode->AttachChild(pCylinder, true);
  pNode->AttachChild(pBaseCap, true);
  pNode->AttachChild(pTopCap, true);
  return pNode;
}
