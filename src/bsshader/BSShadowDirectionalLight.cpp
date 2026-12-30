// Functions of bsshader/BSShadowDirectionalLight in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <intrin.h>
#include "BSTArray.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "Setting.h"
#include "types/NiCamera.h"
#include "types/BSPortalGraphEntry.h"
#include "types/NiCullingProcess.h"
#include "types/BSCullingProcess.h"

// @f4 0x1428ca600  bsshader/BSShadowDirectionalLight.cpp:115
namespace ns_BSShadowDirectionalLight_dtor {
// src: PC_PDB_2019 0x1428ca600 (BSShadowDirectionalLight::~BSShadowDirectionalLight, BSShader/BSShadowDirectionalLight.cpp)
// Detaches and deletes the full-frustum culling process, drops the full-frustum camera, deletes the culling process of
// every shadow map, then the BSShadowLight part is destroyed.




// src: PC_PDB_2019 (BSCullingProcess, reduced: the destructor is virtual slot 24)
class BSCullingProcess
{
public:
    virtual void GetRTTI();
    virtual void Unk01();
    virtual void Unk02();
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
    virtual ~BSCullingProcess();
};

class BSGeometryListCullingProcess : public BSCullingProcess
{
public:
    char unk08[0x150 - 0x08];
    BSPortalGraphEntry* pGeometryList;   // 150
};

// src: PC_PDB_2019 (BSShadowLight shadow map entry, reduced)
struct ShadowMapData
{
    char unk00[0xe0];
    BSCullingProcess* pCullingProcess;   // e0
    char unke8[0xf0 - 0xe8];
};

// src: PC_PDB_2019 (BSShadowLight, reduced)
class BSShadowLight
{
public:
    virtual ~BSShadowLight();

    char unk08[0x190 - 0x08];
    unsigned int uiShadowMapCount;   // 190
    ShadowMapData* pShadowMaps;      // 198
    char unk1a0[0x200 - 0x1a0];
};

class BSShadowDirectionalLight : public BSShadowLight
{
public:
    virtual ~BSShadowDirectionalLight() throw();

    char unk200[0x2c0 - 0x200];
    NiPointer<NiCamera> spFullFrustumCamera;                  // 2c0
    BSGeometryListCullingProcess* pFullFrustumCullProc;       // 2c8
    bool bClipSpacePlanesReady;                               // 2d0
};

BSShadowDirectionalLight::~BSShadowDirectionalLight() throw()
{
    pFullFrustumCullProc->pGeometryList = 0;
    delete pFullFrustumCullProc;
    spFullFrustumCamera = 0;
    for (unsigned int i = 0; i < uiShadowMapCount; ++i)
    {
        delete pShadowMaps[i].pCullingProcess;
        pShadowMaps[i].pCullingProcess = 0;
    }
}
}   // namespace ns_BSShadowDirectionalLight_dtor

// @f4 0x1428ca700  bsshader/BSShadowDirectionalLight.cpp:954
namespace ns_BSShadowDirectionalLight_Accumulate {
class BSShadowDirectionalLight;

void BSShadowDirectionalLight_Accumulate(BSShadowDirectionalLight*)
{
}
}   // namespace ns_BSShadowDirectionalLight_Accumulate

// @f4 0x1428ca710  bsshader/BSShadowDirectionalLight.cpp:973
// src: reasoned layout: one 0xF0-byte shadow cascade of the light
struct ShadowCascade {
    uint8_t unk00[0xf0];
};

// src: RTTI (.?AVBSShadowDirectionalLight@@, a BSShadowLight); fields from this function
struct BSShadowDirectionalLightView {
    void* vtable;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    void* unk178;
    void* unk180;
    void* unk188;
    uint32_t cascadeCount;     // 190
    uint32_t unk194;
    ShadowCascade* cascades;   // 198
};

bool CullingJob_QBatchEnabled();  // whether the shared shadow state needs a reset
void CullingJob_WaitBatch();  // resets it
void BSShadowLight_RenderShadowMap(BSShadowDirectionalLightView* light, ShadowCascade* cascade);  // renders one cascade

// src: RTTI (slot 10 of BSShadowDirectionalLight's vtable); the function's name is not known. Resets the shared shadow
// state when needed, then handles every cascade whose bit is set in the mask.
void BSShadowDirectionalLight_Render(BSShadowDirectionalLightView* light, uint32_t mask)
{
    if (CullingJob_QBatchEnabled()) {
        CullingJob_WaitBatch();
    }
    for (uint32_t i = 0; i < light->cascadeCount; ++i) {
        if (mask & (1 << i)) {
            BSShadowLight_RenderShadowMap(light, &light->cascades[i]);
        }
    }
}

