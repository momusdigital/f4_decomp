// Functions of game/interface/UI3DSceneManager in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <math.h>
#include "Setting.h"
#include <new>
#include <stdint.h>
#include "shared/RefBase.h"
#include "NiPointer.h"
#include "NiObjectNET.h"
#include "shared/NiColor.h"
#include "NiAVObject.h"
#include "fields/UI3DSceneManager.h"
#include "fields/MenuLight.h"
#include "types/BSLight.h"
#include "types/NiNode.h"
#include "types/NiCamera.h"
#include "types/ImageSpaceModifierInstance.h"
#include "types/ShadowSceneNode.h"
#include "types/UI3DSceneManager.h"
#include "types/BSCullingProcess.h"
#include "types/MenuLight.h"
#include "NiPoint2.h"
#include "enums/INTERFACE_LIGHT_SCHEME.h"
#include "types/BSShaderProperty.h"

// @f4 0x1412b6090  game/interface/UI3DSceneManager.cpp:580
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_UI3DSceneManager_dtor {
#define BSTARRAY_SPECIAL_MEMBERS

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  T &operator[](unsigned index) { return static_cast<T *>(data)[index]; }
  ~BSTArray() {
    T *items = static_cast<T *>(data);
    if (items) {
      if (size) {
        size_t n = size;
        do {
          items->~T();
          ++items;
        } while (--n);
      }
      Deallocate();
      size = 0;
    }
  }
};
class MenuLight {
public:
  float Color[3];
  NiPoint3 Location;
  float fRadius, fDimmerValue;
  NiPointer<BSLight> spLight;
  MenuLight *pNext;
  NiNode *pNode;
  bool bAttachedToNode;
  void ClearLights();
  void DeleteChildren() {
    if (pNext)
      pNext->DeleteChildren();
    delete pNext;
    pNext = 0;
  }
  static void operator delete(void *p) {
    MemoryManager::Instance().Deallocate(p, false);
  }
};
class BSCullingProcess {
public:
  struct Methods {
    void *cullingMethods[24];
    void (*Destroy)(BSCullingProcess *, unsigned);
  } *methods;
};
class BSShaderAccumulator : public NiRefObject {};
class UI3DSceneManager;
extern UI3DSceneManager *BSTSingletonSDMBase_pinstanceS_UI3DSceneManager;
template <class T> class BSTSingletonSDM {
public:
  ~BSTSingletonSDM() { BSTSingletonSDMBase_pinstanceS_UI3DSceneManager = 0; }
};
enum INTERFACE_LIGHT_SCHEME { kNone, kSchemeCount = 8 };
class UI3DSceneManager : public BSTSingletonSDM<UI3DSceneManager> {
public:
  unsigned char singletonStorage;
  BSCullingProcess *p3dInterfaceCullingProcess;
  NiPointer<BSShaderAccumulator> sp3dInterfaceAccum;
  NiPointer<NiCamera> spUICamera;
  BSSpinLock ScenegraphLock;
  ShadowSceneNode *pShadowNode;
  NiNode *pSchemeParentNodesA[8];
  BSTArray<MenuLight *> LightingSchemes;
  INTERFACE_LIGHT_SCHEME eLightScheme;
  BSTArray<INTERFACE_LIGHT_SCHEME> LightSchemeStackA;
  BSTArray<NiPointer<ImageSpaceModifierInstance>> ImageSpaceMods;
  ~UI3DSceneManager() throw();
};
// src: PC_PDB_2019 0x1412b6090
UI3DSceneManager::~UI3DSceneManager() throw() {
  if (eLightScheme != kNone && LightingSchemes[eLightScheme])
    LightingSchemes[eLightScheme]->ClearLights();
  for (unsigned scheme = 0; scheme < kSchemeCount; ++scheme) {
    if (LightingSchemes[scheme])
      LightingSchemes[scheme]->DeleteChildren();
    delete LightingSchemes[scheme];
    LightingSchemes[scheme] = 0;
  }
  spUICamera = 0;
  delete pShadowNode;
  pShadowNode = 0;
  sp3dInterfaceAccum = 0;
  if (p3dInterfaceCullingProcess)
    p3dInterfaceCullingProcess->methods->Destroy(p3dInterfaceCullingProcess, 1);
}
}   // namespace ns_UI3DSceneManager_dtor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1412b6690  game/interface/UI3DSceneManager.cpp:494
namespace ns_UI3DSceneManager_AttachChild {
extern const char str_LoadScreen01_0[];  // "LoadScreen01:0"

extern "C" void UI3DSceneManager_AttachChild_INTERFACE_LIGHT_SCHEME(void* pManager, void* apChild, int eLightScheme);
extern "C" void* BSFixedString_ctor_char(void* pString, const char* pValue);
extern "C" void BSFixedString_dtor(void* pString);
extern "C" void BSShaderProperty_SetFlagRecurse(void* pObject, int flag, bool bEnable, bool bOther, unsigned int count);
extern "C" void BSShaderUtil_ClearRenderPasses(void* pObject);


struct NiAVObject {
    void** vtable;
};

typedef NiAVObject* (*GetObjectByNameFn)(NiAVObject*, void*);

void UI3DSceneManager_AttachChild(UI3DSceneManager* pManager, NiAVObject* apNewChild)  // src: PDB 1.10.155 UI3DSceneManager::AttachChild
{
    UI3DSceneManager_AttachChild_INTERFACE_LIGHT_SCHEME(pManager, apNewChild, pManager->eLightScheme);

    void** vtable = apNewChild->vtable;
    BSFixedString name;
    void* pName = BSFixedString_ctor_char(&name, str_LoadScreen01_0);
    NiAVObject* foundChild = ((GetObjectByNameFn)vtable[0x170 / 8])(apNewChild, pName);
    BSFixedString_dtor(&name);

    if (foundChild != nullptr)
    {
        BSShaderProperty_SetFlagRecurse(foundChild, BSShaderProperty::BSSP_FLAG_MENU_SCREEN, true, false, BSShaderProperty::BSSP_FLAG_COUNT);
        BSShaderUtil_ClearRenderPasses(foundChild);
    }
}
}   // namespace ns_UI3DSceneManager_AttachChild

// @f4 0x1412b67e0  game/interface/UI3DSceneManager.cpp:542
namespace ns_UI3DSceneManager_DetachChild {
// The spin-lock entry point at 0x1400244d0 takes the lock pointer and a thread id.
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, uint32_t threadId);

// src: RTTI / shared symbol map.  BSGeometry::UpdateShaderProperty().
class BSGeometry {
public:
    unsigned int UpdateShaderProperty();
};

// A render object whose virtual method at vtable slot 0x1e8 applies a geometry.
class NiNode {
public:
    virtual void Unk00() = 0;
    virtual void DeleteThis() = 0;
    virtual void GetRTTI() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void IsSwitchNode() = 0;
    virtual void IsFadeNode() = 0;
    virtual void IsMultiBoundNode() = 0;
    virtual void IsGeometry() = 0;
    virtual void IsTriStrips() = 0;
    virtual void IsTriShape() = 0;
    virtual void IsDynamicTriShape() = 0;
    virtual void IsSegmentedTriShape() = 0;
    virtual void IsSubIndexTriShape() = 0;
    virtual void IsNiGeometry() = 0;
    virtual void IsNiTriBasedGeom() = 0;
    virtual void IsNiTriShape() = 0;
    virtual void IsParticlesGeom() = 0;
    virtual void IsParticleSystem() = 0;
    virtual void IsLinesGeom() = 0;
    virtual void IsLight() = 0;
    virtual void IsBhkNiCollisionObject() = 0;
    virtual void IsBhkBlendCollisionObject() = 0;
    virtual void IsBhkRigidBody() = 0;
    virtual void IsBhkLimitedHingeConstraint() = 0;
    virtual void IsbhkNPCollisionObject() = 0;
    virtual void CreateClone() = 0;
    virtual void LoadBinary() = 0;
    virtual void LinkObject() = 0;
    virtual void RegisterStreamables() = 0;
    virtual void SaveBinary() = 0;
    virtual void IsEqual() = 0;
    virtual void ProcessClone() = 0;
    virtual void PostLinkObject() = 0;
    virtual void StreamCanSkip() = 0;
    virtual void GetStreamableRTTI() = 0;
    virtual void GetBlockAllocationSize() = 0;
    virtual void GetGroup() = 0;
    virtual void SetGroup() = 0;
    virtual void IsNiControllerManager() = 0;
    virtual void UpdateControllers() = 0;
    virtual void PerformOp() = 0;
    virtual void AttachProperty() = 0;
    virtual void SetMaterialNeedsUpdate() = 0;
    virtual void SetDefaultMaterialNeedsUpdateFlag() = 0;
    virtual void SetAppCulled() = 0;
    virtual void GetObjectByName() = 0;
    virtual void SetSelectiveUpdateFlags() = 0;
    virtual void UpdateDownwardPass() = 0;
    virtual void UpdateSelectedDownwardPass() = 0;
    virtual void UpdateRigidDownwardPass() = 0;
    virtual void UpdateWorldBound() = 0;
    virtual void UpdateWorldData() = 0;
    virtual void UpdateTransformAndBounds() = 0;
    virtual void UpdateTransforms() = 0;
    virtual void PreAttachUpdate() = 0;
    virtual void PostAttachUpdate() = 0;
    virtual void OnVisible() = 0;
    virtual void AttachChild() = 0;
    virtual void InsertChildAt() = 0;
    virtual void Unk60() = 0;
    virtual void ApplyGeometry(BSGeometry* geometry) = 0;
};

