// Functions of bsshader/BSShadowLight in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <stdint.h>
#include <emmintrin.h>
#include "shared/NiFrustum.h"
#include "NiPointer.h"
#include "NiAVObject.h"
#include "types/NiCamera.h"
#include "types/BSCullingProcess.h"
#include "types/BSLight.h"
#include "types/NiAccumulator.h"
#include "types/BSShadowLight.h"

// @f4 0x1428c9200  bsshader/BSShadowLight.cpp:60
namespace ns_BSShadowLight_ctor {
class BSTArrayHeapAllocator_ctor_ : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_ctor_() throw();
};

struct BSTArrayBase_ctor_ : public BSTArrayBase
{
    BSTArrayBase_ctor_() throw();
};

template <class T>
class LocalBSTArray : public BSTArrayHeapAllocator_ctor_, public BSTArrayBase_ctor_
{
public:
    LocalBSTArray() throw() {}
};

extern float fShadowBiasScale_uValue_str;

class BSShadowLightBase_BSLight_ctor
{
public:
    BSShadowLightBase_BSLight_ctor() throw();
    virtual void Slot0();
    char pad08[0x190 - 0x8];
    uint32_t field190;                  // 0x190
};

#pragma pack(push, 1)
class BSShadowLight : public BSShadowLightBase_BSLight_ctor
{
public:
    BSShadowLight() throw();
    virtual void Slot0();

    LocalBSTArray<void*> arrayA;   // 0x198
    uint32_t uiMaskIndex;                  // 0x1b0
    uint32_t uiAccumulationIndex;                  // 0x1b4
    LocalBSTArray<void*> arrayB;   // 0x1b8
    float fShadowBias;                     // 0x1d0
    uint8_t bVolumetricLight;                   // 0x1d4
    char pad1d5[3];
    uint32_t fVolumetricLightIntensity;                  // 0x1d8
    uint8_t bIsGodrayEmitter;                   // 0x1dc
    char pad1dd[3];
    float fGodrayIntensity;                     // 0x1e0
    float fGodrayNearClipDistance;                     // 0x1e4
    uint32_t uiGodrayGridResolution;                  // 0x1e8
    uint64_t field1ec;                  // 0x1ec
    uint64_t field1f4;                  // 0x1f4
};
#pragma pack(pop)

BSShadowLight::BSShadowLight() throw() : uiAccumulationIndex(0)
{
    fVolumetricLightIntensity = 0;
    field1ec = 0;
    field1f4 = 0;
    field190 = 0;
    bIsGodrayEmitter = 0;
    uiMaskIndex = 0xff;
    fGodrayIntensity = 1.0f;
    fGodrayNearClipDistance = -1.0f;
    uiGodrayGridResolution = 1;
    fShadowBias = fShadowBiasScale_uValue_str;
    bVolumetricLight = 0;
}
}   // namespace ns_BSShadowLight_ctor

// @f4 0x1428c92e0  bsshader/BSShadowLight.cpp:84
namespace ns_BSShadowLight_dtor {
void BSTArrayBase_dtor(BSTArrayBase* base) throw();
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator) throw();

// An object shared through a reference count; the second virtual function destroys it.
class NiRefObject {
public:
    virtual void Unk00() throw();
    virtual void DeleteThis() throw();

    void DecRef() throw()
    {
        long count = _InterlockedDecrement(&refCount);
        if (IsZero(count)) {
            DeleteThis();
        }
    }

    volatile long refCount;

private:
    static bool IsZero(const long& count) throw() { return count == 0; }
};

// Holds one reference to a counted object.
struct CountedPointer {
    ~CountedPointer() throw()
    {
        if (object) {
            object->DecRef();
        }
    }

    NiRefObject* object;
};

struct HeapBlock : BSTArrayHeapAllocator {
    ~HeapBlock() throw() { BSTArrayHeapAllocator_dtor(this); }
};

struct ElementCount : BSTArrayBase {
    ~ElementCount() throw() { BSTArrayBase_dtor(this); }
};