// @f4 0x1428ca780  bsshader/BSShadowDirectionalLight.cpp:1009
int BSShadowDirectionalLight_GetPassExtraParam(int handle, int value)
{
    (void)handle;
    return value;
}

// @f4 0x1428ca790  bsshader/BSShadowDirectionalLight.cpp:1018
struct Entry {
    char pad00[0xc8];
    float value;  // C8
    char padcc[0x24];
};
struct Object {
    char pad00[0x190];
    uint32_t count;            // 190
    char pad194[4];
    Entry* entries;  // 198
};

// Resets the value of every entry to 0.01.
void BSShadowDirectionalLight_ResetShadowMapScale(Object* object)
{
    for (uint32_t i = 0; i < object->count; ++i) {
        object->entries[i].value = 0.01f;
    }
}

// @f4 0x1428cd090  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSShadowDirectionalLight_lambda_4c3908ae_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_Streamer_RescheduleEntry_NiTexture(void* apList, void* apObject, unsigned int auiValue);

bool BSShadowDirectionalLight_lambda_4c3908ae_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiTexture(BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BSShadowDirectionalLight_lambda_4c3908ae_operator_call

// @f4 0x1428cd120  bsmain/BSQueuedResourceCollection.h:251
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool BSShadowDirectionalLight_lambda_1a5743d2_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, handle);
    return true;
}

// @f4 0x1428cd140  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSShadowDirectionalLight_lambda_1a5743d2_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool BSShadowDirectionalLight_lambda_1a5743d2_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
	return true;
}
}   // namespace ns_BSShadowDirectionalLight_lambda_1a5743d2_helper_func_cdecl

// @f4 0x1428cd190  bsshader/BSShadowDirectionalLight.h:32
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSShadowDirectionalLight_operator_delete(void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, true);
}

// @f4 0x1428cd1d0
namespace ns_BSShadowDirectionalLight_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);
void BSShadowDirectionalLight_dtor(void*, int);

void* BSShadowDirectionalLight_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSShadowDirectionalLight_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 1);
    }
    return apArg1;
}
}   // namespace ns_BSShadowDirectionalLight_scalar_deleting_dtor

// @f4 0x1428cd230  bsshader/BSShadowDirectionalLight.h:49
class BSShadowDirectionalLight;

bool BSShadowDirectionalLight_GetIsDirectionalLight(const BSShadowDirectionalLight*)
{
    return true;
}

// @f4 0x1428cd240  bsshader/BSShadowDirectionalLight.h:53
namespace ns_BSShadowDirectionalLight_GetNeedsClipPlanes {
class BSShadowDirectionalLight;

bool BSShadowDirectionalLight_GetNeedsClipPlanes(const BSShadowDirectionalLight*)
{
    return true;
}
}   // namespace ns_BSShadowDirectionalLight_GetNeedsClipPlanes

// @f4 0x1428cd250  bsshader/BSShaderAccumulator.h:244
struct BSShaderAccumulator {
    char m_pad_0x0[0x580];
    int uiDepthPassIndex;
    void SetDepthPassIndex(unsigned int v);
};

void BSShaderAccumulator::SetDepthPassIndex(unsigned int v) { uiDepthPassIndex = v; }

// @f4 0x1428cd260  gamebryo/corelibs/nimain/NiCullingProcess.h:113

void NiCullingProcess::SetIgnorePreprocess(bool v) { bIgnorePreprocess = v; }

// @f4 0x1428cd270  bsmain/BSCullingProcess.h:450

void BSCullingProcess::SetRecurseToGeometry(bool v) { bRecurseToGeometry = v; }