// src: modding community (BSTriShape-derived render state container layout).
struct UI3DSceneManager {
    uint64_t unk00;
    uint64_t p3dInterfaceCullingProcess;
    uint64_t sp3dInterfaceAccum;
    uint64_t spUICamera;
    BSSpinLock lock;              // 0x20
    uint64_t pShadowNode;
    NiNode* objects[8];     // 0x30
    void DetachChild(BSGeometry* geometry, int index);
};

void UI3DSceneManager::DetachChild(BSGeometry* apDetachChild, int aeLightScheme)
{
    BSSpinLock* lock = &this->lock;
    BSSpinLock_Lock(lock, 0);

    apDetachChild->UpdateShaderProperty();

    if (aeLightScheme >= ILS_INV_ITEMS && aeLightScheme <= ILS_LOCKPICK_MENU) {
        NiNode* object = objects[aeLightScheme];
        object->ApplyGeometry(apDetachChild);
    }

    if (lock) {
        long count = static_cast<long>(lock->lockCount);
        long newCount = count - 1;
        if (newCount == 0) {
            lock->owningThread = static_cast<uint32_t>(newCount);
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, newCount, count);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
}
}   // namespace ns_UI3DSceneManager_DetachChild

// @f4 0x1412b6940  game/interface/UI3DSceneManager.cpp:342
namespace ns_UI3DSceneManager_PopLightScheme {
enum INTERFACE_LIGHT_SCHEME {
    kLightScheme_None = 0
};

struct BSShaderAccumulator;

template <class T, class Allocator = BSTArrayHeapAllocator>
struct BSTArray : Allocator, BSTArrayBase {
    T* data() { return static_cast<T*>(Allocator::data); }
    uint32_t size() const { return BSTArrayBase::size; }
    T& operator[](uint32_t index) { return data()[index]; }

    T* rbegin() {
        if (size() == 0) return 0;
        return &data()[size() - 1];
    }
    T* rend() {
        if (size() == 0) return 0;
        return data() - 1;
    }

    void erase(T* apItem) {
        T* pData = data();
        uint32_t idx = static_cast<uint32_t>(apItem - pData);
        if (BSTArrayBase::size == 1) {
            if (pData) {
                BSTArrayBase::size = 0;
            }
        } else {
            MoveItems(pData, idx, idx + 1, BSTArrayBase::size - idx - 1, sizeof(T));
            --BSTArrayBase::size;
        }
    }

    T& back() { return data()[size() - 1]; }
};

class UI3DSceneManager {
public:
    void PopLightScheme(INTERFACE_LIGHT_SCHEME aeScheme);

    uint64_t unk00;
    BSCullingProcess* p3dInterfaceCullingProcess;
    BSShaderAccumulator* sp3dInterfaceAccum;
    NiCamera* spUICamera;
    BSSpinLock ScenegraphLock;
    ShadowSceneNode* pShadowNode;
    NiNode* pSchemeParentNodesA[8];
    BSTArray<MenuLight*, BSTArrayHeapAllocator> LightingSchemes;
    INTERFACE_LIGHT_SCHEME eLightScheme;
    uint32_t pad8c;
    BSTArray<INTERFACE_LIGHT_SCHEME, BSTArrayHeapAllocator> LightSchemeStackA;
};

// src: PC_PDB_2019 0x1412b6940
void UI3DSceneManager::PopLightScheme(INTERFACE_LIGHT_SCHEME aeScheme) {
    INTERFACE_LIGHT_SCHEME eNewScheme = kLightScheme_None;

    for (INTERFACE_LIGHT_SCHEME* it = LightSchemeStackA.rbegin(); it != LightSchemeStackA.rend(); --it) {
        if (*it == aeScheme) {
            LightSchemeStackA.erase(it);
            break;
        }
    }

    if (LightSchemeStackA.size() > 0) {
        eNewScheme = LightSchemeStackA.back();
    }

    if (eLightScheme != kLightScheme_None) {
        MenuLight* pLight = LightingSchemes[eLightScheme];
        if (pLight) {
            pLight->ClearLights();
        }
    }

    pShadowNode->ProcessQueuedLights(p3dInterfaceCullingProcess);
    eLightScheme = eNewScheme;
}
}   // namespace ns_UI3DSceneManager_PopLightScheme

// @f4 0x1412b6bc0  game/interface/UI3DSceneManager.cpp:383
// src: PC_PDB_2019 0x1412b6bc0 (declaration types; members are read and written at byte offsets)

extern __m128 DirectX_g_XMIdentityR0;
extern __m128 DirectX_g_XMIdentityR1;
extern __m128 DirectX_g_XMIdentityR2;
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
void NiAVObject_Update(uint8_t*, uint8_t*);
void NiCamera_SetViewFrustum(uint8_t*, uint8_t*);

void UI3DSceneManager_RestoreCamera(uint8_t* self)
{
    uint64_t l28[4];
    uint64_t t0;
    float t1;
    float t2;
    float t3;
    float t4;
    float t5;
    float t6;
    float t7;
    float t8;
    float t9;
    __m128 t10;
    __m128 t11;
    uint64_t t12;
    t0 = *(uint64_t *)&((fields::UI3DSceneManager *)self)->spUICamera_m_pObject;
    if ((t0 != (uint64_t)0)) {
        *(uint32_t*)((uint8_t*)(uint8_t*)t0 + 0x60) = *(uint32_t *)&((fields::UI3DSceneManager *)self)->kLastCameraTranslate_x;
        *(uint32_t*)((uint8_t*)(uint8_t*)t0 + 0x64) = *(uint32_t *)&((fields::UI3DSceneManager *)self)->kLastCameraTranslate_y;
        *(uint32_t*)((uint8_t*)(uint8_t*)t0 + 0x68) = *(uint32_t *)&((fields::UI3DSceneManager *)self)->kLastCameraTranslate_z;
        t1 = *(float*)(self + 0xdc);
        t2 = *(float*)(self + 0xd8);
        t3 = *(float*)(self + 0xd4);
        *(uint32_t*)((uint8_t*)(uint8_t*)t0 + 0x30) = *(uint32_t*)(self + 0xd0);
        *(float*)((uint8_t*)(uint8_t*)t0 + 0x34) = t3;
        *(float*)((uint8_t*)(uint8_t*)t0 + 0x38) = t2;
        *(float*)((uint8_t*)(uint8_t*)t0 + 0x3c) = t1;
        t4 = *(float*)(self + 0xe4);
        t5 = *(float*)(self + 0xe8);
        t6 = *(float*)(self + 0xec);
        *(uint32_t*)((uint8_t*)(uint8_t*)t0 + 0x40) = *(uint32_t*)(self + 0xe0);
        *(float*)((uint8_t*)(uint8_t*)t0 + 0x44) = t4;
        *(float*)((uint8_t*)(uint8_t*)t0 + 0x48) = t5;
        *(float*)((uint8_t*)(uint8_t*)t0 + 0x4c) = t6;
        t7 = *(float*)(self + 0xf4);
        t8 = *(float*)(self + 0xf8);
        t9 = *(float*)(self + 0xfc);
        *(uint32_t*)((uint8_t*)(uint8_t*)t0 + 0x50) = *(uint32_t*)(self + 0xf0);
        *(float*)((uint8_t*)(uint8_t*)t0 + 0x54) = t7;
        *(float*)((uint8_t*)(uint8_t*)t0 + 0x58) = t8;
        *(float*)((uint8_t*)(uint8_t*)t0 + 0x5c) = t9;
        NiCamera_SetViewFrustum((uint8_t*)t0, (self + 0x100));
        *(uint64_t*)((uint8_t*)l28 + 0x8) = (uint64_t)0;
        *(uint64_t*)((uint8_t*)l28 + 0x10) = (uint64_t)0;
        *(uint32_t*)((uint8_t*)l28 + 0x18) = 0;
        ((fields::UI3DSceneManager *)self)->kLastCameraTranslate_x = NiPoint3_ZERO;
        ((fields::UI3DSceneManager *)self)->kLastCameraTranslate_y = NiPoint3_ZERO_y;
        ((fields::UI3DSceneManager *)self)->kLastCameraTranslate_z = NiPoint3_ZERO_z;
        t10 = DirectX_g_XMIdentityR1;
        t11 = DirectX_g_XMIdentityR2;
        *(__m128*)(self + 0xd0) = DirectX_g_XMIdentityR0;
        *(__m128*)(self + 0xe0) = t10;
        *(__m128*)(self + 0xf0) = t11;
        t12 = ((uint64_t*)(self + 0x18))[0];
        *(float*)(l28) = 0.0f;
        NiAVObject_Update((uint8_t*)t12, ((uint8_t*)l28));
    }
}