// An array of counted pointers that lets go of them when it is destroyed.
struct CountedPointerArray : HeapBlock, ElementCount {
    __forceinline ~CountedPointerArray() throw()
    {
        if (data) {
            CountedPointer* items = static_cast<CountedPointer*>(data);
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~CountedPointer();
            }
            Deallocate();
            size = 0;
        }
    }
};

struct ShadowData;
void BSTArray_BSShadowLight_ShadowMapData_BSTArrayHeapAllocator_dtor(ShadowData* data) throw();

// Shadow bookkeeping that is torn down by the engine's own code.
struct ShadowData {
    ~ShadowData() throw() { BSTArray_BSShadowLight_ShadowMapData_BSTArrayHeapAllocator_dtor(this); }

    uint64_t storage[4];
};

class BSLight;
void BSLight_dtor(BSLight* light) throw();

// src: RTTI
class __declspec(novtable) BSLight {
public:
    virtual ~BSLight() throw() { BSLight_dtor(this); }

    uint64_t unk08;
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
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t spLight_m_pObject;
    uint64_t lFadeNodeList_m_pkHead;
    uint64_t lFadeNodeList_m_pkTail;
    uint64_t unkD0;
    uint64_t lFadeNodeList_pFence;
    uint64_t unkE0;
    uint64_t kGeomListFence;
    uint64_t kMultiboundRooms_pBuffer;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t kPortals_pBuffer;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t kProcessedNodes_pBuffer;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t pPortalGraph;
    uint64_t pCullingProcess;
    uint64_t spGeometry_m_pObject;
    uint64_t spCamera_m_pObject;
    uint64_t spGoboTexture_m_pObject;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t pLensFlare;
    uint64_t unk190;
};

// src: RTTI
class BSShadowLight : public BSLight {
public:
    virtual ~BSShadowLight() throw();

    ShadowData shadowData;
    CountedPointerArray shadowMaps;
};

BSShadowLight::~BSShadowLight() throw()
{
}
}   // namespace ns_BSShadowLight_dtor

// @f4 0x1428c9390  bsshader/BSShadowLight.cpp:42
namespace ns_BSShadowLight_ShadowMapData_ctor {
namespace DirectX {
struct __declspec(align(16)) XMFLOAT4X4A {float m[4][4];};
}
class NiPlane {public:NiPoint3 m_kNormal;float m_fConstant;NiPlane();};
class NiFrustumPlanes {
public:
    NiPlane m_akCullingPlanes[6];
    unsigned int m_uiActivePlanes,m_uiBasePlaneStates;
    unsigned int m_Pad[2];
    NiFrustumPlanes():m_uiActivePlanes(0x3f),m_uiBasePlaneStates(0x3f) {}
};
template<class T> class NiPointer {T* ptr;public:NiPointer():ptr(0) {}};
template<class T> class NiRect {public:T left,right,top,bottom;NiRect(T l,T r,T t,T b):left(l),right(r),top(t),bottom(b) {}};
class BSShaderAccumulator;
namespace BSGraphics {class RenderTargetManager {public:unsigned int QShadowMapArrayDepthStencil();};}
extern BSGraphics::RenderTargetManager BSGraphics_gRenderTargetManager;
class BSShadowLight {
public:
    struct ShadowMapData {
        DirectX::XMFLOAT4X4A kProjection;
        NiPointer<NiCamera> spCamera;
        NiPointer<BSShaderAccumulator> spAccumulator;
        int iShadowMap,iShadowMapIndex;
        NiFrustumPlanes kClipPlanes;
        float fUnitsPerTexel;
        int iUnitsPerTexel;
        NiRect<unsigned int> kShadowMapRect;
        BSCullingProcess* pCullingProcess;
        bool bVisible,bClearRenderTarget,bResolveRenderTarget;
        ShadowMapData();
    };
};
// src: PC_PDB_2019 0x1428c9390
BSShadowLight::ShadowMapData::ShadowMapData()
    :fUnitsPerTexel(0),iUnitsPerTexel(0),kShadowMapRect(0,0,0,0),pCullingProcess(0),bVisible(false),bClearRenderTarget(false),bResolveRenderTarget(false) {
    iShadowMap=BSGraphics_gRenderTargetManager.QShadowMapArrayDepthStencil();
    iShadowMapIndex=0;
}
}   // namespace ns_BSShadowLight_ShadowMapData_ctor