// @f4 0x1428cd280  WindowsKits/8.0/include/um/directxmathmatrix.inl:1796
struct XMVECTORF32 {
  union {
    float f[4];
    __m128 v;
  };
  operator __m128() const { return v; }
};
struct XMVECTORI32 {
  union {
    int i[4];
    __m128 v;
  };
  operator __m128() const { return v; }
};
namespace DirectX {
extern const XMVECTORF32 DirectX_g_XMIdentityR0, DirectX_g_XMIdentityR1, DirectX_g_XMIdentityR2,
    DirectX_g_XMIdentityR3, DirectX_XMMatrixRotationQuaternion_Constant1110;
extern const XMVECTORI32 DirectX_g_XMMask3, DirectX_g_XMSelect1110, DirectX_g_XMMaskX,
    DirectX_g_XMMaskY, DirectX_g_XMMaskZ;

typedef __m128 XMVECTOR;
typedef const XMVECTOR &FXMVECTOR;

struct XMMATRIX {
  XMVECTOR r[4];
  XMMATRIX() {}
  XMMATRIX(FXMVECTOR r0, FXMVECTOR r1, FXMVECTOR r2, FXMVECTOR r3) {
    r[0] = r0;
    r[1] = r1;
    r[2] = r2;
    r[3] = r3;
  }
  XMMATRIX &operator=(const XMMATRIX &M) {
    r[0] = M.r[0];
    r[1] = M.r[1];
    r[2] = M.r[2];
    r[3] = M.r[3];
    return *this;
  }
};

inline XMVECTOR XMVectorAdd(FXMVECTOR a, FXMVECTOR b) {
  return _mm_add_ps(a, b);
}
inline XMVECTOR XMVectorSubtract(FXMVECTOR a, FXMVECTOR b) {
  return _mm_sub_ps(a, b);
}
inline XMVECTOR XMVectorSelect(FXMVECTOR v1, FXMVECTOR v2, FXMVECTOR control) {
  XMVECTOR t1 = _mm_andnot_ps(control, v1);
  XMVECTOR t2 = _mm_and_ps(v2, control);
  return _mm_or_ps(t1, t2);
}
inline XMVECTOR XMVectorNegate(FXMVECTOR v) {
  XMVECTOR zero;
  zero = _mm_setzero_ps();
  return _mm_sub_ps(zero, v);
}
inline XMMATRIX XMMatrixTranslationFromVector(FXMVECTOR offset) {
  XMMATRIX m;
  m.r[0] = DirectX_g_XMIdentityR0.v;
  m.r[1] = DirectX_g_XMIdentityR1.v;
  m.r[2] = DirectX_g_XMIdentityR2.v;
  m.r[3] = XMVectorSelect(DirectX_g_XMIdentityR3.v, offset, DirectX_g_XMSelect1110.v);
  return m;
}
inline XMMATRIX XMMatrixScalingFromVector(FXMVECTOR scale) {
  XMMATRIX m;
  m.r[0] = _mm_and_ps(scale, DirectX_g_XMMaskX);
  m.r[1] = _mm_and_ps(scale, DirectX_g_XMMaskY);
  m.r[2] = _mm_and_ps(scale, DirectX_g_XMMaskZ);
  m.r[3] = DirectX_g_XMIdentityR3.v;
  return m;
}
inline XMMATRIX XMMatrixRotationQuaternion(FXMVECTOR quaternion) {
  XMVECTOR q0 = _mm_add_ps(quaternion, quaternion);
  XMVECTOR q1 = _mm_mul_ps(quaternion, q0);

  XMVECTOR v0 = _mm_shuffle_ps(q1, q1, _MM_SHUFFLE(3, 0, 0, 1));
  v0 = _mm_and_ps(v0, DirectX_g_XMMask3);
  XMVECTOR v1 = _mm_shuffle_ps(q1, q1, _MM_SHUFFLE(3, 1, 2, 2));
  v1 = _mm_and_ps(v1, DirectX_g_XMMask3);
  XMVECTOR r0 = _mm_sub_ps(DirectX_XMMatrixRotationQuaternion_Constant1110, v0);
  r0 = _mm_sub_ps(r0, v1);

  v0 = _mm_shuffle_ps(quaternion, quaternion, _MM_SHUFFLE(3, 1, 0, 0));
  v1 = _mm_shuffle_ps(q0, q0, _MM_SHUFFLE(3, 2, 1, 2));
  v0 = _mm_mul_ps(v0, v1);

  v1 = _mm_shuffle_ps(quaternion, quaternion, _MM_SHUFFLE(3, 3, 3, 3));
  XMVECTOR v2 = _mm_shuffle_ps(q0, q0, _MM_SHUFFLE(3, 0, 2, 1));
  v1 = _mm_mul_ps(v1, v2);

  XMVECTOR r1 = _mm_add_ps(v0, v1);
  XMVECTOR r2 = _mm_sub_ps(v0, v1);

  v0 = _mm_shuffle_ps(r1, r2, _MM_SHUFFLE(1, 0, 2, 1));
  v0 = _mm_shuffle_ps(v0, v0, _MM_SHUFFLE(1, 3, 2, 0));
  v1 = _mm_shuffle_ps(r1, r2, _MM_SHUFFLE(2, 2, 0, 0));
  v1 = _mm_shuffle_ps(v1, v1, _MM_SHUFFLE(2, 0, 2, 0));

  q1 = _mm_shuffle_ps(r0, v0, _MM_SHUFFLE(1, 0, 3, 0));
  q1 = _mm_shuffle_ps(q1, q1, _MM_SHUFFLE(1, 3, 2, 0));

  XMMATRIX m;
  m.r[0] = q1;

  q1 = _mm_shuffle_ps(r0, v0, _MM_SHUFFLE(3, 2, 3, 1));
  q1 = _mm_shuffle_ps(q1, q1, _MM_SHUFFLE(1, 3, 0, 2));
  m.r[1] = q1;

  q1 = _mm_shuffle_ps(v1, r0, _MM_SHUFFLE(3, 2, 1, 0));
  m.r[2] = q1;
  m.r[3] = DirectX_g_XMIdentityR3;
  return m;
}
inline XMMATRIX XMMatrixTranspose(const XMMATRIX &m) {
  XMVECTOR temp1 = _mm_shuffle_ps(m.r[0], m.r[1], _MM_SHUFFLE(1, 0, 1, 0));
  XMVECTOR temp3 = _mm_shuffle_ps(m.r[0], m.r[1], _MM_SHUFFLE(3, 2, 3, 2));
  XMVECTOR temp2 = _mm_shuffle_ps(m.r[2], m.r[3], _MM_SHUFFLE(1, 0, 1, 0));
  XMVECTOR temp4 = _mm_shuffle_ps(m.r[2], m.r[3], _MM_SHUFFLE(3, 2, 3, 2));
  XMMATRIX result;
  result.r[0] = _mm_shuffle_ps(temp1, temp2, _MM_SHUFFLE(2, 0, 2, 0));
  result.r[1] = _mm_shuffle_ps(temp1, temp2, _MM_SHUFFLE(3, 1, 3, 1));
  result.r[2] = _mm_shuffle_ps(temp3, temp4, _MM_SHUFFLE(2, 0, 2, 0));
  result.r[3] = _mm_shuffle_ps(temp3, temp4, _MM_SHUFFLE(3, 1, 3, 1));
  return result;
}
inline XMMATRIX XMMatrixMultiply(const XMMATRIX &M1, const XMMATRIX &M2) {
  XMMATRIX mResult;
  XMVECTOR vW = M1.r[0];
  XMVECTOR vX = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(0, 0, 0, 0));
  XMVECTOR vY = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(1, 1, 1, 1));
  XMVECTOR vZ = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(2, 2, 2, 2));
  vW = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(3, 3, 3, 3));
  vX = _mm_mul_ps(vX, M2.r[0]);
  vY = _mm_mul_ps(vY, M2.r[1]);
  vZ = _mm_mul_ps(vZ, M2.r[2]);
  vW = _mm_mul_ps(vW, M2.r[3]);
  vX = _mm_add_ps(vX, vZ);
  vY = _mm_add_ps(vY, vW);
  vX = _mm_add_ps(vX, vY);
  mResult.r[0] = vX;
  vW = M1.r[1];
  vX = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(0, 0, 0, 0));
  vY = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(1, 1, 1, 1));
  vZ = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(2, 2, 2, 2));
  vW = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(3, 3, 3, 3));
  vX = _mm_mul_ps(vX, M2.r[0]);
  vY = _mm_mul_ps(vY, M2.r[1]);
  vZ = _mm_mul_ps(vZ, M2.r[2]);
  vW = _mm_mul_ps(vW, M2.r[3]);
  vX = _mm_add_ps(vX, vZ);
  vY = _mm_add_ps(vY, vW);
  vX = _mm_add_ps(vX, vY);
  mResult.r[1] = vX;
  vW = M1.r[2];
  vX = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(0, 0, 0, 0));
  vY = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(1, 1, 1, 1));
  vZ = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(2, 2, 2, 2));
  vW = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(3, 3, 3, 3));
  vX = _mm_mul_ps(vX, M2.r[0]);
  vY = _mm_mul_ps(vY, M2.r[1]);
  vZ = _mm_mul_ps(vZ, M2.r[2]);
  vW = _mm_mul_ps(vW, M2.r[3]);
  vX = _mm_add_ps(vX, vZ);
  vY = _mm_add_ps(vY, vW);
  vX = _mm_add_ps(vX, vY);
  mResult.r[2] = vX;
  vW = M1.r[3];
  vX = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(0, 0, 0, 0));
  vY = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(1, 1, 1, 1));
  vZ = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(2, 2, 2, 2));
  vW = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(3, 3, 3, 3));
  vX = _mm_mul_ps(vX, M2.r[0]);
  vY = _mm_mul_ps(vY, M2.r[1]);
  vZ = _mm_mul_ps(vZ, M2.r[2]);
  vW = _mm_mul_ps(vW, M2.r[3]);
  vX = _mm_add_ps(vX, vZ);
  vY = _mm_add_ps(vY, vW);
  vX = _mm_add_ps(vX, vY);
  mResult.r[3] = vX;
  return mResult;
}