// @f4 0x1412b6d20  game/interface/UI3DSceneManager.cpp:400
namespace ns_UI3DSceneManager_SetCameraPosition {
struct UI3DSceneManager;
struct NiPoint3;
struct NiCamera;
struct Localm28;

struct UI3DSceneManager
{
	char pad00[0x18];
	NiCamera* spUICamera;
    void SetCameraPosition(const NiPoint3& apArg1);
};

struct NiPoint3
{
	unsigned int x;
	unsigned int y;
	unsigned int z;
};

struct NiCamera
{
	char pad00[0x60];
	unsigned int m_kLocal_m_Translate_x;
	unsigned int m_kLocal_m_Translate_y;
	unsigned int m_kLocal_m_Translate_z;
};

struct Localm28
{
	float f0;
	char pad04[0x4];
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned int u18;
};

void NiAVObject_Update(NiCamera*, void*);

void UI3DSceneManager::SetCameraPosition(const NiPoint3& akPos)
{
	Localm28 data;
	NiCamera* p182 = spUICamera;
	if (p182)
	{
	p182->m_kLocal_m_Translate_x = akPos.x;
	p182->m_kLocal_m_Translate_y = akPos.y;
	unsigned int v1 = akPos.z;
	p182->m_kLocal_m_Translate_z = v1;
	data.u8 = 0;
	data.u10 = 0;
	data.u18 = 0;
	data.f0 = 0.0f;
	NiAVObject_Update(p182, &data);
	}
}
}   // namespace ns_UI3DSceneManager_SetCameraPosition

// @f4 0x1412b6d70  game/interface/UI3DSceneManager.cpp:413
namespace ns_UI3DSceneManager_SetCameraLookAt {
class NiPoint3
{
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

class NiUpdateData
{
public:
    float time;
    NiCamera* camera;
    void* unk;
    uint32_t flags;
    NiUpdateData() : time(0.0f), camera(0), unk(0), flags(0) {}
};

class NiAVObject
{
public:
    void Update(NiUpdateData& data);
};

class NiCamera : public NiAVObject
{
public:
    bool LookAtWorldPoint(const NiPoint3& akPoint, const NiPoint3& akUp);
};

class UI3DSceneManager
{
public:
    void SetCameraLookAt(const NiPoint3& akPos);

    char pad00[0x18];
    NiCamera* spUICamera;
};

// src: PC_PDB_2019 0x1412b6d70
void UI3DSceneManager::SetCameraLookAt(const NiPoint3& akPos)
{
    if (spUICamera)
    {
        NiPoint3 up(0.0f, 0.0f, 1.0f);
        spUICamera->LookAtWorldPoint(akPos, up);
        NiUpdateData data;
        spUICamera->Update(data);
    }
}
}   // namespace ns_UI3DSceneManager_SetCameraLookAt

// @f4 0x1412b6de0  game/interface/UI3DSceneManager.cpp:426
namespace ns_UI3DSceneManager_SetCameraRotate {
// A matrix row. Assignment goes through the by-value setter: the game copies the first component through a general
// register and the other three through SSE registers, which is how this forwarding compiles.
class __declspec(align(16)) NiPoint4
{
public:
    NiPoint4& operator=(const NiPoint4& src)
    {
        Set(src.x, src.y, src.z, src.w);
        return *this;
    }

    void Set(float fX, float fY, float fZ, float fW)
    {
        x = fX;
        y = fY;
        z = fZ;
        w = fW;
    }

    float x;
    float y;
    float z;
    float w;
};

class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiCamera;

class NiUpdateData
{
public:
    NiUpdateData(float afTime = 0.0f, unsigned int auiFlags = 0)
        : fTime(afTime), pCamera(0), Flags(auiFlags), RenderObjects(0), FadeNodeDepth(0)
    {
    }

    float fTime;
    NiCamera* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
};


class NiNode;
class NiAVObject : public NiObjectNET
{
public:
    void Update(NiUpdateData& arData);

    NiNode* m_pkParent;
    NiTransform m_kLocal;
};

class NiCamera : public NiAVObject
{
};


class BSShaderAccumulator;
class UI3DSceneManager
{
public:
    void SetCameraRotate(const NiMatrix3& akRot);

    void* unk00;
    BSCullingProcess* p3dInterfaceCullingProcess;
    BSShaderAccumulator* sp3dInterfaceAccum;
    NiPointer<NiCamera> spUICamera;
};

// src: PC_PDB_2019 0x1412b6de0
void UI3DSceneManager::SetCameraRotate(const NiMatrix3& akRot)
{
    if (spUICamera)
    {
        spUICamera->m_kLocal.m_Rotate = akRot;
        NiUpdateData data;
        spUICamera->Update(data);
    }
}
}   // namespace ns_UI3DSceneManager_SetCameraRotate

// @f4 0x1412b6e90  game/interface/UI3DSceneManager.cpp:439
namespace ns_UI3DSceneManager_SetCameraFOV {
// Gamebryo NiFrustum: the constructor NiFrustum(bool) 0x141bae200 zeroes the six planes and stores bOrtho at 0x18;
// NiCamera::SetViewFrustum 0x141bac520 reads left, right, top, bottom (0x00-0x0C), near (0x10) and far (0x14).
class NiFrustum
{
public:
    NiFrustum(bool bOrtho);

    float fLeft;    // 0x00
    float fRight;   // 0x04
    float fTop;     // 0x08
    float fBottom;  // 0x0C
    float fNear;    // 0x10
    float fFar;     // 0x14
    bool bOrtho;    // 0x18
};

// Gamebryo NiCamera: only the members from the frustum on. SetViewFrustum copies the frustum to 0x160 and raises
// its near plane to fFar / fMaxFarNearRatio (0x180) when that is larger: the largest far/near ratio the camera takes.
class NiCamera
{
public:
    void SetViewFrustum(const NiFrustum& kFrustum);

    unsigned char unk00[0x160];    // NiAVObject and the rest of the camera state
    NiFrustum m_kFrustum;          // 0x160
    unsigned char unk17C[4];       // 0x17C
    float fMaxFarNearRatio;        // 0x180
};


// The 3D scene the interface renders into (288 bytes). Layout from the PDB up to the camera; the base
// (BSTSingletonSDM<UI3DSceneManager, BSTSingletonSDMOpStaticBuffer>) keeps its size as an unnamed field until its
// type is in include/.
class BSShaderAccumulator;
class UI3DSceneManager
{
public:
    void SetCameraFOV(float afFOV);