// @f4 0x1428c9460  bsshader/BSShadowLight.cpp:264
namespace ns_BSShadowLight_SetShadowMapCount {
// src: PC_PDB_2019 0x1428c9460 (function name, parameter name)
// src: PDB 1.10.155 (class, member and method names, layouts)


class BSShaderAccumulator : public NiRefObject
{
};


// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: element access, SetSize)
template <class T, class BlockAllocator>
class BSTArray : public BlockAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) { return static_cast<T*>(data)[index]; }
    bool SetSize(uint32_t auiSize);
};


// src: PDB 1.10.155 (members, slot 11 SetShadowMapCount and its parameter)
class BSShadowLight : public BSLight
{
public:
    struct ShadowMapData
    {
        uint8_t unknown000[0x48];
        NiPointer<BSShaderAccumulator> spAccumulator;
        uint8_t unknown050[0x78];
        float fUnitsPerTexel;
        uint8_t unknown0cc[0x14];
        BSCullingProcess* pCullingProcess;
        uint8_t unknown0e8[0x1];
        bool bClearRenderTarget;
        bool bResolveRenderTarget;
        uint8_t unknown0eb[0x5];
    };

    virtual void SetShadowMapCount(unsigned int auiMapCount);

protected:
    unsigned int uiShadowMapCount;
    BSTArray<ShadowMapData, BSTArrayHeapAllocator> lShadowMapData;
    uint8_t unknown1b0[0x50];
};

// Sets how many shadow maps the light keeps. Growing the array readies each new map: its texel size, both render
// target flags set, no accumulator and no culling process yet. Shrinking only sizes the array down.
void BSShadowLight::SetShadowMapCount(unsigned int auiMapCount)
{
    if (auiMapCount > uiShadowMapCount)
    {
        lShadowMapData.SetSize(auiMapCount);
        for (unsigned int i = uiShadowMapCount; i < auiMapCount; ++i)
        {
            lShadowMapData[i].fUnitsPerTexel = 0.01f;
            lShadowMapData[i].bClearRenderTarget = true;
            lShadowMapData[i].bResolveRenderTarget = true;
            lShadowMapData[i].spAccumulator = 0;
            lShadowMapData[i].pCullingProcess = 0;
        }
    }
    else if (auiMapCount < uiShadowMapCount)
    {
        lShadowMapData.SetSize(auiMapCount);
    }
    uiShadowMapCount = auiMapCount;
}
}   // namespace ns_BSShadowLight_SetShadowMapCount