// src: PC_PDB_2019 0x1428cd280
XMMATRIX XMMatrixTransformation(FXMVECTOR ScalingOrigin,
                                FXMVECTOR ScalingOrientationQuaternion,
                                FXMVECTOR Scaling, FXMVECTOR RotationOrigin,
                                FXMVECTOR RotationQuaternion,
                                FXMVECTOR Translation) {
  XMVECTOR VScalingOrigin =
      XMVectorSelect(DirectX_g_XMSelect1110.v, ScalingOrigin, DirectX_g_XMSelect1110.v);
  XMVECTOR NegScalingOrigin = XMVectorNegate(ScalingOrigin);
  XMMATRIX MScalingOriginI = XMMatrixTranslationFromVector(NegScalingOrigin);
  XMMATRIX MScalingOrientation =
      XMMatrixRotationQuaternion(ScalingOrientationQuaternion);
  XMMATRIX MScalingOrientationT = XMMatrixTranspose(MScalingOrientation);
  XMMATRIX MScaling = XMMatrixScalingFromVector(Scaling);
  XMVECTOR VRotationOrigin =
      XMVectorSelect(DirectX_g_XMSelect1110.v, RotationOrigin, DirectX_g_XMSelect1110.v);
  XMMATRIX MRotation = XMMatrixRotationQuaternion(RotationQuaternion);
  XMVECTOR VTranslation =
      XMVectorSelect(DirectX_g_XMSelect1110.v, Translation, DirectX_g_XMSelect1110.v);

  XMMATRIX M;
  M = XMMatrixMultiply(MScalingOriginI, MScalingOrientationT);
  M = XMMatrixMultiply(M, MScaling);
  M = XMMatrixMultiply(M, MScalingOrientation);
  M.r[3] = XMVectorAdd(M.r[3], VScalingOrigin);
  M.r[3] = XMVectorSubtract(M.r[3], VRotationOrigin);
  M = XMMatrixMultiply(M, MRotation);
  M.r[3] = XMVectorAdd(M.r[3], VRotationOrigin);
  M.r[3] = XMVectorAdd(M.r[3], VTranslation);
  return M;
}

} // namespace DirectX

// @f4 0x142c0b930


extern INIPrefSettingCollection* SettingT_INIPrefSettingCollection_pCollection;
extern void* fShadowDistance;
extern unsigned char SettingT_INIPrefSettingCollection_vftable[];
void SettingT_INIPrefSettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fShadowDistance:Display" (the key of the setting at fShadowDistance)
void DestroyINIPrefSetting_fShadowDistance_Display()
{
	fShadowDistance = SettingT_INIPrefSettingCollection_vftable;
	SettingT_INIPrefSettingCollection_InitCollection();
	SettingT_INIPrefSettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fShadowDistance));
	Setting_dtor(&fShadowDistance);
}

// @f4 0x142c0b9b0
namespace ns_atexit_fSunUpdateThreshold {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fSunUpdateThreshold;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fSunUpdateThreshold:Display" (the key of the setting at fSunUpdateThreshold)
void DestroyINISetting_fSunUpdateThreshold_Display()
{
	fSunUpdateThreshold = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fSunUpdateThreshold));
	Setting_dtor(&fSunUpdateThreshold);
}
}   // namespace ns_atexit_fSunUpdateThreshold