    void* unk00;                                 // 0x00  BSTSingletonSDM<UI3DSceneManager, BSTSingletonSDMOpStaticBuffer>
    BSCullingProcess* p3dInterfaceCullingProcess;                                 // 0x08  BSCullingProcess* p3dInterfaceCullingProcess
    BSShaderAccumulator* sp3dInterfaceAccum_m_pObject;                                 // 0x10  NiPointer<BSShaderAccumulator> sp3dInterfaceAccum
    NiPointer<NiCamera> spUICamera;              // 0x18
};

extern const float fUICameraNearDistance_uValue_str;    // 15.0: near plane of the interface camera
extern const float fUICameraFarDistance_uValue_str;    // 15000.0: far plane of the interface camera
extern unsigned int BSGraphics_gState_uiBackBufferWidth;   // the two values whose ratio scales top and bottom (height over width, as
extern unsigned int BSGraphics_gState_uiBackBufferHeight;   // uPipboyTargetHeight / uPipboyTargetWidth do in SetCameraFrustumForPipboy)
extern const float DEG_TO_RAD_UI3DSceneManager;    // 0.017453292 (DEG_TO_RAD)

// src: PC_PDB_2019 0x1412b6e90
void UI3DSceneManager::SetCameraFOV(float afFOV)
{
    if (spUICamera)
    {
        NiFrustum fr(false);
        NiCamera* pCamera = spUICamera;   // read once: it stays in a register across the calls
        fr.fFar = fUICameraFarDistance_uValue_str;
        fr.fNear = fUICameraNearDistance_uValue_str;
        pCamera->fMaxFarNearRatio = fr.fFar / fr.fNear;
        const float fAspect = (float)BSGraphics_gState_uiBackBufferHeight / (float)BSGraphics_gState_uiBackBufferWidth;
        const float fTan = tanf(afFOV * DEG_TO_RAD_UI3DSceneManager * 0.15f);
        fr.bOrtho = false;
        fr.fLeft = -(fTan * 0.75f);
        fr.fRight = fTan * 0.75f;
        fr.fBottom = -(fTan * fAspect * 0.75f);
        fr.fTop = fTan * fAspect * 0.75f;
        pCamera->SetViewFrustum(fr);
    }
}
}   // namespace ns_UI3DSceneManager_SetCameraFOV

// @f4 0x1412b7070  game/interface/UI3DSceneManager.cpp:468
namespace ns_UI3DSceneManager_SetCameraFrustumForPipboy {
// src: Gamebryo NiFrustum (PC_PDB_2019 constructor NiFrustum::NiFrustum 0x141bae200)
class NiFrustum
{
public:
    NiFrustum(bool bOrtho = false);

    float m_fLeft;
    float m_fRight;
    float m_fTop;
    float m_fBottom;
    float m_fNear;
    float m_fFar;
    bool m_bOrtho;
};

// src: Gamebryo NiCamera (only the members used here; SetViewFrustum 0x141bac520)
class NiCamera
{
public:
    void SetViewFrustum(const NiFrustum& kFrustum);
    void SetMaxFarNearRatio(float fMaxFarNearRatio) { m_fMaxFarNearRatio = fMaxFarNearRatio; }

    unsigned char pad00[0x180];
    float m_fMaxFarNearRatio;   // 0x180
};


// src: PC_PDB_2019 (UI3DSceneManager, 288 bytes; only the members used here)
class UI3DSceneManager
{
public:
    void SetCameraFrustumForPipboy();

    unsigned char pad00[0x18];
    NiPointer<NiCamera> spUICamera;   // 0x18
};

extern SettingT<INISettingCollection> fUICameraNearDistance;
extern SettingT<INISettingCollection> fUICameraFarDistance;
extern SettingT<INISettingCollection> fDefaultFOV;
extern SettingT<INIPrefSettingCollection> uPipboyTargetHeight;
extern SettingT<INIPrefSettingCollection> uPipboyTargetWidth;   // src: reasoned name uPipboyTargetWidth (not in the map)
extern float DEG_TO_RAD_UI3DSceneManager;   // src: reasoned (the scale the game applies to the FOV setting; meaning unknown)

// src: PC_PDB_2019 0x1412b7070
void UI3DSceneManager::SetCameraFrustumForPipboy()
{
    if (spUICamera)
    {
        NiFrustum fr(false);
        fr.m_fFar = fUICameraFarDistance.uValue.f;   // Q14: far read before near (the game loads the far distance first)
        fr.m_fNear = fUICameraNearDistance.uValue.f;
        spUICamera->SetMaxFarNearRatio(fr.m_fFar / fr.m_fNear);
        const float fAspect = (float)uPipboyTargetHeight.uValue.u / (float)uPipboyTargetWidth.uValue.u;
        const float fTan = tanf(fDefaultFOV.uValue.f * DEG_TO_RAD_UI3DSceneManager * 0.15f);
        fr.m_bOrtho = false;
        fr.m_fLeft = -(fTan * 0.75f);
        fr.m_fRight = fTan * 0.75f;
        fr.m_fBottom = -(fTan * fAspect * 0.75f);
        fr.m_fTop = fTan * fAspect * 0.75f;
        spUICamera->SetViewFrustum(fr);
    }
}
}   // namespace ns_UI3DSceneManager_SetCameraFrustumForPipboy

// @f4 0x1412b7220  game/interface/UI3DSceneManager.cpp:269
namespace ns_UI3DSceneManager_GetRayFromScreenPoint {
struct SceneCamera;
struct WorldPosition;
struct WorldDirection;


class BSShaderAccumulator;
struct UI3DSceneManager
{
    void* dispatch;
    BSCullingProcess* p3dInterfaceCullingProcess;
    BSShaderAccumulator* sp3dInterfaceAccum;
    SceneCamera* spUICamera;
    bool GetRayFromScreenPoint(WorldPosition* origin, WorldDirection* direction, const NiPoint2& point);
};

extern uint32_t BSGraphics_gState_uiBackBufferWidth;
extern uint32_t BSGraphics_gState_uiBackBufferHeight;

bool NiCamera_WindowPointToRay(SceneCamera* camera, int32_t x, int32_t y, WorldDirection* direction,
                   WorldPosition* origin, float viewportWidth, float viewportHeight);

bool UI3DSceneManager::GetRayFromScreenPoint(WorldPosition* arDir, WorldDirection* arOrig, const NiPoint2& arPoint)
{
    return NiCamera_WindowPointToRay(spUICamera, static_cast<int32_t>(arPoint.x), static_cast<int32_t>(arPoint.y),
                         arOrig, arDir, static_cast<float>(BSGraphics_gState_uiBackBufferWidth), static_cast<float>(BSGraphics_gState_uiBackBufferHeight));
}
}   // namespace ns_UI3DSceneManager_GetRayFromScreenPoint

// @f4 0x1412b7280  game/interface/UI3DSceneManager.cpp:274
namespace ns_UI3DSceneManager_GetScreenPointFromWorldPoint {
// The smoothing constant.  src: data in the executable
extern "C" float real_3727c5ac;

// Runs the interpolation with the two records and the constant.  src: traced callee
extern "C" void NiCamera_WorldPtToScreenPt3(void* pTarget, void* pSource, void* pRecord,
                              void* pField4, void* pField8, float fConstant);


// The owner holding the target.  src: reasoned name
struct UI3DSceneManager {
    uint8_t m_pad00[0x18];
    NiCamera* spUICamera;   // +0x18
    void GetScreenPointFromWorldPoint(NiPoint3& pRecord, void* pSource);
};

// Forwards the record to the interpolation routine.  src: reasoned name
void UI3DSceneManager::GetScreenPointFromWorldPoint(NiPoint3& arOutPoint, void* arWorldLocation)
{
    NiCamera_WorldPtToScreenPt3(spUICamera, arWorldLocation, &arOutPoint,
                  (char*)&arOutPoint + 4, (char*)&arOutPoint + 8, real_3727c5ac);
}
}   // namespace ns_UI3DSceneManager_GetScreenPointFromWorldPoint

// @f4 0x1412b72c0  game/interface/UI3DSceneManager.cpp:283
namespace ns_UI3DSceneManager_AddImageSpaceMod {
struct PointerArray
{
    void** data;                // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0C;
    uint32_t size;              // 0x10