// @f4 0x1428c9800  bsshader/BSShadowLight.cpp:176
namespace ns_BSShadowLight_RenderShadowMap {
namespace DirectX {
struct __declspec(align(16)) XMFLOAT4X4A {
  float m[4][4];
};
} // namespace DirectX
class NiLight;
class BSLight : public NiRefObject {
public:
  virtual void SetLight(NiLight *);
  virtual unsigned GetPassExtraParam(unsigned) const;
  virtual void GetProjection(unsigned, DirectX::XMFLOAT4X4A &) const;
  void ComputeProjection(DirectX::XMFLOAT4X4A &, const NiCamera *,
                         const NiFrustum &, bool) const;

private:
  char lightState[0x190 - sizeof(NiRefObject)];
};
class BSShaderAccumulator : public NiAccumulator {
public:
  void SetShadowLight(BSLight *);
};
class BSShaderUtil {
public:
  static void RenderScene(NiCamera *, BSShaderAccumulator *, bool);
};
namespace BSGraphics {
enum SetRenderTargetMode { Clear = 0, Restore = 3 };
class Renderer {
public:
  void SetClearColor(float, float, float, float);
  void Flush();
  void RestorePreviousClearColor();
};
class State {
public:
  void SetCameraData(const NiCamera *, bool, float, float);
};
struct DepthStencilTargetProperties {
  unsigned uiWidth, uiHeight;
  char depthProperties[16];
};
struct RenderTargetProperties {
  char state[0x20];
};
class RenderTargetManager {
public:
  RenderTargetProperties pRenderTargetDataA[100];
  DepthStencilTargetProperties pDepthStencilTargetDataA[12];
  void SetCurrentRenderTarget(int, int, SetRenderTargetMode);
  void SetCurrentDepthStencilTarget(int, SetRenderTargetMode, int, bool);
  void SetCurrentViewportForceToRenderTargetDimensions();
};
} // namespace BSGraphics
extern BSGraphics::Renderer BSGraphics_gRenderer;
extern BSGraphics::State BSGraphics_gState;
extern BSGraphics::RenderTargetManager BSGraphics_gRenderTargetManager;
template <class T> struct NiRect {
  T m_left, m_right, m_top, m_bottom;
};
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  void Clear() {
    T *entry = static_cast<T *>(data);
    if (entry) {
      unsigned n = size;
      if (n) {
        size_t count = n;
        do {
          entry->~T();
          ++entry;
        } while (--count);
      }
      size = 0;
    }
  }
};
class BSShadowLight : public BSLight {
public:
  virtual bool GetIsShadowLight() const;
  virtual bool GetIsFrustumLight() const;
  virtual bool GetIsParabolicLight() const;
  struct ShadowMapData {
    DirectX::XMFLOAT4X4A kProjection;
    NiCamera *spCamera;
    BSShaderAccumulator *spAccumulator;
    int iShadowMap, iShadowMapIndex;
    char kClipPlanes[0x70];
    float fUnitsPerTexel;
    int iUnitsPerTexel;
    NiRect<unsigned> kShadowMapRect;
    BSCullingProcess *pCullingProcess;
  };
  unsigned uiShadowMapCount;
  BSTArray<ShadowMapData> lShadowMapData;
  unsigned uiMaskIndex;
  unsigned uiAccumulationIndex;
  BSTArray<NiPointer<NiAVObject>> kSceneAccumA;
  void RenderShadowMap(ShadowMapData &aData);
};
// src: PC_PDB_2019 0x1428c9800
void BSShadowLight::RenderShadowMap(ShadowMapData &aData) {
  kSceneAccumA.Clear();
  BSGraphics_gRenderer.SetClearColor(1, 1, 1, 1);
  BSGraphics_gState.SetCameraData(aData.spCamera, false, 0, 1);
  BSGraphics::RenderTargetManager &targets = BSGraphics_gRenderTargetManager;
  targets.SetCurrentRenderTarget(0, -1, BSGraphics::Restore);
  targets.SetCurrentDepthStencilTarget(aData.iShadowMap, BSGraphics::Clear,
                                       aData.iShadowMapIndex, false);
  targets.SetCurrentViewportForceToRenderTargetDimensions();
  BSGraphics_gRenderer.Flush();
  aData.pCullingProcess->SetAccumulator(aData.spAccumulator);
  BSShaderUtil::RenderScene(aData.spCamera, aData.spAccumulator, false);
  aData.spAccumulator->SetShadowLight(0);
  aData.pCullingProcess->SetAccumulator(0);
  BSGraphics_gRenderer.RestorePreviousClearColor();
  NiCamera *camera = aData.spCamera;
  NiFrustum kfrustum = camera->m_kViewFrustum;
  if (!GetIsParabolicLight()) {
    const BSGraphics::DepthStencilTargetProperties &props =
        targets.pDepthStencilTargetDataA[aData.iShadowMap];
    const NiRect<unsigned> &rect = aData.kShadowMapRect;
    unsigned surfaceWidth = props.uiWidth;
    unsigned viewWidth = rect.m_right - rect.m_left;
    float surfaceHeight = float(props.uiHeight);
    float height = (surfaceHeight / float(rect.m_top - rect.m_bottom)) *
                   (kfrustum.m_fTop - kfrustum.m_fBottom);
    float originalWidth = kfrustum.m_fRight - kfrustum.m_fLeft;
    float bottom = kfrustum.m_fBottom - rect.m_bottom * height / surfaceHeight;
    float width = (float(surfaceWidth) / float(viewWidth)) * originalWidth;
    kfrustum.m_fBottom = bottom;
    kfrustum.m_fTop = bottom + height;
    kfrustum.m_fRight = kfrustum.m_fLeft + width;
  }
  ComputeProjection(aData.kProjection, camera, kfrustum, GetIsParabolicLight());
}
}   // namespace ns_BSShadowLight_RenderShadowMap