    int Find(void* item) const
    {
        int index = -1;
        uint32_t count = size;
        for (uint32_t i = 0; i < count; ++i)
        {
            if (index != -1)
                break;
            if (data[i] == item)
                index = i;
        }
        return index;
    }
};

struct UI3DSceneManager
{
    char pad000[0xa8];
    PointerArray ImageSpaceMods;   // 0xA8
    void AddImageSpaceMod(void** item);
};

void BSTArray_NiPointer_ImageSpaceModifierInstance_BSTArrayHeapAllocator_Add(PointerArray* array, void** item);

// Appends the item to the owner's list unless it is null or already present.
void UI3DSceneManager::AddImageSpaceMod(void** aspMod)
{
    if (*aspMod)
    {
        PointerArray* items = &ImageSpaceMods;
        if (items->Find(*aspMod) == -1)
            BSTArray_NiPointer_ImageSpaceModifierInstance_BSTArrayHeapAllocator_Add(items, aspMod);
    }
}
}   // namespace ns_UI3DSceneManager_AddImageSpaceMod

// @f4 0x1412b73c0  game/interface/UI3DSceneManager.cpp:307
namespace ns_UI3DSceneManager_RefreshSchemeLights {
// Runs the sub-object's update.  src: reasoned name
extern "C" void MenuLight_ClearLights(void* aSub);

// Runs the shared update.  src: reasoned name
extern "C" void ShadowSceneNode_ProcessQueuedLights(void* a28, void* a8);

// The owner.  src: reasoned name
struct UI3DSceneManager
{
    char pad000[0x08];
    BSCullingProcess* p3dInterfaceCullingProcess;           // 0x08
    char pad010[0x18];
    ShadowSceneNode* pShadowNode;          // 0x28
    char pad030[0x40];
    void** LightingSchemes_pBuffer;         // 0x70
    char pad078[0x10];
    unsigned int eLightScheme;   // 0x88
    void RefreshSchemeLights();
};

// Updates the active sub-object and runs the shared update.
// src: reasoned name
void UI3DSceneManager::RefreshSchemeLights()
{
    unsigned int n = eLightScheme;
    if (n != 0)
    {
        void* sub = LightingSchemes_pBuffer[n];
        if (sub != NULL)
            MenuLight_ClearLights(sub);
    }

    ShadowSceneNode_ProcessQueuedLights(pShadowNode, p3dInterfaceCullingProcess);
}
}   // namespace ns_UI3DSceneManager_RefreshSchemeLights

// @f4 0x1412b7400  game/interface/UI3DSceneManager.cpp:137
namespace ns_UI3DSceneManager_InitLightingSchemes {
extern __declspec(thread) int32_t etMemContextS;

struct MemoryContextGuard
{
    int32_t previous;
    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave()
    {
        etMemContextS = previous;
    }
};

extern "C" {
bool BSTArrayHeapAllocator_Allocate(void* alloc, uint32_t newCap, uint32_t elemSize);
bool BSTArrayHeapAllocator_Reallocate(void* alloc, uint32_t newCap, uint32_t oldSize, uint32_t growBy, uint32_t minCap, uint32_t elemSize);
}

class MenuLight;

class MenuLightArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    void Resize(uint32_t newSize)
    {
        if (size != newSize && capacity < newSize)
        {
            bool ok;
            if (capacity == 0)
            {
                ok = BSTArrayHeapAllocator_Allocate(this, newSize, sizeof(MenuLight*));
            }
            else
            {
                ok = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, sizeof(MenuLight*));
            }
            if (!ok)
            {
                return;
            }
        }
        size = newSize;
    }

    MenuLight*& operator[](uint32_t idx)
    {
        return static_cast<MenuLight**>(data)[idx];
    }
};

class UI3DSceneManager
{
public:
    uint64_t unk00;
    uint64_t p3dInterfaceCullingProcess;
    uint64_t sp3dInterfaceAccum_m_pObject;
    uint64_t spUICamera_m_pObject;
    uint64_t unk20;
    uint64_t pShadowNode;
    uint64_t pSchemeParentNodesA[8];
    MenuLightArray LightingSchemes;

protected:
    void InitLightingSchemes();
};

// src: PC_PDB_2019 0x1412b7400
void UI3DSceneManager::InitLightingSchemes()
{
    MemoryContextGuard guard;
    guard.Enter(0x42);

    LightingSchemes.Resize(8);
    for (uint32_t i = 0; i < 8; ++i)
    {
        LightingSchemes[i] = 0;
    }

    guard.Leave();
}
}   // namespace ns_UI3DSceneManager_InitLightingSchemes

// @f4 0x1412b7560  game/interface/UI3DSceneManager.cpp:615
namespace ns_MenuLight_ClearLights {
class NiLight;
struct BSLight
{
    virtual void unk00();
    virtual void DeleteThis();

    long m_uiRefCount;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t fSpotParam;
    uint64_t unka8;
    uint64_t unkb0;
    NiLight* spLight_m_pObject;
};

struct ShadowSceneNode
{
    virtual void unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void unk18();
    virtual void unk20();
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
    virtual void AttachChild();
    virtual void InsertChildAt();
    virtual void unk1e0();
    virtual void unk1e8(void* arg);
};

struct MenuLight
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    BSLight* spLight;
    MenuLight* pNext;
    ShadowSceneNode* pNode;
    uint8_t bAttachedToNode;
};

struct Global
{
    uint64_t unk00;
    uint64_t m_toAddress;
    uint64_t m_toClass;
    uint64_t unk18;
    uint64_t unk20;
    ShadowSceneNode* unk28;
};

extern Global* BSTSingletonSDMBase_pinstanceS_UI3DSceneManager;

void ShadowSceneNode_RemoveLight_NiPointer(ShadowSceneNode* manager, BSLight** handle);

void MenuLight_ClearLights(MenuLight* object)
{
    if (object->pNext)
        MenuLight_ClearLights(object->pNext);

    if (object->spLight)
    {
        Global* global = BSTSingletonSDMBase_pinstanceS_UI3DSceneManager;
        ShadowSceneNode_RemoveLight_NiPointer(global->unk28, &object->spLight);

        ShadowSceneNode* manager;
        if (object->bAttachedToNode && object->pNode)
            manager = object->pNode;
        else
            manager = BSTSingletonSDMBase_pinstanceS_UI3DSceneManager->unk28;

        manager->unk1e8(object->spLight->spLight_m_pObject);

        (&object->pNode)[0] = 0;

        BSLight* handle = object->spLight;
        if (handle)
        {
            object->spLight = 0;
            long count0 = _InterlockedDecrement(&handle->m_uiRefCount);
            if (count0 == 0)
                handle->DeleteThis();
        }

        object->bAttachedToNode = 0;
    }
}
}   // namespace ns_MenuLight_ClearLights

// @f4 0x1412b7610  game/interface/UI3DSceneManager.cpp:698
namespace ns_MenuLight_AttachLightsToNode {
// src: PC_PDB_2019 0x1412b7610

template <class T> struct NiPointer
{
    T* pObject;
};


class NiLight;


class NiLight : public NiAVObject
{
};


class BSShaderAccumulator;


extern UI3DSceneManager* BSTSingletonSDMBase_pinstanceS_UI3DSceneManager;

struct BSLight
{
    void* pVtable;                    // 0x00
    volatile long uiRefCount;         // 0x08
    uint32_t uiPad0c;                 // 0x0c
    float fLODDimmer;                 // 0x10
    float fLuminance;                 // 0x14
    uint32_t usFrustumCull;           // 0x18
    uint32_t uiPad1c;                 // 0x1c
    float kGoboProjection[16];        // 0x20
    float kShapeRotation[9];          // 0x60
    uint32_t uiPad84[3];              // 0x84
    float bPointPosition[3];          // 0x90
    uint32_t uiPad9c;                 // 0x9c
    float fCenterAndHalfExtents[6];   // 0xa0
    NiPointer<NiLight> spLight;       // 0xb8
};

class MenuLight
{
public:
    NiColor Color;             // 0x00
    NiPoint3 Location;         // 0x0c
    float fRadius;             // 0x18
    float fDimmerValue;        // 0x1c
    NiPointer<BSLight> spLight;   // 0x20
    MenuLight* pNext;          // 0x28
    NiNode* pNode;             // 0x30
    bool bAttachedToNode;      // 0x38

    void AttachLightsToNode(NiNode* apNode);
};

void MenuLight::AttachLightsToNode(NiNode* apNode)
{
    if (pNext)
        pNext->AttachLightsToNode(apNode);

    if (spLight.pObject && apNode)
    {
        NiNode* pParent;
        if (bAttachedToNode && pNode)
            pParent = pNode;
        else
            pParent = BSTSingletonSDMBase_pinstanceS_UI3DSceneManager->pShadowNode;

        pParent->DetachChild(spLight.pObject->spLight.pObject);
        apNode->AttachChild(spLight.pObject->spLight.pObject, true);
        pNode = apNode;
        bAttachedToNode = true;
    }
}
}   // namespace ns_MenuLight_AttachLightsToNode

// @f4 0x1412b76a0  game/interface/UI3DSceneManager.cpp:731
// src: PC_PDB_2019 0x1412b76a0 (declaration types; members are read and written at byte offsets)

extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t MemoryManager_Instance_uiinitFence[];
void MenuLight_DeleteChildren(uint8_t*);
void MemoryManager_Deallocate(uint8_t*, uint8_t*, bool);
void MemoryManager_UpdateInitState(uint8_t*, uint8_t*);

void MenuLight_DeleteChildren(uint8_t* self)
{
    uint64_t v0;
    uint64_t t0;
    uint64_t t1;
    int32_t interlockedDecrement;
    if ((*(uint64_t *)&((fields::MenuLight *)self)->pNext != (uint64_t)0)) {
        MenuLight_DeleteChildren((uint8_t*)*(uint64_t *)&((fields::MenuLight *)self)->pNext);
    }
    t0 = *(uint64_t *)&((fields::MenuLight *)self)->pNext;
    if ((t0 != (uint64_t)0)) {
        t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x20);
        if ((t1 != (uint64_t)0)) {
            interlockedDecrement = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t1 + 0x8));
            if ((interlockedDecrement == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t1) + 0x8))();
            }
        }
        if ((*(uint32_t*)MemoryManager_Instance_uiinitFence != 2)) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, (uint8_t*)t0, false);
        v0 = t0;
    } else {
        v0 = (uint64_t)0;
    }
    *(uint64_t *)&((fields::MenuLight *)self)->pNext = (uint64_t)0;
}

// @f4 0x1412b7720  game/interface/UI3DSceneManager.cpp:720
namespace ns_MenuLight_SetLast {
struct MenuLight
{
    uint8_t unknown000[0x28];
    void* pNext;
    void SetLast(MenuLight* child);
};

void MenuLight::SetLast(MenuLight* apNext)
{
    void* previous = pNext;
    if (previous)
        ((MenuLight*)previous)->SetLast(apNext);
    pNext = apNext;
}
}   // namespace ns_MenuLight_SetLast

// @f4 0x1412b77d0  bscore/bstarrayalg.h:197
namespace ns_Find_NiPointer_ImageSpaceModifierInstance_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_NiPointer_ImageSpaceModifierInstance_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_NiPointer_ImageSpaceModifierInstance_ArrayEqualFunctor

// @f4 0x1412b7820  bscore/bstarrayalg.h:220
namespace ns_Find_NiPointer_ImageSpaceModifierInstance_BSTArray {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_NiPointer_ImageSpaceModifierInstance_BSTArray(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_NiPointer_ImageSpaceModifierInstance_BSTArray

// @f4 0x1412b7870  bscore/BSTArray.inl:43
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_MenuLight_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_MenuLight_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x1412b7890  bscore/BSTArray.inl:43
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_NiPointer_ImageSpaceModifierInstance_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_NiPointer_ImageSpaceModifierInstance_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x1412b78b0  bscore/BSTArray.inl:43
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_INTERFACE_LIGHT_SCHEME_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_INTERFACE_LIGHT_SCHEME_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x1412b7940  bscore/BSTArray.inl:155
namespace ns_BSTArray_MenuLight_BSTArrayHeapAllocator_dtor {
struct MenuLight;  // MenuLight
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<MenuLight*, BSTArrayHeapAllocator>
struct MenuLightPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_MenuLight_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void MenuLightPtrArray::BSTArray_MenuLight_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_MenuLight_BSTArrayHeapAllocator_dtor

// @f4 0x1412b7980  bscore/BSTArray.inl:155
namespace ns_BSTArray_NiPointer_ImageSpaceModifierInstance_BSTArrayHeapAllocator_dtor {
struct Elem { RefBase* obj; };

struct ScrapArr {
    Elem* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_NiPointer_ImageSpaceModifierInstance_BSTArrayHeapAllocator_dtor();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr::BSTArray_NiPointer_ImageSpaceModifierInstance_BSTArrayHeapAllocator_dtor() {
    Elem* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        BSTArrayHeapAllocator_Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(&size);
    BSTArrayHeapAllocator_dtor();
}
}   // namespace ns_BSTArray_NiPointer_ImageSpaceModifierInstance_BSTArrayHeapAllocator_dtor

// @f4 0x1412b79f0  bscore/BSTArray.inl:155
namespace ns_BSTArray_INTERFACE_LIGHT_SCHEME_BSTArrayHeapAllocator_dtor {
struct INTERFACE_LIGHT_SCHEME;  // INTERFACE_LIGHT_SCHEME
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<INTERFACE_LIGHT_SCHEME, BSTArrayHeapAllocator>
struct INTERFACE_LIGHT_SCHEMEArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_INTERFACE_LIGHT_SCHEME_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void INTERFACE_LIGHT_SCHEMEArray::BSTArray_INTERFACE_LIGHT_SCHEME_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_INTERFACE_LIGHT_SCHEME_BSTArrayHeapAllocator_dtor

// @f4 0x1412b7b10
namespace ns_NiPointer_ImageSpaceModifierInstance_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* NiPointer_ImageSpaceModifierInstance_scalar_deleting_dtor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_NiPointer_ImageSpaceModifierInstance_scalar_deleting_dtor

// @f4 0x1412b7b80
namespace ns_MenuLight_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct MenuLight
{
	char pad00[0x20];
	NiRefObject* spLight;
};


MenuLight* MenuLight_scalar_deleting_dtor(MenuLight* apThis, unsigned int auiFlags)
{
	if (NiRefObject* p20 = apThis->spLight)
	{
		if (_InterlockedDecrement(&p20->m_uiRefCount) == 0)
			p20->DeleteThis();
	}
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_MenuLight_scalar_deleting_dtor

// @f4 0x1412b7d40  bscore/BSTArray.inl:1188
namespace ns_BSTArray_MenuLight_BSTArrayHeapAllocator_Clear {
struct MenuLight;  // MenuLight

// BSTArray<MenuLight*, BSTArrayHeapAllocator>
struct MenuLightPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void MenuLightPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_MenuLight_BSTArrayHeapAllocator_Clear

// @f4 0x1412b7d70  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_ImageSpaceModifierInstance {
struct Elem8 {
    RefBase* obj;
};
struct Elem16 {
    RefBase* obj;
    uint64_t unk08;
};

struct ScrapArr {
    Elem8* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArray_Clear_ImageSpaceModifierInstance(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr::BSTArray_Clear_ImageSpaceModifierInstance(bool abFreeMemory) {
    Elem8* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (abFreeMemory) {
            BSTArrayHeapAllocator_Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_ImageSpaceModifierInstance

// @f4 0x1412b7df0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_INTERFACE_LIGHT_SCHEME_BSTArrayHeapAllocator_Clear {
struct INTERFACE_LIGHT_SCHEME;  // INTERFACE_LIGHT_SCHEME

// BSTArray<INTERFACE_LIGHT_SCHEME, BSTArrayHeapAllocator>
struct INTERFACE_LIGHT_SCHEMEArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void INTERFACE_LIGHT_SCHEMEArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_INTERFACE_LIGHT_SCHEME_BSTArrayHeapAllocator_Clear

// @f4 0x1412b7e40  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_ImageSpaceModifierInstance {
struct NiRefObject
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long m_uiRefCount;
};

void BSTArray_DestructItems_ImageSpaceModifierInstance(NiRefObject*** apThis, unsigned int aiStartIndex, unsigned int aiCount)
{
	NiRefObject** ppEntry = *apThis + aiStartIndex;
	for (unsigned int i = 0; i < aiCount; ++i)
	{
		NiRefObject* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->m_uiRefCount))
			pObject->DeleteThis();
	}
}
}   // namespace ns_BSTArray_DestructItems_ImageSpaceModifierInstance

// @f4 0x1412b7ef0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_ImageSpaceModifierInstance {
struct NiPointerImageSpaceModifierInstance;  // NiPointer<ImageSpaceModifierInstance>

// BSTArray<NiPointer<ImageSpaceModifierInstance>, BSTArrayHeapAllocator>
struct NiPointerImageSpaceModifierInstanceArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void NiPointerImageSpaceModifierInstanceArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 8  /* sizeof(NiPointer<ImageSpaceModifierInstance>) */);
}
}   // namespace ns_BSTArray_MoveItems_ImageSpaceModifierInstance

// @f4 0x1412b7f20  bscore/BSTArray.inl:1478
namespace ns_BSTArray_INTERFACE_LIGHT_SCHEME_BSTArrayHeapAllocator_MoveItems {
struct INTERFACE_LIGHT_SCHEME;  // INTERFACE_LIGHT_SCHEME

// BSTArray<INTERFACE_LIGHT_SCHEME, BSTArrayHeapAllocator>
struct INTERFACE_LIGHT_SCHEMEArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void INTERFACE_LIGHT_SCHEMEArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 4  /* sizeof(INTERFACE_LIGHT_SCHEME) */);
}
}   // namespace ns_BSTArray_INTERFACE_LIGHT_SCHEME_BSTArrayHeapAllocator_MoveItems

// @f4 0x1412b7fa0  bscore/BSTArray.inl:1040
namespace ns_BSTArray_Remove_ImageSpaceModifierInstance {
extern "C" long _InterlockedDecrement(long volatile* value);


template <class T, class Allocator> class BSTArray;
template <> class BSTArray<NiPointer<ImageSpaceModifierInstance>, BSTArrayHeapAllocator>
    : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Remove(unsigned int aiIndex, unsigned int aiHowMany);
};

// src: PC_PDB_2019 0x1412b7fa0
void BSTArray<NiPointer<ImageSpaceModifierInstance>, BSTArrayHeapAllocator>::Remove(unsigned int aiIndex, unsigned int aiHowMany)
{
    typedef NiPointer<ImageSpaceModifierInstance> Item;
    if (aiHowMany == size) {
        Item* item = static_cast<Item*>(data);
        if (item) {
            const unsigned total = size;
            for (unsigned i = 0; i < total; ++i)
                item[i].~Item();
            size = 0;
        }
    } else {
        Item* item = static_cast<Item*>(data) + aiIndex;
        if (aiHowMany) {
            size_t count = aiHowMany;
            do {
                item->~Item();
                ++item;
            } while (--count);
        }
        MoveItems(data, aiIndex, aiIndex + aiHowMany, size - aiIndex - aiHowMany, sizeof(Item));
        size -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_Remove_ImageSpaceModifierInstance

// @f4 0x1412b8080  bscore/BSTArray.inl:1040
void BSTArray_INTERFACE_LIGHT_SCHEME_BSTArrayHeapAllocator_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 4);
        array->elements.size -= count;
    }
}

// @f4 0x1412b80e0  bscore/BSTArray.inl:1076
namespace ns_BSTArray_INTERFACE_LIGHT_SCHEME_BSTArrayHeapAllocator_RemoveAt {
// Stand-in: its values are not used here.
enum INTERFACE_LIGHT_SCHEME {
};

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // Destroys count elements from index and closes the gap.
    void Remove(uint32_t index, uint32_t count)
    {
        T* items = static_cast<T*>(this->data);
        if (count == size) {
            if (items) {
                for (uint32_t i = 0; i < size; ++i) {
                    items[i].~T();
                }
                size = 0;
            }
        } else {
            for (uint32_t i = 0; i < count; ++i) {
                items[index + i].~T();
            }
            MoveItems(items, index, index + count, size - index - count, sizeof(T));
            size -= count;
        }
    }

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x1412b80e0
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> aWhere)
{
    uint32_t index = IndexOf(aWhere);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<INTERFACE_LIGHT_SCHEME> BSTArray<INTERFACE_LIGHT_SCHEME, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<INTERFACE_LIGHT_SCHEME>);
}   // namespace ns_BSTArray_INTERFACE_LIGHT_SCHEME_BSTArrayHeapAllocator_RemoveAt