// @f4 0x1428c9a90  bsshader/BSShadowLight.cpp:296
namespace ns_BSShadowLight_SetGodrayEmitter {
struct BSShadowLight {
    char m_pad_0x0[0x1dc];
    unsigned char bIsGodrayEmitter;
    void SetGodrayEmitter(bool v);
};

void BSShadowLight::SetGodrayEmitter(bool abIsEmitter) { bIsGodrayEmitter = abIsEmitter; }
}   // namespace ns_BSShadowLight_SetGodrayEmitter

// @f4 0x1428c9aa0  bsshader/BSShadowLight.cpp:301
uint32_t BSShadowLight_QIsGodrayEmitter(const void* self)
{
    return *(static_cast<const unsigned char*>(self) + 0x1dc);
}

// @f4 0x1428c9ab0  bsshader/BSShadowLight.cpp:306
void BSShadowLight_SetGodrayIntensity(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0x1e0) = value;
}

// @f4 0x1428c9ac0  bsshader/BSShadowLight.cpp:311
float BSShadowLight_QGodrayIntensity(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0x1e0);
}

// @f4 0x1428c9ad0  bsshader/BSShadowLight.cpp:316
void BSShadowLight_SetGodrayNearClipDistance(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0x1e4) = value;
}

// @f4 0x1428c9ae0  bsshader/BSShadowLight.cpp:321
float BSShadowLight_QGodrayNearClipDistance(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0x1e4);
}

// @f4 0x1428c9af0  bsshader/BSShadowLight.cpp:326
namespace ns_BSShadowLight_SetGodrayGridResolution {
struct BSShadowLight {
    char m_pad_0x0[0x1e8];
    int uiGodrayGridResolution;
    void SetGodrayGridResolution(unsigned int v);
};

void BSShadowLight::SetGodrayGridResolution(unsigned int auiGridResolution) { uiGodrayGridResolution = auiGridResolution; }
}   // namespace ns_BSShadowLight_SetGodrayGridResolution

// @f4 0x1428c9b00  bsshader/BSShadowLight.cpp:332
namespace ns_BSShadowLight_QGodrayGridResolution {
struct BSShadowLight {
    char m_pad_0x0[0x1e8];
    int uiGodrayGridResolution;
    int QGodrayGridResolution();
};

int BSShadowLight::QGodrayGridResolution() { return uiGodrayGridResolution; }
}   // namespace ns_BSShadowLight_QGodrayGridResolution

// @f4 0x1428c9b10  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BSShadowLight_lambda_f62cc7fc_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x1428c9b20  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSShadowLight_lambda_f62cc7fc_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_Streamer_RescheduleEntry_NiTexture(void* apList, void* apObject, unsigned int auiValue);

bool BSShadowLight_lambda_f62cc7fc_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiTexture(BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BSShadowLight_lambda_f62cc7fc_operator_call

// @f4 0x1428c9bb0  bsmain/BSQueuedResourceCollection.h:251
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool BSShadowLight_lambda_3e471345_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, handle);
    return true;
}

// @f4 0x1428c9bd0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSShadowLight_lambda_3e471345_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool BSShadowLight_lambda_3e471345_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
	return true;
}
}   // namespace ns_BSShadowLight_lambda_3e471345_helper_func_cdecl

// @f4 0x1428c9c00  bscore/BSTArray.inl:43
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_BSShadowLight_ShadowMapData_BSTArrayHeapAllocator_ctor(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}

// @f4 0x1428c9c20  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSShadowLight_ShadowMapData_BSTArrayHeapAllocator_dtor {
struct Object;
struct Object2;
struct Object3;
struct NiRefObject;
struct Object5;

struct Object
{
    Object2* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

struct Object3
{
    Object5* m0; // +0x0
    NiRefObject* m8; // +0x8
};

struct NiRefObject
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_Deallocate(Object*);
void BSTArrayHeapAllocator_dtor(Object*);

void BSTArray_BSShadowLight_ShadowMapData_BSTArrayHeapAllocator_dtor(Object* apArg1)
{
    Object3* value11 = (Object3*)apArg1->m0;
    if (apArg1->m0 != 0)
    {
        Object3* value9 = (Object3*)apArg1->m0;
        if (apArg1->m10 != 0)
        {
            void* value = &apArg1->m0->m40;
            int value2 = apArg1->m10;
            Object3* cur = (Object3*)value;
            unsigned __int64 cur2 = (unsigned int)value2;
            do
            {
                if (cur->m8 != 0)
                {
                    NiRefObject* value5 = cur->m8;
                    long count0 = _InterlockedDecrement((long*)&cur->m8->m8);
                    if (count0 == 0)
                    {
                        value5->vf1();
                    }
                }
                if (cur->m0 != 0)
                {
                    Object5* value7 = cur->m0;
                    if (_InterlockedDecrement((long*)&cur->m0->m8) == 0)
                    {
                        value7->vf1();
                    }
                }
                cur = (Object3*)((uint8_t*)cur + 0xf0);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value9 = cur;
        }
        BSTArrayHeapAllocator_Deallocate(apArg1);
        apArg1->m10 = 0;
        value11 = value9;
    }
    BSTArrayBase_dtor(&apArg1->m10);
    BSTArrayHeapAllocator_dtor(apArg1);
}
}   // namespace ns_BSTArray_BSShadowLight_ShadowMapData_BSTArrayHeapAllocator_dtor

// @f4 0x1428c9cb0
namespace ns_BSShadowLight_ShadowMapData_dtor {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// Owner of two reference-counted pointers at +0x40 and +0x48; what lies before them is not read here.
struct ShadowMapData
{
	void* m_unk00;  // 00
	void* m_unk08;  // 08
	void* m_unk10;  // 10
	void* m_unk18;  // 18
	void* m_unk20;  // 20
	void* m_unk28;  // 28
	void* m_unk30;  // 30
	void* m_unk38;  // 38
	NiPointer<NiRefObject> m_object40;  // 40
	NiPointer<NiRefObject> m_object48;  // 48

	void BSShadowLight_ShadowMapData_dtor();
};

// Releases the pointers at +0x48 and +0x40, last to first: a teardown of the two members.
void ShadowMapData::BSShadowLight_ShadowMapData_dtor()
{
	m_object48.Release();
	m_object40.Release();
}
}   // namespace ns_BSShadowLight_ShadowMapData_dtor

// @f4 0x1428c9d00
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);
void BSShadowLight_dtor(void*, int);

void* BSShadowLight_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSShadowLight_dtor(apArg1, apArg2);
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