// @f4 0x1412b8180  bscore/BSTArray.inl:380
namespace ns_BSTArray_MenuLight_BSTArrayHeapAllocator_SetSize {
struct PointerStorage
{
    void** entries;
    uint32_t capacity;
};

bool BSTArrayHeapAllocator_Allocate(PointerStorage* storage, uint32_t capacity, uint32_t entrySize);
bool BSTArrayHeapAllocator_Reallocate(PointerStorage* storage, uint32_t capacity, uint32_t count,
                   uint32_t firstMovedEntry, uint32_t firstNewEntry, uint32_t entrySize);

struct PointerArray
{
    PointerStorage storage;
    uint32_t count;

    void Clear()
    {
        if (storage.entries)
            count = 0;
    }

    bool BSTArray_MenuLight_BSTArrayHeapAllocator_SetSize(uint32_t newCount);
};

bool PointerArray::BSTArray_MenuLight_BSTArrayHeapAllocator_SetSize(uint32_t aiNewSize)
{
    bool resized = true;
    if (aiNewSize == 0)
    {
        Clear();
    }
    else if (aiNewSize == count)
    {
        resized = aiNewSize == count;
    }
    else if (aiNewSize > storage.capacity)
    {
        resized = storage.capacity == 0
            ? BSTArrayHeapAllocator_Allocate(&storage, aiNewSize, sizeof(void*))
            : BSTArrayHeapAllocator_Reallocate(&storage, aiNewSize, count, 0, 0, sizeof(void*));
    }

    if (resized)
        count = aiNewSize;
    return resized;
}
}   // namespace ns_BSTArray_MenuLight_BSTArrayHeapAllocator_SetSize

// @f4 0x142acf9d0  game/interface/UI3DSceneManager.cpp:40
namespace ns_init_UI3DSceneManager_fBookLightDimmerValue {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting UI3DSceneManager_fBookLightDimmerValue;
void DestroyINISetting_fBookLightDimmerValue_Interface();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fBookLightDimmerValue:Interface"
void InitINISetting_fBookLightDimmerValue_Interface()
{
    INISettingCollection::Register(&UI3DSceneManager_fBookLightDimmerValue, 1.75f);
    atexit_atonexit(DestroyINISetting_fBookLightDimmerValue_Interface);
}
}   // namespace ns_init_UI3DSceneManager_fBookLightDimmerValue

// @f4 0x142acfa40  game/interface/UI3DSceneManager.cpp:39
namespace ns_init_UI3DSceneManager_fBookLightRadius {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting UI3DSceneManager_fBookLightRadius;
void DestroyINISetting_fBookLightRadius_Interface();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fBookLightRadius:Interface"
void InitINISetting_fBookLightRadius_Interface()
{
    INISettingCollection::Register(&UI3DSceneManager_fBookLightRadius, 400.0f);
    atexit_atonexit(DestroyINISetting_fBookLightRadius_Interface);
}
}   // namespace ns_init_UI3DSceneManager_fBookLightRadius

// @f4 0x142acfab0  game/interface/UI3DSceneManager.cpp:33
namespace ns_init_UI3DSceneManager_fBookLightX {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting UI3DSceneManager_fBookLightX;
void DestroyINISetting_fBookLightX_Interface();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fBookLightX:Interface"
void InitINISetting_fBookLightX_Interface()
{
    INISettingCollection::Register(&UI3DSceneManager_fBookLightX, 100.0f);
    atexit_atonexit(DestroyINISetting_fBookLightX_Interface);
}
}   // namespace ns_init_UI3DSceneManager_fBookLightX

// @f4 0x142acfb20  game/interface/UI3DSceneManager.cpp:34
namespace ns_init_UI3DSceneManager_fBookLightY {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting UI3DSceneManager_fBookLightY;
void DestroyINISetting_fBookLightY_Interface();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fBookLightY:Interface"
void InitINISetting_fBookLightY_Interface()
{
    INISettingCollection::Register(&UI3DSceneManager_fBookLightY, 350.0f);
    atexit_atonexit(DestroyINISetting_fBookLightY_Interface);
}
}   // namespace ns_init_UI3DSceneManager_fBookLightY

// @f4 0x142acfb90  game/interface/UI3DSceneManager.cpp:35
namespace ns_init_UI3DSceneManager_fBookLightZ {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting UI3DSceneManager_fBookLightZ;
void DestroyINISetting_fBookLightZ_Interface();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fBookLightZ:Interface"
void InitINISetting_fBookLightZ_Interface()
{
    INISettingCollection::Register(&UI3DSceneManager_fBookLightZ, 100.0f);
    atexit_atonexit(DestroyINISetting_fBookLightZ_Interface);
}
}   // namespace ns_init_UI3DSceneManager_fBookLightZ