// @f4 0x1428c9d60
namespace ns_BSShadowLight_ShadowMapData_scalar_deleting_dtor {
struct ShadowMapData;
struct BSShaderAccumulator;
struct NiCamera;

struct ShadowMapData
{
    uint8_t pad0[0x40];
    NiCamera* m40; // +0x40
    BSShaderAccumulator* m48; // +0x48
};

struct BSShaderAccumulator
{
    virtual void vf0();
    virtual void DeleteThis(int);
    int m_uiRefCount; // +0x8
};

struct NiCamera
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSShadowLight_ShadowMapData_scalar_deleting_dtor(ShadowMapData* apArg1, int apArg2)
{
    if (apArg1->m48 != 0)
    {
        BSShaderAccumulator* value = apArg1->m48;
        long count0 = _InterlockedDecrement((long*)&apArg1->m48->m_uiRefCount);
        if (count0 == 0)
        {
            value->DeleteThis(apArg2);
        }
    }
    if (apArg1->m40 != 0)
    {
        NiCamera* value2 = apArg1->m40;
        if (_InterlockedDecrement((long*)&apArg1->m40->m_uiRefCount) == 0)
        {
            value2->DeleteThis();
        }
    }
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSShadowLight_ShadowMapData_scalar_deleting_dtor

// @f4 0x1428c9f70  bscore/BSTArray.inl:1452
namespace ns_BSTArray_BSShadowLight_ShadowMapData_BSTArrayHeapAllocator_DestructItems {
class NiRefObject {
public:
    virtual ~NiRefObject() throw();
    virtual void DeleteThis() throw();
    long refCount;
};

template<class T>
class NiPointer {
public:
    ~NiPointer() throw() {
        T* object = ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            object->DeleteThis();
    }
private:
    T* ptr;
};

class BSShadowLight {
public:
    struct ShadowMapData {
        unsigned char beforeReferences[0x40];
        NiPointer<NiRefObject> firstReference;
        NiPointer<NiRefObject> secondReference;
        unsigned char afterReferences[0xa0];
    };
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x1428c9f70
void BSTArray<BSShadowLight::ShadowMapData, BSTArrayHeapAllocator>::DestructItems(
    unsigned aiStartIndex, unsigned aiCount) {
    BSShadowLight::ShadowMapData* next = static_cast<BSShadowLight::ShadowMapData*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~ShadowMapData();
}
}   // namespace ns_BSTArray_BSShadowLight_ShadowMapData_BSTArrayHeapAllocator_DestructItems

// @f4 0x1428c9fe0  bsshader/BSShadowLight.h:114


bool BSShadowLight::GetIsDirectionalLight() const
{
    return false;
}


// @f4 0x1428c9ff0  bsshader/BSShadowLight.h:122
class BSShadowLight;

bool BSShadowLight_GetIsDualParabolicLight(const BSShadowLight*)
{
    return false;
}

// @f4 0x1428ca000  bsshader/BSShadowLight.h:110


bool BSShadowLight::GetIsFrustumLight() const
{
    return false;
}


// @f4 0x1428ca010  bsshader/BSShadowLight.h:118
class BSShadowLight;

bool BSShadowLight_GetIsParabolicLight(const BSShadowLight*)
{
    return false;
}

// @f4 0x1428ca020  bsshader/BSShadowLight.h:106


bool BSShadowLight::GetIsShadowLight() const
{
    return true;
}


// @f4 0x1428ca030  bsshader/BSShadowLight.h:139
class BSShadowLight;

bool BSShadowLight_GetNeedsClipPlanes(const BSShadowLight*)
{
    return false;
}

// @f4 0x1428ca040  bsshader/BSShadowLight.h:135
namespace ns_BSShadowLight_GetPassExtraParam {
class BSShadowLight;

int BSShadowLight_GetPassExtraParam(const BSShadowLight*)
{
    return 0;
}
}   // namespace ns_BSShadowLight_GetPassExtraParam

// @f4 0x1428ca050  bsshader/BSShadowLight.h:166
struct BSShadowLight_GetProjection_Struct {
    uint8_t unk000[0x198];
    uint8_t* array;
};

extern "C" void BSShadowLight_GetProjection(BSShadowLight_GetProjection_Struct* self, uint32_t index, uint8_t* out)
{
    uint8_t* elem = self->array + static_cast<uint64_t>(index) * 0xF0;
    __m128 v0 = _mm_load_ps(reinterpret_cast<const float*>(elem));
    __m128 v1 = _mm_load_ps(reinterpret_cast<const float*>(elem + 0x10));
    __m128 v2 = _mm_load_ps(reinterpret_cast<const float*>(elem + 0x20));
    __m128 v3 = _mm_load_ps(reinterpret_cast<const float*>(elem + 0x30));
    _mm_store_ps(reinterpret_cast<float*>(out), v0);
    _mm_store_ps(reinterpret_cast<float*>(out + 0x10), v1);
    _mm_store_ps(reinterpret_cast<float*>(out + 0x20), v2);
    _mm_store_ps(reinterpret_cast<float*>(out + 0x30), v3);
}