// @f4 0x142bf57c0


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* UI3DSceneManager_fBookLight2DiffuseColorB;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fBookLight2DiffuseColorB:Interface" (the key of the setting at UI3DSceneManager_fBookLight2DiffuseColorB)
void DestroyINISetting_fBookLight2DiffuseColorB_Interface()
{
	UI3DSceneManager_fBookLight2DiffuseColorB = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&UI3DSceneManager_fBookLight2DiffuseColorB));
	Setting_dtor(&UI3DSceneManager_fBookLight2DiffuseColorB);
}

// @f4 0x142bf5800


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* UI3DSceneManager_fBookLight2DiffuseColorG;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fBookLight2DiffuseColorG:Interface" (the key of the setting at UI3DSceneManager_fBookLight2DiffuseColorG)
void DestroyINISetting_fBookLight2DiffuseColorG_Interface()
{
	UI3DSceneManager_fBookLight2DiffuseColorG = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&UI3DSceneManager_fBookLight2DiffuseColorG));
	Setting_dtor(&UI3DSceneManager_fBookLight2DiffuseColorG);
}

// @f4 0x142bf5840
namespace ns_atexit_UI3DSceneManager_fBookLight2DiffuseColorR {
extern "C" {
extern uint64_t UI3DSceneManager_fBookLight2DiffuseColorR;
extern void** SettingT_INISettingCollection_pCollection;
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* obj);
}

template <class T> class SettingT {
public:
    virtual void Unk0() {}
};
template class SettingT<INISettingCollection>;

// atexit_UI3DSceneManager_fBookLight2DiffuseColorR: initialize the global INI setting object.
void atexit_UI3DSceneManager_fBookLight2DiffuseColorR()
{
    SettingT<INISettingCollection> obj;
    UI3DSceneManager_fBookLight2DiffuseColorR = *(uint64_t*)&obj;
    SettingT_INISettingCollection_InitCollection();
    void** reg = SettingT_INISettingCollection_pCollection;
    void** vt = (void**)reg[0];
    ((void(__fastcall*)(void*, void*))vt[2])(reg, &UI3DSceneManager_fBookLight2DiffuseColorR);
    Setting_dtor(&UI3DSceneManager_fBookLight2DiffuseColorR);
}
}   // namespace ns_atexit_UI3DSceneManager_fBookLight2DiffuseColorR

// @f4 0x142bf5880


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* UI3DSceneManager_fBookLight2DimmerValue;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fBookLight2DimmerValue:Interface" (the key of the setting at UI3DSceneManager_fBookLight2DimmerValue)
void DestroyINISetting_fBookLight2DimmerValue_Interface()
{
	UI3DSceneManager_fBookLight2DimmerValue = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&UI3DSceneManager_fBookLight2DimmerValue));
	Setting_dtor(&UI3DSceneManager_fBookLight2DimmerValue);
}

// @f4 0x142bf58c0


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* UI3DSceneManager_fBookLight2Radius;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fBookLight2Radius:Interface" (the key of the setting at UI3DSceneManager_fBookLight2Radius)
void DestroyINISetting_fBookLight2Radius_Interface()
{
	UI3DSceneManager_fBookLight2Radius = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&UI3DSceneManager_fBookLight2Radius));
	Setting_dtor(&UI3DSceneManager_fBookLight2Radius);
}

// @f4 0x142bf5900


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* UI3DSceneManager_fBookLight2X;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fBookLight2X:Interface" (the key of the setting at UI3DSceneManager_fBookLight2X)
void DestroyINISetting_fBookLight2X_Interface()
{
	UI3DSceneManager_fBookLight2X = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&UI3DSceneManager_fBookLight2X));
	Setting_dtor(&UI3DSceneManager_fBookLight2X);
}

// @f4 0x142bf5940


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* UI3DSceneManager_fBookLight2Y;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fBookLight2Y:Interface" (the key of the setting at UI3DSceneManager_fBookLight2Y)
void DestroyINISetting_fBookLight2Y_Interface()
{
	UI3DSceneManager_fBookLight2Y = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&UI3DSceneManager_fBookLight2Y));
	Setting_dtor(&UI3DSceneManager_fBookLight2Y);
}

// @f4 0x142bf5980


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* UI3DSceneManager_fBookLight2Z;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fBookLight2Z:Interface" (the key of the setting at UI3DSceneManager_fBookLight2Z)
void DestroyINISetting_fBookLight2Z_Interface()
{
	UI3DSceneManager_fBookLight2Z = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&UI3DSceneManager_fBookLight2Z));
	Setting_dtor(&UI3DSceneManager_fBookLight2Z);
}

// @f4 0x142bf59c0


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* UI3DSceneManager_fBookLightDiffuseColorB;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fBookLightDiffuseColorB:Interface" (the key of the setting at UI3DSceneManager_fBookLightDiffuseColorB)
void DestroyINISetting_fBookLightDiffuseColorB_Interface()
{
	UI3DSceneManager_fBookLightDiffuseColorB = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&UI3DSceneManager_fBookLightDiffuseColorB));
	Setting_dtor(&UI3DSceneManager_fBookLightDiffuseColorB);
}

// @f4 0x142bf5a00


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* UI3DSceneManager_fBookLightDiffuseColorG;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fBookLightDiffuseColorG:Interface" (the key of the setting at UI3DSceneManager_fBookLightDiffuseColorG)
void DestroyINISetting_fBookLightDiffuseColorG_Interface()
{
	UI3DSceneManager_fBookLightDiffuseColorG = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&UI3DSceneManager_fBookLightDiffuseColorG));
	Setting_dtor(&UI3DSceneManager_fBookLightDiffuseColorG);
}

// @f4 0x142bf5a40


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* UI3DSceneManager_fBookLightDiffuseColorR;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fBookLightDiffuseColorR:Interface" (the key of the setting at UI3DSceneManager_fBookLightDiffuseColorR)
void DestroyINISetting_fBookLightDiffuseColorR_Interface()
{
	UI3DSceneManager_fBookLightDiffuseColorR = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&UI3DSceneManager_fBookLightDiffuseColorR));
	Setting_dtor(&UI3DSceneManager_fBookLightDiffuseColorR);
}

// @f4 0x142bf5a80


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* UI3DSceneManager_fBookLightDimmerValue;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fBookLightDimmerValue:Interface" (the key of the setting at UI3DSceneManager_fBookLightDimmerValue)
void DestroyINISetting_fBookLightDimmerValue_Interface()
{
	UI3DSceneManager_fBookLightDimmerValue = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&UI3DSceneManager_fBookLightDimmerValue));
	Setting_dtor(&UI3DSceneManager_fBookLightDimmerValue);
}

// @f4 0x142bf5ac0


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* UI3DSceneManager_fBookLightRadius;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fBookLightRadius:Interface" (the key of the setting at UI3DSceneManager_fBookLightRadius)
void DestroyINISetting_fBookLightRadius_Interface()
{
	UI3DSceneManager_fBookLightRadius = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&UI3DSceneManager_fBookLightRadius));
	Setting_dtor(&UI3DSceneManager_fBookLightRadius);
}

// @f4 0x142bf5b00


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* UI3DSceneManager_fBookLightX;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fBookLightX:Interface" (the key of the setting at UI3DSceneManager_fBookLightX)
void DestroyINISetting_fBookLightX_Interface()
{
	UI3DSceneManager_fBookLightX = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&UI3DSceneManager_fBookLightX));
	Setting_dtor(&UI3DSceneManager_fBookLightX);
}

// @f4 0x142bf5b40


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* UI3DSceneManager_fBookLightY;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fBookLightY:Interface" (the key of the setting at UI3DSceneManager_fBookLightY)
void DestroyINISetting_fBookLightY_Interface()
{
	UI3DSceneManager_fBookLightY = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&UI3DSceneManager_fBookLightY));
	Setting_dtor(&UI3DSceneManager_fBookLightY);
}

// @f4 0x142bf5b80


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* UI3DSceneManager_fBookLightZ;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fBookLightZ:Interface" (the key of the setting at UI3DSceneManager_fBookLightZ)
void DestroyINISetting_fBookLightZ_Interface()
{
	UI3DSceneManager_fBookLightZ = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&UI3DSceneManager_fBookLightZ));
	Setting_dtor(&UI3DSceneManager_fBookLightZ);
}
