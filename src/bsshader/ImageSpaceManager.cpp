// Functions of bsshader/ImageSpaceManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include "Setting.h"
#include <string.h>
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiObject.h"
#include <new>
#include <type_traits>
#include <d3d11.h>
#include <xmmintrin.h>
#include "shared/BSTAtomicValue.h"
#include "shared/HandleOwner.h"
#include "shared/ShaderMacro.h"
#include "shared/ImageSpaceEffectParam.h"
#include "shared/ImageSpaceEffect.h"
#include "NiPoint2.h"
#include "shared/NiColorA.h"
#include "NiPointer.h"
#include "fields/BSImagespaceShaderRadialBlurHigh.h"
#include "fields/BSImagespaceShaderRadialBlurMedium.h"
#include "types/ImageSpaceBaseData.h"
#include "types/BSTriShape.h"
#include "types/BSReloadShaderI.h"
#include "types/ImageSpaceTexture.h"
#include "types/BSImagespaceShader.h"
#include "types/BSImagespaceShaderFullScreenColor.h"
#include "shared/NiTMallocInterface.h"
#include "enums/BSGraphics.h"

// @f4 0x1427d9950  bsshader/ImageSpaceManager.cpp:152
namespace ns_ImageSpaceManager_ctor {
extern "C" void* NiTArray_ImageSpaceEffect_NiTMallocInterface_ImageSpaceEffect_vftable;
extern "C" void* NiTPrimitiveArray_ImageSpaceEffect_vftable;
void* NiMalloc_uint64(uint64_t size);
void ImageSpaceBaseData_ctor(void* self);
void ImageSpaceLUTData_ctor(void* self);
void ImageSpaceManager_Initialize(void* self);

template <typename T>
struct NiRect {
    T m_left;
    T m_right;
    T m_top;
    T m_bottom;

    NiRect()
        : m_left(0)
        , m_right(0)
        , m_top(0)
        , m_bottom(0)
    {
    }
};

struct NiTArray {
    void* vftable;
    void* m_pBase;
    uint32_t m_usMaxSize;
    uint32_t m_usGrowBy;

    NiTArray()
    {
        vftable = &NiTArray_ImageSpaceEffect_NiTMallocInterface_ImageSpaceEffect_vftable;
        m_usMaxSize = 0xe8;
        m_usGrowBy = 0x10000;
        m_pBase = NiMalloc_uint64(0x740);
    }
};

struct NiTPrimitiveArray : NiTArray {
    NiTPrimitiveArray()
    {
        vftable = &NiTPrimitiveArray_ImageSpaceEffect_vftable;
    }
};

template <typename T>
struct NiPointer {
    T* m_pObject;

    NiPointer()
        : m_pObject(0)
    {
    }
};

struct NiColorA {
    float r;
    float g;
    float b;
    float a;

    NiColorA()
        : r(0.0f)
        , g(0.0f)
        , b(0.0f)
        , a(0.0f)
    {
    }
};

struct ImageSpaceData {
    uint8_t data[0xb0];

    ImageSpaceData()
    {
        ImageSpaceBaseData_ctor(this);
    }
};

struct ImageSpaceLUTData {
    uint8_t data[0x70];

    ImageSpaceLUTData()
    {
        ImageSpaceLUTData_ctor(this);
    }
};

class ImageSpaceManager {
public:
    NiRect<int32_t> ScissorRect;
    NiTPrimitiveArray pEffectList;
    NiPointer<void> spScreenTriShape;
    NiPointer<void> spScreenTriShapeColors;
    NiPointer<void> spDynamicScreenTriShape;
    NiPointer<void> spPartialScreenTriShape;
    bool bEnablePartialRender;
    int32_t iMainTarget;
    NiColorA kRefractionTint;
    const ImageSpaceBaseData* pBaseData;
    const ImageSpaceBaseData* pOverRideBaseData;
    const ImageSpaceBaseData* pUnderwaterBaseData;
    ImageSpaceBaseData* pConsoleBaseData;
    ImageSpaceData kCurrentEOFData;
    ImageSpaceLUTData LUTData;
    ImageSpaceLUTData* pOverrideLUTData;
    float MotionBlurIntensity;
    float MotionBlurMaxBlur;
    uint32_t ForceNoBokehDepthOfField;
    bool bIsReady;
    bool bSaveTarget;
    bool UseBokehDepthOfField;

    ImageSpaceManager();
};

ImageSpaceManager::ImageSpaceManager()
    : ScissorRect()
    , pEffectList()
    , spScreenTriShape()
    , spScreenTriShapeColors()
    , spDynamicScreenTriShape()
    , spPartialScreenTriShape()
    , bEnablePartialRender(false)
    , kRefractionTint()
    , pOverRideBaseData(0)
    , pUnderwaterBaseData(0)
    , pConsoleBaseData(0)
    , kCurrentEOFData()
    , LUTData()
    , pOverrideLUTData(0)
    , ForceNoBokehDepthOfField(0)
    , bIsReady(false)
    , bSaveTarget(false)
    , UseBokehDepthOfField(false)
{
    ImageSpaceManager_Initialize(this);
}
}   // namespace ns_ImageSpaceManager_ctor

// @f4 0x1427d9a10  bsshader/ImageSpaceManager.cpp:161
namespace ns_ImageSpaceManager_dtor {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

void NiFree(void* memory) throw();

class NiRefObject
{
public:
    virtual ~NiRefObject() throw() {}
    virtual void DeleteThis() throw() {}
    volatile long refCount;   // 0x08
};

template <class T>
class NiPointer
{
public:
    ~NiPointer() throw()
    {
        T* p = pointer;
        if (p && AtomicDecrement(&p->refCount) == 0)
            p->DeleteThis();
    }
    T* pointer;
};


template <class T> class NiTMallocInterface {
public:
    static void Destroy(T* values) throw() { NiFree(values); }
};

template <class T, class Allocator> class NiTArray {
public:
    virtual ~NiTArray() throw() { Allocator::Destroy(data); }
    T* data;
    unsigned short capacity;
    unsigned short length;
    unsigned short size;
    unsigned short growth;
};

class Member_ImageSpaceLUTData_dtor
{
public:
    ~Member_ImageSpaceLUTData_dtor() throw();
    char pad[8];
};

struct ImageSpaceEffectOwner;
void ImageSpaceManager_Shutdown(ImageSpaceEffectOwner* owner) throw();

struct ImageSpaceEffectOwner
{
    ~ImageSpaceEffectOwner() throw();


    char pad00[0x10];
    NiTArray<ImageSpaceEffect*, NiTMallocInterface<ImageSpaceEffect*> > effects;  // 0x10
    NiPointer<NiRefObject> ptr28;    // 0x28
    NiPointer<NiRefObject> ptr30;    // 0x30
    NiPointer<NiRefObject> ptr38;    // 0x38
    NiPointer<NiRefObject> ptr40;    // 0x40
    char pad48[0x130 - 0x48];
    Member_ImageSpaceLUTData_dtor tail;                           // 0x130
};

ImageSpaceEffectOwner::~ImageSpaceEffectOwner() throw()
{
    ImageSpaceManager_Shutdown(this);
}
}   // namespace ns_ImageSpaceManager_dtor

// @f4 0x1427d9c70  bsshader/ImageSpaceManager.cpp:815
namespace ns_ImageSpaceManager_Shutdown {
extern "C" void ImageSpaceManager_ShutdownEffects(void* self);
extern "C" void ImageSpaceManager_ShutdownGeometry(void* self);
extern "C" void ImageSpaceShaderParam_ClearConstantGroup(void* self);
extern "C" void ImageSpaceEffectHUDGlass_KillSDM();
extern "C" void MemoryManager_UpdateInitState(void* self, void* a);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;
extern "C" uint8_t BSImagespaceShader_DefaultParam;

class ImageSpaceBaseData;
struct ImageSpaceManager {
    uint8_t unk00[0x78];
    ImageSpaceBaseData* pConsoleBaseData;
    uint8_t unk80[0x134];
    uint8_t bIsReady;
};

extern "C" void ImageSpaceManager_Shutdown(ImageSpaceManager* self)
{
    if (self->bIsReady == 0) {
        return;
    }
    ImageSpaceManager_ShutdownEffects(self);
    ImageSpaceManager_ShutdownGeometry(self);
    ImageSpaceShaderParam_ClearConstantGroup(&BSImagespaceShader_DefaultParam);
    ImageSpaceEffectHUDGlass_KillSDM();
    self->bIsReady = 0;
    void* ptr = self->pConsoleBaseData;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ptr, false);
}
}   // namespace ns_ImageSpaceManager_Shutdown

// @f4 0x1427d9cf0  bsshader/ImageSpaceManager.cpp:869
namespace ns_ImageSpaceManager_AddEffect {
class ImageSpaceEffect;
struct ImageSpaceManager
{
    uint8_t unknown000[0x18];
    void** pEffectList_m_pBase;
    uint8_t unknown020[2];
    uint16_t pEffectList_m_usSize;
    uint16_t pEffectList_m_usESize;
    void AddEffect(uint32_t index, ImageSpaceEffect* value);
};

void ImageSpaceManager::AddEffect(uint32_t aiIndex, ImageSpaceEffect* apEffect)
{
    if (aiIndex >= pEffectList_m_usSize)
    {
        pEffectList_m_usSize = (uint16_t)(aiIndex + 1);
        if (apEffect)
            ++pEffectList_m_usESize;
    }
    else
    {
        if (apEffect)
        {
            if (pEffectList_m_pBase[aiIndex] == NULL)
                ++pEffectList_m_usESize;
        }
        else
        {
            if (pEffectList_m_pBase[aiIndex] != NULL)
                pEffectList_m_usESize = (uint16_t)(pEffectList_m_usESize + 0xFFFF);
        }
    }
    pEffectList_m_pBase[aiIndex] = apEffect;
}
}   // namespace ns_ImageSpaceManager_AddEffect

// @f4 0x1427d9d60  bsshader/ImageSpaceManager.cpp:894
class ImageSpaceManager_IsEffectActive_Item
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();    virtual bool Check(); // 0x40
};

// Reasoned: the check of item i (array at 0x18), false for an empty slot.
struct ImageSpaceManager_IsEffectActive_List
{
    bool ImageSpaceManager_IsEffectActive(uint32_t index);

    uint8_t               unk00[0x18];
    ImageSpaceManager_IsEffectActive_Item** items; // 0x18
};

bool ImageSpaceManager_IsEffectActive_List::ImageSpaceManager_IsEffectActive(uint32_t index)
{
    if (ImageSpaceManager_IsEffectActive_Item* item = items[index])
        return item->Check();
    return false;
}

// @f4 0x1427d9d80  bsshader/ImageSpaceManager.cpp:878
struct ImageSpaceManager_SetupEffects_Object;

struct ImageSpaceManager_SetupEffects_VTable {
    void* unk00;
    void* unk08;
    void* unk10;
    void (*unk18)(ImageSpaceManager_SetupEffects_Object* self, ImageSpaceManager_SetupEffects_Object* obj, uint32_t flags);
};

struct ImageSpaceManager_SetupEffects_Object {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    ImageSpaceManager_SetupEffects_Object** unk18;
};

extern "C" void ImageSpaceManager_SetupEffects(ImageSpaceManager_SetupEffects_Object* self)
{
    for (int64_t offset = 0; offset < 0x240; offset += 8) {
        ImageSpaceManager_SetupEffects_Object* obj = *reinterpret_cast<ImageSpaceManager_SetupEffects_Object**>(
            reinterpret_cast<uint8_t*>(self->unk18) + offset);
        if (obj != nullptr) {
            ImageSpaceManager_SetupEffects_VTable* vtable = *reinterpret_cast<ImageSpaceManager_SetupEffects_VTable**>(obj);
            vtable->unk18(obj, self, 0);
        }
    }
}

// @f4 0x1427d9dd0  bsshader/ImageSpaceManager.cpp:910
class PrimaryPart {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void Reset(bool keep);

    uint8_t unk08[0x110];
};

class ResetInterface {
public:
    virtual void v00();
};

class Resettable : public PrimaryPart, public ResetInterface {
};

struct ResetContainer {
    uint8_t unk00[0x78];
    ResetInterface* second;
    uint64_t unk80;
    ResetInterface* first;
    uint8_t unk90[0x1b0];
    ResetInterface* items[0xa0];
};

struct ResetOwner {
    void ImageSpaceManager_ReloadShaders();

    uint8_t unk00[0x18];
    ResetContainer* container;
};

// Resets every element, then the two fixed ones.
void ResetOwner::ImageSpaceManager_ReloadShaders() {
    for (uint32_t i = 0; i < 0xa0; ++i) {
        ResetInterface* item = container->items[i];
        if (item) {
            static_cast<Resettable*>(item)->Reset(false);
        }
    }
    static_cast<Resettable*>(container->first)->Reset(false);
    static_cast<Resettable*>(container->second)->Reset(false);
}

// @f4 0x1427da0a0  bsshader/ImageSpaceManager.cpp:956
uint64_t ImageSpaceManager_RenderEffectRange(uint64_t, uint32_t, uint32_t, uint32_t, uint32_t);

uint64_t ImageSpaceManager_RenderEndOfFrameEffects(uint64_t self, uint64_t aiSourceTarget, uint64_t aiDestTarget)
{
    const uint64_t callResult1 = ImageSpaceManager_RenderEffectRange(self, 0, static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x15), static_cast<uint32_t>(aiSourceTarget), static_cast<uint32_t>(aiDestTarget));
    return callResult1;
}

// @f4 0x1427da0d0  bsshader/ImageSpaceManager.cpp:1093
namespace ns_ImageSpaceManager_RenderEffect_ImageSpaceEffectEnum {
extern __declspec(thread) uint32_t etMemContextS;
struct ImageSpaceManager {
    char pad00[0x18];
    void** pEffectList_m_pBase;  // 18
    void RenderEffect(uint32_t index, void* a, void* b, void* c);
};
void ImageSpaceManager_RenderEffect_ImageSpaceEffect(ImageSpaceManager* object, void* entry, void* a, void* b, void* c);

// Runs ImageSpaceManager_RenderEffect_ImageSpaceEffect on entry index in allocation context 0x1f.
void ImageSpaceManager::RenderEffect(uint32_t aiEffect, void* aiSourceTarget, void* aiDestTarget, void* apParam)
{
    const uint32_t savedContext = etMemContextS;
    etMemContextS = 0x1F;
    ImageSpaceManager_RenderEffect_ImageSpaceEffect(this, pEffectList_m_pBase[aiEffect], aiSourceTarget, aiDestTarget, apParam);
    etMemContextS = savedContext;
}
}   // namespace ns_ImageSpaceManager_RenderEffect_ImageSpaceEffectEnum

// @f4 0x1427da130  bsshader/ImageSpaceManager.cpp:1107
namespace ns_ImageSpaceManager_RenderEffect_ImageSpaceEffectEnum_2 {
// src: PC_PDB_2019 0x1427da130


namespace BSGraphics { enum TextureFilterMode : int { FILTER_POINT = 0 }; }

class NiTexture;
class ImageSpaceTexture {
public:
    ~ImageSpaceTexture();

    bool bFlag0;        // +0x00
    NiTexture* pPtr8;        // +0x08
    int64_t iHandle10;  // +0x10
    int iField18;       // +0x18
    int iField1c;       // +0x1c
    int iField20;       // +0x20
    bool bFlag24;       // +0x24
};

void ImageSpaceTexture_SetTextureRenderTarget(ImageSpaceTexture* p, int target);

class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
    virtual void Render(BSTriShape* shape, ImageSpaceEffectParam* param) = 0;
    void SetTexture(int index, ImageSpaceTexture* texture, BSGraphics::TextureFilterMode filter);
    char pad[0xa0];
    bool bDynamic;              // +0xa8
};

struct EffectArray {
    void* unused;
    ImageSpaceEffect** data;    // +8
    void* pad;
};

extern bool BSGraphics_gRenderTargetManager_bUseDynamicResolutionViewportAsDefaultViewport;
struct TlsGuard {
    uint32_t old;
    TlsGuard() { old = etMemContextS; etMemContextS = 0x1f; }
    void release() { etMemContextS = old; }
};

class ImageSpaceManager {
public:
    enum ImageSpaceEffectEnum : int { EFFECT_NONE = 0 };
    void RenderEffect(ImageSpaceEffectEnum aiEffect, int aiDestTarget, ImageSpaceEffectParam* apParam);

    int scissor[4];                          // 0x00
    EffectArray pEffectList;                 // 0x10 (data at 0x18)
    BSTriShape* spScreenTriShape;            // 0x28
    BSTriShape* spScreenTriShapeColors;      // 0x30
    BSTriShape* spDynamicScreenTriShape;     // 0x38
    BSTriShape* spPartialScreenTriShape;     // 0x40
    bool bEnablePartialRender;               // 0x48
    int iMainTarget;                         // 0x4c
};

void ImageSpaceManager::RenderEffect(ImageSpaceEffectEnum aiEffect, int aiDestTarget,
                                     ImageSpaceEffectParam* apParam) {
    TlsGuard guard;

    ImageSpaceEffect* pEffect = pEffectList.data[(unsigned int)aiEffect];

    __declspec(align(8)) unsigned char destStorage[0x28];
    ImageSpaceTexture& dest = reinterpret_cast<ImageSpaceTexture&>(destStorage);
    dest.bFlag0 = false;
    dest.pPtr8 = nullptr;
    dest.iHandle10 = -1;
    dest.iField18 = -1;
    dest.iField1c = 0;
    dest.iField20 = 0;
    dest.bFlag24 = false;
    ImageSpaceTexture_SetTextureRenderTarget(&dest, aiDestTarget);

    if (pEffect) {
        pEffect->SetTexture(0, &dest, (BSGraphics::TextureFilterMode)0);

        BSTriShape** shape = bEnablePartialRender
            ? &spPartialScreenTriShape
            : ((pEffect->bDynamic && BSGraphics_gRenderTargetManager_bUseDynamicResolutionViewportAsDefaultViewport)
                ? &spDynamicScreenTriShape
                : &spScreenTriShape);

        pEffect->Render(*shape, apParam);
        pEffect->SetTexture(0, nullptr, (BSGraphics::TextureFilterMode)0);
    }

    dest.~ImageSpaceTexture();
    guard.release();
}
}   // namespace ns_ImageSpaceManager_RenderEffect_ImageSpaceEffectEnum_2

// @f4 0x1427da560  bsshader/ImageSpaceManager.cpp:1174
namespace ns_ImageSpaceManager_RenderEffect_ImageSpaceEffectEnum_NiTexture {
extern __declspec(thread) uint32_t etMemContextS;
struct ImageSpaceManager {
    char pad00[0x18];
    void** pEffectList_m_pBase;  // 18
    void RenderEffect(uint32_t index, void* a, void* b, void* c);
};
void ImageSpaceManager_RenderEffect_ImageSpaceEffect_NiTexture(ImageSpaceManager* object, void* entry, void* a, void* b, void* c);

// Runs ImageSpaceManager_RenderEffect_ImageSpaceEffect_NiTexture on entry index in allocation context 0x1f.
void ImageSpaceManager::RenderEffect(uint32_t aiEffect, void* apSourceBuffer, void* aiDestTarget, void* apParam)
{
    const uint32_t savedContext = etMemContextS;
    etMemContextS = 0x1F;
    ImageSpaceManager_RenderEffect_ImageSpaceEffect_NiTexture(this, pEffectList_m_pBase[aiEffect], apSourceBuffer, aiDestTarget, apParam);
    etMemContextS = savedContext;
}
}   // namespace ns_ImageSpaceManager_RenderEffect_ImageSpaceEffectEnum_NiTexture

// @f4 0x1427da8f0  bsshader/ImageSpaceManager.cpp:1065
namespace ns_ImageSpaceManager_Copy {
struct Holder
{
    uint8_t unknown000[0x240];
    uint64_t unknown240;
};

struct Root
{
    uint8_t unknown000[0x18];
    Holder* unknown018;
};

extern Root* ImageSpaceManager_pInstance;

void BSImagespaceShaderCopy_CopyRenderTarget(uint64_t object, void* context, uint32_t value);

void ImageSpaceManager_Copy(int auiSrc, void* auiDst)
{
    Root* root = ImageSpaceManager_pInstance;
    Holder* holder = root->unknown018;
    uint64_t field = holder->unknown240;
    if (field == 0)
        return;
    uint64_t adjusted = field - 0x118;
    if (adjusted == 0)
        return;
    BSImagespaceShaderCopy_CopyRenderTarget(adjusted, auiDst, auiSrc);
}
}   // namespace ns_ImageSpaceManager_Copy

// @f4 0x1427da930  bsshader/ImageSpaceManager.cpp:1075
namespace ns_ImageSpaceManager_Gamma {
struct Type;
struct Type1_18;

struct Type
{
	char pad00[0x18];
	Type1_18* p18;
};

struct Type1_18
{
	unsigned __int64 a0[1];
};

extern __declspec(thread) unsigned int etMemContextS;
extern Type* ImageSpaceManager_pInstance;
void ImageSpaceManager_RenderEffect_ImageSpaceEffect(Type*, unsigned __int64, unsigned int, unsigned int, unsigned __int64);

void ImageSpaceManager_Gamma(int auiSrc, int auiDst, bool abResizeToFullResolution)
{
	unsigned int v0 = etMemContextS;
	etMemContextS = 0x1f;
	ImageSpaceManager_RenderEffect_ImageSpaceEffect(ImageSpaceManager_pInstance, ImageSpaceManager_pInstance->p18->a0[(unsigned __int64)((unsigned char)abResizeToFullResolution ? 0x10 : 0xe)], (unsigned int)auiSrc, (unsigned int)auiDst, 0);
	etMemContextS = v0;
}
}   // namespace ns_ImageSpaceManager_Gamma

// @f4 0x1427daa70  bsshader/ImageSpaceManager.cpp:1307
// ImageSpaceManager_SetBaseData: 8-byte field setter at offset 0x60.
// src: reasoned â€” plain qword setter shape.
struct Self {
    void* f00; void* f08; void* f10; void* f18; void* f20; void* f28;
    void* f30; void* f38; void* f40; void* f48; void* f50; void* f58;
    long long value;
};

void ImageSpaceManager_SetBaseData(Self* self, long long value) {
    self->value = value;
}

// @f4 0x1427daa80  bsshader/ImageSpaceManager.cpp:1416
namespace ns_ImageSpaceManager_SetOverrideBaseData {
class ImageSpaceBaseData;
struct ImageSpaceManager {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t pEffectList_m_pBase;
    uint64_t unk20;
    uint64_t spScreenTriShape;
    uint64_t spScreenTriShapeColors;
    uint64_t spDynamicScreenTriShape;
    uint64_t spPartialScreenTriShape;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t pBaseData;
    void* pOverRideBaseData;
    void SetOverrideBaseData(void* value);
};

void ImageSpaceManager::SetOverrideBaseData(void* apBaseData) {
    pOverRideBaseData = apBaseData;
}
}   // namespace ns_ImageSpaceManager_SetOverrideBaseData

// @f4 0x1427daa90  bsshader/ImageSpaceManager.cpp:1427
struct ImageSpaceManager {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t pEffectList_m_pBase;
    uint64_t unk20;
    uint64_t spScreenTriShape;
    uint64_t spScreenTriShapeColors;
    uint64_t spDynamicScreenTriShape;
    uint64_t spPartialScreenTriShape;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t pBaseData;
    uint64_t pOverRideBaseData;
    void* pUnderwaterBaseData;
    void SetUnderwaterBaseData(void* value);
};

void ImageSpaceManager::SetUnderwaterBaseData(void* value) {
    pUnderwaterBaseData = value;
}

// @f4 0x1427dabe0  bsshader/ImageSpaceManager.cpp:1435
uint64_t BSReadWriteLock_LockForRead(uint64_t);
uint64_t ImageSpaceData_ClearModData(uint64_t);
uint64_t ImageSpaceData_SetBaseData(uint64_t, uint64_t);
uint64_t BSReadWriteLock_UnlockRead(uint64_t);

extern unsigned char ImageSpaceManager_kBaseDataLock[];

uint64_t ImageSpaceManager_ResetToBaseData(uint64_t self)
{
    BSReadWriteLock_LockForRead(reinterpret_cast<uintptr_t>(ImageSpaceManager_kBaseDataLock));
    ImageSpaceData_ClearModData(self + 0x80);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(self + 0x68);
    if (value3 != 0) {
        const uint64_t callResult3 = ImageSpaceData_SetBaseData(self + 0x80, value3);
        const uint64_t callResult4 = ImageSpaceData_ClearModData(self + 0x80);
        const uint32_t value6 = *reinterpret_cast<const uint32_t*>(self + 0x1a8);
        *reinterpret_cast<uint32_t*>(self + 0x124) = value6;
        *reinterpret_cast<uint8_t*>(self + 0x1b6) = 0;
        return BSReadWriteLock_UnlockRead(reinterpret_cast<uintptr_t>(ImageSpaceManager_kBaseDataLock));
    }
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(self + 0x60);
    const uint64_t callResult3 = ImageSpaceData_SetBaseData(self + 0x80, value4);
    const uint64_t callResult4 = ImageSpaceData_ClearModData(self + 0x80);
    const uint32_t value7 = *reinterpret_cast<const uint32_t*>(self + 0x1a8);
    *reinterpret_cast<uint32_t*>(self + 0x124) = value7;
    *reinterpret_cast<uint8_t*>(self + 0x1b6) = 0;
    return BSReadWriteLock_UnlockRead(reinterpret_cast<uintptr_t>(ImageSpaceManager_kBaseDataLock));
}

// @f4 0x1427dac60  bsshader/ImageSpaceManager.cpp:1453
namespace ns_ImageSpaceManager_PushEOFData {
extern char PushedData[];
struct ImageSpaceManager {
    char pad00[0x80];
    char block[0xb0];  // 80
    void PushEOFData();
};

// Copies the 0xb0-byte block at +0x80 into the global at 0x146722150.
void ImageSpaceManager::PushEOFData()
{
    memcpy_s(PushedData, 0xB0, block, 0xB0);
}
}   // namespace ns_ImageSpaceManager_PushEOFData

// @f4 0x1427dad40  bsshader/ImageSpaceManager.cpp:1487
namespace ns_ImageSpaceManager_ApplyModData {
struct ImageSpaceManager;

struct ImageSpaceManager
{
    uint8_t pad0[0x80];
    unsigned char m80; // +0x80
    void ApplyModData();
};

void ImageSpaceData_ApplyModifierData(void*);

void ImageSpaceManager::ApplyModData()
{
    ImageSpaceData_ApplyModifierData(&m80);
}
}   // namespace ns_ImageSpaceManager_ApplyModData

// @f4 0x1427dad50  bsshader/ImageSpaceManager.cpp:1498
namespace ns_ImageSpaceManager_ApplyModDataLimited {
struct ImageSpaceManager;

struct ImageSpaceManager
{
    uint8_t pad0[0x80];
    unsigned char m80; // +0x80
    void ApplyModDataLimited();
};

void ImageSpaceData_ApplyModifierDataLimited(void*);

void ImageSpaceManager::ApplyModDataLimited()
{
    ImageSpaceData_ApplyModifierDataLimited(&m80);
}
}   // namespace ns_ImageSpaceManager_ApplyModDataLimited

// @f4 0x1427dad60  bsshader/ImageSpaceManager.cpp:1507
namespace ns_ImageSpaceManager_FinishApplyModifiers {
struct ImageSpaceManager;

struct ImageSpaceManager
{
    uint8_t pad0[0x80];
    unsigned char m80; // +0x80
    void FinishApplyModifiers();
};

void ImageSpaceData_NormalizeColors(void*);

void ImageSpaceManager::FinishApplyModifiers()
{
    ImageSpaceData_NormalizeColors(&m80);
}
}   // namespace ns_ImageSpaceManager_FinishApplyModifiers

// @f4 0x1427dad70  bsshader/ImageSpaceManager.cpp:1367
namespace ns_ImageSpaceManager_SetLUTData {
struct ImageSpaceLUTData;
struct ImageSpaceManager {
    char pad00[0x130];
    char member[1];  // 130
    void SetLUTData(void* argument);
};
void ImageSpaceManager_UpdateLUTData(void* member, void* argument);

// Calls ImageSpaceManager_UpdateLUTData on the member at +0x130 when an argument is given.
void ImageSpaceManager::SetLUTData(void* apLUTData)
{
    if (apLUTData) {
        ImageSpaceManager_UpdateLUTData(member, apLUTData);
    }
}
}   // namespace ns_ImageSpaceManager_SetLUTData

// @f4 0x1427dad90  bsshader/ImageSpaceManager.cpp:1375
namespace ns_ImageSpaceManager_SetOverrideLUTData {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

struct BSFixedString
{
    void* pData;
};

struct Resolved
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    void* value;
};

extern void* BSGraphics_gState_pDefaultImagespaceLUT;

void BSFixedString_operator_assign(BSFixedString* a_dst, const BSFixedString* a_src);
int BSFixedString_QLength(const BSFixedString* a_handle);
void ImageSpaceManager_GetOrCreateLUTDataTexture(Resolved** a_dst, const BSFixedString* a_src);

struct ImageSpaceLUTData
{
    BSFixedString handles[4];
    uint32_t flags[4];
    Resolved* resolved[4];
    void* values[4];
};

ImageSpaceLUTData* ImageSpaceLUTData_ctor(ImageSpaceLUTData* a_this);
void ImageSpaceLUTData_dtor(ImageSpaceLUTData* a_this);

struct ImageSpaceManager
{
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t pEffectList_m_pBase;
    uint64_t unk020;
    uint64_t spScreenTriShape;
    uint64_t spScreenTriShapeColors;
    uint64_t spDynamicScreenTriShape;
    uint64_t spPartialScreenTriShape;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t pBaseData;
    uint64_t pOverRideBaseData;
    uint64_t pUnderwaterBaseData;
    uint64_t pConsoleBaseData;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    ImageSpaceLUTData* pOverrideLUTData;
    void SetOverrideLUTData(const ImageSpaceLUTData* a_src);
};

void ImageSpaceManager_UpdateLUTData(ImageSpaceLUTData* a_dst, const ImageSpaceLUTData* a_src);

void ImageSpaceManager::SetOverrideLUTData(const ImageSpaceLUTData* apLUTData)
{
    if (apLUTData) {
        if (!pOverrideLUTData) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            ImageSpaceLUTData* mem = (ImageSpaceLUTData*)MemoryManager_Instance_cbuffer.Allocate(sizeof(ImageSpaceLUTData), 0, false);
            pOverrideLUTData = mem ? ImageSpaceLUTData_ctor(mem) : 0;
            for (uint32_t i = 0; i < 4; ++i) {
                pOverrideLUTData->flags[i] = apLUTData->flags[i];
                BSFixedString_operator_assign(&pOverrideLUTData->handles[i], &apLUTData->handles[i]);
                if (BSFixedString_QLength(&apLUTData->handles[i])) {
                    ImageSpaceManager_GetOrCreateLUTDataTexture(&pOverrideLUTData->resolved[i], &apLUTData->handles[i]);
                    pOverrideLUTData->values[i] = pOverrideLUTData->resolved[i]->value;
                } else {
                    pOverrideLUTData->values[i] = BSGraphics_gState_pDefaultImagespaceLUT;
                }
            }
        } else {
            ImageSpaceManager_UpdateLUTData(pOverrideLUTData, apLUTData);
        }
    } else {
        ImageSpaceLUTData* old = pOverrideLUTData;
        if (old) {
            ImageSpaceLUTData_dtor(old);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(old, false);
        }
        pOverrideLUTData = 0;
    }
}
}   // namespace ns_ImageSpaceManager_SetOverrideLUTData

// @f4 0x1427daf50  bsshader/ImageSpaceManager.cpp:1516
void* ImageSpaceEffectRadialBlur_GetBoundParams(void* a, void* b, void* scratch);

// Calls ImageSpaceEffectRadialBlur_GetBoundParams with a scratch value in the third argument's slot.
void* ImageSpaceManager_GetRadialBlurCenterFromWorldBound(void* a, void* b)
{
    char scratch;
    return ImageSpaceEffectRadialBlur_GetBoundParams(a, b, &scratch);
}

// @f4 0x1427db1b0  bsshader/ImageSpaceManager.cpp:693
namespace ns_ImageSpaceManager_CreatePartialScreenGeometry_uint {
class ImageSpaceManager;
extern uint32_t BSGraphics_gRenderTargetManager;
extern uint32_t BSGraphics_gRenderTargetManager_pRenderTargetDataA_0_uiHeight;
void ImageSpaceManager_CreatePartialScreenGeometry_float(void* object, float x, float y);

// Runs ImageSpaceManager_CreatePartialScreenGeometry_float with the position scaled by the screen size at 0x14384fd30.
void ImageSpaceManager_CreatePartialScreenGeometry_uint(ImageSpaceManager* object, uint32_t auiPixelsX, uint32_t auiPixelsY)
{
    ImageSpaceManager_CreatePartialScreenGeometry_float(object, static_cast<float>(auiPixelsX) / static_cast<float>(BSGraphics_gRenderTargetManager), static_cast<float>(auiPixelsY) / static_cast<float>(BSGraphics_gRenderTargetManager_pRenderTargetDataA_0_uiHeight));
}
}   // namespace ns_ImageSpaceManager_CreatePartialScreenGeometry_uint

// @f4 0x1427db4d0  bsshader/ImageSpaceManager.cpp:213
namespace ns_ImageSpaceManager_InitEffects {
extern __declspec(thread) int32_t etMemContextS;
struct AllocationContext {
    explicit AllocationContext(int32_t context) : previous(etMemContextS) { etMemContextS = context; }
    void Leave() { etMemContextS = previous; }
    int32_t previous;
};
extern uint8_t MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void *, int32_t *);
void *MemoryManager_Allocate(void *, size_t, uint32_t, bool);
struct ImageSpaceEffect {
    void **dispatch;
};
struct ShaderState {
    uint8_t shaderData[0x118];
};
template <size_t Size> struct ScreenEffect : ImageSpaceEffect {
    uint8_t effectData[Size - sizeof(ImageSpaceEffect)];
};
template <size_t Size> struct ScreenShader : ShaderState, ImageSpaceEffect {
    uint8_t effectData[Size - sizeof(ShaderState) - sizeof(ImageSpaceEffect)];
};
template <class T> struct EffectArray {
    void *arrayVtable;
    T *effects;
    uint16_t capacity, size, used, growBy;
    void SetAt(unsigned index, const T &element) {
        if (index >= size) {
            size = static_cast<uint16_t>(index + 1);
            if (element != T(0))
                used++;
        } else {
            if (element != T(0)) {
                if (effects[index] == T(0))
                    used++;
            } else {
                if (effects[index] != T(0))
                    used--;
            }
        }
        effects[index] = element;
    }
};
struct ImageSpaceManager {
    void *managerState[2];
    EffectArray<ImageSpaceEffect *> effects;
    void Set(unsigned index, ImageSpaceEffect *effect) { effects.SetAt(index, effect); }
    void InitEffects();
};
void ImageSpaceEffectScalableAmbientObscuranceCS_Init();
void ImageSpaceManager_AddEffect(ImageSpaceManager *, unsigned, ImageSpaceEffect *);
template <class T> inline T *Create(T *(*construct)(void *)) {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void *memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(T), 0, false);
    return memory ? construct(memory) : 0;
}
struct ImageSpaceEffectRefraction : ScreenEffect<0xd8> {};
ImageSpaceEffectRefraction *ImageSpaceEffectRefraction_ctor(void *);
struct ImageSpaceEffectGetHit : ScreenEffect<0x108> {};
ImageSpaceEffectGetHit *ImageSpaceEffectGetHit_ctor(void *);
struct BSImagespaceShaderGammaCorrectLUT : ScreenShader<0x240> {};
BSImagespaceShaderGammaCorrectLUT *BSImagespaceShaderGammaCorrectLUT_ctor(void *);
struct BSImagespaceShaderFXAA : ScreenShader<0x2d0> {};
BSImagespaceShaderFXAA *BSImagespaceShaderFXAA_ctor(void *);
struct ImageSpaceEffectHDR : ScreenEffect<0xb0> {};
ImageSpaceEffectHDR *ImageSpaceEffectHDR_ctor(void *);
struct ImageSpaceEffectHDRCS : ScreenEffect<0xb0> {};
ImageSpaceEffectHDRCS *ImageSpaceEffectHDRCS_ctor(void *);
struct ImageSpaceEffectDepthOfField : ScreenEffect<0x170> {};
ImageSpaceEffectDepthOfField *ImageSpaceEffectDepthOfField_ctor(void *);
struct ImageSpaceEffectDepthOfFieldSplitScreen : ScreenEffect<0x1b8> {};
ImageSpaceEffectDepthOfFieldSplitScreen *ImageSpaceEffectDepthOfFieldSplitScreen_ctor(void *);
struct ImageSpaceEffectBokehDepthOfField : ScreenEffect<0xc8> {};
ImageSpaceEffectBokehDepthOfField *ImageSpaceEffectBokehDepthOfField_ctor(void *);
struct ImageSpaceEffectFullScreenBlur : ScreenEffect<0x128> {};
ImageSpaceEffectFullScreenBlur *ImageSpaceEffectFullScreenBlur_ctor(void *);
struct ImageSpaceEffectRadialBlur : ScreenEffect<0xb0> {};
ImageSpaceEffectRadialBlur *ImageSpaceEffectRadialBlur_ctor(void *);
struct ImageSpaceEffectMap : ScreenEffect<0xb0> {};
ImageSpaceEffectMap *ImageSpaceEffectMap_ctor(void *);
struct ImageSpaceEffectWaterDisplacement : ScreenEffect<0xd0> {};
ImageSpaceEffectWaterDisplacement *ImageSpaceEffectWaterDisplacement_ctor(void *);
struct ImageSpaceEffectNoise : ScreenEffect<0x378> {};
ImageSpaceEffectNoise *ImageSpaceEffectNoise_ctor(void *);
struct ImageSpaceEffectPipboyScreen : ScreenEffect<0xc0> {};
ImageSpaceEffectPipboyScreen *ImageSpaceEffectPipboyScreen_ctor(void *);
struct ImageSpaceEffectHUDGlass : ScreenEffect<0x118> {};
ImageSpaceEffectHUDGlass *ImageSpaceEffectHUDGlass_ctor(void *);
struct ImageSpaceEffectVatsTarget : ScreenEffect<0xc0> {};
ImageSpaceEffectVatsTarget *ImageSpaceEffectVatsTarget_ctor(void *);
struct ImageSpaceEffectModMenu : ScreenEffect<0xc0> {};
ImageSpaceEffectModMenu *ImageSpaceEffectModMenu_ctor(void *);
struct ImageSpaceEffectAmbientOcclusion : ScreenEffect<0xb0> {};
ImageSpaceEffectAmbientOcclusion *ImageSpaceEffectAmbientOcclusion_ctor(void *);
struct ImageSpaceEffectScalableAmbientObscurance : ScreenEffect<0xb8> {};
ImageSpaceEffectScalableAmbientObscurance *ImageSpaceEffectScalableAmbientObscurance_ctor(void *);
struct ImageSpaceEffectScalableAmbientObscuranceCS : ScreenEffect<0x128> {};
ImageSpaceEffectScalableAmbientObscuranceCS *ImageSpaceEffectScalableAmbientObscuranceCS_ctor(void *);
struct ImageSpaceEffectMotionBlur : ScreenEffect<0xb0> {};
ImageSpaceEffectMotionBlur *ImageSpaceEffectMotionBlur_ctor(void *);
struct ImageSpaceEffectSunbeams : ScreenEffect<0xb0> {};
ImageSpaceEffectSunbeams *ImageSpaceEffectSunbeams_ctor(void *);
struct ImageSpaceEffectFullScreenColor : ScreenEffect<0xb0> {};
ImageSpaceEffectFullScreenColor *ImageSpaceEffectFullScreenColor_ctor(void *);
struct ImageSpaceEffectTemporalAA : ScreenEffect<0xc0> {};
ImageSpaceEffectTemporalAA *ImageSpaceEffectTemporalAA_ctor(void *);
struct ImageSpaceEffectUpsampleDynamicResolution : ScreenEffect<0xb0> {};
ImageSpaceEffectUpsampleDynamicResolution *ImageSpaceEffectUpsampleDynamicResolution_ctor(void *);
struct ImageSpaceEffectRainSplash : ScreenEffect<0x100> {};
ImageSpaceEffectRainSplash *ImageSpaceEffectRainSplash_ctor(void *);
struct ImageSpaceEffectVLSLight : ScreenEffect<0x1f0> {};
ImageSpaceEffectVLSLight *ImageSpaceEffectVLSLight_ctor(void *);
struct ImageSpaceEffectVLS : ScreenEffect<0xb0> {};
ImageSpaceEffectVLS *ImageSpaceEffectVLS_ctor(void *);
struct ImageSpaceEffectBlur : ScreenEffect<0xb8> {
    void SetComputeMode(bool value) {
        reinterpret_cast<void (*)(ImageSpaceEffectBlur *, bool)>(dispatch[15])(this, value);
    }
    void SetScaleMode(bool value) {
        reinterpret_cast<void (*)(ImageSpaceEffectBlur *, bool)>(dispatch[14])(this, value);
    }
    void SetHorizontal(bool value) {
        reinterpret_cast<void (*)(ImageSpaceEffectBlur *, bool)>(dispatch[13])(this, value);
    }
    void SetRadius(unsigned value) {
        reinterpret_cast<void (*)(ImageSpaceEffectBlur *, unsigned)>(dispatch[12])(this, value);
    }
};
ImageSpaceEffectBlur *ImageSpaceEffectBlur_ctor(void *);
struct ImageSpaceEffectBlurCS : ScreenEffect<0xc0> {
    void SetHeight(unsigned value) {
        reinterpret_cast<void (*)(ImageSpaceEffectBlurCS *, unsigned)>(dispatch[16])(this, value);
    }
    void SetWidth(unsigned value) {
        reinterpret_cast<void (*)(ImageSpaceEffectBlurCS *, unsigned)>(dispatch[15])(this, value);
    }
    void SetHorizontal(bool value) {
        reinterpret_cast<void (*)(ImageSpaceEffectBlurCS *, bool)>(dispatch[13])(this, value);
    }
    void SetRadius(unsigned value) {
        reinterpret_cast<void (*)(ImageSpaceEffectBlurCS *, unsigned)>(dispatch[12])(this, value);
    }
};
ImageSpaceEffectBlurCS *ImageSpaceEffectBlurCS_ctor(void *);
struct BSImagespaceShaderCopy : ScreenShader<0x240> {};
BSImagespaceShaderCopy *BSImagespaceShaderCopy_ctor(void *);
struct BSImagespaceShaderCopyScaleBias : ScreenShader<0x240> {};
BSImagespaceShaderCopyScaleBias *BSImagespaceShaderCopyScaleBias_ctor(void *);
struct BSImagespaceShaderCopyVisAlpha : ScreenShader<0x240> {};
BSImagespaceShaderCopyVisAlpha *BSImagespaceShaderCopyVisAlpha_ctor(void *);
struct BSImagespaceShaderRefraction : ScreenShader<0x240> {};
BSImagespaceShaderRefraction *BSImagespaceShaderRefraction_ctor(void *);
struct BSImagespaceShaderDoubleVision : ScreenShader<0x240> {};
BSImagespaceShaderDoubleVision *BSImagespaceShaderDoubleVision_ctor(void *);
struct BSImagespaceShaderTextureMask : ScreenShader<0x240> {};
BSImagespaceShaderTextureMask *BSImagespaceShaderTextureMask_ctor(void *);
struct BSImagespaceShaderDepthOfField : ScreenShader<0x240> {};
BSImagespaceShaderDepthOfField *BSImagespaceShaderDepthOfField_ctor(void *);
struct BSImagespaceShaderBokehDepthOfFieldPass1 : ScreenShader<0x240> {};
BSImagespaceShaderBokehDepthOfFieldPass1 *BSImagespaceShaderBokehDepthOfFieldPass1_ctor(void *);
struct BSImagespaceShaderBokehDepthOfFieldPass2 : ScreenShader<0x240> {};
BSImagespaceShaderBokehDepthOfFieldPass2 *BSImagespaceShaderBokehDepthOfFieldPass2_ctor(void *);
struct BSImagespaceShaderBokehDepthOfFieldPass3 : ScreenShader<0x240> {};
BSImagespaceShaderBokehDepthOfFieldPass3 *BSImagespaceShaderBokehDepthOfFieldPass3_ctor(void *);
struct BSImagespaceShaderBokehDepthOfFieldPass4 : ScreenShader<0x240> {};
BSImagespaceShaderBokehDepthOfFieldPass4 *BSImagespaceShaderBokehDepthOfFieldPass4_ctor(void *);
struct BSImagespaceShaderBokehDepthOfFieldPass4Fogged : ScreenShader<0x240> {};
BSImagespaceShaderBokehDepthOfFieldPass4Fogged *BSImagespaceShaderBokehDepthOfFieldPass4Fogged_ctor(void *);
struct BSImagespaceShaderDistantBlur : ScreenShader<0x240> {};
BSImagespaceShaderDistantBlur *BSImagespaceShaderDistantBlur_ctor(void *);
struct BSImagespaceShaderFullScreenColor : ScreenShader<0x240> {};
BSImagespaceShaderFullScreenColor *BSImagespaceShaderFullScreenColor_ctor(void *);
struct BSImagespaceShaderMap : ScreenShader<0x240> {};
BSImagespaceShaderMap *BSImagespaceShaderMap_ctor(void *);
struct BSImagespaceShaderRadialBlur : ScreenShader<0x240> {};
BSImagespaceShaderRadialBlur *BSImagespaceShaderRadialBlur_ctor(void *);
struct BSImagespaceShaderRadialBlurMedium : ScreenShader<0x240> {};
BSImagespaceShaderRadialBlurMedium *BSImagespaceShaderRadialBlurMedium_ctor(void *);
struct BSImagespaceShaderRadialBlurHigh : ScreenShader<0x240> {};
BSImagespaceShaderRadialBlurHigh *BSImagespaceShaderRadialBlurHigh_ctor(void *);
struct BSImagespaceShaderGreyScale : ScreenShader<0x240> {};
BSImagespaceShaderGreyScale *BSImagespaceShaderGreyScale_ctor(void *);
struct BSImagespaceShaderDownsampleDepth : ScreenShader<0x240> {};
BSImagespaceShaderDownsampleDepth *BSImagespaceShaderDownsampleDepth_ctor(void *);
struct BSImagespaceShaderCopyStencil : ScreenShader<0x240> {};
BSImagespaceShaderCopyStencil *BSImagespaceShaderCopyStencil_ctor(void *);
struct BSImagespaceShaderCopyWaterMask : ScreenShader<0x240> {};
BSImagespaceShaderCopyWaterMask *BSImagespaceShaderCopyWaterMask_ctor(void *);
struct BSImagespaceShaderCopyShadowMapToArray : ScreenShader<0x240> {};
BSImagespaceShaderCopyShadowMapToArray *BSImagespaceShaderCopyShadowMapToArray_ctor(void *);
struct BSImagespaceShaderHDRTonemapBlendCinematic : ScreenShader<0x240> {};
BSImagespaceShaderHDRTonemapBlendCinematic *BSImagespaceShaderHDRTonemapBlendCinematic_ctor(void *);
struct BSImagespaceShaderHDRTonemapBlendCinematicFade : ScreenShader<0x240> {};
BSImagespaceShaderHDRTonemapBlendCinematicFade *BSImagespaceShaderHDRTonemapBlendCinematicFade_ctor(void *);
struct BSImagespaceShaderHDRDownSample16 : ScreenShader<0x240> {};
BSImagespaceShaderHDRDownSample16 *BSImagespaceShaderHDRDownSample16_ctor(void *);
struct BSImagespaceShaderHDRDownSample4 : ScreenShader<0x240> {};
BSImagespaceShaderHDRDownSample4 *BSImagespaceShaderHDRDownSample4_ctor(void *);
struct BSImagespaceShaderHDRDownSample16Lum : ScreenShader<0x240> {};
BSImagespaceShaderHDRDownSample16Lum *BSImagespaceShaderHDRDownSample16Lum_ctor(void *);
struct BSImagespaceShaderHDRDownSample4RGB2Lum : ScreenShader<0x240> {};
BSImagespaceShaderHDRDownSample4RGB2Lum *BSImagespaceShaderHDRDownSample4RGB2Lum_ctor(void *);
struct BSImagespaceShaderHDRDownSample4LightAdapt : ScreenShader<0x240> {};
BSImagespaceShaderHDRDownSample4LightAdapt *BSImagespaceShaderHDRDownSample4LightAdapt_ctor(void *);
struct BSImagespaceShaderHDRDownSample4LumClamp : ScreenShader<0x240> {};
BSImagespaceShaderHDRDownSample4LumClamp *BSImagespaceShaderHDRDownSample4LumClamp_ctor(void *);
struct BSImagespaceShaderHDRDownSample16LightAdapt : ScreenShader<0x240> {};
BSImagespaceShaderHDRDownSample16LightAdapt *BSImagespaceShaderHDRDownSample16LightAdapt_ctor(void *);
struct BSImagespaceShaderHDRDownSample16LumClamp : ScreenShader<0x240> {};
BSImagespaceShaderHDRDownSample16LumClamp *BSImagespaceShaderHDRDownSample16LumClamp_ctor(void *);
struct BSImagespaceShaderHDRDownSample4CS : ScreenShader<0x240> {};
BSImagespaceShaderHDRDownSample4CS *BSImagespaceShaderHDRDownSample4CS_ctor(void *);
struct BSImagespaceShaderHDRDownSample64RGB2LumCS : ScreenShader<0x240> {};
BSImagespaceShaderHDRDownSample64RGB2LumCS *BSImagespaceShaderHDRDownSample64RGB2LumCS_ctor(void *);
struct BSImagespaceShaderHDRDownSample4LumCS : ScreenShader<0x240> {};
BSImagespaceShaderHDRDownSample4LumCS *BSImagespaceShaderHDRDownSample4LumCS_ctor(void *);
struct BSImagespaceShaderHDRDownSample16LumCS : ScreenShader<0x240> {};
BSImagespaceShaderHDRDownSample16LumCS *BSImagespaceShaderHDRDownSample16LumCS_ctor(void *);
struct BSImagespaceShaderHDRDownSample2LightAdaptCS : ScreenShader<0x240> {};
BSImagespaceShaderHDRDownSample2LightAdaptCS *BSImagespaceShaderHDRDownSample2LightAdaptCS_ctor(void *);
struct BSImagespaceShaderBlur3 : ScreenShader<0x240> {};
BSImagespaceShaderBlur3 *BSImagespaceShaderBlur3_ctor(void *);
struct BSImagespaceShaderBlur5 : ScreenShader<0x240> {};
BSImagespaceShaderBlur5 *BSImagespaceShaderBlur5_ctor(void *);
struct BSImagespaceShaderBlur7 : ScreenShader<0x240> {};
BSImagespaceShaderBlur7 *BSImagespaceShaderBlur7_ctor(void *);
struct BSImagespaceShaderBlur9 : ScreenShader<0x240> {};
BSImagespaceShaderBlur9 *BSImagespaceShaderBlur9_ctor(void *);
struct BSImagespaceShaderBlur11 : ScreenShader<0x240> {};
BSImagespaceShaderBlur11 *BSImagespaceShaderBlur11_ctor(void *);
struct BSImagespaceShaderBlur13 : ScreenShader<0x240> {};
BSImagespaceShaderBlur13 *BSImagespaceShaderBlur13_ctor(void *);
struct BSImagespaceShaderBlur15 : ScreenShader<0x240> {};
BSImagespaceShaderBlur15 *BSImagespaceShaderBlur15_ctor(void *);
struct BSImagespaceShaderHDRBlurX15_320CS : ScreenShader<0x240> {};
BSImagespaceShaderHDRBlurX15_320CS *BSImagespaceShaderHDRBlurX15_320CS_ctor(void *);
struct BSImagespaceShaderHDRBlurX15_480CS : ScreenShader<0x240> {};
BSImagespaceShaderHDRBlurX15_480CS *BSImagespaceShaderHDRBlurX15_480CS_ctor(void *);
struct BSImagespaceShaderHDRBlurX15_1024CS : ScreenShader<0x240> {};
BSImagespaceShaderHDRBlurX15_1024CS *BSImagespaceShaderHDRBlurX15_1024CS_ctor(void *);
struct BSImagespaceShaderNonHDRBlur3 : ScreenShader<0x240> {};
BSImagespaceShaderNonHDRBlur3 *BSImagespaceShaderNonHDRBlur3_ctor(void *);
struct BSImagespaceShaderNonHDRBlur5 : ScreenShader<0x240> {};
BSImagespaceShaderNonHDRBlur5 *BSImagespaceShaderNonHDRBlur5_ctor(void *);
struct BSImagespaceShaderNonHDRBlur7 : ScreenShader<0x240> {};
BSImagespaceShaderNonHDRBlur7 *BSImagespaceShaderNonHDRBlur7_ctor(void *);
struct BSImagespaceShaderNonHDRBlur9 : ScreenShader<0x240> {};
BSImagespaceShaderNonHDRBlur9 *BSImagespaceShaderNonHDRBlur9_ctor(void *);
struct BSImagespaceShaderNonHDRBlur11 : ScreenShader<0x240> {};
BSImagespaceShaderNonHDRBlur11 *BSImagespaceShaderNonHDRBlur11_ctor(void *);
struct BSImagespaceShaderNonHDRBlur13 : ScreenShader<0x240> {};
BSImagespaceShaderNonHDRBlur13 *BSImagespaceShaderNonHDRBlur13_ctor(void *);
struct BSImagespaceShaderNonHDRBlur15 : ScreenShader<0x240> {};
BSImagespaceShaderNonHDRBlur15 *BSImagespaceShaderNonHDRBlur15_ctor(void *);
struct BSImagespaceShaderBrightPassBlur3 : ScreenShader<0x240> {};
BSImagespaceShaderBrightPassBlur3 *BSImagespaceShaderBrightPassBlur3_ctor(void *);
struct BSImagespaceShaderBrightPassBlur5 : ScreenShader<0x240> {};
BSImagespaceShaderBrightPassBlur5 *BSImagespaceShaderBrightPassBlur5_ctor(void *);
struct BSImagespaceShaderBrightPassBlur7 : ScreenShader<0x240> {};
BSImagespaceShaderBrightPassBlur7 *BSImagespaceShaderBrightPassBlur7_ctor(void *);
struct BSImagespaceShaderBrightPassBlur9 : ScreenShader<0x240> {};
BSImagespaceShaderBrightPassBlur9 *BSImagespaceShaderBrightPassBlur9_ctor(void *);
struct BSImagespaceShaderBrightPassBlur11 : ScreenShader<0x240> {};
BSImagespaceShaderBrightPassBlur11 *BSImagespaceShaderBrightPassBlur11_ctor(void *);
struct BSImagespaceShaderBrightPassBlur13 : ScreenShader<0x240> {};
BSImagespaceShaderBrightPassBlur13 *BSImagespaceShaderBrightPassBlur13_ctor(void *);
struct BSImagespaceShaderBrightPassBlur15 : ScreenShader<0x240> {};
BSImagespaceShaderBrightPassBlur15 *BSImagespaceShaderBrightPassBlur15_ctor(void *);
struct BSImagespaceShaderBrightPassHDRBlurY15_180CS : ScreenShader<0x240> {};
BSImagespaceShaderBrightPassHDRBlurY15_180CS *BSImagespaceShaderBrightPassHDRBlurY15_180CS_ctor(void *);
struct BSImagespaceShaderBrightPassHDRBlurY15_270CS : ScreenShader<0x240> {};
BSImagespaceShaderBrightPassHDRBlurY15_270CS *BSImagespaceShaderBrightPassHDRBlurY15_270CS_ctor(void *);
struct BSImagespaceShaderBrightPassHDRBlurY15_1024CS : ScreenShader<0x240> {};
BSImagespaceShaderBrightPassHDRBlurY15_1024CS *BSImagespaceShaderBrightPassHDRBlurY15_1024CS_ctor(void *);
struct BSImagespaceShaderWaterDisplacementClearSimulation : ScreenShader<0x240> {};
BSImagespaceShaderWaterDisplacementClearSimulation *BSImagespaceShaderWaterDisplacementClearSimulation_ctor(void *);
struct BSImagespaceShaderWaterDisplacementTexOffset : ScreenShader<0x240> {};
BSImagespaceShaderWaterDisplacementTexOffset *BSImagespaceShaderWaterDisplacementTexOffset_ctor(void *);
struct BSImagespaceShaderWaterDisplacementWadingRipple : ScreenShader<0x240> {};
BSImagespaceShaderWaterDisplacementWadingRipple *BSImagespaceShaderWaterDisplacementWadingRipple_ctor(void *);
struct BSImagespaceShaderWaterDisplacementRainRipple : ScreenShader<0x240> {};
BSImagespaceShaderWaterDisplacementRainRipple *BSImagespaceShaderWaterDisplacementRainRipple_ctor(void *);
struct BSImagespaceShaderWaterWadingHeightmap : ScreenShader<0x240> {};
BSImagespaceShaderWaterWadingHeightmap *BSImagespaceShaderWaterWadingHeightmap_ctor(void *);
struct BSImagespaceShaderWaterRainHeightmap : ScreenShader<0x240> {};
BSImagespaceShaderWaterRainHeightmap *BSImagespaceShaderWaterRainHeightmap_ctor(void *);
struct BSImagespaceShaderWaterBlendHeightmaps : ScreenShader<0x240> {};
BSImagespaceShaderWaterBlendHeightmaps *BSImagespaceShaderWaterBlendHeightmaps_ctor(void *);
struct BSImagespaceShaderWaterSmoothHeightmap : ScreenShader<0x240> {};
BSImagespaceShaderWaterSmoothHeightmap *BSImagespaceShaderWaterSmoothHeightmap_ctor(void *);
struct BSImagespaceShaderWaterDisplacementNormals : ScreenShader<0x240> {};
BSImagespaceShaderWaterDisplacementNormals *BSImagespaceShaderWaterDisplacementNormals_ctor(void *);
struct BSImagespaceShaderNoiseScrollAndBlend : ScreenShader<0x240> {};
BSImagespaceShaderNoiseScrollAndBlend *BSImagespaceShaderNoiseScrollAndBlend_ctor(void *);
struct BSImagespaceShaderNoiseNormalmap : ScreenShader<0x240> {};
BSImagespaceShaderNoiseNormalmap *BSImagespaceShaderNoiseNormalmap_ctor(void *);
struct BSImagespaceShaderLocalMap : ScreenShader<0x240> {};
BSImagespaceShaderLocalMap *BSImagespaceShaderLocalMap_ctor(void *);
struct BSImagespaceShaderLocalMapCompanion : ScreenShader<0x240> {};
BSImagespaceShaderLocalMapCompanion *BSImagespaceShaderLocalMapCompanion_ctor(void *);
struct BSImagespaceShaderAlphaBlend : ScreenShader<0x240> {};
BSImagespaceShaderAlphaBlend *BSImagespaceShaderAlphaBlend_ctor(void *);
struct BSImagespaceShaderPipboyScreen : ScreenShader<0x240> {};
BSImagespaceShaderPipboyScreen *BSImagespaceShaderPipboyScreen_ctor(void *);
struct BSImagespaceShaderHUDGlass : ScreenShader<0x240> {};
BSImagespaceShaderHUDGlass *BSImagespaceShaderHUDGlass_ctor(void *);
struct BSImagespaceShaderHUDGlassDropShadow : ScreenShader<0x240> {};
BSImagespaceShaderHUDGlassDropShadow *BSImagespaceShaderHUDGlassDropShadow_ctor(void *);
struct BSImagespaceShaderHUDGlassBlurY : ScreenShader<0x240> {};
BSImagespaceShaderHUDGlassBlurY *BSImagespaceShaderHUDGlassBlurY_ctor(void *);
struct BSImagespaceShaderHUDGlassBlurX : ScreenShader<0x240> {};
BSImagespaceShaderHUDGlassBlurX *BSImagespaceShaderHUDGlassBlurX_ctor(void *);
struct BSImagespaceShaderHUDGlassMarkers : ScreenShader<0x260> {};
BSImagespaceShaderHUDGlassMarkers *BSImagespaceShaderHUDGlassMarkers_ctor(void *);
struct BSImagespaceShaderHUDGlassClear : ScreenShader<0x240> {};
BSImagespaceShaderHUDGlassClear *BSImagespaceShaderHUDGlassClear_ctor(void *);
struct BSImagespaceShaderHUDGlassCopy : ScreenShader<0x250> {};
BSImagespaceShaderHUDGlassCopy *BSImagespaceShaderHUDGlassCopy_ctor(void *);
struct BSImagespaceShaderVatsTargetDebug : ScreenShader<0x240> {};
BSImagespaceShaderVatsTargetDebug *BSImagespaceShaderVatsTargetDebug_ctor(void *);
struct BSImagespaceShaderVatsTarget : ScreenShader<0x240> {};
BSImagespaceShaderVatsTarget *BSImagespaceShaderVatsTarget_ctor(void *);
struct BSImagespaceShaderModMenuEffect : ScreenShader<0x240> {};
BSImagespaceShaderModMenuEffect *BSImagespaceShaderModMenuEffect_ctor(void *);
struct BSImagespaceShaderModMenuGlowComposite : ScreenShader<0x240> {};
BSImagespaceShaderModMenuGlowComposite *BSImagespaceShaderModMenuGlowComposite_ctor(void *);
struct BSImagespaceShaderAmbientOcclusion : ScreenShader<0x240> {};
BSImagespaceShaderAmbientOcclusion *BSImagespaceShaderAmbientOcclusion_ctor(void *);
struct BSImagespaceShaderAmbientOcclusionBlur : ScreenShader<0x240> {};
BSImagespaceShaderAmbientOcclusionBlur *BSImagespaceShaderAmbientOcclusionBlur_ctor(void *);
struct BSImagespaceShaderVLSSpotLight : ScreenShader<0x240> {};
BSImagespaceShaderVLSSpotLight *BSImagespaceShaderVLSSpotLight_ctor(void *);
struct BSImagespaceShaderVLSApplication : ScreenShader<0x240> {};
BSImagespaceShaderVLSApplication *BSImagespaceShaderVLSApplication_ctor(void *);
struct BSImagespaceShaderVLSComposite : ScreenShader<0x240> {};
BSImagespaceShaderVLSComposite *BSImagespaceShaderVLSComposite_ctor(void *);
struct BSImagespaceShaderVLSSliceCoord : ScreenShader<0x248> {};
BSImagespaceShaderVLSSliceCoord *BSImagespaceShaderVLSSliceCoord_ctor(void *);
struct BSImagespaceShaderVLSSliceInterp : ScreenShader<0x248> {};
BSImagespaceShaderVLSSliceInterp *BSImagespaceShaderVLSSliceInterp_ctor(void *);
struct BSImagespaceShaderVLSSliceStencil : ScreenShader<0x248> {};
BSImagespaceShaderVLSSliceStencil *BSImagespaceShaderVLSSliceStencil_ctor(void *);
struct BSImagespaceShaderVLSSliceScatterRay : ScreenShader<0x248> {};
BSImagespaceShaderVLSSliceScatterRay *BSImagespaceShaderVLSSliceScatterRay_ctor(void *);
struct BSImagespaceShaderVLSSliceScatterInterp : ScreenShader<0x240> {};
BSImagespaceShaderVLSSliceScatterInterp *BSImagespaceShaderVLSSliceScatterInterp_ctor(void *);
struct BSImagespaceShaderVLSScatterAccum : ScreenShader<0x248> {};
BSImagespaceShaderVLSScatterAccum *BSImagespaceShaderVLSScatterAccum_ctor(void *);
struct BSImagespaceShaderSAOCameraZ : ScreenShader<0x240> {};
BSImagespaceShaderSAOCameraZ *BSImagespaceShaderSAOCameraZ_ctor(void *);
struct BSImagespaceShaderSAOMinify : ScreenShader<0x240> {};
BSImagespaceShaderSAOMinify *BSImagespaceShaderSAOMinify_ctor(void *);
struct BSImagespaceShaderSAORawAO : ScreenShader<0x240> {};
BSImagespaceShaderSAORawAO *BSImagespaceShaderSAORawAO_ctor(void *);
struct BSImagespaceShaderSAOBlurH : ScreenShader<0x240> {};
BSImagespaceShaderSAOBlurH *BSImagespaceShaderSAOBlurH_ctor(void *);
struct BSImagespaceShaderSAOBlurV : ScreenShader<0x240> {};
BSImagespaceShaderSAOBlurV *BSImagespaceShaderSAOBlurV_ctor(void *);
struct BSImagespaceShaderSAORawAOEditor : ScreenShader<0x240> {};
BSImagespaceShaderSAORawAOEditor *BSImagespaceShaderSAORawAOEditor_ctor(void *);
struct BSImagespaceShaderSAOCameraZCS : ScreenShader<0x240> {};
BSImagespaceShaderSAOCameraZCS *BSImagespaceShaderSAOCameraZCS_ctor(void *);
struct BSImagespaceShaderSAOMinifyCS : ScreenShader<0x240> {};
BSImagespaceShaderSAOMinifyCS *BSImagespaceShaderSAOMinifyCS_ctor(void *);
struct BSImagespaceShaderSAOCameraAndMipsZCS : ScreenShader<0x240> {};
BSImagespaceShaderSAOCameraAndMipsZCS *BSImagespaceShaderSAOCameraAndMipsZCS_ctor(void *);
struct BSImagespaceShaderSAOMipsZCS : ScreenShader<0x240> {};
BSImagespaceShaderSAOMipsZCS *BSImagespaceShaderSAOMipsZCS_ctor(void *);
struct BSImagespaceShaderSAORawAOCS : ScreenShader<0x240> {};
BSImagespaceShaderSAORawAOCS *BSImagespaceShaderSAORawAOCS_ctor(void *);
struct BSImagespaceShaderSAOBlurHCS : ScreenShader<0x240> {};
BSImagespaceShaderSAOBlurHCS *BSImagespaceShaderSAOBlurHCS_ctor(void *);
struct BSImagespaceShaderSAOBlurVCS : ScreenShader<0x240> {};
BSImagespaceShaderSAOBlurVCS *BSImagespaceShaderSAOBlurVCS_ctor(void *);
struct BSImagespaceShaderMotionBlur : ScreenShader<0x240> {};
BSImagespaceShaderMotionBlur *BSImagespaceShaderMotionBlur_ctor(void *);
struct BSImagespaceShaderTemporalAA : ScreenShader<0x240> {};
BSImagespaceShaderTemporalAA *BSImagespaceShaderTemporalAA_ctor(void *);
struct BSImagespaceShaderTemporalAAPipboy : ScreenShader<0x240> {};
BSImagespaceShaderTemporalAAPipboy *BSImagespaceShaderTemporalAAPipboy_ctor(void *);
struct BSImagespaceShaderTemporalAAPowerArmorPipboy : ScreenShader<0x240> {};
BSImagespaceShaderTemporalAAPowerArmorPipboy *BSImagespaceShaderTemporalAAPowerArmorPipboy_ctor(void *);
struct BSImagespaceShaderGammaCorrect : ScreenShader<0x240> {};
BSImagespaceShaderGammaCorrect *BSImagespaceShaderGammaCorrect_ctor(void *);
struct BSImagespaceShaderGammaLinearize : ScreenShader<0x240> {};
BSImagespaceShaderGammaLinearize *BSImagespaceShaderGammaLinearize_ctor(void *);
struct BSImagespaceShaderGammaCorrectResize : ScreenShader<0x240> {};
BSImagespaceShaderGammaCorrectResize *BSImagespaceShaderGammaCorrectResize_ctor(void *);
struct BSImagespaceShaderSunbeams : ScreenShader<0x240> {};
BSImagespaceShaderSunbeams *BSImagespaceShaderSunbeams_ctor(void *);
struct BSImagespaceShaderSSLRRaytracing : ScreenShader<0x240> {};
BSImagespaceShaderSSLRRaytracing *BSImagespaceShaderSSLRRaytracing_ctor(void *);
struct BSImagespaceShaderSSLRBlurH : ScreenShader<0x240> {};
BSImagespaceShaderSSLRBlurH *BSImagespaceShaderSSLRBlurH_ctor(void *);
struct BSImagespaceShaderSSLRBlurV : ScreenShader<0x240> {};
BSImagespaceShaderSSLRBlurV *BSImagespaceShaderSSLRBlurV_ctor(void *);
struct BSImagespaceShaderSSLRPrepass : ScreenShader<0x240> {};
BSImagespaceShaderSSLRPrepass *BSImagespaceShaderSSLRPrepass_ctor(void *);
struct BSImagespaceShaderDepthOfFieldFogged : ScreenShader<0x240> {};
BSImagespaceShaderDepthOfFieldFogged *BSImagespaceShaderDepthOfFieldFogged_ctor(void *);
struct BSImagespaceShaderDepthOfFieldSplitScreen : ScreenShader<0x240> {};
BSImagespaceShaderDepthOfFieldSplitScreen *BSImagespaceShaderDepthOfFieldSplitScreen_ctor(void *);
struct BSImagespaceShaderDistantBlurFogged : ScreenShader<0x240> {};
BSImagespaceShaderDistantBlurFogged *BSImagespaceShaderDistantBlurFogged_ctor(void *);
struct BSImagespaceShaderLensFlare : ScreenShader<0x350> {};
BSImagespaceShaderLensFlare *BSImagespaceShaderLensFlare_ctor(void *);
struct BSImagespaceShaderRainSplash : ScreenShader<0x240> {};
BSImagespaceShaderRainSplash *BSImagespaceShaderRainSplash_ctor(void *);
struct BSImagespaceShaderRainSplashUpdate : ScreenShader<0x240> {};
BSImagespaceShaderRainSplashUpdate *BSImagespaceShaderRainSplashUpdate_ctor(void *);
struct BSImagespaceShaderRainSplashDraw : ScreenShader<0x240> {};
BSImagespaceShaderRainSplashDraw *BSImagespaceShaderRainSplashDraw_ctor(void *);
struct BSImagespaceShaderLensFlareVisibility : ScreenShader<0x240> {};
BSImagespaceShaderLensFlareVisibility *BSImagespaceShaderLensFlareVisibility_ctor(void *);
struct BSImagespaceShaderUpsampleDynamicResolution : ScreenShader<0x240> {};
BSImagespaceShaderUpsampleDynamicResolution *BSImagespaceShaderUpsampleDynamicResolution_ctor(void *);
struct BSImagespaceShaderBlurY3_270CS : ScreenShader<0x240> {};
BSImagespaceShaderBlurY3_270CS *BSImagespaceShaderBlurY3_270CS_ctor(void *);
struct BSImagespaceShaderBlurY5_270CS : ScreenShader<0x240> {};
BSImagespaceShaderBlurY5_270CS *BSImagespaceShaderBlurY5_270CS_ctor(void *);
struct BSImagespaceShaderBlurY7_270CS : ScreenShader<0x240> {};
BSImagespaceShaderBlurY7_270CS *BSImagespaceShaderBlurY7_270CS_ctor(void *);
struct BSImagespaceShaderBlurY9_270CS : ScreenShader<0x240> {};
BSImagespaceShaderBlurY9_270CS *BSImagespaceShaderBlurY9_270CS_ctor(void *);
struct BSImagespaceShaderBlurY11_270CS : ScreenShader<0x240> {};
BSImagespaceShaderBlurY11_270CS *BSImagespaceShaderBlurY11_270CS_ctor(void *);
struct BSImagespaceShaderBlurY13_270CS : ScreenShader<0x240> {};
BSImagespaceShaderBlurY13_270CS *BSImagespaceShaderBlurY13_270CS_ctor(void *);
struct BSImagespaceShaderBlurY15_270CS : ScreenShader<0x240> {};
BSImagespaceShaderBlurY15_270CS *BSImagespaceShaderBlurY15_270CS_ctor(void *);
struct BSImagespaceShaderBlurX3_480CS : ScreenShader<0x240> {};
BSImagespaceShaderBlurX3_480CS *BSImagespaceShaderBlurX3_480CS_ctor(void *);
struct BSImagespaceShaderBlurX5_480CS : ScreenShader<0x240> {};
BSImagespaceShaderBlurX5_480CS *BSImagespaceShaderBlurX5_480CS_ctor(void *);
struct BSImagespaceShaderBlurX7_480CS : ScreenShader<0x240> {};
BSImagespaceShaderBlurX7_480CS *BSImagespaceShaderBlurX7_480CS_ctor(void *);
struct BSImagespaceShaderBlurX9_480CS : ScreenShader<0x240> {};
BSImagespaceShaderBlurX9_480CS *BSImagespaceShaderBlurX9_480CS_ctor(void *);
struct BSImagespaceShaderBlurX11_480CS : ScreenShader<0x240> {};
BSImagespaceShaderBlurX11_480CS *BSImagespaceShaderBlurX11_480CS_ctor(void *);
struct BSImagespaceShaderBlurX13_480CS : ScreenShader<0x240> {};
BSImagespaceShaderBlurX13_480CS *BSImagespaceShaderBlurX13_480CS_ctor(void *);
struct BSImagespaceShaderBlurX15_480CS : ScreenShader<0x240> {};
BSImagespaceShaderBlurX15_480CS *BSImagespaceShaderBlurX15_480CS_ctor(void *);
struct BSImagespaceShaderBrightPassBlurY3_270CS : ScreenShader<0x240> {};
BSImagespaceShaderBrightPassBlurY3_270CS *BSImagespaceShaderBrightPassBlurY3_270CS_ctor(void *);
struct BSImagespaceShaderBrightPassBlurY5_270CS : ScreenShader<0x240> {};
BSImagespaceShaderBrightPassBlurY5_270CS *BSImagespaceShaderBrightPassBlurY5_270CS_ctor(void *);
struct BSImagespaceShaderBrightPassBlurY7_270CS : ScreenShader<0x240> {};
BSImagespaceShaderBrightPassBlurY7_270CS *BSImagespaceShaderBrightPassBlurY7_270CS_ctor(void *);
struct BSImagespaceShaderBrightPassBlurY9_270CS : ScreenShader<0x240> {};
BSImagespaceShaderBrightPassBlurY9_270CS *BSImagespaceShaderBrightPassBlurY9_270CS_ctor(void *);
struct BSImagespaceShaderBrightPassBlurY11_270CS : ScreenShader<0x240> {};
BSImagespaceShaderBrightPassBlurY11_270CS *BSImagespaceShaderBrightPassBlurY11_270CS_ctor(void *);
struct BSImagespaceShaderBrightPassBlurY13_270CS : ScreenShader<0x240> {};
BSImagespaceShaderBrightPassBlurY13_270CS *BSImagespaceShaderBrightPassBlurY13_270CS_ctor(void *);
struct BSImagespaceShaderBrightPassBlurY15_270CS : ScreenShader<0x240> {};
BSImagespaceShaderBrightPassBlurY15_270CS *BSImagespaceShaderBrightPassBlurY15_270CS_ctor(void *);

void ImageSpaceManager::InitEffects() {
    AllocationContext context(31);
    Set(5, Create(ImageSpaceEffectRefraction_ctor));
    Set(11, Create(ImageSpaceEffectGetHit_ctor));
    Set(15, Create(BSImagespaceShaderGammaCorrectLUT_ctor));
    Set(17, Create(BSImagespaceShaderFXAA_ctor));
    Set(3, Create(ImageSpaceEffectHDR_ctor));
    Set(4, Create(ImageSpaceEffectHDRCS_ctor));
    Set(6, Create(ImageSpaceEffectDepthOfField_ctor));
    Set(7, Create(ImageSpaceEffectDepthOfFieldSplitScreen_ctor));
    Set(20, Create(ImageSpaceEffectBokehDepthOfField_ctor));
    Set(9, Create(ImageSpaceEffectFullScreenBlur_ctor));
    Set(8, Create(ImageSpaceEffectRadialBlur_ctor));
    Set(22, Create(ImageSpaceEffectMap_ctor));
    Set(61, Create(ImageSpaceEffectWaterDisplacement_ctor));
    Set(62, Create(ImageSpaceEffectNoise_ctor));
    Set(66, Create(ImageSpaceEffectPipboyScreen_ctor));
    Set(67, Create(ImageSpaceEffectHUDGlass_ctor));
    Set(12, Create(ImageSpaceEffectVatsTarget_ctor));
    Set(68, Create(ImageSpaceEffectModMenu_ctor));
    Set(69, Create(ImageSpaceEffectAmbientOcclusion_ctor));
    Set(70, Create(ImageSpaceEffectScalableAmbientObscurance_ctor));
    Set(71, Create(ImageSpaceEffectScalableAmbientObscuranceCS_ctor));
    ImageSpaceEffectScalableAmbientObscuranceCS_Init();
    Set(10, Create(ImageSpaceEffectMotionBlur_ctor));
    Set(2, Create(ImageSpaceEffectSunbeams_ctor));
    Set(13, Create(ImageSpaceEffectFullScreenColor_ctor));
    Set(18, Create(ImageSpaceEffectTemporalAA_ctor));
    Set(21, Create(ImageSpaceEffectUpsampleDynamicResolution_ctor));
    Set(63, Create(ImageSpaceEffectRainSplash_ctor));
    Set(64, Create(ImageSpaceEffectVLSLight_ctor));
    Set(65, Create(ImageSpaceEffectVLS_ctor));
    for (int i = 0; i < 7; ++i) {
        ImageSpaceEffectBlur *blur = Create(ImageSpaceEffectBlur_ctor);
        blur->SetRadius(i + 1);
        blur->SetHorizontal(false);
        Set(23 + i, blur);
        blur = Create(ImageSpaceEffectBlur_ctor);
        blur->SetRadius(i + 1);
        blur->SetHorizontal(true);
        Set(37 + i, blur);
        blur = Create(ImageSpaceEffectBlur_ctor);
        blur->SetRadius(i + 1);
        blur->SetHorizontal(false);
        blur->SetScaleMode(false);
        Set(30 + i, blur);
    }
    for (int i = 0; i < 7; ++i) {
        ImageSpaceEffectBlur *blur = Create(ImageSpaceEffectBlur_ctor);
        blur->SetRadius(i + 1);
        blur->SetHorizontal(false);
        blur->SetComputeMode(true);
        Set(47 + i, blur);
        blur = Create(ImageSpaceEffectBlur_ctor);
        blur->SetRadius(i + 1);
        blur->SetHorizontal(true);
        blur->SetComputeMode(true);
        Set(54 + i, blur);
    }
    {
        ImageSpaceEffectBlurCS *blur = Create(ImageSpaceEffectBlurCS_ctor);
        blur->SetRadius(7);
        blur->SetHorizontal(true);
        blur->SetWidth(320);
        blur->SetHeight(180);
        Set(44, blur);
    }
    {
        ImageSpaceEffectBlurCS *blur = Create(ImageSpaceEffectBlurCS_ctor);
        blur->SetRadius(7);
        blur->SetHorizontal(true);
        blur->SetWidth(480);
        blur->SetHeight(270);
        Set(45, blur);
    }
    {
        ImageSpaceEffectBlurCS *blur = Create(ImageSpaceEffectBlurCS_ctor);
        blur->SetRadius(7);
        blur->SetHorizontal(true);
        blur->SetWidth(1024);
        blur->SetHeight(1024);
        Set(46, blur);
    }
    Set(72, Create(BSImagespaceShaderCopy_ctor));
    Set(73, Create(BSImagespaceShaderCopyScaleBias_ctor));
    Set(74, Create(BSImagespaceShaderCopyVisAlpha_ctor));
    Set(80, Create(BSImagespaceShaderRefraction_ctor));
    Set(81, Create(BSImagespaceShaderDoubleVision_ctor));
    Set(82, Create(BSImagespaceShaderTextureMask_ctor));
    Set(86, Create(BSImagespaceShaderDepthOfField_ctor));
    Set(89, Create(BSImagespaceShaderBokehDepthOfFieldPass1_ctor));
    Set(90, Create(BSImagespaceShaderBokehDepthOfFieldPass2_ctor));
    Set(91, Create(BSImagespaceShaderBokehDepthOfFieldPass3_ctor));
    Set(92, Create(BSImagespaceShaderBokehDepthOfFieldPass4_ctor));
    Set(93, Create(BSImagespaceShaderBokehDepthOfFieldPass4Fogged_ctor));
    Set(94, Create(BSImagespaceShaderDistantBlur_ctor));
    Set(205, Create(BSImagespaceShaderFullScreenColor_ctor));
    Set(83, Create(BSImagespaceShaderMap_ctor));
    Set(96, Create(BSImagespaceShaderRadialBlur_ctor));
    Set(97, Create(BSImagespaceShaderRadialBlurMedium_ctor));
    Set(98, Create(BSImagespaceShaderRadialBlurHigh_ctor));
    Set(75, Create(BSImagespaceShaderGreyScale_ctor));
    Set(76, Create(BSImagespaceShaderDownsampleDepth_ctor));
    Set(77, Create(BSImagespaceShaderCopyStencil_ctor));
    Set(78, Create(BSImagespaceShaderCopyWaterMask_ctor));
    Set(79, Create(BSImagespaceShaderCopyShadowMapToArray_ctor));
    Set(99, Create(BSImagespaceShaderHDRTonemapBlendCinematic_ctor));
    Set(100, Create(BSImagespaceShaderHDRTonemapBlendCinematicFade_ctor));
    Set(101, Create(BSImagespaceShaderHDRDownSample16_ctor));
    Set(102, Create(BSImagespaceShaderHDRDownSample4_ctor));
    Set(103, Create(BSImagespaceShaderHDRDownSample16Lum_ctor));
    Set(104, Create(BSImagespaceShaderHDRDownSample4RGB2Lum_ctor));
    Set(106, Create(BSImagespaceShaderHDRDownSample4LightAdapt_ctor));
    Set(105, Create(BSImagespaceShaderHDRDownSample4LumClamp_ctor));
    Set(108, Create(BSImagespaceShaderHDRDownSample16LightAdapt_ctor));
    Set(107, Create(BSImagespaceShaderHDRDownSample16LumClamp_ctor));
    Set(109, Create(BSImagespaceShaderHDRDownSample4CS_ctor));
    Set(110, Create(BSImagespaceShaderHDRDownSample64RGB2LumCS_ctor));
    Set(111, Create(BSImagespaceShaderHDRDownSample4LumCS_ctor));
    Set(112, Create(BSImagespaceShaderHDRDownSample16LumCS_ctor));
    Set(113, Create(BSImagespaceShaderHDRDownSample2LightAdaptCS_ctor));
    Set(114, Create(BSImagespaceShaderBlur3_ctor));
    Set(115, Create(BSImagespaceShaderBlur5_ctor));
    Set(116, Create(BSImagespaceShaderBlur7_ctor));
    Set(117, Create(BSImagespaceShaderBlur9_ctor));
    Set(118, Create(BSImagespaceShaderBlur11_ctor));
    Set(119, Create(BSImagespaceShaderBlur13_ctor));
    Set(120, Create(BSImagespaceShaderBlur15_ctor));
    ImageSpaceManager_AddEffect(this, 121, Create(BSImagespaceShaderHDRBlurX15_320CS_ctor));
    ImageSpaceManager_AddEffect(this, 122, Create(BSImagespaceShaderHDRBlurX15_480CS_ctor));
    ImageSpaceManager_AddEffect(this, 123, Create(BSImagespaceShaderHDRBlurX15_1024CS_ctor));
    ImageSpaceManager_AddEffect(this, 124, Create(BSImagespaceShaderNonHDRBlur3_ctor));
    ImageSpaceManager_AddEffect(this, 125, Create(BSImagespaceShaderNonHDRBlur5_ctor));
    ImageSpaceManager_AddEffect(this, 126, Create(BSImagespaceShaderNonHDRBlur7_ctor));
    ImageSpaceManager_AddEffect(this, 127, Create(BSImagespaceShaderNonHDRBlur9_ctor));
    ImageSpaceManager_AddEffect(this, 128, Create(BSImagespaceShaderNonHDRBlur11_ctor));
    ImageSpaceManager_AddEffect(this, 129, Create(BSImagespaceShaderNonHDRBlur13_ctor));
    ImageSpaceManager_AddEffect(this, 130, Create(BSImagespaceShaderNonHDRBlur15_ctor));
    ImageSpaceManager_AddEffect(this, 131, Create(BSImagespaceShaderBrightPassBlur3_ctor));
    ImageSpaceManager_AddEffect(this, 132, Create(BSImagespaceShaderBrightPassBlur5_ctor));
    ImageSpaceManager_AddEffect(this, 133, Create(BSImagespaceShaderBrightPassBlur7_ctor));
    ImageSpaceManager_AddEffect(this, 134, Create(BSImagespaceShaderBrightPassBlur9_ctor));
    ImageSpaceManager_AddEffect(this, 135, Create(BSImagespaceShaderBrightPassBlur11_ctor));
    ImageSpaceManager_AddEffect(this, 136, Create(BSImagespaceShaderBrightPassBlur13_ctor));
    ImageSpaceManager_AddEffect(this, 137, Create(BSImagespaceShaderBrightPassBlur15_ctor));
    ImageSpaceManager_AddEffect(this, 138, Create(BSImagespaceShaderBrightPassHDRBlurY15_180CS_ctor));
    ImageSpaceManager_AddEffect(this, 139, Create(BSImagespaceShaderBrightPassHDRBlurY15_270CS_ctor));
    ImageSpaceManager_AddEffect(this, 140, Create(BSImagespaceShaderBrightPassHDRBlurY15_1024CS_ctor));
    ImageSpaceManager_AddEffect(this, 141, Create(BSImagespaceShaderWaterDisplacementClearSimulation_ctor));
    ImageSpaceManager_AddEffect(this, 142, Create(BSImagespaceShaderWaterDisplacementTexOffset_ctor));
    ImageSpaceManager_AddEffect(this, 143, Create(BSImagespaceShaderWaterDisplacementWadingRipple_ctor));
    ImageSpaceManager_AddEffect(this, 144, Create(BSImagespaceShaderWaterDisplacementRainRipple_ctor));
    ImageSpaceManager_AddEffect(this, 145, Create(BSImagespaceShaderWaterWadingHeightmap_ctor));
    ImageSpaceManager_AddEffect(this, 146, Create(BSImagespaceShaderWaterRainHeightmap_ctor));
    ImageSpaceManager_AddEffect(this, 147, Create(BSImagespaceShaderWaterBlendHeightmaps_ctor));
    ImageSpaceManager_AddEffect(this, 148, Create(BSImagespaceShaderWaterSmoothHeightmap_ctor));
    ImageSpaceManager_AddEffect(this, 149, Create(BSImagespaceShaderWaterDisplacementNormals_ctor));
    ImageSpaceManager_AddEffect(this, 150, Create(BSImagespaceShaderNoiseScrollAndBlend_ctor));
    ImageSpaceManager_AddEffect(this, 151, Create(BSImagespaceShaderNoiseNormalmap_ctor));
    ImageSpaceManager_AddEffect(this, 152, Create(BSImagespaceShaderLocalMap_ctor));
    ImageSpaceManager_AddEffect(this, 153, Create(BSImagespaceShaderLocalMapCompanion_ctor));
    ImageSpaceManager_AddEffect(this, 154, Create(BSImagespaceShaderAlphaBlend_ctor));
    ImageSpaceManager_AddEffect(this, 155, Create(BSImagespaceShaderPipboyScreen_ctor));
    ImageSpaceManager_AddEffect(this, 156, Create(BSImagespaceShaderHUDGlass_ctor));
    ImageSpaceManager_AddEffect(this, 157, Create(BSImagespaceShaderHUDGlassDropShadow_ctor));
    ImageSpaceManager_AddEffect(this, 158, Create(BSImagespaceShaderHUDGlassBlurY_ctor));
    ImageSpaceManager_AddEffect(this, 159, Create(BSImagespaceShaderHUDGlassBlurX_ctor));
    ImageSpaceManager_AddEffect(this, 160, Create(BSImagespaceShaderHUDGlassMarkers_ctor));
    ImageSpaceManager_AddEffect(this, 206, Create(BSImagespaceShaderHUDGlassClear_ctor));
    ImageSpaceManager_AddEffect(this, 207, Create(BSImagespaceShaderHUDGlassCopy_ctor));
    ImageSpaceManager_AddEffect(this, 161, Create(BSImagespaceShaderVatsTargetDebug_ctor));
    ImageSpaceManager_AddEffect(this, 162, Create(BSImagespaceShaderVatsTarget_ctor));
    ImageSpaceManager_AddEffect(this, 163, Create(BSImagespaceShaderModMenuEffect_ctor));
    ImageSpaceManager_AddEffect(this, 164, Create(BSImagespaceShaderModMenuGlowComposite_ctor));
    ImageSpaceManager_AddEffect(this, 165, Create(BSImagespaceShaderAmbientOcclusion_ctor));
    ImageSpaceManager_AddEffect(this, 166, Create(BSImagespaceShaderAmbientOcclusionBlur_ctor));
    ImageSpaceManager_AddEffect(this, 167, Create(BSImagespaceShaderVLSSpotLight_ctor));
    ImageSpaceManager_AddEffect(this, 168, Create(BSImagespaceShaderVLSApplication_ctor));
    ImageSpaceManager_AddEffect(this, 169, Create(BSImagespaceShaderVLSComposite_ctor));
    ImageSpaceManager_AddEffect(this, 170, Create(BSImagespaceShaderVLSSliceCoord_ctor));
    ImageSpaceManager_AddEffect(this, 171, Create(BSImagespaceShaderVLSSliceInterp_ctor));
    ImageSpaceManager_AddEffect(this, 172, Create(BSImagespaceShaderVLSSliceStencil_ctor));
    ImageSpaceManager_AddEffect(this, 173, Create(BSImagespaceShaderVLSSliceScatterRay_ctor));
    ImageSpaceManager_AddEffect(this, 174, Create(BSImagespaceShaderVLSSliceScatterInterp_ctor));
    ImageSpaceManager_AddEffect(this, 175, Create(BSImagespaceShaderVLSScatterAccum_ctor));
    ImageSpaceManager_AddEffect(this, 176, Create(BSImagespaceShaderSAOCameraZ_ctor));
    ImageSpaceManager_AddEffect(this, 177, Create(BSImagespaceShaderSAOMinify_ctor));
    ImageSpaceManager_AddEffect(this, 178, Create(BSImagespaceShaderSAORawAO_ctor));
    ImageSpaceManager_AddEffect(this, 179, Create(BSImagespaceShaderSAOBlurH_ctor));
    ImageSpaceManager_AddEffect(this, 180, Create(BSImagespaceShaderSAOBlurV_ctor));
    ImageSpaceManager_AddEffect(this, 181, Create(BSImagespaceShaderSAORawAOEditor_ctor));
    ImageSpaceManager_AddEffect(this, 182, Create(BSImagespaceShaderSAOCameraZCS_ctor));
    ImageSpaceManager_AddEffect(this, 183, Create(BSImagespaceShaderSAOMinifyCS_ctor));
    ImageSpaceManager_AddEffect(this, 184, Create(BSImagespaceShaderSAOCameraAndMipsZCS_ctor));
    ImageSpaceManager_AddEffect(this, 185, Create(BSImagespaceShaderSAOMipsZCS_ctor));
    ImageSpaceManager_AddEffect(this, 186, Create(BSImagespaceShaderSAORawAOCS_ctor));
    ImageSpaceManager_AddEffect(this, 187, Create(BSImagespaceShaderSAOBlurHCS_ctor));
    ImageSpaceManager_AddEffect(this, 188, Create(BSImagespaceShaderSAOBlurVCS_ctor));
    ImageSpaceManager_AddEffect(this, 189, Create(BSImagespaceShaderMotionBlur_ctor));
    ImageSpaceManager_AddEffect(this, 190, Create(BSImagespaceShaderTemporalAA_ctor));
    ImageSpaceManager_AddEffect(this, 191, Create(BSImagespaceShaderTemporalAAPipboy_ctor));
    ImageSpaceManager_AddEffect(this, 192, Create(BSImagespaceShaderTemporalAAPowerArmorPipboy_ctor));
    ImageSpaceManager_AddEffect(this, 14, Create(BSImagespaceShaderGammaCorrect_ctor));
    ImageSpaceManager_AddEffect(this, 193, Create(BSImagespaceShaderGammaLinearize_ctor));
    ImageSpaceManager_AddEffect(this, 16, Create(BSImagespaceShaderGammaCorrectResize_ctor));
    ImageSpaceManager_AddEffect(this, 194, Create(BSImagespaceShaderSunbeams_ctor));
    ImageSpaceManager_AddEffect(this, 196, Create(BSImagespaceShaderSSLRRaytracing_ctor));
    ImageSpaceManager_AddEffect(this, 197, Create(BSImagespaceShaderSSLRBlurH_ctor));
    ImageSpaceManager_AddEffect(this, 198, Create(BSImagespaceShaderSSLRBlurV_ctor));
    ImageSpaceManager_AddEffect(this, 195, Create(BSImagespaceShaderSSLRPrepass_ctor));
    ImageSpaceManager_AddEffect(this, 87, Create(BSImagespaceShaderDepthOfFieldFogged_ctor));
    ImageSpaceManager_AddEffect(this, 88, Create(BSImagespaceShaderDepthOfFieldSplitScreen_ctor));
    ImageSpaceManager_AddEffect(this, 95, Create(BSImagespaceShaderDistantBlurFogged_ctor));
    ImageSpaceManager_AddEffect(this, 199, Create(BSImagespaceShaderLensFlare_ctor));
    ImageSpaceManager_AddEffect(this, 200, Create(BSImagespaceShaderRainSplash_ctor));
    ImageSpaceManager_AddEffect(this, 201, Create(BSImagespaceShaderRainSplashUpdate_ctor));
    ImageSpaceManager_AddEffect(this, 202, Create(BSImagespaceShaderRainSplashDraw_ctor));
    ImageSpaceManager_AddEffect(this, 203, Create(BSImagespaceShaderLensFlareVisibility_ctor));
    ImageSpaceManager_AddEffect(this, 204, Create(BSImagespaceShaderUpsampleDynamicResolution_ctor));
    ImageSpaceManager_AddEffect(this, 208, Create(BSImagespaceShaderBlurY3_270CS_ctor));
    ImageSpaceManager_AddEffect(this, 209, Create(BSImagespaceShaderBlurY5_270CS_ctor));
    ImageSpaceManager_AddEffect(this, 210, Create(BSImagespaceShaderBlurY7_270CS_ctor));
    ImageSpaceManager_AddEffect(this, 211, Create(BSImagespaceShaderBlurY9_270CS_ctor));
    ImageSpaceManager_AddEffect(this, 212, Create(BSImagespaceShaderBlurY11_270CS_ctor));
    ImageSpaceManager_AddEffect(this, 213, Create(BSImagespaceShaderBlurY13_270CS_ctor));
    ImageSpaceManager_AddEffect(this, 214, Create(BSImagespaceShaderBlurY15_270CS_ctor));
    ImageSpaceManager_AddEffect(this, 216, Create(BSImagespaceShaderBlurX3_480CS_ctor));
    ImageSpaceManager_AddEffect(this, 217, Create(BSImagespaceShaderBlurX5_480CS_ctor));
    ImageSpaceManager_AddEffect(this, 218, Create(BSImagespaceShaderBlurX7_480CS_ctor));
    ImageSpaceManager_AddEffect(this, 219, Create(BSImagespaceShaderBlurX9_480CS_ctor));
    ImageSpaceManager_AddEffect(this, 220, Create(BSImagespaceShaderBlurX11_480CS_ctor));
    ImageSpaceManager_AddEffect(this, 221, Create(BSImagespaceShaderBlurX13_480CS_ctor));
    ImageSpaceManager_AddEffect(this, 222, Create(BSImagespaceShaderBlurX15_480CS_ctor));
    ImageSpaceManager_AddEffect(this, 224, Create(BSImagespaceShaderBrightPassBlurY3_270CS_ctor));
    ImageSpaceManager_AddEffect(this, 225, Create(BSImagespaceShaderBrightPassBlurY5_270CS_ctor));
    ImageSpaceManager_AddEffect(this, 226, Create(BSImagespaceShaderBrightPassBlurY7_270CS_ctor));
    ImageSpaceManager_AddEffect(this, 227, Create(BSImagespaceShaderBrightPassBlurY9_270CS_ctor));
    ImageSpaceManager_AddEffect(this, 228, Create(BSImagespaceShaderBrightPassBlurY11_270CS_ctor));
    ImageSpaceManager_AddEffect(this, 229, Create(BSImagespaceShaderBrightPassBlurY13_270CS_ctor));
    ImageSpaceManager_AddEffect(this, 230, Create(BSImagespaceShaderBrightPassBlurY15_270CS_ctor));
    context.Leave();
}
}   // namespace ns_ImageSpaceManager_InitEffects

// @f4 0x1427e0e70  bsshader/ImageSpaceManager.cpp:519
namespace ns_ImageSpaceManager_InitGeometry {


// The white colour of the renderer (NiColorA::WHITE).  // src: PDB 1.10.155
extern const NiColorA NiColorA_WHITE;

// Screen area ratios of the current render target.  // src: PDB 1.10.155
extern float BSGraphics_gRenderTargetManager_fDynamicWidthRatio;
extern float BSGraphics_gRenderTargetManager_fDynamicHeightRatio;

// Memory allocation tag of the calling thread.
extern __declspec(thread) int etMemContextS;

// Keeps the calling thread's allocation tag and puts it back when restored.
struct AllocationTagScope
{
    int iSaved;
    AllocationTagScope(int iTag) : iSaved(etMemContextS) { etMemContextS = iTag; }
};

// One vertex of the dynamic screen shape, as it is locked for writing.
struct DynamicScreenVertex
{
    unsigned int uiColor;     // 0x00
    unsigned short usPosZ;    // 0x04
    unsigned short usHalfU;   // 0x06
    unsigned short usHalfV;   // 0x08
    unsigned short usPad0A;   // 0x0a
};


class BSDynamicTriShape;

// BSTriShape, only the virtual slots this file calls.  // src: CommonLibF4
class BSTriShape : public NiRefObject
{
public:
    virtual void GetRTTI();  // 0x10
    virtual void Unk03();  // 0x18
    virtual void Unk04();  // 0x20
    virtual void IsSwitchNode();  // 0x28
    virtual void IsFadeNode();  // 0x30
    virtual void IsMultiBoundNode();  // 0x38
    virtual void IsGeometry();  // 0x40
    virtual void IsTriStrips();  // 0x48
    virtual void IsTriShape();  // 0x50
    virtual BSDynamicTriShape* IsDynamicTriShape(); // 0x58
};

// BSDynamicTriShape, only the vertex buffer entry points this file calls.  // src: CommonLibF4
class BSDynamicTriShape
{
public:
    DynamicScreenVertex* LockDynamicData();
    void UnlockDynamicData();
};


struct NiRectInt
{
    int left;
    int right;
    int top;
    int bottom;
};

// ImageSpaceManager  // src: PDB 1.10.155
class ImageSpaceManager
{
protected:
    void InitGeometry();

private:
    NiRectInt ScissorRect;                           // 0x00
    unsigned char pEffectList[0x18];                 // 0x10  NiTPrimitiveArray<ImageSpaceEffect*>
    NiPointer<BSTriShape> spScreenTriShape;          // 0x28
    NiPointer<BSTriShape> spScreenTriShapeColors;    // 0x30
    NiPointer<BSTriShape> spDynamicScreenTriShape;   // 0x38
    NiPointer<BSTriShape> spPartialScreenTriShape;    // 0x40
};

BSTriShape* BSGraphics_Utility_CreateTriShape(unsigned int auiType, const unsigned short* apusIndices, unsigned int auiVertexCount,
                          const NiPoint3* apkPositions, const NiPoint2* apkTexCoords, const void* apUnused6,
                          const void* apUnused7, const void* apUnused8, const void* apUnused9, const void* apUnused10,
                          const NiColorA* apkColors, const void* apUnused12, const void* apUnused13,
                          const void* apUnused14, const void* apUnused15, bool abUnused16);
BSTriShape* BSGraphics_Utility_CreateDynamicTriShape(unsigned int auiType, unsigned int auiUnused2, const unsigned short* apusIndices,
                          unsigned int auiVertexCount, const NiPoint3* apkPositions, const NiPoint2* apkTexCoords,
                          const void* apUnused7, const void* apUnused8, const void* apUnused9, const void* apUnused10,
                          const void* apUnused11, const void* apUnused12, const void* apUnused13,
                          const void* apUnused14, const void* apUnused15, const void* apUnused16);
unsigned short DirectX_PackedVector_XMConvertFloatToHalf(float afValue);

// src: PC_PDB_2019 0x1427e0e70
void ImageSpaceManager::InitGeometry()
{
    AllocationTagScope kTagScope(0x1f);

    unsigned short partialindices[6];
    NiPoint2 texcoord[3];
    NiPoint3 pos[3];
    NiPoint2 partialtexcoord[4];
    NiPoint3 partialpos[4];
    NiColorA colors[3];
    unsigned short pindices[3];

    partialpos[0].x = -1.0f;
    partialpos[0].y = 1.0f;
    partialpos[0].z = 0.0f;
    partialpos[1].x = -1.0f;
    partialpos[1].y = -1.0f;
    partialpos[1].z = 0.0f;
    partialpos[2].x = 1.0f;
    partialpos[2].y = -1.0f;
    partialpos[2].z = 0.0f;
    partialpos[3].x = 1.0f;
    partialpos[3].y = 1.0f;
    partialpos[3].z = 0.0f;

    partialtexcoord[0].x = 0.0f;
    partialtexcoord[0].y = 0.0f;
    partialtexcoord[1].x = 0.0f;
    partialtexcoord[1].y = 1.0f;
    partialtexcoord[2].x = 1.0f;
    partialtexcoord[2].y = 1.0f;
    partialtexcoord[3].x = 1.0f;
    partialtexcoord[3].y = 0.0f;

    partialindices[0] = 0;
    partialindices[1] = 1;
    partialindices[2] = 2;
    partialindices[3] = 0;
    partialindices[4] = 2;
    partialindices[5] = 3;

    this->spPartialScreenTriShape = BSGraphics_Utility_CreateTriShape(2, partialindices, 4, partialpos, partialtexcoord,
                                                  nullptr, nullptr, nullptr, nullptr, nullptr, nullptr,
                                                  nullptr, nullptr, nullptr, nullptr, false);

    pos[0].x = -1.0f;
    pos[0].y = 1.0f;
    pos[0].z = 0.0f;
    pos[1].x = -1.0f;
    pos[1].y = -3.0f;
    pos[1].z = 0.0f;
    pos[2].x = 3.0f;
    pos[2].y = 1.0f;
    pos[2].z = 0.0f;

    texcoord[0].x = 0.0f;
    texcoord[0].y = 0.0f;
    texcoord[1].x = 0.0f;
    texcoord[1].y = 2.0f;
    texcoord[2].x = 2.0f;
    texcoord[2].y = 0.0f;

    colors[0] = NiColorA_WHITE;
    colors[1] = NiColorA_WHITE;
    colors[2] = NiColorA_WHITE;

    pindices[0] = 0;
    pindices[1] = 1;
    pindices[2] = 2;

    this->spScreenTriShape = BSGraphics_Utility_CreateTriShape(1, pindices, 3, pos, texcoord,
                                           nullptr, nullptr, nullptr, nullptr, nullptr, nullptr,
                                           nullptr, nullptr, nullptr, nullptr, false);

    this->spScreenTriShapeColors = BSGraphics_Utility_CreateTriShape(1, pindices, 3, pos, nullptr,
                                                 nullptr, nullptr, nullptr, nullptr, colors, nullptr,
                                                 nullptr, nullptr, nullptr, nullptr, false);

    this->spDynamicScreenTriShape = BSGraphics_Utility_CreateDynamicTriShape(2, 1, pindices, 3, pos, texcoord,
                                                  nullptr, nullptr, nullptr, nullptr, nullptr,
                                                  nullptr, nullptr, nullptr, nullptr, nullptr);

    BSDynamicTriShape* pDynamicTriShape = this->spDynamicScreenTriShape->IsDynamicTriShape();
    DynamicScreenVertex* pVertex = pDynamicTriShape->LockDynamicData();
    pVertex->uiColor = 0;
    pVertex->usPosZ = 0;
    pVertex->usHalfU = DirectX_PackedVector_XMConvertFloatToHalf(BSGraphics_gRenderTargetManager_fDynamicHeightRatio * 2.0f);
    pVertex->usHalfV = DirectX_PackedVector_XMConvertFloatToHalf(BSGraphics_gRenderTargetManager_fDynamicWidthRatio * 2.0f);
    pVertex->usPad0A = 0;
    pDynamicTriShape->UnlockDynamicData();

    etMemContextS = kTagScope.iSaved;
}
}   // namespace ns_ImageSpaceManager_InitGeometry

// @f4 0x1427e1280  bsshader/ImageSpaceManager.cpp:847
namespace ns_ImageSpaceManager_ShutdownEffects {
class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
    virtual void Render();
    virtual void Dispatch();
    virtual void Setup();
    // src: reasoned name
    virtual void Shutdown();
};

// src: reasoned name
struct ImageSpaceEffectTable {
    // src: reasoned name
    void SetAt(uint32_t index, ImageSpaceEffect* effect)
    {
        if (index >= size) {
            size = (uint16_t)(index + 1);
        } else if (entries[index] != 0) {
            --used;
        }
        if (effect != 0) {
            ++used;
        }
        entries[index] = effect;
    }

    ImageSpaceEffect* operator[](uint32_t index) const { return entries[index]; }

    // src: reasoned name
    void Clear()
    {
        for (uint16_t i = 0; i < size; ++i) {
            entries[i] = 0;
        }
        size = 0;
        used = 0;
    }

    ImageSpaceEffect** entries;
    uint16_t unk08;
    uint16_t size;  // src: reasoned name
    uint16_t used;  // src: reasoned name
};

class ImageSpaceManager {
public:
    void ShutdownEffects();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    ImageSpaceEffectTable effects;  // src: reasoned name
};

// src: PC_PDB_2019 0x1427e1280
void ImageSpaceManager::ShutdownEffects()
{
    for (int i = 0; i < 232; ++i) {
        ImageSpaceEffect* effect = effects[i];
        if (effect != 0) {
            effect->Shutdown();
            delete effect;
            effects.SetAt(i, 0);
        }
    }
    effects.Clear();
}
}   // namespace ns_ImageSpaceManager_ShutdownEffects

// @f4 0x1427e1360  bsshader/ImageSpaceManager.cpp:836
namespace ns_ImageSpaceManager_ShutdownGeometry {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface_61 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t DeleteThis() = 0;
};
class DispatchInterface_44 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t DeleteThis() = 0;
};
class NiRefObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t DeleteThis() = 0;
};

struct ImageSpaceManager {
    uint8_t unknown0[40];
    uint64_t spScreenTriShape;
    uint8_t unknown30[8];
    uint64_t spDynamicScreenTriShape;
    uint64_t spPartialScreenTriShape;
    void ShutdownGeometry();
};

void ImageSpaceManager::ShutdownGeometry()
{
    const uint64_t value131 = spScreenTriShape;
    if (!(value131 == 0)) {
        spScreenTriShape = 0;
        const uint32_t atomicValue301 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value131)->value));
        if (!(atomicValue301 != 0)) {
            const uint64_t value361 = *reinterpret_cast<const uint64_t*>(value131);
            reinterpret_cast<NiRefObject*>(value131)->DeleteThis();
        }
    }
    const uint64_t value421 = spPartialScreenTriShape;
    if (!(value421 == 0)) {
        spPartialScreenTriShape = 0;
        const uint32_t atomicValue591 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value421)->value));
        if (!(atomicValue591 != 0)) {
            const uint64_t value651 = *reinterpret_cast<const uint64_t*>(value421);
            reinterpret_cast<DispatchInterface_44*>(value421)->DeleteThis();
        }
    }
    const uint64_t value711 = spDynamicScreenTriShape;
    if (!(value711 == 0)) {
        spDynamicScreenTriShape = 0;
        const uint32_t atomicValue881 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value711)->value));
        if (!(atomicValue881 != 0)) {
            const uint64_t value941 = *reinterpret_cast<const uint64_t*>(value711);
            reinterpret_cast<DispatchInterface_61*>(value711)->DeleteThis();
        }
    }
}
}   // namespace ns_ImageSpaceManager_ShutdownGeometry

// @f4 0x1427e13e0  bsshader/ImageSpaceManager.cpp:925
namespace ns_ImageSpaceManager_PrepareEndOfFrameEffects {
class ImageSpaceEffect {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual uint64_t IsActive() = 0;
};

extern uint32_t ImageSpaceManager_iLastEffect;
extern uint32_t ImageSpaceManager_iActiveEffectsCount;

void ImageSpaceManager_PrepareEndOfFrameEffects(uint64_t self)
{
    ImageSpaceManager_iLastEffect = 0xffffffffu;
    ImageSpaceManager_iActiveEffectsCount = 0;
    uint32_t loopValue1 = 0;
    uint64_t loopValue2 = static_cast<uint64_t>(0);
    for (;;) {
        const uint64_t value481 = *reinterpret_cast<const uint64_t*>(self + 0x18);
        const uint64_t value521 = *reinterpret_cast<const uint64_t*>(loopValue2 + value481);
        if (!(value521 == 0)) {
            const uint64_t value611 = *reinterpret_cast<const uint64_t*>(value521);
            const uint64_t callResult641 = reinterpret_cast<ImageSpaceEffect*>(value521)->IsActive();
            if (!(static_cast<uint8_t>(callResult641) == 0)) {
                ImageSpaceManager_iActiveEffectsCount = (ImageSpaceManager_iActiveEffectsCount + 1);
                ImageSpaceManager_iLastEffect = loopValue1;
            }
        }
        loopValue1 = (loopValue1 + 1);
        loopValue2 = (loopValue2 + 8);
        if (static_cast<int32_t>(loopValue1) <= static_cast<int32_t>(0x15)) {
            continue;
        } else {
            return;
        }
    }
}
}   // namespace ns_ImageSpaceManager_PrepareEndOfFrameEffects

// @f4 0x1427e1460  bsshader/ImageSpaceManager.cpp:933
namespace ns_ImageSpaceManager_PrepareEffectRange {
extern int32_t ImageSpaceManager_iLastEffect;
extern int32_t ImageSpaceManager_iActiveEffectsCount;

class ImageSpaceEffect
{
public:
    virtual bool unknown000();
    virtual void Render();
    virtual void Dispatch();
    virtual void Setup();
    virtual void Shutdown();
    virtual void BorrowTextures();
    virtual void ReturnTextures();
    virtual void UpdateComputeShaderParam();
    virtual bool IsActive();
};

struct ImageSpaceManager
{
    uint8_t unknown000[0x18];
    ImageSpaceEffect** pEffectList_m_pBase;
    void PrepareEffectRange(int32_t first, int32_t last);
};

void ImageSpaceManager::PrepareEffectRange(int32_t aiFirst, int32_t aiLast)
{
    ImageSpaceManager_iLastEffect = -1;
    ImageSpaceManager_iActiveEffectsCount = 0;
    if (aiFirst <= aiLast)
    {
        int32_t index = aiFirst;
        do
        {
            ImageSpaceEffect* entry = pEffectList_m_pBase[(uint32_t)index];
            if (entry != NULL && entry->IsActive())
            {
                ++ImageSpaceManager_iActiveEffectsCount;
                ImageSpaceManager_iLastEffect = index;
            }
        } while (++index <= aiLast);
    }
}
}   // namespace ns_ImageSpaceManager_PrepareEffectRange

// @f4 0x1427e1510  bsshader/ImageSpaceManager.cpp:1314
namespace ns_ImageSpaceManager_UpdateLUTData {
namespace BSResource
{
    enum ErrorCode
    {
    };
    class Stream;
}

namespace BSGraphics
{
    class Texture;
}

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};

namespace BSStringPool
{
    class Entry;
}

class BSFixedString
{
public:
    BSFixedString& operator=(const BSFixedString& arString);
    unsigned int QLength() const;
    bool operator==(const BSFixedString& arString) const { return pData == arString.pData; }

    BSStringPool::Entry* pData;
};


class NiTexture : public NiObject
{
public:
    BSFixedString m_kName;
    unsigned int uiFlags;
    NiTexture* m_pkPrev;
    NiTexture* m_pkNext;
    BSTSmartPointer<BSResource::Stream> spStream;
    BSGraphics::Texture* pRendererTexture;
};


struct ImageSpaceLUTData
{
    BSFixedString pFilenameA[4];
    float fWeightA[4];
    NiPointer<NiTexture> spTextureA[4];
    BSGraphics::Texture* pTextureA[4];
};

extern BSGraphics::Texture* BSGraphics_gState_pDefaultImagespaceLUT;   // default (identity) LUT texture, real name unknown

class ImageSpaceManager
{
protected:
    static void UpdateLUTData(ImageSpaceLUTData& arDest, const ImageSpaceLUTData& arSource);
public:
    static BSResource::ErrorCode GetOrCreateLUTDataTexture(NiPointer<NiTexture>& arspTexture, const BSFixedString& arFilename);
};

// src: PC_PDB_2019 0x1427e1510
void ImageSpaceManager::UpdateLUTData(ImageSpaceLUTData& arDest, const ImageSpaceLUTData& arSource)
{
    NiTexture* pnitextures[4] = { 0, 0, 0, 0 };

    for (unsigned int i = 0; i < 4; ++i)
    {
        if (arDest.spTextureA[i])
        {
            bool bFound = false;
            for (unsigned int j = 0; j < 4 && !bFound; ++j)
            {
                bFound = arDest.pFilenameA[i] == arSource.pFilenameA[j];
                if (bFound)
                    pnitextures[j] = arDest.spTextureA[i];
            }
        }
    }

    for (unsigned int i = 0; i < 4; ++i)
    {
        arDest.fWeightA[i] = arSource.fWeightA[i];
        arDest.pFilenameA[i] = arSource.pFilenameA[i];
        if (arSource.pFilenameA[i].QLength())
        {
            if (pnitextures[i])
                arDest.spTextureA[i] = pnitextures[i];
            else
                GetOrCreateLUTDataTexture(arDest.spTextureA[i], arSource.pFilenameA[i]);
            arDest.pTextureA[i] = arDest.spTextureA[i]->pRendererTexture;
        }
        else
        {
            arDest.spTextureA[i] = 0;
            arDest.pTextureA[i] = BSGraphics_gState_pDefaultImagespaceLUT;
        }
    }
}
}   // namespace ns_ImageSpaceManager_UpdateLUTData

// @f4 0x1427e16d0  bsshader/ImageSpaceManager.cpp:714
namespace ns_ImageSpaceManager_lambda_f7114b51_operator_call {
struct BSFixedString {
    const char* pData;
};

struct NiTexture {
    virtual void LocalUnk00() = 0;
    virtual void LocalUnk08() = 0;
    long m_uiRefCount;
    uint32_t unk0c;
    uint64_t m_kName;
    uint64_t unk18;
    uint64_t m_pkPrev;
    uint64_t m_pkNext;
    uint64_t spStream;
    void* pRendererTexture;
};

struct Stream {
    virtual void LocalUnk00(int flags) = 0;
    uint32_t uiTotalSize;
    long refCountAndFlags;

    void decRef() {
        long current = refCountAndFlags;
        long expected;
        long released;
        do {
            expected = current;
            released = expected - 0x1000;
            current = _InterlockedCompareExchange(&refCountAndFlags, released, expected);
        } while (current != expected);
        if ((released & 0xFFFFF000) == 0) {
            LocalUnk00(1);
        }
    }
};

struct BSResourceNiBinaryStream {
    uint64_t unk00;
    uint64_t m_uiAbsoluteCurrentPos;
    uint64_t spStream;
    uint64_t pBuffer;
    uint64_t uiStreamPos;
    uint64_t unk28;
};

struct Lambda {
    int* errorCode;
    BSFixedString* textureName;
};

extern char BSGraphics_gRenderer;
extern void* BSGraphics_gState_pDefaultImagespaceLUT;

NiTexture* NiTexture_CreateEmpty(BSFixedString* name, bool arg2, bool arg3);
const char* BSFixedString_QString(BSFixedString* name);
int BSResource_GetOrCreateStream(const char* filename, Stream** stream, bool arg3, void* location);
void BSResourceNiBinaryStream_ctor_BSTSmartPointer(BSResourceNiBinaryStream* self, Stream** stream, bool arg3, bool arg4);
void* BSGraphics_Renderer_Create3DTextureFrom2D_BSResourceNiBinaryStream(void* renderer, BSResourceNiBinaryStream* stream);
void BSResourceNiBinaryStream_dtor(BSResourceNiBinaryStream* self);
void BSGraphics_Renderer_IncRef_Texture(void* renderer, void* texture);

// src: PC_PDB_2019 0x1427e16d0
void ImageSpaceManager_lambda_f7114b51_operator_call(Lambda* self, NiTexture** arspTexture)
{
    NiTexture* incoming = NiTexture_CreateEmpty(self->textureName, false, false);

    NiTexture* previous = *arspTexture;
    if (previous != incoming) {
        if (incoming)
            _InterlockedIncrement(&incoming->m_uiRefCount);
        *arspTexture = incoming;
        if (previous) {
            long count0 = _InterlockedDecrement(&previous->m_uiRefCount);
            if (count0 == 0)
                previous->LocalUnk08();
        }
    }

    Stream* spstream = 0;
    const char* filename = BSFixedString_QString(self->textureName);
    int code = BSResource_GetOrCreateStream(filename, &spstream, false, 0);
    *self->errorCode = code;
    if (*self->errorCode == 0) {
        BSResourceNiBinaryStream stream;
        BSResourceNiBinaryStream_ctor_BSTSmartPointer(&stream, &spstream, false, false);
        NiTexture* texture = *arspTexture;
        texture->pRendererTexture = BSGraphics_Renderer_Create3DTextureFrom2D_BSResourceNiBinaryStream(&BSGraphics_gRenderer, &stream);
        BSResourceNiBinaryStream_dtor(&stream);
    }

    NiTexture* texture = *arspTexture;
    if (texture->pRendererTexture == 0) {
        BSGraphics_Renderer_IncRef_Texture(&BSGraphics_gRenderer, BSGraphics_gState_pDefaultImagespaceLUT);
        (*arspTexture)->pRendererTexture = BSGraphics_gState_pDefaultImagespaceLUT;
    }

    if (spstream)
        spstream->decRef();
}
}   // namespace ns_ImageSpaceManager_lambda_f7114b51_operator_call

// @f4 0x1427e1810  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ImageSpaceManager_lambda_f9c7a5c4_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

void BSResource_Streamer_RescheduleEntry_NiTexture(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool ImageSpaceManager_lambda_f9c7a5c4_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_NiTexture((char*)BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_ImageSpaceManager_lambda_f9c7a5c4_operator_call

// @f4 0x1427e18d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ImageSpaceManager_lambda_c3d2559e_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool ImageSpaceManager_lambda_c3d2559e_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_ImageSpaceManager_lambda_c3d2559e_operator_call

// @f4 0x1427e18f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ImageSpaceManager_lambda_c3d2559e_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool ImageSpaceManager_lambda_c3d2559e_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
	return true;
}
}   // namespace ns_ImageSpaceManager_lambda_c3d2559e_helper_func_cdecl

// @f4 0x1427e1920  bsresource/bsresourceentrycache.h:415
namespace ns_BSResource_REntryCache_Acquire_lambda_04bfb649 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager *, int *);
void *BSResource_DAP_Allocate(unsigned);
void BSResource_DAP_Deallocate(void *);

struct BSSafeSleep {
  unsigned attempts;
  BSSafeSleep() : attempts(0) {}
  void wait() {
    if (attempts < 10000) {
      ++attempts;
      Sleep(0);
    } else
      Sleep(1);
  }
};

namespace BSResource {
struct FileID {
  unsigned uiFile, uiExt;
};
struct ID : FileID {
  unsigned uiDir;
};
class Stream;
struct StreamPtr {
  Stream *pPtr;
};
namespace SDirectory2 {
class Cursor;
bool Retrieve(Cursor &, StreamPtr &);
} // namespace SDirectory2
struct EntryBase;
void BSResource_EntryBase_ctor_BSResourceEntryDB(EntryBase *, const ID &);
struct EntryBase {
  explicit EntryBase(const ID &arID) throw() { BSResource_EntryBase_ctor_BSResourceEntryDB(this, arID); }

  ID NameID;
  BSTAtomicValue<volatile unsigned> Ctrl;
  StreamPtr pStream;
};

template <class Storage, class Args> class Entry : public EntryBase {
public:
  Entry *pNext;
  Storage Data;
  unsigned UserFlags;
  Entry(const ID &arID) throw()
      : EntryBase(arID), pNext(0), Data(), UserFlags(0) {}
  static void *operator new(size_t size) throw() {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
  }
};
struct DAP {};
template <class S, class A, class Policy, unsigned Count>
struct EntryCacheTraits {
  typedef Entry<S, A> ResourceEntry;
};
template <class T> class EntryDB;
template <class D, class T> struct EntryDBTraits {
  struct CArgs;
};
template <class Traits> class REntryCache {
public:
  typedef typename Traits::ResourceEntry ResourceEntry;
  BSTAtomicValue<volatile unsigned> Ctrl;
  ResourceEntry **ppTable;
  unsigned TableSize, TombstoneCount, Active, MaxActive, Misses;
  void AcquireReadCtrl(BSSafeSleep &arSleeper) {
    unsigned prior = Ctrl.value;
    for (;;) {
      prior &= 0x7fffffffu;
      const unsigned expected = prior;
      const unsigned desired = prior + 1;
      const unsigned observed = Ctrl.compareExchange(expected, desired);
      if (observed == expected)
        break;
      if (observed & 0x80000000u) {
        arSleeper.wait();
        prior = Ctrl.value;
        continue;
      }
      prior = observed;
    }
  }
  bool TryAcquireWriteOrResetCtrl(BSSafeSleep &arSleeper) {
    bool acquired = Ctrl.compareExchange(1, 0x80000000u) == 1;
    if (!acquired) {
      Ctrl.decrement();
      arSleeper.wait();
    } else
      _mm_mfence();
    return acquired;
  }
  static void insert(ResourceEntry **slots, unsigned count,
                     ResourceEntry *entry) {
    unsigned mask = count - 1;
    unsigned index = mask & entry->NameID.uiFile;
    unsigned left = mask;
    do {
      if (!slots[index]) {
        slots[index] = entry;
        left = 1;
      } else
        index = (index * 5 + 1) & mask;
    } while (--left);
  }
  template <class F> ResourceEntry *Acquire(const ID &, const F &);
};
} // namespace BSResource
class NiTexture;
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
};
namespace BSTextureDB {
struct DBTraits;
}
namespace BSResource {
typedef EntryCacheTraits<
    NiPointer<NiTexture>,
    EntryDBTraits<BSTextureDB::DBTraits, EntryDB<BSTextureDB::DBTraits>>::CArgs,
    DAP, 64>
    Traits;
typedef Traits::ResourceEntry ResourceEntry;
typedef REntryCache<Traits> Cache;
} // namespace BSResource
class lambda_04bfb6497d934563e66aecccfb714ecd {
public:
  BSResource::SDirectory2::Cursor *&cursor;
  void operator()(BSResource::ResourceEntry &entry) const {
    BSResource::SDirectory2::Retrieve(*cursor, entry.pStream);
  }
};
namespace BSResource {

extern ResourceEntry BSResource_REntryCache_deadbeef_NiTexture;
ResourceEntry **BSResource_REntryCache_Search_NiTexture(Cache *, const ID &, ResourceEntry *);
ResourceEntry *BSResource_REntryCache_Create_NiPointer_NiTexture_BSTextureDB(Cache *, const ID &);
void BSResource_REntryCache_RemoveTombstones_NiTexture(Cache *);

// src: PC_PDB_2019 0x1427e1920
template <>
template <>
ResourceEntry *Cache::Acquire<lambda_04bfb6497d934563e66aecccfb714ecd>(
    const ID &arID, const lambda_04bfb6497d934563e66aecccfb714ecd &arFunctor) {
  ResourceEntry *result = 0;
  BSSafeSleep spins;
  do {
    AcquireReadCtrl(spins);
    ResourceEntry **slot = BSResource_REntryCache_Search_NiTexture(this, arID, &BSResource_REntryCache_deadbeef_NiTexture);
    ResourceEntry *old = 0;
    unsigned reused = 0;
    if (slot) {
      old = *slot;
      reused = old == &BSResource_REntryCache_deadbeef_NiTexture;
    }
    if (!reused && old) {
      old->Ctrl.increment();
      result = old;
      _mm_mfence();
      Ctrl.decrement();
    } else if (slot && Active + 1 < MaxActive) {
      if (!TryAcquireWriteOrResetCtrl(spins)) {
        continue;
      }
      result = BSResource_REntryCache_Create_NiPointer_NiTexture_BSTextureDB(this, arID);
      arFunctor(*result);
      if (TableSize > 32 && TombstoneCount > TableSize / 2) {
        BSResource_REntryCache_RemoveTombstones_NiTexture(this);
        insert(ppTable, TableSize, result);
      } else {
        *slot = result;
        TombstoneCount -= reused;
      }
      ++Active;
      ++Misses;
      Ctrl.releaseWriter(0);
    } else {
      if (!TryAcquireWriteOrResetCtrl(spins)) {
        continue;
      }
      const unsigned oldSize = TableSize;
      const unsigned count = oldSize << 1;
      ResourceEntry **slots = static_cast<ResourceEntry **>(
          BSResource_DAP_Allocate(count * unsigned(sizeof(ResourceEntry *))));
      memset(slots, 0, size_t(count) * sizeof(*slots));
      for (unsigned i = 0; i < TableSize; ++i) {
        ResourceEntry *const &old = ppTable[i];
        if (old && old != &BSResource_REntryCache_deadbeef_NiTexture)
          insert(slots, count, old);
      }
      result = new ResourceEntry(arID);
      arFunctor(*result);
      insert(slots, count, result);
      BSResource_DAP_Deallocate(ppTable);
      TableSize = count;
      ppTable = slots;
      TombstoneCount = 0;
      unsigned limit = count * 2 / 3;
      MaxActive = limit < 16 ? 16 : limit;
      ++Active;
      ++Misses;
      Ctrl.releaseWriter(0);
    }
  } while (!result);
  return result;
}
} // namespace BSResource
}   // namespace ns_BSResource_REntryCache_Acquire_lambda_04bfb649

// @f4 0x1427e1e10  gamebryo/corelibs/nimain/NiTArray.inl:19
namespace ns_NiTArray_ImageSpaceEffect_NiTMallocInterface_ImageSpaceEffect_ctor {
class ImageSpaceEffect;
struct EffectArrayDispatch;
extern const EffectArrayDispatch NiTArray_ImageSpaceEffect_NiTMallocInterface_ImageSpaceEffect_vftable;
void* NiMalloc_uint64(size_t size);

struct EffectArray {
    const EffectArrayDispatch* dispatch;
    ImageSpaceEffect** elements;
    uint16_t capacity;
    uint16_t size;
    uint16_t filled;
    uint16_t growBy;

    EffectArray* NiTArray_ImageSpaceEffect_NiTMallocInterface_ImageSpaceEffect_ctor(uint16_t initialCapacity, uint16_t growth);
};

EffectArray* EffectArray::NiTArray_ImageSpaceEffect_NiTMallocInterface_ImageSpaceEffect_ctor(uint16_t uiMaxSize, uint16_t uiGrowBy)
{
    capacity = uiMaxSize;
    dispatch = &NiTArray_ImageSpaceEffect_NiTMallocInterface_ImageSpaceEffect_vftable;
    size = 0;
    filled = 0;
    growBy = uiGrowBy;
    if (uiMaxSize) {
        elements = static_cast<ImageSpaceEffect**>(
            NiMalloc_uint64(static_cast<size_t>(uiMaxSize) * sizeof(*elements)));
        return this;
    }
    elements = 0;
    return this;
}
}   // namespace ns_NiTArray_ImageSpaceEffect_NiTMallocInterface_ImageSpaceEffect_ctor

// @f4 0x1427e1e60  gamebryo/corelibs/nimain/NiTArray.inl:471
namespace ns_NiTPrimitiveArray_ImageSpaceEffect_ctor {
// NiTPrimitiveArray<ImageSpaceEffect*>, a NiTArray<ImageSpaceEffect*, NiTMallocInterface<ImageSpaceEffect*>> (Gamebryo array of 8-byte elements: base, max size, size, used size,
// grow-by).  src: RTTI
struct NiTPrimitiveArray_ImageSpaceEffect {
    const void* const* vtable;
    void** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// vtables of the NiTArray<ImageSpaceEffect*, NiTMallocInterface<ImageSpaceEffect*>> base and of NiTPrimitiveArray<ImageSpaceEffect*> (src: RTTI)
extern const void* const NiTArray_ImageSpaceEffect_NiTMallocInterface_ImageSpaceEffect_vftable[];
extern const void* const NiTPrimitiveArray_ImageSpaceEffect_vftable[];
// NiTMallocInterface allocation
void* NiMalloc_uint64(size_t bytes);

// src: RTTI: constructor of NiTPrimitiveArray<ImageSpaceEffect*>(maxSize, growBy) (base constructor inlined)
NiTPrimitiveArray_ImageSpaceEffect* ConstructNiTPrimitiveArray_ImageSpaceEffect(NiTPrimitiveArray_ImageSpaceEffect* array, uint16_t uiMaxSize, uint16_t uiGrowBy)
{
    array->vtable = NiTArray_ImageSpaceEffect_NiTMallocInterface_ImageSpaceEffect_vftable;
    array->m_usMaxSize = uiMaxSize;
    array->m_usGrowBy = uiGrowBy;
    array->m_usSize = 0;
    array->m_usESize = 0;
    if (uiMaxSize) {
        array->m_pBase = (void**)NiMalloc_uint64(sizeof(void*) * uiMaxSize);
    } else {
        array->m_pBase = nullptr;
    }
    array->vtable = NiTPrimitiveArray_ImageSpaceEffect_vftable;
    return array;
}
}   // namespace ns_NiTPrimitiveArray_ImageSpaceEffect_ctor

// @f4 0x1427e1ec0  bsshader/shaders/BSImagespaceShaderAlphaBlend.h:36
namespace ns_BSImagespaceShaderAlphaBlend_ctor {
// BSImagespaceShaderAlphaBlend constructor (src: RTTI vtable and the shader name strings): builds the
// image-space shader base, installs the derived vtables, and registers the sixteen colour constants and
// sixteen tint-mask textures it binds.

typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> ShaderNameAllocator;

// Grows the array to at least the requested capacity.
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                   uint32_t desired, uint32_t itemSize);

// Appends uninitialized items, growing the array; returns the first new index or 0xFFFFFFFF.
uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                       uint32_t itemSize);

struct ShaderNameArray
{
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    void Reserve(uint32_t desired)
    {
        ShaderNameAllocator allocator(&heap);
        BSTArrayBase_SetAllocSize(&base, &allocator, heap.capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        ShaderNameAllocator allocator(&heap);
        const uint32_t index = BSTArrayBase_AddUninitialized(&base, &allocator, heap.capacity, sizeof(const char*));
        if (index != 0xFFFFFFFF)
        {
            typedef const char* ShaderName;
            new (static_cast<const char**>(heap.data) + index) ShaderName(name);
        }
    }
};

struct ShaderBindings
{
    bool initialized;                 // 0x1c0
    const char* typeName;             // 0x1c8
    const char* entryName;            // 0x1d0
    uint32_t inputCount;              // 0x1d8
    uint8_t passFlags;                // 0x1dc
    ShaderNameArray vertexConstants;  // 0x1e0
    ShaderNameArray pixelConstants;   // 0x1f8
    ShaderNameArray textures;         // 0x210
};

struct PassArray;

struct BSImagespaceShaderAlphaBlend
{
    void** primaryVtable;   // 0x000
    void* renderState;      // 0x008
    void** shaderVtable;    // 0x010

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings& Bindings()
    {
        return *reinterpret_cast<ShaderBindings*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* BSImagespaceShaderAlphaBlend_vftable_NiRefObject[];
extern void* BSImagespaceShaderAlphaBlend_vftable_BSReloadShaderI[];
extern void* BSImagespaceShaderAlphaBlend_vftable[];

void BSImagespaceShader_ctor(BSImagespaceShaderAlphaBlend* shader, const char* program);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderAlphaBlend* shader);

inline void ConstructAlphaBlend(BSImagespaceShaderAlphaBlend* shader, const char* name, const char* typeName)
{
    BSImagespaceShader_ctor(shader, name);
    shader->primaryVtable = BSImagespaceShaderAlphaBlend_vftable_NiRefObject;
    shader->shaderVtable = BSImagespaceShaderAlphaBlend_vftable_BSReloadShaderI;
    shader->EffectVtable() = BSImagespaceShaderAlphaBlend_vftable;
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&shader->Passes(), 17);
    shader->Bindings().entryName = name;
    shader->Bindings().typeName = typeName;
}

BSImagespaceShaderAlphaBlend* BSImagespaceShaderAlphaBlend_ctor(BSImagespaceShaderAlphaBlend* shader)
{
    ConstructAlphaBlend(shader, "ISAlphaBlend", "BSImagespaceShaderAlphaBlend");

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.base.size + 16;
    ShaderNameArray& constants = bindings.pixelConstants;
    const uint32_t capacity = shader->Bindings().pixelConstants.heap.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("Color");
    constants.Append("Color[1]");
    constants.Append("Color[2]");
    constants.Append("Color[3]");
    constants.Append("Color[4]");
    constants.Append("Color[5]");
    constants.Append("Color[6]");
    constants.Append("Color[7]");
    constants.Append("Color[8]");
    constants.Append("Color[9]");
    constants.Append("Color[10]");
    constants.Append("Color[11]");
    constants.Append("Color[12]");
    constants.Append("Color[13]");
    constants.Append("Color[14]");
    constants.Append("Color[15]");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("TintMask0");
    textures.Append("TintMask1");
    textures.Append("TintMask2");
    textures.Append("TintMask3");
    textures.Append("TintMask4");
    textures.Append("TintMask5");
    textures.Append("TintMask6");
    textures.Append("TintMask7");
    textures.Append("TintMask8");
    textures.Append("TintMask9");
    textures.Append("TintMask10");
    textures.Append("TintMask11");
    textures.Append("TintMask12");
    textures.Append("TintMask13");
    textures.Append("TintMask14");
    textures.Append("TintMask15");

    shader->Bindings().inputCount = 1;
    BSImagespaceShader_Initialize(shader);
    return shader;
}
}   // namespace ns_BSImagespaceShaderAlphaBlend_ctor

// @f4 0x1427e2740  bsshader/shaders/BSImagespaceShaderAmbientOcclusion.h:32
namespace ns_BSImagespaceShaderAmbientOcclusion_ctor {

class __declspec(novtable) BSReloadShaderI {
public:
    virtual void Reload();

private:
    unsigned char storage[0x100];
};

class __declspec(novtable) ImageSpaceEffect {
public:
    virtual void ApplyEffect();

private:
    unsigned char storage[0x38];
};

void BSTArrayBase_SetAllocSize(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor&, uint32_t,
                   uint32_t, uint32_t) throw();

struct ShaderParameterNames {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase entries;

    void Add(const char* name) {
        const uint32_t capacity = allocator.capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocate(&allocator);
        const uint32_t index = entries.AddUninitialized(allocate, capacity, sizeof(const char*));
        if (index == uint32_t(-1)) {
            return;
        }
        const char** slot = static_cast<const char**>(allocator.data) + index;
        if (slot) {
            *slot = name;
        }
    }
};

struct ImageSpaceParameters {
    unsigned char storage[0x70];
};

class __declspec(novtable) BSShader : public NiRefObject, public BSReloadShaderI {};

class __declspec(novtable) BSImagespaceShader_ctor_ : public BSShader, public ImageSpaceEffect {
public:
    BSImagespaceShader_ctor_(const char* name) throw();

protected:
    ImageSpaceParameters parameters;
    const char* vertexProgram;
    const char* pixelProgram;
    uint32_t shaderVariant;
    unsigned char effectVariant;
    unsigned char shaderMetadata[0x1b];
    ShaderParameterNames constants;
    ShaderParameterNames samplers;
};

// src: RTTI and the ISAO program name.
class BSImagespaceShaderAmbientOcclusion : public BSImagespaceShader_ctor_ {
public:
    BSImagespaceShaderAmbientOcclusion() throw();
    virtual void ApplyShader();
    virtual void Reload();
    virtual void ApplyEffect();
};

void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(ImageSpaceParameters*, uint32_t) throw();
void BSImagespaceShader_Initialize(BSImagespaceShader_ctor_*) throw();

BSImagespaceShaderAmbientOcclusion::BSImagespaceShaderAmbientOcclusion() throw()
    : BSImagespaceShader_ctor_("ISAO")
{
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&parameters, 4);
    uint32_t requested = constants.entries.size;
    pixelProgram = "ISAO";
    ShaderParameterNames& names = constants;
    vertexProgram = "BSImagespaceShaderAmbientOcclusion";
    const uint32_t capacity = constants.allocator.capacity;
    requested += 3;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(&names.allocator);
        if (capacity > requested)
            requested = capacity;
        BSTArrayBase_SetAllocSize(&names.entries, reserve, names.allocator.capacity, requested, sizeof(const char*));
    }
    names.Add("TexelSize");
    names.Add("CameraParams");
    names.Add("AOParams");
    samplers.Add("Image");
    samplers.Add("Depth");
    samplers.Add("Normals");
    shaderVariant = 1;
    BSImagespaceShader_Initialize(this);
}
}   // namespace ns_BSImagespaceShaderAmbientOcclusion_ctor

// @f4 0x1427e29b0  bsshader/shaders/BSImagespaceShaderAmbientOcclusionBlur.h:34
namespace ns_BSImagespaceShaderAmbientOcclusionBlur_ctor {

class __declspec(novtable) BSReloadShaderI {
public:
    virtual void Reload();

private:
    unsigned char storage[0x100];
};

class __declspec(novtable) ImageSpaceEffect {
public:
    virtual void ApplyEffect();

private:
    unsigned char storage[0x38];
};

void BSTArrayBase_SetAllocSize(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor&, uint32_t,
                   uint32_t, uint32_t) throw();

struct ShaderParameterNames {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase entries;

    void Reserve(uint32_t capacity, uint32_t requested) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocate(&allocator);
        uint32_t desiredCapacity = requested;
        if (capacity > requested)
            desiredCapacity = capacity;
        BSTArrayBase_SetAllocSize(&entries, allocate, capacity, desiredCapacity, sizeof(const char*));
    }

    void Add(const char* name) {
        const uint32_t capacity = allocator.capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocate(&allocator);
        const uint32_t index = entries.AddUninitialized(allocate, capacity, sizeof(const char*));
        if (index == uint32_t(-1)) {
            return;
        }
        const char** slot = static_cast<const char**>(allocator.data) + index;
        if (slot) {
            *slot = name;
        }
    }
};

struct ImageSpaceParameters {
    unsigned char storage[0x70];
};

class __declspec(novtable) BSShader : public NiRefObject, public BSReloadShaderI {};

class __declspec(novtable) BSImagespaceShader_ctor_ : public BSShader, public ImageSpaceEffect {
public:
    BSImagespaceShader_ctor_(const char* name) throw();

protected:
    ImageSpaceParameters parameters;
    const char* vertexProgram;
    const char* pixelProgram;
    uint32_t shaderVariant;
    unsigned char effectVariant;
    unsigned char shaderMetadata[0x1b];
    ShaderParameterNames constants;
    ShaderParameterNames samplers;
};


// src: RTTI and the ISAOGauss program name.
class BSImagespaceShaderAmbientOcclusionBlur : public BSImagespaceShader_ctor_ {
public:
    BSImagespaceShaderAmbientOcclusionBlur() throw();
    virtual void ApplyShader();
    virtual void Reload();
    virtual void ApplyEffect();
};

void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(ImageSpaceParameters*, uint32_t) throw();
void BSImagespaceShader_Initialize(BSImagespaceShader_ctor_*) throw();
extern const char str_AO[];

BSImagespaceShaderAmbientOcclusionBlur::BSImagespaceShaderAmbientOcclusionBlur() throw()
    : BSImagespaceShader_ctor_("ISAOGauss")
{
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&parameters, 4);
    uint32_t requested = constants.entries.size;
    pixelProgram = "ISAOGauss";
    ShaderParameterNames& names = constants;
    vertexProgram = "BSImagespaceShaderAmbientOcclusionBlur";
    const uint32_t capacity = constants.allocator.capacity;
    requested += 8;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(&names.allocator);
        if (capacity > requested)
            requested = capacity;
        BSTArrayBase_SetAllocSize(&names.entries, reserve, names.allocator.capacity, requested, sizeof(const char*));
    }
    names.Add("TexelSize");
    names.Add("CameraParams");
    names.Add("Direction");
    names.Add("Samples");
    names.Add("SampleWeights");
    names.Add("SampleWeights0");
    names.Add("SampleWeights1");
    names.Add("SampleWeights2");
    samplers.Add(str_AO);
    samplers.Add("Depth");
    samplers.Add("Normals");
    shaderVariant = 1;
    BSImagespaceShader_Initialize(this);
}
}   // namespace ns_BSImagespaceShaderAmbientOcclusionBlur_ctor

// @f4 0x1427e2d40  bsshader/shaders/bsimagespaceshaderblur.h:189
namespace ns_BSImagespaceShaderBlur11_ctor {
typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> ShaderNameAllocator;

// Grows the array to at least the requested capacity.
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                   uint32_t desired, uint32_t itemSize);

// Appends uninitialized items, growing the array; returns the first new index or 0xFFFFFFFF.
uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                       uint32_t itemSize);

struct ShaderNameArray
{
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    void Reserve(uint32_t desired)
    {
        ShaderNameAllocator allocator(&heap);
        BSTArrayBase_SetAllocSize(&base, &allocator, heap.capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        ShaderNameAllocator allocator(&heap);
        const uint32_t index = BSTArrayBase_AddUninitialized(&base, &allocator, heap.capacity, sizeof(const char*));
        if (index != 0xFFFFFFFF)
        {
            typedef const char* ShaderName;
            new (static_cast<const char**>(heap.data) + index) ShaderName(name);
        }
    }
};

struct ShaderBindings
{
    bool initialized;                 // 0x1c0
    const char* typeName;             // 0x1c8
    const char* entryName;            // 0x1d0
    uint32_t inputCount;              // 0x1d8
    uint8_t passFlags;                // 0x1dc
    ShaderNameArray vertexConstants;  // 0x1e0
    ShaderNameArray pixelConstants;   // 0x1f8
    ShaderNameArray textures;         // 0x210
};

struct PassArray;

struct BSImagespaceShaderBlur11
{
    void** primaryVtable;   // 0x000
    void* renderState;      // 0x008
    void** shaderVtable;    // 0x010

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings& Bindings()
    {
        return *reinterpret_cast<ShaderBindings*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* BSImagespaceShaderBlur11_vftable_NiRefObject[];
extern void* BSImagespaceShaderBlur11_vftable_BSReloadShaderI[];
extern void* BSImagespaceShaderBlur11_vftable[];

void BSImagespaceShader_ctor(BSImagespaceShaderBlur11* shader, const char* program);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderBlur11* shader);

inline void ConstructShader(BSImagespaceShaderBlur11* shader, const char* name, const char* typeName)
{
    BSImagespaceShader_ctor(shader, name);
    shader->primaryVtable = BSImagespaceShaderBlur11_vftable_NiRefObject;
    shader->shaderVtable = BSImagespaceShaderBlur11_vftable_BSReloadShaderI;
    shader->EffectVtable() = BSImagespaceShaderBlur11_vftable;
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&shader->Passes(), 2);
    shader->Bindings().typeName = typeName;
    shader->Bindings().entryName = "ISBlur";
}

BSImagespaceShaderBlur11* BSImagespaceShaderBlur11_ctor(BSImagespaceShaderBlur11* shader)
{
    ConstructShader(shader, "ISBlur11", "BSImagespaceShaderBlur11");

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.base.size + 12;
    ShaderNameArray& constants = bindings.pixelConstants;
    const uint32_t capacity = shader->Bindings().pixelConstants.heap.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("BlurScale");
    constants.Append("BlurOffsets");
    constants.Append("BlurOffsets[1]");
    constants.Append("BlurOffsets[2]");
    constants.Append("BlurOffsets[3]");
    constants.Append("BlurOffsets[4]");
    constants.Append("BlurOffsets[5]");
    constants.Append("BlurOffsets[6]");
    constants.Append("BlurOffsets[7]");
    constants.Append("BlurOffsets[8]");
    constants.Append("BlurOffsets[9]");
    constants.Append("BlurOffsets[10]");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");

    shader->Bindings().inputCount = 5;
    BSImagespaceShader_Initialize(shader);
    return shader;
}
}   // namespace ns_BSImagespaceShaderBlur11_ctor

// @f4 0x1427e3150  bsshader/shaders/bsimagespaceshaderblur.h:231
namespace ns_BSImagespaceShaderBlur13_ctor {
typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> ShaderNameAllocator;

// Grows the array to at least the requested capacity.
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                   uint32_t desired, uint32_t itemSize);

// Appends uninitialized items, growing the array; returns the first new index or 0xFFFFFFFF.
uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                       uint32_t itemSize);

struct ShaderNameArray
{
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    void Reserve(uint32_t desired)
    {
        ShaderNameAllocator allocator(&heap);
        BSTArrayBase_SetAllocSize(&base, &allocator, heap.capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        ShaderNameAllocator allocator(&heap);
        const uint32_t index = BSTArrayBase_AddUninitialized(&base, &allocator, heap.capacity, sizeof(const char*));
        if (index != 0xFFFFFFFF)
        {
            typedef const char* ShaderName;
            new (static_cast<const char**>(heap.data) + index) ShaderName(name);
        }
    }
};

struct ShaderBindings
{
    bool initialized;                 // 0x1c0
    const char* typeName;             // 0x1c8
    const char* entryName;            // 0x1d0
    uint32_t inputCount;              // 0x1d8
    uint8_t passFlags;                // 0x1dc
    ShaderNameArray vertexConstants;  // 0x1e0
    ShaderNameArray pixelConstants;   // 0x1f8
    ShaderNameArray textures;         // 0x210
};

struct PassArray;

struct BSImagespaceShaderBlur13
{
    void** primaryVtable;   // 0x000
    void* renderState;      // 0x008
    void** shaderVtable;    // 0x010

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings& Bindings()
    {
        return *reinterpret_cast<ShaderBindings*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* BSImagespaceShaderBlur13_vftable_NiRefObject[];
extern void* BSImagespaceShaderBlur13_vftable_BSReloadShaderI[];
extern void* BSImagespaceShaderBlur13_vftable[];

void BSImagespaceShader_ctor(BSImagespaceShaderBlur13* shader, const char* program);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderBlur13* shader);

inline void ConstructShader(BSImagespaceShaderBlur13* shader, const char* name, const char* typeName)
{
    BSImagespaceShader_ctor(shader, name);
    shader->primaryVtable = BSImagespaceShaderBlur13_vftable_NiRefObject;
    shader->shaderVtable = BSImagespaceShaderBlur13_vftable_BSReloadShaderI;
    shader->EffectVtable() = BSImagespaceShaderBlur13_vftable;
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&shader->Passes(), 2);
    shader->Bindings().typeName = typeName;
    shader->Bindings().entryName = "ISBlur";
}

BSImagespaceShaderBlur13* BSImagespaceShaderBlur13_ctor(BSImagespaceShaderBlur13* shader)
{
    ConstructShader(shader, "ISBlur13", "BSImagespaceShaderBlur13");

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.base.size + 14;
    ShaderNameArray& constants = bindings.pixelConstants;
    const uint32_t capacity = shader->Bindings().pixelConstants.heap.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("BlurScale");
    constants.Append("BlurOffsets");
    constants.Append("BlurOffsets[1]");
    constants.Append("BlurOffsets[2]");
    constants.Append("BlurOffsets[3]");
    constants.Append("BlurOffsets[4]");
    constants.Append("BlurOffsets[5]");
    constants.Append("BlurOffsets[6]");
    constants.Append("BlurOffsets[7]");
    constants.Append("BlurOffsets[8]");
    constants.Append("BlurOffsets[9]");
    constants.Append("BlurOffsets[10]");
    constants.Append("BlurOffsets[11]");
    constants.Append("BlurOffsets[12]");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");

    shader->Bindings().inputCount = 5;
    BSImagespaceShader_Initialize(shader);
    return shader;
}
}   // namespace ns_BSImagespaceShaderBlur13_ctor

// @f4 0x1427e35d0  bsshader/shaders/bsimagespaceshaderblur.h:275
namespace ns_BSImagespaceShaderBlur15_ctor {
typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> ShaderNameAllocator;

// Grows the array to at least the requested capacity.
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                   uint32_t desired, uint32_t itemSize);

// Appends uninitialized items, growing the array; returns the first new index or 0xFFFFFFFF.
uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                       uint32_t itemSize);

struct ShaderNameArray
{
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    void Reserve(uint32_t desired)
    {
        ShaderNameAllocator allocator(&heap);
        BSTArrayBase_SetAllocSize(&base, &allocator, heap.capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        ShaderNameAllocator allocator(&heap);
        const uint32_t index = BSTArrayBase_AddUninitialized(&base, &allocator, heap.capacity, sizeof(const char*));
        if (index != 0xFFFFFFFF)
        {
            typedef const char* ShaderName;
            new (static_cast<const char**>(heap.data) + index) ShaderName(name);
        }
    }
};

struct ShaderBindings
{
    bool initialized;                 // 0x1c0
    const char* typeName;             // 0x1c8
    const char* entryName;            // 0x1d0
    uint32_t inputCount;              // 0x1d8
    uint8_t passFlags;                // 0x1dc
    ShaderNameArray vertexConstants;  // 0x1e0
    ShaderNameArray pixelConstants;   // 0x1f8
    ShaderNameArray textures;         // 0x210
};

struct PassArray;

struct BSImagespaceShaderBlur15
{
    void** primaryVtable;   // 0x000
    void* renderState;      // 0x008
    void** shaderVtable;    // 0x010

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings& Bindings()
    {
        return *reinterpret_cast<ShaderBindings*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* BSImagespaceShaderBlur15_vftable_NiRefObject[];
extern void* BSImagespaceShaderBlur15_vftable_BSReloadShaderI[];
extern void* BSImagespaceShaderBlur15_vftable[];

void BSImagespaceShader_ctor(BSImagespaceShaderBlur15* shader, const char* program);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderBlur15* shader);

inline void ConstructShader(BSImagespaceShaderBlur15* shader, const char* name, const char* typeName)
{
    BSImagespaceShader_ctor(shader, name);
    shader->primaryVtable = BSImagespaceShaderBlur15_vftable_NiRefObject;
    shader->shaderVtable = BSImagespaceShaderBlur15_vftable_BSReloadShaderI;
    shader->EffectVtable() = BSImagespaceShaderBlur15_vftable;
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&shader->Passes(), 2);
    shader->Bindings().typeName = typeName;
    shader->Bindings().entryName = "ISBlur";
}

BSImagespaceShaderBlur15* BSImagespaceShaderBlur15_ctor(BSImagespaceShaderBlur15* shader)
{
    ConstructShader(shader, "ISBlur15", "BSImagespaceShaderBlur15");

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.base.size + 16;
    ShaderNameArray& constants = bindings.pixelConstants;
    const uint32_t capacity = shader->Bindings().pixelConstants.heap.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("BlurScale");
    constants.Append("BlurOffsets");
    constants.Append("BlurOffsets[1]");
    constants.Append("BlurOffsets[2]");
    constants.Append("BlurOffsets[3]");
    constants.Append("BlurOffsets[4]");
    constants.Append("BlurOffsets[5]");
    constants.Append("BlurOffsets[6]");
    constants.Append("BlurOffsets[7]");
    constants.Append("BlurOffsets[8]");
    constants.Append("BlurOffsets[9]");
    constants.Append("BlurOffsets[10]");
    constants.Append("BlurOffsets[11]");
    constants.Append("BlurOffsets[12]");
    constants.Append("BlurOffsets[13]");
    constants.Append("BlurOffsets[14]");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");

    shader->Bindings().inputCount = 5;
    shader->Bindings().passFlags = 9;
    BSImagespaceShader_Initialize(shader);
    return shader;
}
}   // namespace ns_BSImagespaceShaderBlur15_ctor

// @f4 0x1427e3ad0  bsshader/shaders/bsimagespaceshaderblur.h:40
namespace ns_BSImagespaceShaderBlur3_ctor {
// Grows the array's block to hold at least desired names.
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray : BSTArrayHeapAllocator
{
    BSTArrayBase items;              // 0x10

    // Makes room for at least desired names.
    void Reserve(uint32_t desired)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        BSTArrayBase_SetAllocSize(items, allocator, capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        const uint32_t slotIndex = items.AddUninitialized(allocator, capacity, sizeof(const char*));
        const char** slot;
        if (slotIndex != static_cast<uint32_t>(-1) && (slot = static_cast<const char**>(data) + slotIndex) != NULL)
            *slot = name;
    }
};

// Name, entry point and the resource arrays a shader pass binds.
struct ShaderBindings
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray vertexConstants; // 0x20
    ShaderNameArray pixelConstants;  // 0x38
    ShaderNameArray textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the bright-pass blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderBrightPassBlur9;

// The three-tap blur image space shader.  src: RTTI (??_7BSImagespaceShaderBlur3@@6B@)
struct BSImagespaceShaderBlur3
{
    void** primaryVtable;            // 0x00
    void* renderState;               // 0x08
    void** shaderVtable;             // 0x10

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings& Bindings()
    {
        return *reinterpret_cast<ShaderBindings*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* BSImagespaceShaderBlur3_vftable_NiRefObject[];
extern void* BSImagespaceShaderBlur3_vftable_BSReloadShaderI[];
extern void* BSImagespaceShaderBlur3_vftable[];

void BSImagespaceShader_ctor(BSImagespaceShaderBrightPassBlur9* shader, const char* program);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderBrightPassBlur9* shader);

// Sets up the three-tap blur image space shader: its vtables, its two
// passes, and the constant and texture names it binds.
BSImagespaceShaderBlur3* BSImagespaceShaderBlur3_ctor(BSImagespaceShaderBlur3* shader)
{
    BSImagespaceShader_ctor(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader), "ISBlur3");
    shader->primaryVtable = BSImagespaceShaderBlur3_vftable_NiRefObject;
    shader->shaderVtable = BSImagespaceShaderBlur3_vftable_BSReloadShaderI;
    shader->EffectVtable() = BSImagespaceShaderBlur3_vftable;
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&shader->Passes(), 2);

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 4;
    ShaderNameArray& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderBlur3";
    bindings.entryName = "ISBlur";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("BlurScale");
    constants.Append("BlurOffsets");
    constants.Append("BlurOffsets[1]");
    constants.Append("BlurOffsets[2]");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");

    bindings.inputCount = 5;
    BSImagespaceShader_Initialize(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader));
    return shader;
}
}   // namespace ns_BSImagespaceShaderBlur3_ctor

// @f4 0x1427e3d00  bsshader/shaders/bsimagespaceshaderblur.h:74
namespace ns_BSImagespaceShaderBlur5_ctor {
// Grows the array's block to hold at least desired names.
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray : BSTArrayHeapAllocator
{
    BSTArrayBase items;              // 0x10

    // Makes room for at least desired names.
    void Reserve(uint32_t desired)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        BSTArrayBase_SetAllocSize(items, allocator, capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        const uint32_t slotIndex = items.AddUninitialized(allocator, capacity, sizeof(const char*));
        const char** slot;
        if (slotIndex != static_cast<uint32_t>(-1) && (slot = static_cast<const char**>(data) + slotIndex) != NULL)
            *slot = name;
    }
};

// Name, entry point and the resource arrays a shader pass binds.
struct ShaderBindings
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray vertexConstants; // 0x20
    ShaderNameArray pixelConstants;  // 0x38
    ShaderNameArray textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the bright-pass blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderBrightPassBlur9;

// The ISBlur5 image space shader.  src: RTTI (??_7BSImagespaceShaderBlur5@@6B@)
struct BSImagespaceShaderBlur5
{
    void** primaryVtable;            // 0x00
    void* renderState;               // 0x08
    void** shaderVtable;             // 0x10

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings& Bindings()
    {
        return *reinterpret_cast<ShaderBindings*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* BSImagespaceShaderBlur5_vftable_NiRefObject[];
extern void* BSImagespaceShaderBlur5_vftable_BSReloadShaderI[];
extern void* BSImagespaceShaderBlur5_vftable[];

void BSImagespaceShader_ctor(BSImagespaceShaderBrightPassBlur9* shader, const char* program);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderBrightPassBlur9* shader);

// Sets up the ISBlur5 shader: its vtables, its two passes, and the
// constant and texture names it binds.
BSImagespaceShaderBlur5* BSImagespaceShaderBlur5_ctor(BSImagespaceShaderBlur5* shader)
{
    BSImagespaceShader_ctor(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader), "ISBlur5");
    shader->primaryVtable = BSImagespaceShaderBlur5_vftable_NiRefObject;
    shader->shaderVtable = BSImagespaceShaderBlur5_vftable_BSReloadShaderI;
    shader->EffectVtable() = BSImagespaceShaderBlur5_vftable;
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&shader->Passes(), 2);

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 6;
    ShaderNameArray& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderBlur5";
    bindings.entryName = "ISBlur";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("BlurScale");
    constants.Append("BlurOffsets");
    constants.Append("BlurOffsets[1]");
    constants.Append("BlurOffsets[2]");
    constants.Append("BlurOffsets[3]");
    constants.Append("BlurOffsets[4]");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");

    bindings.inputCount = 5;
    BSImagespaceShader_Initialize(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader));
    return shader;
}
}   // namespace ns_BSImagespaceShaderBlur5_ctor

// @f4 0x1427e3fa0  bsshader/shaders/bsimagespaceshaderblur.h:110
namespace ns_BSImagespaceShaderBlur7_ctor {
// Grows the array's block to hold at least desired names.
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray : BSTArrayHeapAllocator
{
    BSTArrayBase items;              // 0x10

    // Makes room for at least desired names.
    void Reserve(uint32_t desired)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        BSTArrayBase_SetAllocSize(items, allocator, capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        const uint32_t slotIndex = items.AddUninitialized(allocator, capacity, sizeof(const char*));
        const char** slot;
        if (slotIndex != static_cast<uint32_t>(-1) && (slot = static_cast<const char**>(data) + slotIndex) != NULL)
            *slot = name;
    }
};

// Name, entry point and the resource arrays a shader pass binds.
struct ShaderBindings
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray vertexConstants; // 0x20
    ShaderNameArray pixelConstants;  // 0x38
    ShaderNameArray textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the bright-pass blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderBrightPassBlur9;

// The ISBlur7 image space shader.  src: RTTI (??_7BSImagespaceShaderBlur7@@6B@)
struct BSImagespaceShaderBlur7
{
    void** primaryVtable;            // 0x00
    void* renderState;               // 0x08
    void** shaderVtable;             // 0x10

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings& Bindings()
    {
        return *reinterpret_cast<ShaderBindings*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* BSImagespaceShaderBlur7_vftable_NiRefObject[];
extern void* BSImagespaceShaderBlur7_vftable_BSReloadShaderI[];
extern void* BSImagespaceShaderBlur7_vftable[];

void BSImagespaceShader_ctor(BSImagespaceShaderBrightPassBlur9* shader, const char* program);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderBrightPassBlur9* shader);

// Sets up the ISBlur7 shader: its vtables, its two passes, and the
// constant and texture names it binds.
BSImagespaceShaderBlur7* BSImagespaceShaderBlur7_ctor(BSImagespaceShaderBlur7* shader)
{
    BSImagespaceShader_ctor(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader), "ISBlur7");
    shader->primaryVtable = BSImagespaceShaderBlur7_vftable_NiRefObject;
    shader->shaderVtable = BSImagespaceShaderBlur7_vftable_BSReloadShaderI;
    shader->EffectVtable() = BSImagespaceShaderBlur7_vftable;
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&shader->Passes(), 2);

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 8;
    ShaderNameArray& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderBlur7";
    bindings.entryName = "ISBlur";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("BlurScale");
    constants.Append("BlurOffsets");
    constants.Append("BlurOffsets[1]");
    constants.Append("BlurOffsets[2]");
    constants.Append("BlurOffsets[3]");
    constants.Append("BlurOffsets[4]");
    constants.Append("BlurOffsets[5]");
    constants.Append("BlurOffsets[6]");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");

    bindings.inputCount = 5;
    BSImagespaceShader_Initialize(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader));
    return shader;
}
}   // namespace ns_BSImagespaceShaderBlur7_ctor

// @f4 0x1427e42c0  bsshader/shaders/bsimagespaceshaderblur.h:148
namespace ns_BSImagespaceShaderBlur9_ctor {
// Grows the array's block to hold at least desired names.
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray : BSTArrayHeapAllocator
{
    BSTArrayBase items;              // 0x10

    // Makes room for at least desired names.
    void Reserve(uint32_t desired)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        BSTArrayBase_SetAllocSize(items, allocator, capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        const uint32_t slotIndex = items.AddUninitialized(allocator, capacity, sizeof(const char*));
        const char** slot;
        if (slotIndex != static_cast<uint32_t>(-1) && (slot = static_cast<const char**>(data) + slotIndex) != NULL)
            *slot = name;
    }
};

// Name, entry point and the resource arrays a shader pass binds.
struct ShaderBindings
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray vertexConstants; // 0x20
    ShaderNameArray pixelConstants;  // 0x38
    ShaderNameArray textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the bright-pass blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderBrightPassBlur9;

// The ISBlur9 image space shader.  src: RTTI (??_7BSImagespaceShaderBlur9@@6B@)
struct BSImagespaceShaderBlur9
{
    void** primaryVtable;            // 0x00
    void* renderState;               // 0x08
    void** shaderVtable;             // 0x10

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings& Bindings()
    {
        return *reinterpret_cast<ShaderBindings*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* BSImagespaceShaderBlur9_vftable_NiRefObject[];
extern void* BSImagespaceShaderBlur9_vftable_BSReloadShaderI[];
extern void* BSImagespaceShaderBlur9_vftable[];

void BSImagespaceShader_ctor(BSImagespaceShaderBrightPassBlur9* shader, const char* program);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderBrightPassBlur9* shader);

// Sets up the ISBlur9 shader: its vtables, its two passes, and the
// constant and texture names it binds.
BSImagespaceShaderBlur9* BSImagespaceShaderBlur9_ctor(BSImagespaceShaderBlur9* shader)
{
    BSImagespaceShader_ctor(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader), "ISBlur9");
    shader->primaryVtable = BSImagespaceShaderBlur9_vftable_NiRefObject;
    shader->shaderVtable = BSImagespaceShaderBlur9_vftable_BSReloadShaderI;
    shader->EffectVtable() = BSImagespaceShaderBlur9_vftable;
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&shader->Passes(), 2);

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 10;
    ShaderNameArray& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderBlur9";
    bindings.entryName = "ISBlur";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("BlurScale");
    constants.Append("BlurOffsets");
    constants.Append("BlurOffsets[1]");
    constants.Append("BlurOffsets[2]");
    constants.Append("BlurOffsets[3]");
    constants.Append("BlurOffsets[4]");
    constants.Append("BlurOffsets[5]");
    constants.Append("BlurOffsets[6]");
    constants.Append("BlurOffsets[7]");
    constants.Append("BlurOffsets[8]");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");

    bindings.inputCount = 5;
    BSImagespaceShader_Initialize(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader));
    return shader;
}
}   // namespace ns_BSImagespaceShaderBlur9_ctor

// @f4 0x1427e4650  bsshader/shaders/bsimagespaceshaderblurcs.h:214
namespace ns_BSImagespaceShaderBlurX11_480CS_ctor {
typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> ShaderNameAllocator;

// Grows the array to at least the requested capacity.
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                   uint32_t desired, uint32_t itemSize);

// Appends uninitialized items, growing the array; returns the first new index or 0xFFFFFFFF.
uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                       uint32_t itemSize);

struct ShaderNameArray
{
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    void Reserve(uint32_t desired)
    {
        ShaderNameAllocator allocator(&heap);
        BSTArrayBase_SetAllocSize(&base, &allocator, heap.capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        ShaderNameAllocator allocator(&heap);
        const uint32_t index = BSTArrayBase_AddUninitialized(&base, &allocator, heap.capacity, sizeof(const char*));
        if (index != 0xFFFFFFFF)
        {
            typedef const char* ShaderName;
            new (static_cast<const char**>(heap.data) + index) ShaderName(name);
        }
    }
};

struct ShaderBindings
{
    bool initialized;                 // 0x1c0
    const char* typeName;             // 0x1c8
    const char* entryName;            // 0x1d0
    uint32_t inputCount;              // 0x1d8
    uint8_t passFlags;                // 0x1dc
    ShaderNameArray vertexConstants;  // 0x1e0
    ShaderNameArray pixelConstants;   // 0x1f8
    ShaderNameArray textures;         // 0x210
};

struct PassArray;

struct BSImagespaceShaderBlurX11_480CS
{
    void** primaryVtable;   // 0x000
    void* renderState;      // 0x008
    void** shaderVtable;    // 0x010

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings& Bindings()
    {
        return *reinterpret_cast<ShaderBindings*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* BSImagespaceShaderBlurX11_480CS_vftable_NiRefObject[];
extern void* BSImagespaceShaderBlurX11_480CS_vftable_BSReloadShaderI[];
extern void* BSImagespaceShaderBlurX11_480CS_vftable[];

void BSImagespaceComputeShader_ctor(BSImagespaceShaderBlurX11_480CS* shader, const char* program);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderBlurX11_480CS* shader);

inline void ConstructShader(BSImagespaceShaderBlurX11_480CS* shader, const char* name, const char* typeName)
{
    BSImagespaceComputeShader_ctor(shader, name);
    shader->primaryVtable = BSImagespaceShaderBlurX11_480CS_vftable_NiRefObject;
    shader->shaderVtable = BSImagespaceShaderBlurX11_480CS_vftable_BSReloadShaderI;
    shader->EffectVtable() = BSImagespaceShaderBlurX11_480CS_vftable;
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&shader->Passes(), 2);
    shader->Bindings().typeName = typeName;
    shader->Bindings().entryName = "ISBlurCS";
}

BSImagespaceShaderBlurX11_480CS* BSImagespaceShaderBlurX11_480CS_ctor(BSImagespaceShaderBlurX11_480CS* shader)
{
    ConstructShader(shader, "ISBlur11_X_480_CS", "BSImagespaceShaderBlur11_X_480_CS");

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.base.size + 13;
    ShaderNameArray& constants = bindings.pixelConstants;
    const uint32_t capacity = shader->Bindings().pixelConstants.heap.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("ScreenInfos");
    constants.Append("BlurScale");
    constants.Append("BlurOffsets");
    constants.Append("BlurOffsets[1]");
    constants.Append("BlurOffsets[2]");
    constants.Append("BlurOffsets[3]");
    constants.Append("BlurOffsets[4]");
    constants.Append("BlurOffsets[5]");
    constants.Append("BlurOffsets[6]");
    constants.Append("BlurOffsets[7]");
    constants.Append("BlurOffsets[8]");
    constants.Append("BlurOffsets[9]");
    constants.Append("BlurOffsets[10]");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");

    shader->Bindings().inputCount = 5;
    shader->Bindings().passFlags = 9;
    BSImagespaceShader_Initialize(shader);
    return shader;
}
}   // namespace ns_BSImagespaceShaderBlurX11_480CS_ctor

// @f4 0x1427e4aa0  bsshader/shaders/bsimagespaceshaderblurcs.h:171
namespace ns_BSImagespaceShaderBlurX13_480CS_ctor {
typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> ShaderNameAllocator;

// Grows the array to at least the requested capacity.
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                   uint32_t desired, uint32_t itemSize);

// Appends uninitialized items, growing the array; returns the first new index or 0xFFFFFFFF.
uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                       uint32_t itemSize);

struct ShaderNameArray
{
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    void Reserve(uint32_t desired)
    {
        ShaderNameAllocator allocator(&heap);
        BSTArrayBase_SetAllocSize(&base, &allocator, heap.capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        ShaderNameAllocator allocator(&heap);
        const uint32_t index = BSTArrayBase_AddUninitialized(&base, &allocator, heap.capacity, sizeof(const char*));
        if (index != 0xFFFFFFFF)
        {
            typedef const char* ShaderName;
            new (static_cast<const char**>(heap.data) + index) ShaderName(name);
        }
    }
};

struct ShaderBindings
{
    bool initialized;                 // 0x1c0
    const char* typeName;             // 0x1c8
    const char* entryName;            // 0x1d0
    uint32_t inputCount;              // 0x1d8
    uint8_t passFlags;                // 0x1dc
    ShaderNameArray vertexConstants;  // 0x1e0
    ShaderNameArray pixelConstants;   // 0x1f8
    ShaderNameArray textures;         // 0x210
};

struct PassArray;

struct BSImagespaceShaderBlurX13_480CS
{
    void** primaryVtable;   // 0x000
    void* renderState;      // 0x008
    void** shaderVtable;    // 0x010

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings& Bindings()
    {
        return *reinterpret_cast<ShaderBindings*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* BSImagespaceShaderBlurX13_480CS_vftable_NiRefObject[];
extern void* BSImagespaceShaderBlurX13_480CS_vftable_BSReloadShaderI[];
extern void* BSImagespaceShaderBlurX13_480CS_vftable[];

void BSImagespaceComputeShader_ctor(BSImagespaceShaderBlurX13_480CS* shader, const char* program);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderBlurX13_480CS* shader);

inline void ConstructShader(BSImagespaceShaderBlurX13_480CS* shader, const char* name, const char* typeName)
{
    BSImagespaceComputeShader_ctor(shader, name);
    shader->primaryVtable = BSImagespaceShaderBlurX13_480CS_vftable_NiRefObject;
    shader->shaderVtable = BSImagespaceShaderBlurX13_480CS_vftable_BSReloadShaderI;
    shader->EffectVtable() = BSImagespaceShaderBlurX13_480CS_vftable;
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&shader->Passes(), 2);
    shader->Bindings().typeName = typeName;
    shader->Bindings().entryName = "ISBlurCS";
}

BSImagespaceShaderBlurX13_480CS* BSImagespaceShaderBlurX13_480CS_ctor(BSImagespaceShaderBlurX13_480CS* shader)
{
    ConstructShader(shader, "ISBlur13_X_480_CS", "BSImagespaceShaderBlur13_X_480_CS");

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.base.size + 15;
    ShaderNameArray& constants = bindings.pixelConstants;
    const uint32_t capacity = shader->Bindings().pixelConstants.heap.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("ScreenInfos");
    constants.Append("BlurScale");
    constants.Append("BlurOffsets");
    constants.Append("BlurOffsets[1]");
    constants.Append("BlurOffsets[2]");
    constants.Append("BlurOffsets[3]");
    constants.Append("BlurOffsets[4]");
    constants.Append("BlurOffsets[5]");
    constants.Append("BlurOffsets[6]");
    constants.Append("BlurOffsets[7]");
    constants.Append("BlurOffsets[8]");
    constants.Append("BlurOffsets[9]");
    constants.Append("BlurOffsets[10]");
    constants.Append("BlurOffsets[11]");
    constants.Append("BlurOffsets[12]");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");

    shader->Bindings().inputCount = 5;
    shader->Bindings().passFlags = 9;
    BSImagespaceShader_Initialize(shader);
    return shader;
}
}   // namespace ns_BSImagespaceShaderBlurX13_480CS_ctor

// @f4 0x1427e4f60  bsshader/shaders/bsimagespaceshaderblurcs.h:126
namespace ns_BSImagespaceShaderBlurX15_480CS_ctor {
typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> ShaderNameAllocator;

// Grows the array to at least the requested capacity.
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                   uint32_t desired, uint32_t itemSize);

// Appends uninitialized items, growing the array; returns the first new index or 0xFFFFFFFF.
uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                       uint32_t itemSize);

struct ShaderNameArray
{
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    void Reserve(uint32_t desired)
    {
        ShaderNameAllocator allocator(&heap);
        BSTArrayBase_SetAllocSize(&base, &allocator, heap.capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        ShaderNameAllocator allocator(&heap);
        const uint32_t index = BSTArrayBase_AddUninitialized(&base, &allocator, heap.capacity, sizeof(const char*));
        if (index != 0xFFFFFFFF)
        {
            typedef const char* ShaderName;
            new (static_cast<const char**>(heap.data) + index) ShaderName(name);
        }
    }
};

struct ShaderBindings
{
    bool initialized;                 // 0x1c0
    const char* typeName;             // 0x1c8
    const char* entryName;            // 0x1d0
    uint32_t inputCount;              // 0x1d8
    uint8_t passFlags;                // 0x1dc
    ShaderNameArray vertexConstants;  // 0x1e0
    ShaderNameArray pixelConstants;   // 0x1f8
    ShaderNameArray textures;         // 0x210
};

struct PassArray;

struct BSImagespaceShaderBlurX15_480CS
{
    void** primaryVtable;   // 0x000
    void* renderState;      // 0x008
    void** shaderVtable;    // 0x010

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings& Bindings()
    {
        return *reinterpret_cast<ShaderBindings*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* BSImagespaceShaderBlurX15_480CS_vftable_NiRefObject[];
extern void* BSImagespaceShaderBlurX15_480CS_vftable_BSReloadShaderI[];
extern void* BSImagespaceShaderBlurX15_480CS_vftable[];

void BSImagespaceComputeShader_ctor(BSImagespaceShaderBlurX15_480CS* shader, const char* program);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderBlurX15_480CS* shader);

inline void ConstructShader(BSImagespaceShaderBlurX15_480CS* shader, const char* name, const char* typeName)
{
    BSImagespaceComputeShader_ctor(shader, name);
    shader->primaryVtable = BSImagespaceShaderBlurX15_480CS_vftable_NiRefObject;
    shader->shaderVtable = BSImagespaceShaderBlurX15_480CS_vftable_BSReloadShaderI;
    shader->EffectVtable() = BSImagespaceShaderBlurX15_480CS_vftable;
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&shader->Passes(), 2);
    shader->Bindings().typeName = typeName;
    shader->Bindings().entryName = "ISBlurCS";
}

BSImagespaceShaderBlurX15_480CS* BSImagespaceShaderBlurX15_480CS_ctor(BSImagespaceShaderBlurX15_480CS* shader)
{
    ConstructShader(shader, "ISBlur15_X_480_CS", "BSImagespaceShaderBlur15_X_480_CS");

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.base.size + 17;
    ShaderNameArray& constants = bindings.pixelConstants;
    const uint32_t capacity = shader->Bindings().pixelConstants.heap.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("ScreenInfos");
    constants.Append("BlurScale");
    constants.Append("BlurOffsets");
    constants.Append("BlurOffsets[1]");
    constants.Append("BlurOffsets[2]");
    constants.Append("BlurOffsets[3]");
    constants.Append("BlurOffsets[4]");
    constants.Append("BlurOffsets[5]");
    constants.Append("BlurOffsets[6]");
    constants.Append("BlurOffsets[7]");
    constants.Append("BlurOffsets[8]");
    constants.Append("BlurOffsets[9]");
    constants.Append("BlurOffsets[10]");
    constants.Append("BlurOffsets[11]");
    constants.Append("BlurOffsets[12]");
    constants.Append("BlurOffsets[13]");
    constants.Append("BlurOffsets[14]");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");

    shader->Bindings().inputCount = 5;
    shader->Bindings().passFlags = 9;
    BSImagespaceShader_Initialize(shader);
    return shader;
}
}   // namespace ns_BSImagespaceShaderBlurX15_480CS_ctor

// @f4 0x1427e54a0  bsshader/shaders/bsimagespaceshaderblurcs.h:366
namespace ns_BSImagespaceShaderBlurX3_480CS_ctor {
// Grows the array's block to hold at least desired names.
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray : BSTArrayHeapAllocator
{
    BSTArrayBase items;              // 0x10

    // Makes room for at least desired names.
    void Reserve(uint32_t desired)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        BSTArrayBase_SetAllocSize(items, allocator, capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        const uint32_t slotIndex = items.AddUninitialized(allocator, capacity, sizeof(const char*));
        const char** slot;
        if (slotIndex != static_cast<uint32_t>(-1) && (slot = static_cast<const char**>(data) + slotIndex) != NULL)
            *slot = name;
    }
};

// Name, entry point and the resource arrays a shader pass binds.
struct ShaderBindings
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray vertexConstants; // 0x20
    ShaderNameArray pixelConstants;  // 0x38
    ShaderNameArray textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the bright-pass blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderBrightPassBlur9;

// The ISBlur3_X_480_CS image space shader.  src: RTTI (??_7BSImagespaceShaderBlurX3_480CS@@6B@)
struct BSImagespaceShaderBlurX3_480CS
{
    void** primaryVtable;            // 0x00
    void* renderState;               // 0x08
    void** shaderVtable;             // 0x10

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings& Bindings()
    {
        return *reinterpret_cast<ShaderBindings*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* BSImagespaceShaderBlurX3_480CS_vftable_NiRefObject[];
extern void* BSImagespaceShaderBlurX3_480CS_vftable_BSReloadShaderI[];
extern void* BSImagespaceShaderBlurX3_480CS_vftable[];

void BSImagespaceComputeShader_ctor(BSImagespaceShaderBrightPassBlur9* shader, const char* program);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderBrightPassBlur9* shader);

// Sets up the ISBlur3_X_480_CS shader: its vtables, its two passes, and the
// constant and texture names it binds.
BSImagespaceShaderBlurX3_480CS* BSImagespaceShaderBlurX3_480CS_ctor(BSImagespaceShaderBlurX3_480CS* shader)
{
    BSImagespaceComputeShader_ctor(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader), "ISBlur3_X_480_CS");
    shader->primaryVtable = BSImagespaceShaderBlurX3_480CS_vftable_NiRefObject;
    shader->shaderVtable = BSImagespaceShaderBlurX3_480CS_vftable_BSReloadShaderI;
    shader->EffectVtable() = BSImagespaceShaderBlurX3_480CS_vftable;
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&shader->Passes(), 2);

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 5;
    ShaderNameArray& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderBlur3_X_480_CS";
    bindings.entryName = "ISBlurCS";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("ScreenInfos");
    constants.Append("BlurScale");
    constants.Append("BlurOffsets");
    constants.Append("BlurOffsets[1]");
    constants.Append("BlurOffsets[2]");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");

    bindings.inputCount = 5;
    bindings.passFlags = 9;
    BSImagespaceShader_Initialize(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader));
    return shader;
}
}   // namespace ns_BSImagespaceShaderBlurX3_480CS_ctor

// @f4 0x1427e5710  bsshader/shaders/bsimagespaceshaderblurcs.h:331
namespace ns_BSImagespaceShaderBlurX5_480CS_ctor {
// Grows the array's block to hold at least desired names.
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray : BSTArrayHeapAllocator
{
    BSTArrayBase items;              // 0x10

    // Makes room for at least desired names.
    void Reserve(uint32_t desired)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        BSTArrayBase_SetAllocSize(items, allocator, capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        const uint32_t slotIndex = items.AddUninitialized(allocator, capacity, sizeof(const char*));
        const char** slot;
        if (slotIndex != static_cast<uint32_t>(-1) && (slot = static_cast<const char**>(data) + slotIndex) != NULL)
            *slot = name;
    }
};

// Name, entry point and the resource arrays a shader pass binds.
struct ShaderBindings
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray vertexConstants; // 0x20
    ShaderNameArray pixelConstants;  // 0x38
    ShaderNameArray textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the bright-pass blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderBrightPassBlur9;

// The ISBlur5_X_480_CS image space shader.  src: RTTI (??_7BSImagespaceShaderBlurX5_480CS@@6B@)
struct BSImagespaceShaderBlurX5_480CS
{
    void** primaryVtable;            // 0x00
    void* renderState;               // 0x08
    void** shaderVtable;             // 0x10

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings& Bindings()
    {
        return *reinterpret_cast<ShaderBindings*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* BSImagespaceShaderBlurX5_480CS_vftable_NiRefObject[];
extern void* BSImagespaceShaderBlurX5_480CS_vftable_BSReloadShaderI[];
extern void* BSImagespaceShaderBlurX5_480CS_vftable[];

void BSImagespaceComputeShader_ctor(BSImagespaceShaderBrightPassBlur9* shader, const char* program);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderBrightPassBlur9* shader);

// Sets up the ISBlur5_X_480_CS shader: its vtables, its two passes, and the
// constant and texture names it binds.
BSImagespaceShaderBlurX5_480CS* BSImagespaceShaderBlurX5_480CS_ctor(BSImagespaceShaderBlurX5_480CS* shader)
{
    BSImagespaceComputeShader_ctor(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader), "ISBlur5_X_480_CS");
    shader->primaryVtable = BSImagespaceShaderBlurX5_480CS_vftable_NiRefObject;
    shader->shaderVtable = BSImagespaceShaderBlurX5_480CS_vftable_BSReloadShaderI;
    shader->EffectVtable() = BSImagespaceShaderBlurX5_480CS_vftable;
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&shader->Passes(), 2);

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 7;
    ShaderNameArray& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderBlur5_X_480_CS";
    bindings.entryName = "ISBlurCS";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("ScreenInfos");
    constants.Append("BlurScale");
    constants.Append("BlurOffsets");
    constants.Append("BlurOffsets[1]");
    constants.Append("BlurOffsets[2]");
    constants.Append("BlurOffsets[3]");
    constants.Append("BlurOffsets[4]");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");

    bindings.inputCount = 5;
    bindings.passFlags = 9;
    BSImagespaceShader_Initialize(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader));
    return shader;
}
}   // namespace ns_BSImagespaceShaderBlurX5_480CS_ctor

// @f4 0x1427e59f0  bsshader/shaders/bsimagespaceshaderblurcs.h:294
namespace ns_BSImagespaceShaderBlurX7_480CS_ctor {
// Grows the array's block to hold at least desired names.
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray : BSTArrayHeapAllocator
{
    BSTArrayBase items;              // 0x10

    // Makes room for at least desired names.
    void Reserve(uint32_t desired)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        BSTArrayBase_SetAllocSize(items, allocator, capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        const uint32_t slotIndex = items.AddUninitialized(allocator, capacity, sizeof(const char*));
        const char** slot;
        if (slotIndex != static_cast<uint32_t>(-1) && (slot = static_cast<const char**>(data) + slotIndex) != NULL)
            *slot = name;
    }
};

// Name, entry point and the resource arrays a shader pass binds.
struct ShaderBindings
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray vertexConstants; // 0x20
    ShaderNameArray pixelConstants;  // 0x38
    ShaderNameArray textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the bright-pass blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderBrightPassBlur9;

// The ISBlur7_X_480_CS image space shader.  src: RTTI (??_7BSImagespaceShaderBlurX7_480CS@@6B@)
struct BSImagespaceShaderBlurX7_480CS
{
    void** primaryVtable;            // 0x00
    void* renderState;               // 0x08
    void** shaderVtable;             // 0x10

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings& Bindings()
    {
        return *reinterpret_cast<ShaderBindings*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* BSImagespaceShaderBlurX7_480CS_vftable_NiRefObject[];
extern void* BSImagespaceShaderBlurX7_480CS_vftable_BSReloadShaderI[];
extern void* BSImagespaceShaderBlurX7_480CS_vftable[];

void BSImagespaceComputeShader_ctor(BSImagespaceShaderBrightPassBlur9* shader, const char* program);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderBrightPassBlur9* shader);

// Sets up the ISBlur7_X_480_CS shader: its vtables, its two passes, and the
// constant and texture names it binds.
BSImagespaceShaderBlurX7_480CS* BSImagespaceShaderBlurX7_480CS_ctor(BSImagespaceShaderBlurX7_480CS* shader)
{
    BSImagespaceComputeShader_ctor(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader), "ISBlur7_X_480_CS");
    shader->primaryVtable = BSImagespaceShaderBlurX7_480CS_vftable_NiRefObject;
    shader->shaderVtable = BSImagespaceShaderBlurX7_480CS_vftable_BSReloadShaderI;
    shader->EffectVtable() = BSImagespaceShaderBlurX7_480CS_vftable;
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&shader->Passes(), 2);

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 9;
    ShaderNameArray& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderBlur7_X_480_CS";
    bindings.entryName = "ISBlurCS";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("ScreenInfos");
    constants.Append("BlurScale");
    constants.Append("BlurOffsets");
    constants.Append("BlurOffsets[1]");
    constants.Append("BlurOffsets[2]");
    constants.Append("BlurOffsets[3]");
    constants.Append("BlurOffsets[4]");
    constants.Append("BlurOffsets[5]");
    constants.Append("BlurOffsets[6]");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");

    bindings.inputCount = 5;
    bindings.passFlags = 9;
    BSImagespaceShader_Initialize(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader));
    return shader;
}
}   // namespace ns_BSImagespaceShaderBlurX7_480CS_ctor

// @f4 0x1427e5d50  bsshader/shaders/bsimagespaceshaderblurcs.h:255
namespace ns_BSImagespaceShaderBlurX9_480CS_ctor {
// Grows the array's block to hold at least desired names.
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray : BSTArrayHeapAllocator
{
    BSTArrayBase items;              // 0x10

    // Makes room for at least desired names.
    void Reserve(uint32_t desired)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        BSTArrayBase_SetAllocSize(items, allocator, capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        const uint32_t slotIndex = items.AddUninitialized(allocator, capacity, sizeof(const char*));
        const char** slot;
        if (slotIndex != static_cast<uint32_t>(-1) && (slot = static_cast<const char**>(data) + slotIndex) != NULL)
            *slot = name;
    }
};

// Name, entry point and the resource arrays a shader pass binds.
struct ShaderBindings
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray vertexConstants; // 0x20
    ShaderNameArray pixelConstants;  // 0x38
    ShaderNameArray textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the bright-pass blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderBrightPassBlur9;

// The ISBlur9_X_480_CS image space shader.  src: RTTI (??_7BSImagespaceShaderBlurX9_480CS@@6B@)
struct BSImagespaceShaderBlurX9_480CS
{
    void** primaryVtable;            // 0x00
    void* renderState;               // 0x08
    void** shaderVtable;             // 0x10

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings& Bindings()
    {
        return *reinterpret_cast<ShaderBindings*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* BSImagespaceShaderBlurX9_480CS_vftable_NiRefObject[];
extern void* BSImagespaceShaderBlurX9_480CS_vftable_BSReloadShaderI[];
extern void* BSImagespaceShaderBlurX9_480CS_vftable[];

void BSImagespaceComputeShader_ctor(BSImagespaceShaderBrightPassBlur9* shader, const char* program);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderBrightPassBlur9* shader);

// Sets up the ISBlur9_X_480_CS shader: its vtables, its two passes, and the
// constant and texture names it binds.
BSImagespaceShaderBlurX9_480CS* BSImagespaceShaderBlurX9_480CS_ctor(BSImagespaceShaderBlurX9_480CS* shader)
{
    BSImagespaceComputeShader_ctor(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader), "ISBlur9_X_480_CS");
    shader->primaryVtable = BSImagespaceShaderBlurX9_480CS_vftable_NiRefObject;
    shader->shaderVtable = BSImagespaceShaderBlurX9_480CS_vftable_BSReloadShaderI;
    shader->EffectVtable() = BSImagespaceShaderBlurX9_480CS_vftable;
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&shader->Passes(), 2);

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 11;
    ShaderNameArray& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderBlur9_X_480_CS";
    bindings.entryName = "ISBlurCS";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("ScreenInfos");
    constants.Append("BlurScale");
    constants.Append("BlurOffsets");
    constants.Append("BlurOffsets[1]");
    constants.Append("BlurOffsets[2]");
    constants.Append("BlurOffsets[3]");
    constants.Append("BlurOffsets[4]");
    constants.Append("BlurOffsets[5]");
    constants.Append("BlurOffsets[6]");
    constants.Append("BlurOffsets[7]");
    constants.Append("BlurOffsets[8]");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");

    bindings.inputCount = 5;
    bindings.passFlags = 9;
    BSImagespaceShader_Initialize(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader));
    return shader;
}
}   // namespace ns_BSImagespaceShaderBlurX9_480CS_ctor

// @f4 0x1427e6120  bsshader/shaders/bsimagespaceshaderblurcs.h:487
namespace ns_BSImagespaceShaderBlurY11_270CS_ctor {
typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> ShaderNameAllocator;

// Grows the array to at least the requested capacity.
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                   uint32_t desired, uint32_t itemSize);

// Appends uninitialized items, growing the array; returns the first new index or 0xFFFFFFFF.
uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                       uint32_t itemSize);

struct ShaderNameArray
{
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    void Reserve(uint32_t desired)
    {
        ShaderNameAllocator allocator(&heap);
        BSTArrayBase_SetAllocSize(&base, &allocator, heap.capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        ShaderNameAllocator allocator(&heap);
        const uint32_t index = BSTArrayBase_AddUninitialized(&base, &allocator, heap.capacity, sizeof(const char*));
        if (index != 0xFFFFFFFF)
        {
            typedef const char* ShaderName;
            new (static_cast<const char**>(heap.data) + index) ShaderName(name);
        }
    }
};

struct ShaderBindings
{
    bool initialized;                 // 0x1c0
    const char* typeName;             // 0x1c8
    const char* entryName;            // 0x1d0
    uint32_t inputCount;              // 0x1d8
    uint8_t passFlags;                // 0x1dc
    ShaderNameArray vertexConstants;  // 0x1e0
    ShaderNameArray pixelConstants;   // 0x1f8
    ShaderNameArray textures;         // 0x210
};

struct PassArray;

struct BSImagespaceShaderBlurY11_270CS
{
    void** primaryVtable;   // 0x000
    void* renderState;      // 0x008
    void** shaderVtable;    // 0x010

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings& Bindings()
    {
        return *reinterpret_cast<ShaderBindings*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* BSImagespaceShaderBlurY11_270CS_vftable_NiRefObject[];
extern void* BSImagespaceShaderBlurY11_270CS_vftable_BSReloadShaderI[];
extern void* BSImagespaceShaderBlurY11_270CS_vftable[];

void BSImagespaceComputeShader_ctor(BSImagespaceShaderBlurY11_270CS* shader, const char* program);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderBlurY11_270CS* shader);

inline void ConstructShader(BSImagespaceShaderBlurY11_270CS* shader, const char* name, const char* typeName)
{
    BSImagespaceComputeShader_ctor(shader, name);
    shader->primaryVtable = BSImagespaceShaderBlurY11_270CS_vftable_NiRefObject;
    shader->shaderVtable = BSImagespaceShaderBlurY11_270CS_vftable_BSReloadShaderI;
    shader->EffectVtable() = BSImagespaceShaderBlurY11_270CS_vftable;
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&shader->Passes(), 2);
    shader->Bindings().typeName = typeName;
    shader->Bindings().entryName = "ISBlurCS";
}

BSImagespaceShaderBlurY11_270CS* BSImagespaceShaderBlurY11_270CS_ctor(BSImagespaceShaderBlurY11_270CS* shader)
{
    ConstructShader(shader, "ISBlur11_Y_270_CS", "BSImagespaceShaderBlur11_Y_270_CS");

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.base.size + 13;
    ShaderNameArray& constants = bindings.pixelConstants;
    const uint32_t capacity = shader->Bindings().pixelConstants.heap.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("ScreenInfos");
    constants.Append("BlurScale");
    constants.Append("BlurOffsets");
    constants.Append("BlurOffsets[1]");
    constants.Append("BlurOffsets[2]");
    constants.Append("BlurOffsets[3]");
    constants.Append("BlurOffsets[4]");
    constants.Append("BlurOffsets[5]");
    constants.Append("BlurOffsets[6]");
    constants.Append("BlurOffsets[7]");
    constants.Append("BlurOffsets[8]");
    constants.Append("BlurOffsets[9]");
    constants.Append("BlurOffsets[10]");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");

    shader->Bindings().inputCount = 5;
    shader->Bindings().passFlags = 9;
    BSImagespaceShader_Initialize(shader);
    return shader;
}
}   // namespace ns_BSImagespaceShaderBlurY11_270CS_ctor

// @f4 0x1427e6570  bsshader/shaders/bsimagespaceshaderblurcs.h:444
namespace ns_BSImagespaceShaderBlurY13_270CS_ctor {
typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> ShaderNameAllocator;

// Grows the array to at least the requested capacity.
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                   uint32_t desired, uint32_t itemSize);

// Appends uninitialized items, growing the array; returns the first new index or 0xFFFFFFFF.
uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                       uint32_t itemSize);

struct ShaderNameArray
{
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    void Reserve(uint32_t desired)
    {
        ShaderNameAllocator allocator(&heap);
        BSTArrayBase_SetAllocSize(&base, &allocator, heap.capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        ShaderNameAllocator allocator(&heap);
        const uint32_t index = BSTArrayBase_AddUninitialized(&base, &allocator, heap.capacity, sizeof(const char*));
        if (index != 0xFFFFFFFF)
        {
            typedef const char* ShaderName;
            new (static_cast<const char**>(heap.data) + index) ShaderName(name);
        }
    }
};

struct ShaderBindings
{
    bool initialized;                 // 0x1c0
    const char* typeName;             // 0x1c8
    const char* entryName;            // 0x1d0
    uint32_t inputCount;              // 0x1d8
    uint8_t passFlags;                // 0x1dc
    ShaderNameArray vertexConstants;  // 0x1e0
    ShaderNameArray pixelConstants;   // 0x1f8
    ShaderNameArray textures;         // 0x210
};

struct PassArray;

struct BSImagespaceShaderBlurY13_270CS
{
    void** primaryVtable;   // 0x000
    void* renderState;      // 0x008
    void** shaderVtable;    // 0x010

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings& Bindings()
    {
        return *reinterpret_cast<ShaderBindings*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* BSImagespaceShaderBlurY13_270CS_vftable_NiRefObject[];
extern void* BSImagespaceShaderBlurY13_270CS_vftable_BSReloadShaderI[];
extern void* BSImagespaceShaderBlurY13_270CS_vftable[];

void BSImagespaceComputeShader_ctor(BSImagespaceShaderBlurY13_270CS* shader, const char* program);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderBlurY13_270CS* shader);

inline void ConstructShader(BSImagespaceShaderBlurY13_270CS* shader, const char* name, const char* typeName)
{
    BSImagespaceComputeShader_ctor(shader, name);
    shader->primaryVtable = BSImagespaceShaderBlurY13_270CS_vftable_NiRefObject;
    shader->shaderVtable = BSImagespaceShaderBlurY13_270CS_vftable_BSReloadShaderI;
    shader->EffectVtable() = BSImagespaceShaderBlurY13_270CS_vftable;
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&shader->Passes(), 2);
    shader->Bindings().typeName = typeName;
    shader->Bindings().entryName = "ISBlurCS";
}

BSImagespaceShaderBlurY13_270CS* BSImagespaceShaderBlurY13_270CS_ctor(BSImagespaceShaderBlurY13_270CS* shader)
{
    ConstructShader(shader, "ISBlur13_Y_270_CS", "BSImagespaceShaderBlur13_Y_270_CS");

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.base.size + 15;
    ShaderNameArray& constants = bindings.pixelConstants;
    const uint32_t capacity = shader->Bindings().pixelConstants.heap.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("ScreenInfos");
    constants.Append("BlurScale");
    constants.Append("BlurOffsets");
    constants.Append("BlurOffsets[1]");
    constants.Append("BlurOffsets[2]");
    constants.Append("BlurOffsets[3]");
    constants.Append("BlurOffsets[4]");
    constants.Append("BlurOffsets[5]");
    constants.Append("BlurOffsets[6]");
    constants.Append("BlurOffsets[7]");
    constants.Append("BlurOffsets[8]");
    constants.Append("BlurOffsets[9]");
    constants.Append("BlurOffsets[10]");
    constants.Append("BlurOffsets[11]");
    constants.Append("BlurOffsets[12]");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");

    shader->Bindings().inputCount = 5;
    shader->Bindings().passFlags = 9;
    BSImagespaceShader_Initialize(shader);
    return shader;
}
}   // namespace ns_BSImagespaceShaderBlurY13_270CS_ctor

// @f4 0x1427e6a30  bsshader/shaders/bsimagespaceshaderblurcs.h:399
namespace ns_BSImagespaceShaderBlurY15_270CS_ctor {
typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> ShaderNameAllocator;

// Grows the array to at least the requested capacity.
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                   uint32_t desired, uint32_t itemSize);

// Appends uninitialized items, growing the array; returns the first new index or 0xFFFFFFFF.
uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                       uint32_t itemSize);

struct ShaderNameArray
{
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    void Reserve(uint32_t desired)
    {
        ShaderNameAllocator allocator(&heap);
        BSTArrayBase_SetAllocSize(&base, &allocator, heap.capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        ShaderNameAllocator allocator(&heap);
        const uint32_t index = BSTArrayBase_AddUninitialized(&base, &allocator, heap.capacity, sizeof(const char*));
        if (index != 0xFFFFFFFF)
        {
            typedef const char* ShaderName;
            new (static_cast<const char**>(heap.data) + index) ShaderName(name);
        }
    }
};

struct ShaderBindings
{
    bool initialized;                 // 0x1c0
    const char* typeName;             // 0x1c8
    const char* entryName;            // 0x1d0
    uint32_t inputCount;              // 0x1d8
    uint8_t passFlags;                // 0x1dc
    ShaderNameArray vertexConstants;  // 0x1e0
    ShaderNameArray pixelConstants;   // 0x1f8
    ShaderNameArray textures;         // 0x210
};

struct PassArray;

struct BSImagespaceShaderBlurY15_270CS
{
    void** primaryVtable;   // 0x000
    void* renderState;      // 0x008
    void** shaderVtable;    // 0x010

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings& Bindings()
    {
        return *reinterpret_cast<ShaderBindings*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* BSImagespaceShaderBlurY15_270CS_vftable_NiRefObject[];
extern void* BSImagespaceShaderBlurY15_270CS_vftable_BSReloadShaderI[];
extern void* BSImagespaceShaderBlurY15_270CS_vftable[];

void BSImagespaceComputeShader_ctor(BSImagespaceShaderBlurY15_270CS* shader, const char* program);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderBlurY15_270CS* shader);

inline void ConstructShader(BSImagespaceShaderBlurY15_270CS* shader, const char* name, const char* typeName)
{
    BSImagespaceComputeShader_ctor(shader, name);
    shader->primaryVtable = BSImagespaceShaderBlurY15_270CS_vftable_NiRefObject;
    shader->shaderVtable = BSImagespaceShaderBlurY15_270CS_vftable_BSReloadShaderI;
    shader->EffectVtable() = BSImagespaceShaderBlurY15_270CS_vftable;
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&shader->Passes(), 2);
    shader->Bindings().typeName = typeName;
    shader->Bindings().entryName = "ISBlurCS";
}

BSImagespaceShaderBlurY15_270CS* BSImagespaceShaderBlurY15_270CS_ctor(BSImagespaceShaderBlurY15_270CS* shader)
{
    ConstructShader(shader, "ISBlur15_Y_270_CS", "BSImagespaceShaderBlur15_Y_270_CS");

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.base.size + 17;
    ShaderNameArray& constants = bindings.pixelConstants;
    const uint32_t capacity = shader->Bindings().pixelConstants.heap.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("ScreenInfos");
    constants.Append("BlurScale");
    constants.Append("BlurOffsets");
    constants.Append("BlurOffsets[1]");
    constants.Append("BlurOffsets[2]");
    constants.Append("BlurOffsets[3]");
    constants.Append("BlurOffsets[4]");
    constants.Append("BlurOffsets[5]");
    constants.Append("BlurOffsets[6]");
    constants.Append("BlurOffsets[7]");
    constants.Append("BlurOffsets[8]");
    constants.Append("BlurOffsets[9]");
    constants.Append("BlurOffsets[10]");
    constants.Append("BlurOffsets[11]");
    constants.Append("BlurOffsets[12]");
    constants.Append("BlurOffsets[13]");
    constants.Append("BlurOffsets[14]");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");

    shader->Bindings().inputCount = 5;
    shader->Bindings().passFlags = 9;
    BSImagespaceShader_Initialize(shader);
    return shader;
}
}   // namespace ns_BSImagespaceShaderBlurY15_270CS_ctor

// @f4 0x1427e6f70  bsshader/shaders/bsimagespaceshaderblurcs.h:639
namespace ns_BSImagespaceShaderBlurY3_270CS_ctor {
// Grows the array's block to hold at least desired names.
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray : BSTArrayHeapAllocator
{
    BSTArrayBase items;              // 0x10

    // Makes room for at least desired names.
    void Reserve(uint32_t desired)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        BSTArrayBase_SetAllocSize(items, allocator, capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        const uint32_t slotIndex = items.AddUninitialized(allocator, capacity, sizeof(const char*));
        const char** slot;
        if (slotIndex != static_cast<uint32_t>(-1) && (slot = static_cast<const char**>(data) + slotIndex) != NULL)
            *slot = name;
    }
};

// Name, entry point and the resource arrays a shader pass binds.
struct ShaderBindings
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray vertexConstants; // 0x20
    ShaderNameArray pixelConstants;  // 0x38
    ShaderNameArray textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the bright-pass blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderBrightPassBlur9;

// The ISBlur3_Y_270_CS image space shader.  src: RTTI (??_7BSImagespaceShaderBlurY3_270CS@@6B@)
struct BSImagespaceShaderBlurY3_270CS
{
    void** primaryVtable;            // 0x00
    void* renderState;               // 0x08
    void** shaderVtable;             // 0x10

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings& Bindings()
    {
        return *reinterpret_cast<ShaderBindings*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* BSImagespaceShaderBlurY3_270CS_vftable_NiRefObject[];
extern void* BSImagespaceShaderBlurY3_270CS_vftable_BSReloadShaderI[];
extern void* BSImagespaceShaderBlurY3_270CS_vftable[];

void BSImagespaceComputeShader_ctor(BSImagespaceShaderBrightPassBlur9* shader, const char* program);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderBrightPassBlur9* shader);

// Sets up the ISBlur3_Y_270_CS shader: its vtables, its two passes, and the
// constant and texture names it binds.
BSImagespaceShaderBlurY3_270CS* BSImagespaceShaderBlurY3_270CS_ctor(BSImagespaceShaderBlurY3_270CS* shader)
{
    BSImagespaceComputeShader_ctor(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader), "ISBlur3_Y_270_CS");
    shader->primaryVtable = BSImagespaceShaderBlurY3_270CS_vftable_NiRefObject;
    shader->shaderVtable = BSImagespaceShaderBlurY3_270CS_vftable_BSReloadShaderI;
    shader->EffectVtable() = BSImagespaceShaderBlurY3_270CS_vftable;
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&shader->Passes(), 2);

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 5;
    ShaderNameArray& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderBlur3_Y_270_CS";
    bindings.entryName = "ISBlurCS";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("ScreenInfos");
    constants.Append("BlurScale");
    constants.Append("BlurOffsets");
    constants.Append("BlurOffsets[1]");
    constants.Append("BlurOffsets[2]");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");

    bindings.inputCount = 5;
    bindings.passFlags = 9;
    BSImagespaceShader_Initialize(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader));
    return shader;
}
}   // namespace ns_BSImagespaceShaderBlurY3_270CS_ctor

// @f4 0x1427e71e0  bsshader/shaders/bsimagespaceshaderblurcs.h:604
namespace ns_BSImagespaceShaderBlurY5_270CS_ctor {
// Grows the array's block to hold at least desired names.
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray : BSTArrayHeapAllocator
{
    BSTArrayBase items;              // 0x10

    // Makes room for at least desired names.
    void Reserve(uint32_t desired)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        BSTArrayBase_SetAllocSize(items, allocator, capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        const uint32_t slotIndex = items.AddUninitialized(allocator, capacity, sizeof(const char*));
        const char** slot;
        if (slotIndex != static_cast<uint32_t>(-1) && (slot = static_cast<const char**>(data) + slotIndex) != NULL)
            *slot = name;
    }
};

// Name, entry point and the resource arrays a shader pass binds.
struct ShaderBindings
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray vertexConstants; // 0x20
    ShaderNameArray pixelConstants;  // 0x38
    ShaderNameArray textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the bright-pass blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderBrightPassBlur9;

// The ISBlur5_Y_270_CS image space shader.  src: RTTI (??_7BSImagespaceShaderBlurY5_270CS@@6B@)
struct BSImagespaceShaderBlurY5_270CS
{
    void** primaryVtable;            // 0x00
    void* renderState;               // 0x08
    void** shaderVtable;             // 0x10

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings& Bindings()
    {
        return *reinterpret_cast<ShaderBindings*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* BSImagespaceShaderBlurY5_270CS_vftable_NiRefObject[];
extern void* BSImagespaceShaderBlurY5_270CS_vftable_BSReloadShaderI[];
extern void* BSImagespaceShaderBlurY5_270CS_vftable[];

void BSImagespaceComputeShader_ctor(BSImagespaceShaderBrightPassBlur9* shader, const char* program);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderBrightPassBlur9* shader);

// Sets up the ISBlur5_Y_270_CS shader: its vtables, its two passes, and the
// constant and texture names it binds.
BSImagespaceShaderBlurY5_270CS* BSImagespaceShaderBlurY5_270CS_ctor(BSImagespaceShaderBlurY5_270CS* shader)
{
    BSImagespaceComputeShader_ctor(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader), "ISBlur5_Y_270_CS");
    shader->primaryVtable = BSImagespaceShaderBlurY5_270CS_vftable_NiRefObject;
    shader->shaderVtable = BSImagespaceShaderBlurY5_270CS_vftable_BSReloadShaderI;
    shader->EffectVtable() = BSImagespaceShaderBlurY5_270CS_vftable;
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&shader->Passes(), 2);

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 7;
    ShaderNameArray& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderBlur5_Y_270CS";
    bindings.entryName = "ISBlurCS";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("ScreenInfos");
    constants.Append("BlurScale");
    constants.Append("BlurOffsets");
    constants.Append("BlurOffsets[1]");
    constants.Append("BlurOffsets[2]");
    constants.Append("BlurOffsets[3]");
    constants.Append("BlurOffsets[4]");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");

    bindings.inputCount = 5;
    bindings.passFlags = 9;
    BSImagespaceShader_Initialize(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader));
    return shader;
}
}   // namespace ns_BSImagespaceShaderBlurY5_270CS_ctor

// @f4 0x1427e74c0  bsshader/shaders/bsimagespaceshaderblurcs.h:567
namespace ns_BSImagespaceShaderBlurY7_270CS_ctor {
// Grows the array's block to hold at least desired names.
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray : BSTArrayHeapAllocator
{
    BSTArrayBase items;              // 0x10

    // Makes room for at least desired names.
    void Reserve(uint32_t desired)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        BSTArrayBase_SetAllocSize(items, allocator, capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        const uint32_t slotIndex = items.AddUninitialized(allocator, capacity, sizeof(const char*));
        const char** slot;
        if (slotIndex != static_cast<uint32_t>(-1) && (slot = static_cast<const char**>(data) + slotIndex) != NULL)
            *slot = name;
    }
};

// Name, entry point and the resource arrays a shader pass binds.
struct ShaderBindings
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray vertexConstants; // 0x20
    ShaderNameArray pixelConstants;  // 0x38
    ShaderNameArray textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the bright-pass blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderBrightPassBlur9;

// The ISBlur7_Y_270_CS image space shader.  src: RTTI (??_7BSImagespaceShaderBlurY7_270CS@@6B@)
struct BSImagespaceShaderBlurY7_270CS
{
    void** primaryVtable;            // 0x00
    void* renderState;               // 0x08
    void** shaderVtable;             // 0x10

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings& Bindings()
    {
        return *reinterpret_cast<ShaderBindings*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* BSImagespaceShaderBlurY7_270CS_vftable_NiRefObject[];
extern void* BSImagespaceShaderBlurY7_270CS_vftable_BSReloadShaderI[];
extern void* BSImagespaceShaderBlurY7_270CS_vftable[];

void BSImagespaceComputeShader_ctor(BSImagespaceShaderBrightPassBlur9* shader, const char* program);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderBrightPassBlur9* shader);

// Sets up the ISBlur7_Y_270_CS shader: its vtables, its two passes, and the
// constant and texture names it binds.
BSImagespaceShaderBlurY7_270CS* BSImagespaceShaderBlurY7_270CS_ctor(BSImagespaceShaderBlurY7_270CS* shader)
{
    BSImagespaceComputeShader_ctor(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader), "ISBlur7_Y_270_CS");
    shader->primaryVtable = BSImagespaceShaderBlurY7_270CS_vftable_NiRefObject;
    shader->shaderVtable = BSImagespaceShaderBlurY7_270CS_vftable_BSReloadShaderI;
    shader->EffectVtable() = BSImagespaceShaderBlurY7_270CS_vftable;
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&shader->Passes(), 2);

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 9;
    ShaderNameArray& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderBlur7_Y_270_CS";
    bindings.entryName = "ISBlurCS";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("ScreenInfos");
    constants.Append("BlurScale");
    constants.Append("BlurOffsets");
    constants.Append("BlurOffsets[1]");
    constants.Append("BlurOffsets[2]");
    constants.Append("BlurOffsets[3]");
    constants.Append("BlurOffsets[4]");
    constants.Append("BlurOffsets[5]");
    constants.Append("BlurOffsets[6]");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");

    bindings.inputCount = 5;
    bindings.passFlags = 9;
    BSImagespaceShader_Initialize(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader));
    return shader;
}
}   // namespace ns_BSImagespaceShaderBlurY7_270CS_ctor

// @f4 0x1427e7820  bsshader/shaders/bsimagespaceshaderblurcs.h:528
namespace ns_BSImagespaceShaderBlurY9_270CS_ctor {
// Grows the array's block to hold at least desired names.
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray : BSTArrayHeapAllocator
{
    BSTArrayBase items;              // 0x10

    // Makes room for at least desired names.
    void Reserve(uint32_t desired)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        BSTArrayBase_SetAllocSize(items, allocator, capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        const uint32_t slotIndex = items.AddUninitialized(allocator, capacity, sizeof(const char*));
        const char** slot;
        if (slotIndex != static_cast<uint32_t>(-1) && (slot = static_cast<const char**>(data) + slotIndex) != NULL)
            *slot = name;
    }
};

// Name, entry point and the resource arrays a shader pass binds.
struct ShaderBindings
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray vertexConstants; // 0x20
    ShaderNameArray pixelConstants;  // 0x38
    ShaderNameArray textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the bright-pass blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderBrightPassBlur9;

// The ISBlur9_Y_270_CS image space shader.  src: RTTI (??_7BSImagespaceShaderBlurY9_270CS@@6B@)
struct BSImagespaceShaderBlurY9_270CS
{
    void** primaryVtable;            // 0x00
    void* renderState;               // 0x08
    void** shaderVtable;             // 0x10

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings& Bindings()
    {
        return *reinterpret_cast<ShaderBindings*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* BSImagespaceShaderBlurY9_270CS_vftable_NiRefObject[];
extern void* BSImagespaceShaderBlurY9_270CS_vftable_BSReloadShaderI[];
extern void* BSImagespaceShaderBlurY9_270CS_vftable[];

void BSImagespaceComputeShader_ctor(BSImagespaceShaderBrightPassBlur9* shader, const char* program);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderBrightPassBlur9* shader);

// Sets up the ISBlur9_Y_270_CS shader: its vtables, its two passes, and the
// constant and texture names it binds.
BSImagespaceShaderBlurY9_270CS* BSImagespaceShaderBlurY9_270CS_ctor(BSImagespaceShaderBlurY9_270CS* shader)
{
    BSImagespaceComputeShader_ctor(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader), "ISBlur9_Y_270_CS");
    shader->primaryVtable = BSImagespaceShaderBlurY9_270CS_vftable_NiRefObject;
    shader->shaderVtable = BSImagespaceShaderBlurY9_270CS_vftable_BSReloadShaderI;
    shader->EffectVtable() = BSImagespaceShaderBlurY9_270CS_vftable;
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&shader->Passes(), 2);

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 11;
    ShaderNameArray& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderBlur9_Y_270_CS";
    bindings.entryName = "ISBlurCS";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("ScreenInfos");
    constants.Append("BlurScale");
    constants.Append("BlurOffsets");
    constants.Append("BlurOffsets[1]");
    constants.Append("BlurOffsets[2]");
    constants.Append("BlurOffsets[3]");
    constants.Append("BlurOffsets[4]");
    constants.Append("BlurOffsets[5]");
    constants.Append("BlurOffsets[6]");
    constants.Append("BlurOffsets[7]");
    constants.Append("BlurOffsets[8]");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");

    bindings.inputCount = 5;
    bindings.passFlags = 9;
    BSImagespaceShader_Initialize(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader));
    return shader;
}
}   // namespace ns_BSImagespaceShaderBlurY9_270CS_ctor

// @f4 0x1427e7f10  bsshader/shaders/bsimagespaceshaderbokehdepthoffield.h:85
namespace ns_BSImagespaceShaderBokehDepthOfFieldPass2_ctor {
// Grows the array's block to hold at least desired names.
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray : BSTArrayHeapAllocator
{
    BSTArrayBase items;              // 0x10

    // Makes room for at least desired names.
    void Reserve(uint32_t desired)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        BSTArrayBase_SetAllocSize(items, allocator, capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        const uint32_t slotIndex = items.AddUninitialized(allocator, capacity, sizeof(const char*));
        const char** slot;
        if (slotIndex != static_cast<uint32_t>(-1) && (slot = static_cast<const char**>(data) + slotIndex) != NULL)
            *slot = name;
    }
};

// Name, entry point and the resource arrays a shader pass binds.
struct ShaderBindings
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray vertexConstants; // 0x20
    ShaderNameArray pixelConstants;  // 0x38
    ShaderNameArray textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the bright-pass blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderBrightPassBlur9;

// The second bokeh depth of field pass (horizontal blur).  src: RTTI (??_7BSImagespaceShaderBokehDepthOfFieldPass2@@6B@)
struct BSImagespaceShaderBokehDepthOfFieldPass2
{
    void** primaryVtable;            // 0x00
    void* renderState;               // 0x08
    void** shaderVtable;             // 0x10

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings& Bindings()
    {
        return *reinterpret_cast<ShaderBindings*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* BSImagespaceShaderBokehDepthOfFieldPass2_vftable_NiRefObject[];
extern void* BSImagespaceShaderBokehDepthOfFieldPass2_vftable_BSReloadShaderI[];
extern void* BSImagespaceShaderBokehDepthOfFieldPass2_vftable[];

void BSImagespaceShader_ctor(BSImagespaceShaderBrightPassBlur9* shader, const char* program);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderBrightPassBlur9* shader);

// Sets up the horizontal bokeh blur pass: its vtables, its passes, and the constant and
// texture names it binds.
BSImagespaceShaderBokehDepthOfFieldPass2* BSImagespaceShaderBokehDepthOfFieldPass2_ctor(BSImagespaceShaderBokehDepthOfFieldPass2* shader)
{
    BSImagespaceShader_ctor(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader), "ISBokehBlurHoriz");
    shader->primaryVtable = BSImagespaceShaderBokehDepthOfFieldPass2_vftable_NiRefObject;
    shader->shaderVtable = BSImagespaceShaderBokehDepthOfFieldPass2_vftable_BSReloadShaderI;
    shader->EffectVtable() = BSImagespaceShaderBokehDepthOfFieldPass2_vftable;
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&shader->Passes(), 2);

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 4;
    ShaderNameArray& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderBokehDepthOfFieldPass2";
    bindings.entryName = "ISBokehBlur";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("params");
    constants.Append("params2");
    constants.Append("params3");
    constants.Append("params4");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("colorMap");

    bindings.inputCount = 1;
    BSImagespaceShader_Initialize(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader));
    return shader;
}
}   // namespace ns_BSImagespaceShaderBokehDepthOfFieldPass2_ctor

// @f4 0x1427e8140  bsshader/shaders/bsimagespaceshaderbokehdepthoffield.h:118
namespace ns_BSImagespaceShaderBokehDepthOfFieldPass3_ctor {
// Grows the array's block to hold at least desired names.
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray : BSTArrayHeapAllocator
{
    BSTArrayBase items;              // 0x10

    // Makes room for at least desired names.
    void Reserve(uint32_t desired)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        BSTArrayBase_SetAllocSize(items, allocator, capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        const uint32_t slotIndex = items.AddUninitialized(allocator, capacity, sizeof(const char*));
        const char** slot;
        if (slotIndex != static_cast<uint32_t>(-1) && (slot = static_cast<const char**>(data) + slotIndex) != NULL)
            *slot = name;
    }
};

// Name, entry point and the resource arrays a shader pass binds.
struct ShaderBindings
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray vertexConstants; // 0x20
    ShaderNameArray pixelConstants;  // 0x38
    ShaderNameArray textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the bright-pass blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderBrightPassBlur9;

// The third bokeh depth of field pass (vertical blur).  src: RTTI (??_7BSImagespaceShaderBokehDepthOfFieldPass3@@6B@)
struct BSImagespaceShaderBokehDepthOfFieldPass3
{
    void** primaryVtable;            // 0x00
    void* renderState;               // 0x08
    void** shaderVtable;             // 0x10

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings& Bindings()
    {
        return *reinterpret_cast<ShaderBindings*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* BSImagespaceShaderBokehDepthOfFieldPass3_vftable_NiRefObject[];
extern void* BSImagespaceShaderBokehDepthOfFieldPass3_vftable_BSReloadShaderI[];
extern void* BSImagespaceShaderBokehDepthOfFieldPass3_vftable[];

void BSImagespaceShader_ctor(BSImagespaceShaderBrightPassBlur9* shader, const char* program);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderBrightPassBlur9* shader);

// Sets up the vertical bokeh blur pass: its vtables, its passes, and the constant and
// texture names it binds.
BSImagespaceShaderBokehDepthOfFieldPass3* BSImagespaceShaderBokehDepthOfFieldPass3_ctor(BSImagespaceShaderBokehDepthOfFieldPass3* shader)
{
    BSImagespaceShader_ctor(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader), "ISBokehBlurVert");
    shader->primaryVtable = BSImagespaceShaderBokehDepthOfFieldPass3_vftable_NiRefObject;
    shader->shaderVtable = BSImagespaceShaderBokehDepthOfFieldPass3_vftable_BSReloadShaderI;
    shader->EffectVtable() = BSImagespaceShaderBokehDepthOfFieldPass3_vftable;
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&shader->Passes(), 2);

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 4;
    ShaderNameArray& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderBokehDepthOfFieldPass3";
    bindings.entryName = "ISBokehBlur";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("params");
    constants.Append("params2");
    constants.Append("params3");
    constants.Append("params4");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("colorMap");

    bindings.inputCount = 1;
    BSImagespaceShader_Initialize(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader));
    return shader;
}
}   // namespace ns_BSImagespaceShaderBokehDepthOfFieldPass3_ctor

// @f4 0x1427e8a20  bsshader/shaders/bsimagespaceshaderblur.h:770
namespace ns_BSImagespaceShaderBrightPassBlur11_ctor {
typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> ShaderNameAllocator;

// Grows the array to at least the requested capacity.
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                   uint32_t desired, uint32_t itemSize);

// Appends uninitialized items, growing the array; returns the first new index or 0xFFFFFFFF.
uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                       uint32_t itemSize);

struct ShaderNameArray
{
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    void Reserve(uint32_t desired)
    {
        ShaderNameAllocator allocator(&heap);
        BSTArrayBase_SetAllocSize(&base, &allocator, heap.capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        ShaderNameAllocator allocator(&heap);
        const uint32_t index = BSTArrayBase_AddUninitialized(&base, &allocator, heap.capacity, sizeof(const char*));
        if (index != 0xFFFFFFFF)
        {
            typedef const char* ShaderName;
            new (static_cast<const char**>(heap.data) + index) ShaderName(name);
        }
    }
};

struct ShaderBindings
{
    bool initialized;                 // 0x1c0
    const char* typeName;             // 0x1c8
    const char* entryName;            // 0x1d0
    uint32_t inputCount;              // 0x1d8
    uint8_t passFlags;                // 0x1dc
    ShaderNameArray vertexConstants;  // 0x1e0
    ShaderNameArray pixelConstants;   // 0x1f8
    ShaderNameArray textures;         // 0x210
};

struct PassArray;

struct BSImagespaceShaderBrightPassBlur11
{
    void** primaryVtable;   // 0x000
    void* renderState;      // 0x008
    void** shaderVtable;    // 0x010

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings& Bindings()
    {
        return *reinterpret_cast<ShaderBindings*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* BSImagespaceShaderBrightPassBlur11_vftable_NiRefObject[];
extern void* BSImagespaceShaderBrightPassBlur11_vftable_BSReloadShaderI[];
extern void* BSImagespaceShaderBrightPassBlur11_vftable[];

void BSImagespaceShader_ctor(BSImagespaceShaderBrightPassBlur11* shader, const char* program);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderBrightPassBlur11* shader);

inline void ConstructShader(BSImagespaceShaderBrightPassBlur11* shader, const char* name, const char* typeName)
{
    BSImagespaceShader_ctor(shader, name);
    shader->primaryVtable = BSImagespaceShaderBrightPassBlur11_vftable_NiRefObject;
    shader->shaderVtable = BSImagespaceShaderBrightPassBlur11_vftable_BSReloadShaderI;
    shader->EffectVtable() = BSImagespaceShaderBrightPassBlur11_vftable;
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&shader->Passes(), 3);
    shader->Bindings().typeName = typeName;
    shader->Bindings().entryName = "ISBlur";
}

BSImagespaceShaderBrightPassBlur11* BSImagespaceShaderBrightPassBlur11_ctor(BSImagespaceShaderBrightPassBlur11* shader)
{
    ConstructShader(shader, "ISBrightPassBlur11", "BSImagespaceShaderBrightPassBlur11");

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.base.size + 13;
    ShaderNameArray& constants = bindings.pixelConstants;
    const uint32_t capacity = shader->Bindings().pixelConstants.heap.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("BlurBrightPass");
    constants.Append("BlurScale");
    constants.Append("BlurOffsets");
    constants.Append("BlurOffsets[1]");
    constants.Append("BlurOffsets[2]");
    constants.Append("BlurOffsets[3]");
    constants.Append("BlurOffsets[4]");
    constants.Append("BlurOffsets[5]");
    constants.Append("BlurOffsets[6]");
    constants.Append("BlurOffsets[7]");
    constants.Append("BlurOffsets[8]");
    constants.Append("BlurOffsets[9]");
    constants.Append("BlurOffsets[10]");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");
    textures.Append("AvgLum");

    shader->Bindings().inputCount = 5;
    BSImagespaceShader_Initialize(shader);
    return shader;
}
}   // namespace ns_BSImagespaceShaderBrightPassBlur11_ctor

// @f4 0x1427e8ea0  bsshader/shaders/bsimagespaceshaderblur.h:815
namespace ns_BSImagespaceShaderBrightPassBlur13_ctor {
typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> ShaderNameAllocator;

// Grows the array to at least the requested capacity.
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                   uint32_t desired, uint32_t itemSize);

// Appends uninitialized items, growing the array; returns the first new index or 0xFFFFFFFF.
uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                       uint32_t itemSize);

struct ShaderNameArray
{
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    void Reserve(uint32_t desired)
    {
        ShaderNameAllocator allocator(&heap);
        BSTArrayBase_SetAllocSize(&base, &allocator, heap.capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        ShaderNameAllocator allocator(&heap);
        const uint32_t index = BSTArrayBase_AddUninitialized(&base, &allocator, heap.capacity, sizeof(const char*));
        if (index != 0xFFFFFFFF)
        {
            typedef const char* ShaderName;
            new (static_cast<const char**>(heap.data) + index) ShaderName(name);
        }
    }
};

struct ShaderBindings
{
    bool initialized;                 // 0x1c0
    const char* typeName;             // 0x1c8
    const char* entryName;            // 0x1d0
    uint32_t inputCount;              // 0x1d8
    uint8_t passFlags;                // 0x1dc
    ShaderNameArray vertexConstants;  // 0x1e0
    ShaderNameArray pixelConstants;   // 0x1f8
    ShaderNameArray textures;         // 0x210
};

struct PassArray;

struct BSImagespaceShaderBrightPassBlur13
{
    void** primaryVtable;   // 0x000
    void* renderState;      // 0x008
    void** shaderVtable;    // 0x010

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings& Bindings()
    {
        return *reinterpret_cast<ShaderBindings*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* BSImagespaceShaderBrightPassBlur13_vftable_NiRefObject[];
extern void* BSImagespaceShaderBrightPassBlur13_vftable_BSReloadShaderI[];
extern void* BSImagespaceShaderBrightPassBlur13_vftable[];

void BSImagespaceShader_ctor(BSImagespaceShaderBrightPassBlur13* shader, const char* program);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderBrightPassBlur13* shader);

inline void ConstructShader(BSImagespaceShaderBrightPassBlur13* shader, const char* name, const char* typeName)
{
    BSImagespaceShader_ctor(shader, name);
    shader->primaryVtable = BSImagespaceShaderBrightPassBlur13_vftable_NiRefObject;
    shader->shaderVtable = BSImagespaceShaderBrightPassBlur13_vftable_BSReloadShaderI;
    shader->EffectVtable() = BSImagespaceShaderBrightPassBlur13_vftable;
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&shader->Passes(), 3);
    shader->Bindings().typeName = typeName;
    shader->Bindings().entryName = "ISBlur";
}

BSImagespaceShaderBrightPassBlur13* BSImagespaceShaderBrightPassBlur13_ctor(BSImagespaceShaderBrightPassBlur13* shader)
{
    ConstructShader(shader, "ISBrightPassBlur13", "BSImagespaceShaderBrightPassBlur13");

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.base.size + 15;
    ShaderNameArray& constants = bindings.pixelConstants;
    const uint32_t capacity = shader->Bindings().pixelConstants.heap.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("BlurBrightPass");
    constants.Append("BlurScale");
    constants.Append("BlurOffsets");
    constants.Append("BlurOffsets[1]");
    constants.Append("BlurOffsets[2]");
    constants.Append("BlurOffsets[3]");
    constants.Append("BlurOffsets[4]");
    constants.Append("BlurOffsets[5]");
    constants.Append("BlurOffsets[6]");
    constants.Append("BlurOffsets[7]");
    constants.Append("BlurOffsets[8]");
    constants.Append("BlurOffsets[9]");
    constants.Append("BlurOffsets[10]");
    constants.Append("BlurOffsets[11]");
    constants.Append("BlurOffsets[12]");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");
    textures.Append("AvgLum");

    shader->Bindings().inputCount = 5;
    BSImagespaceShader_Initialize(shader);
    return shader;
}
}   // namespace ns_BSImagespaceShaderBrightPassBlur13_ctor

// @f4 0x1427e93a0  bsshader/shaders/bsimagespaceshaderblur.h:862
namespace ns_BSImagespaceShaderBrightPassBlur15_ctor {
typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> ShaderNameAllocator;

// Grows the array to at least the requested capacity.
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                   uint32_t desired, uint32_t itemSize);

// Appends uninitialized items, growing the array; returns the first new index or 0xFFFFFFFF.
uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                       uint32_t itemSize);

struct ShaderNameArray
{
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    void Reserve(uint32_t desired)
    {
        ShaderNameAllocator allocator(&heap);
        BSTArrayBase_SetAllocSize(&base, &allocator, heap.capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        ShaderNameAllocator allocator(&heap);
        const uint32_t index = BSTArrayBase_AddUninitialized(&base, &allocator, heap.capacity, sizeof(const char*));
        if (index != 0xFFFFFFFF)
        {
            typedef const char* ShaderName;
            new (static_cast<const char**>(heap.data) + index) ShaderName(name);
        }
    }
};

struct ShaderBindings
{
    bool initialized;                 // 0x1c0
    const char* typeName;             // 0x1c8
    const char* entryName;            // 0x1d0
    uint32_t inputCount;              // 0x1d8
    uint8_t passFlags;                // 0x1dc
    ShaderNameArray vertexConstants;  // 0x1e0
    ShaderNameArray pixelConstants;   // 0x1f8
    ShaderNameArray textures;         // 0x210
};

struct PassArray;

struct BSImagespaceShaderBrightPassBlur15
{
    void** primaryVtable;   // 0x000
    void* renderState;      // 0x008
    void** shaderVtable;    // 0x010

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings& Bindings()
    {
        return *reinterpret_cast<ShaderBindings*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* BSImagespaceShaderBrightPassBlur15_vftable_NiRefObject[];
extern void* BSImagespaceShaderBrightPassBlur15_vftable_BSReloadShaderI[];
extern void* BSImagespaceShaderBrightPassBlur15_vftable[];

void BSImagespaceShader_ctor(BSImagespaceShaderBrightPassBlur15* shader, const char* program);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderBrightPassBlur15* shader);

inline void ConstructShader(BSImagespaceShaderBrightPassBlur15* shader, const char* name, const char* typeName)
{
    BSImagespaceShader_ctor(shader, name);
    shader->primaryVtable = BSImagespaceShaderBrightPassBlur15_vftable_NiRefObject;
    shader->shaderVtable = BSImagespaceShaderBrightPassBlur15_vftable_BSReloadShaderI;
    shader->EffectVtable() = BSImagespaceShaderBrightPassBlur15_vftable;
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&shader->Passes(), 3);
    shader->Bindings().typeName = typeName;
    shader->Bindings().entryName = "ISBlur";
}

BSImagespaceShaderBrightPassBlur15* BSImagespaceShaderBrightPassBlur15_ctor(BSImagespaceShaderBrightPassBlur15* shader)
{
    ConstructShader(shader, "ISBrightPassBlur15", "BSImagespaceShaderBrightPassBlur15");

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.base.size + 17;
    ShaderNameArray& constants = bindings.pixelConstants;
    const uint32_t capacity = shader->Bindings().pixelConstants.heap.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("BlurBrightPass");
    constants.Append("BlurScale");
    constants.Append("BlurOffsets");
    constants.Append("BlurOffsets[1]");
    constants.Append("BlurOffsets[2]");
    constants.Append("BlurOffsets[3]");
    constants.Append("BlurOffsets[4]");
    constants.Append("BlurOffsets[5]");
    constants.Append("BlurOffsets[6]");
    constants.Append("BlurOffsets[7]");
    constants.Append("BlurOffsets[8]");
    constants.Append("BlurOffsets[9]");
    constants.Append("BlurOffsets[10]");
    constants.Append("BlurOffsets[11]");
    constants.Append("BlurOffsets[12]");
    constants.Append("BlurOffsets[13]");
    constants.Append("BlurOffsets[14]");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");
    textures.Append("AvgLum");

    shader->Bindings().inputCount = 5;
    BSImagespaceShader_Initialize(shader);
    return shader;
}
}   // namespace ns_BSImagespaceShaderBrightPassBlur15_ctor

// @f4 0x1427e9910  bsshader/shaders/bsimagespaceshaderblur.h:610
namespace ns_BSImagespaceShaderBrightPassBlur3_ctor {
// Grows the array's block to hold at least desired names.
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray : BSTArrayHeapAllocator
{
    BSTArrayBase items;              // 0x10

    // Makes room for at least desired names.
    void Reserve(uint32_t desired)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        BSTArrayBase_SetAllocSize(items, allocator, capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        const uint32_t slotIndex = items.AddUninitialized(allocator, capacity, sizeof(const char*));
        const char** slot;
        if (slotIndex != static_cast<uint32_t>(-1) && (slot = static_cast<const char**>(data) + slotIndex) != NULL)
            *slot = name;
    }
};

// Name, entry point and the resource arrays a shader pass binds.
struct ShaderBindings
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray vertexConstants; // 0x20
    ShaderNameArray pixelConstants;  // 0x38
    ShaderNameArray textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the bright-pass blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderBrightPassBlur9;

// The bright-pass three-tap blur image space shader.  src: RTTI (??_7BSImagespaceShaderBrightPassBlur3@@6B@)
struct BSImagespaceShaderBrightPassBlur3
{
    void** primaryVtable;            // 0x00
    void* renderState;               // 0x08
    void** shaderVtable;             // 0x10

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings& Bindings()
    {
        return *reinterpret_cast<ShaderBindings*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* BSImagespaceShaderBrightPassBlur3_vftable_NiRefObject[];
extern void* BSImagespaceShaderBrightPassBlur3_vftable_BSReloadShaderI[];
extern void* BSImagespaceShaderBrightPassBlur3_vftable[];

void BSImagespaceShader_ctor(BSImagespaceShaderBrightPassBlur9* shader, const char* program);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderBrightPassBlur9* shader);

// Sets up the bright-pass three-tap blur shader: its vtables, its passes, and the constant and
// texture names it binds.
BSImagespaceShaderBrightPassBlur3* BSImagespaceShaderBrightPassBlur3_ctor(BSImagespaceShaderBrightPassBlur3* shader)
{
    BSImagespaceShader_ctor(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader), "ISBrightPassBlur3");
    shader->primaryVtable = BSImagespaceShaderBrightPassBlur3_vftable_NiRefObject;
    shader->shaderVtable = BSImagespaceShaderBrightPassBlur3_vftable_BSReloadShaderI;
    shader->EffectVtable() = BSImagespaceShaderBrightPassBlur3_vftable;
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&shader->Passes(), 3);

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 5;
    ShaderNameArray& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderBrightPassBlur3";
    bindings.entryName = "ISBlur";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("BlurBrightPass");
    constants.Append("BlurScale");
    constants.Append("BlurOffsets");
    constants.Append("BlurOffsets[1]");
    constants.Append("BlurOffsets[2]");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");
    textures.Append("AvgLum");

    bindings.inputCount = 5;
    BSImagespaceShader_Initialize(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader));
    return shader;
}
}   // namespace ns_BSImagespaceShaderBrightPassBlur3_ctor

// @f4 0x1427e9bb0  bsshader/shaders/bsimagespaceshaderblur.h:647
namespace ns_BSImagespaceShaderBrightPassBlur5_ctor {
// Grows the array's block to hold at least desired names.
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray : BSTArrayHeapAllocator
{
    BSTArrayBase items;              // 0x10

    // Makes room for at least desired names.
    void Reserve(uint32_t desired)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        BSTArrayBase_SetAllocSize(items, allocator, capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        const uint32_t slotIndex = items.AddUninitialized(allocator, capacity, sizeof(const char*));
        const char** slot;
        if (slotIndex != static_cast<uint32_t>(-1) && (slot = static_cast<const char**>(data) + slotIndex) != NULL)
            *slot = name;
    }
};

// Name, entry point and the resource arrays a shader pass binds.
struct ShaderBindings
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray vertexConstants; // 0x20
    ShaderNameArray pixelConstants;  // 0x38
    ShaderNameArray textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the bright-pass blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderBrightPassBlur9;

// The ISBrightPassBlur5 image space shader.  src: RTTI (??_7BSImagespaceShaderBrightPassBlur5@@6B@)
struct BSImagespaceShaderBrightPassBlur5
{
    void** primaryVtable;            // 0x00
    void* renderState;               // 0x08
    void** shaderVtable;             // 0x10

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings& Bindings()
    {
        return *reinterpret_cast<ShaderBindings*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* BSImagespaceShaderBrightPassBlur5_vftable_NiRefObject[];
extern void* BSImagespaceShaderBrightPassBlur5_vftable_BSReloadShaderI[];
extern void* BSImagespaceShaderBrightPassBlur5_vftable[];

void BSImagespaceShader_ctor(BSImagespaceShaderBrightPassBlur9* shader, const char* program);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderBrightPassBlur9* shader);

// Sets up the ISBrightPassBlur5 shader: its vtables, its three passes, and the
// constant and texture names it binds.
BSImagespaceShaderBrightPassBlur5* BSImagespaceShaderBrightPassBlur5_ctor(BSImagespaceShaderBrightPassBlur5* shader)
{
    BSImagespaceShader_ctor(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader), "ISBrightPassBlur5");
    shader->primaryVtable = BSImagespaceShaderBrightPassBlur5_vftable_NiRefObject;
    shader->shaderVtable = BSImagespaceShaderBrightPassBlur5_vftable_BSReloadShaderI;
    shader->EffectVtable() = BSImagespaceShaderBrightPassBlur5_vftable;
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&shader->Passes(), 3);

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 7;
    ShaderNameArray& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderBrightPassBlur5";
    bindings.entryName = "ISBlur";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("BlurBrightPass");
    constants.Append("BlurScale");
    constants.Append("BlurOffsets");
    constants.Append("BlurOffsets[1]");
    constants.Append("BlurOffsets[2]");
    constants.Append("BlurOffsets[3]");
    constants.Append("BlurOffsets[4]");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");
    textures.Append("AvgLum");

    bindings.inputCount = 5;
    BSImagespaceShader_Initialize(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader));
    return shader;
}
}   // namespace ns_BSImagespaceShaderBrightPassBlur5_ctor

// @f4 0x1427e9ed0  bsshader/shaders/bsimagespaceshaderblur.h:686
namespace ns_BSImagespaceShaderBrightPassBlur7_ctor {
// Grows the array's block to hold at least desired names.
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray : BSTArrayHeapAllocator
{
    BSTArrayBase items;              // 0x10

    // Makes room for at least desired names.
    void Reserve(uint32_t desired)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        BSTArrayBase_SetAllocSize(items, allocator, capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        const uint32_t slotIndex = items.AddUninitialized(allocator, capacity, sizeof(const char*));
        const char** slot;
        if (slotIndex != static_cast<uint32_t>(-1) && (slot = static_cast<const char**>(data) + slotIndex) != NULL)
            *slot = name;
    }
};

// Name, entry point and the resource arrays a shader pass binds.
struct ShaderBindings
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray vertexConstants; // 0x20
    ShaderNameArray pixelConstants;  // 0x38
    ShaderNameArray textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the bright-pass blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderBrightPassBlur9;

// The ISBrightPassBlur7 image space shader.  src: RTTI (??_7BSImagespaceShaderBrightPassBlur7@@6B@)
struct BSImagespaceShaderBrightPassBlur7
{
    void** primaryVtable;            // 0x00
    void* renderState;               // 0x08
    void** shaderVtable;             // 0x10

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings& Bindings()
    {
        return *reinterpret_cast<ShaderBindings*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* BSImagespaceShaderBrightPassBlur7_vftable_NiRefObject[];
extern void* BSImagespaceShaderBrightPassBlur7_vftable_BSReloadShaderI[];
extern void* BSImagespaceShaderBrightPassBlur7_vftable[];

void BSImagespaceShader_ctor(BSImagespaceShaderBrightPassBlur9* shader, const char* program);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderBrightPassBlur9* shader);

// Sets up the ISBrightPassBlur7 shader: its vtables, its three passes, and the
// constant and texture names it binds.
BSImagespaceShaderBrightPassBlur7* BSImagespaceShaderBrightPassBlur7_ctor(BSImagespaceShaderBrightPassBlur7* shader)
{
    BSImagespaceShader_ctor(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader), "ISBrightPassBlur7");
    shader->primaryVtable = BSImagespaceShaderBrightPassBlur7_vftable_NiRefObject;
    shader->shaderVtable = BSImagespaceShaderBrightPassBlur7_vftable_BSReloadShaderI;
    shader->EffectVtable() = BSImagespaceShaderBrightPassBlur7_vftable;
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&shader->Passes(), 3);

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 9;
    ShaderNameArray& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderBrightPassBlur7";
    bindings.entryName = "ISBlur";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("BlurBrightPass");
    constants.Append("BlurScale");
    constants.Append("BlurOffsets");
    constants.Append("BlurOffsets[1]");
    constants.Append("BlurOffsets[2]");
    constants.Append("BlurOffsets[3]");
    constants.Append("BlurOffsets[4]");
    constants.Append("BlurOffsets[5]");
    constants.Append("BlurOffsets[6]");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");
    textures.Append("AvgLum");

    bindings.inputCount = 5;
    BSImagespaceShader_Initialize(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader));
    return shader;
}
}   // namespace ns_BSImagespaceShaderBrightPassBlur7_ctor

// @f4 0x1427ea260  bsshader/shaders/bsimagespaceshaderblur.h:727
namespace ns_BSImagespaceShaderBrightPassBlur9_ctor {
// Grows the array's block to hold at least desired names.
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray : BSTArrayHeapAllocator
{
    BSTArrayBase items;              // 0x10

    // Makes room for at least desired names.
    void Reserve(uint32_t desired)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        BSTArrayBase_SetAllocSize(items, allocator, capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        const uint32_t slotIndex = items.AddUninitialized(allocator, capacity, sizeof(const char*));
        const char** slot;
        if (slotIndex != static_cast<uint32_t>(-1) && (slot = static_cast<const char**>(data) + slotIndex) != NULL)
            *slot = name;
    }
};

// Name, entry point and the resource arrays a shader pass binds.
struct ShaderBindings
{
    bool initialized;                // 0x00
    const char* typeName;            // 0x08
    const char* entryName;           // 0x10
    uint32_t inputCount;             // 0x18
    uint8_t passFlags;               // 0x1c
    ShaderNameArray vertexConstants; // 0x20
    ShaderNameArray pixelConstants;  // 0x38
    ShaderNameArray textures;        // 0x50
};

struct PassArray;

// The bright-pass blur image space shader (nine taps).
struct BSImagespaceShaderBrightPassBlur9
{
    void** primaryVtable;            // 0x00
    void* renderState;               // 0x08
    void** shaderVtable;             // 0x10

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings& Bindings()
    {
        return *reinterpret_cast<ShaderBindings*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* BSImagespaceShaderBrightPassBlur9_vftable_NiRefObject[];
extern void* BSImagespaceShaderBrightPassBlur9_vftable_BSReloadShaderI[];
extern void* BSImagespaceShaderBrightPassBlur9_vftable[];

void BSImagespaceShader_ctor(BSImagespaceShaderBrightPassBlur9* shader, const char* program);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderBrightPassBlur9* shader);

// Sets up the bright-pass blur image space shader: its vtables, its three
// passes, and the constant and texture names it binds.
BSImagespaceShaderBrightPassBlur9* BSImagespaceShaderBrightPassBlur9_ctor(BSImagespaceShaderBrightPassBlur9* shader)
{
    BSImagespaceShader_ctor(shader, "ISBrightPassBlur9");
    shader->primaryVtable = BSImagespaceShaderBrightPassBlur9_vftable_NiRefObject;
    shader->shaderVtable = BSImagespaceShaderBrightPassBlur9_vftable_BSReloadShaderI;
    shader->EffectVtable() = BSImagespaceShaderBrightPassBlur9_vftable;
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&shader->Passes(), 3);

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 11;
    ShaderNameArray& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderBrightPassBlur9";
    bindings.entryName = "ISBlur";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("BlurBrightPass");
    constants.Append("BlurScale");
    constants.Append("BlurOffsets");
    constants.Append("BlurOffsets[1]");
    constants.Append("BlurOffsets[2]");
    constants.Append("BlurOffsets[3]");
    constants.Append("BlurOffsets[4]");
    constants.Append("BlurOffsets[5]");
    constants.Append("BlurOffsets[6]");
    constants.Append("BlurOffsets[7]");
    constants.Append("BlurOffsets[8]");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");
    textures.Append("AvgLum");

    bindings.inputCount = 5;
    BSImagespaceShader_Initialize(shader);
    return shader;
}
}   // namespace ns_BSImagespaceShaderBrightPassBlur9_ctor

// @f4 0x1427ea670  bsshader/shaders/bsimagespaceshaderblurcs.h:873
namespace ns_BSImagespaceShaderBrightPassBlurY11_270CS_ctor {
typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> ShaderNameAllocator;

// Grows the array to at least the requested capacity.
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                   uint32_t desired, uint32_t itemSize);

// Appends uninitialized items, growing the array; returns the first new index or 0xFFFFFFFF.
uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                       uint32_t itemSize);

struct ShaderNameArray
{
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    void Reserve(uint32_t desired)
    {
        ShaderNameAllocator allocator(&heap);
        BSTArrayBase_SetAllocSize(&base, &allocator, heap.capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        ShaderNameAllocator allocator(&heap);
        const uint32_t index = BSTArrayBase_AddUninitialized(&base, &allocator, heap.capacity, sizeof(const char*));
        if (index != 0xFFFFFFFF)
        {
            typedef const char* ShaderName;
            new (static_cast<const char**>(heap.data) + index) ShaderName(name);
        }
    }
};

struct ShaderBindings
{
    bool initialized;                 // 0x1c0
    const char* typeName;             // 0x1c8
    const char* entryName;            // 0x1d0
    uint32_t inputCount;              // 0x1d8
    uint8_t passFlags;                // 0x1dc
    ShaderNameArray vertexConstants;  // 0x1e0
    ShaderNameArray pixelConstants;   // 0x1f8
    ShaderNameArray textures;         // 0x210
};

struct PassArray;

struct BSImagespaceShaderBrightPassBlurY11_270CS
{
    void** primaryVtable;   // 0x000
    void* renderState;      // 0x008
    void** shaderVtable;    // 0x010

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings& Bindings()
    {
        return *reinterpret_cast<ShaderBindings*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* BSImagespaceShaderBrightPassBlurY11_270CS_vftable_NiRefObject[];
extern void* BSImagespaceShaderBrightPassBlurY11_270CS_vftable_BSReloadShaderI[];
extern void* BSImagespaceShaderBrightPassBlurY11_270CS_vftable[];

void BSImagespaceComputeShader_ctor(BSImagespaceShaderBrightPassBlurY11_270CS* shader, const char* program);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderBrightPassBlurY11_270CS* shader);

inline void ConstructShader(BSImagespaceShaderBrightPassBlurY11_270CS* shader, const char* name, const char* typeName)
{
    BSImagespaceComputeShader_ctor(shader, name);
    shader->primaryVtable = BSImagespaceShaderBrightPassBlurY11_270CS_vftable_NiRefObject;
    shader->shaderVtable = BSImagespaceShaderBrightPassBlurY11_270CS_vftable_BSReloadShaderI;
    shader->EffectVtable() = BSImagespaceShaderBrightPassBlurY11_270CS_vftable;
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&shader->Passes(), 3);
    shader->Bindings().typeName = typeName;
    shader->Bindings().entryName = "ISBlurCS";
}

BSImagespaceShaderBrightPassBlurY11_270CS* BSImagespaceShaderBrightPassBlurY11_270CS_ctor(BSImagespaceShaderBrightPassBlurY11_270CS* shader)
{
    ConstructShader(shader, "ISBrightPassBlur11_Y_270_CS", "BSImagespaceShaderBrightPassBlur11_Y_270_CS");

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.base.size + 14;
    ShaderNameArray& constants = bindings.pixelConstants;
    const uint32_t capacity = shader->Bindings().pixelConstants.heap.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("ScreenInfos");
    constants.Append("BlurBrightPass");
    constants.Append("BlurScale");
    constants.Append("BlurOffsets");
    constants.Append("BlurOffsets[1]");
    constants.Append("BlurOffsets[2]");
    constants.Append("BlurOffsets[3]");
    constants.Append("BlurOffsets[4]");
    constants.Append("BlurOffsets[5]");
    constants.Append("BlurOffsets[6]");
    constants.Append("BlurOffsets[7]");
    constants.Append("BlurOffsets[8]");
    constants.Append("BlurOffsets[9]");
    constants.Append("BlurOffsets[10]");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");
    textures.Append("AvgLum");

    shader->Bindings().inputCount = 5;
    shader->Bindings().passFlags = 9;
    BSImagespaceShader_Initialize(shader);
    return shader;
}
}   // namespace ns_BSImagespaceShaderBrightPassBlurY11_270CS_ctor

// @f4 0x1427eab30  bsshader/shaders/bsimagespaceshaderblurcs.h:827
namespace ns_BSImagespaceShaderBrightPassBlurY13_270CS_ctor {
typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> ShaderNameAllocator;

// Grows the array to at least the requested capacity.
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                   uint32_t desired, uint32_t itemSize);

// Appends uninitialized items, growing the array; returns the first new index or 0xFFFFFFFF.
uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                       uint32_t itemSize);

struct ShaderNameArray
{
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    void Reserve(uint32_t desired)
    {
        ShaderNameAllocator allocator(&heap);
        BSTArrayBase_SetAllocSize(&base, &allocator, heap.capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        ShaderNameAllocator allocator(&heap);
        const uint32_t index = BSTArrayBase_AddUninitialized(&base, &allocator, heap.capacity, sizeof(const char*));
        if (index != 0xFFFFFFFF)
        {
            typedef const char* ShaderName;
            new (static_cast<const char**>(heap.data) + index) ShaderName(name);
        }
    }
};

struct ShaderBindings
{
    bool initialized;                 // 0x1c0
    const char* typeName;             // 0x1c8
    const char* entryName;            // 0x1d0
    uint32_t inputCount;              // 0x1d8
    uint8_t passFlags;                // 0x1dc
    ShaderNameArray vertexConstants;  // 0x1e0
    ShaderNameArray pixelConstants;   // 0x1f8
    ShaderNameArray textures;         // 0x210
};

struct PassArray;

struct BSImagespaceShaderBrightPassBlurY13_270CS
{
    void** primaryVtable;   // 0x000
    void* renderState;      // 0x008
    void** shaderVtable;    // 0x010

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings& Bindings()
    {
        return *reinterpret_cast<ShaderBindings*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* BSImagespaceShaderBrightPassBlurY13_270CS_vftable_NiRefObject[];
extern void* BSImagespaceShaderBrightPassBlurY13_270CS_vftable_BSReloadShaderI[];
extern void* BSImagespaceShaderBrightPassBlurY13_270CS_vftable[];

void BSImagespaceComputeShader_ctor(BSImagespaceShaderBrightPassBlurY13_270CS* shader, const char* program);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderBrightPassBlurY13_270CS* shader);

inline void ConstructShader(BSImagespaceShaderBrightPassBlurY13_270CS* shader, const char* name, const char* typeName)
{
    BSImagespaceComputeShader_ctor(shader, name);
    shader->primaryVtable = BSImagespaceShaderBrightPassBlurY13_270CS_vftable_NiRefObject;
    shader->shaderVtable = BSImagespaceShaderBrightPassBlurY13_270CS_vftable_BSReloadShaderI;
    shader->EffectVtable() = BSImagespaceShaderBrightPassBlurY13_270CS_vftable;
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&shader->Passes(), 3);
    shader->Bindings().typeName = typeName;
    shader->Bindings().entryName = "ISBlurCS";
}

BSImagespaceShaderBrightPassBlurY13_270CS* BSImagespaceShaderBrightPassBlurY13_270CS_ctor(BSImagespaceShaderBrightPassBlurY13_270CS* shader)
{
    ConstructShader(shader, "ISBrightPassBlur13_Y_270_CS", "BSImagespaceShaderBrightPassBlur13_Y_270_CS");

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.base.size + 16;
    ShaderNameArray& constants = bindings.pixelConstants;
    const uint32_t capacity = shader->Bindings().pixelConstants.heap.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("ScreenInfos");
    constants.Append("BlurBrightPass");
    constants.Append("BlurScale");
    constants.Append("BlurOffsets");
    constants.Append("BlurOffsets[1]");
    constants.Append("BlurOffsets[2]");
    constants.Append("BlurOffsets[3]");
    constants.Append("BlurOffsets[4]");
    constants.Append("BlurOffsets[5]");
    constants.Append("BlurOffsets[6]");
    constants.Append("BlurOffsets[7]");
    constants.Append("BlurOffsets[8]");
    constants.Append("BlurOffsets[9]");
    constants.Append("BlurOffsets[10]");
    constants.Append("BlurOffsets[11]");
    constants.Append("BlurOffsets[12]");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");
    textures.Append("AvgLum");

    shader->Bindings().inputCount = 5;
    shader->Bindings().passFlags = 9;
    BSImagespaceShader_Initialize(shader);
    return shader;
}
}   // namespace ns_BSImagespaceShaderBrightPassBlurY13_270CS_ctor

// @f4 0x1427eb070  bsshader/shaders/bsimagespaceshaderblurcs.h:779
namespace ns_BSImagespaceShaderBrightPassBlurY15_270CS_ctor {
typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> ShaderNameAllocator;

// Grows the array to at least the requested capacity.
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                   uint32_t desired, uint32_t itemSize);

// Appends uninitialized items, growing the array; returns the first new index or 0xFFFFFFFF.
uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                       uint32_t itemSize);

struct ShaderNameArray
{
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    void Reserve(uint32_t desired)
    {
        ShaderNameAllocator allocator(&heap);
        BSTArrayBase_SetAllocSize(&base, &allocator, heap.capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        ShaderNameAllocator allocator(&heap);
        const uint32_t index = BSTArrayBase_AddUninitialized(&base, &allocator, heap.capacity, sizeof(const char*));
        if (index != 0xFFFFFFFF)
        {
            typedef const char* ShaderName;
            new (static_cast<const char**>(heap.data) + index) ShaderName(name);
        }
    }
};

struct ShaderBindings
{
    bool initialized;                 // 0x1c0
    const char* typeName;             // 0x1c8
    const char* entryName;            // 0x1d0
    uint32_t inputCount;              // 0x1d8
    uint8_t passFlags;                // 0x1dc
    ShaderNameArray vertexConstants;  // 0x1e0
    ShaderNameArray pixelConstants;   // 0x1f8
    ShaderNameArray textures;         // 0x210
};

struct PassArray;

struct BSImagespaceShaderBrightPassBlurY15_270CS
{
    void** primaryVtable;   // 0x000
    void* renderState;      // 0x008
    void** shaderVtable;    // 0x010

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings& Bindings()
    {
        return *reinterpret_cast<ShaderBindings*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* BSImagespaceShaderBrightPassBlurY15_270CS_vftable_NiRefObject[];
extern void* BSImagespaceShaderBrightPassBlurY15_270CS_vftable_BSReloadShaderI[];
extern void* BSImagespaceShaderBrightPassBlurY15_270CS_vftable[];

void BSImagespaceComputeShader_ctor(BSImagespaceShaderBrightPassBlurY15_270CS* shader, const char* program);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderBrightPassBlurY15_270CS* shader);

inline void ConstructShader(BSImagespaceShaderBrightPassBlurY15_270CS* shader, const char* name, const char* typeName)
{
    BSImagespaceComputeShader_ctor(shader, name);
    shader->primaryVtable = BSImagespaceShaderBrightPassBlurY15_270CS_vftable_NiRefObject;
    shader->shaderVtable = BSImagespaceShaderBrightPassBlurY15_270CS_vftable_BSReloadShaderI;
    shader->EffectVtable() = BSImagespaceShaderBrightPassBlurY15_270CS_vftable;
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&shader->Passes(), 3);
    shader->Bindings().typeName = typeName;
    shader->Bindings().entryName = "ISBlurCS";
}

BSImagespaceShaderBrightPassBlurY15_270CS* BSImagespaceShaderBrightPassBlurY15_270CS_ctor(BSImagespaceShaderBrightPassBlurY15_270CS* shader)
{
    ConstructShader(shader, "ISBrightPassBlur13_Y_270_CS", "BSImagespaceShaderBrightPassBlur15_Y_270_CS");

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.base.size + 18;
    ShaderNameArray& constants = bindings.pixelConstants;
    const uint32_t capacity = shader->Bindings().pixelConstants.heap.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("ScreenInfos");
    constants.Append("BlurBrightPass");
    constants.Append("BlurScale");
    constants.Append("BlurOffsets");
    constants.Append("BlurOffsets[1]");
    constants.Append("BlurOffsets[2]");
    constants.Append("BlurOffsets[3]");
    constants.Append("BlurOffsets[4]");
    constants.Append("BlurOffsets[5]");
    constants.Append("BlurOffsets[6]");
    constants.Append("BlurOffsets[7]");
    constants.Append("BlurOffsets[8]");
    constants.Append("BlurOffsets[9]");
    constants.Append("BlurOffsets[10]");
    constants.Append("BlurOffsets[11]");
    constants.Append("BlurOffsets[12]");
    constants.Append("BlurOffsets[13]");
    constants.Append("BlurOffsets[14]");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");
    textures.Append("AvgLum");

    shader->Bindings().inputCount = 5;
    shader->Bindings().passFlags = 9;
    BSImagespaceShader_Initialize(shader);
    return shader;
}
}   // namespace ns_BSImagespaceShaderBrightPassBlurY15_270CS_ctor

// @f4 0x1427eb620  bsshader/shaders/bsimagespaceshaderblurcs.h:1037
namespace ns_BSImagespaceShaderBrightPassBlurY3_270CS_ctor {
// Grows the array's block to hold at least desired names.
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray : BSTArrayHeapAllocator
{
    BSTArrayBase items;              // 0x10

    // Makes room for at least desired names.
    void Reserve(uint32_t desired)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        BSTArrayBase_SetAllocSize(items, allocator, capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        const uint32_t slotIndex = items.AddUninitialized(allocator, capacity, sizeof(const char*));
        const char** slot;
        if (slotIndex != static_cast<uint32_t>(-1) && (slot = static_cast<const char**>(data) + slotIndex) != NULL)
            *slot = name;
    }
};

// Name, entry point and the resource arrays a shader pass binds.
struct ShaderBindings
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray vertexConstants; // 0x20
    ShaderNameArray pixelConstants;  // 0x38
    ShaderNameArray textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the bright-pass blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderBrightPassBlur9;

// The ISBrightPassBlur3_Y_270_CS image space shader.  src: RTTI (??_7BSImagespaceShaderBrightPassBlurY3_270CS@@6B@)
struct BSImagespaceShaderBrightPassBlurY3_270CS
{
    void** primaryVtable;            // 0x00
    void* renderState;               // 0x08
    void** shaderVtable;             // 0x10

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings& Bindings()
    {
        return *reinterpret_cast<ShaderBindings*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* BSImagespaceShaderBrightPassBlurY3_270CS_vftable_NiRefObject[];
extern void* BSImagespaceShaderBrightPassBlurY3_270CS_vftable_BSReloadShaderI[];
extern void* BSImagespaceShaderBrightPassBlurY3_270CS_vftable[];

void BSImagespaceComputeShader_ctor(BSImagespaceShaderBrightPassBlur9* shader, const char* program);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderBrightPassBlur9* shader);

// Sets up the ISBrightPassBlur3_Y_270_CS shader: its vtables, its three passes, and the
// constant and texture names it binds.
BSImagespaceShaderBrightPassBlurY3_270CS* BSImagespaceShaderBrightPassBlurY3_270CS_ctor(BSImagespaceShaderBrightPassBlurY3_270CS* shader)
{
    BSImagespaceComputeShader_ctor(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader), "ISBrightPassBlur3_Y_270_CS");
    shader->primaryVtable = BSImagespaceShaderBrightPassBlurY3_270CS_vftable_NiRefObject;
    shader->shaderVtable = BSImagespaceShaderBrightPassBlurY3_270CS_vftable_BSReloadShaderI;
    shader->EffectVtable() = BSImagespaceShaderBrightPassBlurY3_270CS_vftable;
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&shader->Passes(), 3);

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 6;
    ShaderNameArray& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderBrightPassBlur3_Y_270_CS";
    bindings.entryName = "ISBlurCS";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("ScreenInfos");
    constants.Append("BlurBrightPass");
    constants.Append("BlurScale");
    constants.Append("BlurOffsets");
    constants.Append("BlurOffsets[1]");
    constants.Append("BlurOffsets[2]");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");
    textures.Append("AvgLum");

    bindings.inputCount = 5;
    bindings.passFlags = 9;
    BSImagespaceShader_Initialize(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader));
    return shader;
}
}   // namespace ns_BSImagespaceShaderBrightPassBlurY3_270CS_ctor

// @f4 0x1427eb900  bsshader/shaders/bsimagespaceshaderblurcs.h:999
namespace ns_BSImagespaceShaderBrightPassBlurY5_270CS_ctor {
// Grows the array's block to hold at least desired names.
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray : BSTArrayHeapAllocator
{
    BSTArrayBase items;              // 0x10

    // Makes room for at least desired names.
    void Reserve(uint32_t desired)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        BSTArrayBase_SetAllocSize(items, allocator, capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        const uint32_t slotIndex = items.AddUninitialized(allocator, capacity, sizeof(const char*));
        const char** slot;
        if (slotIndex != static_cast<uint32_t>(-1) && (slot = static_cast<const char**>(data) + slotIndex) != NULL)
            *slot = name;
    }
};

// Name, entry point and the resource arrays a shader pass binds.
struct ShaderBindings
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray vertexConstants; // 0x20
    ShaderNameArray pixelConstants;  // 0x38
    ShaderNameArray textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the bright-pass blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderBrightPassBlur9;

// The ISBrightPassBlur5_Y_270_CS image space shader.  src: RTTI (??_7BSImagespaceShaderBrightPassBlurY5_270CS@@6B@)
struct BSImagespaceShaderBrightPassBlurY5_270CS
{
    void** primaryVtable;            // 0x00
    void* renderState;               // 0x08
    void** shaderVtable;             // 0x10

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings& Bindings()
    {
        return *reinterpret_cast<ShaderBindings*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* BSImagespaceShaderBrightPassBlurY5_270CS_vftable_NiRefObject[];
extern void* BSImagespaceShaderBrightPassBlurY5_270CS_vftable_BSReloadShaderI[];
extern void* BSImagespaceShaderBrightPassBlurY5_270CS_vftable[];

void BSImagespaceComputeShader_ctor(BSImagespaceShaderBrightPassBlur9* shader, const char* program);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderBrightPassBlur9* shader);

// Sets up the ISBrightPassBlur5_Y_270_CS shader: its vtables, its three passes, and the
// constant and texture names it binds.
BSImagespaceShaderBrightPassBlurY5_270CS* BSImagespaceShaderBrightPassBlurY5_270CS_ctor(BSImagespaceShaderBrightPassBlurY5_270CS* shader)
{
    BSImagespaceComputeShader_ctor(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader), "ISBrightPassBlur5_Y_270_CS");
    shader->primaryVtable = BSImagespaceShaderBrightPassBlurY5_270CS_vftable_NiRefObject;
    shader->shaderVtable = BSImagespaceShaderBrightPassBlurY5_270CS_vftable_BSReloadShaderI;
    shader->EffectVtable() = BSImagespaceShaderBrightPassBlurY5_270CS_vftable;
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&shader->Passes(), 3);

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 8;
    ShaderNameArray& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderBrightPassBlur5_Y_270CS";
    bindings.entryName = "ISBlurCS";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("ScreenInfos");
    constants.Append("BlurBrightPass");
    constants.Append("BlurScale");
    constants.Append("BlurOffsets");
    constants.Append("BlurOffsets[1]");
    constants.Append("BlurOffsets[2]");
    constants.Append("BlurOffsets[3]");
    constants.Append("BlurOffsets[4]");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");
    textures.Append("AvgLum");

    bindings.inputCount = 5;
    bindings.passFlags = 9;
    BSImagespaceShader_Initialize(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader));
    return shader;
}
}   // namespace ns_BSImagespaceShaderBrightPassBlurY5_270CS_ctor

// @f4 0x1427ebc60  bsshader/shaders/bsimagespaceshaderblurcs.h:959
namespace ns_BSImagespaceShaderBrightPassBlurY7_270CS_ctor {
// Grows the array's block to hold at least desired names.
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray : BSTArrayHeapAllocator
{
    BSTArrayBase items;              // 0x10

    // Makes room for at least desired names.
    void Reserve(uint32_t desired)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        BSTArrayBase_SetAllocSize(items, allocator, capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        const uint32_t slotIndex = items.AddUninitialized(allocator, capacity, sizeof(const char*));
        const char** slot;
        if (slotIndex != static_cast<uint32_t>(-1) && (slot = static_cast<const char**>(data) + slotIndex) != NULL)
            *slot = name;
    }
};

// Name, entry point and the resource arrays a shader pass binds.
struct ShaderBindings
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray vertexConstants; // 0x20
    ShaderNameArray pixelConstants;  // 0x38
    ShaderNameArray textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the bright-pass blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderBrightPassBlur9;

// The ISBrightPassBlur7_Y_270_CS image space shader.  src: RTTI (??_7BSImagespaceShaderBrightPassBlurY7_270CS@@6B@)
struct BSImagespaceShaderBrightPassBlurY7_270CS
{
    void** primaryVtable;            // 0x00
    void* renderState;               // 0x08
    void** shaderVtable;             // 0x10

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings& Bindings()
    {
        return *reinterpret_cast<ShaderBindings*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* BSImagespaceShaderBrightPassBlurY7_270CS_vftable_NiRefObject[];
extern void* BSImagespaceShaderBrightPassBlurY7_270CS_vftable_BSReloadShaderI[];
extern void* BSImagespaceShaderBrightPassBlurY7_270CS_vftable[];

void BSImagespaceComputeShader_ctor(BSImagespaceShaderBrightPassBlur9* shader, const char* program);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderBrightPassBlur9* shader);

// Sets up the ISBrightPassBlur7_Y_270_CS shader: its vtables, its three passes, and the
// constant and texture names it binds.
BSImagespaceShaderBrightPassBlurY7_270CS* BSImagespaceShaderBrightPassBlurY7_270CS_ctor(BSImagespaceShaderBrightPassBlurY7_270CS* shader)
{
    BSImagespaceComputeShader_ctor(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader), "ISBrightPassBlur7_Y_270_CS");
    shader->primaryVtable = BSImagespaceShaderBrightPassBlurY7_270CS_vftable_NiRefObject;
    shader->shaderVtable = BSImagespaceShaderBrightPassBlurY7_270CS_vftable_BSReloadShaderI;
    shader->EffectVtable() = BSImagespaceShaderBrightPassBlurY7_270CS_vftable;
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&shader->Passes(), 3);

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 10;
    ShaderNameArray& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderBrightPassBlur7_Y_270_CS";
    bindings.entryName = "ISBlurCS";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("ScreenInfos");
    constants.Append("BlurBrightPass");
    constants.Append("BlurScale");
    constants.Append("BlurOffsets");
    constants.Append("BlurOffsets[1]");
    constants.Append("BlurOffsets[2]");
    constants.Append("BlurOffsets[3]");
    constants.Append("BlurOffsets[4]");
    constants.Append("BlurOffsets[5]");
    constants.Append("BlurOffsets[6]");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");
    textures.Append("AvgLum");

    bindings.inputCount = 5;
    bindings.passFlags = 9;
    BSImagespaceShader_Initialize(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader));
    return shader;
}
}   // namespace ns_BSImagespaceShaderBrightPassBlurY7_270CS_ctor

// @f4 0x1427ec030  bsshader/shaders/bsimagespaceshaderblurcs.h:917
namespace ns_BSImagespaceShaderBrightPassBlurY9_270CS_ctor {
typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> ShaderNameAllocator;

// Grows the array to at least the requested capacity.
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                   uint32_t desired, uint32_t itemSize);

// Appends uninitialized items, growing the array; returns the first new index or 0xFFFFFFFF.
uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                       uint32_t itemSize);

struct ShaderNameArray
{
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    void Reserve(uint32_t desired)
    {
        ShaderNameAllocator allocator(&heap);
        BSTArrayBase_SetAllocSize(&base, &allocator, heap.capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        ShaderNameAllocator allocator(&heap);
        const uint32_t index = BSTArrayBase_AddUninitialized(&base, &allocator, heap.capacity, sizeof(const char*));
        if (index != 0xFFFFFFFF)
        {
            typedef const char* ShaderName;
            new (static_cast<const char**>(heap.data) + index) ShaderName(name);
        }
    }
};

struct ShaderBindings
{
    bool initialized;                 // 0x1c0
    const char* typeName;             // 0x1c8
    const char* entryName;            // 0x1d0
    uint32_t inputCount;              // 0x1d8
    uint8_t passFlags;                // 0x1dc
    ShaderNameArray vertexConstants;  // 0x1e0
    ShaderNameArray pixelConstants;   // 0x1f8
    ShaderNameArray textures;         // 0x210
};

struct PassArray;

struct BSImagespaceShaderBrightPassBlurY9_270CS
{
    void** primaryVtable;   // 0x000
    void* renderState;      // 0x008
    void** shaderVtable;    // 0x010

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings& Bindings()
    {
        return *reinterpret_cast<ShaderBindings*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* BSImagespaceShaderBrightPassBlurY9_270CS_vftable_NiRefObject[];
extern void* BSImagespaceShaderBrightPassBlurY9_270CS_vftable_BSReloadShaderI[];
extern void* BSImagespaceShaderBrightPassBlurY9_270CS_vftable[];

void BSImagespaceComputeShader_ctor(BSImagespaceShaderBrightPassBlurY9_270CS* shader, const char* program);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderBrightPassBlurY9_270CS* shader);

inline void ConstructShader(BSImagespaceShaderBrightPassBlurY9_270CS* shader, const char* name, const char* typeName)
{
    BSImagespaceComputeShader_ctor(shader, name);
    shader->primaryVtable = BSImagespaceShaderBrightPassBlurY9_270CS_vftable_NiRefObject;
    shader->shaderVtable = BSImagespaceShaderBrightPassBlurY9_270CS_vftable_BSReloadShaderI;
    shader->EffectVtable() = BSImagespaceShaderBrightPassBlurY9_270CS_vftable;
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&shader->Passes(), 3);
    shader->Bindings().typeName = typeName;
    shader->Bindings().entryName = "ISBlurCS";
}

BSImagespaceShaderBrightPassBlurY9_270CS* BSImagespaceShaderBrightPassBlurY9_270CS_ctor(BSImagespaceShaderBrightPassBlurY9_270CS* shader)
{
    ConstructShader(shader, "ISBrightPassBlur9_Y_270_CS", "BSImagespaceShaderBrightPassBlur9_Y_270_CS");

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.base.size + 12;
    ShaderNameArray& constants = bindings.pixelConstants;
    const uint32_t capacity = shader->Bindings().pixelConstants.heap.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("ScreenInfos");
    constants.Append("BlurBrightPass");
    constants.Append("BlurScale");
    constants.Append("BlurOffsets");
    constants.Append("BlurOffsets[1]");
    constants.Append("BlurOffsets[2]");
    constants.Append("BlurOffsets[3]");
    constants.Append("BlurOffsets[4]");
    constants.Append("BlurOffsets[5]");
    constants.Append("BlurOffsets[6]");
    constants.Append("BlurOffsets[7]");
    constants.Append("BlurOffsets[8]");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");
    textures.Append("AvgLum");

    shader->Bindings().inputCount = 5;
    shader->Bindings().passFlags = 9;
    BSImagespaceShader_Initialize(shader);
    return shader;
}
}   // namespace ns_BSImagespaceShaderBrightPassBlurY9_270CS_ctor

// @f4 0x1427ec480  bsshader/shaders/bsimagespaceshaderblurcs.h:746
namespace ns_BSImagespaceShaderBrightPassHDRBlurY15_1024CS_ctor {
// Grows the array's block to hold at least desired names.
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray : BSTArrayHeapAllocator
{
    BSTArrayBase items;              // 0x10

    // Makes room for at least desired names.
    void Reserve(uint32_t desired)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        BSTArrayBase_SetAllocSize(items, allocator, capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        const uint32_t slotIndex = items.AddUninitialized(allocator, capacity, sizeof(const char*));
        const char** slot;
        if (slotIndex != static_cast<uint32_t>(-1) && (slot = static_cast<const char**>(data) + slotIndex) != NULL)
            *slot = name;
    }
};

// Name, entry point and the resource arrays a shader pass binds.
struct ShaderBindings
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray vertexConstants; // 0x20
    ShaderNameArray pixelConstants;  // 0x38
    ShaderNameArray textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the bright-pass blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderBrightPassBlur9;

// The bright-pass vertical fifteen-tap compute blur.  src: RTTI (??_7BSImagespaceShaderBrightPassHDRBlurY15_1024CS@@6B@)
struct BSImagespaceShaderBrightPassHDRBlurY15_1024CS
{
    void** primaryVtable;            // 0x00
    void* renderState;               // 0x08
    void** shaderVtable;             // 0x10

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings& Bindings()
    {
        return *reinterpret_cast<ShaderBindings*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* BSImagespaceShaderBrightPassHDRBlurY15_1024CS_vftable_NiRefObject[];
extern void* BSImagespaceShaderBrightPassHDRBlurY15_1024CS_vftable_BSReloadShaderI[];
extern void* BSImagespaceShaderBrightPassHDRBlurY15_1024CS_vftable[];

void BSImagespaceComputeShader_ctor(BSImagespaceShaderBrightPassBlur9* shader, const char* program);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderBrightPassBlur9* shader);

// Sets up the bright-pass vertical compute blur: its vtables, its passes, and the constant and
// texture names it binds.
BSImagespaceShaderBrightPassHDRBlurY15_1024CS* BSImagespaceShaderBrightPassHDRBlurY15_1024CS_ctor(BSImagespaceShaderBrightPassHDRBlurY15_1024CS* shader)
{
    BSImagespaceComputeShader_ctor(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader), "ISBrightPassBlurY15_1024CS");
    shader->primaryVtable = BSImagespaceShaderBrightPassHDRBlurY15_1024CS_vftable_NiRefObject;
    shader->shaderVtable = BSImagespaceShaderBrightPassHDRBlurY15_1024CS_vftable_BSReloadShaderI;
    shader->EffectVtable() = BSImagespaceShaderBrightPassHDRBlurY15_1024CS_vftable;
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&shader->Passes(), 3);

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 3;
    ShaderNameArray& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderBrightPassBlurY15_1024CS";
    bindings.entryName = "ISBlurCS";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("ScreenInfos");
    constants.Append("BlurBrightPass");
    constants.Append("BlurScale");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");
    textures.Append("AvgLum");

    bindings.inputCount = 5;
    BSImagespaceShader_Initialize(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader));
    return shader;
}
}   // namespace ns_BSImagespaceShaderBrightPassHDRBlurY15_1024CS_ctor

// @f4 0x1427ec6b0  bsshader/shaders/bsimagespaceshaderblurcs.h:680
namespace ns_BSImagespaceShaderBrightPassHDRBlurY15_180CS_ctor {
// Grows the array's block to hold at least desired names.
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray : BSTArrayHeapAllocator
{
    BSTArrayBase items;              // 0x10

    // Makes room for at least desired names.
    void Reserve(uint32_t desired)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        BSTArrayBase_SetAllocSize(items, allocator, capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        const uint32_t slotIndex = items.AddUninitialized(allocator, capacity, sizeof(const char*));
        const char** slot;
        if (slotIndex != static_cast<uint32_t>(-1) && (slot = static_cast<const char**>(data) + slotIndex) != NULL)
            *slot = name;
    }
};

// Name, entry point and the resource arrays a shader pass binds.
struct ShaderBindings
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray vertexConstants; // 0x20
    ShaderNameArray pixelConstants;  // 0x38
    ShaderNameArray textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the bright-pass blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderBrightPassBlur9;

// The bright-pass vertical fifteen-tap compute blur.  src: RTTI (??_7BSImagespaceShaderBrightPassHDRBlurY15_180CS@@6B@)
struct BSImagespaceShaderBrightPassHDRBlurY15_180CS
{
    void** primaryVtable;            // 0x00
    void* renderState;               // 0x08
    void** shaderVtable;             // 0x10

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings& Bindings()
    {
        return *reinterpret_cast<ShaderBindings*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* BSImagespaceShaderBrightPassHDRBlurY15_180CS_vftable_NiRefObject[];
extern void* BSImagespaceShaderBrightPassHDRBlurY15_180CS_vftable_BSReloadShaderI[];
extern void* BSImagespaceShaderBrightPassHDRBlurY15_180CS_vftable[];

void BSImagespaceComputeShader_ctor(BSImagespaceShaderBrightPassBlur9* shader, const char* program);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderBrightPassBlur9* shader);

// Sets up the bright-pass vertical compute blur: its vtables, its passes, and the constant and
// texture names it binds.
BSImagespaceShaderBrightPassHDRBlurY15_180CS* BSImagespaceShaderBrightPassHDRBlurY15_180CS_ctor(BSImagespaceShaderBrightPassHDRBlurY15_180CS* shader)
{
    BSImagespaceComputeShader_ctor(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader), "ISBrightPassBlurY15_180CS");
    shader->primaryVtable = BSImagespaceShaderBrightPassHDRBlurY15_180CS_vftable_NiRefObject;
    shader->shaderVtable = BSImagespaceShaderBrightPassHDRBlurY15_180CS_vftable_BSReloadShaderI;
    shader->EffectVtable() = BSImagespaceShaderBrightPassHDRBlurY15_180CS_vftable;
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&shader->Passes(), 3);

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 3;
    ShaderNameArray& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderBrightPassBlurY15_180CS";
    bindings.entryName = "ISBlurCS";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("ScreenInfos");
    constants.Append("BlurBrightPass");
    constants.Append("BlurScale");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");
    textures.Append("AvgLum");

    bindings.inputCount = 5;
    BSImagespaceShader_Initialize(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader));
    return shader;
}
}   // namespace ns_BSImagespaceShaderBrightPassHDRBlurY15_180CS_ctor

// @f4 0x1427ec8e0  bsshader/shaders/bsimagespaceshaderblurcs.h:713
namespace ns_BSImagespaceShaderBrightPassHDRBlurY15_270CS_ctor {
// Grows the array's block to hold at least desired names.
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray : BSTArrayHeapAllocator
{
    BSTArrayBase items;              // 0x10

    // Makes room for at least desired names.
    void Reserve(uint32_t desired)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        BSTArrayBase_SetAllocSize(items, allocator, capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        const uint32_t slotIndex = items.AddUninitialized(allocator, capacity, sizeof(const char*));
        const char** slot;
        if (slotIndex != static_cast<uint32_t>(-1) && (slot = static_cast<const char**>(data) + slotIndex) != NULL)
            *slot = name;
    }
};

// Name, entry point and the resource arrays a shader pass binds.
struct ShaderBindings
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray vertexConstants; // 0x20
    ShaderNameArray pixelConstants;  // 0x38
    ShaderNameArray textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the bright-pass blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderBrightPassBlur9;

// The bright-pass vertical fifteen-tap compute blur.  src: RTTI (??_7BSImagespaceShaderBrightPassHDRBlurY15_270CS@@6B@)
struct BSImagespaceShaderBrightPassHDRBlurY15_270CS
{
    void** primaryVtable;            // 0x00
    void* renderState;               // 0x08
    void** shaderVtable;             // 0x10

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings& Bindings()
    {
        return *reinterpret_cast<ShaderBindings*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* BSImagespaceShaderBrightPassHDRBlurY15_270CS_vftable_NiRefObject[];
extern void* BSImagespaceShaderBrightPassHDRBlurY15_270CS_vftable_BSReloadShaderI[];
extern void* BSImagespaceShaderBrightPassHDRBlurY15_270CS_vftable[];

void BSImagespaceComputeShader_ctor(BSImagespaceShaderBrightPassBlur9* shader, const char* program);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderBrightPassBlur9* shader);

// Sets up the bright-pass vertical compute blur: its vtables, its passes, and the constant and
// texture names it binds.
BSImagespaceShaderBrightPassHDRBlurY15_270CS* BSImagespaceShaderBrightPassHDRBlurY15_270CS_ctor(BSImagespaceShaderBrightPassHDRBlurY15_270CS* shader)
{
    BSImagespaceComputeShader_ctor(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader), "ISBrightPassBlurY15_270CS");
    shader->primaryVtable = BSImagespaceShaderBrightPassHDRBlurY15_270CS_vftable_NiRefObject;
    shader->shaderVtable = BSImagespaceShaderBrightPassHDRBlurY15_270CS_vftable_BSReloadShaderI;
    shader->EffectVtable() = BSImagespaceShaderBrightPassHDRBlurY15_270CS_vftable;
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&shader->Passes(), 3);

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 3;
    ShaderNameArray& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderBrightPassBlurY15_270CS";
    bindings.entryName = "ISBlurCS";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("ScreenInfos");
    constants.Append("BlurBrightPass");
    constants.Append("BlurScale");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");
    textures.Append("AvgLum");

    bindings.inputCount = 5;
    BSImagespaceShader_Initialize(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader));
    return shader;
}
}   // namespace ns_BSImagespaceShaderBrightPassHDRBlurY15_270CS_ctor

// @f4 0x1427ecb10  bsshader/shaders/BSImagespaceShaderCopy.h:55
namespace ns_BSImagespaceShaderCopy_ctor {

class __declspec(novtable) BSReloadShaderI {
public:
    virtual void Reload();

private:
    unsigned char storage[0x100];
};

class __declspec(novtable) ImageSpaceEffect {
public:
    virtual void ApplyEffect();

private:
    unsigned char storage[0x38];
};

void BSTArrayBase_SetAllocSize(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor&, uint32_t,
                   uint32_t, uint32_t) throw();

struct ShaderParameterNames {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase entries;

    void Add(const char* name) {
        const uint32_t capacity = allocator.capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocate(&allocator);
        const uint32_t index = entries.AddUninitialized(allocate, capacity, sizeof(const char*));
        if (index == uint32_t(-1)) {
            return;
        }
        const char** slot = static_cast<const char**>(allocator.data) + index;
        if (slot) {
            *slot = name;
        }
    }
};

struct ImageSpaceParameters {
    unsigned char storage[0x18];
};

class __declspec(novtable) BSShader : public NiRefObject, public BSReloadShaderI {};

class __declspec(novtable) BSImagespaceShader_ctor_ : public BSShader, public ImageSpaceEffect {
public:
    BSImagespaceShader_ctor_(const char* name) throw();

protected:
    ImageSpaceParameters vertexParameters;
    ImageSpaceParameters pixelParameters;
    unsigned char parameterState[0x40];
    const char* vertexProgram;
    const char* pixelProgram;
    uint32_t shaderVariant;
    unsigned char effectVariant;
    unsigned char shaderMetadata[3];
    ShaderParameterNames vertexConstants;
    ShaderParameterNames pixelConstants;
    ShaderParameterNames pixelSamplers;
    ShaderParameterNames vertexSamplers;
};

class BSImagespaceShaderCopy : public BSImagespaceShader_ctor_ { // src: named vtables
public:
    BSImagespaceShaderCopy() throw();
    virtual void ApplyShader();
    virtual void Reload();
    virtual void ApplyEffect();
};

void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(ImageSpaceParameters*, uint32_t) throw();
void BSImagespaceShader_Initialize(BSImagespaceShader_ctor_*) throw();

// src: PC_PDB_2019 0x1427ecb10
BSImagespaceShaderCopy::BSImagespaceShaderCopy() throw()
    : BSImagespaceShader_ctor_("ISCopy")
{
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&vertexParameters, 2);
    pixelProgram = "ISCopy";
    vertexProgram = "BSImagespaceShaderCopy";
    pixelSamplers.Add("Image");
    shaderVariant = 2;
    BSImagespaceShader_Initialize(this);
}
}   // namespace ns_BSImagespaceShaderCopy_ctor

// @f4 0x1427ecd20  bsshader/shaders/BSImagespaceShaderCopy.h:431
namespace ns_BSImagespaceShaderCopyShadowMapToArray_ctor {
extern char BSImagespaceShaderCopyShadowMapToArray_vftable_NiRefObject;
extern char BSImagespaceShaderCopyShadowMapToArray_vftable_BSReloadShaderI;
extern char BSImagespaceShaderCopyShadowMapToArray_vftable;
extern const char str_ISCopyShadowMapToArray[];
extern const char str_BSImagespaceShaderCopyShadowMapToArray[];
extern const char str_ISCopy[];
extern const char str_Image[];
extern const char str_Depth[];

struct NameList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct BSImagespaceShaderCopyShadowMapToArray {
    void* vtable;
    uint8_t unk_08[8];
    void* vtable_10;
    uint8_t unk_18[0x100];
    void* vtable_118;
    uint8_t unk_120[0x38];
    uint8_t member_158[0x70];
    const char* pTechniqueName;
    const char* pFXFilename;
    uint32_t uiVersion;
    uint8_t unk_1dc[0x34];
    NameList TextureNamesA;
};

void BSImagespaceShader_ctor(BSImagespaceShaderCopyShadowMapToArray* shader, const char* name);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(void* member, int value);
void BSImagespaceShader_Initialize(BSImagespaceShaderCopyShadowMapToArray* shader);

BSImagespaceShaderCopyShadowMapToArray* BSImagespaceShaderCopyShadowMapToArray_ctor(BSImagespaceShaderCopyShadowMapToArray* shader) {
    BSImagespaceShader_ctor(shader, str_ISCopyShadowMapToArray);
    shader->vtable = &BSImagespaceShaderCopyShadowMapToArray_vftable_NiRefObject;
    shader->vtable_10 = &BSImagespaceShaderCopyShadowMapToArray_vftable_BSReloadShaderI;
    shader->vtable_118 = &BSImagespaceShaderCopyShadowMapToArray_vftable;
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(shader->member_158, 2);
    NameList* names = &shader->TextureNamesA;
    shader->pTechniqueName = str_BSImagespaceShaderCopyShadowMapToArray;
    shader->pFXFilename = str_ISCopy;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&names->allocator);
        uint32_t index = names->base.AddUninitialized(functor, names->allocator.capacity, 8);
        if (index != 0xffffffff) {
            const char** slot = &static_cast<const char**>(names->allocator.data)[index];
            if (slot)
                *slot = str_Image;
        }
    }
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&names->allocator);
        uint32_t index = names->base.AddUninitialized(functor, names->allocator.capacity, 8);
        if (index != 0xffffffff) {
            const char** slot = &static_cast<const char**>(names->allocator.data)[index];
            if (slot)
                *slot = str_Depth;
        }
    }
    shader->uiVersion = 2;
    BSImagespaceShader_Initialize(shader);
    return shader;
}
}   // namespace ns_BSImagespaceShaderCopyShadowMapToArray_ctor

// @f4 0x1427ece50  bsshader/shaders/BSImagespaceShaderCopy.h:273
namespace ns_BSImagespaceShaderCopyStencil_ctor {
extern char BSImagespaceShaderCopyStencil_vftable_NiRefObject;
extern char BSImagespaceShaderCopyStencil_vftable_BSReloadShaderI;
extern char BSImagespaceShaderCopyStencil_vftable;
extern const char str_ISCopyStencil[];
extern const char str_BSImagespaceShaderCopyStencil[];
extern const char str_ISCopy[];
extern const char str_Image[];
extern const char str_Stencil[];

struct NameList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct BSImagespaceShaderCopyStencil {
    void* vtable;
    uint8_t unk_08[8];
    void* vtable_10;
    uint8_t unk_18[0x100];
    void* vtable_118;
    uint8_t unk_120[0x38];
    uint8_t member_158[0x70];
    const char* pTechniqueName;
    const char* pFXFilename;
    uint32_t uiVersion;
    uint8_t unk_1dc[0x34];
    NameList TextureNamesA;
};

void BSImagespaceShader_ctor(BSImagespaceShaderCopyStencil* shader, const char* name);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(void* member, int value);
void BSImagespaceShader_Initialize(BSImagespaceShaderCopyStencil* shader);

BSImagespaceShaderCopyStencil* BSImagespaceShaderCopyStencil_ctor(BSImagespaceShaderCopyStencil* shader) {
    BSImagespaceShader_ctor(shader, str_ISCopyStencil);
    shader->vtable = &BSImagespaceShaderCopyStencil_vftable_NiRefObject;
    shader->vtable_10 = &BSImagespaceShaderCopyStencil_vftable_BSReloadShaderI;
    shader->vtable_118 = &BSImagespaceShaderCopyStencil_vftable;
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(shader->member_158, 2);
    NameList* names = &shader->TextureNamesA;
    shader->pTechniqueName = str_BSImagespaceShaderCopyStencil;
    shader->pFXFilename = str_ISCopy;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&names->allocator);
        uint32_t index = names->base.AddUninitialized(functor, names->allocator.capacity, 8);
        if (index != 0xffffffff) {
            const char** slot = &static_cast<const char**>(names->allocator.data)[index];
            if (slot)
                *slot = str_Image;
        }
    }
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&names->allocator);
        uint32_t index = names->base.AddUninitialized(functor, names->allocator.capacity, 8);
        if (index != 0xffffffff) {
            const char** slot = &static_cast<const char**>(names->allocator.data)[index];
            if (slot)
                *slot = str_Stencil;
        }
    }
    shader->uiVersion = 2;
    BSImagespaceShader_Initialize(shader);
    return shader;
}
}   // namespace ns_BSImagespaceShaderCopyStencil_ctor

// @f4 0x1427ed060  bsshader/shaders/BSImagespaceShaderCopy.h:351
namespace ns_BSImagespaceShaderCopyWaterMask_ctor {

extern char BSImagespaceShaderCopyWaterMask_vftable_NiRefObject;
extern char BSImagespaceShaderCopyWaterMask_vftable_BSReloadShaderI;
extern char BSImagespaceShaderCopyWaterMask_vftable;
extern const char str_ISCopyWaterMask[];
extern const char str_BSImagespaceShaderCopyWaterMask[];
extern const char str_ISCopy[];
extern const char str_Image[];
extern const char str_Stencil[];

struct NameList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct BSImagespaceShaderCopyWaterMask {
    void* vtable;
    uint8_t unk_08[8];
    void* vtable_10;
    uint8_t unk_18[0x100];
    void* vtable_118;
    uint8_t unk_120[0x38];
    uint8_t member_158[0x70];
    const char* pTechniqueName;
    const char* pFXFilename;
    uint32_t uiVersion;
    uint8_t unk_1dc[0x34];
    NameList TextureNamesA;
};

void BSImagespaceShader_ctor(BSImagespaceShaderCopyWaterMask* shader, const char* name);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(void* member, int value);
void BSImagespaceShader_Initialize(BSImagespaceShaderCopyWaterMask* shader);

BSImagespaceShaderCopyWaterMask* BSImagespaceShaderCopyWaterMask_ctor(BSImagespaceShaderCopyWaterMask* shader) {
    BSImagespaceShader_ctor(shader, str_ISCopyWaterMask);
    shader->vtable = &BSImagespaceShaderCopyWaterMask_vftable_NiRefObject;
    shader->vtable_10 = &BSImagespaceShaderCopyWaterMask_vftable_BSReloadShaderI;
    shader->vtable_118 = &BSImagespaceShaderCopyWaterMask_vftable;
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(shader->member_158, 2);
    NameList* names = &shader->TextureNamesA;
    shader->pTechniqueName = str_BSImagespaceShaderCopyWaterMask;
    shader->pFXFilename = str_ISCopy;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&names->allocator);
        uint32_t index = names->base.AddUninitialized(functor, names->allocator.capacity, 8);
        if (index != 0xffffffff) {
            const char** slot = &static_cast<const char**>(names->allocator.data)[index];
            if (slot)
                *slot = str_Image;
        }
    }
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&names->allocator);
        uint32_t index = names->base.AddUninitialized(functor, names->allocator.capacity, 8);
        if (index != 0xffffffff) {
            const char** slot = &static_cast<const char**>(names->allocator.data)[index];
            if (slot)
                *slot = str_Stencil;
        }
    }
    shader->uiVersion = 2;
    BSImagespaceShader_Initialize(shader);
    return shader;
}
}   // namespace ns_BSImagespaceShaderCopyWaterMask_ctor

// @f4 0x1427ed430  bsshader/shaders/BSImagespaceShaderDepthOfField.h:73
namespace ns_BSImagespaceShaderDepthOfFieldFogged_ctor {
// Grows the array's block to hold at least desired names.
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray : BSTArrayHeapAllocator
{
    BSTArrayBase items;              // 0x10

    // Makes room for at least desired names.
    void Reserve(uint32_t desired)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        BSTArrayBase_SetAllocSize(items, allocator, capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        const uint32_t slotIndex = items.AddUninitialized(allocator, capacity, sizeof(const char*));
        const char** slot;
        if (slotIndex != static_cast<uint32_t>(-1) && (slot = static_cast<const char**>(data) + slotIndex) != NULL)
            *slot = name;
    }
};

// Name, entry point and the resource arrays a shader pass binds.
struct ShaderBindings
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray vertexConstants; // 0x20
    ShaderNameArray pixelConstants;  // 0x38
    ShaderNameArray textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the bright-pass blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderBrightPassBlur9;

// The ISDepthOfFieldFogged image space shader.  src: RTTI (??_7BSImagespaceShaderDepthOfFieldFogged@@6B@)
struct BSImagespaceShaderDepthOfFieldFogged
{
    void** primaryVtable;            // 0x00
    void* renderState;               // 0x08
    void** shaderVtable;             // 0x10

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings& Bindings()
    {
        return *reinterpret_cast<ShaderBindings*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* BSImagespaceShaderDepthOfFieldFogged_vftable_NiRefObject[];
extern void* BSImagespaceShaderDepthOfFieldFogged_vftable_BSReloadShaderI[];
extern void* BSImagespaceShaderDepthOfFieldFogged_vftable[];

void BSImagespaceShader_ctor(BSImagespaceShaderBrightPassBlur9* shader, const char* program);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderBrightPassBlur9* shader);

// Sets up the ISDepthOfFieldFogged shader: its vtables, its four passes, and the
// constant and texture names it binds.
BSImagespaceShaderDepthOfFieldFogged* BSImagespaceShaderDepthOfFieldFogged_ctor(BSImagespaceShaderDepthOfFieldFogged* shader)
{
    BSImagespaceShader_ctor(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader), "ISDepthOfFieldFogged");
    shader->primaryVtable = BSImagespaceShaderDepthOfFieldFogged_vftable_NiRefObject;
    shader->shaderVtable = BSImagespaceShaderDepthOfFieldFogged_vftable_BSReloadShaderI;
    shader->EffectVtable() = BSImagespaceShaderDepthOfFieldFogged_vftable;
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&shader->Passes(), 4);

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 6;
    ShaderNameArray& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderDepthOfFieldFogged";
    bindings.entryName = "ISDepthOfField";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("params");
    constants.Append("params2");
    constants.Append("params3");
    constants.Append("dynamicResolutionParams");
    constants.Append("params4");
    constants.Append("params5");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");
    textures.Append("Blurred");
    textures.Append("Depth");

    bindings.inputCount = 1;
    BSImagespaceShader_Initialize(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader));
    return shader;
}
}   // namespace ns_BSImagespaceShaderDepthOfFieldFogged_ctor

// @f4 0x1427ed750  bsshader/shaders/BSImagespaceShaderDepthOfField.h:111
namespace ns_BSImagespaceShaderDepthOfFieldSplitScreen_ctor {
// Grows the array's block to hold at least desired names.
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray : BSTArrayHeapAllocator
{
    BSTArrayBase items;              // 0x10

    // Makes room for at least desired names.
    void Reserve(uint32_t desired)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        BSTArrayBase_SetAllocSize(items, allocator, capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        const uint32_t slotIndex = items.AddUninitialized(allocator, capacity, sizeof(const char*));
        const char** slot;
        if (slotIndex != static_cast<uint32_t>(-1) && (slot = static_cast<const char**>(data) + slotIndex) != NULL)
            *slot = name;
    }
};

// Name, entry point and the resource arrays a shader pass binds.
struct ShaderBindings
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray vertexConstants; // 0x20
    ShaderNameArray pixelConstants;  // 0x38
    ShaderNameArray textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the bright-pass blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderBrightPassBlur9;

// The ISDepthOfFieldSplitScreen image space shader.  src: RTTI (??_7BSImagespaceShaderDepthOfFieldSplitScreen@@6B@)
struct BSImagespaceShaderDepthOfFieldSplitScreen
{
    void** primaryVtable;            // 0x00
    void* renderState;               // 0x08
    void** shaderVtable;             // 0x10

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings& Bindings()
    {
        return *reinterpret_cast<ShaderBindings*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* BSImagespaceShaderDepthOfFieldSplitScreen_vftable_NiRefObject[];
extern void* BSImagespaceShaderDepthOfFieldSplitScreen_vftable_BSReloadShaderI[];
extern void* BSImagespaceShaderDepthOfFieldSplitScreen_vftable[];

void BSImagespaceShader_ctor(BSImagespaceShaderBrightPassBlur9* shader, const char* program);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderBrightPassBlur9* shader);

// Sets up the ISDepthOfFieldSplitScreen shader: its vtables, its four passes, and the
// constant and texture names it binds.
BSImagespaceShaderDepthOfFieldSplitScreen* BSImagespaceShaderDepthOfFieldSplitScreen_ctor(BSImagespaceShaderDepthOfFieldSplitScreen* shader)
{
    BSImagespaceShader_ctor(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader), "ISDepthOfFieldSplitScreen");
    shader->primaryVtable = BSImagespaceShaderDepthOfFieldSplitScreen_vftable_NiRefObject;
    shader->shaderVtable = BSImagespaceShaderDepthOfFieldSplitScreen_vftable_BSReloadShaderI;
    shader->EffectVtable() = BSImagespaceShaderDepthOfFieldSplitScreen_vftable;
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&shader->Passes(), 4);

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 6;
    ShaderNameArray& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderDepthOfFieldSplitScreen";
    bindings.entryName = "ISDepthOfField";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("params");
    constants.Append("params2");
    constants.Append("params3");
    constants.Append("dynamicResolutionParams");
    constants.Append("params4");
    constants.Append("params5");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");
    textures.Append("Blurred");
    textures.Append("Depth");

    bindings.inputCount = 1;
    BSImagespaceShader_Initialize(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader));
    return shader;
}
}   // namespace ns_BSImagespaceShaderDepthOfFieldSplitScreen_ctor

// @f4 0x1427eda70  bsshader/shaders/BSImagespaceShaderDepthOfField.h:149
namespace ns_BSImagespaceShaderDistantBlur_ctor {
// Grows the array's block to hold at least desired names.
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray : BSTArrayHeapAllocator
{
    BSTArrayBase items;              // 0x10

    // Makes room for at least desired names.
    void Reserve(uint32_t desired)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        BSTArrayBase_SetAllocSize(items, allocator, capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        const uint32_t slotIndex = items.AddUninitialized(allocator, capacity, sizeof(const char*));
        const char** slot;
        if (slotIndex != static_cast<uint32_t>(-1) && (slot = static_cast<const char**>(data) + slotIndex) != NULL)
            *slot = name;
    }
};

// Name, entry point and the resource arrays a shader pass binds.
struct ShaderBindings
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray vertexConstants; // 0x20
    ShaderNameArray pixelConstants;  // 0x38
    ShaderNameArray textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the bright-pass blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderBrightPassBlur9;

// The ISDistantBlur image space shader.  src: RTTI (??_7BSImagespaceShaderDistantBlur@@6B@)
struct BSImagespaceShaderDistantBlur
{
    void** primaryVtable;            // 0x00
    void* renderState;               // 0x08
    void** shaderVtable;             // 0x10

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings& Bindings()
    {
        return *reinterpret_cast<ShaderBindings*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* BSImagespaceShaderDistantBlur_vftable_NiRefObject[];
extern void* BSImagespaceShaderDistantBlur_vftable_BSReloadShaderI[];
extern void* BSImagespaceShaderDistantBlur_vftable[];

void BSImagespaceShader_ctor(BSImagespaceShaderBrightPassBlur9* shader, const char* program);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderBrightPassBlur9* shader);

// Sets up the ISDistantBlur shader: its vtables, its four passes, and the
// constant and texture names it binds.
BSImagespaceShaderDistantBlur* BSImagespaceShaderDistantBlur_ctor(BSImagespaceShaderDistantBlur* shader)
{
    BSImagespaceShader_ctor(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader), "ISDistantBlur");
    shader->primaryVtable = BSImagespaceShaderDistantBlur_vftable_NiRefObject;
    shader->shaderVtable = BSImagespaceShaderDistantBlur_vftable_BSReloadShaderI;
    shader->EffectVtable() = BSImagespaceShaderDistantBlur_vftable;
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&shader->Passes(), 4);

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 4;
    ShaderNameArray& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderDistantBlur";
    bindings.entryName = "ISDepthOfField";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("params");
    constants.Append("params2");
    constants.Append("params3");
    constants.Append("dynamicResolutionParams");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");
    textures.Append("Blurred");
    textures.Append("Depth");

    bindings.inputCount = 2;
    BSImagespaceShader_Initialize(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader));
    return shader;
}
}   // namespace ns_BSImagespaceShaderDistantBlur_ctor

// @f4 0x1427edd10  bsshader/shaders/BSImagespaceShaderDepthOfField.h:185
namespace ns_BSImagespaceShaderDistantBlurFogged_ctor {
// Grows the array's block to hold at least desired names.
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray : BSTArrayHeapAllocator
{
    BSTArrayBase items;              // 0x10

    // Makes room for at least desired names.
    void Reserve(uint32_t desired)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        BSTArrayBase_SetAllocSize(items, allocator, capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        const uint32_t slotIndex = items.AddUninitialized(allocator, capacity, sizeof(const char*));
        const char** slot;
        if (slotIndex != static_cast<uint32_t>(-1) && (slot = static_cast<const char**>(data) + slotIndex) != NULL)
            *slot = name;
    }
};

// Name, entry point and the resource arrays a shader pass binds.
struct ShaderBindings
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray vertexConstants; // 0x20
    ShaderNameArray pixelConstants;  // 0x38
    ShaderNameArray textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the bright-pass blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderBrightPassBlur9;

// The ISDistantBlurFogged image space shader.  src: RTTI (??_7BSImagespaceShaderDistantBlurFogged@@6B@)
struct BSImagespaceShaderDistantBlurFogged
{
    void** primaryVtable;            // 0x00
    void* renderState;               // 0x08
    void** shaderVtable;             // 0x10

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings& Bindings()
    {
        return *reinterpret_cast<ShaderBindings*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* BSImagespaceShaderDistantBlurFogged_vftable_NiRefObject[];
extern void* BSImagespaceShaderDistantBlurFogged_vftable_BSReloadShaderI[];
extern void* BSImagespaceShaderDistantBlurFogged_vftable[];

void BSImagespaceShader_ctor(BSImagespaceShaderBrightPassBlur9* shader, const char* program);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderBrightPassBlur9* shader);

// Sets up the ISDistantBlurFogged shader: its vtables, its four passes, and the
// constant and texture names it binds.
BSImagespaceShaderDistantBlurFogged* BSImagespaceShaderDistantBlurFogged_ctor(BSImagespaceShaderDistantBlurFogged* shader)
{
    BSImagespaceShader_ctor(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader), "ISDistantBlurFogged");
    shader->primaryVtable = BSImagespaceShaderDistantBlurFogged_vftable_NiRefObject;
    shader->shaderVtable = BSImagespaceShaderDistantBlurFogged_vftable_BSReloadShaderI;
    shader->EffectVtable() = BSImagespaceShaderDistantBlurFogged_vftable;
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&shader->Passes(), 4);

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 6;
    ShaderNameArray& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderDistantBlurFogged";
    bindings.entryName = "ISDepthOfField";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("params");
    constants.Append("params2");
    constants.Append("params3");
    constants.Append("dynamicResolutionParams");
    constants.Append("params4");
    constants.Append("params5");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");
    textures.Append("Blurred");
    textures.Append("Depth");

    bindings.inputCount = 2;
    BSImagespaceShader_Initialize(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader));
    return shader;
}
}   // namespace ns_BSImagespaceShaderDistantBlurFogged_ctor

// @f4 0x1427ee210  bsshader/shaders/BSImagespaceShaderCopy.h:210
namespace ns_BSImagespaceShaderDownsampleDepth_ctor {

class __declspec(novtable) BSReloadShaderI {
public:
    virtual void Reload();

private:
    unsigned char storage[0x100];
};

class __declspec(novtable) ImageSpaceEffect {
public:
    virtual void ApplyEffect();

private:
    unsigned char storage[0x38];
};

void BSTArrayBase_SetAllocSize(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor&, uint32_t,
                   uint32_t, uint32_t) throw();

struct ShaderParameterNames {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase entries;

    void Add(const char* name) {
        const uint32_t capacity = allocator.capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocate(&allocator);
        const uint32_t index = entries.AddUninitialized(allocate, capacity, sizeof(const char*));
        if (index == uint32_t(-1)) {
            return;
        }
        const char** slot = static_cast<const char**>(allocator.data) + index;
        if (slot) {
            *slot = name;
        }
    }
};

struct ImageSpaceParameters {
    unsigned char storage[0x18];
};

class __declspec(novtable) BSShader : public NiRefObject, public BSReloadShaderI {};

class __declspec(novtable) BSImagespaceShader_ctor_ : public BSShader, public ImageSpaceEffect {
public:
    BSImagespaceShader_ctor_(const char* name) throw();

protected:
    ImageSpaceParameters vertexParameters;
    ImageSpaceParameters pixelParameters;
    unsigned char parameterState[0x40];
    const char* vertexProgram;
    const char* pixelProgram;
    uint32_t shaderVariant;
    unsigned char effectVariant;
    unsigned char shaderMetadata[3];
    ShaderParameterNames vertexConstants;
    ShaderParameterNames pixelConstants;
    ShaderParameterNames pixelSamplers;
    ShaderParameterNames vertexSamplers;
};

class BSImagespaceShaderDownsampleDepth : public BSImagespaceShader_ctor_ { // src: named vtables
public:
    BSImagespaceShaderDownsampleDepth() throw();
    virtual void ApplyShader();
    virtual void Reload();
    virtual void ApplyEffect();
};

void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(ImageSpaceParameters*, uint32_t) throw();
void BSImagespaceShader_Initialize(BSImagespaceShader_ctor_*) throw();

// src: PC_PDB_2019 0x1427ee210
BSImagespaceShaderDownsampleDepth::BSImagespaceShaderDownsampleDepth() throw()
    : BSImagespaceShader_ctor_("ISCopyDownsampleDepth")
{
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&vertexParameters, 1);
    vertexProgram = "BSImagespaceShaderDownsampleDepth";
    pixelProgram = "ISCopy";
    pixelSamplers.Add("Depth");
    shaderVariant = 2;
    BSImagespaceShader_Initialize(this);
}
}   // namespace ns_BSImagespaceShaderDownsampleDepth_ctor

// @f4 0x1427ee2f0  bsshader/shaders/BSImagespaceShaderFXAA.h:34
namespace ns_BSImagespaceShaderFXAA_ctor {
extern void* BSImagespaceShaderFXAA_vftable_NiRefObject;
extern void* BSImagespaceShaderFXAA_vftable_BSReloadShaderI;
extern void* BSImagespaceShaderFXAA_vftable;
extern void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
extern const char str_ISFXAA;
extern const char str_BSImagespaceShaderFXAA;
extern const char str_Offsets0;
extern const char str_Offsets1;
extern const char str_Offsets2;
extern const char str_Offsets3;

struct PointerArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    uint8_t unk14[4];
};

struct BSImagespaceShaderFXAA
{
    void* unk00;
    uint8_t unk08[8];
    void* unk10;
    uint8_t unk18[0x100];
    void* unk118;
    uint8_t bIsActive;
    uint8_t unk121[0x37];
    uint8_t textureStorage[0x70];
    const char* pTechniqueName;
    const char* pFXFilename;
    uint8_t unk1d8[0x20];
    PointerArray PixelConstantNamesA;
    PointerArray TextureNamesA;
    uint8_t unk228[0x18];
    uint8_t paramStorage[1];
};

struct AllocatorFunctor
{
    void* unk00;
    BSTArrayHeapAllocator* allocator;
};

void BSImagespaceShader_ctor(void* shader, const char* name);
void ImageSpaceShaderParam_ctor(void* param);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(void* textures, uint32_t count);
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t currentCapacity, uint32_t desiredCapacity, uint32_t itemSize);
void ImageSpaceShaderParam_ResizeConstantGroup(void* param, int group, int count);
void BSImagespaceShader_Initialize(void* shader);

static inline void ReserveStringArray(PointerArray* array,
                                                uint32_t capacityForCompare,
                                                uint32_t countBefore)
{
    uint32_t needed = countBefore + 1;
    uint32_t desired = needed;
    if (capacityForCompare > desired)
        desired = capacityForCompare;

    AllocatorFunctor functor;
    functor.unk00 = &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.allocator = &array->allocator;

    uint32_t capacityForCall = array->allocator.capacity;
    BSTArrayBase_SetAllocSize(&array->base, reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor),
                  capacityForCall, desired, sizeof(void*));
}

static inline void AddStringSlot(PointerArray* array, const char* value)
{
    uint32_t capacity = array->allocator.capacity;
    BSTArrayBase* base = &array->base;
    uint32_t itemSize = sizeof(void*);

    AllocatorFunctor functor;
    functor.unk00 = &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.allocator = &array->allocator;

    uint32_t index = base->AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, itemSize);
    if (index == 0xffffffffu)
        return;

    const char** slots = reinterpret_cast<const char**>(array->allocator.data);
    const char** slot = slots + index;
    if (!slot)
        return;
    *slot = value;
}

BSImagespaceShaderFXAA* BSImagespaceShaderFXAA_ctor(BSImagespaceShaderFXAA* shader)
{
    const char* shaderName = &str_ISFXAA;

    BSImagespaceShader_ctor(shader, shaderName);

    shader->unk00 = &BSImagespaceShaderFXAA_vftable_NiRefObject;
    shader->unk10 = &BSImagespaceShaderFXAA_vftable_BSReloadShaderI;
    shader->unk118 = &BSImagespaceShaderFXAA_vftable;

    ImageSpaceShaderParam_ctor(&shader->paramStorage[0]);
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(shader->textureStorage, 4);

    uint32_t countBefore = shader->PixelConstantNamesA.base.size;
    shader->pTechniqueName = &str_BSImagespaceShaderFXAA;
    uint32_t capacityForCompare = shader->PixelConstantNamesA.allocator.capacity;
    shader->pFXFilename = shaderName;

    PointerArray* array = &shader->PixelConstantNamesA;
    ReserveStringArray(array, capacityForCompare, countBefore);

    AddStringSlot(array, &str_Offsets0);
    AddStringSlot(array, &str_Offsets1);
    AddStringSlot(array, &str_Offsets2);
    AddStringSlot(array, &str_Offsets3);

    int group = 0;
    ImageSpaceShaderParam_ResizeConstantGroup(&shader->paramStorage[0], group, group + 4);

    PointerArray* sourceArray = &shader->TextureNamesA;
    AddStringSlot(sourceArray, "Src0");
    AddStringSlot(sourceArray, "Src1");
    AddStringSlot(sourceArray, "Src2");

    shader->bIsActive = 1;
    BSImagespaceShader_Initialize(shader);
    return shader;
}
}   // namespace ns_BSImagespaceShaderFXAA_ctor

// @f4 0x1427eee10  bsshader/shaders/bsimagespaceshaderblurcs.h:96
namespace ns_BSImagespaceShaderHDRBlurX15_1024CS_ctor {
// Grows the array's block to hold at least desired names.
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray : BSTArrayHeapAllocator
{
    BSTArrayBase items;              // 0x10

    // Makes room for at least desired names.
    void Reserve(uint32_t desired)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        BSTArrayBase_SetAllocSize(items, allocator, capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        const uint32_t slotIndex = items.AddUninitialized(allocator, capacity, sizeof(const char*));
        const char** slot;
        if (slotIndex != static_cast<uint32_t>(-1) && (slot = static_cast<const char**>(data) + slotIndex) != NULL)
            *slot = name;
    }
};

// Name, entry point and the resource arrays a shader pass binds.
struct ShaderBindings
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray vertexConstants; // 0x20
    ShaderNameArray pixelConstants;  // 0x38
    ShaderNameArray textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the bright-pass blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderBrightPassBlur9;

// The ISBlur15_1024CS image space shader.  src: RTTI (??_7BSImagespaceShaderHDRBlurX15_1024CS@@6B@)
struct BSImagespaceShaderHDRBlurX15_1024CS
{
    void** primaryVtable;            // 0x00
    void* renderState;               // 0x08
    void** shaderVtable;             // 0x10

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings& Bindings()
    {
        return *reinterpret_cast<ShaderBindings*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* BSImagespaceShaderHDRBlurX15_1024CS_vftable_NiRefObject[];
extern void* BSImagespaceShaderHDRBlurX15_1024CS_vftable_BSReloadShaderI[];
extern void* BSImagespaceShaderHDRBlurX15_1024CS_vftable[];

void BSImagespaceComputeShader_ctor(BSImagespaceShaderBrightPassBlur9* shader, const char* program);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderBrightPassBlur9* shader);

// Sets up the ISBlur15_1024CS shader: its vtables, its two passes, and the
// constant and texture names it binds.
BSImagespaceShaderHDRBlurX15_1024CS* BSImagespaceShaderHDRBlurX15_1024CS_ctor(BSImagespaceShaderHDRBlurX15_1024CS* shader)
{
    BSImagespaceComputeShader_ctor(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader), "ISBlur15_1024CS");
    shader->primaryVtable = BSImagespaceShaderHDRBlurX15_1024CS_vftable_NiRefObject;
    shader->shaderVtable = BSImagespaceShaderHDRBlurX15_1024CS_vftable_BSReloadShaderI;
    shader->EffectVtable() = BSImagespaceShaderHDRBlurX15_1024CS_vftable;
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&shader->Passes(), 2);

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 2;
    ShaderNameArray& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderBlur15_1024CS";
    bindings.entryName = "ISBlurCS";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("ScreenInfos");
    constants.Append("BlurScale");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");

    bindings.inputCount = 5;
    bindings.passFlags = 9;
    BSImagespaceShader_Initialize(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader));
    return shader;
}
}   // namespace ns_BSImagespaceShaderHDRBlurX15_1024CS_ctor

// @f4 0x1427eefd0  bsshader/shaders/bsimagespaceshaderblurcs.h:34
namespace ns_BSImagespaceShaderHDRBlurX15_320CS_ctor {
// Grows the array's block to hold at least desired names.
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray : BSTArrayHeapAllocator
{
    BSTArrayBase items;              // 0x10

    // Makes room for at least desired names.
    void Reserve(uint32_t desired)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        BSTArrayBase_SetAllocSize(items, allocator, capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        const uint32_t slotIndex = items.AddUninitialized(allocator, capacity, sizeof(const char*));
        const char** slot;
        if (slotIndex != static_cast<uint32_t>(-1) && (slot = static_cast<const char**>(data) + slotIndex) != NULL)
            *slot = name;
    }
};

// Name, entry point and the resource arrays a shader pass binds.
struct ShaderBindings
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray vertexConstants; // 0x20
    ShaderNameArray pixelConstants;  // 0x38
    ShaderNameArray textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the bright-pass blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderBrightPassBlur9;

// The ISBlur15_320CS image space shader.  src: RTTI (??_7BSImagespaceShaderHDRBlurX15_320CS@@6B@)
struct BSImagespaceShaderHDRBlurX15_320CS
{
    void** primaryVtable;            // 0x00
    void* renderState;               // 0x08
    void** shaderVtable;             // 0x10

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings& Bindings()
    {
        return *reinterpret_cast<ShaderBindings*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* BSImagespaceShaderHDRBlurX15_320CS_vftable_NiRefObject[];
extern void* BSImagespaceShaderHDRBlurX15_320CS_vftable_BSReloadShaderI[];
extern void* BSImagespaceShaderHDRBlurX15_320CS_vftable[];

void BSImagespaceComputeShader_ctor(BSImagespaceShaderBrightPassBlur9* shader, const char* program);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderBrightPassBlur9* shader);

// Sets up the ISBlur15_320CS shader: its vtables, its two passes, and the
// constant and texture names it binds.
BSImagespaceShaderHDRBlurX15_320CS* BSImagespaceShaderHDRBlurX15_320CS_ctor(BSImagespaceShaderHDRBlurX15_320CS* shader)
{
    BSImagespaceComputeShader_ctor(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader), "ISBlur15_320CS");
    shader->primaryVtable = BSImagespaceShaderHDRBlurX15_320CS_vftable_NiRefObject;
    shader->shaderVtable = BSImagespaceShaderHDRBlurX15_320CS_vftable_BSReloadShaderI;
    shader->EffectVtable() = BSImagespaceShaderHDRBlurX15_320CS_vftable;
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&shader->Passes(), 2);

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 2;
    ShaderNameArray& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderBlur15_320CS";
    bindings.entryName = "ISBlurCS";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("ScreenInfos");
    constants.Append("BlurScale");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");

    bindings.inputCount = 5;
    bindings.passFlags = 9;
    BSImagespaceShader_Initialize(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader));
    return shader;
}
}   // namespace ns_BSImagespaceShaderHDRBlurX15_320CS_ctor

// @f4 0x1427ef190  bsshader/shaders/bsimagespaceshaderblurcs.h:65
namespace ns_BSImagespaceShaderHDRBlurX15_480CS_ctor {
// Grows the array's block to hold at least desired names.
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray : BSTArrayHeapAllocator
{
    BSTArrayBase items;              // 0x10

    // Makes room for at least desired names.
    void Reserve(uint32_t desired)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        BSTArrayBase_SetAllocSize(items, allocator, capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        const uint32_t slotIndex = items.AddUninitialized(allocator, capacity, sizeof(const char*));
        const char** slot;
        if (slotIndex != static_cast<uint32_t>(-1) && (slot = static_cast<const char**>(data) + slotIndex) != NULL)
            *slot = name;
    }
};

// Name, entry point and the resource arrays a shader pass binds.
struct ShaderBindings
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray vertexConstants; // 0x20
    ShaderNameArray pixelConstants;  // 0x38
    ShaderNameArray textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the bright-pass blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderBrightPassBlur9;

// The ISBlur15_480CS image space shader.  src: RTTI (??_7BSImagespaceShaderHDRBlurX15_480CS@@6B@)
struct BSImagespaceShaderHDRBlurX15_480CS
{
    void** primaryVtable;            // 0x00
    void* renderState;               // 0x08
    void** shaderVtable;             // 0x10

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings& Bindings()
    {
        return *reinterpret_cast<ShaderBindings*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* BSImagespaceShaderHDRBlurX15_480CS_vftable_NiRefObject[];
extern void* BSImagespaceShaderHDRBlurX15_480CS_vftable_BSReloadShaderI[];
extern void* BSImagespaceShaderHDRBlurX15_480CS_vftable[];

void BSImagespaceComputeShader_ctor(BSImagespaceShaderBrightPassBlur9* shader, const char* program);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderBrightPassBlur9* shader);

// Sets up the ISBlur15_480CS shader: its vtables, its two passes, and the
// constant and texture names it binds.
BSImagespaceShaderHDRBlurX15_480CS* BSImagespaceShaderHDRBlurX15_480CS_ctor(BSImagespaceShaderHDRBlurX15_480CS* shader)
{
    BSImagespaceComputeShader_ctor(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader), "ISBlur15_480CS");
    shader->primaryVtable = BSImagespaceShaderHDRBlurX15_480CS_vftable_NiRefObject;
    shader->shaderVtable = BSImagespaceShaderHDRBlurX15_480CS_vftable_BSReloadShaderI;
    shader->EffectVtable() = BSImagespaceShaderHDRBlurX15_480CS_vftable;
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&shader->Passes(), 2);

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 2;
    ShaderNameArray& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderBlur15_480CS";
    bindings.entryName = "ISBlurCS";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("ScreenInfos");
    constants.Append("BlurScale");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");

    bindings.inputCount = 5;
    bindings.passFlags = 9;
    BSImagespaceShader_Initialize(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader));
    return shader;
}
}   // namespace ns_BSImagespaceShaderHDRBlurX15_480CS_ctor

// @f4 0x1427ef350  bsshader/shaders/bsimagespaceshaderhdr.h:163
namespace ns_BSImagespaceShaderHDRDownSample16_ctor {
typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> ShaderNameAllocator;

// Grows the array to at least the requested capacity.
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                   uint32_t desired, uint32_t itemSize);

// Appends uninitialized items, growing the array; returns the first new index or 0xFFFFFFFF.
uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                       uint32_t itemSize);

struct ShaderNameArray
{
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    void Reserve(uint32_t desired)
    {
        ShaderNameAllocator allocator(&heap);
        BSTArrayBase_SetAllocSize(&base, &allocator, heap.capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        ShaderNameAllocator allocator(&heap);
        const uint32_t index = BSTArrayBase_AddUninitialized(&base, &allocator, heap.capacity, sizeof(const char*));
        if (index != 0xFFFFFFFF)
        {
            typedef const char* ShaderName;
            new (static_cast<const char**>(heap.data) + index) ShaderName(name);
        }
    }
};

struct ShaderBindings
{
    bool initialized;                 // 0x1c0
    const char* typeName;             // 0x1c8
    const char* entryName;            // 0x1d0
    uint32_t inputCount;              // 0x1d8
    uint8_t passFlags;                // 0x1dc
    ShaderNameArray vertexConstants;  // 0x1e0
    ShaderNameArray pixelConstants;   // 0x1f8
    ShaderNameArray textures;         // 0x210
};

struct PassArray;

struct BSImagespaceShaderHDRDownSample16
{
    void** primaryVtable;   // 0x000
    void* renderState;      // 0x008
    void** shaderVtable;    // 0x010

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings& Bindings()
    {
        return *reinterpret_cast<ShaderBindings*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* BSImagespaceShaderHDRDownSample16_vftable_NiRefObject[];
extern void* BSImagespaceShaderHDRDownSample16_vftable_BSReloadShaderI[];
extern void* BSImagespaceShaderHDRDownSample16_vftable[];

void BSImagespaceShader_ctor(BSImagespaceShaderHDRDownSample16* shader, const char* program);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderHDRDownSample16* shader);

inline void ConstructShader(BSImagespaceShaderHDRDownSample16* shader, const char* name, const char* typeName)
{
    BSImagespaceShader_ctor(shader, name);
    shader->primaryVtable = BSImagespaceShaderHDRDownSample16_vftable_NiRefObject;
    shader->shaderVtable = BSImagespaceShaderHDRDownSample16_vftable_BSReloadShaderI;
    shader->EffectVtable() = BSImagespaceShaderHDRDownSample16_vftable;
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&shader->Passes(), 2);
    shader->Bindings().typeName = typeName;
    shader->Bindings().entryName = "ISHDR";
}

BSImagespaceShaderHDRDownSample16* BSImagespaceShaderHDRDownSample16_ctor(BSImagespaceShaderHDRDownSample16* shader)
{
    ConstructShader(shader, "ISHDRDownSample16", "BSImagespaceShaderHDRDownSample16");

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.base.size + 18;
    ShaderNameArray& constants = bindings.pixelConstants;
    const uint32_t capacity = shader->Bindings().pixelConstants.heap.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("DynamicResolutionParam");
    constants.Append("BlurScale");
    constants.Append("BlurOffsets");
    constants.Append("BlurOffsets[1]");
    constants.Append("BlurOffsets[2]");
    constants.Append("BlurOffsets[3]");
    constants.Append("BlurOffsets[4]");
    constants.Append("BlurOffsets[5]");
    constants.Append("BlurOffsets[6]");
    constants.Append("BlurOffsets[7]");
    constants.Append("BlurOffsets[8]");
    constants.Append("BlurOffsets[9]");
    constants.Append("BlurOffsets[10]");
    constants.Append("BlurOffsets[11]");
    constants.Append("BlurOffsets[12]");
    constants.Append("BlurOffsets[13]");
    constants.Append("BlurOffsets[14]");
    constants.Append("BlurOffsets[15]");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");

    shader->Bindings().inputCount = 2;
    BSImagespaceShader_Initialize(shader);
    return shader;
}
}   // namespace ns_BSImagespaceShaderHDRDownSample16_ctor

// @f4 0x1427ef8c0  bsshader/shaders/bsimagespaceshaderhdr.h:358
namespace ns_BSImagespaceShaderHDRDownSample16LightAdapt_ctor {
typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> ShaderNameAllocator;

// Grows the array to at least the requested capacity.
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                   uint32_t desired, uint32_t itemSize);

// Appends uninitialized items, growing the array; returns the first new index or 0xFFFFFFFF.
uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                       uint32_t itemSize);

struct ShaderNameArray
{
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    void Reserve(uint32_t desired)
    {
        ShaderNameAllocator allocator(&heap);
        BSTArrayBase_SetAllocSize(&base, &allocator, heap.capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        ShaderNameAllocator allocator(&heap);
        const uint32_t index = BSTArrayBase_AddUninitialized(&base, &allocator, heap.capacity, sizeof(const char*));
        if (index != 0xFFFFFFFF)
        {
            typedef const char* ShaderName;
            new (static_cast<const char**>(heap.data) + index) ShaderName(name);
        }
    }
};

struct ShaderBindings
{
    bool initialized;                 // 0x1c0
    const char* typeName;             // 0x1c8
    const char* entryName;            // 0x1d0
    uint32_t inputCount;              // 0x1d8
    uint8_t passFlags;                // 0x1dc
    ShaderNameArray vertexConstants;  // 0x1e0
    ShaderNameArray pixelConstants;   // 0x1f8
    ShaderNameArray textures;         // 0x210
};

struct PassArray;

struct BSImagespaceShaderHDRDownSample16LightAdapt
{
    void** primaryVtable;   // 0x000
    void* renderState;      // 0x008
    void** shaderVtable;    // 0x010

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings& Bindings()
    {
        return *reinterpret_cast<ShaderBindings*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* BSImagespaceShaderHDRDownSample16LightAdapt_vftable_NiRefObject[];
extern void* BSImagespaceShaderHDRDownSample16LightAdapt_vftable_BSReloadShaderI[];
extern void* BSImagespaceShaderHDRDownSample16LightAdapt_vftable[];

void BSImagespaceShader_ctor(BSImagespaceShaderHDRDownSample16LightAdapt* shader, const char* program);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderHDRDownSample16LightAdapt* shader);

inline void ConstructShader(BSImagespaceShaderHDRDownSample16LightAdapt* shader, const char* name, const char* typeName)
{
    BSImagespaceShader_ctor(shader, name);
    shader->primaryVtable = BSImagespaceShaderHDRDownSample16LightAdapt_vftable_NiRefObject;
    shader->shaderVtable = BSImagespaceShaderHDRDownSample16LightAdapt_vftable_BSReloadShaderI;
    shader->EffectVtable() = BSImagespaceShaderHDRDownSample16LightAdapt_vftable;
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&shader->Passes(), 3);
    shader->Bindings().typeName = typeName;
    shader->Bindings().entryName = "ISHDR";
}

BSImagespaceShaderHDRDownSample16LightAdapt* BSImagespaceShaderHDRDownSample16LightAdapt_ctor(BSImagespaceShaderHDRDownSample16LightAdapt* shader)
{
    ConstructShader(shader, "ISHDRDownSample16LightAdapt", "BSImagespaceShaderHDRDownSample16LightAdapt");

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.base.size + 19;
    ShaderNameArray& constants = bindings.pixelConstants;
    const uint32_t capacity = shader->Bindings().pixelConstants.heap.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("TimingData");
    constants.Append("Param");
    constants.Append("BlurScale");
    constants.Append("BlurOffsets");
    constants.Append("BlurOffsets[1]");
    constants.Append("BlurOffsets[2]");
    constants.Append("BlurOffsets[3]");
    constants.Append("BlurOffsets[4]");
    constants.Append("BlurOffsets[5]");
    constants.Append("BlurOffsets[6]");
    constants.Append("BlurOffsets[7]");
    constants.Append("BlurOffsets[8]");
    constants.Append("BlurOffsets[9]");
    constants.Append("BlurOffsets[10]");
    constants.Append("BlurOffsets[11]");
    constants.Append("BlurOffsets[12]");
    constants.Append("BlurOffsets[13]");
    constants.Append("BlurOffsets[14]");
    constants.Append("BlurOffsets[15]");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");
    textures.Append("Adapt");

    shader->Bindings().inputCount = 3;
    BSImagespaceShader_Initialize(shader);
    return shader;
}
}   // namespace ns_BSImagespaceShaderHDRDownSample16LightAdapt_ctor

// @f4 0x1427efeb0  bsshader/shaders/bsimagespaceshaderhdr.h:74
namespace ns_BSImagespaceShaderHDRDownSample16Lum_ctor {
typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> ShaderNameAllocator;

// Grows the array to at least the requested capacity.
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                   uint32_t desired, uint32_t itemSize);

// Appends uninitialized items, growing the array; returns the first new index or 0xFFFFFFFF.
uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                       uint32_t itemSize);

struct ShaderNameArray
{
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    void Reserve(uint32_t desired)
    {
        ShaderNameAllocator allocator(&heap);
        BSTArrayBase_SetAllocSize(&base, &allocator, heap.capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        ShaderNameAllocator allocator(&heap);
        const uint32_t index = BSTArrayBase_AddUninitialized(&base, &allocator, heap.capacity, sizeof(const char*));
        if (index != 0xFFFFFFFF)
        {
            typedef const char* ShaderName;
            new (static_cast<const char**>(heap.data) + index) ShaderName(name);
        }
    }
};

struct ShaderBindings
{
    bool initialized;                 // 0x1c0
    const char* typeName;             // 0x1c8
    const char* entryName;            // 0x1d0
    uint32_t inputCount;              // 0x1d8
    uint8_t passFlags;                // 0x1dc
    ShaderNameArray vertexConstants;  // 0x1e0
    ShaderNameArray pixelConstants;   // 0x1f8
    ShaderNameArray textures;         // 0x210
};

struct PassArray;

struct BSImagespaceShaderHDRDownSample16Lum
{
    void** primaryVtable;   // 0x000
    void* renderState;      // 0x008
    void** shaderVtable;    // 0x010

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings& Bindings()
    {
        return *reinterpret_cast<ShaderBindings*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* BSImagespaceShaderHDRDownSample16Lum_vftable_NiRefObject[];
extern void* BSImagespaceShaderHDRDownSample16Lum_vftable_BSReloadShaderI[];
extern void* BSImagespaceShaderHDRDownSample16Lum_vftable[];

void BSImagespaceShader_ctor(BSImagespaceShaderHDRDownSample16Lum* shader, const char* program);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderHDRDownSample16Lum* shader);

inline void ConstructShader(BSImagespaceShaderHDRDownSample16Lum* shader, const char* name, const char* typeName)
{
    BSImagespaceShader_ctor(shader, name);
    shader->primaryVtable = BSImagespaceShaderHDRDownSample16Lum_vftable_NiRefObject;
    shader->shaderVtable = BSImagespaceShaderHDRDownSample16Lum_vftable_BSReloadShaderI;
    shader->EffectVtable() = BSImagespaceShaderHDRDownSample16Lum_vftable;
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&shader->Passes(), 2);
    shader->Bindings().typeName = typeName;
    shader->Bindings().entryName = "ISHDR";
}

BSImagespaceShaderHDRDownSample16Lum* BSImagespaceShaderHDRDownSample16Lum_ctor(BSImagespaceShaderHDRDownSample16Lum* shader)
{
    ConstructShader(shader, "ISHDRDownSample16Lum", "BSImagespaceShaderHDRDownSample16Lum");

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.base.size + 18;
    ShaderNameArray& constants = bindings.pixelConstants;
    const uint32_t capacity = shader->Bindings().pixelConstants.heap.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("DynamicResolutionParam");
    constants.Append("BlurScale");
    constants.Append("BlurOffsets");
    constants.Append("BlurOffsets[1]");
    constants.Append("BlurOffsets[2]");
    constants.Append("BlurOffsets[3]");
    constants.Append("BlurOffsets[4]");
    constants.Append("BlurOffsets[5]");
    constants.Append("BlurOffsets[6]");
    constants.Append("BlurOffsets[7]");
    constants.Append("BlurOffsets[8]");
    constants.Append("BlurOffsets[9]");
    constants.Append("BlurOffsets[10]");
    constants.Append("BlurOffsets[11]");
    constants.Append("BlurOffsets[12]");
    constants.Append("BlurOffsets[13]");
    constants.Append("BlurOffsets[14]");
    constants.Append("BlurOffsets[15]");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");

    shader->Bindings().inputCount = 2;
    BSImagespaceShader_Initialize(shader);
    return shader;
}
}   // namespace ns_BSImagespaceShaderHDRDownSample16Lum_ctor

// @f4 0x1427f0420  bsshader/shaders/bsimagespaceshaderhdrcs.h:92
namespace ns_BSImagespaceShaderHDRDownSample16LumCS_ctor {
// Grows the array's block to hold at least desired names.
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray : BSTArrayHeapAllocator
{
    BSTArrayBase items;              // 0x10

    // Makes room for at least desired names.
    void Reserve(uint32_t desired)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        BSTArrayBase_SetAllocSize(items, allocator, capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        const uint32_t slotIndex = items.AddUninitialized(allocator, capacity, sizeof(const char*));
        const char** slot;
        if (slotIndex != static_cast<uint32_t>(-1) && (slot = static_cast<const char**>(data) + slotIndex) != NULL)
            *slot = name;
    }
};

// Name, entry point and the resource arrays a shader pass binds.
struct ShaderBindings
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray vertexConstants; // 0x20
    ShaderNameArray pixelConstants;  // 0x38
    ShaderNameArray textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the non-HDR blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderNonHDRBlur11;

// The ISHDRDownSample16LumCS image space shader.  src: RTTI (??_7BSImagespaceShaderHDRDownSample16LumCS@@6B@)
struct BSImagespaceShaderHDRDownSample16LumCS
{
    void** primaryVtable;            // 0x00
    void* renderState;               // 0x08
    void** shaderVtable;             // 0x10

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings& Bindings()
    {
        return *reinterpret_cast<ShaderBindings*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* BSImagespaceShaderHDRDownSample16LumCS_vftable_NiRefObject[];
extern void* BSImagespaceShaderHDRDownSample16LumCS_vftable_BSReloadShaderI[];
extern void* BSImagespaceShaderHDRDownSample16LumCS_vftable[];

void BSImagespaceComputeShader_ctor(BSImagespaceShaderNonHDRBlur11* shader, const char* program);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderNonHDRBlur11* shader);

// Sets up the ISHDRDownSample16LumCS shader: its vtables, its two passes, and the
// constant and texture names it binds.
BSImagespaceShaderHDRDownSample16LumCS* BSImagespaceShaderHDRDownSample16LumCS_ctor(BSImagespaceShaderHDRDownSample16LumCS* shader)
{
    BSImagespaceComputeShader_ctor(reinterpret_cast<BSImagespaceShaderNonHDRBlur11*>(shader), "ISHDRDownSample16LumCS");
    shader->primaryVtable = BSImagespaceShaderHDRDownSample16LumCS_vftable_NiRefObject;
    shader->shaderVtable = BSImagespaceShaderHDRDownSample16LumCS_vftable_BSReloadShaderI;
    shader->EffectVtable() = BSImagespaceShaderHDRDownSample16LumCS_vftable;
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&shader->Passes(), 2);

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 3;
    ShaderNameArray& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderHDRDownSample16LumCS";
    bindings.entryName = "ISHDRCS";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("ScreenInfos");
    constants.Append("DynamicResolutionParam");
    constants.Append("BlurScale");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");

    bindings.inputCount = 2;
    BSImagespaceShader_Initialize(reinterpret_cast<BSImagespaceShaderNonHDRBlur11*>(shader));
    return shader;
}
}   // namespace ns_BSImagespaceShaderHDRDownSample16LumCS_ctor

// @f4 0x1427f0610  bsshader/shaders/bsimagespaceshaderhdr.h:258
namespace ns_BSImagespaceShaderHDRDownSample16LumClamp_ctor {
typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> ShaderNameAllocator;

// Grows the array to at least the requested capacity.
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                   uint32_t desired, uint32_t itemSize);

// Appends uninitialized items, growing the array; returns the first new index or 0xFFFFFFFF.
uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                       uint32_t itemSize);

struct ShaderNameArray
{
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    void Reserve(uint32_t desired)
    {
        ShaderNameAllocator allocator(&heap);
        BSTArrayBase_SetAllocSize(&base, &allocator, heap.capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        ShaderNameAllocator allocator(&heap);
        const uint32_t index = BSTArrayBase_AddUninitialized(&base, &allocator, heap.capacity, sizeof(const char*));
        if (index != 0xFFFFFFFF)
        {
            typedef const char* ShaderName;
            new (static_cast<const char**>(heap.data) + index) ShaderName(name);
        }
    }
};

struct ShaderBindings
{
    bool initialized;                 // 0x1c0
    const char* typeName;             // 0x1c8
    const char* entryName;            // 0x1d0
    uint32_t inputCount;              // 0x1d8
    uint8_t passFlags;                // 0x1dc
    ShaderNameArray vertexConstants;  // 0x1e0
    ShaderNameArray pixelConstants;   // 0x1f8
    ShaderNameArray textures;         // 0x210
};

struct PassArray;

struct BSImagespaceShaderHDRDownSample16LumClamp
{
    void** primaryVtable;   // 0x000
    void* renderState;      // 0x008
    void** shaderVtable;    // 0x010

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings& Bindings()
    {
        return *reinterpret_cast<ShaderBindings*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* BSImagespaceShaderHDRDownSample16LumClamp_vftable_NiRefObject[];
extern void* BSImagespaceShaderHDRDownSample16LumClamp_vftable_BSReloadShaderI[];
extern void* BSImagespaceShaderHDRDownSample16LumClamp_vftable[];

void BSImagespaceShader_ctor(BSImagespaceShaderHDRDownSample16LumClamp* shader, const char* program);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderHDRDownSample16LumClamp* shader);

inline void ConstructShader(BSImagespaceShaderHDRDownSample16LumClamp* shader, const char* name, const char* typeName)
{
    BSImagespaceShader_ctor(shader, name);
    shader->primaryVtable = BSImagespaceShaderHDRDownSample16LumClamp_vftable_NiRefObject;
    shader->shaderVtable = BSImagespaceShaderHDRDownSample16LumClamp_vftable_BSReloadShaderI;
    shader->EffectVtable() = BSImagespaceShaderHDRDownSample16LumClamp_vftable;
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&shader->Passes(), 2);
    shader->Bindings().typeName = typeName;
    shader->Bindings().entryName = "ISHDR";
}

BSImagespaceShaderHDRDownSample16LumClamp* BSImagespaceShaderHDRDownSample16LumClamp_ctor(BSImagespaceShaderHDRDownSample16LumClamp* shader)
{
    ConstructShader(shader, "ISHDRDownSample16LumClamp", "BSImagespaceShaderHDRDownSample16LumClamp");

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.base.size + 18;
    ShaderNameArray& constants = bindings.pixelConstants;
    const uint32_t capacity = shader->Bindings().pixelConstants.heap.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("Param");
    constants.Append("BlurScale");
    constants.Append("BlurOffsets");
    constants.Append("BlurOffsets[1]");
    constants.Append("BlurOffsets[2]");
    constants.Append("BlurOffsets[3]");
    constants.Append("BlurOffsets[4]");
    constants.Append("BlurOffsets[5]");
    constants.Append("BlurOffsets[6]");
    constants.Append("BlurOffsets[7]");
    constants.Append("BlurOffsets[8]");
    constants.Append("BlurOffsets[9]");
    constants.Append("BlurOffsets[10]");
    constants.Append("BlurOffsets[11]");
    constants.Append("BlurOffsets[12]");
    constants.Append("BlurOffsets[13]");
    constants.Append("BlurOffsets[14]");
    constants.Append("BlurOffsets[15]");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");

    shader->Bindings().inputCount = 2;
    BSImagespaceShader_Initialize(shader);
    return shader;
}
}   // namespace ns_BSImagespaceShaderHDRDownSample16LumClamp_ctor

// @f4 0x1427f0b80  bsshader/shaders/bsimagespaceshaderhdrcs.h:163
namespace ns_BSImagespaceShaderHDRDownSample2LightAdaptCS_ctor {
// Grows the array's block to hold at least desired names.
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray : BSTArrayHeapAllocator
{
    BSTArrayBase items;              // 0x10

    // Makes room for at least desired names.
    void Reserve(uint32_t desired)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        BSTArrayBase_SetAllocSize(items, allocator, capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        const uint32_t slotIndex = items.AddUninitialized(allocator, capacity, sizeof(const char*));
        const char** slot;
        if (slotIndex != static_cast<uint32_t>(-1) && (slot = static_cast<const char**>(data) + slotIndex) != NULL)
            *slot = name;
    }
};

// Name, entry point and the resource arrays a shader pass binds.
struct ShaderBindings
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray vertexConstants; // 0x20
    ShaderNameArray pixelConstants;  // 0x38
    ShaderNameArray textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the non-HDR blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderNonHDRBlur11;

// The ISHDRDownSample2LightAdaptCS image space shader.  src: RTTI (??_7BSImagespaceShaderHDRDownSample2LightAdaptCS@@6B@)
struct BSImagespaceShaderHDRDownSample2LightAdaptCS
{
    void** primaryVtable;            // 0x00
    void* renderState;               // 0x08
    void** shaderVtable;             // 0x10

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings& Bindings()
    {
        return *reinterpret_cast<ShaderBindings*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* BSImagespaceShaderHDRDownSample2LightAdaptCS_vftable_NiRefObject[];
extern void* BSImagespaceShaderHDRDownSample2LightAdaptCS_vftable_BSReloadShaderI[];
extern void* BSImagespaceShaderHDRDownSample2LightAdaptCS_vftable[];

void BSImagespaceComputeShader_ctor(BSImagespaceShaderNonHDRBlur11* shader, const char* program);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderNonHDRBlur11* shader);

// Sets up the ISHDRDownSample2LightAdaptCS shader: its vtables, its three passes, and the
// constant and texture names it binds.
BSImagespaceShaderHDRDownSample2LightAdaptCS* BSImagespaceShaderHDRDownSample2LightAdaptCS_ctor(BSImagespaceShaderHDRDownSample2LightAdaptCS* shader)
{
    BSImagespaceComputeShader_ctor(reinterpret_cast<BSImagespaceShaderNonHDRBlur11*>(shader), "ISHDRDownSample2LightAdaptCS");
    shader->primaryVtable = BSImagespaceShaderHDRDownSample2LightAdaptCS_vftable_NiRefObject;
    shader->shaderVtable = BSImagespaceShaderHDRDownSample2LightAdaptCS_vftable_BSReloadShaderI;
    shader->EffectVtable() = BSImagespaceShaderHDRDownSample2LightAdaptCS_vftable;
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&shader->Passes(), 3);

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 4;
    ShaderNameArray& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderHDRDownSample2LightAdaptCS";
    bindings.entryName = "ISHDRCS";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("TimingData");
    constants.Append("Param");
    constants.Append("ScreenInfos");
    constants.Append("BlurScale");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");
    textures.Append("Adapt");

    bindings.inputCount = 3;
    BSImagespaceShader_Initialize(reinterpret_cast<BSImagespaceShaderNonHDRBlur11*>(shader));
    return shader;
}
}   // namespace ns_BSImagespaceShaderHDRDownSample2LightAdaptCS_ctor

// @f4 0x1427f0df0  bsshader/shaders/bsimagespaceshaderhdr.h:36
namespace ns_BSImagespaceShaderHDRDownSample4_ctor {
// Grows the array's block to hold at least desired names.
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray : BSTArrayHeapAllocator
{
    BSTArrayBase items;              // 0x10

    // Makes room for at least desired names.
    void Reserve(uint32_t desired)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        BSTArrayBase_SetAllocSize(items, allocator, capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        const uint32_t slotIndex = items.AddUninitialized(allocator, capacity, sizeof(const char*));
        const char** slot;
        if (slotIndex != static_cast<uint32_t>(-1) && (slot = static_cast<const char**>(data) + slotIndex) != NULL)
            *slot = name;
    }
};

// Name, entry point and the resource arrays a shader pass binds.
struct ShaderBindings
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray vertexConstants; // 0x20
    ShaderNameArray pixelConstants;  // 0x38
    ShaderNameArray textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the non-HDR blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderNonHDRBlur11;

// The ISHDRDownSample4 image space shader.  src: RTTI (??_7BSImagespaceShaderHDRDownSample4@@6B@)
struct BSImagespaceShaderHDRDownSample4
{
    void** primaryVtable;            // 0x00
    void* renderState;               // 0x08
    void** shaderVtable;             // 0x10

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings& Bindings()
    {
        return *reinterpret_cast<ShaderBindings*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* BSImagespaceShaderHDRDownSample4_vftable_NiRefObject[];
extern void* BSImagespaceShaderHDRDownSample4_vftable_BSReloadShaderI[];
extern void* BSImagespaceShaderHDRDownSample4_vftable[];

void BSImagespaceShader_ctor(BSImagespaceShaderNonHDRBlur11* shader, const char* program);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderNonHDRBlur11* shader);

// Sets up the ISHDRDownSample4 shader: its vtables, its two passes, and the
// constant and texture names it binds.
BSImagespaceShaderHDRDownSample4* BSImagespaceShaderHDRDownSample4_ctor(BSImagespaceShaderHDRDownSample4* shader)
{
    BSImagespaceShader_ctor(reinterpret_cast<BSImagespaceShaderNonHDRBlur11*>(shader), "ISHDRDownSample4");
    shader->primaryVtable = BSImagespaceShaderHDRDownSample4_vftable_NiRefObject;
    shader->shaderVtable = BSImagespaceShaderHDRDownSample4_vftable_BSReloadShaderI;
    shader->EffectVtable() = BSImagespaceShaderHDRDownSample4_vftable;
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&shader->Passes(), 2);

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 6;
    ShaderNameArray& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderHDRDownSample4";
    bindings.entryName = "ISHDR";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("DynamicResolutionParam");
    constants.Append("BlurScale");
    constants.Append("BlurOffsets");
    constants.Append("BlurOffsets[1]");
    constants.Append("BlurOffsets[2]");
    constants.Append("BlurOffsets[3]");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");

    bindings.inputCount = 2;
    bindings.passFlags = 47;
    BSImagespaceShader_Initialize(reinterpret_cast<BSImagespaceShaderNonHDRBlur11*>(shader));
    return shader;
}
}   // namespace ns_BSImagespaceShaderHDRDownSample4_ctor

// @f4 0x1427f10a0  bsshader/shaders/bsimagespaceshaderhdrcs.h:30
namespace ns_BSImagespaceShaderHDRDownSample4CS_ctor {
// Grows the array's block to hold at least desired names.
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray : BSTArrayHeapAllocator
{
    BSTArrayBase items;              // 0x10

    // Makes room for at least desired names.
    void Reserve(uint32_t desired)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        BSTArrayBase_SetAllocSize(items, allocator, capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        const uint32_t slotIndex = items.AddUninitialized(allocator, capacity, sizeof(const char*));
        const char** slot;
        if (slotIndex != static_cast<uint32_t>(-1) && (slot = static_cast<const char**>(data) + slotIndex) != NULL)
            *slot = name;
    }
};

// Name, entry point and the resource arrays a shader pass binds.
struct ShaderBindings
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray vertexConstants; // 0x20
    ShaderNameArray pixelConstants;  // 0x38
    ShaderNameArray textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the non-HDR blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderNonHDRBlur11;

// The ISHDRDownSample4CS image space shader.  src: RTTI (??_7BSImagespaceShaderHDRDownSample4CS@@6B@)
struct BSImagespaceShaderHDRDownSample4CS
{
    void** primaryVtable;            // 0x00
    void* renderState;               // 0x08
    void** shaderVtable;             // 0x10

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings& Bindings()
    {
        return *reinterpret_cast<ShaderBindings*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* BSImagespaceShaderHDRDownSample4CS_vftable_NiRefObject[];
extern void* BSImagespaceShaderHDRDownSample4CS_vftable_BSReloadShaderI[];
extern void* BSImagespaceShaderHDRDownSample4CS_vftable[];

void BSImagespaceComputeShader_ctor(BSImagespaceShaderNonHDRBlur11* shader, const char* program);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderNonHDRBlur11* shader);

// Sets up the ISHDRDownSample4CS shader: its vtables, its two passes, and the
// constant and texture names it binds.
BSImagespaceShaderHDRDownSample4CS* BSImagespaceShaderHDRDownSample4CS_ctor(BSImagespaceShaderHDRDownSample4CS* shader)
{
    BSImagespaceComputeShader_ctor(reinterpret_cast<BSImagespaceShaderNonHDRBlur11*>(shader), "ISHDRDownSample4CS");
    shader->primaryVtable = BSImagespaceShaderHDRDownSample4CS_vftable_NiRefObject;
    shader->shaderVtable = BSImagespaceShaderHDRDownSample4CS_vftable_BSReloadShaderI;
    shader->EffectVtable() = BSImagespaceShaderHDRDownSample4CS_vftable;
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&shader->Passes(), 2);

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 3;
    ShaderNameArray& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderHDRDownSample4CS";
    bindings.entryName = "ISHDR";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("ScreenInfos");
    constants.Append("DynamicResolutionParam");
    constants.Append("BlurScale");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");

    bindings.inputCount = 2;
    bindings.passFlags = 47;
    BSImagespaceShader_Initialize(reinterpret_cast<BSImagespaceShaderNonHDRBlur11*>(shader));
    return shader;
}
}   // namespace ns_BSImagespaceShaderHDRDownSample4CS_ctor

// @f4 0x1427f12a0  bsshader/shaders/bsimagespaceshaderhdr.h:318
namespace ns_BSImagespaceShaderHDRDownSample4LightAdapt_ctor {
// Grows the array's block to hold at least desired names.
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray : BSTArrayHeapAllocator
{
    BSTArrayBase items;              // 0x10

    // Makes room for at least desired names.
    void Reserve(uint32_t desired)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        BSTArrayBase_SetAllocSize(items, allocator, capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        const uint32_t slotIndex = items.AddUninitialized(allocator, capacity, sizeof(const char*));
        const char** slot;
        if (slotIndex != static_cast<uint32_t>(-1) && (slot = static_cast<const char**>(data) + slotIndex) != NULL)
            *slot = name;
    }
};

// Name, entry point and the resource arrays a shader pass binds.
struct ShaderBindings
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray vertexConstants; // 0x20
    ShaderNameArray pixelConstants;  // 0x38
    ShaderNameArray textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the non-HDR blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderNonHDRBlur11;

// The ISHDRDownSample4LightAdapt image space shader.  src: RTTI (??_7BSImagespaceShaderHDRDownSample4LightAdapt@@6B@)
struct BSImagespaceShaderHDRDownSample4LightAdapt
{
    void** primaryVtable;            // 0x00
    void* renderState;               // 0x08
    void** shaderVtable;             // 0x10

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings& Bindings()
    {
        return *reinterpret_cast<ShaderBindings*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* BSImagespaceShaderHDRDownSample4LightAdapt_vftable_NiRefObject[];
extern void* BSImagespaceShaderHDRDownSample4LightAdapt_vftable_BSReloadShaderI[];
extern void* BSImagespaceShaderHDRDownSample4LightAdapt_vftable[];

void BSImagespaceShader_ctor(BSImagespaceShaderNonHDRBlur11* shader, const char* program);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderNonHDRBlur11* shader);

// Sets up the ISHDRDownSample4LightAdapt shader: its vtables, its three passes, and the
// constant and texture names it binds.
BSImagespaceShaderHDRDownSample4LightAdapt* BSImagespaceShaderHDRDownSample4LightAdapt_ctor(BSImagespaceShaderHDRDownSample4LightAdapt* shader)
{
    BSImagespaceShader_ctor(reinterpret_cast<BSImagespaceShaderNonHDRBlur11*>(shader), "ISHDRDownSample4LightAdapt");
    shader->primaryVtable = BSImagespaceShaderHDRDownSample4LightAdapt_vftable_NiRefObject;
    shader->shaderVtable = BSImagespaceShaderHDRDownSample4LightAdapt_vftable_BSReloadShaderI;
    shader->EffectVtable() = BSImagespaceShaderHDRDownSample4LightAdapt_vftable;
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&shader->Passes(), 3);

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 7;
    ShaderNameArray& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderHDRDownSample4LightAdapt";
    bindings.entryName = "ISHDR";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("TimingData");
    constants.Append("Param");
    constants.Append("BlurScale");
    constants.Append("BlurOffsets");
    constants.Append("BlurOffsets[1]");
    constants.Append("BlurOffsets[2]");
    constants.Append("BlurOffsets[3]");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");
    textures.Append("Adapt");

    bindings.inputCount = 2;
    BSImagespaceShader_Initialize(reinterpret_cast<BSImagespaceShaderNonHDRBlur11*>(shader));
    return shader;
}
}   // namespace ns_BSImagespaceShaderHDRDownSample4LightAdapt_ctor

// @f4 0x1427f15c0  bsshader/shaders/bsimagespaceshaderhdrcs.h:61
namespace ns_BSImagespaceShaderHDRDownSample4LumCS_ctor {
// Grows the array's block to hold at least desired names.
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray : BSTArrayHeapAllocator
{
    BSTArrayBase items;              // 0x10

    // Makes room for at least desired names.
    void Reserve(uint32_t desired)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        BSTArrayBase_SetAllocSize(items, allocator, capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        const uint32_t slotIndex = items.AddUninitialized(allocator, capacity, sizeof(const char*));
        const char** slot;
        if (slotIndex != static_cast<uint32_t>(-1) && (slot = static_cast<const char**>(data) + slotIndex) != NULL)
            *slot = name;
    }
};

// Name, entry point and the resource arrays a shader pass binds.
struct ShaderBindings
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray vertexConstants; // 0x20
    ShaderNameArray pixelConstants;  // 0x38
    ShaderNameArray textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the non-HDR blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderNonHDRBlur11;

// The ISHDRDownSample4LumCS image space shader.  src: RTTI (??_7BSImagespaceShaderHDRDownSample4LumCS@@6B@)
struct BSImagespaceShaderHDRDownSample4LumCS
{
    void** primaryVtable;            // 0x00
    void* renderState;               // 0x08
    void** shaderVtable;             // 0x10

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings& Bindings()
    {
        return *reinterpret_cast<ShaderBindings*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* BSImagespaceShaderHDRDownSample4LumCS_vftable_NiRefObject[];
extern void* BSImagespaceShaderHDRDownSample4LumCS_vftable_BSReloadShaderI[];
extern void* BSImagespaceShaderHDRDownSample4LumCS_vftable[];

void BSImagespaceComputeShader_ctor(BSImagespaceShaderNonHDRBlur11* shader, const char* program);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderNonHDRBlur11* shader);

// Sets up the ISHDRDownSample4LumCS shader: its vtables, its two passes, and the
// constant and texture names it binds.
BSImagespaceShaderHDRDownSample4LumCS* BSImagespaceShaderHDRDownSample4LumCS_ctor(BSImagespaceShaderHDRDownSample4LumCS* shader)
{
    BSImagespaceComputeShader_ctor(reinterpret_cast<BSImagespaceShaderNonHDRBlur11*>(shader), "ISHDRDownSample4LumCS");
    shader->primaryVtable = BSImagespaceShaderHDRDownSample4LumCS_vftable_NiRefObject;
    shader->shaderVtable = BSImagespaceShaderHDRDownSample4LumCS_vftable_BSReloadShaderI;
    shader->EffectVtable() = BSImagespaceShaderHDRDownSample4LumCS_vftable;
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&shader->Passes(), 2);

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 3;
    ShaderNameArray& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderHDRDownSample4LumCS";
    bindings.entryName = "ISHDRCS";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("ScreenInfos");
    constants.Append("DynamicResolutionParam");
    constants.Append("BlurScale");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");

    bindings.inputCount = 2;
    BSImagespaceShader_Initialize(reinterpret_cast<BSImagespaceShaderNonHDRBlur11*>(shader));
    return shader;
}
}   // namespace ns_BSImagespaceShaderHDRDownSample4LumCS_ctor

// @f4 0x1427f17b0  bsshader/shaders/bsimagespaceshaderhdr.h:220
namespace ns_BSImagespaceShaderHDRDownSample4LumClamp_ctor {
// Grows the array's block to hold at least desired names.
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray : BSTArrayHeapAllocator
{
    BSTArrayBase items;              // 0x10

    // Makes room for at least desired names.
    void Reserve(uint32_t desired)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        BSTArrayBase_SetAllocSize(items, allocator, capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        const uint32_t slotIndex = items.AddUninitialized(allocator, capacity, sizeof(const char*));
        const char** slot;
        if (slotIndex != static_cast<uint32_t>(-1) && (slot = static_cast<const char**>(data) + slotIndex) != NULL)
            *slot = name;
    }
};

// Name, entry point and the resource arrays a shader pass binds.
struct ShaderBindings
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray vertexConstants; // 0x20
    ShaderNameArray pixelConstants;  // 0x38
    ShaderNameArray textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the non-HDR blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderNonHDRBlur11;

// The ISHDRDownSample4LumClamp image space shader.  src: RTTI (??_7BSImagespaceShaderHDRDownSample4LumClamp@@6B@)
struct BSImagespaceShaderHDRDownSample4LumClamp
{
    void** primaryVtable;            // 0x00
    void* renderState;               // 0x08
    void** shaderVtable;             // 0x10

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings& Bindings()
    {
        return *reinterpret_cast<ShaderBindings*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* BSImagespaceShaderHDRDownSample4LumClamp_vftable_NiRefObject[];
extern void* BSImagespaceShaderHDRDownSample4LumClamp_vftable_BSReloadShaderI[];
extern void* BSImagespaceShaderHDRDownSample4LumClamp_vftable[];

void BSImagespaceShader_ctor(BSImagespaceShaderNonHDRBlur11* shader, const char* program);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderNonHDRBlur11* shader);

// Sets up the ISHDRDownSample4LumClamp shader: its vtables, its two passes, and the
// constant and texture names it binds.
BSImagespaceShaderHDRDownSample4LumClamp* BSImagespaceShaderHDRDownSample4LumClamp_ctor(BSImagespaceShaderHDRDownSample4LumClamp* shader)
{
    BSImagespaceShader_ctor(reinterpret_cast<BSImagespaceShaderNonHDRBlur11*>(shader), "ISHDRDownSample4LumClamp");
    shader->primaryVtable = BSImagespaceShaderHDRDownSample4LumClamp_vftable_NiRefObject;
    shader->shaderVtable = BSImagespaceShaderHDRDownSample4LumClamp_vftable_BSReloadShaderI;
    shader->EffectVtable() = BSImagespaceShaderHDRDownSample4LumClamp_vftable;
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&shader->Passes(), 2);

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 6;
    ShaderNameArray& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderHDRDownSample4LumClamp";
    bindings.entryName = "ISHDR";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("Param");
    constants.Append("BlurScale");
    constants.Append("BlurOffsets");
    constants.Append("BlurOffsets[1]");
    constants.Append("BlurOffsets[2]");
    constants.Append("BlurOffsets[3]");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");

    bindings.inputCount = 2;
    BSImagespaceShader_Initialize(reinterpret_cast<BSImagespaceShaderNonHDRBlur11*>(shader));
    return shader;
}
}   // namespace ns_BSImagespaceShaderHDRDownSample4LumClamp_ctor

// @f4 0x1427f1a50  bsshader/shaders/bsimagespaceshaderhdr.h:124
namespace ns_BSImagespaceShaderHDRDownSample4RGB2Lum_ctor {
// Grows the array's block to hold at least desired names.
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray : BSTArrayHeapAllocator
{
    BSTArrayBase items;              // 0x10

    // Makes room for at least desired names.
    void Reserve(uint32_t desired)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        BSTArrayBase_SetAllocSize(items, allocator, capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        const uint32_t slotIndex = items.AddUninitialized(allocator, capacity, sizeof(const char*));
        const char** slot;
        if (slotIndex != static_cast<uint32_t>(-1) && (slot = static_cast<const char**>(data) + slotIndex) != NULL)
            *slot = name;
    }
};

// Name, entry point and the resource arrays a shader pass binds.
struct ShaderBindings
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray vertexConstants; // 0x20
    ShaderNameArray pixelConstants;  // 0x38
    ShaderNameArray textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the non-HDR blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderNonHDRBlur11;

// The ISHDRDownSample4RGB2Lum image space shader.  src: RTTI (??_7BSImagespaceShaderHDRDownSample4RGB2Lum@@6B@)
struct BSImagespaceShaderHDRDownSample4RGB2Lum
{
    void** primaryVtable;            // 0x00
    void* renderState;               // 0x08
    void** shaderVtable;             // 0x10

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings& Bindings()
    {
        return *reinterpret_cast<ShaderBindings*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* BSImagespaceShaderHDRDownSample4RGB2Lum_vftable_NiRefObject[];
extern void* BSImagespaceShaderHDRDownSample4RGB2Lum_vftable_BSReloadShaderI[];
extern void* BSImagespaceShaderHDRDownSample4RGB2Lum_vftable[];

void BSImagespaceShader_ctor(BSImagespaceShaderNonHDRBlur11* shader, const char* program);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderNonHDRBlur11* shader);

// Sets up the ISHDRDownSample4RGB2Lum shader: its vtables, its two passes, and the
// constant and texture names it binds.
BSImagespaceShaderHDRDownSample4RGB2Lum* BSImagespaceShaderHDRDownSample4RGB2Lum_ctor(BSImagespaceShaderHDRDownSample4RGB2Lum* shader)
{
    BSImagespaceShader_ctor(reinterpret_cast<BSImagespaceShaderNonHDRBlur11*>(shader), "ISHDRDownSample4RGB2Lum");
    shader->primaryVtable = BSImagespaceShaderHDRDownSample4RGB2Lum_vftable_NiRefObject;
    shader->shaderVtable = BSImagespaceShaderHDRDownSample4RGB2Lum_vftable_BSReloadShaderI;
    shader->EffectVtable() = BSImagespaceShaderHDRDownSample4RGB2Lum_vftable;
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&shader->Passes(), 2);

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 6;
    ShaderNameArray& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderHDRDownSample4RGB2Lum";
    bindings.entryName = "ISHDR";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("DynamicResolutionParam");
    constants.Append("BlurScale");
    constants.Append("BlurOffsets");
    constants.Append("BlurOffsets[1]");
    constants.Append("BlurOffsets[2]");
    constants.Append("BlurOffsets[3]");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");

    bindings.inputCount = 2;
    BSImagespaceShader_Initialize(reinterpret_cast<BSImagespaceShaderNonHDRBlur11*>(shader));
    return shader;
}
}   // namespace ns_BSImagespaceShaderHDRDownSample4RGB2Lum_ctor

// @f4 0x1427f1cf0  bsshader/shaders/bsimagespaceshaderhdrcs.h:123
namespace ns_BSImagespaceShaderHDRDownSample64RGB2LumCS_ctor {
// Grows the array's block to hold at least desired names.
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray : BSTArrayHeapAllocator
{
    BSTArrayBase items;              // 0x10

    // Makes room for at least desired names.
    void Reserve(uint32_t desired)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        BSTArrayBase_SetAllocSize(items, allocator, capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        const uint32_t slotIndex = items.AddUninitialized(allocator, capacity, sizeof(const char*));
        const char** slot;
        if (slotIndex != static_cast<uint32_t>(-1) && (slot = static_cast<const char**>(data) + slotIndex) != NULL)
            *slot = name;
    }
};

// Name, entry point and the resource arrays a shader pass binds.
struct ShaderBindings
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray vertexConstants; // 0x20
    ShaderNameArray pixelConstants;  // 0x38
    ShaderNameArray textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the non-HDR blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderNonHDRBlur11;

// The ISHDRDownSample64RGB2LumCS image space shader.  src: RTTI (??_7BSImagespaceShaderHDRDownSample64RGB2LumCS@@6B@)
struct BSImagespaceShaderHDRDownSample64RGB2LumCS
{
    void** primaryVtable;            // 0x00
    void* renderState;               // 0x08
    void** shaderVtable;             // 0x10

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings& Bindings()
    {
        return *reinterpret_cast<ShaderBindings*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* BSImagespaceShaderHDRDownSample64RGB2LumCS_vftable_NiRefObject[];
extern void* BSImagespaceShaderHDRDownSample64RGB2LumCS_vftable_BSReloadShaderI[];
extern void* BSImagespaceShaderHDRDownSample64RGB2LumCS_vftable[];

void BSImagespaceComputeShader_ctor(BSImagespaceShaderNonHDRBlur11* shader, const char* program);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderNonHDRBlur11* shader);

// Sets up the ISHDRDownSample64RGB2LumCS shader: its vtables, its two passes, and the
// constant and texture names it binds.
BSImagespaceShaderHDRDownSample64RGB2LumCS* BSImagespaceShaderHDRDownSample64RGB2LumCS_ctor(BSImagespaceShaderHDRDownSample64RGB2LumCS* shader)
{
    BSImagespaceComputeShader_ctor(reinterpret_cast<BSImagespaceShaderNonHDRBlur11*>(shader), "ISHDRDownSample64RGB2LumCS");
    shader->primaryVtable = BSImagespaceShaderHDRDownSample64RGB2LumCS_vftable_NiRefObject;
    shader->shaderVtable = BSImagespaceShaderHDRDownSample64RGB2LumCS_vftable_BSReloadShaderI;
    shader->EffectVtable() = BSImagespaceShaderHDRDownSample64RGB2LumCS_vftable;
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&shader->Passes(), 2);

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 3;
    ShaderNameArray& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderHDRDownSample64RGB2LumCS";
    bindings.entryName = "ISHDRCS";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("ScreenInfos");
    constants.Append("DynamicResolutionParam");
    constants.Append("BlurScale");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");

    bindings.inputCount = 2;
    BSImagespaceShader_Initialize(reinterpret_cast<BSImagespaceShaderNonHDRBlur11*>(shader));
    return shader;
}
}   // namespace ns_BSImagespaceShaderHDRDownSample64RGB2LumCS_ctor

// @f4 0x1427f2900  bsshader/shaders/BSImagespaceShaderHUDGlass.h:185
namespace ns_BSImagespaceShaderHUDGlassClear_ctor {
extern void* BSImagespaceShaderHUDGlassClear_vftable_NiRefObject[]; // ??_7BSImagespaceShaderHUDGlassClear@@6B@
extern void* BSImagespaceShaderHUDGlassClear_vftable_BSReloadShaderI[]; // ??_7BSImagespaceShaderHUDGlassClear@@6BBSReloadShaderI@@@
extern void* BSImagespaceShaderHUDGlassClear_vftable[]; // ??_7BSImagespaceShaderHUDGlassClear@@6BImageSpaceEffect@@@
extern const char str_ISHUDGlassClear[]; // "ISHUDGlassClear"
extern const char str_BSImagespaceShaderHUDGlasslear[]; // "BSImagespaceShaderHUDGlasslear" (sic)
extern const char str_ISHUDGlass[]; // "ISHUDGlass"

struct BSImagespaceShaderHUDGlassClear_Member
{
    void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(int count); // constructor
    uint8_t unk00[0x70];
};

// src: RTTI
class BSImagespaceShaderHUDGlassClear
{
public:
    BSImagespaceShaderHUDGlassClear* BSImagespaceShaderHUDGlassClear_ctor();
    void BSImagespaceShader_ctor(const char* name); // BSImagespaceShader constructor
    void BSImagespaceShader_Initialize();                 // registers the shader

    void**   vtable;            // 0x000
    uint64_t unk008;
    void**   reloadVtable;      // 0x010, the BSReloadShaderI part
    uint8_t  unk018[0x100];
    void**   imageSpaceVtable;  // 0x118, the ImageSpaceEffect part
    uint8_t  unk120[0x38];
    BSImagespaceShaderHUDGlassClear_Member member; // 0x158
    const char* className;      // 0x1c8
    const char* shaderName;     // 0x1d0
    uint32_t    uiVersion;
};

// Constructor.
BSImagespaceShaderHUDGlassClear* BSImagespaceShaderHUDGlassClear::BSImagespaceShaderHUDGlassClear_ctor()
{
    BSImagespaceShader_ctor(str_ISHUDGlassClear);
    vtable = BSImagespaceShaderHUDGlassClear_vftable_NiRefObject;
    reloadVtable = BSImagespaceShaderHUDGlassClear_vftable_BSReloadShaderI;
    imageSpaceVtable = BSImagespaceShaderHUDGlassClear_vftable;
    member.NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(1);
    className = str_BSImagespaceShaderHUDGlasslear;
    shaderName = str_ISHUDGlass;
    uiVersion = 0;
    BSImagespaceShader_Initialize();
    return this;
}
}   // namespace ns_BSImagespaceShaderHUDGlassClear_ctor

// @f4 0x1427f2ba0  bsshader/shaders/BSImagespaceShaderHUDGlass.h:134
namespace ns_BSImagespaceShaderHUDGlassMarkers_ctor {
// src: RTTI
class BSReloadShaderI {
public:
    const void* reloadInterface;
};

// src: RTTI
class BSShader {
protected:
    const void* shaderInterface;
    uint64_t referenceCount;
    BSReloadShaderI reloadShader;
    std::aligned_storage<0x100, 8>::type shaderState;
};

// src: reasoned name, the effect allocates two entries during initialization.
class ImageSpacePassList {
private:
    std::aligned_storage<0x20, 8>::type passListState;
};

// src: RTTI
class ImageSpaceEffect {
protected:
    const void* effectInterface;
    std::aligned_storage<0x38, 8>::type effectState;
    ImageSpacePassList passes;
    std::aligned_storage<0x50, 8>::type renderState;
};

// src: reasoned name, these arrays store shader binding names.
struct ShaderBindingNames {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase entries;

    void Reserve(uint32_t count);
    void Add(const char* name);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor&, uint32_t, uint32_t, uint32_t);

inline void ShaderBindingNames::Reserve(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> resize(&allocator);
    BSTArrayBase_SetAllocSize(&entries, resize, allocator.capacity, count, sizeof(const char*));
}

inline void ShaderBindingNames::Add(const char* name)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> resize(&allocator);
    const uint32_t index = entries.AddUninitialized(resize, allocator.capacity, sizeof(const char*));
    if (index != UINT32_MAX) {
        const char** entry = static_cast<const char**>(allocator.data) + index;
        if (entry) {
            *entry = name;
        }
    }
}

// src: RTTI
class BSImagespaceShader : public BSShader, public ImageSpaceEffect {
protected:
    const char* shaderName;
    const char* shaderFile;
    uint32_t techniqueIndex;
    std::aligned_storage<0x18, 8>::type techniqueState;
    ShaderBindingNames constantNames;
    ShaderBindingNames textureNames;
    ShaderBindingNames samplerNames;
};

void BSImagespaceShader_ctor(BSImagespaceShader*, const char*);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(ImageSpacePassList*, uint32_t);
void BSImagespaceShader_Initialize(BSImagespaceShader*);

// src: RTTI and the shader's name string.
class BSImagespaceShaderHUDGlassMarkers : public BSImagespaceShader {
public:
    BSImagespaceShaderHUDGlassMarkers* Initialize();

private:
    struct Geometry {
        void* object;
        void* data;

        void Reset()
        {
            object = nullptr;
            data = nullptr;
        }
    };
    Geometry markers;
    Geometry glass;
};

extern const struct ShaderVirtualTable BSImagespaceShaderHUDGlassMarkers_vftable_NiRefObject;
extern const struct ShaderVirtualTable BSImagespaceShaderHUDGlassMarkers_vftable_BSReloadShaderI;
extern const struct ShaderVirtualTable BSImagespaceShaderHUDGlassMarkers_vftable;

BSImagespaceShaderHUDGlassMarkers* BSImagespaceShaderHUDGlassMarkers::Initialize()
{
    BSImagespaceShader_ctor(this, "ISHUDGlassMarkers");
    shaderInterface = &BSImagespaceShaderHUDGlassMarkers_vftable_NiRefObject;
    markers.Reset();
    reloadShader.reloadInterface = &BSImagespaceShaderHUDGlassMarkers_vftable_BSReloadShaderI;
    effectInterface = &BSImagespaceShaderHUDGlassMarkers_vftable;
    glass.Reset();

    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&passes, 2);
    shaderName = "BSImagespaceShaderHUDGlassMarkers";
    shaderFile = "ISHUDGlass";
    constantNames.Reserve(constantNames.entries.size + 1);
    constantNames.Add("Color");
    textureNames.Add("Image");
    techniqueIndex = 0;
    BSImagespaceShader_Initialize(this);
    return this;
}
}   // namespace ns_BSImagespaceShaderHUDGlassMarkers_ctor

// @f4 0x1427f3f90  bsshader/shaders/bsimagespaceshaderblur.h:471
namespace ns_BSImagespaceShaderNonHDRBlur11_ctor {
// Grows the array's block to hold at least desired names.
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray : BSTArrayHeapAllocator
{
    BSTArrayBase items;              // 0x10

    // Makes room for at least desired names.
    void Reserve(uint32_t desired)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        BSTArrayBase_SetAllocSize(items, allocator, capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        const uint32_t slotIndex = items.AddUninitialized(allocator, capacity, sizeof(const char*));
        const char** slot;
        if (slotIndex != static_cast<uint32_t>(-1) && (slot = static_cast<const char**>(data) + slotIndex) != NULL)
            *slot = name;
    }
};

// Name, entry point and the resource arrays a shader pass binds.
struct ShaderBindings
{
    bool initialized;                // 0x00
    const char* typeName;            // 0x08
    const char* entryName;           // 0x10
    uint32_t inputCount;             // 0x18
    uint8_t passFlags;               // 0x1c
    ShaderNameArray vertexConstants; // 0x20
    ShaderNameArray pixelConstants;  // 0x38
    ShaderNameArray textures;        // 0x50
};

struct PassArray;

// The non-HDR blur image space shader (eleven taps).
struct BSImagespaceShaderNonHDRBlur11
{
    void** primaryVtable;            // 0x00
    void* renderState;               // 0x08
    void** shaderVtable;             // 0x10

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings& Bindings()
    {
        return *reinterpret_cast<ShaderBindings*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* BSImagespaceShaderNonHDRBlur11_vftable_NiRefObject[];
extern void* BSImagespaceShaderNonHDRBlur11_vftable_BSReloadShaderI[];
extern void* BSImagespaceShaderNonHDRBlur11_vftable[];

void BSImagespaceShader_ctor(BSImagespaceShaderNonHDRBlur11* shader, const char* program);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderNonHDRBlur11* shader);

// Sets up the non-HDR blur image space shader: its vtables, its two
// passes, and the constant and texture names it binds.
BSImagespaceShaderNonHDRBlur11* BSImagespaceShaderNonHDRBlur11_ctor(BSImagespaceShaderNonHDRBlur11* shader)
{
    BSImagespaceShader_ctor(shader, "ISNonHDRBlur11");
    shader->primaryVtable = BSImagespaceShaderNonHDRBlur11_vftable_NiRefObject;
    shader->shaderVtable = BSImagespaceShaderNonHDRBlur11_vftable_BSReloadShaderI;
    shader->EffectVtable() = BSImagespaceShaderNonHDRBlur11_vftable;
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&shader->Passes(), 2);

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 12;
    ShaderNameArray& constants = bindings.pixelConstants;
    bindings.typeName = "BSImageSpaceShaderNonHDRBlur11";
    bindings.entryName = "ISBlur";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("BlurScale");
    constants.Append("BlurOffsets");
    constants.Append("BlurOffsets[1]");
    constants.Append("BlurOffsets[2]");
    constants.Append("BlurOffsets[3]");
    constants.Append("BlurOffsets[4]");
    constants.Append("BlurOffsets[5]");
    constants.Append("BlurOffsets[6]");
    constants.Append("BlurOffsets[7]");
    constants.Append("BlurOffsets[8]");
    constants.Append("BlurOffsets[9]");
    constants.Append("BlurOffsets[10]");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");

    bindings.inputCount = 5;
    BSImagespaceShader_Initialize(shader);
    return shader;
}
}   // namespace ns_BSImagespaceShaderNonHDRBlur11_ctor

// @f4 0x1427f43a0  bsshader/shaders/bsimagespaceshaderblur.h:513
namespace ns_BSImagespaceShaderNonHDRBlur13_ctor {
typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> ShaderNameAllocator;

// Grows the array to at least the requested capacity.
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                   uint32_t desired, uint32_t itemSize);

// Appends uninitialized items, growing the array; returns the first new index or 0xFFFFFFFF.
uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                       uint32_t itemSize);

struct ShaderNameArray
{
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    void Reserve(uint32_t desired)
    {
        ShaderNameAllocator allocator(&heap);
        BSTArrayBase_SetAllocSize(&base, &allocator, heap.capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        ShaderNameAllocator allocator(&heap);
        const uint32_t index = BSTArrayBase_AddUninitialized(&base, &allocator, heap.capacity, sizeof(const char*));
        if (index != 0xFFFFFFFF)
        {
            typedef const char* ShaderName;
            new (static_cast<const char**>(heap.data) + index) ShaderName(name);
        }
    }
};

struct ShaderBindings
{
    bool initialized;                 // 0x1c0
    const char* typeName;             // 0x1c8
    const char* entryName;            // 0x1d0
    uint32_t inputCount;              // 0x1d8
    uint8_t passFlags;                // 0x1dc
    ShaderNameArray vertexConstants;  // 0x1e0
    ShaderNameArray pixelConstants;   // 0x1f8
    ShaderNameArray textures;         // 0x210
};

struct PassArray;

struct BSImagespaceShaderNonHDRBlur13
{
    void** primaryVtable;   // 0x000
    void* renderState;      // 0x008
    void** shaderVtable;    // 0x010

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings& Bindings()
    {
        return *reinterpret_cast<ShaderBindings*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* BSImagespaceShaderNonHDRBlur13_vftable_NiRefObject[];
extern void* BSImagespaceShaderNonHDRBlur13_vftable_BSReloadShaderI[];
extern void* BSImagespaceShaderNonHDRBlur13_vftable[];

void BSImagespaceShader_ctor(BSImagespaceShaderNonHDRBlur13* shader, const char* program);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderNonHDRBlur13* shader);

inline void ConstructShader(BSImagespaceShaderNonHDRBlur13* shader, const char* name, const char* typeName)
{
    BSImagespaceShader_ctor(shader, name);
    shader->primaryVtable = BSImagespaceShaderNonHDRBlur13_vftable_NiRefObject;
    shader->shaderVtable = BSImagespaceShaderNonHDRBlur13_vftable_BSReloadShaderI;
    shader->EffectVtable() = BSImagespaceShaderNonHDRBlur13_vftable;
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&shader->Passes(), 2);
    shader->Bindings().typeName = typeName;
    shader->Bindings().entryName = "ISBlur";
}

BSImagespaceShaderNonHDRBlur13* BSImagespaceShaderNonHDRBlur13_ctor(BSImagespaceShaderNonHDRBlur13* shader)
{
    ConstructShader(shader, "ISNonHDRBlur13", "BSImageSpaceShaderNonHDRBlur13");

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.base.size + 14;
    ShaderNameArray& constants = bindings.pixelConstants;
    const uint32_t capacity = shader->Bindings().pixelConstants.heap.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("BlurScale");
    constants.Append("BlurOffsets");
    constants.Append("BlurOffsets[1]");
    constants.Append("BlurOffsets[2]");
    constants.Append("BlurOffsets[3]");
    constants.Append("BlurOffsets[4]");
    constants.Append("BlurOffsets[5]");
    constants.Append("BlurOffsets[6]");
    constants.Append("BlurOffsets[7]");
    constants.Append("BlurOffsets[8]");
    constants.Append("BlurOffsets[9]");
    constants.Append("BlurOffsets[10]");
    constants.Append("BlurOffsets[11]");
    constants.Append("BlurOffsets[12]");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");

    shader->Bindings().inputCount = 5;
    BSImagespaceShader_Initialize(shader);
    return shader;
}
}   // namespace ns_BSImagespaceShaderNonHDRBlur13_ctor

// @f4 0x1427f4820  bsshader/shaders/bsimagespaceshaderblur.h:557
namespace ns_BSImagespaceShaderNonHDRBlur15_ctor {
typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> ShaderNameAllocator;

// Grows the array to at least the requested capacity.
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                   uint32_t desired, uint32_t itemSize);

// Appends uninitialized items, growing the array; returns the first new index or 0xFFFFFFFF.
uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                       uint32_t itemSize);

struct ShaderNameArray
{
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    void Reserve(uint32_t desired)
    {
        ShaderNameAllocator allocator(&heap);
        BSTArrayBase_SetAllocSize(&base, &allocator, heap.capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        ShaderNameAllocator allocator(&heap);
        const uint32_t index = BSTArrayBase_AddUninitialized(&base, &allocator, heap.capacity, sizeof(const char*));
        if (index != 0xFFFFFFFF)
        {
            typedef const char* ShaderName;
            new (static_cast<const char**>(heap.data) + index) ShaderName(name);
        }
    }
};

struct ShaderBindings
{
    bool initialized;                 // 0x1c0
    const char* typeName;             // 0x1c8
    const char* entryName;            // 0x1d0
    uint32_t inputCount;              // 0x1d8
    uint8_t passFlags;                // 0x1dc
    ShaderNameArray vertexConstants;  // 0x1e0
    ShaderNameArray pixelConstants;   // 0x1f8
    ShaderNameArray textures;         // 0x210
};

struct PassArray;

struct BSImagespaceShaderNonHDRBlur15
{
    void** primaryVtable;   // 0x000
    void* renderState;      // 0x008
    void** shaderVtable;    // 0x010

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings& Bindings()
    {
        return *reinterpret_cast<ShaderBindings*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* BSImagespaceShaderNonHDRBlur15_vftable_NiRefObject[];
extern void* BSImagespaceShaderNonHDRBlur15_vftable_BSReloadShaderI[];
extern void* BSImagespaceShaderNonHDRBlur15_vftable[];

void BSImagespaceShader_ctor(BSImagespaceShaderNonHDRBlur15* shader, const char* program);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderNonHDRBlur15* shader);

inline void ConstructShader(BSImagespaceShaderNonHDRBlur15* shader, const char* name, const char* typeName)
{
    BSImagespaceShader_ctor(shader, name);
    shader->primaryVtable = BSImagespaceShaderNonHDRBlur15_vftable_NiRefObject;
    shader->shaderVtable = BSImagespaceShaderNonHDRBlur15_vftable_BSReloadShaderI;
    shader->EffectVtable() = BSImagespaceShaderNonHDRBlur15_vftable;
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&shader->Passes(), 2);
    shader->Bindings().typeName = typeName;
    shader->Bindings().entryName = "ISBlur";
}

BSImagespaceShaderNonHDRBlur15* BSImagespaceShaderNonHDRBlur15_ctor(BSImagespaceShaderNonHDRBlur15* shader)
{
    ConstructShader(shader, "ISNonHDRBlur15", "BSImageSpaceShaderNonHDRBlur15");

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.base.size + 16;
    ShaderNameArray& constants = bindings.pixelConstants;
    const uint32_t capacity = shader->Bindings().pixelConstants.heap.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("BlurScale");
    constants.Append("BlurOffsets");
    constants.Append("BlurOffsets[1]");
    constants.Append("BlurOffsets[2]");
    constants.Append("BlurOffsets[3]");
    constants.Append("BlurOffsets[4]");
    constants.Append("BlurOffsets[5]");
    constants.Append("BlurOffsets[6]");
    constants.Append("BlurOffsets[7]");
    constants.Append("BlurOffsets[8]");
    constants.Append("BlurOffsets[9]");
    constants.Append("BlurOffsets[10]");
    constants.Append("BlurOffsets[11]");
    constants.Append("BlurOffsets[12]");
    constants.Append("BlurOffsets[13]");
    constants.Append("BlurOffsets[14]");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");

    shader->Bindings().inputCount = 5;
    BSImagespaceShader_Initialize(shader);
    return shader;
}
}   // namespace ns_BSImagespaceShaderNonHDRBlur15_ctor

// @f4 0x1427f4d20  bsshader/shaders/bsimagespaceshaderblur.h:322
namespace ns_BSImagespaceShaderNonHDRBlur3_ctor {
// Grows the array's block to hold at least desired names.
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray : BSTArrayHeapAllocator
{
    BSTArrayBase items;              // 0x10

    // Makes room for at least desired names.
    void Reserve(uint32_t desired)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        BSTArrayBase_SetAllocSize(items, allocator, capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        const uint32_t slotIndex = items.AddUninitialized(allocator, capacity, sizeof(const char*));
        const char** slot;
        if (slotIndex != static_cast<uint32_t>(-1) && (slot = static_cast<const char**>(data) + slotIndex) != NULL)
            *slot = name;
    }
};

// Name, entry point and the resource arrays a shader pass binds.
struct ShaderBindings
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray vertexConstants; // 0x20
    ShaderNameArray pixelConstants;  // 0x38
    ShaderNameArray textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the non-HDR blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderNonHDRBlur11;

// The non-HDR three-tap blur image space shader.  src: RTTI (??_7BSImagespaceShaderNonHDRBlur3@@6B@)
struct BSImagespaceShaderNonHDRBlur3
{
    void** primaryVtable;            // 0x00
    void* renderState;               // 0x08
    void** shaderVtable;             // 0x10

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings& Bindings()
    {
        return *reinterpret_cast<ShaderBindings*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* BSImagespaceShaderNonHDRBlur3_vftable_NiRefObject[];
extern void* BSImagespaceShaderNonHDRBlur3_vftable_BSReloadShaderI[];
extern void* BSImagespaceShaderNonHDRBlur3_vftable[];

void BSImagespaceShader_ctor(BSImagespaceShaderNonHDRBlur11* shader, const char* program);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderNonHDRBlur11* shader);

// Sets up the non-HDR three-tap blur shader: its vtables, its passes, and the constant and
// texture names it binds.
BSImagespaceShaderNonHDRBlur3* BSImagespaceShaderNonHDRBlur3_ctor(BSImagespaceShaderNonHDRBlur3* shader)
{
    BSImagespaceShader_ctor(reinterpret_cast<BSImagespaceShaderNonHDRBlur11*>(shader), "ISNonHDRBlur3");
    shader->primaryVtable = BSImagespaceShaderNonHDRBlur3_vftable_NiRefObject;
    shader->shaderVtable = BSImagespaceShaderNonHDRBlur3_vftable_BSReloadShaderI;
    shader->EffectVtable() = BSImagespaceShaderNonHDRBlur3_vftable;
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&shader->Passes(), 2);

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 4;
    ShaderNameArray& constants = bindings.pixelConstants;
    bindings.typeName = "BSImageSpaceShaderNonHDRBlur3";
    bindings.entryName = "ISBlur";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("BlurScale");
    constants.Append("BlurOffsets");
    constants.Append("BlurOffsets[1]");
    constants.Append("BlurOffsets[2]");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");

    bindings.inputCount = 5;
    BSImagespaceShader_Initialize(reinterpret_cast<BSImagespaceShaderNonHDRBlur11*>(shader));
    return shader;
}
}   // namespace ns_BSImagespaceShaderNonHDRBlur3_ctor

// @f4 0x1427f4f50  bsshader/shaders/bsimagespaceshaderblur.h:356
namespace ns_BSImagespaceShaderNonHDRBlur5_ctor {
// Grows the array's block to hold at least desired names.
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray : BSTArrayHeapAllocator
{
    BSTArrayBase items;              // 0x10

    // Makes room for at least desired names.
    void Reserve(uint32_t desired)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        BSTArrayBase_SetAllocSize(items, allocator, capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        const uint32_t slotIndex = items.AddUninitialized(allocator, capacity, sizeof(const char*));
        const char** slot;
        if (slotIndex != static_cast<uint32_t>(-1) && (slot = static_cast<const char**>(data) + slotIndex) != NULL)
            *slot = name;
    }
};

// Name, entry point and the resource arrays a shader pass binds.
struct ShaderBindings
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray vertexConstants; // 0x20
    ShaderNameArray pixelConstants;  // 0x38
    ShaderNameArray textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the non-HDR blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderNonHDRBlur11;

// The ISNonHDRBlur5 image space shader.  src: RTTI (??_7BSImagespaceShaderNonHDRBlur5@@6B@)
struct BSImagespaceShaderNonHDRBlur5
{
    void** primaryVtable;            // 0x00
    void* renderState;               // 0x08
    void** shaderVtable;             // 0x10

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings& Bindings()
    {
        return *reinterpret_cast<ShaderBindings*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* BSImagespaceShaderNonHDRBlur5_vftable_NiRefObject[];
extern void* BSImagespaceShaderNonHDRBlur5_vftable_BSReloadShaderI[];
extern void* BSImagespaceShaderNonHDRBlur5_vftable[];

void BSImagespaceShader_ctor(BSImagespaceShaderNonHDRBlur11* shader, const char* program);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderNonHDRBlur11* shader);

// Sets up the ISNonHDRBlur5 shader: its vtables, its two passes, and the
// constant and texture names it binds.
BSImagespaceShaderNonHDRBlur5* BSImagespaceShaderNonHDRBlur5_ctor(BSImagespaceShaderNonHDRBlur5* shader)
{
    BSImagespaceShader_ctor(reinterpret_cast<BSImagespaceShaderNonHDRBlur11*>(shader), "ISNonHDRBlur5");
    shader->primaryVtable = BSImagespaceShaderNonHDRBlur5_vftable_NiRefObject;
    shader->shaderVtable = BSImagespaceShaderNonHDRBlur5_vftable_BSReloadShaderI;
    shader->EffectVtable() = BSImagespaceShaderNonHDRBlur5_vftable;
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&shader->Passes(), 2);

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 6;
    ShaderNameArray& constants = bindings.pixelConstants;
    bindings.typeName = "BSImageSpaceShaderNonHDRBlur5";
    bindings.entryName = "ISBlur";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("BlurScale");
    constants.Append("BlurOffsets");
    constants.Append("BlurOffsets[1]");
    constants.Append("BlurOffsets[2]");
    constants.Append("BlurOffsets[3]");
    constants.Append("BlurOffsets[4]");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");

    bindings.inputCount = 5;
    bindings.passFlags = 7;
    BSImagespaceShader_Initialize(reinterpret_cast<BSImagespaceShaderNonHDRBlur11*>(shader));
    return shader;
}
}   // namespace ns_BSImagespaceShaderNonHDRBlur5_ctor

// @f4 0x1427f5200  bsshader/shaders/bsimagespaceshaderblur.h:393
namespace ns_BSImagespaceShaderNonHDRBlur7_ctor {
// Grows the array's block to hold at least desired names.
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray : BSTArrayHeapAllocator
{
    BSTArrayBase items;              // 0x10

    // Makes room for at least desired names.
    void Reserve(uint32_t desired)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        BSTArrayBase_SetAllocSize(items, allocator, capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        const uint32_t slotIndex = items.AddUninitialized(allocator, capacity, sizeof(const char*));
        const char** slot;
        if (slotIndex != static_cast<uint32_t>(-1) && (slot = static_cast<const char**>(data) + slotIndex) != NULL)
            *slot = name;
    }
};

// Name, entry point and the resource arrays a shader pass binds.
struct ShaderBindings
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray vertexConstants; // 0x20
    ShaderNameArray pixelConstants;  // 0x38
    ShaderNameArray textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the non-HDR blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderNonHDRBlur11;

// The ISNonHDRBlur7 image space shader.  src: RTTI (??_7BSImagespaceShaderNonHDRBlur7@@6B@)
struct BSImagespaceShaderNonHDRBlur7
{
    void** primaryVtable;            // 0x00
    void* renderState;               // 0x08
    void** shaderVtable;             // 0x10

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings& Bindings()
    {
        return *reinterpret_cast<ShaderBindings*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* BSImagespaceShaderNonHDRBlur7_vftable_NiRefObject[];
extern void* BSImagespaceShaderNonHDRBlur7_vftable_BSReloadShaderI[];
extern void* BSImagespaceShaderNonHDRBlur7_vftable[];

void BSImagespaceShader_ctor(BSImagespaceShaderNonHDRBlur11* shader, const char* program);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderNonHDRBlur11* shader);

// Sets up the ISNonHDRBlur7 shader: its vtables, its two passes, and the
// constant and texture names it binds.
BSImagespaceShaderNonHDRBlur7* BSImagespaceShaderNonHDRBlur7_ctor(BSImagespaceShaderNonHDRBlur7* shader)
{
    BSImagespaceShader_ctor(reinterpret_cast<BSImagespaceShaderNonHDRBlur11*>(shader), "ISNonHDRBlur7");
    shader->primaryVtable = BSImagespaceShaderNonHDRBlur7_vftable_NiRefObject;
    shader->shaderVtable = BSImagespaceShaderNonHDRBlur7_vftable_BSReloadShaderI;
    shader->EffectVtable() = BSImagespaceShaderNonHDRBlur7_vftable;
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&shader->Passes(), 2);

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 8;
    ShaderNameArray& constants = bindings.pixelConstants;
    bindings.typeName = "BSImageSpaceShaderNonHDRBlur7";
    bindings.entryName = "ISBlur";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("BlurScale");
    constants.Append("BlurOffsets");
    constants.Append("BlurOffsets[1]");
    constants.Append("BlurOffsets[2]");
    constants.Append("BlurOffsets[3]");
    constants.Append("BlurOffsets[4]");
    constants.Append("BlurOffsets[5]");
    constants.Append("BlurOffsets[6]");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");

    bindings.inputCount = 5;
    BSImagespaceShader_Initialize(reinterpret_cast<BSImagespaceShaderNonHDRBlur11*>(shader));
    return shader;
}
}   // namespace ns_BSImagespaceShaderNonHDRBlur7_ctor

// @f4 0x1427f5520  bsshader/shaders/bsimagespaceshaderblur.h:431
namespace ns_BSImagespaceShaderNonHDRBlur9_ctor {
// Grows the array's block to hold at least desired names.
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray : BSTArrayHeapAllocator
{
    BSTArrayBase items;              // 0x10

    // Makes room for at least desired names.
    void Reserve(uint32_t desired)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        BSTArrayBase_SetAllocSize(items, allocator, capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        const uint32_t slotIndex = items.AddUninitialized(allocator, capacity, sizeof(const char*));
        const char** slot;
        if (slotIndex != static_cast<uint32_t>(-1) && (slot = static_cast<const char**>(data) + slotIndex) != NULL)
            *slot = name;
    }
};

// Name, entry point and the resource arrays a shader pass binds.
struct ShaderBindings
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray vertexConstants; // 0x20
    ShaderNameArray pixelConstants;  // 0x38
    ShaderNameArray textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the non-HDR blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderNonHDRBlur11;

// The ISNonHDRBlur9 image space shader.  src: RTTI (??_7BSImagespaceShaderNonHDRBlur9@@6B@)
struct BSImagespaceShaderNonHDRBlur9
{
    void** primaryVtable;            // 0x00
    void* renderState;               // 0x08
    void** shaderVtable;             // 0x10

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings& Bindings()
    {
        return *reinterpret_cast<ShaderBindings*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* BSImagespaceShaderNonHDRBlur9_vftable_NiRefObject[];
extern void* BSImagespaceShaderNonHDRBlur9_vftable_BSReloadShaderI[];
extern void* BSImagespaceShaderNonHDRBlur9_vftable[];

void BSImagespaceShader_ctor(BSImagespaceShaderNonHDRBlur11* shader, const char* program);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderNonHDRBlur11* shader);

// Sets up the ISNonHDRBlur9 shader: its vtables, its two passes, and the
// constant and texture names it binds.
BSImagespaceShaderNonHDRBlur9* BSImagespaceShaderNonHDRBlur9_ctor(BSImagespaceShaderNonHDRBlur9* shader)
{
    BSImagespaceShader_ctor(reinterpret_cast<BSImagespaceShaderNonHDRBlur11*>(shader), "ISNonHDRBlur9");
    shader->primaryVtable = BSImagespaceShaderNonHDRBlur9_vftable_NiRefObject;
    shader->shaderVtable = BSImagespaceShaderNonHDRBlur9_vftable_BSReloadShaderI;
    shader->EffectVtable() = BSImagespaceShaderNonHDRBlur9_vftable;
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&shader->Passes(), 2);

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 10;
    ShaderNameArray& constants = bindings.pixelConstants;
    bindings.typeName = "BSImageSpaceShaderNonHDRBlur9";
    bindings.entryName = "ISBlur";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("BlurScale");
    constants.Append("BlurOffsets");
    constants.Append("BlurOffsets[1]");
    constants.Append("BlurOffsets[2]");
    constants.Append("BlurOffsets[3]");
    constants.Append("BlurOffsets[4]");
    constants.Append("BlurOffsets[5]");
    constants.Append("BlurOffsets[6]");
    constants.Append("BlurOffsets[7]");
    constants.Append("BlurOffsets[8]");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");

    bindings.inputCount = 5;
    BSImagespaceShader_Initialize(reinterpret_cast<BSImagespaceShaderNonHDRBlur11*>(shader));
    return shader;
}
}   // namespace ns_BSImagespaceShaderNonHDRBlur9_ctor

// @f4 0x1427f58b0  bsshader/shaders/BSImagespaceShaderPipboyScreen.h:33
namespace ns_BSImagespaceShaderPipboyScreen_ctor {
// The allocator callback value used by the engine's heap arrays.  src: PDB 1.10.155
extern const unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const unsigned char BSImagespaceShaderPipboyScreen_vftable_NiRefObject[];
extern const unsigned char BSImagespaceShaderPipboyScreen_vftable_BSReloadShaderI[];
extern const unsigned char BSImagespaceShaderPipboyScreen_vftable[];
extern const char str_Color[];  // "Color"
extern const char str_TexelSize[];  // "TexelSize"
extern const char str_Image[];  // "Image"
extern const char str_VScan[];  // "VScan"
extern const char str_ISPipboyScreen[];  // "ISPipboyScreen"
extern const char str_BSImagespaceShaderPipboyScreen[];  // "BSImagespaceShaderPipboyScreen"
extern const char str_Params0[];  // "Params0"
extern const char str_Params1[];  // "Params1"
extern const char str_Scanlines[];  // "Scanlines"

// BSImagespaceShader::BSImagespaceShader  // src: PDB 1.10.155
void BSImagespaceShader_ctor(void* shader, const char* programName);
// NiTArray<ImageSpaceTexture*>::SetSize  // src: PDB 1.10.155
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(void* array, uint32_t count);
// BSTArrayBase::SetAllocSize  // src: PDB 1.10.155
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& functor,
                   uint32_t allocSize, uint32_t newAllocSize, uint32_t itemSize);
// BSImagespaceShader::Initialize  // src: PDB 1.10.155
void BSImagespaceShader_Initialize(void* shader);

// The engine's dynamic array: allocator (buffer, capacity) then the element count.  src: PDB 1.10.155
template <class T, class Allocator>
class GameArray : public Allocator {
public:
    BSTArrayBase base;

    void SetAllocSize(uint32_t count) {
        BSTArrayBase_SetAllocSize(&base, BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, count, sizeof(T));
    }

    void Add(const char* name) {
        uint32_t capacity = this->capacity;
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t index = base.AddUninitialized(functor, capacity, sizeof(const char*));
        if (index != uint32_t(-1)) {
            const char** slot = reinterpret_cast<const char**>(this->data) + index;
            if (slot != nullptr) {
                *slot = name;
            }
        }
    }
};

// The Pip-Boy screen imagespace shader.  src: PDB 1.10.155
class BSImagespaceShaderPipboyScreen {
public:
    BSImagespaceShaderPipboyScreen();  // src: PC_PDB_2019 0x1427f58b0

    const unsigned char* niRefObjectVtable;
    unsigned char niRefObjectTail[8];
    const unsigned char* reloadShaderVtable;
    unsigned char reloadShaderTail[0x100];
    const unsigned char* imageSpaceEffectVtable;
    unsigned char imageSpaceEffectTail[0x38];
    unsigned char textures[0x70];
    const char* techniqueName;
    const char* fxFilename;
    uint32_t version;
    unsigned char minTempRegisters;
    unsigned char versionTail[0x1b];
    GameArray<const char*, BSTArrayHeapAllocator> pixelConstantNames;
    GameArray<const char*, BSTArrayHeapAllocator> textureNames;
    unsigned char tail[0x18];
};

BSImagespaceShaderPipboyScreen::BSImagespaceShaderPipboyScreen() {
    const char* programName = str_ISPipboyScreen;
    BSImagespaceShader_ctor(this, programName);

    niRefObjectVtable = BSImagespaceShaderPipboyScreen_vftable_NiRefObject;
    reloadShaderVtable = BSImagespaceShaderPipboyScreen_vftable_BSReloadShaderI;
    imageSpaceEffectVtable = BSImagespaceShaderPipboyScreen_vftable;
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(textures, 4);

    uint32_t size = pixelConstantNames.base.size;
    fxFilename = programName;
    GameArray<const char*, BSTArrayHeapAllocator>* array = &pixelConstantNames;
    techniqueName = str_BSImagespaceShaderPipboyScreen;
    uint32_t capacity = pixelConstantNames.capacity;
    uint32_t newCapacity = size + 4;
    if (capacity > newCapacity) {
        newCapacity = capacity;
    }
    array->SetAllocSize(newCapacity);

    array->Add(str_TexelSize);
    array->Add(str_Params0);
    array->Add(str_Params1);
    array->Add(str_Color);

    array = &textureNames;
    array->Add(str_Image);
    array->Add(str_Scanlines);
    array->Add(str_VScan);

    minTempRegisters = 13;
    version = 2;
    BSImagespaceShader_Initialize(this);
}
}   // namespace ns_BSImagespaceShaderPipboyScreen_ctor

// @f4 0x1427f5cf0  bsshader/shaders/BSImagespaceShaderRadialBlur.h:88
namespace ns_BSImagespaceShaderRadialBlurHigh_ctor {
extern unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern unsigned char str_Params[];
extern unsigned char str_Image[];
extern unsigned char str_ISRadialBlur[];
extern unsigned char str_Center[];
extern unsigned char BSImagespaceShaderRadialBlurHigh_vftable_NiRefObject[];
extern unsigned char BSImagespaceShaderRadialBlurHigh_vftable_BSReloadShaderI[];
extern unsigned char BSImagespaceShaderRadialBlurHigh_vftable[];
extern unsigned char str_ISRadialBlurHigh[];
extern unsigned char str_BSImagespaceShaderRadialBlurHigh[];
int BSTArrayBase_AddUninitialized(__int64, __int64, int, int);
void BSTArrayBase_SetAllocSize(__int64, __int64, int, int, int);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(__int64, int);
void BSImagespaceShader_ctor(__int64, __int64);
void BSImagespaceShader_Initialize(__int64);

__int64 BSImagespaceShaderRadialBlurHigh_ctor(__int64 obj)
{
    struct Locals {
        __int64 first;
        __int64 second;
    } locals;
    __int64 ptr2;
    __int64 ptr3;
    __int64 ptr5;
    BSImagespaceShader_ctor(obj, (__int64)str_ISRadialBlurHigh);
    __int64 value = obj + 344;
    *(__int64*)obj = (__int64)BSImagespaceShaderRadialBlurHigh_vftable_NiRefObject;
    *(__int64*)(obj + 0x10) = (__int64)BSImagespaceShaderRadialBlurHigh_vftable_BSReloadShaderI;
    *(__int64*)(obj + 0x118) = (__int64)BSImagespaceShaderRadialBlurHigh_vftable;
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(value, 2);
    unsigned int pixelConstantNamesA_iSize = *(int *)&((fields::BSImagespaceShaderRadialBlurHigh *)obj)->PixelConstantNamesA_iSize;
    __int64 ptr = obj + 504;
    unsigned int value3 = pixelConstantNamesA_iSize + 2;
    *(__int64 *)&((fields::BSImagespaceShaderRadialBlurHigh *)obj)->pTechniqueName = (__int64)str_BSImagespaceShaderRadialBlurHigh;
    *(__int64 *)&((fields::BSImagespaceShaderRadialBlurHigh *)obj)->pFXFilename = (__int64)str_ISRadialBlur;
    unsigned int pixelConstantNamesA_iAllocSize = *(int *)&((fields::BSImagespaceShaderRadialBlurHigh *)obj)->PixelConstantNamesA_iAllocSize;
    unsigned int value5 = *(int*)(ptr + 8);
    __int64 value6 = (__int64)&locals;
    __int64 value7 = ptr + 16;
    unsigned int value8 = pixelConstantNamesA_iAllocSize > value3 ? pixelConstantNamesA_iAllocSize : value3;
    locals.first = (__int64)BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    locals.second = ptr;
    BSTArrayBase_SetAllocSize(value7, value6, value5, value8, 8);
    unsigned int value9 = *(int*)(ptr + 8);
    __int64 value10 = (__int64)&locals;
    __int64 value11 = ptr + 16;
    locals.first = (__int64)BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    locals.second = ptr;
    unsigned int addUninitialized = BSTArrayBase_AddUninitialized(value11, value10, value9, 8);
    if (addUninitialized != -1) {
        ptr2 = *(__int64*)ptr + ((__int64)addUninitialized << 3);
        if (ptr2 != 0) {
            *(__int64*)ptr2 = (__int64)str_Params;
        }
    }
    unsigned int value13 = *(int*)(ptr + 8);
    __int64 value14 = (__int64)&locals;
    __int64 value15 = ptr + 16;
    locals.first = (__int64)BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    locals.second = ptr;
    unsigned int addUninitialized2 = BSTArrayBase_AddUninitialized(value15, value14, value13, 8);
    if (addUninitialized2 != -1) {
        ptr3 = *(__int64*)ptr + ((__int64)addUninitialized2 << 3);
        if (ptr3 != 0) {
            *(__int64*)ptr3 = (__int64)str_Center;
        }
    }
    __int64 ptr4 = obj + 528;
    __int64 value17 = (__int64)&locals;
    unsigned int value18 = *(int*)(ptr4 + 8);
    __int64 value19 = ptr4 + 16;
    locals.first = (__int64)BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    locals.second = ptr4;
    unsigned int addUninitialized3 = BSTArrayBase_AddUninitialized(value19, value17, value18, 8);
    if (addUninitialized3 != -1) {
        ptr5 = *(__int64*)ptr4 + ((__int64)addUninitialized3 << 3);
        if (ptr5 != 0) {
            *(__int64*)ptr5 = (__int64)str_Image;
        }
    }
    BSImagespaceShader_Initialize(obj);
    return obj;
}
}   // namespace ns_BSImagespaceShaderRadialBlurHigh_ctor

// @f4 0x1427f5ea0  bsshader/shaders/BSImagespaceShaderRadialBlur.h:61
namespace ns_BSImagespaceShaderRadialBlurMedium_ctor {
extern unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern unsigned char str_Params[];
extern unsigned char str_Image[];
extern unsigned char str_ISRadialBlur[];
extern unsigned char str_Center[];
extern unsigned char BSImagespaceShaderRadialBlurMedium_vftable_NiRefObject[];
extern unsigned char BSImagespaceShaderRadialBlurMedium_vftable_BSReloadShaderI[];
extern unsigned char BSImagespaceShaderRadialBlurMedium_vftable[];
extern unsigned char str_ISRadialBlurMedium[];
extern unsigned char str_BSImagespaceShaderRadialBlurMedium[];
int BSTArrayBase_AddUninitialized(__int64, __int64, int, int);
void BSTArrayBase_SetAllocSize(__int64, __int64, int, int, int);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(__int64, int);
void BSImagespaceShader_ctor(__int64, __int64);
void BSImagespaceShader_Initialize(__int64);

__int64 BSImagespaceShaderRadialBlurMedium_ctor(__int64 obj)
{
    struct Locals {
        __int64 first;
        __int64 second;
    } locals;
    __int64 ptr2;
    __int64 ptr3;
    __int64 ptr5;
    BSImagespaceShader_ctor(obj, (__int64)str_ISRadialBlurMedium);
    __int64 value = obj + 344;
    *(__int64*)obj = (__int64)BSImagespaceShaderRadialBlurMedium_vftable_NiRefObject;
    *(__int64*)(obj + 0x10) = (__int64)BSImagespaceShaderRadialBlurMedium_vftable_BSReloadShaderI;
    *(__int64*)(obj + 0x118) = (__int64)BSImagespaceShaderRadialBlurMedium_vftable;
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(value, 2);
    unsigned int pixelConstantNamesA_iSize = *(int *)&((fields::BSImagespaceShaderRadialBlurMedium *)obj)->PixelConstantNamesA_iSize;
    __int64 ptr = obj + 504;
    unsigned int value3 = pixelConstantNamesA_iSize + 2;
    *(__int64 *)&((fields::BSImagespaceShaderRadialBlurMedium *)obj)->pTechniqueName = (__int64)str_BSImagespaceShaderRadialBlurMedium;
    *(__int64 *)&((fields::BSImagespaceShaderRadialBlurMedium *)obj)->pFXFilename = (__int64)str_ISRadialBlur;
    unsigned int pixelConstantNamesA_iAllocSize = *(int *)&((fields::BSImagespaceShaderRadialBlurMedium *)obj)->PixelConstantNamesA_iAllocSize;
    unsigned int value5 = *(int*)(ptr + 8);
    __int64 value6 = (__int64)&locals;
    __int64 value7 = ptr + 16;
    unsigned int value8 = pixelConstantNamesA_iAllocSize > value3 ? pixelConstantNamesA_iAllocSize : value3;
    locals.first = (__int64)BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    locals.second = ptr;
    BSTArrayBase_SetAllocSize(value7, value6, value5, value8, 8);
    unsigned int value9 = *(int*)(ptr + 8);
    __int64 value10 = (__int64)&locals;
    __int64 value11 = ptr + 16;
    locals.first = (__int64)BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    locals.second = ptr;
    unsigned int addUninitialized = BSTArrayBase_AddUninitialized(value11, value10, value9, 8);
    if (addUninitialized != -1) {
        ptr2 = *(__int64*)ptr + ((__int64)addUninitialized << 3);
        if (ptr2 != 0) {
            *(__int64*)ptr2 = (__int64)str_Params;
        }
    }
    unsigned int value13 = *(int*)(ptr + 8);
    __int64 value14 = (__int64)&locals;
    __int64 value15 = ptr + 16;
    locals.first = (__int64)BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    locals.second = ptr;
    unsigned int addUninitialized2 = BSTArrayBase_AddUninitialized(value15, value14, value13, 8);
    if (addUninitialized2 != -1) {
        ptr3 = *(__int64*)ptr + ((__int64)addUninitialized2 << 3);
        if (ptr3 != 0) {
            *(__int64*)ptr3 = (__int64)str_Center;
        }
    }
    __int64 ptr4 = obj + 528;
    __int64 value17 = (__int64)&locals;
    unsigned int value18 = *(int*)(ptr4 + 8);
    __int64 value19 = ptr4 + 16;
    locals.first = (__int64)BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    locals.second = ptr4;
    unsigned int addUninitialized3 = BSTArrayBase_AddUninitialized(value19, value17, value18, 8);
    if (addUninitialized3 != -1) {
        ptr5 = *(__int64*)ptr4 + ((__int64)addUninitialized3 << 3);
        if (ptr5 != 0) {
            *(__int64*)ptr5 = (__int64)str_Image;
        }
    }
    BSImagespaceShader_Initialize(obj);
    return obj;
}
}   // namespace ns_BSImagespaceShaderRadialBlurMedium_ctor

// @f4 0x1427f6360  bsshader/shaders/BSImagespaceShaderRainSplash.h:118
namespace ns_BSImagespaceShaderRainSplashDraw_ctor {
extern const char str_RainSplashDraw[], str_BSImagespaceShaderRainSplashDraw[], str_SideVecView[], str_SplashSize[], str_Splash[], str_Illuminance[], str_Image[];


class __declspec(novtable) BSReloadShaderI {
public:
    virtual void Reload();

private:
    unsigned char storage[0x100];
};

class __declspec(novtable) ImageSpaceEffect {
public:
    virtual void ApplyEffect();

private:
    unsigned char storage[0x38];
};

void BSTArrayBase_SetAllocSize(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor&, uint32_t,
                   uint32_t, uint32_t) throw();

struct ShaderParameterNames {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase entries;

    void Add(const char* name) {
        const uint32_t capacity = allocator.capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocate(&allocator);
        const uint32_t index = entries.AddUninitialized(allocate, capacity, sizeof(const char*));
        if (index == uint32_t(-1)) {
            return;
        }
        const char** slot = static_cast<const char**>(allocator.data) + index;
        if (slot) {
            *slot = name;
        }
    }
};

struct ImageSpaceParameters {
    unsigned char storage[0x18];
};

class __declspec(novtable) BSShader : public NiRefObject, public BSReloadShaderI {};

class __declspec(novtable) BSImagespaceShader_ctor_ : public BSShader, public ImageSpaceEffect {
public:
    BSImagespaceShader_ctor_(const char* name) throw();

protected:
    ImageSpaceParameters vertexParameters;
    ImageSpaceParameters pixelParameters;
    unsigned char parameterState[0x40];
    const char* vertexProgram;
    const char* pixelProgram;
    uint32_t shaderVariant;
    unsigned char shaderMetadata[4];
    ShaderParameterNames vertexConstants;
    ShaderParameterNames pixelConstants;
    ShaderParameterNames pixelSamplers;
    ShaderParameterNames vertexSamplers;
};

class BSImagespaceShaderRainSplashDraw : public BSImagespaceShader_ctor_ { // src: named vtables
public:
    BSImagespaceShaderRainSplashDraw() throw();
    virtual void ApplyShader();
    virtual void Reload();
    virtual void ApplyEffect();
};

void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(ImageSpaceParameters*, uint32_t) throw();
void BSImagespaceShader_Initialize(BSImagespaceShader_ctor_*) throw();

BSImagespaceShaderRainSplashDraw::BSImagespaceShaderRainSplashDraw() throw()
    : BSImagespaceShader_ctor_(str_RainSplashDraw)
{
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&vertexParameters, 2);
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&pixelParameters, 2);
    pixelProgram = str_RainSplashDraw;
    vertexProgram = str_BSImagespaceShaderRainSplashDraw;
    ShaderParameterNames& pixelNames = pixelConstants;
    {
        uint32_t requested = pixelConstants.entries.size;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(&pixelNames.allocator);
        const uint32_t capacity = pixelConstants.allocator.capacity;
        if (capacity > requested)
            requested = capacity;
        BSTArrayBase_SetAllocSize(&pixelNames.entries, reserve, pixelNames.allocator.capacity, requested, sizeof(const char*));
    }
    ShaderParameterNames& vertexNames = vertexConstants;
    {
        uint32_t requested = vertexConstants.entries.size;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(&vertexNames.allocator);
        const uint32_t capacity = vertexConstants.allocator.capacity;
        requested += 2;
        if (capacity > requested)
            requested = capacity;
        BSTArrayBase_SetAllocSize(&vertexNames.entries, reserve, vertexNames.allocator.capacity, requested, sizeof(const char*));
    }
    vertexNames.Add(str_SideVecView);
    vertexNames.Add(str_SplashSize);
    vertexSamplers.Add(str_Splash);
    vertexSamplers.Add(str_Illuminance);
    pixelSamplers.Add(str_Image);
    shaderVariant = 1;
    BSImagespaceShader_Initialize(this);
}
}   // namespace ns_BSImagespaceShaderRainSplashDraw_ctor

// @f4 0x1427f6900  bsshader/shaders/bsimagespaceshadersaoblur.h:31
namespace ns_BSImagespaceShaderSAOBlurH_ctor {
struct StringArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct SubObject {
    uint64_t field_00;
};

struct BSImagespaceShaderSAOBlurH {
    void* vtable;
    uint64_t field_08;
    void* vtable_10;
    uint8_t field_18[0x100];
    void* vtable_118;
    uint8_t field_120[0x38];
    SubObject pTextures;
    uint8_t field_160[0x68];
    const char* pTechniqueName;
    const char* pFXFilename;
    uint32_t uiVersion;
    uint8_t ucMinTempRegisters;
    uint8_t field_1dd[0x1b];
    StringArray PixelConstantNamesA;
    StringArray TextureNamesA;
};

extern char BSImagespaceShaderSAOBlurH_vftable_NiRefObject;
extern char BSImagespaceShaderSAOBlurH_vftable_BSReloadShaderI;
extern char BSImagespaceShaderSAOBlurH_vftable;

void BSImagespaceShader_ctor(BSImagespaceShaderSAOBlurH* object, const char* name);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(SubObject* object, int value);
void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity, uint32_t minimum, uint32_t itemSize);
void BSImagespaceShader_Initialize(BSImagespaceShaderSAOBlurH* object);

static inline void AppendString(StringArray* array, const char* text)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        const char** slot = static_cast<const char**>(array->allocator.data) + index;
        if (slot)
            *slot = text;
    }
}

static inline void Reserve(StringArray* array, uint32_t minimum)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    BSTArrayBase_SetAllocSize(&array->base, &functor, array->allocator.capacity, minimum, 8);
}

// Constructs an effect object: base constructor, vtables, names and two string arrays.
BSImagespaceShaderSAOBlurH* BSImagespaceShaderSAOBlurH_ctor(BSImagespaceShaderSAOBlurH* object)
{
    BSImagespaceShader_ctor(object, "ISSAOBlurH");
    object->vtable = &BSImagespaceShaderSAOBlurH_vftable_NiRefObject;
    object->vtable_10 = &BSImagespaceShaderSAOBlurH_vftable_BSReloadShaderI;
    object->vtable_118 = &BSImagespaceShaderSAOBlurH_vftable;
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&object->pTextures, 2);
    object->pTechniqueName = "BSImagespaceShaderSAOBlurH";
    object->pFXFilename = "ISSAOBlur";
    uint32_t minimum = object->PixelConstantNamesA.base.size + 1;
    if (object->PixelConstantNamesA.allocator.capacity > minimum)
        minimum = object->PixelConstantNamesA.allocator.capacity;
    Reserve(&object->PixelConstantNamesA, minimum);

    AppendString(&object->PixelConstantNamesA, "g_ScreenInfos");
    AppendString(&object->TextureNamesA, "source");
    object->ucMinTempRegisters = 4;
    object->uiVersion = 1;
    BSImagespaceShader_Initialize(object);
    return object;
}
}   // namespace ns_BSImagespaceShaderSAOBlurH_ctor

// @f4 0x1427f7cc0  bsshader/shaders/BSImagespaceShaderSAORawAOEditor.h:33
namespace ns_BSImagespaceShaderSAORawAOEditor_ctor {

class __declspec(novtable) BSReloadShaderI {
public:
    virtual void Reload();

private:
    unsigned char storage[0x100];
};

class __declspec(novtable) ImageSpaceEffect {
public:
    virtual void ApplyEffect();

private:
    unsigned char storage[0x38];
};

void BSTArrayBase_SetAllocSize(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor&, uint32_t,
                   uint32_t, uint32_t) throw();

struct ShaderParameterNames {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase entries;

    void Add(const char* name) {
        const uint32_t capacity = allocator.capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocate(&allocator);
        const uint32_t index = entries.AddUninitialized(allocate, capacity, sizeof(const char*));
        if (index == uint32_t(-1)) {
            return;
        }
        const char** slot = static_cast<const char**>(allocator.data) + index;
        if (slot) {
            *slot = name;
        }
    }
};

struct ImageSpaceParameters {
    unsigned char storage[0x70];
};

class __declspec(novtable) BSShader : public NiRefObject, public BSReloadShaderI {};

class __declspec(novtable) BSImagespaceShader_ctor_ : public BSShader, public ImageSpaceEffect {
public:
    BSImagespaceShader_ctor_(const char* name) throw();

protected:
    ImageSpaceParameters parameters;
    const char* vertexProgram;
    const char* pixelProgram;
    uint32_t shaderVariant;
    unsigned char effectVariant;
    unsigned char shaderMetadata[0x1b];
    ShaderParameterNames constants;
    ShaderParameterNames samplers;
};

// src: RTTI vtables for BSImagespaceShaderSAORawAOEditor.
class BSImagespaceShaderSAORawAOEditor : public BSImagespaceShader_ctor_ {
public:
    BSImagespaceShaderSAORawAOEditor() throw();
    virtual void ApplyShader();
    virtual void Reload();
    virtual void ApplyEffect();
};

void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(ImageSpaceParameters*, uint32_t) throw();
void BSImagespaceShader_Initialize(BSImagespaceShader_ctor_*) throw();

extern const char str_ISSAORawAOEditor[];
extern const char str_BSImagespaceShaderSAORawAOEditor[];
extern const char str_ISSAORawAO[];
extern const char str_g_ProjInfos[];
extern const char str_g_SSAOInfos[];
extern const char str_g_ScreenInfos[];
extern const char str_g_movement_base_toggle[];
extern const char str_CS_Z_Buffer[];
extern const char str_Normals[];

BSImagespaceShaderSAORawAOEditor::BSImagespaceShaderSAORawAOEditor() throw()
    : BSImagespaceShader_ctor_(str_ISSAORawAOEditor)
{
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&parameters, 3);
    uint32_t requested = constants.entries.size;
    vertexProgram = str_BSImagespaceShaderSAORawAOEditor;
    ShaderParameterNames& names = constants;
    pixelProgram = str_ISSAORawAO;
    const uint32_t capacity = constants.allocator.capacity;
    requested += 4;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(&names.allocator);
        if (capacity > requested)
            requested = capacity;
        BSTArrayBase_SetAllocSize(&names.entries, reserve, names.allocator.capacity, requested, sizeof(const char*));
    }
    names.Add(str_g_ProjInfos);
    names.Add(str_g_SSAOInfos);
    names.Add(str_g_ScreenInfos);
    names.Add(str_g_movement_base_toggle);
    samplers.Add(str_CS_Z_Buffer);
    samplers.Add(str_Normals);
    shaderVariant = 1;
    BSImagespaceShader_Initialize(this);
}
}   // namespace ns_BSImagespaceShaderSAORawAOEditor_ctor

// @f4 0x1427f8210  bsshader/shaders/BSImagespaceShaderSSLRPrepass.h:64
namespace ns_BSImagespaceShaderSSLRPrepass_ctor {

class __declspec(novtable) BSReloadShaderI {
public:
    virtual void Reload();

private:
    unsigned char storage[0x100];
};

class __declspec(novtable) ImageSpaceEffect {
public:
    virtual void ApplyEffect();

private:
    unsigned char storage[0x38];
};

void BSTArrayBase_SetAllocSize(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor&, uint32_t,
                   uint32_t, uint32_t) throw();

struct ShaderParameterNames {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase entries;

    void Add(const char* name) {
        const uint32_t capacity = allocator.capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocate(&allocator);
        const uint32_t index = entries.AddUninitialized(allocate, capacity, sizeof(const char*));
        if (index == uint32_t(-1)) {
            return;
        }
        const char** slot = static_cast<const char**>(allocator.data) + index;
        if (slot) {
            *slot = name;
        }
    }
};

struct ImageSpaceParameters {
    unsigned char storage[0x18];
};

class __declspec(novtable) BSShader : public NiRefObject, public BSReloadShaderI {};

class __declspec(novtable) BSImagespaceShader_ctor_ : public BSShader, public ImageSpaceEffect {
public:
    BSImagespaceShader_ctor_(const char* name) throw();

protected:
    ImageSpaceParameters vertexParameters;
    ImageSpaceParameters pixelParameters;
    unsigned char parameterState[0x40];
    const char* vertexProgram;
    const char* pixelProgram;
    uint32_t shaderVariant;
    unsigned char effectVariant;
    unsigned char shaderMetadata[3];
    ShaderParameterNames vertexConstants;
    ShaderParameterNames pixelConstants;
    ShaderParameterNames pixelSamplers;
    ShaderParameterNames vertexSamplers;
};

class BSImagespaceShaderSSLRPrepass : public BSImagespaceShader_ctor_ { // src: named vtables
public:
    BSImagespaceShaderSSLRPrepass() throw();
    virtual void ApplyShader();
    virtual void Reload();
    virtual void ApplyEffect();
};

void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(ImageSpaceParameters*, uint32_t) throw();
void BSImagespaceShader_Initialize(BSImagespaceShader_ctor_*) throw();

BSImagespaceShaderSSLRPrepass::BSImagespaceShaderSSLRPrepass() throw()
    : BSImagespaceShader_ctor_("ISSSLRPrepass")
{
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&vertexParameters, 3);
    pixelProgram = "ISSSLRPrepass";
    vertexProgram = "BSImagespaceShaderSSLRPrepass";
    pixelSamplers.Add("DepthSampler");
    pixelSamplers.Add("NormalSampler");
    pixelSamplers.Add("SSRMaskR_CubeMapG_EnvMapScaleBSampler");
    ShaderParameterNames& names = pixelConstants;
    uint32_t requested = pixelConstants.entries.size;
    const uint32_t capacity = pixelConstants.allocator.capacity;
    requested += 3;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(&names.allocator);
        if (capacity > requested)
            requested = capacity;
        BSTArrayBase_SetAllocSize(&names.entries, reserve, names.allocator.capacity, requested, sizeof(const char*));
    }
    names.Add("ViewportSize");
    names.Add("SSLRParams0");
    names.Add("SSLRParams1");
    shaderVariant = 0;
    BSImagespaceShader_Initialize(this);
}
}   // namespace ns_BSImagespaceShaderSSLRPrepass_ctor

// @f4 0x1427f8480  bsshader/shaders/BSImagespaceShaderSSLRRaytracing.h:61
namespace ns_BSImagespaceShaderSSLRRaytracing_ctor {

class __declspec(novtable) BSReloadShaderI {
public:
    virtual void Reload();

private:
    unsigned char storage[0x100];
};

class __declspec(novtable) ImageSpaceEffect {
public:
    virtual void ApplyEffect();

private:
    unsigned char storage[0x38];
};

void BSTArrayBase_SetAllocSize(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor&, uint32_t,
                   uint32_t, uint32_t) throw();

struct ShaderParameterNames {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase entries;

    void Add(const char* name) {
        const uint32_t capacity = allocator.capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocate(&allocator);
        const uint32_t index = entries.AddUninitialized(allocate, capacity, sizeof(const char*));
        if (index == uint32_t(-1)) {
            return;
        }
        const char** slot = static_cast<const char**>(allocator.data) + index;
        if (slot) {
            *slot = name;
        }
    }
};

struct ImageSpaceParameters {
    unsigned char storage[0x18];
};

class __declspec(novtable) BSShader : public NiRefObject, public BSReloadShaderI {};

class __declspec(novtable) BSImagespaceShader_ctor_ : public BSShader, public ImageSpaceEffect {
public:
    BSImagespaceShader_ctor_(const char* name) throw();

protected:
    ImageSpaceParameters vertexParameters;
    ImageSpaceParameters pixelParameters;
    unsigned char parameterState[0x40];
    const char* vertexProgram;
    const char* pixelProgram;
    uint32_t shaderVariant;
    unsigned char effectVariant;
    unsigned char shaderMetadata[3];
    ShaderParameterNames vertexConstants;
    ShaderParameterNames pixelConstants;
    ShaderParameterNames pixelSamplers;
    ShaderParameterNames vertexSamplers;
};

class BSImagespaceShaderSSLRRaytracing : public BSImagespaceShader_ctor_ { // src: named vtables
public:
    BSImagespaceShaderSSLRRaytracing() throw();
    virtual void ApplyShader();
    virtual void Reload();
    virtual void ApplyEffect();
};

void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(ImageSpaceParameters*, uint32_t) throw();
void BSImagespaceShader_Initialize(BSImagespaceShader_ctor_*) throw();

extern const char str_ISSSLRRaytracing[], str_BSImagespaceShaderSSLRRaytracing[];
extern const char str_DepthSampler[], str_SSRRaySampler[], str_SSRDepthSampler[], str_ColorSampler[];
extern const char str_ViewportSize[], str_SSLRParams0[], str_SSLRParams1[];

BSImagespaceShaderSSLRRaytracing::BSImagespaceShaderSSLRRaytracing() throw()
    : BSImagespaceShader_ctor_(str_ISSSLRRaytracing)
{
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&vertexParameters, 4);
    pixelProgram = str_ISSSLRRaytracing;
    vertexProgram = str_BSImagespaceShaderSSLRRaytracing;
    pixelSamplers.Add(str_DepthSampler);
    pixelSamplers.Add(str_SSRRaySampler);
    pixelSamplers.Add(str_SSRDepthSampler);
    pixelSamplers.Add(str_ColorSampler);
    ShaderParameterNames& names = pixelConstants;
    uint32_t requested = pixelConstants.entries.size;
    const uint32_t capacity = pixelConstants.allocator.capacity;
    requested += 3;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(&names.allocator);
        if (capacity > requested)
            requested = capacity;
        BSTArrayBase_SetAllocSize(&names.entries, reserve, names.allocator.capacity, requested, sizeof(const char*));
    }
    names.Add(str_ViewportSize);
    names.Add(str_SSLRParams0);
    names.Add(str_SSLRParams1);
    shaderVariant = 0;
    BSImagespaceShader_Initialize(this);
}
}   // namespace ns_BSImagespaceShaderSSLRRaytracing_ctor

// @f4 0x1427f8720  bsshader/shaders/BSImagespaceShaderSunbeams.h:30
namespace ns_BSImagespaceShaderSunbeams_ctor {

class __declspec(novtable) BSReloadShaderI {
public:
    virtual void Reload();

private:
    unsigned char storage[0x100];
};

class __declspec(novtable) ImageSpaceEffect {
public:
    virtual void ApplyEffect();

private:
    unsigned char storage[0x38];
};

void BSTArrayBase_SetAllocSize(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor&, uint32_t,
                   uint32_t, uint32_t) throw();

struct ShaderParameterNames {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase entries;

    void Add(const char* name) {
        const uint32_t capacity = allocator.capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocate(&allocator);
        const uint32_t index = entries.AddUninitialized(allocate, capacity, sizeof(const char*));
        if (index == uint32_t(-1)) {
            return;
        }
        const char** slot = static_cast<const char**>(allocator.data) + index;
        if (slot) {
            *slot = name;
        }
    }
};

struct ImageSpaceParameters {
    unsigned char storage[0x18];
};

class __declspec(novtable) BSShader : public NiRefObject, public BSReloadShaderI {};

class __declspec(novtable) BSImagespaceShader_ctor_ : public BSShader, public ImageSpaceEffect {
public:
    BSImagespaceShader_ctor_(const char* name) throw();

protected:
    ImageSpaceParameters vertexParameters;
    ImageSpaceParameters pixelParameters;
    unsigned char parameterState[0x40];
    const char* vertexProgram;
    const char* pixelProgram;
    uint32_t shaderVariant;
    unsigned char effectVariant;
    unsigned char shaderMetadata[3];
    ShaderParameterNames vertexConstants;
    ShaderParameterNames pixelConstants;
    ShaderParameterNames pixelSamplers;
    ShaderParameterNames vertexSamplers;
};

class BSImagespaceShaderSunbeams : public BSImagespaceShader_ctor_ { // src: named vtables
public:
    BSImagespaceShaderSunbeams() throw();
    virtual void ApplyShader();
    virtual void Reload();
    virtual void ApplyEffect();
};

void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(ImageSpaceParameters*, uint32_t) throw();
void BSImagespaceShader_Initialize(BSImagespaceShader_ctor_*) throw();

BSImagespaceShaderSunbeams::BSImagespaceShaderSunbeams() throw()
    : BSImagespaceShader_ctor_("ISSunbeams")
{
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&vertexParameters, 3);
    uint32_t requested = pixelConstants.entries.size;
    pixelProgram = "ISSunbeams";
    ShaderParameterNames& names = pixelConstants;
    vertexProgram = "BSImagespaceShaderSunbeams";
    const uint32_t capacity = pixelConstants.allocator.capacity;
    requested += 1;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(&names.allocator);
        if (capacity > requested)
            requested = capacity;
        BSTArrayBase_SetAllocSize(&names.entries, reserve, names.allocator.capacity, requested, sizeof(const char*));
    }
    names.Add("TexelSize");
    names.Add("CameraParams");
    names.Add("SunParams");
    names.Add("GlareColor");
    pixelSamplers.Add("Image");
    pixelSamplers.Add("Normal");
    effectVariant = 5;
    shaderVariant = 0;
    BSImagespaceShader_Initialize(this);
}
}   // namespace ns_BSImagespaceShaderSunbeams_ctor

// @f4 0x1427f8990  bsshader/shaders/BSImagespaceShaderTemporalAA.h:38
namespace ns_BSImagespaceShaderTemporalAA_ctor {

class __declspec(novtable) BSReloadShaderI {
public:
    virtual void Reload();

private:
    unsigned char storage[0x100];
};

class __declspec(novtable) ImageSpaceEffect {
public:
    virtual void ApplyEffect();

private:
    unsigned char storage[0x38];
};

void BSTArrayBase_SetAllocSize(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor&, uint32_t,
                   uint32_t, uint32_t) throw();

struct ShaderParameterNames {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase entries;

    void Reserve(uint32_t capacity, uint32_t requested) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocate(&allocator);
        uint32_t desiredCapacity = requested;
        if (capacity > requested)
            desiredCapacity = capacity;
        BSTArrayBase_SetAllocSize(&entries, allocate, capacity, desiredCapacity, sizeof(const char*));
    }

    void Add(const char* name) {
        const uint32_t capacity = allocator.capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocate(&allocator);
        const uint32_t index = entries.AddUninitialized(allocate, capacity, sizeof(const char*));
        if (index == uint32_t(-1)) {
            return;
        }
        const char** slot = static_cast<const char**>(allocator.data) + index;
        if (slot) {
            *slot = name;
        }
    }
};

struct ImageSpaceParameters {
    unsigned char storage[0x70];
};

class __declspec(novtable) BSShader : public NiRefObject, public BSReloadShaderI {};

class __declspec(novtable) BSImagespaceShader_ctor_ : public BSShader, public ImageSpaceEffect {
public:
    BSImagespaceShader_ctor_(const char* name) throw();

protected:
    ImageSpaceParameters parameters;
    const char* vertexProgram;
    const char* pixelProgram;
    uint32_t shaderVariant;
    unsigned char effectVariant;
    unsigned char shaderMetadata[0x1b];
    ShaderParameterNames constants;
    ShaderParameterNames samplers;
};


// src: RTTI and the ISTemporalAA program name.
class BSImagespaceShaderTemporalAA : public BSImagespaceShader_ctor_ {
public:
    BSImagespaceShaderTemporalAA() throw();
    virtual void ApplyShader();
    virtual void Reload();
    virtual void ApplyEffect();
};

void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(ImageSpaceParameters*, uint32_t) throw();
void BSImagespaceShader_Initialize(BSImagespaceShader_ctor_*) throw();

BSImagespaceShaderTemporalAA::BSImagespaceShaderTemporalAA() throw()
    : BSImagespaceShader_ctor_("ISTemporalAA")
{
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&parameters, 7);
    uint32_t requested = constants.entries.size;
    pixelProgram = "ISTemporalAA";
    ShaderParameterNames& names = constants;
    vertexProgram = "BSImagespaceShaderTemporalAA";
    const uint32_t capacity = constants.allocator.capacity;
    requested += 7;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(&names.allocator);
        if (capacity > requested)
            requested = capacity;
        BSTArrayBase_SetAllocSize(&names.entries, reserve, names.allocator.capacity, requested, sizeof(const char*));
    }
    names.Add("InverseSize_MaxUV");
    names.Add("UVOffset_SampleWeight8_Zero");
    names.Add("SampleWeights0123");
    names.Add("SampleWeights4567");
    names.Add("LowFrequency_HighFrequency_Sharpen_Overlay");
    names.Add("PreviousInverseSize_PreviousMaxUV");
    samplers.Add("source");
    samplers.Add("accumulationBuffer");
    samplers.Add("motionBuffer");
    samplers.Add("depthBuffer");
    samplers.Add("effectMask");
    effectVariant = 4;
    shaderVariant = 1;
    BSImagespaceShader_Initialize(this);
}
}   // namespace ns_BSImagespaceShaderTemporalAA_ctor

// @f4 0x1427f90c0  bsshader/shaders/BSImagespaceShaderTemporalAAPipboy.h:65
namespace ns_BSImagespaceShaderTemporalAAPowerArmorPipboy_ctor {
// src: Reasoned from the heap allocator, size, and string entries.
class ShaderNameArray {
public:
    BSTArrayHeapAllocator heap;
    BSTArrayBase entries;

    void Reserve(uint32_t count);
    void PushBack(const char* const& name);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity,
                   uint32_t count, uint32_t itemSize);

inline void ShaderNameArray::Reserve(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&heap);
    BSTArrayBase_SetAllocSize(entries, allocator, heap.capacity, count, sizeof(const char*));
}

inline void ShaderNameArray::PushBack(const char* const& name)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&heap);
    uint32_t index = entries.AddUninitialized(allocator, heap.capacity, sizeof(const char*));
    if (index != UINT32_MAX) {
        new (static_cast<const char**>(heap.data) + index) const char*(name);
    }
}

// src: RTTI
class BSImagespaceShaderTemporalAAPowerArmorPipboy {
public:
    BSImagespaceShaderTemporalAAPowerArmorPipboy* BSImagespaceShaderTemporalAAPowerArmorPipboy_ctor();

    const void* shaderVtable;
    uint32_t m_uiRefCount;
    uint32_t unknown00C;
    const void* reloadShaderVtable;
    uint64_t unknown018;
    uint64_t unknown020;
    uint64_t unknown028;
    uint64_t unknown030;
    uint64_t VertexShaderMap_pTerminator;
    uint64_t unknown040;
    uint64_t VertexShaderMap_pTable;
    uint64_t unknown050;
    uint64_t unknown058;
    uint64_t unknown060;
    uint64_t HullShaderMap_pTerminator;
    uint64_t unknown070;
    uint64_t HullShaderMap_pTable;
    uint64_t unknown080;
    uint64_t unknown088;
    uint64_t unknown090;
    uint64_t DomainShaderMap_pTerminator;
    uint64_t unknown0A0;
    uint64_t DomainShaderMap_pTable;
    uint64_t unknown0B0;
    uint64_t unknown0B8;
    uint64_t unknown0C0;
    uint64_t PixelShaderMap_pTerminator;
    uint64_t unknown0D0;
    uint64_t PixelShaderMap_pTable;
    uint64_t unknown0E0;
    uint64_t unknown0E8;
    uint64_t unknown0F0;
    uint64_t ComputeShaderMap_pTerminator;
    uint64_t unknown100;
    uint64_t ComputeShaderMap_pTable;
    uint64_t pFXPFilename;
    const void* effectVtable;
    uint64_t unknown120;
    uint64_t unknown128;
    uint64_t pEffectList_m_pBase;
    uint64_t unknown138;
    uint64_t unknown140;
    uint64_t pEffectParamList_m_pBase;
    uint64_t unknown150;
    uint64_t effectInputs;
    uint64_t pTextures_m_pBase;
    uint64_t unknown168;
    uint64_t unknown170;
    uint64_t pVSTextures_m_pBase;
    uint64_t unknown180;
    uint64_t unknown188;
    uint64_t pEffectInputs_m_pBase;
    uint64_t unknown198;
    uint64_t unknown1A0;
    uint64_t pEffectOutput_m_pBase;
    uint64_t unknown1B0;
    uint64_t unknown1B8;
    uint64_t unknown1C0;

    // src: Reasoned from the shader identifiers and the constant and texture names.
    const char* className;
    const char* techniqueName;
    uint32_t passCount;
    uint8_t shaderVariant;
    uint64_t VertexConstantNamesA_pBuffer;
    uint64_t unknown1E8;
    uint64_t unknown1F0;
    ShaderNameArray constantNames;
    ShaderNameArray textureNames;
};

extern const void* const BSImagespaceShaderTemporalAAPowerArmorPipboy_vftable_NiRefObject[];
extern const void* const BSImagespaceShaderTemporalAAPowerArmorPipboy_vftable_BSReloadShaderI[];
extern const void* const BSImagespaceShaderTemporalAAPowerArmorPipboy_vftable[];

void BSImagespaceShader_ctor(BSImagespaceShaderTemporalAAPowerArmorPipboy* shader, const char* name);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(uint64_t* effectInputs, uint32_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderTemporalAAPowerArmorPipboy* shader);

// src: RTTI and the shader identifiers initialized by the constructor.
BSImagespaceShaderTemporalAAPowerArmorPipboy* BSImagespaceShaderTemporalAAPowerArmorPipboy::BSImagespaceShaderTemporalAAPowerArmorPipboy_ctor()
{
    BSImagespaceShader_ctor(this, "ISTemporalAAPowerArmorPipboy");
    shaderVtable = BSImagespaceShaderTemporalAAPowerArmorPipboy_vftable_NiRefObject;
    reloadShaderVtable = BSImagespaceShaderTemporalAAPowerArmorPipboy_vftable_BSReloadShaderI;
    effectVtable = BSImagespaceShaderTemporalAAPowerArmorPipboy_vftable;
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&effectInputs, 7);

    className = "BSImagespaceShaderTemporalAAPowerArmorPipboy";
    techniqueName = "ISTemporalAA";
    uint32_t constantCount = constantNames.entries.size + 7;
    uint32_t constantCapacity = constantNames.heap.capacity;
    constantNames.Reserve(constantCapacity > constantCount ? constantCapacity : constantCount);
    constantNames.PushBack("InverseSize_MaxUV");
    constantNames.PushBack("UVOffset_SampleWeight8_Zero");
    constantNames.PushBack("SampleWeights0123");
    constantNames.PushBack("SampleWeights4567");
    constantNames.PushBack("LowFrequency_HighFrequency_Sharpen_Overlay");
    constantNames.PushBack("PreviousInverseSize_PreviousMaxUV");

    textureNames.PushBack("source");
    textureNames.PushBack("accumulationBuffer");
    textureNames.PushBack("motionBuffer");
    textureNames.PushBack("depthBuffer");
    textureNames.PushBack("effectMask");

    shaderVariant = 4;
    passCount = 1;
    BSImagespaceShader_Initialize(this);
    return this;
}
}   // namespace ns_BSImagespaceShaderTemporalAAPowerArmorPipboy_ctor

// @f4 0x1427f9750  bsshader/shaders/bsimagespaceshadervls.h:1396
namespace ns_BSImagespaceShaderVLSApplication_ctor {
extern const char str_ISVLSApplication[], str_BSImagespaceShaderVLSApplication[], str_ISVLS[], str_lightcenter[], str_lightcolor0[], str_lightcolor[], str_Image[], str_NoiseLUT[], str_Depth[];


class __declspec(novtable) BSReloadShaderI {
public:
    virtual void Reload();

private:
    unsigned char storage[0x100];
};

class __declspec(novtable) ImageSpaceEffect {
public:
    virtual void ApplyEffect();

private:
    unsigned char storage[0x38];
};

void BSTArrayBase_SetAllocSize(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor&, uint32_t,
                   uint32_t, uint32_t) throw();

struct ShaderParameterNames {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase entries;

    void Add(const char* name) {
        const uint32_t capacity = allocator.capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocate(&allocator);
        const uint32_t index = entries.AddUninitialized(allocate, capacity, sizeof(const char*));
        if (index == uint32_t(-1)) {
            return;
        }
        const char** slot = static_cast<const char**>(allocator.data) + index;
        if (slot) {
            *slot = name;
        }
    }
};

struct ImageSpaceParameters {
    unsigned char storage[0x18];
};

class __declspec(novtable) BSShader : public NiRefObject, public BSReloadShaderI {};

class __declspec(novtable) BSImagespaceShader_ctor_ : public BSShader, public ImageSpaceEffect {
public:
    BSImagespaceShader_ctor_(const char* name) throw();

protected:
    ImageSpaceParameters vertexParameters;
    ImageSpaceParameters pixelParameters;
    unsigned char parameterState[0x40];
    const char* vertexProgram;
    const char* pixelProgram;
    uint32_t shaderVariant;
    unsigned char shaderMetadata[4];
    ShaderParameterNames vertexConstants;
    ShaderParameterNames pixelConstants;
    ShaderParameterNames pixelSamplers;
    ShaderParameterNames vertexSamplers;
};

class BSImagespaceShaderVLSApplication : public BSImagespaceShader_ctor_ { // src: named vtables
public:
    BSImagespaceShaderVLSApplication() throw();
    virtual void ApplyShader();
    virtual void Reload();
    virtual void ApplyEffect();
};

void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(ImageSpaceParameters*, uint32_t) throw();
void BSImagespaceShader_Initialize(BSImagespaceShader_ctor_*) throw();

BSImagespaceShaderVLSApplication::BSImagespaceShaderVLSApplication() throw()
    : BSImagespaceShader_ctor_(str_ISVLSApplication)
{
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&vertexParameters, 4);
    uint32_t requested = pixelConstants.entries.size + 3;
    ShaderParameterNames& names = pixelConstants;
    vertexProgram = str_BSImagespaceShaderVLSApplication;
    pixelProgram = str_ISVLS;
    const uint32_t capacity = pixelConstants.allocator.capacity;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(&names.allocator);
        if (capacity > requested)
            requested = capacity;
        BSTArrayBase_SetAllocSize(&names.entries, reserve, names.allocator.capacity, requested, sizeof(const char*));
    }
    names.Add(str_lightcenter);
    names.Add(str_lightcolor0);
    names.Add(str_lightcolor);
    pixelSamplers.Add(str_Image);
    pixelSamplers.Add(str_NoiseLUT);
    pixelSamplers.Add(str_Depth);
    shaderVariant = 1;
    BSImagespaceShader_Initialize(this);
}
}   // namespace ns_BSImagespaceShaderVLSApplication_ctor

// @f4 0x1427f9b70  bsshader/shaders/bsimagespaceshadervls.h:791
namespace ns_BSImagespaceShaderVLSScatterAccum_ctor {
typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> ShaderNameAllocator;

// Grows the array to at least the requested capacity.
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                   uint32_t desired, uint32_t itemSize);

struct ShaderNameArray
{
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    void Reserve(uint32_t desired)
    {
        ShaderNameAllocator allocator(&heap);
        BSTArrayBase_SetAllocSize(&base, &allocator, heap.capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        ShaderNameAllocator allocator(&heap);
        const uint32_t index = base.AddUninitialized(allocator, heap.capacity, sizeof(const char*));
        if (index != 0xFFFFFFFF)
        {
            typedef const char* ShaderName;
            new (static_cast<const char**>(heap.data) + index) ShaderName(name);
        }
    }
};

struct ShaderBindings
{
    bool initialized;                 // 0x1c0
    const char* typeName;             // 0x1c8
    const char* entryName;            // 0x1d0
    uint32_t inputCount;              // 0x1d8
    uint8_t passFlags;                // 0x1dc
    ShaderNameArray vertexConstants;  // 0x1e0
    ShaderNameArray pixelConstants;   // 0x1f8
    ShaderNameArray textures;         // 0x210
};

struct PassArray;

struct BSImagespaceShaderVLSScatterAccum
{
    void** primaryVtable;   // 0x000
    void* renderState;      // 0x008
    void** shaderVtable;    // 0x010

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    void*& SliceState()
    {
        return *reinterpret_cast<void**>(reinterpret_cast<char*>(this) + 0x240);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings& Bindings()
    {
        return *reinterpret_cast<ShaderBindings*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* BSImagespaceShaderVLSScatterAccum_vftable_NiRefObject[];
extern void* BSImagespaceShaderVLSScatterAccum_vftable_BSReloadShaderI[];
extern void* BSImagespaceShaderVLSScatterAccum_vftable[];

void BSImagespaceShader_ctor(BSImagespaceShaderVLSScatterAccum* shader, const char* program);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderVLSScatterAccum* shader);

inline void ConstructShader(BSImagespaceShaderVLSScatterAccum* shader, const char* name, const char* typeName)
{
    BSImagespaceShader_ctor(shader, name);
    shader->primaryVtable = BSImagespaceShaderVLSScatterAccum_vftable_NiRefObject;
    shader->shaderVtable = BSImagespaceShaderVLSScatterAccum_vftable_BSReloadShaderI;
    shader->EffectVtable() = BSImagespaceShaderVLSScatterAccum_vftable;
    shader->SliceState() = 0;
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&shader->Passes(), 6);
    shader->Bindings().typeName = typeName;
    shader->Bindings().entryName = "ISVLS_ScatterAccum";
}

BSImagespaceShaderVLSScatterAccum* BSImagespaceShaderVLSScatterAccum_ctor(BSImagespaceShaderVLSScatterAccum* shader)
{
    ConstructShader(shader, "ISVLSScatterAccum", "BSImagespaceShaderVLSScatterAccum");

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.base.size + 16;
    ShaderNameArray& constants = bindings.pixelConstants;
    const uint32_t capacity = shader->Bindings().pixelConstants.heap.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("lightcenter");
    constants.Append("lightposition");
    constants.Append("globalvieworigin");
    constants.Append("lightrightdir");
    constants.Append("lightspecularscale");
    constants.Append("lightspotdir");
    constants.Append("vls_numsamples_zfar_znear_zscale");
    constants.Append("localtolights");
    constants.Append("localtolightt");
    constants.Append("localtolightr");
    constants.Append("localtolightq");
    constants.Append("vlsattenuationscaleunknown");
    constants.Append("worldtolights");
    constants.Append("worldtolightt");
    constants.Append("worldtolightr");
    constants.Append("worldtolightq");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");
    textures.Append("ShadowMap");
    textures.Append("Depth");
    textures.Append("scatter");
    textures.Append("scatter_z");

    shader->Bindings().inputCount = 1;
    BSImagespaceShader_Initialize(shader);
    return shader;
}
}   // namespace ns_BSImagespaceShaderVLSScatterAccum_ctor

// @f4 0x1427fa160  bsshader/shaders/bsimagespaceshadervls.h:54
namespace ns_BSImagespaceShaderVLSSliceCoord_ctor {
// Element-count part with the capacity change that keeps at least the current size.
struct NameArrayBase : BSTArrayBase {
    bool BSTArrayBase_SetAllocSize(IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newCapacity, uint32_t itemSize);
};

// Array of constant or texture names.
struct NameArray : BSTArrayHeapAllocator, NameArrayBase {
    void SetCapacity(uint32_t newCapacity)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        BSTArrayBase_SetAllocSize(functor, capacity, newCapacity, sizeof(const char*));
    }
    void PushBack(const char* name)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, currentCapacity, sizeof(const char*));
        if (index != 0xFFFFFFFF)
            new (static_cast<const char**>(data) + index) const char*(name);
    }
};

// Fixed table of shader resource slots with a 16-bit count.
struct ShaderSlotTable {
    void* unk00;
    void** slots;
    uint16_t count;
    uint16_t capacity;
    uint16_t used;
    uint16_t unk16;
    void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(uint16_t newCount);
};

extern const void* BSImagespaceShaderVLSSliceCoord_vftable_NiRefObject[];
extern const void* BSImagespaceShaderVLSSliceCoord_vftable_BSReloadShaderI[];
extern const void* BSImagespaceShaderVLSSliceCoord_vftable[];

class BSShadowFrustumLight;
class BSImagespaceShaderVLSSliceCoord {
public:
    const void* const* vtable;
    uint64_t unk08;
    const void* const* reloadShaderVtable;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t VertexShaderMap_pTerminator;
    uint64_t unk40;
    uint64_t VertexShaderMap_pTable;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t HullShaderMap_pTerminator;
    uint64_t unk70;
    uint64_t HullShaderMap_pTable;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t DomainShaderMap_pTerminator;
    uint64_t unkA0;
    uint64_t DomainShaderMap_pTable;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t PixelShaderMap_pTerminator;
    uint64_t unkD0;
    uint64_t PixelShaderMap_pTable;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t ComputeShaderMap_pTerminator;
    uint64_t unk100;
    uint64_t ComputeShaderMap_pTable;
    uint64_t pFXPFilename;
    const void* const* imageSpaceEffectVtable;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t pEffectList_m_pBase;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t pEffectParamList_m_pBase;
    uint64_t unk150;
    ShaderSlotTable slots;
    uint64_t unk170;
    uint64_t pVSTextures_m_pBase;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t pEffectInputs_m_pBase;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t pEffectOutput_m_pBase;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    const char* shaderName;
    const char* techniqueName;
    uint32_t uiVersion;
    uint32_t unk1DC;
    uint64_t VertexConstantNamesA_pBuffer;
    uint64_t unk1E8;
    uint64_t unk1F0;
    NameArray constants;
    NameArray textures;
    uint64_t VSTextureNamesA_pBuffer;
    uint64_t unk230;
    uint64_t unk238;
    BSShadowFrustumLight* pLight;

    void BSImagespaceShader_Initialize();
    BSImagespaceShaderVLSSliceCoord* BSImagespaceShaderVLSSliceCoord_ctor();
};
void BSImagespaceShader_ctor(BSImagespaceShaderVLSSliceCoord* shader, const char* name);

BSImagespaceShaderVLSSliceCoord* BSImagespaceShaderVLSSliceCoord::BSImagespaceShaderVLSSliceCoord_ctor()
{
    BSImagespaceShader_ctor(this, "ISVLSCoord");
    vtable = BSImagespaceShaderVLSSliceCoord_vftable_NiRefObject;
    reloadShaderVtable = BSImagespaceShaderVLSSliceCoord_vftable_BSReloadShaderI;
    pLight = 0;
    imageSpaceEffectVtable = BSImagespaceShaderVLSSliceCoord_vftable;
    slots.NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(3);
    shaderName = "BSImagespaceShaderVLSSliceCoord";
    techniqueName = "ISVLS_Coord";
    uint32_t count = constants.size + 2;
    constants.SetCapacity(constants.capacity > count ? constants.capacity : count);
    constants.PushBack("islightonscreen_znear_zfar");
    constants.PushBack("lightscreenpos_numslice_numsampperslice");
    textures.PushBack("Image");
    textures.PushBack("Depth");
    uiVersion = 1;
    BSImagespaceShader_Initialize();
    return this;
}
}   // namespace ns_BSImagespaceShaderVLSSliceCoord_ctor

// @f4 0x1427fa6d0  bsshader/shaders/bsimagespaceshadervls.h:353
namespace ns_BSImagespaceShaderVLSSliceScatterRay_ctor {
typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> ShaderNameAllocator;

// Grows the array to at least the requested capacity.
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                   uint32_t desired, uint32_t itemSize);

struct ShaderNameArray
{
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    void Reserve(uint32_t desired)
    {
        ShaderNameAllocator allocator(&heap);
        BSTArrayBase_SetAllocSize(&base, &allocator, heap.capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        ShaderNameAllocator allocator(&heap);
        const uint32_t index = base.AddUninitialized(allocator, heap.capacity, sizeof(const char*));
        if (index != 0xFFFFFFFF)
        {
            typedef const char* ShaderName;
            new (static_cast<const char**>(heap.data) + index) ShaderName(name);
        }
    }
};

struct ShaderBindings
{
    bool initialized;                 // 0x1c0
    const char* typeName;             // 0x1c8
    const char* entryName;            // 0x1d0
    uint32_t inputCount;              // 0x1d8
    uint8_t passFlags;                // 0x1dc
    ShaderNameArray vertexConstants;  // 0x1e0
    ShaderNameArray pixelConstants;   // 0x1f8
    ShaderNameArray textures;         // 0x210
};

struct PassArray;

struct BSImagespaceShaderVLSSliceScatterRay
{
    void** primaryVtable;   // 0x000
    void* renderState;      // 0x008
    void** shaderVtable;    // 0x010

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    void*& SliceState()
    {
        return *reinterpret_cast<void**>(reinterpret_cast<char*>(this) + 0x240);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings& Bindings()
    {
        return *reinterpret_cast<ShaderBindings*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* BSImagespaceShaderVLSSliceScatterRay_vftable_NiRefObject[];
extern void* BSImagespaceShaderVLSSliceScatterRay_vftable_BSReloadShaderI[];
extern void* BSImagespaceShaderVLSSliceScatterRay_vftable[];

void BSImagespaceShader_ctor(BSImagespaceShaderVLSSliceScatterRay* shader, const char* program);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderVLSSliceScatterRay* shader);

inline void ConstructShader(BSImagespaceShaderVLSSliceScatterRay* shader, const char* name, const char* typeName)
{
    BSImagespaceShader_ctor(shader, name);
    shader->primaryVtable = BSImagespaceShaderVLSSliceScatterRay_vftable_NiRefObject;
    shader->shaderVtable = BSImagespaceShaderVLSSliceScatterRay_vftable_BSReloadShaderI;
    shader->EffectVtable() = BSImagespaceShaderVLSSliceScatterRay_vftable;
    shader->SliceState() = 0;
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&shader->Passes(), 6);
    shader->Bindings().typeName = typeName;
    shader->Bindings().entryName = "ISVLS_SliceScatterRay";
}

BSImagespaceShaderVLSSliceScatterRay* BSImagespaceShaderVLSSliceScatterRay_ctor(BSImagespaceShaderVLSSliceScatterRay* shader)
{
    ConstructShader(shader, "ISVLSSliceScatterRay", "BSImagespaceShaderVLSSliceScatterRay");

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.base.size + 16;
    ShaderNameArray& constants = bindings.pixelConstants;
    const uint32_t capacity = shader->Bindings().pixelConstants.heap.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("lightcenter");
    constants.Append("lightposition");
    constants.Append("globalvieworigin");
    constants.Append("lightrightdir");
    constants.Append("lightspecularscale");
    constants.Append("lightspotdir");
    constants.Append("vls_numsamples_zfar_znear_zscale");
    constants.Append("localtolights");
    constants.Append("localtolightt");
    constants.Append("localtolightr");
    constants.Append("localtolightq");
    constants.Append("vlsattenuationscaleunknown");
    constants.Append("worldtolights");
    constants.Append("worldtolightt");
    constants.Append("worldtolightr");
    constants.Append("worldtolightq");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");
    textures.Append("ShadowMap");
    textures.Append("Depth");
    textures.Append("slice_coord");
    textures.Append("slice_camz");

    shader->Bindings().inputCount = 1;
    BSImagespaceShader_Initialize(shader);
    return shader;
}
}   // namespace ns_BSImagespaceShaderVLSSliceScatterRay_ctor

// @f4 0x1427fae80  bsshader/shaders/bsimagespaceshadervls.h:1286
namespace ns_BSImagespaceShaderVLSSpotLight_ctor {
typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> ShaderNameAllocator;

// Grows the array to at least the requested capacity.
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                   uint32_t desired, uint32_t itemSize);

struct ShaderNameArray
{
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    void Reserve(uint32_t desired)
    {
        ShaderNameAllocator allocator(&heap);
        BSTArrayBase_SetAllocSize(&base, &allocator, heap.capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        ShaderNameAllocator allocator(&heap);
        const uint32_t index = base.AddUninitialized(allocator, heap.capacity, sizeof(const char*));
        if (index != 0xFFFFFFFF)
        {
            typedef const char* ShaderName;
            new (static_cast<const char**>(heap.data) + index) ShaderName(name);
        }
    }
};

struct ShaderBindings
{
    bool initialized;                 // 0x1c0
    const char* typeName;             // 0x1c8
    const char* entryName;            // 0x1d0
    uint32_t inputCount;              // 0x1d8
    uint8_t passFlags;                // 0x1dc
    ShaderNameArray vertexConstants;  // 0x1e0
    ShaderNameArray pixelConstants;   // 0x1f8
    ShaderNameArray textures;         // 0x210
};

struct PassArray;

struct BSImagespaceShaderVLSSpotLight
{
    void** primaryVtable;   // 0x000
    void* renderState;      // 0x008
    void** shaderVtable;    // 0x010

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings& Bindings()
    {
        return *reinterpret_cast<ShaderBindings*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* BSImagespaceShaderVLSSpotLight_vftable_NiRefObject[];
extern void* BSImagespaceShaderVLSSpotLight_vftable_BSReloadShaderI[];
extern void* BSImagespaceShaderVLSSpotLight_vftable[];

void BSImagespaceShader_ctor(BSImagespaceShaderVLSSpotLight* shader, const char* program);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderVLSSpotLight* shader);

inline void ConstructShader(BSImagespaceShaderVLSSpotLight* shader, const char* name, const char* typeName)
{
    BSImagespaceShader_ctor(shader, name);
    shader->primaryVtable = BSImagespaceShaderVLSSpotLight_vftable_NiRefObject;
    shader->shaderVtable = BSImagespaceShaderVLSSpotLight_vftable_BSReloadShaderI;
    shader->EffectVtable() = BSImagespaceShaderVLSSpotLight_vftable;
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&shader->Passes(), 4);
    shader->Bindings().typeName = typeName;
    shader->Bindings().entryName = "ISVLS";
}

BSImagespaceShaderVLSSpotLight* BSImagespaceShaderVLSSpotLight_ctor(BSImagespaceShaderVLSSpotLight* shader)
{
    ConstructShader(shader, "ISVLSSpotLight", "BSImagespaceShaderVLSSpotLight");

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.base.size + 16;
    ShaderNameArray& constants = bindings.pixelConstants;
    const uint32_t capacity = shader->Bindings().pixelConstants.heap.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("lightcenter");
    constants.Append("lightposition");
    constants.Append("globalvieworigin");
    constants.Append("lightrightdir");
    constants.Append("lightspecularscale");
    constants.Append("lightspotdir");
    constants.Append("vls_numsamples_zfar_znear_zscale");
    constants.Append("localtolights");
    constants.Append("localtolightt");
    constants.Append("localtolightr");
    constants.Append("localtolightq");
    constants.Append("vlsattenuationscaleunknown");
    constants.Append("worldtolights");
    constants.Append("worldtolightt");
    constants.Append("worldtolightr");
    constants.Append("worldtolightq");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");
    textures.Append("ShadowMap");
    textures.Append("Depth");

    shader->Bindings().inputCount = 2;
    shader->Bindings().passFlags = 0x2f;
    BSImagespaceShader_Initialize(shader);
    return shader;
}
}   // namespace ns_BSImagespaceShaderVLSSpotLight_ctor

// @f4 0x1427fbc50  bsshader/shaders/bsimagespaceshaderwaterdisplacement.h:47
namespace ns_BSImagespaceShaderWaterDisplacementClearSimulation_ctor {
extern "C" void BSImagespaceShader_ctor(void* self, const char* name);
extern "C" void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(void* self, int value);
extern "C" void BSImagespaceShader_Initialize(void* self);

extern "C" void* BSImagespaceShaderWaterDisplacementClearSimulation_vftable_NiRefObject;
extern "C" void* BSImagespaceShaderWaterDisplacementClearSimulation_vftable_BSReloadShaderI;
extern "C" void* BSImagespaceShaderWaterDisplacementClearSimulation_vftable;

struct BSImagespaceShaderWaterDisplacementClearSimulation
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18[0x100];
    uint64_t unk118;
    uint8_t unk120[0x38];
    uint64_t unk158;
    uint8_t unk160[0x68];
    const char* pTechniqueName;
    const char* pFXFilename;
};

extern "C" void* BSImagespaceShaderWaterDisplacementClearSimulation_ctor(BSImagespaceShaderWaterDisplacementClearSimulation* self)
{
    BSImagespaceShader_ctor(self, "ISWaterDisplacementClearSimulation");
    self->unk00 = (uint64_t)&BSImagespaceShaderWaterDisplacementClearSimulation_vftable_NiRefObject;
    self->unk10 = (uint64_t)&BSImagespaceShaderWaterDisplacementClearSimulation_vftable_BSReloadShaderI;
    self->unk118 = (uint64_t)&BSImagespaceShaderWaterDisplacementClearSimulation_vftable;
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&self->unk158, 1);
    self->pTechniqueName = "BSISWaterDisplacementClearSimulation";
    self->pFXFilename = "ISWaterDisplacement";
    BSImagespaceShader_Initialize(self);
    return self;
}
}   // namespace ns_BSImagespaceShaderWaterDisplacementClearSimulation_ctor

// @f4 0x1427fbcd0  bsshader/shaders/bsimagespaceshaderwaterdisplacement.h:267
namespace ns_BSImagespaceShaderWaterDisplacementNormals_ctor {
bool BSTArrayBase_SetAllocSize(BSTArrayBase& array, const BSTArrayBase::IAllocatorFunctor& allocator,
                  uint32_t capacity, uint32_t requestedCapacity, uint32_t itemSize);

// src: PC_PDB_2019 0x1406090a0
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator {
public:
    bool SetAllocSize(uint32_t requestedCapacity)
    {
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        return BSTArrayBase_SetAllocSize(elements, allocator, this->capacity, requestedCapacity, sizeof(T));
    }

    uint32_t GetSize() const
    {
        return elements.size;
    }

    uint32_t GetCapacity() const
    {
        return this->capacity;
    }

    template <class Value>
    uint32_t Add(Value value)
    {
        const uint32_t index = AddUninitialized();
        if (index != UINT32_MAX) {
            ConstructItems(index, 1, value);
        }
        return index;
    }

private:
    uint32_t AddUninitialized()
    {
        const uint32_t capacity = GetCapacity();
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        return elements.AddUninitialized(allocator, capacity, sizeof(T));
    }

    template <class Value>
    void ConstructItems(uint32_t start, uint32_t count, Value value)
    {
        T* item = static_cast<T*>(this->data) + start;
        for (uint32_t index = 0; index < count; ++index) {
            new (item + index) T(value);
        }
    }

    BSTArrayBase elements;
};

// src: RTTI.
class NiRefObject {
public:
    virtual void DeleteThis();

protected:
    uint32_t refCount;
};


namespace BSGraphics {
class VertexShader;
class PixelShader;
class HullShader;
class DomainShader;
class ComputeShader;
}

// src: reasoned layout for the shader technique maps.
template <class Shader>
struct ShaderTechniqueMap {
    struct Entry;
    Entry* entries;
    const Entry* endMarker;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    uint32_t growBy;
    Shader* defaultShader;
    Entry* freeEntries;
};

// src: RTTI.
class BSShader : public NiRefObject, public BSReloadShaderI {
protected:
    uint32_t shaderType;
    const char* shaderFileName;
    ShaderTechniqueMap<BSGraphics::VertexShader> vertexShaders;
    ShaderTechniqueMap<BSGraphics::PixelShader> pixelShaders;
    ShaderTechniqueMap<BSGraphics::HullShader> hullShaders;
    ShaderTechniqueMap<BSGraphics::DomainShader> domainShaders;
    ShaderTechniqueMap<BSGraphics::ComputeShader> computeShaders;
};

// src: RTTI.

template <class T, class Allocator = NiTMallocInterface<T>>
class NiTArray {
public:
    virtual void Free();
    void SetSize(uint32_t size);

protected:
    T* data;
    uint16_t capacity;
    uint16_t size;
    uint16_t filledSize;
    uint16_t growBy;
};


// src: RTTI for the class, reasoned names for the layout members.
class ImageSpaceEffect {
public:
    virtual void Render(BSTriShape* shape, ImageSpaceEffectParam* parameters);

protected:
    class EffectInput;
    bool active;
    NiTArray<ImageSpaceEffect*> effects;
    NiTArray<ImageSpaceEffectParam*> effectParameters;
    NiTArray<ImageSpaceTexture*> textures;
    NiTArray<EffectInput*> effectInputs;
    NiTArray<int*> effectTextureIndices;
    NiTArray<int*> effectTargetIndices;
    ImageSpaceEffectParam* parameters;
    uint32_t inputCount;
    uint32_t targetCount;
};

// src: RTTI for the class, reasoned names for the layout members.
class BSImagespaceShader : public BSShader, public ImageSpaceEffect {
public:
    BSImagespaceShader(const char* shaderName);
    virtual void Render(BSTriShape* shape, ImageSpaceEffectParam* parameters);

protected:
    const char* techniqueName;
    const char* effectName;
    BSGraphics::ComputeShader* computeShader;
    BSTArray<uint32_t> samplerIndices;
    BSTArray<const char*> constantNames;
    BSTArray<const char*> textureNames;
    BSTArray<const char*> unorderedAccessNames;
};

// src: RTTI.
class BSImagespaceShaderWaterDisplacementNormals : public BSImagespaceShader {
public:
    BSImagespaceShaderWaterDisplacementNormals();
};

static_assert(sizeof(BSImagespaceShaderWaterDisplacementNormals) == 0x240, "Shader size");

void BSImagespaceShader_Initialize(BSImagespaceShader* shader);

// src: PC_PDB_2019 0x1427fbcd0
BSImagespaceShaderWaterDisplacementNormals::BSImagespaceShaderWaterDisplacementNormals()
    : BSImagespaceShader("ISWaterDisplacementNormals")
{
    textures.SetSize(2);
    techniqueName = "BSISWaterDisplacementNormals";
    effectName = "ISWaterDisplacement";

    const uint32_t constantCount = constantNames.GetSize() + 6;
    const uint32_t capacity = constantNames.GetCapacity();
    constantNames.SetAllocSize(capacity > constantCount ? capacity : constantCount);
    constantNames.Add("Time");
    constantNames.Add("BlendAmount");
    constantNames.Add("TextureOffset");
    constantNames.Add("fDamp");
    constantNames.Add("RainVars");
    constantNames.Add("WadingVars");
    textureNames.Add("DisplaceMap");

    BSImagespaceShader_Initialize(this);
}
}   // namespace ns_BSImagespaceShaderWaterDisplacementNormals_ctor

// @f4 0x1427fbf70  bsshader/shaders/bsimagespaceshaderwaterdisplacement.h:124
namespace ns_BSImagespaceShaderWaterDisplacementRainRipple_ctor {
struct BSImagespaceShaderWaterDisplacementRainRipple;

struct Member158_Object
{
	char data[0x70];
};

struct BSImagespaceShaderWaterDisplacementRainRipple
{
	void** pVtable;
	char pad08[0x8];
	void** pVtable10;
	char pad18[0x100];
	void** pVtable118;
	char pad120[0x38];
	Member158_Object pTextures;
	char* pTechniqueName;
	char* pFXFilename;
};

extern char str_BSISWaterDisplacementRainRipple[];
extern char str_ISWaterDisplacement[];
extern char str_ISWaterDisplacementRainRipple[];
extern void* BSImagespaceShaderWaterDisplacementRainRipple_vftable_NiRefObject[];
extern void* BSImagespaceShaderWaterDisplacementRainRipple_vftable_BSReloadShaderI[];
extern void* BSImagespaceShaderWaterDisplacementRainRipple_vftable[];
void BSImagespaceShader_ctor(BSImagespaceShaderWaterDisplacementRainRipple*, void*);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(void*, unsigned int);
void BSImagespaceShader_Initialize(BSImagespaceShaderWaterDisplacementRainRipple*);

BSImagespaceShaderWaterDisplacementRainRipple* BSImagespaceShaderWaterDisplacementRainRipple_ctor(BSImagespaceShaderWaterDisplacementRainRipple* apThis)
{
	BSImagespaceShader_ctor(apThis, str_ISWaterDisplacementRainRipple);
	apThis->pVtable = BSImagespaceShaderWaterDisplacementRainRipple_vftable_NiRefObject;
	apThis->pVtable10 = BSImagespaceShaderWaterDisplacementRainRipple_vftable_BSReloadShaderI;
	apThis->pVtable118 = BSImagespaceShaderWaterDisplacementRainRipple_vftable;
	NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&apThis->pTextures, 1);
	apThis->pTechniqueName = str_BSISWaterDisplacementRainRipple;
	apThis->pFXFilename = str_ISWaterDisplacement;
	BSImagespaceShader_Initialize(apThis);
	return apThis;
}
}   // namespace ns_BSImagespaceShaderWaterDisplacementRainRipple_ctor

// @f4 0x1427fbff0  bsshader/shaders/bsimagespaceshaderwaterdisplacement.h:69
namespace ns_BSImagespaceShaderWaterDisplacementTexOffset_ctor {
bool BSTArrayBase_SetAllocSize(BSTArrayBase& array, const BSTArrayBase::IAllocatorFunctor& allocator,
                  uint32_t capacity, uint32_t requestedCapacity, uint32_t itemSize);

// src: PC_PDB_2019 0x1406090a0
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator {
public:
    bool SetAllocSize(uint32_t requestedCapacity)
    {
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        return BSTArrayBase_SetAllocSize(elements, allocator, this->capacity, requestedCapacity, sizeof(T));
    }

    uint32_t GetSize() const
    {
        return elements.size;
    }

    uint32_t GetCapacity() const
    {
        return this->capacity;
    }

    template <class Value>
    uint32_t Add(Value value)
    {
        const uint32_t index = AddUninitialized();
        if (index != UINT32_MAX) {
            ConstructItems(index, 1, value);
        }
        return index;
    }

private:
    uint32_t AddUninitialized()
    {
        const uint32_t capacity = GetCapacity();
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        return elements.AddUninitialized(allocator, capacity, sizeof(T));
    }

    template <class Value>
    void ConstructItems(uint32_t start, uint32_t count, Value value)
    {
        T* item = static_cast<T*>(this->data) + start;
        for (uint32_t index = 0; index < count; ++index) {
            new (item + index) T(value);
        }
    }

    BSTArrayBase elements;
};

// src: RTTI.
class NiRefObject {
public:
    virtual void DeleteThis();

protected:
    uint32_t refCount;
};


namespace BSGraphics {
class VertexShader;
class PixelShader;
class HullShader;
class DomainShader;
class ComputeShader;
}

// src: reasoned layout for the shader technique maps.
template <class Shader>
struct ShaderTechniqueMap {
    struct Entry;
    Entry* entries;
    const Entry* endMarker;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    uint32_t growBy;
    Shader* defaultShader;
    Entry* freeEntries;
};

// src: RTTI.
class BSShader : public NiRefObject, public BSReloadShaderI {
protected:
    uint32_t shaderType;
    const char* shaderFileName;
    ShaderTechniqueMap<BSGraphics::VertexShader> vertexShaders;
    ShaderTechniqueMap<BSGraphics::PixelShader> pixelShaders;
    ShaderTechniqueMap<BSGraphics::HullShader> hullShaders;
    ShaderTechniqueMap<BSGraphics::DomainShader> domainShaders;
    ShaderTechniqueMap<BSGraphics::ComputeShader> computeShaders;
};

// src: RTTI.
template <class T>
class NiTMallocInterface;

template <class T, class Allocator = NiTMallocInterface<T>>
class NiTArray {
public:
    virtual void Free();
    void SetSize(uint32_t size);

protected:
    T* data;
    uint16_t capacity;
    uint16_t size;
    uint16_t filledSize;
    uint16_t growBy;
};


// src: RTTI for the class, reasoned names for the layout members.
class ImageSpaceEffect {
public:
    virtual void Render(BSTriShape* shape, ImageSpaceEffectParam* parameters);

protected:
    class EffectInput;
    bool active;
    NiTArray<ImageSpaceEffect*> effects;
    NiTArray<ImageSpaceEffectParam*> effectParameters;
    NiTArray<ImageSpaceTexture*> textures;
    NiTArray<EffectInput*> effectInputs;
    NiTArray<int*> effectTextureIndices;
    NiTArray<int*> effectTargetIndices;
    ImageSpaceEffectParam* parameters;
    uint32_t inputCount;
    uint32_t targetCount;
};

// src: RTTI for the class, reasoned names for the layout members.
class BSImagespaceShader : public BSShader, public ImageSpaceEffect {
public:
    BSImagespaceShader(const char* shaderName);
    virtual void Render(BSTriShape* shape, ImageSpaceEffectParam* parameters);

protected:
    const char* techniqueName;
    const char* effectName;
    BSGraphics::ComputeShader* computeShader;
    BSTArray<uint32_t> samplerIndices;
    BSTArray<const char*> constantNames;
    BSTArray<const char*> textureNames;
    BSTArray<const char*> unorderedAccessNames;
};

// src: RTTI.
class BSImagespaceShaderWaterDisplacementTexOffset : public BSImagespaceShader {
public:
    BSImagespaceShaderWaterDisplacementTexOffset();
};

static_assert(sizeof(BSImagespaceShaderWaterDisplacementTexOffset) == 0x240, "Shader size");

void BSImagespaceShader_Initialize(BSImagespaceShader* shader);

// src: PC_PDB_2019 0x1427fbff0
BSImagespaceShaderWaterDisplacementTexOffset::BSImagespaceShaderWaterDisplacementTexOffset()
    : BSImagespaceShader("ISWaterDisplacementTexOffset")
{
    textures.SetSize(2);
    techniqueName = "BSISWaterDisplacementTexOffset";
    effectName = "ISWaterDisplacement";

    const uint32_t constantCount = constantNames.GetSize() + 6;
    const uint32_t capacity = constantNames.GetCapacity();
    constantNames.SetAllocSize(capacity > constantCount ? capacity : constantCount);
    constantNames.Add("Time");
    constantNames.Add("BlendAmount");
    constantNames.Add("TextureOffset");
    constantNames.Add("fDamp");
    constantNames.Add("RainVars");
    constantNames.Add("WadingVars");
    textureNames.Add("DisplaySampler");

    BSImagespaceShader_Initialize(this);
}
}   // namespace ns_BSImagespaceShaderWaterDisplacementTexOffset_ctor

// @f4 0x1427fc3f0  bsshader/shaders/bsimagespaceshaderwaterdisplacement.h:176
namespace ns_BSImagespaceShaderWaterRainHeightmap_ctor {
bool BSTArrayBase_SetAllocSize(BSTArrayBase& array, const BSTArrayBase::IAllocatorFunctor& allocator,
                  uint32_t capacity, uint32_t requestedCapacity, uint32_t itemSize);

// src: PC_PDB_2019 0x1406090a0
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator {
public:
    bool SetAllocSize(uint32_t requestedCapacity)
    {
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        return BSTArrayBase_SetAllocSize(elements, allocator, this->capacity, requestedCapacity, sizeof(T));
    }

    uint32_t GetSize() const
    {
        return elements.size;
    }

    uint32_t GetCapacity() const
    {
        return this->capacity;
    }

    template <class Value>
    uint32_t Add(Value value)
    {
        const uint32_t index = AddUninitialized();
        if (index != UINT32_MAX) {
            ConstructItems(index, 1, value);
        }
        return index;
    }

private:
    uint32_t AddUninitialized()
    {
        const uint32_t capacity = GetCapacity();
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        return elements.AddUninitialized(allocator, capacity, sizeof(T));
    }

    template <class Value>
    void ConstructItems(uint32_t start, uint32_t count, Value value)
    {
        T* item = static_cast<T*>(this->data) + start;
        for (uint32_t index = 0; index < count; ++index) {
            new (item + index) T(value);
        }
    }

    BSTArrayBase elements;
};

// src: RTTI.
class NiRefObject {
public:
    virtual void DeleteThis();

protected:
    uint32_t refCount;
};


namespace BSGraphics {
class VertexShader;
class PixelShader;
class HullShader;
class DomainShader;
class ComputeShader;
}

// src: reasoned layout for the shader technique maps.
template <class Shader>
struct ShaderTechniqueMap {
    struct Entry;
    Entry* entries;
    const Entry* endMarker;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    uint32_t growBy;
    Shader* defaultShader;
    Entry* freeEntries;
};

// src: RTTI.
class BSShader : public NiRefObject, public BSReloadShaderI {
protected:
    uint32_t shaderType;
    const char* shaderFileName;
    ShaderTechniqueMap<BSGraphics::VertexShader> vertexShaders;
    ShaderTechniqueMap<BSGraphics::PixelShader> pixelShaders;
    ShaderTechniqueMap<BSGraphics::HullShader> hullShaders;
    ShaderTechniqueMap<BSGraphics::DomainShader> domainShaders;
    ShaderTechniqueMap<BSGraphics::ComputeShader> computeShaders;
};

// src: RTTI.
template <class T>
class NiTMallocInterface;

template <class T, class Allocator = NiTMallocInterface<T>>
class NiTArray {
public:
    virtual void Free();
    void SetSize(uint32_t size);

protected:
    T* data;
    uint16_t capacity;
    uint16_t size;
    uint16_t filledSize;
    uint16_t growBy;
};


// src: RTTI for the class, reasoned names for the layout members.
class ImageSpaceEffect {
public:
    virtual void Render(BSTriShape* shape, ImageSpaceEffectParam* parameters);

protected:
    class EffectInput;
    bool active;
    NiTArray<ImageSpaceEffect*> effects;
    NiTArray<ImageSpaceEffectParam*> effectParameters;
    NiTArray<ImageSpaceTexture*> textures;
    NiTArray<EffectInput*> effectInputs;
    NiTArray<int*> effectTextureIndices;
    NiTArray<int*> effectTargetIndices;
    ImageSpaceEffectParam* parameters;
    uint32_t inputCount;
    uint32_t targetCount;
};

// src: RTTI for the class, reasoned names for the layout members.
class BSImagespaceShader : public BSShader, public ImageSpaceEffect {
public:
    BSImagespaceShader(const char* shaderName);
    virtual void Render(BSTriShape* shape, ImageSpaceEffectParam* parameters);

protected:
    const char* techniqueName;
    const char* effectName;
    BSGraphics::ComputeShader* computeShader;
    BSTArray<uint32_t> samplerIndices;
    BSTArray<const char*> constantNames;
    BSTArray<const char*> textureNames;
    BSTArray<const char*> unorderedAccessNames;
};

// src: RTTI.
class BSImagespaceShaderWaterRainHeightmap : public BSImagespaceShader {
public:
    BSImagespaceShaderWaterRainHeightmap();
};

static_assert(sizeof(BSImagespaceShaderWaterRainHeightmap) == 0x240, "Shader size");

void BSImagespaceShader_Initialize(BSImagespaceShader* shader);

// src: PC_PDB_2019 0x1427fc3f0
BSImagespaceShaderWaterRainHeightmap::BSImagespaceShaderWaterRainHeightmap()
    : BSImagespaceShader("ISWaterRainHeightmap")
{
    textures.SetSize(2);
    techniqueName = "BSISWaterRainHeightmap";
    effectName = "ISWaterDisplacement";

    const uint32_t constantCount = constantNames.GetSize() + 6;
    const uint32_t capacity = constantNames.GetCapacity();
    constantNames.SetAllocSize(capacity > constantCount ? capacity : constantCount);
    constantNames.Add("Time");
    constantNames.Add("BlendAmount");
    constantNames.Add("TextureOffset");
    constantNames.Add("fDamp");
    constantNames.Add("RainVars");
    constantNames.Add("WadingVars");
    textureNames.Add("HeightMap");

    BSImagespaceShader_Initialize(this);
}
}   // namespace ns_BSImagespaceShaderWaterRainHeightmap_ctor

// @f4 0x1427fc690  bsshader/shaders/bsimagespaceshaderwaterdisplacement.h:237
namespace ns_BSImagespaceShaderWaterSmoothHeightmap_ctor {
bool BSTArrayBase_SetAllocSize(BSTArrayBase& array, const BSTArrayBase::IAllocatorFunctor& allocator,
                  uint32_t capacity, uint32_t requestedCapacity, uint32_t itemSize);

// src: PC_PDB_2019 0x1406090a0
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator {
public:
    bool SetAllocSize(uint32_t requestedCapacity)
    {
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        return BSTArrayBase_SetAllocSize(elements, allocator, this->capacity, requestedCapacity, sizeof(T));
    }

    uint32_t GetSize() const
    {
        return elements.size;
    }

    uint32_t GetCapacity() const
    {
        return this->capacity;
    }

    template <class Value>
    uint32_t Add(Value value)
    {
        const uint32_t index = AddUninitialized();
        if (index != UINT32_MAX) {
            ConstructItems(index, 1, value);
        }
        return index;
    }

private:
    uint32_t AddUninitialized()
    {
        const uint32_t capacity = GetCapacity();
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        return elements.AddUninitialized(allocator, capacity, sizeof(T));
    }

    template <class Value>
    void ConstructItems(uint32_t start, uint32_t count, Value value)
    {
        T* item = static_cast<T*>(this->data) + start;
        for (uint32_t index = 0; index < count; ++index) {
            new (item + index) T(value);
        }
    }

    BSTArrayBase elements;
};

// src: RTTI.
class NiRefObject {
public:
    virtual void DeleteThis();

protected:
    uint32_t refCount;
};


namespace BSGraphics {
class VertexShader;
class PixelShader;
class HullShader;
class DomainShader;
class ComputeShader;
}

// src: reasoned layout for the shader technique maps.
template <class Shader>
struct ShaderTechniqueMap {
    struct Entry;
    Entry* entries;
    const Entry* endMarker;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    uint32_t growBy;
    Shader* defaultShader;
    Entry* freeEntries;
};

// src: RTTI.
class BSShader : public NiRefObject, public BSReloadShaderI {
protected:
    uint32_t shaderType;
    const char* shaderFileName;
    ShaderTechniqueMap<BSGraphics::VertexShader> vertexShaders;
    ShaderTechniqueMap<BSGraphics::PixelShader> pixelShaders;
    ShaderTechniqueMap<BSGraphics::HullShader> hullShaders;
    ShaderTechniqueMap<BSGraphics::DomainShader> domainShaders;
    ShaderTechniqueMap<BSGraphics::ComputeShader> computeShaders;
};

// src: RTTI.
template <class T>
class NiTMallocInterface;

template <class T, class Allocator = NiTMallocInterface<T>>
class NiTArray {
public:
    virtual void Free();
    void SetSize(uint32_t size);

protected:
    T* data;
    uint16_t capacity;
    uint16_t size;
    uint16_t filledSize;
    uint16_t growBy;
};


// src: RTTI for the class, reasoned names for the layout members.
class ImageSpaceEffect {
public:
    virtual void Render(BSTriShape* shape, ImageSpaceEffectParam* parameters);

protected:
    class EffectInput;
    bool active;
    NiTArray<ImageSpaceEffect*> effects;
    NiTArray<ImageSpaceEffectParam*> effectParameters;
    NiTArray<ImageSpaceTexture*> textures;
    NiTArray<EffectInput*> effectInputs;
    NiTArray<int*> effectTextureIndices;
    NiTArray<int*> effectTargetIndices;
    ImageSpaceEffectParam* parameters;
    uint32_t inputCount;
    uint32_t targetCount;
};

// src: RTTI for the class, reasoned names for the layout members.
class BSImagespaceShader : public BSShader, public ImageSpaceEffect {
public:
    BSImagespaceShader(const char* shaderName);
    virtual void Render(BSTriShape* shape, ImageSpaceEffectParam* parameters);

protected:
    const char* techniqueName;
    const char* effectName;
    BSGraphics::ComputeShader* computeShader;
    BSTArray<uint32_t> samplerIndices;
    BSTArray<const char*> constantNames;
    BSTArray<const char*> textureNames;
    BSTArray<const char*> unorderedAccessNames;
};

// src: RTTI.
class BSImagespaceShaderWaterSmoothHeightmap : public BSImagespaceShader {
public:
    BSImagespaceShaderWaterSmoothHeightmap();
};

static_assert(sizeof(BSImagespaceShaderWaterSmoothHeightmap) == 0x240, "Shader size");

void BSImagespaceShader_Initialize(BSImagespaceShader* shader);

// src: PC_PDB_2019 0x1427fc690
BSImagespaceShaderWaterSmoothHeightmap::BSImagespaceShaderWaterSmoothHeightmap()
    : BSImagespaceShader("ISWaterSmoothHeightmap")
{
    textures.SetSize(2);
    techniqueName = "BSISWaterSmoothHeightmap";
    effectName = "ISWaterDisplacement";

    const uint32_t constantCount = constantNames.GetSize() + 6;
    const uint32_t capacity = constantNames.GetCapacity();
    constantNames.SetAllocSize(capacity > constantCount ? capacity : constantCount);
    constantNames.Add("Time");
    constantNames.Add("BlendAmount");
    constantNames.Add("TextureOffset");
    constantNames.Add("fDamp");
    constantNames.Add("RainVars");
    constantNames.Add("WadingVars");
    textureNames.Add("HeightMap");

    BSImagespaceShader_Initialize(this);
}
}   // namespace ns_BSImagespaceShaderWaterSmoothHeightmap_ctor

// @f4 0x1427fc930  bsshader/shaders/bsimagespaceshaderwaterdisplacement.h:146
namespace ns_BSImagespaceShaderWaterWadingHeightmap_ctor {
bool BSTArrayBase_SetAllocSize(BSTArrayBase& array, const BSTArrayBase::IAllocatorFunctor& allocator,
                  uint32_t capacity, uint32_t requestedCapacity, uint32_t itemSize);

// src: PC_PDB_2019 0x1406090a0
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator {
public:
    bool SetAllocSize(uint32_t requestedCapacity)
    {
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        return BSTArrayBase_SetAllocSize(elements, allocator, this->capacity, requestedCapacity, sizeof(T));
    }

    uint32_t GetSize() const
    {
        return elements.size;
    }

    uint32_t GetCapacity() const
    {
        return this->capacity;
    }

    template <class Value>
    uint32_t Add(Value value)
    {
        const uint32_t index = AddUninitialized();
        if (index != UINT32_MAX) {
            ConstructItems(index, 1, value);
        }
        return index;
    }

private:
    uint32_t AddUninitialized()
    {
        const uint32_t capacity = GetCapacity();
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        return elements.AddUninitialized(allocator, capacity, sizeof(T));
    }

    template <class Value>
    void ConstructItems(uint32_t start, uint32_t count, Value value)
    {
        T* item = static_cast<T*>(this->data) + start;
        for (uint32_t index = 0; index < count; ++index) {
            new (item + index) T(value);
        }
    }

    BSTArrayBase elements;
};

// src: RTTI.
class NiRefObject {
public:
    virtual void DeleteThis();

protected:
    uint32_t refCount;
};


namespace BSGraphics {
class VertexShader;
class PixelShader;
class HullShader;
class DomainShader;
class ComputeShader;
}

// src: reasoned layout for the shader technique maps.
template <class Shader>
struct ShaderTechniqueMap {
    struct Entry;
    Entry* entries;
    const Entry* endMarker;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    uint32_t growBy;
    Shader* defaultShader;
    Entry* freeEntries;
};

// src: RTTI.
class BSShader : public NiRefObject, public BSReloadShaderI {
protected:
    uint32_t shaderType;
    const char* shaderFileName;
    ShaderTechniqueMap<BSGraphics::VertexShader> vertexShaders;
    ShaderTechniqueMap<BSGraphics::PixelShader> pixelShaders;
    ShaderTechniqueMap<BSGraphics::HullShader> hullShaders;
    ShaderTechniqueMap<BSGraphics::DomainShader> domainShaders;
    ShaderTechniqueMap<BSGraphics::ComputeShader> computeShaders;
};

// src: RTTI.

template <class T, class Allocator = NiTMallocInterface<T>>
class NiTArray {
public:
    virtual void Free();
    void SetSize(uint32_t size);

protected:
    T* data;
    uint16_t capacity;
    uint16_t size;
    uint16_t filledSize;
    uint16_t growBy;
};


// src: RTTI for the class, reasoned names for the layout members.
class ImageSpaceEffect {
public:
    virtual void Render(BSTriShape* shape, ImageSpaceEffectParam* parameters);

protected:
    class EffectInput;
    bool active;
    NiTArray<ImageSpaceEffect*> effects;
    NiTArray<ImageSpaceEffectParam*> effectParameters;
    NiTArray<ImageSpaceTexture*> textures;
    NiTArray<EffectInput*> effectInputs;
    NiTArray<int*> effectTextureIndices;
    NiTArray<int*> effectTargetIndices;
    ImageSpaceEffectParam* parameters;
    uint32_t inputCount;
    uint32_t targetCount;
};

// src: RTTI for the class, reasoned names for the layout members.
class BSImagespaceShader : public BSShader, public ImageSpaceEffect {
public:
    BSImagespaceShader(const char* shaderName);
    virtual void Render(BSTriShape* shape, ImageSpaceEffectParam* parameters);

protected:
    const char* techniqueName;
    const char* effectName;
    BSGraphics::ComputeShader* computeShader;
    BSTArray<uint32_t> samplerIndices;
    BSTArray<const char*> constantNames;
    BSTArray<const char*> textureNames;
    BSTArray<const char*> unorderedAccessNames;
};

// src: RTTI.
class BSImagespaceShaderWaterWadingHeightmap : public BSImagespaceShader {
public:
    BSImagespaceShaderWaterWadingHeightmap();
};

static_assert(sizeof(BSImagespaceShaderWaterWadingHeightmap) == 0x240, "Shader size");

void BSImagespaceShader_Initialize(BSImagespaceShader* shader);

// src: PC_PDB_2019 0x1427fc930
BSImagespaceShaderWaterWadingHeightmap::BSImagespaceShaderWaterWadingHeightmap()
    : BSImagespaceShader("ISWaterWadingHeightmap")
{
    textures.SetSize(2);
    techniqueName = "BSISWaterWadingHeightmap";
    effectName = "ISWaterDisplacement";

    const uint32_t constantCount = constantNames.GetSize() + 6;
    const uint32_t capacity = constantNames.GetCapacity();
    constantNames.SetAllocSize(capacity > constantCount ? capacity : constantCount);
    constantNames.Add("Time");
    constantNames.Add("BlendAmount");
    constantNames.Add("TextureOffset");
    constantNames.Add("fDamp");
    constantNames.Add("RainVars");
    constantNames.Add("WadingVars");
    textureNames.Add("HeightMap");

    BSImagespaceShader_Initialize(this);
}
}   // namespace ns_BSImagespaceShaderWaterWadingHeightmap_ctor

// @f4 0x1427fcbd0
namespace ns_ImageSpaceData_ctor {
class ImageSpaceData;
void ImageSpaceBaseData_ctor(void* apThis);

void* ImageSpaceData_ctor(ImageSpaceData* apThis)
{
	ImageSpaceBaseData_ctor(apThis);
	return apThis;
}
}   // namespace ns_ImageSpaceData_ctor

// @f4 0x1427fd010
namespace ns_BSImagespaceShaderFXAA_dtor {
// BSImagespaceShaderFXAA_dtor: runs ImageSpaceShaderParam_dtor on its part at +0x240, then BSImagespaceShader_dtor on itself.
// src: reasoned (name unknown)
struct ImageSpaceShaderParam {
    uint64_t unk00;  // 00

    void ImageSpaceShaderParam_dtor();
};

struct BSImagespaceShaderFXAA {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t VertexShaderMap_pTerminator;  // 38
    uint64_t unk40;  // 40
    uint64_t VertexShaderMap_pTable;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t HullShaderMap_pTerminator;  // 68
    uint64_t unk70;  // 70
    uint64_t HullShaderMap_pTable;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t DomainShaderMap_pTerminator;  // 98
    uint64_t unkA0;  // A0
    uint64_t DomainShaderMap_pTable;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t PixelShaderMap_pTerminator;  // C8
    uint64_t unkD0;  // D0
    uint64_t PixelShaderMap_pTable;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t ComputeShaderMap_pTerminator;  // F8
    uint64_t unk100;  // 100
    uint64_t ComputeShaderMap_pTable;  // 108
    uint64_t pFXPFilename;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t pEffectList_m_pBase;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t pEffectParamList_m_pBase;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t pTextures_m_pBase;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t pVSTextures_m_pBase;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t pEffectInputs_m_pBase;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t pEffectOutput_m_pBase;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t pTechniqueName;  // 1C8
    uint64_t pFXFilename;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t VertexConstantNamesA_pBuffer;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t PixelConstantNamesA_pBuffer;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t TextureNamesA_pBuffer;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t VSTextureNamesA_pBuffer;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    ImageSpaceShaderParam part;  // 240

    void BSImagespaceShader_dtor();
    void BSImagespaceShaderFXAA_dtor();
};

void BSImagespaceShaderFXAA::BSImagespaceShaderFXAA_dtor()
{
    part.ImageSpaceShaderParam_dtor();
    BSImagespaceShader_dtor();
}
}   // namespace ns_BSImagespaceShaderFXAA_dtor

// @f4 0x1427fddc0
namespace ns_NiTArray_scalar_deleting_dtor_ImageSpaceEffect_NiTMallocInterface {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t NiTArray_ImageSpaceEffect_NiTMallocInterface_ImageSpaceEffect_vftable[];
void NiFree_NiMemoryDefines(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* NiTArray_scalar_deleting_dtor_ImageSpaceEffect_NiTMallocInterface(void** self, uint32_t flags) {
    self[0] = NiTArray_ImageSpaceEffect_NiTMallocInterface_ImageSpaceEffect_vftable;
    NiFree_NiMemoryDefines(self[1]);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_NiTArray_scalar_deleting_dtor_ImageSpaceEffect_NiTMallocInterface

// @f4 0x1427fde30
namespace ns_NiTPrimitiveArray_ImageSpaceEffect_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t NiTArray_ImageSpaceEffect_NiTMallocInterface_ImageSpaceEffect_vftable[];
void NiFree_NiMemoryDefines(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* NiTPrimitiveArray_ImageSpaceEffect_scalar_deleting_dtor(void** self, uint32_t flags) {
    self[0] = NiTArray_ImageSpaceEffect_NiTMallocInterface_ImageSpaceEffect_vftable;
    NiFree_NiMemoryDefines(self[1]);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_NiTPrimitiveArray_ImageSpaceEffect_scalar_deleting_dtor

// @f4 0x1427fdea0
namespace ns_BSImagespaceShaderAlphaBlend_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderAlphaBlend_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderAlphaBlend_scalar_deleting_dtor

// @f4 0x1427fdf00
namespace ns_BSImagespaceShaderAmbientOcclusion_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderAmbientOcclusion_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderAmbientOcclusion_scalar_deleting_dtor

// @f4 0x1427fdf60
namespace ns_BSImagespaceShaderAmbientOcclusionBlur_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);
void BSImagespaceShader_dtor(void* object);

// src: reasoned name (scalar deleting destructor: destroys the object and frees it to the heap when bit 0 is set)
void* ScalarDeletingDestructor(void* object, unsigned int flags)
{
    BSImagespaceShader_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSImagespaceShaderAmbientOcclusionBlur_scalar_deleting_dtor

// @f4 0x1427fdfc0
namespace ns_BSImagespaceShaderBlur11_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderBlur11_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderBlur11_scalar_deleting_dtor

// @f4 0x1427fe020
namespace ns_BSImagespaceShaderBlur13_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderBlur13_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderBlur13_scalar_deleting_dtor

// @f4 0x1427fe080
namespace ns_BSImagespaceShaderBlur15_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderBlur15_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderBlur15_scalar_deleting_dtor

// @f4 0x1427fe0e0
namespace ns_BSImagespaceShaderBlur3_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderBlur3_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderBlur3_scalar_deleting_dtor

// @f4 0x1427fe140
namespace ns_BSImagespaceShaderBlur5_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderBlur5_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderBlur5_scalar_deleting_dtor

// @f4 0x1427fe1a0
namespace ns_BSImagespaceShaderBlur7_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderBlur7_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderBlur7_scalar_deleting_dtor

// @f4 0x1427fe200
namespace ns_BSImagespaceShaderBlur9_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderBlur9_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderBlur9_scalar_deleting_dtor

// @f4 0x1427fe260
namespace ns_BSImagespaceShaderBlurX11_480CS_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceComputeShader_dtor(void*, int);

void* BSImagespaceShaderBlurX11_480CS_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceComputeShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderBlurX11_480CS_scalar_deleting_dtor

// @f4 0x1427fe2c0
namespace ns_BSImagespaceShaderBlurX13_480CS_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceComputeShader_dtor(void*, int);

void* BSImagespaceShaderBlurX13_480CS_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceComputeShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderBlurX13_480CS_scalar_deleting_dtor

// @f4 0x1427fe320
namespace ns_BSImagespaceShaderBlurX15_480CS_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceComputeShader_dtor(void*, int);

void* BSImagespaceShaderBlurX15_480CS_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceComputeShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderBlurX15_480CS_scalar_deleting_dtor

// @f4 0x1427fe380
namespace ns_BSImagespaceShaderBlurX3_480CS_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceComputeShader_dtor(void*, int);

void* BSImagespaceShaderBlurX3_480CS_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceComputeShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderBlurX3_480CS_scalar_deleting_dtor

// @f4 0x1427fe3e0
namespace ns_BSImagespaceShaderBlurX5_480CS_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceComputeShader_dtor(void*, int);

void* BSImagespaceShaderBlurX5_480CS_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceComputeShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderBlurX5_480CS_scalar_deleting_dtor

// @f4 0x1427fe440
namespace ns_BSImagespaceShaderBlurX7_480CS_scalar_deleting_dtor {
class BSImagespaceShaderBlurX7_480CS;
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSImagespaceComputeShader_dtor(BSImagespaceShaderBlurX7_480CS* shader);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

BSImagespaceShaderBlurX7_480CS* BSImagespaceShaderBlurX7_480CS_scalar_deleting_dtor(BSImagespaceShaderBlurX7_480CS* shader, uint32_t flags)
{
    BSImagespaceComputeShader_dtor(shader);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, shader, false);
    }
    return shader;
}
}   // namespace ns_BSImagespaceShaderBlurX7_480CS_scalar_deleting_dtor

// @f4 0x1427fe4a0
namespace ns_BSImagespaceShaderBlurX9_480CS_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceComputeShader_dtor(void*, int);

void* BSImagespaceShaderBlurX9_480CS_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceComputeShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderBlurX9_480CS_scalar_deleting_dtor

// @f4 0x1427fe500
namespace ns_BSImagespaceShaderBlurY11_270CS_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceComputeShader_dtor(void*, int);

void* BSImagespaceShaderBlurY11_270CS_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceComputeShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderBlurY11_270CS_scalar_deleting_dtor

// @f4 0x1427fe560
namespace ns_BSImagespaceShaderBlurY13_270CS_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceComputeShader_dtor(void*, int);

void* BSImagespaceShaderBlurY13_270CS_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceComputeShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderBlurY13_270CS_scalar_deleting_dtor

// @f4 0x1427fe5c0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceComputeShader_dtor(void*, int);

void* BSImagespaceShaderBlurY15_270CS_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceComputeShader_dtor(apArg1, apArg2);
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

// @f4 0x1427fe620
namespace ns_BSImagespaceShaderBlurY3_270CS_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceComputeShader_dtor(void*, int);

void* BSImagespaceShaderBlurY3_270CS_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceComputeShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderBlurY3_270CS_scalar_deleting_dtor

// @f4 0x1427fe680
namespace ns_BSImagespaceShaderBlurY5_270CS_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceComputeShader_dtor(void*, int);

void* BSImagespaceShaderBlurY5_270CS_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceComputeShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderBlurY5_270CS_scalar_deleting_dtor

// @f4 0x1427fe6e0
namespace ns_BSImagespaceShaderBlurY7_270CS_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceComputeShader_dtor(void*, int);

void* BSImagespaceShaderBlurY7_270CS_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceComputeShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderBlurY7_270CS_scalar_deleting_dtor

// @f4 0x1427fe740
namespace ns_BSImagespaceShaderBlurY9_270CS_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceComputeShader_dtor(void*, int);

void* BSImagespaceShaderBlurY9_270CS_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceComputeShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderBlurY9_270CS_scalar_deleting_dtor

// @f4 0x1427fe7a0
namespace ns_BSImagespaceShaderBokehDepthOfFieldPass1_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderBokehDepthOfFieldPass1_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderBokehDepthOfFieldPass1_scalar_deleting_dtor

// @f4 0x1427fe800
namespace ns_BSImagespaceShaderBokehDepthOfFieldPass2_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderBokehDepthOfFieldPass2_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderBokehDepthOfFieldPass2_scalar_deleting_dtor

// @f4 0x1427fe860
namespace ns_BSImagespaceShaderBokehDepthOfFieldPass3_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderBokehDepthOfFieldPass3_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderBokehDepthOfFieldPass3_scalar_deleting_dtor

// @f4 0x1427fe8c0
namespace ns_BSImagespaceShaderBokehDepthOfFieldPass4_scalar_deleting_dtor {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

extern "C" {
void BSImagespaceShader_dtor(void* self);
void MemoryManager_UpdateInitState(void* a, uint32_t* state);
void MemoryManager_Deallocate(void* a, void* ptr, bool aligned);
}

// Scalar deleting destructor of BSImagespaceShaderBokehDepthOfFieldPass4.
// src: RTTI owner; reasoned from the destructor call and the flags&1 delete.
void* BSImagespaceShaderBokehDepthOfFieldPass4_ScalarDeletingDestructor(void* self, uint32_t flags)
{
    BSImagespaceShader_dtor(self);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2u)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_BSImagespaceShaderBokehDepthOfFieldPass4_scalar_deleting_dtor

// @f4 0x1427fe920
namespace ns_BSImagespaceShaderBokehDepthOfFieldPass4Fogged_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderBokehDepthOfFieldPass4Fogged_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderBokehDepthOfFieldPass4Fogged_scalar_deleting_dtor

// @f4 0x1427fe980
namespace ns_BSImagespaceShaderBrightPassBlur11_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderBrightPassBlur11_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderBrightPassBlur11_scalar_deleting_dtor

// @f4 0x1427fe9e0
namespace ns_BSImagespaceShaderBrightPassBlur13_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderBrightPassBlur13_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderBrightPassBlur13_scalar_deleting_dtor

// @f4 0x1427fea40
namespace ns_BSImagespaceShaderBrightPassBlur15_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderBrightPassBlur15_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderBrightPassBlur15_scalar_deleting_dtor

// @f4 0x1427feaa0
namespace ns_BSImagespaceShaderBrightPassBlur3_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderBrightPassBlur3_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderBrightPassBlur3_scalar_deleting_dtor

// @f4 0x1427feb00
namespace ns_BSImagespaceShaderBrightPassBlur5_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderBrightPassBlur5_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderBrightPassBlur5_scalar_deleting_dtor

// @f4 0x1427feb60
namespace ns_BSImagespaceShaderBrightPassBlur7_scalar_deleting_dtor {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

class BSImagespaceShaderBrightPassBlur7
{
public:
    BSImagespaceShaderBrightPassBlur7* BSImagespaceShaderBrightPassBlur7_scalar_deleting_dtor(uint32_t flags);
};

void BSImagespaceShader_dtor(BSImagespaceShaderBrightPassBlur7* object);

// Deleting destructor: runs the destructor and frees the object when asked to.
BSImagespaceShaderBrightPassBlur7* BSImagespaceShaderBrightPassBlur7::BSImagespaceShaderBrightPassBlur7_scalar_deleting_dtor(uint32_t flags)
{
    BSImagespaceShader_dtor(this);
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace ns_BSImagespaceShaderBrightPassBlur7_scalar_deleting_dtor

// @f4 0x1427febc0
namespace ns_BSImagespaceShaderBrightPassBlur9_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderBrightPassBlur9_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderBrightPassBlur9_scalar_deleting_dtor

// @f4 0x1427fec20
namespace ns_BSImagespaceShaderBrightPassBlurY11_270CS_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceComputeShader_dtor(void*, int);

void* BSImagespaceShaderBrightPassBlurY11_270CS_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceComputeShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderBrightPassBlurY11_270CS_scalar_deleting_dtor

// @f4 0x1427fec80
namespace ns_BSImagespaceShaderBrightPassBlurY13_270CS_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceComputeShader_dtor(void*, int);

void* BSImagespaceShaderBrightPassBlurY13_270CS_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceComputeShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderBrightPassBlurY13_270CS_scalar_deleting_dtor

// @f4 0x1427fece0
namespace ns_BSImagespaceShaderBrightPassBlurY15_270CS_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceComputeShader_dtor(void*, int);

void* BSImagespaceShaderBrightPassBlurY15_270CS_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceComputeShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderBrightPassBlurY15_270CS_scalar_deleting_dtor

// @f4 0x1427fed40
namespace ns_BSImagespaceShaderBrightPassBlurY3_270CS_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceComputeShader_dtor(void*, int);

void* BSImagespaceShaderBrightPassBlurY3_270CS_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceComputeShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderBrightPassBlurY3_270CS_scalar_deleting_dtor

// @f4 0x1427feda0
namespace ns_BSImagespaceShaderBrightPassBlurY5_270CS_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceComputeShader_dtor(void*, int);

void* BSImagespaceShaderBrightPassBlurY5_270CS_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceComputeShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderBrightPassBlurY5_270CS_scalar_deleting_dtor

// @f4 0x1427fee00
namespace ns_BSImagespaceShaderBrightPassBlurY7_270CS_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceComputeShader_dtor(void*, int);

void* BSImagespaceShaderBrightPassBlurY7_270CS_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceComputeShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderBrightPassBlurY7_270CS_scalar_deleting_dtor

// @f4 0x1427fee60
namespace ns_BSImagespaceShaderBrightPassBlurY9_270CS_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceComputeShader_dtor(void*, int);

void* BSImagespaceShaderBrightPassBlurY9_270CS_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceComputeShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderBrightPassBlurY9_270CS_scalar_deleting_dtor

// @f4 0x1427feec0
namespace ns_BSImagespaceShaderBrightPassHDRBlurY15_1024CS_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceComputeShader_dtor(void*, int);

void* BSImagespaceShaderBrightPassHDRBlurY15_1024CS_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceComputeShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderBrightPassHDRBlurY15_1024CS_scalar_deleting_dtor

// @f4 0x1427fef20
namespace ns_BSImagespaceShaderBrightPassHDRBlurY15_180CS_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceComputeShader_dtor(void*, int);

void* BSImagespaceShaderBrightPassHDRBlurY15_180CS_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceComputeShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderBrightPassHDRBlurY15_180CS_scalar_deleting_dtor

// @f4 0x1427fef80
namespace ns_BSImagespaceShaderBrightPassHDRBlurY15_270CS_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceComputeShader_dtor(void*, int);

void* BSImagespaceShaderBrightPassHDRBlurY15_270CS_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceComputeShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderBrightPassHDRBlurY15_270CS_scalar_deleting_dtor

// @f4 0x1427fefe0
namespace ns_BSImagespaceShaderCopy_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderCopy_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderCopy_scalar_deleting_dtor

// @f4 0x1427ff040
namespace ns_BSImagespaceShaderCopyScaleBias_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderCopyScaleBias_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderCopyScaleBias_scalar_deleting_dtor

// @f4 0x1427ff0a0
namespace ns_BSImagespaceShaderCopyShadowMapToArray_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderCopyShadowMapToArray_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderCopyShadowMapToArray_scalar_deleting_dtor

// @f4 0x1427ff100
namespace ns_BSImagespaceShaderCopyStencil_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderCopyStencil_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderCopyStencil_scalar_deleting_dtor

// @f4 0x1427ff160
namespace ns_BSImagespaceShaderCopyVisAlpha_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderCopyVisAlpha_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderCopyVisAlpha_scalar_deleting_dtor

// @f4 0x1427ff1c0
namespace ns_BSImagespaceShaderCopyWaterMask_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderCopyWaterMask_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderCopyWaterMask_scalar_deleting_dtor

// @f4 0x1427ff220
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderDepthOfField_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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

// @f4 0x1427ff280
namespace ns_BSImagespaceShaderDepthOfFieldFogged_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderDepthOfFieldFogged_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderDepthOfFieldFogged_scalar_deleting_dtor

// @f4 0x1427ff2e0
namespace ns_BSImagespaceShaderDepthOfFieldSplitScreen_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderDepthOfFieldSplitScreen_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderDepthOfFieldSplitScreen_scalar_deleting_dtor

// @f4 0x1427ff340
namespace ns_BSImagespaceShaderDistantBlur_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderDistantBlur_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderDistantBlur_scalar_deleting_dtor

// @f4 0x1427ff3a0
namespace ns_BSImagespaceShaderDistantBlurFogged_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderDistantBlurFogged_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderDistantBlurFogged_scalar_deleting_dtor

// @f4 0x1427ff400
namespace ns_BSImagespaceShaderDoubleVision_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderDoubleVision_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderDoubleVision_scalar_deleting_dtor

// @f4 0x1427ff460
namespace ns_BSImagespaceShaderDownsampleDepth_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderDownsampleDepth_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderDownsampleDepth_scalar_deleting_dtor

// @f4 0x1427ff4c0
namespace ns_BSImagespaceShaderFXAA_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct ImageSpaceShaderParam
{
	char data[0x8];
};

struct BSImagespaceShaderFXAA
{
	char pad00[0x240];
	ImageSpaceShaderParam Param;
};
void ImageSpaceShaderParam_dtor(void* apThis);
void BSImagespaceShader_dtor(BSImagespaceShaderFXAA* apThis);

BSImagespaceShaderFXAA* BSImagespaceShaderFXAA_scalar_deleting_dtor(BSImagespaceShaderFXAA* apThis, unsigned int auiFlags)
{
	ImageSpaceShaderParam_dtor(&apThis->Param);
	BSImagespaceShader_dtor(apThis);
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_BSImagespaceShaderFXAA_scalar_deleting_dtor

// @f4 0x1427ff530
namespace ns_BSImagespaceShaderFullScreenColor_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderFullScreenColor_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderFullScreenColor_scalar_deleting_dtor

// @f4 0x1427ff590
namespace ns_BSImagespaceShaderGammaCorrect_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderGammaCorrect_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderGammaCorrect_scalar_deleting_dtor

// @f4 0x1427ff5f0
namespace ns_BSImagespaceShaderGammaCorrectLUT_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderGammaCorrectLUT_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderGammaCorrectLUT_scalar_deleting_dtor

// @f4 0x1427ff650
namespace ns_BSImagespaceShaderGammaCorrectResize_scalar_deleting_dtor {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

class BSImagespaceShaderGammaCorrectResize;

void BSImagespaceShader_dtor(BSImagespaceShaderGammaCorrectResize* object);

// src: RTTI
class BSImagespaceShaderGammaCorrectResize
{
public:
    BSImagespaceShaderGammaCorrectResize* BSImagespaceShaderGammaCorrectResize_scalar_deleting_dtor(uint32_t flags);
};

// Deleting destructor: runs the destructor and frees the object when asked to.
BSImagespaceShaderGammaCorrectResize* BSImagespaceShaderGammaCorrectResize::BSImagespaceShaderGammaCorrectResize_scalar_deleting_dtor(uint32_t flags)
{
    BSImagespaceShader_dtor(this);
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace ns_BSImagespaceShaderGammaCorrectResize_scalar_deleting_dtor

// @f4 0x1427ff6b0
namespace ns_BSImagespaceShaderGammaLinearize_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderGammaLinearize_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderGammaLinearize_scalar_deleting_dtor

// @f4 0x1427ff710
namespace ns_BSImagespaceShaderGreyScale_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderGreyScale_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderGreyScale_scalar_deleting_dtor

// @f4 0x1427ff770
namespace ns_BSImagespaceShaderHDRBlurX15_1024CS_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceComputeShader_dtor(void*, int);

void* BSImagespaceShaderHDRBlurX15_1024CS_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceComputeShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderHDRBlurX15_1024CS_scalar_deleting_dtor

// @f4 0x1427ff7d0
namespace ns_BSImagespaceShaderHDRBlurX15_320CS_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceComputeShader_dtor(void*, int);

void* BSImagespaceShaderHDRBlurX15_320CS_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceComputeShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderHDRBlurX15_320CS_scalar_deleting_dtor

// @f4 0x1427ff830
namespace ns_BSImagespaceShaderHDRBlurX15_480CS_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceComputeShader_dtor(void*, int);

void* BSImagespaceShaderHDRBlurX15_480CS_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceComputeShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderHDRBlurX15_480CS_scalar_deleting_dtor

// @f4 0x1427ff890
namespace ns_BSImagespaceShaderHDRDownSample16_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderHDRDownSample16_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderHDRDownSample16_scalar_deleting_dtor

// @f4 0x1427ff8f0
namespace ns_BSImagespaceShaderHDRDownSample16LightAdapt_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderHDRDownSample16LightAdapt_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderHDRDownSample16LightAdapt_scalar_deleting_dtor

// @f4 0x1427ff950
namespace ns_BSImagespaceShaderHDRDownSample16Lum_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderHDRDownSample16Lum_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderHDRDownSample16Lum_scalar_deleting_dtor

// @f4 0x1427ff9b0
namespace ns_BSImagespaceShaderHDRDownSample16LumCS_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceComputeShader_dtor(void*, int);

void* BSImagespaceShaderHDRDownSample16LumCS_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceComputeShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderHDRDownSample16LumCS_scalar_deleting_dtor

// @f4 0x1427ffa10
namespace ns_BSImagespaceShaderHDRDownSample16LumClamp_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderHDRDownSample16LumClamp_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderHDRDownSample16LumClamp_scalar_deleting_dtor

// @f4 0x1427ffa70
namespace ns_BSImagespaceShaderHDRDownSample2LightAdaptCS_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceComputeShader_dtor(void*, int);

void* BSImagespaceShaderHDRDownSample2LightAdaptCS_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceComputeShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderHDRDownSample2LightAdaptCS_scalar_deleting_dtor

// @f4 0x1427ffad0
namespace ns_BSImagespaceShaderHDRDownSample4_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderHDRDownSample4_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderHDRDownSample4_scalar_deleting_dtor

// @f4 0x1427ffb30
namespace ns_BSImagespaceShaderHDRDownSample4CS_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceComputeShader_dtor(void*, int);

void* BSImagespaceShaderHDRDownSample4CS_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceComputeShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderHDRDownSample4CS_scalar_deleting_dtor

// @f4 0x1427ffb90
namespace ns_BSImagespaceShaderHDRDownSample4LightAdapt_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderHDRDownSample4LightAdapt_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderHDRDownSample4LightAdapt_scalar_deleting_dtor

// @f4 0x1427ffbf0
namespace ns_BSImagespaceShaderHDRDownSample4LumCS_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceComputeShader_dtor(void*, int);

void* BSImagespaceShaderHDRDownSample4LumCS_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceComputeShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderHDRDownSample4LumCS_scalar_deleting_dtor

// @f4 0x1427ffc50
namespace ns_BSImagespaceShaderHDRDownSample4LumClamp_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderHDRDownSample4LumClamp_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderHDRDownSample4LumClamp_scalar_deleting_dtor

// @f4 0x1427ffcb0
namespace ns_BSImagespaceShaderHDRDownSample4RGB2Lum_scalar_deleting_dtor {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct BSImagespaceShaderHDRDownSample4RGB2Lum
{
    BSImagespaceShaderHDRDownSample4RGB2Lum* BSImagespaceShaderHDRDownSample4RGB2Lum_scalar_deleting_dtor(uint32_t deleteFlags);
};

void BSImagespaceShader_dtor(BSImagespaceShaderHDRDownSample4RGB2Lum* shader);

BSImagespaceShaderHDRDownSample4RGB2Lum*
BSImagespaceShaderHDRDownSample4RGB2Lum::BSImagespaceShaderHDRDownSample4RGB2Lum_scalar_deleting_dtor(uint32_t deleteFlags)
{
    BSImagespaceShader_dtor(this);
    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSImagespaceShaderHDRDownSample4RGB2Lum_scalar_deleting_dtor

// @f4 0x1427ffd10
namespace ns_BSImagespaceShaderHDRDownSample64RGB2LumCS_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceComputeShader_dtor(void*, int);

void* BSImagespaceShaderHDRDownSample64RGB2LumCS_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceComputeShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderHDRDownSample64RGB2LumCS_scalar_deleting_dtor

// @f4 0x1427ffd70
namespace ns_BSImagespaceShaderHDRTonemapBlendCinematic_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderHDRTonemapBlendCinematic_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderHDRTonemapBlendCinematic_scalar_deleting_dtor

// @f4 0x1427ffdd0
namespace ns_BSImagespaceShaderHDRTonemapBlendCinematicFade_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderHDRTonemapBlendCinematicFade_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderHDRTonemapBlendCinematicFade_scalar_deleting_dtor

// @f4 0x1427ffe30
namespace ns_BSImagespaceShaderHUDGlass_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderHUDGlass_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderHUDGlass_scalar_deleting_dtor

// @f4 0x1427ffe90
namespace ns_BSImagespaceShaderHUDGlassBlurX_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderHUDGlassBlurX_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderHUDGlassBlurX_scalar_deleting_dtor

// @f4 0x1427ffef0
namespace ns_BSImagespaceShaderHUDGlassBlurY_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderHUDGlassBlurY_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderHUDGlassBlurY_scalar_deleting_dtor

// @f4 0x1427fff50
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderHUDGlassClear_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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

// @f4 0x1427fffb0
namespace ns_BSImagespaceShaderHUDGlassCopy_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderHUDGlassCopy_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderHUDGlassCopy_scalar_deleting_dtor

// @f4 0x142800010
namespace ns_BSImagespaceShaderHUDGlassDropShadow_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderHUDGlassDropShadow_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderHUDGlassDropShadow_scalar_deleting_dtor

// @f4 0x142800070
namespace ns_BSImagespaceShaderHUDGlassMarkers_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderHUDGlassMarkers_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderHUDGlassMarkers_scalar_deleting_dtor

// @f4 0x1428000d0
namespace ns_BSImagespaceShaderLocalMap_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[1];

void BSImagespaceShader_dtor(void* self, int flags);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* shader, unsigned int flags);

// Constructs a local-map imagespace shader and registers it with the global
// shader list when the low flag bit is set.
// src: RTTI (??_7BSImagespaceShaderLocalMap@@6B@ slot 0)
void* BSImagespaceShaderLocalMap_Create(void* self, int flags)
{
    BSImagespaceShader_dtor(self, flags);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BSImagespaceShaderLocalMap_scalar_deleting_dtor

// @f4 0x142800130
namespace ns_BSImagespaceShaderLocalMapCompanion_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderLocalMapCompanion_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderLocalMapCompanion_scalar_deleting_dtor

// @f4 0x142800190
namespace ns_BSImagespaceShaderMap_scalar_deleting_dtor {

// The memory manager's guard word; its owning-thread state lives at MemoryManager_Instance_uiinitFence
// and MemoryManager_Instance_cbuffer is the manager object itself.
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];

void BSImagespaceShader_dtor(BSImagespaceShader* shader);
void MemoryManager_UpdateInitState(void* owner, int32_t* lockState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A registered imagespace shader map; slot 0 is its deleting destructor.
class BSImagespaceShaderMap : public BSImagespaceShader {
public:
    void* BSImagespaceShaderMap_scalar_deleting_dtor(uint32_t flags);
};

void* BSImagespaceShaderMap::BSImagespaceShaderMap_scalar_deleting_dtor(uint32_t flags)
{
    BSImagespaceShader_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSImagespaceShaderMap_scalar_deleting_dtor

// @f4 0x1428001f0
namespace ns_BSImagespaceShaderModMenuEffect_scalar_deleting_dtor {
struct MemoryManager;
struct HeapObject;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);
void BSImagespaceShader_dtor(HeapObject* object);

HeapObject* BSImagespaceShaderModMenuEffect_scalar_deleting_dtor(HeapObject* object, uint32_t destroyFlags)
{
    BSImagespaceShader_dtor(object);
    if (destroyFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSImagespaceShaderModMenuEffect_scalar_deleting_dtor

// @f4 0x142800250
namespace ns_BSImagespaceShaderModMenuGlowComposite_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderModMenuGlowComposite_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderModMenuGlowComposite_scalar_deleting_dtor

// @f4 0x1428002b0
namespace ns_BSImagespaceShaderMotionBlur_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderMotionBlur_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderMotionBlur_scalar_deleting_dtor

// @f4 0x142800310
namespace ns_BSImagespaceShaderNoiseNormalmap_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderNoiseNormalmap_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderNoiseNormalmap_scalar_deleting_dtor

// @f4 0x142800370
namespace ns_BSImagespaceShaderNoiseScrollAndBlend_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderNoiseScrollAndBlend_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderNoiseScrollAndBlend_scalar_deleting_dtor

// @f4 0x1428003d0
namespace ns_BSImagespaceShaderNonHDRBlur11_scalar_deleting_dtor {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

class BSImagespaceShaderNonHDRBlur11
{
public:
    BSImagespaceShaderNonHDRBlur11* BSImagespaceShaderNonHDRBlur11_scalar_deleting_dtor(uint32_t flags);
};

void BSImagespaceShader_dtor(BSImagespaceShaderNonHDRBlur11* object);

// Deleting destructor: runs the destructor and frees the object when asked to.
BSImagespaceShaderNonHDRBlur11* BSImagespaceShaderNonHDRBlur11::BSImagespaceShaderNonHDRBlur11_scalar_deleting_dtor(uint32_t flags)
{
    BSImagespaceShader_dtor(this);
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace ns_BSImagespaceShaderNonHDRBlur11_scalar_deleting_dtor

// @f4 0x142800430
namespace ns_BSImagespaceShaderNonHDRBlur13_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderNonHDRBlur13_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderNonHDRBlur13_scalar_deleting_dtor

// @f4 0x142800490
namespace ns_BSImagespaceShaderNonHDRBlur15_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderNonHDRBlur15_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderNonHDRBlur15_scalar_deleting_dtor

// @f4 0x1428004f0
namespace ns_BSImagespaceShaderNonHDRBlur3_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderNonHDRBlur3_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderNonHDRBlur3_scalar_deleting_dtor

// @f4 0x142800550
namespace ns_BSImagespaceShaderNonHDRBlur5_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderNonHDRBlur5_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderNonHDRBlur5_scalar_deleting_dtor

// @f4 0x1428005b0
namespace ns_BSImagespaceShaderNonHDRBlur7_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderNonHDRBlur7_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderNonHDRBlur7_scalar_deleting_dtor

// @f4 0x142800610
namespace ns_BSImagespaceShaderNonHDRBlur9_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderNonHDRBlur9_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderNonHDRBlur9_scalar_deleting_dtor

// @f4 0x142800670
namespace ns_BSImagespaceShaderPipboyScreen_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderPipboyScreen_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderPipboyScreen_scalar_deleting_dtor

// @f4 0x1428006d0
namespace ns_BSImagespaceShaderRadialBlur_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderRadialBlur_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderRadialBlur_scalar_deleting_dtor

// @f4 0x142800730
namespace ns_BSImagespaceShaderRadialBlurHigh_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderRadialBlurHigh_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderRadialBlurHigh_scalar_deleting_dtor

// @f4 0x142800790
namespace ns_BSImagespaceShaderRadialBlurMedium_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderRadialBlurMedium_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderRadialBlurMedium_scalar_deleting_dtor

// @f4 0x1428007f0
namespace ns_BSImagespaceShaderRainSplash_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderRainSplash_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderRainSplash_scalar_deleting_dtor

// @f4 0x142800850
namespace ns_BSImagespaceShaderRainSplashDraw_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderRainSplashDraw_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderRainSplashDraw_scalar_deleting_dtor

// @f4 0x1428008b0
namespace ns_BSImagespaceShaderRainSplashUpdate_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderRainSplashUpdate_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderRainSplashUpdate_scalar_deleting_dtor

// @f4 0x142800910
namespace ns_BSImagespaceShaderRefraction_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderRefraction_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderRefraction_scalar_deleting_dtor

// @f4 0x142800970
namespace ns_BSImagespaceShaderSAOBlurH_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderSAOBlurH_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderSAOBlurH_scalar_deleting_dtor

// @f4 0x1428009d0
namespace ns_BSImagespaceShaderSAOBlurHCS_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceComputeShader_dtor(void*, int);

void* BSImagespaceShaderSAOBlurHCS_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceComputeShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderSAOBlurHCS_scalar_deleting_dtor

// @f4 0x142800a30
namespace ns_BSImagespaceShaderSAOBlurV_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderSAOBlurV_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderSAOBlurV_scalar_deleting_dtor

// @f4 0x142800a90
namespace ns_BSImagespaceShaderSAOBlurVCS_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceComputeShader_dtor(void*, int);

void* BSImagespaceShaderSAOBlurVCS_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceComputeShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderSAOBlurVCS_scalar_deleting_dtor

// @f4 0x142800af0
namespace ns_BSImagespaceShaderSAOCameraAndMipsZCS_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceComputeShader_dtor(void*, int);

void* BSImagespaceShaderSAOCameraAndMipsZCS_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceComputeShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderSAOCameraAndMipsZCS_scalar_deleting_dtor

// @f4 0x142800b50
namespace ns_BSImagespaceShaderSAOCameraZ_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderSAOCameraZ_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderSAOCameraZ_scalar_deleting_dtor

// @f4 0x142800bb0
namespace ns_BSImagespaceShaderSAOCameraZCS_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceComputeShader_dtor(void*, int);

void* BSImagespaceShaderSAOCameraZCS_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceComputeShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderSAOCameraZCS_scalar_deleting_dtor

// @f4 0x142800c10
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderSAOMinify_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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

// @f4 0x142800c70
namespace ns_BSImagespaceShaderSAOMinifyCS_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceComputeShader_dtor(void*, int);

void* BSImagespaceShaderSAOMinifyCS_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceComputeShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderSAOMinifyCS_scalar_deleting_dtor

// @f4 0x142800cd0
namespace ns_BSImagespaceShaderSAOMipsZCS_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceComputeShader_dtor(void*, int);

void* BSImagespaceShaderSAOMipsZCS_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceComputeShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderSAOMipsZCS_scalar_deleting_dtor

// @f4 0x142800d30
namespace ns_BSImagespaceShaderSAORawAO_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderSAORawAO_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderSAORawAO_scalar_deleting_dtor

// @f4 0x142800d90
namespace ns_BSImagespaceShaderSAORawAOCS_scalar_deleting_dtor {
struct MemoryManager;
struct BSImagespaceShaderSAORawAOCS;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, uint32_t options);
void BSImagespaceComputeShader_dtor(BSImagespaceShaderSAORawAOCS* shader);

struct BSImagespaceShaderSAORawAOCS
{
    BSImagespaceShaderSAORawAOCS* BSImagespaceShaderSAORawAOCS_scalar_deleting_dtor(uint32_t deleteFlags);
};

BSImagespaceShaderSAORawAOCS* BSImagespaceShaderSAORawAOCS::BSImagespaceShaderSAORawAOCS_scalar_deleting_dtor(uint32_t deleteFlags)
{
    BSImagespaceComputeShader_dtor(this);
    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_BSImagespaceShaderSAORawAOCS_scalar_deleting_dtor

// @f4 0x142800df0
namespace ns_BSImagespaceShaderSAORawAOEditor_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderSAORawAOEditor_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderSAORawAOEditor_scalar_deleting_dtor

// @f4 0x142800e50
namespace ns_BSImagespaceShaderSSLRBlurH_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderSSLRBlurH_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderSSLRBlurH_scalar_deleting_dtor

// @f4 0x142800eb0
namespace ns_BSImagespaceShaderSSLRBlurV_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderSSLRBlurV_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderSSLRBlurV_scalar_deleting_dtor

// @f4 0x142800f10
namespace ns_BSImagespaceShaderSSLRPrepass_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderSSLRPrepass_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderSSLRPrepass_scalar_deleting_dtor

// @f4 0x142800f70
namespace ns_BSImagespaceShaderSSLRRaytracing_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderSSLRRaytracing_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderSSLRRaytracing_scalar_deleting_dtor

// @f4 0x142800fd0
namespace ns_BSImagespaceShaderSunbeams_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderSunbeams_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderSunbeams_scalar_deleting_dtor

// @f4 0x142801030
namespace ns_BSImagespaceShaderTemporalAA_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderTemporalAA_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderTemporalAA_scalar_deleting_dtor

// @f4 0x142801090
namespace ns_BSImagespaceShaderTemporalAAPipboy_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderTemporalAAPipboy_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderTemporalAAPipboy_scalar_deleting_dtor

// @f4 0x1428010f0
namespace ns_BSImagespaceShaderTemporalAAPowerArmorPipboy_scalar_deleting_dtor {
struct MemoryManager;
class BSImagespaceShaderTemporalAAPowerArmorPipboy;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* object, bool aligned);
void BSImagespaceShader_dtor(BSImagespaceShaderTemporalAAPowerArmorPipboy* shader);

BSImagespaceShaderTemporalAAPowerArmorPipboy* BSImagespaceShaderTemporalAAPowerArmorPipboy_scalar_deleting_dtor(
    BSImagespaceShaderTemporalAAPowerArmorPipboy* shader, uint32_t deleteFlags)
{
    BSImagespaceShader_dtor(shader);
    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, shader, false);
    }
    return shader;
}
}   // namespace ns_BSImagespaceShaderTemporalAAPowerArmorPipboy_scalar_deleting_dtor

// @f4 0x142801150
namespace ns_BSImagespaceShaderTextureMask_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderTextureMask_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderTextureMask_scalar_deleting_dtor

// @f4 0x1428011b0
namespace ns_BSImagespaceShaderUpsampleDynamicResolution_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderUpsampleDynamicResolution_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderUpsampleDynamicResolution_scalar_deleting_dtor

// @f4 0x142801210
namespace ns_BSImagespaceShaderVLSApplication_scalar_deleting_dtor {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, int32_t alignment);

struct BSImagespaceShaderVLSApplication;
void BSImagespaceShader_dtor(BSImagespaceShaderVLSApplication* application);

inline void FreeMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
}

// Scalar deleting destructor: destroys the application and frees it when bit 0 of the flags is set.
BSImagespaceShaderVLSApplication* BSImagespaceShaderVLSApplication_scalar_deleting_dtor(BSImagespaceShaderVLSApplication* application, uint32_t flags)
{
    BSImagespaceShader_dtor(application);
    if (flags & 1)
    {
        FreeMemory(application);
    }
    return application;
}
}   // namespace ns_BSImagespaceShaderVLSApplication_scalar_deleting_dtor

// @f4 0x142801270
namespace ns_BSImagespaceShaderVLSComposite_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderVLSComposite_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderVLSComposite_scalar_deleting_dtor

// @f4 0x1428012d0
namespace ns_BSImagespaceShaderVLSScatterAccum_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderVLSScatterAccum_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderVLSScatterAccum_scalar_deleting_dtor

// @f4 0x142801330
namespace ns_BSImagespaceShaderVLSSliceCoord_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderVLSSliceCoord_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderVLSSliceCoord_scalar_deleting_dtor

// @f4 0x142801390
namespace ns_BSImagespaceShaderVLSSliceInterp_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderVLSSliceInterp_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderVLSSliceInterp_scalar_deleting_dtor

// @f4 0x1428013f0
namespace ns_BSImagespaceShaderVLSSliceScatterInterp_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderVLSSliceScatterInterp_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderVLSSliceScatterInterp_scalar_deleting_dtor

// @f4 0x142801450
namespace ns_BSImagespaceShaderVLSSliceScatterRay_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderVLSSliceScatterRay_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderVLSSliceScatterRay_scalar_deleting_dtor

// @f4 0x1428014b0
namespace ns_BSImagespaceShaderVLSSliceStencil_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderVLSSliceStencil_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderVLSSliceStencil_scalar_deleting_dtor

// @f4 0x142801510
namespace ns_BSImagespaceShaderVLSSpotLight_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderVLSSpotLight_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderVLSSpotLight_scalar_deleting_dtor

// @f4 0x142801570
namespace ns_BSImagespaceShaderVatsTarget_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderVatsTarget_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderVatsTarget_scalar_deleting_dtor

// @f4 0x1428015d0
namespace ns_BSImagespaceShaderVatsTargetDebug_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderVatsTargetDebug_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderVatsTargetDebug_scalar_deleting_dtor

// @f4 0x142801630
namespace ns_BSImagespaceShaderWaterBlendHeightmaps_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderWaterBlendHeightmaps_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderWaterBlendHeightmaps_scalar_deleting_dtor

// @f4 0x142801690
namespace ns_BSImagespaceShaderWaterDisplacementClearSimulation_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderWaterDisplacementClearSimulation_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderWaterDisplacementClearSimulation_scalar_deleting_dtor

// @f4 0x1428016f0
namespace ns_BSImagespaceShaderWaterDisplacementNormals_scalar_deleting_dtor {
struct ImagespaceShader;
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSImagespaceShader_dtor(ImagespaceShader* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, uint32_t options);

ImagespaceShader* BSImagespaceShaderWaterDisplacementNormals_scalar_deleting_dtor(ImagespaceShader* object, uint32_t deleteFlags)
{
    BSImagespaceShader_dtor(object);
    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSImagespaceShaderWaterDisplacementNormals_scalar_deleting_dtor

// @f4 0x142801750
namespace ns_BSImagespaceShaderWaterDisplacementRainRipple_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderWaterDisplacementRainRipple_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderWaterDisplacementRainRipple_scalar_deleting_dtor

// @f4 0x1428017b0
namespace ns_BSImagespaceShaderWaterDisplacementTexOffset_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderWaterDisplacementTexOffset_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderWaterDisplacementTexOffset_scalar_deleting_dtor

// @f4 0x142801810
namespace ns_BSImagespaceShaderWaterDisplacementWadingRipple_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderWaterDisplacementWadingRipple_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderWaterDisplacementWadingRipple_scalar_deleting_dtor

// @f4 0x142801870
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderWaterRainHeightmap_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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

// @f4 0x1428018d0
namespace ns_BSImagespaceShaderWaterSmoothHeightmap_scalar_deleting_dtor {
struct MemoryManager;
struct ImagespaceShader;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSImagespaceShader_dtor(ImagespaceShader* shader);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

ImagespaceShader* BSImagespaceShaderWaterSmoothHeightmap_scalar_deleting_dtor(ImagespaceShader* shader, uint32_t destructionFlags)
{
    BSImagespaceShader_dtor(shader);
    if (destructionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, shader, false);
    }
    return shader;
}
}   // namespace ns_BSImagespaceShaderWaterSmoothHeightmap_scalar_deleting_dtor

// @f4 0x142801930
namespace ns_BSImagespaceShaderWaterWadingHeightmap_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderWaterWadingHeightmap_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderWaterWadingHeightmap_scalar_deleting_dtor

// @f4 0x142801990
namespace ns_ImageSpaceLUTData_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void ImageSpaceLUTData_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* ImageSpaceLUTData_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    ImageSpaceLUTData_dtor(apArg1, apArg2);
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
}   // namespace ns_ImageSpaceLUTData_scalar_deleting_dtor

// @f4 0x1428019f0  bscore/BSTArray.inl:584
namespace ns_BSTArray_char_BSTArrayHeapAllocator_Add_ImageSpaceManager {
// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(char* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t CharPtrArray::Add(char* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(char*));
    if (index != (uint32_t)-1) {
        new (&static_cast<char**>(data)[index]) char*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_char_BSTArrayHeapAllocator_Add_ImageSpaceManager

// @f4 0x142801a70  bsgraphics/win32/BSGraphicsRenderer.inl:1731
namespace ns_BSGraphics_Renderer_ApplyConstantGroupPS {
// src: PC_PDB_2019 0x142801a70

// Private stand-ins until include/ has the types.

namespace BSGraphics
{
// src: PDB 1.10.155 (enumerators)
enum ConstantGroupLevel
{
    CONSTANT_GROUP_LEVEL_TECHNIQUE = 0,
    CONSTANT_GROUP_LEVEL_MATERIAL = 1,
    CONSTANT_GROUP_LEVEL_GEOMETRY = 2,
    CONSTANT_GROUP_LEVEL_COUNT = 3
};

// src: PDB 1.10.155 (member)
class ConstantGroup
{
public:
    ID3D11Buffer* pBuffer;
    uint8_t unknown008[0x10];
};

// src: PDB 1.10.155 (member, size 0x910)
struct RendererShadowState
{
    uint8_t unknown000[0x638];
    ID3D11Buffer* pPixelConstantBuffer[3];
    uint8_t unknown650[0x2C0];
};

// src: PDB 1.10.155 (member)
class Context
{
public:
    uint8_t unknown0000[0x1B70];
    RendererShadowState ShadowState;
    uint8_t unknown2480[0xB70];
};

// src: PDB 1.10.155 (CheckCurrentThread)
void CheckCurrentThread();
}

extern __declspec(thread) BSGraphics::Context* BSGraphics_pCurContext;  // BSGraphics::pCurContext (src: PDB 1.10.155)
extern BSGraphics::Context* BSGraphics_pDefaultContext;                     // BSGraphics::pDefaultContext (src: PDB 1.10.155)
extern __declspec(thread) ID3D11DeviceContext* BSGraphics_pContext;  // this thread's device context

namespace BSGraphics
{
// The renderer state of this thread's context, else of the default context.
inline RendererShadowState& GetRendererShadowState()
{
    Context* pcontext = BSGraphics_pCurContext;
    return pcontext ? pcontext->ShadowState : BSGraphics_pDefaultContext->ShadowState;
}

// src: PDB 1.10.155 (ApplyConstantGroupPS and its parameters)
class Renderer
{
public:
    void ApplyConstantGroupPS(ConstantGroup* apConstantGroup, ConstantGroupLevel aeLevel);
};

void Renderer::ApplyConstantGroupPS(ConstantGroup* apConstantGroup, ConstantGroupLevel aeLevel)
{
    CheckCurrentThread();
    RendererShadowState& rState = GetRendererShadowState();
    if (aeLevel >= CONSTANT_GROUP_LEVEL_COUNT || apConstantGroup->pBuffer != rState.pPixelConstantBuffer[aeLevel])
    {
        BSGraphics_pContext->PSSetConstantBuffers(aeLevel, 1, &apConstantGroup->pBuffer);
        if (aeLevel < CONSTANT_GROUP_LEVEL_COUNT)
            rState.pPixelConstantBuffer[aeLevel] = apConstantGroup->pBuffer;
    }
}
}
}   // namespace ns_BSGraphics_Renderer_ApplyConstantGroupPS

// @f4 0x142801b10  bsgraphics/win32/BSGraphicsRenderer.inl:1752
namespace ns_BSGraphics_Renderer_ApplyConstantGroupVSPS {
// src: PC_PDB_2019 0x142801b10
// void BSGraphics::Renderer::ApplyConstantGroupVSPS(ConstantGroup*, ConstantGroup*, ConstantGroupLevel)
// (BSShader/ImageSpaceManager.cpp): binds the vertex and pixel shader constant buffers of a group level on the
// thread's device context, skipping a stage whose buffer the shadow state already holds.

struct ID3D11Buffer;

// src: Direct3D 11 SDK (ID3D11DeviceContext, vtable order up to PSSetConstantBuffers; arguments of the
// methods not used here are left out)
struct ID3D11DeviceContext
{
    virtual long __stdcall QueryInterface() = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
    virtual void __stdcall GetDevice() = 0;
    virtual long __stdcall GetPrivateData() = 0;
    virtual long __stdcall SetPrivateData() = 0;
    virtual long __stdcall SetPrivateDataInterface() = 0;
    virtual void __stdcall VSSetConstantBuffers(unsigned int StartSlot, unsigned int NumBuffers,
        ID3D11Buffer* const* ppConstantBuffers) = 0;
    virtual void __stdcall PSSetShaderResources() = 0;
    virtual void __stdcall PSSetShader() = 0;
    virtual void __stdcall PSSetSamplers() = 0;
    virtual void __stdcall VSSetShader() = 0;
    virtual void __stdcall DrawIndexed() = 0;
    virtual void __stdcall Draw() = 0;
    virtual long __stdcall Map() = 0;
    virtual void __stdcall Unmap() = 0;
    virtual void __stdcall PSSetConstantBuffers(unsigned int StartSlot, unsigned int NumBuffers,
        ID3D11Buffer* const* ppConstantBuffers) = 0;
};

namespace BSGraphics {

// src: PC_PDB_2019 (BSGraphics::ConstantGroup, 24 bytes)
class ConstantGroup
{
public:
    ID3D11Buffer* pBuffer;         // 00
    float* pData;                  // 08
    bool DataIsCpuWorkBuffer;      // 10
};

enum ConstantGroupLevel
{
};

// Renderer state as last set (layout reduced to what this needs).
struct RendererShadowState
{
    char unk000[0x620];
    ID3D11Buffer* VSConstantBuffers[3];   // 620
    ID3D11Buffer* PSConstantBuffers[3];   // 638
};

// The renderer context; the shadow state sits at +0x1b70.
struct Context
{
    char unk0000[0x1b70];
    RendererShadowState ShadowState;   // 1b70
};

void CheckCurrentThread();

}   // namespace BSGraphics

extern __declspec(thread) BSGraphics::Context* BSGraphics_pCurContext;   // the thread's current renderer context
extern __declspec(thread) ID3D11DeviceContext* BSGraphics_pContext;   // the thread's device context
extern BSGraphics::Context* BSGraphics_pDefaultContext;                       // the default renderer context

namespace BSGraphics {

inline RendererShadowState* GetCurrentShadowState()
{
    Context* context = BSGraphics_pCurContext;
    if (context)
        return &context->ShadowState;
    return &BSGraphics_pDefaultContext->ShadowState;
}

// src: PC_PDB_2019 (BSGraphics::Renderer)
class Renderer
{
public:
    void ApplyConstantGroupVSPS(ConstantGroup* apConstantGroupVS, ConstantGroup* apConstantGroupPS,
        ConstantGroupLevel aeLevel);
};

void Renderer::ApplyConstantGroupVSPS(ConstantGroup* apConstantGroupVS, ConstantGroup* apConstantGroupPS,
    ConstantGroupLevel aeLevel)
{
    CheckCurrentThread();
    RendererShadowState* pState = GetCurrentShadowState();
    if (aeLevel >= ::BSGraphics::CONSTANT_GROUP_LEVEL_COUNT || apConstantGroupVS->pBuffer != pState->VSConstantBuffers[aeLevel])
    {
        BSGraphics_pContext->VSSetConstantBuffers(aeLevel, 1, &apConstantGroupVS->pBuffer);
        if (aeLevel < ::BSGraphics::CONSTANT_GROUP_LEVEL_COUNT)
            pState->VSConstantBuffers[aeLevel] = apConstantGroupVS->pBuffer;
    }
    if (aeLevel >= ::BSGraphics::CONSTANT_GROUP_LEVEL_COUNT || apConstantGroupPS->pBuffer != pState->PSConstantBuffers[aeLevel])
    {
        BSGraphics_pContext->PSSetConstantBuffers(aeLevel, 1, &apConstantGroupPS->pBuffer);
        if (aeLevel < ::BSGraphics::CONSTANT_GROUP_LEVEL_COUNT)
            pState->PSConstantBuffers[aeLevel] = apConstantGroupPS->pBuffer;
    }
}

}   // namespace BSGraphics
}   // namespace ns_BSGraphics_Renderer_ApplyConstantGroupVSPS

// @f4 0x142801c50  bsshader/ImageSpaceEffect.h:59
namespace ns_ImageSpaceEffect_BorrowTextures {
class BSImagespaceShaderVatsTargetDebug;

void ImageSpaceEffect_BorrowTextures(BSImagespaceShaderVatsTargetDebug*)
{
}
}   // namespace ns_ImageSpaceEffect_BorrowTextures

// @f4 0x142801c60  bsgraphics/win32/BSGraphicsRenderer.inl:1336
namespace ns_BSGraphics_Renderer_ClearTextureStencil {
struct RenderState {
    uint32_t flags;             // 0x00
    char pad04[0x10];
    uint32_t dirty;             // 0x14
    char pad18[0x11];
    uint8_t clean;              // 0x29
    char pad2a[0x3e0 - 0x2a];
    void* values[32];           // 0x3e0
};

struct Context {
    char pad[0x1b70];
    RenderState state;
};

extern __declspec(thread) Context* BSGraphics_pCurContext;
extern Context* BSGraphics_pDefaultContext;

void BSGraphics_Renderer_ClearTextureStencil(void* unused, uint32_t auiStage)
{
    RenderState& s = BSGraphics_pCurContext ? BSGraphics_pCurContext->state : BSGraphics_pDefaultContext->state;
    if (s.values[auiStage] != 0) {
        s.values[auiStage] = 0;
        s.clean = 0;
        s.dirty |= 1 << auiStage;
        s.flags |= 1;
    }
}
}   // namespace ns_BSGraphics_Renderer_ClearTextureStencil

// @f4 0x142801cd0  bsshader/shaders/BSImagespaceShaderCopy.h:74
namespace ns_BSImagespaceShaderCopy_CopyRenderTarget {
// src: PC_PDB_2019 0x142801cd0 (declaration types; members are read and written at byte offsets)

extern __declspec(thread) uint8_t BSGraphics_pCurContext[];
extern uint64_t BSGraphics_pDefaultContext;
extern uint64_t ImageSpaceManager_pInstance;
extern uint8_t BSGraphics_gRenderTargetManager[];
extern uint8_t BSGraphics_gRenderer[];
bool BSBatchRenderer_BeginPass(uint32_t, uint8_t*);
void BSGraphics_Renderer_DrawTriShape_BSGraphicsRenderer(uint8_t*, uint8_t*, uint32_t, uint32_t);
void BSGraphics_RenderTargetManager_SetCurrentRenderTarget(uint8_t*, int32_t, int32_t, int32_t);
void BSGraphics_RenderTargetManager_SetCurrentViewportForceToRenderTargetDimensions(uint8_t*);
void BSGraphics_RenderTargetManager_SetTextureRenderTarget_BSGraphicsRenderTargetManager(uint8_t*, uint32_t, int32_t, bool);
void BSBatchRenderer_EndPass();
void BSShader_EndTechnique(uint8_t*);

void BSImagespaceShaderCopy_CopyRenderTarget(uint8_t* self, int32_t aDest, int32_t aSrc)
{
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    BSGraphics_RenderTargetManager_SetCurrentRenderTarget(BSGraphics_gRenderTargetManager, 0, aDest, BSGraphics::SRTM_NO_CLEAR);
    BSGraphics_RenderTargetManager_SetCurrentViewportForceToRenderTargetDimensions(BSGraphics_gRenderTargetManager);
    BSBatchRenderer_BeginPass(0, self);
    BSGraphics_RenderTargetManager_SetTextureRenderTarget_BSGraphicsRenderTargetManager(BSGraphics_gRenderTargetManager, 0, aSrc, false);
    BSGraphics_Renderer_DrawTriShape_BSGraphicsRenderer(BSGraphics_gRenderer, (uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)ImageSpaceManager_pInstance + 0x28) + 0x148), 0, *(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)ImageSpaceManager_pInstance + 0x28) + 0x160));
    if ((*(uint64_t*)(BSGraphics_pCurContext) != (uint64_t)0)) {
        v0 = (*(uint64_t*)(BSGraphics_pCurContext) + (uint64_t)0x1b70);
    } else {
        v0 = (BSGraphics_pDefaultContext + (uint64_t)0x1b70);
    }
    if ((*(uint64_t*)((uint8_t*)(uint8_t*)v0 + 0x3e0) != (uint64_t)0)) {
        *(uint32_t*)((uint8_t*)(uint8_t*)v0 + 0x14) = (*(uint32_t*)((uint8_t*)(uint8_t*)v0 + 0x14) | 1);
        *(uint64_t*)((uint8_t*)(uint8_t*)v0 + 0x3e0) = (uint64_t)0;
    }
    if ((*(uint64_t*)(BSGraphics_pCurContext) != (uint64_t)0)) {
        v1 = (*(uint64_t*)(BSGraphics_pCurContext) + (uint64_t)0x1b70);
    } else {
        v1 = (BSGraphics_pDefaultContext + (uint64_t)0x1b70);
    }
    if ((*(uint32_t*)((uint8_t*)(uint8_t*)v1 + 0xd0) != 1)) {
        *(uint32_t*)((uint8_t*)(uint8_t*)v1) = (*(uint32_t*)((uint8_t*)(uint8_t*)v1) | 0x10);
        *(uint32_t*)((uint8_t*)(uint8_t*)v1 + 0xd0) = 1;
    }
    if ((*(uint64_t*)(BSGraphics_pCurContext) != (uint64_t)0)) {
        v2 = (*(uint64_t*)(BSGraphics_pCurContext) + (uint64_t)0x1b70);
    } else {
        v2 = (BSGraphics_pDefaultContext + (uint64_t)0x1b70);
    }
    if ((*(uint32_t*)((uint8_t*)(uint8_t*)v2 + 0xa8) != 3)) {
        *(uint32_t*)((uint8_t*)(uint8_t*)v2) = (*(uint32_t*)((uint8_t*)(uint8_t*)v2) | 4);
        *(uint32_t*)((uint8_t*)(uint8_t*)v2 + 0xa8) = 3;
    }
    BSShader_EndTechnique(self);
    BSBatchRenderer_EndPass();
}
}   // namespace ns_BSImagespaceShaderCopy_CopyRenderTarget

// @f4 0x142801e40  bsgraphics/win32/BSGraphicsRenderer.inl:1694
namespace ns_BSGraphics_Renderer_FlushConstantGroup {
uint64_t BSGraphics_CheckCurrentThread();
class DispatchInterface_66 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual uint64_t Unmap(uint64_t, uint32_t) = 0;
};
class ID3D11DeviceContext {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual uint64_t Unmap(uint64_t, uint32_t) = 0;
};

extern __declspec(thread) uint64_t BSGraphics_pContext;

void BSGraphics_Renderer_FlushConstantGroup(uint64_t self, uint64_t apConstantGroup1, uint64_t apConstantGroup2)
{
    BSGraphics_CheckCurrentThread();
    const uint64_t value261 = *reinterpret_cast<const uint64_t*>(apConstantGroup1);
    if (!(value261 == 0)) {
        const uint64_t value611 = BSGraphics_pContext;
        const uint64_t value651 = *reinterpret_cast<const uint64_t*>(value611);
        reinterpret_cast<ID3D11DeviceContext*>(value611)->Unmap(value261, 0);
    }
    const uint64_t value711 = *reinterpret_cast<const uint64_t*>(apConstantGroup2);
    if (!(value711 == 0)) {
        const uint64_t value951 = BSGraphics_pContext;
        const uint64_t value991 = *reinterpret_cast<const uint64_t*>(value951);
        reinterpret_cast<DispatchInterface_66*>(value951)->Unmap(value711, 0);
    }
}
}   // namespace ns_BSGraphics_Renderer_FlushConstantGroup

// @f4 0x142801ed0  bsshader/BSShader.h:257
namespace ns_BSShader_GetBonesVertexConstant {
class BSImagespaceShaderVatsTargetDebug;

int BSShader_GetBonesVertexConstant(const BSImagespaceShaderVatsTargetDebug*)
{
    return 0;
}
}   // namespace ns_BSShader_GetBonesVertexConstant

// @f4 0x142801ee0  bsgraphics/win32/BSGraphicsRenderer.inl:106
namespace ns_BSGraphics_GetConstantGroup {
// Per-thread graphics state block; .tls + 0xb20 (template VA 0x146a8cb20).
extern __declspec(thread) void* BSGraphics_pCurContext;

namespace BSGraphics {
class PixelShader;
struct ConstantGroup;
enum ConstantGroupLevel : int {
    kLow = 0,
    kMedium = 1,
    kHigh = 2
};
ConstantGroup& GetConstantGroup(PixelShader* apShader, ConstantGroupLevel aeLevel);
}

extern "C" BSGraphics::ConstantGroup& BSGraphics_Context_GetConstantBuffer_PixelShader(
    void* group, BSGraphics::PixelShader* shader, int level);

// src: PC_PDB_2019 0x142801ee0
BSGraphics::ConstantGroup& BSGraphics::GetConstantGroup(
    PixelShader* apShader, ConstantGroupLevel aeLevel)
{
    return BSGraphics_Context_GetConstantBuffer_PixelShader(BSGraphics_pCurContext, apShader, (int)aeLevel);
}
}   // namespace ns_BSGraphics_GetConstantGroup

// @f4 0x142801f10  bsshader/BSLight.h:282
struct Object {
    char pad00[0x90];
    __m128 value;  // 90
};

// Copies the 16-byte vector at +0x90 out to result.
__m128* BSLight_GetDynamicPosition(Object* object, __m128* result)
{
    *result = object->value;
    return result;
}

// @f4 0x142801f20  bsshader/shaders/BSImagespaceShaderAlphaBlend.h:86
namespace ns_BSImagespaceShaderAlphaBlend_GetImagespaceFXMacros {
class BSImagespaceShaderAlphaBlend;
struct ShaderMacro {
    void* Name;
    void* Definition;
};

// src: reasoned - zero-initialises a two-pointer object and returns it.
ShaderMacro* BSImagespaceShaderAlphaBlend_GetImagespaceFXMacros(BSImagespaceShaderAlphaBlend* self, ShaderMacro* apMacros)
{
    apMacros->Name = 0;
    apMacros->Definition = 0;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderAlphaBlend_GetImagespaceFXMacros

// @f4 0x142801f30  bsshader/shaders/BSImagespaceShaderAmbientOcclusion.h:49
namespace ns_BSImagespaceShaderAmbientOcclusion_GetImagespaceFXMacros {
class BSImagespaceShaderAmbientOcclusion;
struct ShaderMacro {
    void* Name;
    void* Definition;
};

// src: reasoned - zero-initialises a two-pointer object and returns it.
ShaderMacro* BSImagespaceShaderAmbientOcclusion_GetImagespaceFXMacros(BSImagespaceShaderAmbientOcclusion* self, ShaderMacro* apMacros)
{
    apMacros->Name = 0;
    apMacros->Definition = 0;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderAmbientOcclusion_GetImagespaceFXMacros

// @f4 0x142801f40  bsshader/shaders/BSImagespaceShaderAmbientOcclusionBlur.h:56
namespace ns_BSImagespaceShaderAmbientOcclusionBlur_GetImagespaceFXMacros {
class BSImagespaceShaderAmbientOcclusionBlur;
struct ShaderMacro {
    void* first;
    void* second;
};

// src: reasoned - zero-initialises a two-pointer object and returns it.
ShaderMacro* BSImagespaceShaderAmbientOcclusionBlur_GetImagespaceFXMacros(BSImagespaceShaderAmbientOcclusionBlur* self, ShaderMacro* apMacros)
{
    apMacros->first = 0;
    apMacros->second = 0;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderAmbientOcclusionBlur_GetImagespaceFXMacros

// @f4 0x142801f50  bsshader/shaders/bsimagespaceshaderblur.h:218
namespace ns_BSImagespaceShaderBlur11_GetImagespaceFXMacros {
class BSImagespaceShaderBlur11;
struct Descriptor
{
    const char* unknown000;
    unsigned char* m_channelInfos_m_data;
    void* unknown010;
    void* unknown018;
};

extern unsigned char str_11[];

Descriptor* BSImagespaceShaderBlur11_GetImagespaceFXMacros(BSImagespaceShaderBlur11* object, Descriptor* apMacros)
{
    apMacros->unknown000 = "TEXTAP";
    apMacros->m_channelInfos_m_data = str_11;
    apMacros->unknown010 = nullptr;
    apMacros->unknown018 = nullptr;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderBlur11_GetImagespaceFXMacros

// @f4 0x142801f80  bsshader/shaders/bsimagespaceshaderblur.h:262
namespace ns_BSImagespaceShaderBlur13_GetImagespaceFXMacros {
struct Table;
extern const Table str_13;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "TEXTAP" entry.  src: STRING "TEXTAP"
Descriptor* BSImagespaceShaderBlur13_GetImagespaceFXMacros(Describer* describer, Descriptor* apMacros)
{
    apMacros->name = "TEXTAP";
    apMacros->table = &str_13;
    apMacros->first = 0;
    apMacros->second = 0;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderBlur13_GetImagespaceFXMacros

// @f4 0x142801fb0  bsshader/shaders/bsimagespaceshaderblur.h:309
namespace ns_BSImagespaceShaderBlur15_GetImagespaceFXMacros {
struct Table;
extern const Table str_15;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "TEXTAP" entry.  src: STRING "TEXTAP"
Descriptor* BSImagespaceShaderBlur15_GetImagespaceFXMacros(Describer* describer, Descriptor* apMacros)
{
    apMacros->name = "TEXTAP";
    apMacros->table = &str_15;
    apMacros->first = 0;
    apMacros->second = 0;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderBlur15_GetImagespaceFXMacros

// @f4 0x142801fe0  bsshader/shaders/bsimagespaceshaderblur.h:61
namespace ns_BSImagespaceShaderBlur3_GetImagespaceFXMacros {
class BSImagespaceShaderBlur3;
struct ShaderMacro // src: PDB 1.10.155
{
    const char *Name;
    const char *Definition;
};

extern const char str_TEXTAP[];  // "TEXTAP"
extern const char str_3[];  // "3"

// BSImagespaceShaderBlur3::GetImagespaceFXMacros  // src: PDB 1.10.155
ShaderMacro *BSImagespaceShaderBlur3_GetImagespaceFXMacros(
    BSImagespaceShaderBlur3* thisPtr,
    ShaderMacro *apMacros)
{
    apMacros->Name = str_TEXTAP;
    apMacros->Definition = str_3;
    apMacros[1].Name = nullptr;
    apMacros[1].Definition = nullptr;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderBlur3_GetImagespaceFXMacros

// @f4 0x142802010  bsshader/shaders/bsimagespaceshaderblur.h:97
namespace ns_BSImagespaceShaderBlur5_GetImagespaceFXMacros {
struct Table;
extern const Table str_5;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "TEXTAP" entry.  src: STRING "TEXTAP"
Descriptor* BSImagespaceShaderBlur5_GetImagespaceFXMacros(Describer* describer, Descriptor* apMacros)
{
    apMacros->name = "TEXTAP";
    apMacros->table = &str_5;
    apMacros->first = 0;
    apMacros->second = 0;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderBlur5_GetImagespaceFXMacros

// @f4 0x142802040  bsshader/shaders/bsimagespaceshaderblur.h:135
namespace ns_BSImagespaceShaderBlur7_GetImagespaceFXMacros {
struct Table;
extern const Table str_7;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "TEXTAP" entry.  src: STRING "TEXTAP"
Descriptor* BSImagespaceShaderBlur7_GetImagespaceFXMacros(Describer* describer, Descriptor* apMacros)
{
    apMacros->name = "TEXTAP";
    apMacros->table = &str_7;
    apMacros->first = 0;
    apMacros->second = 0;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderBlur7_GetImagespaceFXMacros

// @f4 0x142802070  bsshader/shaders/bsimagespaceshaderblur.h:175
namespace ns_BSImagespaceShaderBlur9_GetImagespaceFXMacros {
class BSImagespaceShaderBlur9;
struct Descriptor
{
    const char* unknown000;
    unsigned char* m_channelInfos_m_data;
    const char* unknown010;
    unsigned char* unknown018;
    void* unknown020;
    void* unknown028;
};

extern unsigned char str_9[];
extern unsigned char str_empty[];

Descriptor* BSImagespaceShaderBlur9_GetImagespaceFXMacros(BSImagespaceShaderBlur9* object, Descriptor* apMacros)
{
    apMacros->unknown000 = "TEXTAP";
    apMacros->m_channelInfos_m_data = str_9;
    apMacros->unknown010 = "COLORRANGE";
    apMacros->unknown018 = str_empty;
    apMacros->unknown020 = nullptr;
    apMacros->unknown028 = nullptr;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderBlur9_GetImagespaceFXMacros

// @f4 0x1428020b0  bsshader/shaders/bsimagespaceshaderblurcs.h:241
namespace ns_BSImagespaceShaderBlurX11_480CS_GetImagespaceFXMacros {
extern const char str_TEXTAP[];
extern const char str_11[];
extern const char str_GRIDSIZE_X[];
extern const char str_480[];

// src: REASONED stores four referenced strings and clears the two unused descriptor slots.
const char** BuildStringDescriptor(const void*, const char** apMacros) {
    apMacros[0] = str_TEXTAP;
    apMacros[1] = str_11;
    apMacros[2] = str_GRIDSIZE_X;
    apMacros[3] = str_480;
    apMacros[4] = nullptr;
    apMacros[5] = nullptr;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderBlurX11_480CS_GetImagespaceFXMacros

// @f4 0x1428020f0  bsshader/shaders/bsimagespaceshaderblurcs.h:200
namespace ns_BSImagespaceShaderBlurX13_480CS_GetImagespaceFXMacros {
extern const char str_TEXTAP[];
extern const char str_13[];
extern const char str_GRIDSIZE_X[];
extern const char str_480[];

// src: REASONED stores four referenced strings and clears the two unused descriptor slots.
const char** BuildStringDescriptor(const void*, const char** apMacros) {
    apMacros[0] = str_TEXTAP;
    apMacros[1] = str_13;
    apMacros[2] = str_GRIDSIZE_X;
    apMacros[3] = str_480;
    apMacros[4] = nullptr;
    apMacros[5] = nullptr;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderBlurX13_480CS_GetImagespaceFXMacros

// @f4 0x142802130  bsshader/shaders/bsimagespaceshaderblurcs.h:157
namespace ns_BSImagespaceShaderBlurX15_480CS_GetImagespaceFXMacros {
extern const char str_TEXTAP[];
extern const char str_15[];
extern const char str_GRIDSIZE_X[];
extern const char str_480[];

// src: REASONED stores four referenced strings and clears the two unused descriptor slots.
const char** BuildStringDescriptor(const void*, const char** apMacros) {
    apMacros[0] = str_TEXTAP;
    apMacros[1] = str_15;
    apMacros[2] = str_GRIDSIZE_X;
    apMacros[3] = str_480;
    apMacros[4] = nullptr;
    apMacros[5] = nullptr;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderBlurX15_480CS_GetImagespaceFXMacros

// @f4 0x142802170  bsshader/shaders/bsimagespaceshaderblurcs.h:385
namespace ns_BSImagespaceShaderBlurX3_480CS_GetImagespaceFXMacros {
extern const char str_TEXTAP[];
extern const char str_3[];
extern const char str_GRIDSIZE_X[];
extern const char str_480[];

// src: REASONED stores four referenced strings and clears the two unused descriptor slots.
const char** BuildStringDescriptor(const void*, const char** apMacros) {
    apMacros[0] = str_TEXTAP;
    apMacros[1] = str_3;
    apMacros[2] = str_GRIDSIZE_X;
    apMacros[3] = str_480;
    apMacros[4] = nullptr;
    apMacros[5] = nullptr;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderBlurX3_480CS_GetImagespaceFXMacros

// @f4 0x1428021b0  bsshader/shaders/bsimagespaceshaderblurcs.h:352
namespace ns_BSImagespaceShaderBlurX5_480CS_GetImagespaceFXMacros {
extern const char str_TEXTAP[];
extern const char str_5[];
extern const char str_GRIDSIZE_X[];
extern const char str_480[];

// src: REASONED stores four referenced strings and clears the two unused descriptor slots.
const char** BuildStringDescriptor(const void*, const char** apMacros) {
    apMacros[0] = str_TEXTAP;
    apMacros[1] = str_5;
    apMacros[2] = str_GRIDSIZE_X;
    apMacros[3] = str_480;
    apMacros[4] = nullptr;
    apMacros[5] = nullptr;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderBlurX5_480CS_GetImagespaceFXMacros

// @f4 0x1428021f0  bsshader/shaders/bsimagespaceshaderblurcs.h:317
namespace ns_BSImagespaceShaderBlurX7_480CS_GetImagespaceFXMacros {
extern const char str_TEXTAP[];
extern const char str_7[];
extern const char str_GRIDSIZE_X[];
extern const char str_480[];

// src: REASONED stores four referenced strings and clears the two unused descriptor slots.
const char** BuildStringDescriptor(const void*, const char** apMacros) {
    apMacros[0] = str_TEXTAP;
    apMacros[1] = str_7;
    apMacros[2] = str_GRIDSIZE_X;
    apMacros[3] = str_480;
    apMacros[4] = nullptr;
    apMacros[5] = nullptr;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderBlurX7_480CS_GetImagespaceFXMacros

// @f4 0x142802230  bsshader/shaders/bsimagespaceshaderblurcs.h:280
namespace ns_BSImagespaceShaderBlurX9_480CS_GetImagespaceFXMacros {
extern const char str_TEXTAP[];
extern const char str_9[];
extern const char str_GRIDSIZE_X[];
extern const char str_480[];

// src: REASONED stores four referenced strings and clears the two unused descriptor slots.
const char** BuildStringDescriptor(const void*, const char** apMacros) {
    apMacros[0] = str_TEXTAP;
    apMacros[1] = str_9;
    apMacros[2] = str_GRIDSIZE_X;
    apMacros[3] = str_480;
    apMacros[4] = nullptr;
    apMacros[5] = nullptr;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderBlurX9_480CS_GetImagespaceFXMacros

// @f4 0x142802270  bsshader/shaders/bsimagespaceshaderblurcs.h:514
namespace ns_BSImagespaceShaderBlurY11_270CS_GetImagespaceFXMacros {
extern const char str_TEXTAP[];
extern const char str_11[];
extern const char str_GRIDSIZE_Y[];
extern const char str_270[];

// src: REASONED stores four referenced strings and clears the two unused descriptor slots.
const char** BuildStringDescriptor(const void*, const char** apMacros) {
    apMacros[0] = str_TEXTAP;
    apMacros[1] = str_11;
    apMacros[2] = str_GRIDSIZE_Y;
    apMacros[3] = str_270;
    apMacros[4] = nullptr;
    apMacros[5] = nullptr;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderBlurY11_270CS_GetImagespaceFXMacros

// @f4 0x1428022b0  bsshader/shaders/bsimagespaceshaderblurcs.h:473
namespace ns_BSImagespaceShaderBlurY13_270CS_GetImagespaceFXMacros {
extern const char str_TEXTAP[];
extern const char str_13[];
extern const char str_GRIDSIZE_Y[];
extern const char str_270[];

// src: REASONED stores four referenced strings and clears the two unused descriptor slots.
const char** BuildStringDescriptor(const void*, const char** apMacros) {
    apMacros[0] = str_TEXTAP;
    apMacros[1] = str_13;
    apMacros[2] = str_GRIDSIZE_Y;
    apMacros[3] = str_270;
    apMacros[4] = nullptr;
    apMacros[5] = nullptr;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderBlurY13_270CS_GetImagespaceFXMacros

// @f4 0x1428022f0  bsshader/shaders/bsimagespaceshaderblurcs.h:430
namespace ns_BSImagespaceShaderBlurY15_270CS_GetImagespaceFXMacros {
extern const char str_TEXTAP[];
extern const char str_13[];
extern const char str_GRIDSIZE_Y[];
extern const char str_270[];

// src: REASONED stores four referenced strings and clears the two unused descriptor slots.
const char** BuildStringDescriptor(const void*, const char** apMacros) {
    apMacros[0] = str_TEXTAP;
    apMacros[1] = str_13;
    apMacros[2] = str_GRIDSIZE_Y;
    apMacros[3] = str_270;
    apMacros[4] = nullptr;
    apMacros[5] = nullptr;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderBlurY15_270CS_GetImagespaceFXMacros

// @f4 0x142802330  bsshader/shaders/bsimagespaceshaderblurcs.h:658
namespace ns_BSImagespaceShaderBlurY3_270CS_GetImagespaceFXMacros {
extern const char str_TEXTAP[];
extern const char str_3[];
extern const char str_GRIDSIZE_Y[];
extern const char str_270[];

// src: REASONED stores four referenced strings and clears the two unused descriptor slots.
const char** BuildStringDescriptor(const void*, const char** apMacros) {
    apMacros[0] = str_TEXTAP;
    apMacros[1] = str_3;
    apMacros[2] = str_GRIDSIZE_Y;
    apMacros[3] = str_270;
    apMacros[4] = nullptr;
    apMacros[5] = nullptr;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderBlurY3_270CS_GetImagespaceFXMacros

// @f4 0x142802370  bsshader/shaders/bsimagespaceshaderblurcs.h:625
namespace ns_BSImagespaceShaderBlurY5_270CS_GetImagespaceFXMacros {
extern const char str_TEXTAP[];
extern const char str_5[];
extern const char str_GRIDSIZE_Y[];
extern const char str_270[];

// src: REASONED stores four referenced strings and clears the two unused descriptor slots.
const char** BuildStringDescriptor(const void*, const char** apMacros) {
    apMacros[0] = str_TEXTAP;
    apMacros[1] = str_5;
    apMacros[2] = str_GRIDSIZE_Y;
    apMacros[3] = str_270;
    apMacros[4] = nullptr;
    apMacros[5] = nullptr;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderBlurY5_270CS_GetImagespaceFXMacros

// @f4 0x1428023b0  bsshader/shaders/bsimagespaceshaderblurcs.h:590
namespace ns_BSImagespaceShaderBlurY7_270CS_GetImagespaceFXMacros {
extern const char str_TEXTAP[];
extern const char str_7[];
extern const char str_GRIDSIZE_Y[];
extern const char str_270[];

// src: REASONED stores four referenced strings and clears the two unused descriptor slots.
const char** BuildStringDescriptor(const void*, const char** apMacros) {
    apMacros[0] = str_TEXTAP;
    apMacros[1] = str_7;
    apMacros[2] = str_GRIDSIZE_Y;
    apMacros[3] = str_270;
    apMacros[4] = nullptr;
    apMacros[5] = nullptr;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderBlurY7_270CS_GetImagespaceFXMacros

// @f4 0x1428023f0  bsshader/shaders/bsimagespaceshaderblurcs.h:553
namespace ns_BSImagespaceShaderBlurY9_270CS_GetImagespaceFXMacros {
extern const char str_TEXTAP[];
extern const char str_9[];
extern const char str_GRIDSIZE_Y[];
extern const char str_270[];

// src: REASONED stores four referenced strings and clears the two unused descriptor slots.
const char** BuildStringDescriptor(const void*, const char** apMacros) {
    apMacros[0] = str_TEXTAP;
    apMacros[1] = str_9;
    apMacros[2] = str_GRIDSIZE_Y;
    apMacros[3] = str_270;
    apMacros[4] = nullptr;
    apMacros[5] = nullptr;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderBlurY9_270CS_GetImagespaceFXMacros

// @f4 0x142802430  bsshader/shaders/bsimagespaceshaderbokehdepthoffield.h:72
namespace ns_BSImagespaceShaderBokehDepthOfFieldPass1_GetImagespaceFXMacros {
class BSImagespaceShaderBokehDepthOfFieldPass1;
extern const unsigned char str_empty[];
extern const char str_COC_GENERATION[];  // "COC_GENERATION"

struct ShaderMacro
{
    const char* Name;
    const char* Definition;
};

// BSImagespaceShaderBokehDepthOfFieldPass1::GetImagespaceFXMacros  // src: PDB 1.10.155
ShaderMacro* BSImagespaceShaderBokehDepthOfFieldPass1_GetImagespaceFXMacros(BSImagespaceShaderBokehDepthOfFieldPass1* aSelf, ShaderMacro* apMacros)
{
    apMacros[0].Name = str_COC_GENERATION;
    apMacros[0].Definition = (const char*)str_empty;
    apMacros[1].Name = nullptr;
    apMacros[1].Definition = nullptr;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderBokehDepthOfFieldPass1_GetImagespaceFXMacros

// @f4 0x142802460  bsshader/shaders/bsimagespaceshaderbokehdepthoffield.h:105
namespace ns_BSImagespaceShaderBokehDepthOfFieldPass2_GetImagespaceFXMacros {
struct Table;
extern const Table str_empty;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "HORIZONTAL_BLUR" entry.  src: STRING "HORIZONTAL_BLUR"
Descriptor* BSImagespaceShaderBokehDepthOfFieldPass2_GetImagespaceFXMacros(Describer* describer, Descriptor* apMacros)
{
    apMacros->name = "HORIZONTAL_BLUR";
    apMacros->table = &str_empty;
    apMacros->first = 0;
    apMacros->second = 0;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderBokehDepthOfFieldPass2_GetImagespaceFXMacros

// @f4 0x142802490  bsshader/shaders/bsimagespaceshaderbokehdepthoffield.h:138
namespace ns_BSImagespaceShaderBokehDepthOfFieldPass3_GetImagespaceFXMacros {
struct Table;
extern const Table str_empty;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "VERTICAL_BLUR" entry.  src: STRING "VERTICAL_BLUR"
Descriptor* BSImagespaceShaderBokehDepthOfFieldPass3_GetImagespaceFXMacros(Describer* describer, Descriptor* apMacros)
{
    apMacros->name = "VERTICAL_BLUR";
    apMacros->table = &str_empty;
    apMacros->first = 0;
    apMacros->second = 0;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderBokehDepthOfFieldPass3_GetImagespaceFXMacros

// @f4 0x1428024c0  bsshader/shaders/bsimagespaceshaderbokehdepthoffield.h:176
namespace ns_BSImagespaceShaderBokehDepthOfFieldPass4_GetImagespaceFXMacros {
struct Table;
extern const Table str_empty;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "COMPOSITE" entry.  src: STRING "COMPOSITE"
Descriptor* BSImagespaceShaderBokehDepthOfFieldPass4_GetImagespaceFXMacros(Describer* describer, Descriptor* apMacros)
{
    apMacros->name = "COMPOSITE";
    apMacros->table = &str_empty;
    apMacros->first = 0;
    apMacros->second = 0;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderBokehDepthOfFieldPass4_GetImagespaceFXMacros

// @f4 0x1428024f0  bsshader/shaders/bsimagespaceshaderbokehdepthoffield.h:216
namespace ns_BSImagespaceShaderBokehDepthOfFieldPass4Fogged_GetImagespaceFXMacros {
struct ShaderMacroTable {
    ShaderMacro entries[3];
};

extern const char str_COMPOSITE[];
extern const char str_empty[];
extern const char str_FOGGED[];

struct BSImagespaceShaderBokehDepthOfFieldPass4Fogged {
    ShaderMacroTable GetImagespaceFXMacros();
};

ShaderMacroTable BSImagespaceShaderBokehDepthOfFieldPass4Fogged::GetImagespaceFXMacros()
{
    ShaderMacroTable defines = { {
        ShaderMacro(str_COMPOSITE, str_empty),
        ShaderMacro(str_FOGGED, str_empty),
        ShaderMacro(0, 0)
    } };
    return defines;
}
}   // namespace ns_BSImagespaceShaderBokehDepthOfFieldPass4Fogged_GetImagespaceFXMacros

// @f4 0x142802530  bsshader/shaders/bsimagespaceshaderblur.h:801
namespace ns_BSImagespaceShaderBrightPassBlur11_GetImagespaceFXMacros {
extern const char str_TEXTAP[];
extern const char str_11[];
extern const char str_BRIGHTPASS[];
extern const char str_empty[];

// src: REASONED stores the referenced strings and clears the two terminating descriptor slots.
const char** BSImagespaceShaderBrightPassBlur11_GetImagespaceFXMacros(const void*, const char** apMacros) {
    apMacros[0] = str_TEXTAP;
    apMacros[1] = str_11;
    apMacros[2] = str_BRIGHTPASS;
    apMacros[3] = str_empty;
    apMacros[4] = nullptr;
    apMacros[5] = nullptr;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderBrightPassBlur11_GetImagespaceFXMacros

// @f4 0x142802570  bsshader/shaders/bsimagespaceshaderblur.h:848
namespace ns_BSImagespaceShaderBrightPassBlur13_GetImagespaceFXMacros {
extern const char str_TEXTAP[];
extern const char str_13[];
extern const char str_BRIGHTPASS[];
extern const char str_empty[];

// src: REASONED stores the referenced strings and clears the two terminating descriptor slots.
const char** BuildStringDescriptor(const void*, const char** apMacros) {
    apMacros[0] = str_TEXTAP;
    apMacros[1] = str_13;
    apMacros[2] = str_BRIGHTPASS;
    apMacros[3] = str_empty;
    apMacros[4] = nullptr;
    apMacros[5] = nullptr;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderBrightPassBlur13_GetImagespaceFXMacros

// @f4 0x1428025b0  bsshader/shaders/bsimagespaceshaderblur.h:897
namespace ns_BSImagespaceShaderBrightPassBlur15_GetImagespaceFXMacros {
extern const char str_TEXTAP[];
extern const char str_15[];
extern const char str_BRIGHTPASS[];
extern const char str_empty[];

// src: REASONED stores the referenced strings and clears the two terminating descriptor slots.
const char** BuildStringDescriptor(const void*, const char** apMacros) {
    apMacros[0] = str_TEXTAP;
    apMacros[1] = str_15;
    apMacros[2] = str_BRIGHTPASS;
    apMacros[3] = str_empty;
    apMacros[4] = nullptr;
    apMacros[5] = nullptr;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderBrightPassBlur15_GetImagespaceFXMacros

// @f4 0x1428025f0  bsshader/shaders/bsimagespaceshaderblur.h:633
namespace ns_BSImagespaceShaderBrightPassBlur3_GetImagespaceFXMacros {
// A shader preprocessor define (D3D_SHADER_MACRO layout).
struct ShaderMacro {
    const char* name;
    const char* definition;
};

// Stand-in for BSImagespaceShaderBrightPassBlur3.
struct BSImagespaceShaderBrightPassBlur3 {
    ShaderMacro* BSImagespaceShaderBrightPassBlur3_GetImagespaceFXMacros(ShaderMacro* defines);
};

// src: RTTI - BSImagespaceShaderBrightPassBlur3, virtual function slot 17: the shader's defines, null-terminated.
ShaderMacro* BSImagespaceShaderBrightPassBlur3::BSImagespaceShaderBrightPassBlur3_GetImagespaceFXMacros(ShaderMacro* apMacros)
{
    apMacros[0].name = "TEXTAP";
    apMacros[0].definition = "3";
    apMacros[1].name = "BRIGHTPASS";
    apMacros[1].definition = "";
    apMacros[2].name = NULL;
    apMacros[2].definition = NULL;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderBrightPassBlur3_GetImagespaceFXMacros

// @f4 0x142802630  bsshader/shaders/bsimagespaceshaderblur.h:672
namespace ns_BSImagespaceShaderBrightPassBlur5_GetImagespaceFXMacros {
struct ShaderDefine
{
    const char* name;
    const char* definition;
};

extern const char str_5[];
extern const char str_empty[];

struct ImageSpaceShaderTechnique
{
    ShaderDefine* GetDefines(ShaderDefine* defines);
};

// src: reasoned name (fills the shader define list ending in a null entry)
ShaderDefine* ImageSpaceShaderTechnique::GetDefines(ShaderDefine* apMacros)
{
    apMacros[0].name = "TEXTAP";
    apMacros[0].definition = str_5;
    apMacros[1].name = "BRIGHTPASS";
    apMacros[1].definition = str_empty;
    apMacros[2].name = 0;
    apMacros[2].definition = 0;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderBrightPassBlur5_GetImagespaceFXMacros

// @f4 0x142802670  bsshader/shaders/bsimagespaceshaderblur.h:713
namespace ns_BSImagespaceShaderBrightPassBlur7_GetImagespaceFXMacros {
extern const char str_TEXTAP[];
extern const char str_7[];
extern const char str_BRIGHTPASS[];
extern const char str_empty[];

// src: REASONED stores the referenced strings and clears the two terminating descriptor slots.
const char** BuildStringDescriptor(const void*, const char** apMacros) {
    apMacros[0] = str_TEXTAP;
    apMacros[1] = str_7;
    apMacros[2] = str_BRIGHTPASS;
    apMacros[3] = str_empty;
    apMacros[4] = nullptr;
    apMacros[5] = nullptr;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderBrightPassBlur7_GetImagespaceFXMacros

// @f4 0x1428026b0  bsshader/shaders/bsimagespaceshaderblur.h:756
namespace ns_BSImagespaceShaderBrightPassBlur9_GetImagespaceFXMacros {
extern const char str_TEXTAP[];
extern const char str_9[];
extern const char str_BRIGHTPASS[];
extern const char str_empty[];

// src: REASONED stores the referenced strings and clears the two terminating descriptor slots.
const char** BuildStringDescriptor(const void*, const char** apMacros) {
    apMacros[0] = str_TEXTAP;
    apMacros[1] = str_9;
    apMacros[2] = str_BRIGHTPASS;
    apMacros[3] = str_empty;
    apMacros[4] = nullptr;
    apMacros[5] = nullptr;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderBrightPassBlur9_GetImagespaceFXMacros

// @f4 0x1428026f0  bsshader/shaders/bsimagespaceshaderblurcs.h:902
namespace ns_BSImagespaceShaderBrightPassBlurY11_270CS_GetImagespaceFXMacros {
class BSImagespaceShaderBrightPassBlurY11_270CS;
struct Descriptor
{
    const char* unknown000;
    unsigned char* m_channelInfos_m_data;
    const char* unknown010;
    unsigned char* unknown018;
    const char* unknown020;
    unsigned char* unknown028;
    void* unknown030;
    void* unknown038;
};

extern unsigned char str_11[];
extern unsigned char str_270[];
extern unsigned char str_empty[];

Descriptor* BSImagespaceShaderBrightPassBlurY11_270CS_GetImagespaceFXMacros(BSImagespaceShaderBrightPassBlurY11_270CS* object, Descriptor* apMacros)
{
    apMacros->unknown000 = "TEXTAP";
    apMacros->m_channelInfos_m_data = str_11;
    apMacros->unknown010 = "GRIDSIZE_Y";
    apMacros->unknown018 = str_270;
    apMacros->unknown020 = "BRIGHTPASS";
    apMacros->unknown028 = str_empty;
    apMacros->unknown030 = nullptr;
    apMacros->unknown038 = nullptr;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderBrightPassBlurY11_270CS_GetImagespaceFXMacros

// @f4 0x142802740  bsshader/shaders/bsimagespaceshaderblurcs.h:858
namespace ns_BSImagespaceShaderBrightPassBlurY13_270CS_GetImagespaceFXMacros {
extern const char str_TEXTAP[];
extern const char str_13[];
extern const char str_GRIDSIZE_Y[];
extern const char str_270[];
extern const char str_BRIGHTPASS[];
extern const char str_empty[];

// src: REASONED stores the referenced strings and clears the two terminating descriptor slots.
const char** BuildStringDescriptor(const void*, const char** apMacros) {
    apMacros[0] = str_TEXTAP;
    apMacros[1] = str_13;
    apMacros[2] = str_GRIDSIZE_Y;
    apMacros[3] = str_270;
    apMacros[4] = str_BRIGHTPASS;
    apMacros[5] = str_empty;
    apMacros[6] = nullptr;
    apMacros[7] = nullptr;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderBrightPassBlurY13_270CS_GetImagespaceFXMacros

// @f4 0x142802790  bsshader/shaders/bsimagespaceshaderblurcs.h:812
namespace ns_BSImagespaceShaderBrightPassBlurY15_270CS_GetImagespaceFXMacros {
extern const char str_TEXTAP[];
extern const char str_15[];
extern const char str_GRIDSIZE_Y[];
extern const char str_270[];
extern const char str_BRIGHTPASS[];
extern const char str_empty[];

// src: REASONED stores the referenced strings and clears the two terminating descriptor slots.
const char** BuildStringDescriptor(const void*, const char** apMacros) {
    apMacros[0] = str_TEXTAP;
    apMacros[1] = str_15;
    apMacros[2] = str_GRIDSIZE_Y;
    apMacros[3] = str_270;
    apMacros[4] = str_BRIGHTPASS;
    apMacros[5] = str_empty;
    apMacros[6] = nullptr;
    apMacros[7] = nullptr;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderBrightPassBlurY15_270CS_GetImagespaceFXMacros

// @f4 0x1428027e0  bsshader/shaders/bsimagespaceshaderblurcs.h:1058
namespace ns_BSImagespaceShaderBrightPassBlurY3_270CS_GetImagespaceFXMacros {
extern const char str_TEXTAP[];
extern const char str_3[];
extern const char str_GRIDSIZE_Y[];
extern const char str_270[];
extern const char str_BRIGHTPASS[];
extern const char str_empty[];

// src: REASONED stores the referenced strings and clears the two terminating descriptor slots.
const char** BuildStringDescriptor(const void*, const char** apMacros) {
    apMacros[0] = str_TEXTAP;
    apMacros[1] = str_3;
    apMacros[2] = str_GRIDSIZE_Y;
    apMacros[3] = str_270;
    apMacros[4] = str_BRIGHTPASS;
    apMacros[5] = str_empty;
    apMacros[6] = nullptr;
    apMacros[7] = nullptr;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderBrightPassBlurY3_270CS_GetImagespaceFXMacros

// @f4 0x142802830  bsshader/shaders/bsimagespaceshaderblurcs.h:1022
namespace ns_BSImagespaceShaderBrightPassBlurY5_270CS_GetImagespaceFXMacros {
extern const char str_TEXTAP[];
extern const char str_5[];
extern const char str_GRIDSIZE_Y[];
extern const char str_270[];
extern const char str_BRIGHTPASS[];
extern const char str_empty[];

// src: REASONED stores the referenced strings and clears the two terminating descriptor slots.
const char** BuildStringDescriptor(const void*, const char** apMacros) {
    apMacros[0] = str_TEXTAP;
    apMacros[1] = str_5;
    apMacros[2] = str_GRIDSIZE_Y;
    apMacros[3] = str_270;
    apMacros[4] = str_BRIGHTPASS;
    apMacros[5] = str_empty;
    apMacros[6] = nullptr;
    apMacros[7] = nullptr;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderBrightPassBlurY5_270CS_GetImagespaceFXMacros

// @f4 0x142802880  bsshader/shaders/bsimagespaceshaderblurcs.h:984
namespace ns_BSImagespaceShaderBrightPassBlurY7_270CS_GetImagespaceFXMacros {
extern const char str_TEXTAP[];
extern const char str_7[];
extern const char str_GRIDSIZE_Y[];
extern const char str_270[];
extern const char str_BRIGHTPASS[];
extern const char str_empty[];

// src: REASONED stores the referenced strings and clears the two terminating descriptor slots.
const char** BuildStringDescriptor(const void*, const char** apMacros) {
    apMacros[0] = str_TEXTAP;
    apMacros[1] = str_7;
    apMacros[2] = str_GRIDSIZE_Y;
    apMacros[3] = str_270;
    apMacros[4] = str_BRIGHTPASS;
    apMacros[5] = str_empty;
    apMacros[6] = nullptr;
    apMacros[7] = nullptr;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderBrightPassBlurY7_270CS_GetImagespaceFXMacros

// @f4 0x1428028d0  bsshader/shaders/bsimagespaceshaderblurcs.h:944
namespace ns_BSImagespaceShaderBrightPassBlurY9_270CS_GetImagespaceFXMacros {
extern const char str_TEXTAP[];
extern const char str_9[];
extern const char str_GRIDSIZE_Y[];
extern const char str_270[];

// src: REASONED stores four referenced strings and clears the two unused descriptor slots.
const char** BuildStringDescriptor(const void*, const char** apMacros) {
    apMacros[0] = str_TEXTAP;
    apMacros[1] = str_9;
    apMacros[2] = str_GRIDSIZE_Y;
    apMacros[3] = str_270;
    apMacros[4] = nullptr;
    apMacros[5] = nullptr;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderBrightPassBlurY9_270CS_GetImagespaceFXMacros

// @f4 0x142802910  bsshader/shaders/bsimagespaceshaderblurcs.h:763
namespace ns_BSImagespaceShaderBrightPassHDRBlurY15_1024CS_GetImagespaceFXMacros {
struct ShaderMacroTable {
    ShaderMacro entries[5];
};

extern const char str_TEXTAP[];   // "TEXTAP"
extern const char str_15[];
extern const char str_empty[];   // ""
extern const char str_BRIGHTPASS[];   // "BRIGHTPASS"
extern const char str_GRIDSIZE_Y[];   // "GRIDSIZE_Y"
extern const char str_1010[];   // "1010"
extern const char str_HDR[];

struct BSImagespaceShaderBrightPassHDRBlurY15_1024CS {
    ShaderMacroTable GetImagespaceFXMacros();
};

ShaderMacroTable BSImagespaceShaderBrightPassHDRBlurY15_1024CS::GetImagespaceFXMacros()
{
    ShaderMacroTable defines = { {
        ShaderMacro(str_TEXTAP, str_15),
        ShaderMacro(str_BRIGHTPASS, str_empty),
        ShaderMacro(str_GRIDSIZE_Y, str_1010),
        ShaderMacro(str_HDR, str_empty),
        ShaderMacro(0, 0)
    } };
    return defines;
}
}   // namespace ns_BSImagespaceShaderBrightPassHDRBlurY15_1024CS_GetImagespaceFXMacros

// @f4 0x142802970  bsshader/shaders/bsimagespaceshaderblurcs.h:697
namespace ns_BSImagespaceShaderBrightPassHDRBlurY15_180CS_GetImagespaceFXMacros {
struct ShaderMacroTable {
    ShaderMacro entries[5];
};

extern const char str_TEXTAP[];
extern const char str_15[];
extern const char str_empty[];
extern const char str_BRIGHTPASS[];
extern const char str_GRIDSIZE_Y[];
extern const char str_180[];
extern const char str_HDR[];

struct BSImagespaceShaderBrightPassHDRBlurY15_180CS {
    ShaderMacroTable GetImagespaceFXMacros();
};

ShaderMacroTable BSImagespaceShaderBrightPassHDRBlurY15_180CS::GetImagespaceFXMacros()
{
    ShaderMacroTable defines = { {
        ShaderMacro(str_TEXTAP, str_15),
        ShaderMacro(str_BRIGHTPASS, str_empty),
        ShaderMacro(str_GRIDSIZE_Y, str_180),
        ShaderMacro(str_HDR, str_empty),
        ShaderMacro(0, 0)
    } };
    return defines;
}
}   // namespace ns_BSImagespaceShaderBrightPassHDRBlurY15_180CS_GetImagespaceFXMacros

// @f4 0x1428029d0  bsshader/shaders/bsimagespaceshaderblurcs.h:730
namespace ns_BSImagespaceShaderBrightPassHDRBlurY15_270CS_GetImagespaceFXMacros {
struct ShaderMacroTable {
    ShaderMacro entries[5];
};

extern const char str_TEXTAP[];   // "TEXTAP"
extern const char str_15[];
extern const char str_empty[];
extern const char str_BRIGHTPASS[];   // "BRIGHTPASS"
extern const char str_GRIDSIZE_Y[];   // "GRIDSIZE_Y"
extern const char str_270[];
extern const char str_HDR[];

struct BSImagespaceShaderBrightPassHDRBlurY15_270CS {
    ShaderMacroTable GetImagespaceFXMacros();
};

ShaderMacroTable BSImagespaceShaderBrightPassHDRBlurY15_270CS::GetImagespaceFXMacros()
{
    ShaderMacroTable defines = { {
        ShaderMacro(str_TEXTAP, str_15),
        ShaderMacro(str_BRIGHTPASS, str_empty),
        ShaderMacro(str_GRIDSIZE_Y, str_270),
        ShaderMacro(str_HDR, str_empty),
        ShaderMacro(0, 0)
    } };
    return defines;
}
}   // namespace ns_BSImagespaceShaderBrightPassHDRBlurY15_270CS_GetImagespaceFXMacros

// @f4 0x142802a30  bsshader/shaders/BSImagespaceShaderCopy.h:67
namespace ns_BSImagespaceShaderCopy_GetImagespaceFXMacros {
class BSImagespaceShaderCopy;
struct ShaderMacro {
    void* Name;
    void* Definition;
};

// src: reasoned - zero-initialises a two-pointer object and returns it.
ShaderMacro* BSImagespaceShaderCopy_GetImagespaceFXMacros(BSImagespaceShaderCopy* self, ShaderMacro* apMacros)
{
    apMacros->Name = 0;
    apMacros->Definition = 0;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderCopy_GetImagespaceFXMacros

// @f4 0x142802a40  bsshader/shaders/BSImagespaceShaderCopy.h:107
namespace ns_BSImagespaceShaderCopyScaleBias_GetImagespaceFXMacros {
struct Table;
extern const Table str_empty;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "SCALE_BIAS" entry.  src: STRING "SCALE_BIAS"
Descriptor* BSImagespaceShaderCopyScaleBias_GetImagespaceFXMacros(Describer* describer, Descriptor* apMacros)
{
    apMacros->name = "SCALE_BIAS";
    apMacros->table = &str_empty;
    apMacros->first = 0;
    apMacros->second = 0;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderCopyScaleBias_GetImagespaceFXMacros

// @f4 0x142802a70  bsshader/shaders/BSImagespaceShaderCopy.h:501
namespace ns_BSImagespaceShaderCopyShadowMapToArray_GetImagespaceFXMacros {
struct Table;
extern const Table str_empty;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "COPY_DEPTH" entry.  src: STRING "COPY_DEPTH"
Descriptor* BSImagespaceShaderCopyShadowMapToArray_GetImagespaceFXMacros(Describer* describer, Descriptor* apMacros)
{
    apMacros->name = "COPY_DEPTH";
    apMacros->table = &str_empty;
    apMacros->first = 0;
    apMacros->second = 0;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderCopyShadowMapToArray_GetImagespaceFXMacros

// @f4 0x142802aa0  bsshader/shaders/BSImagespaceShaderCopy.h:335
namespace ns_BSImagespaceShaderCopyStencil_GetImagespaceFXMacros {
struct Table;
extern const Table str_empty;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "COPY_STENCIL" entry.  src: STRING "COPY_STENCIL"
Descriptor* BSImagespaceShaderCopyStencil_GetImagespaceFXMacros(Describer* describer, Descriptor* apMacros)
{
    apMacros->name = "COPY_STENCIL";
    apMacros->table = &str_empty;
    apMacros->first = 0;
    apMacros->second = 0;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderCopyStencil_GetImagespaceFXMacros

// @f4 0x142802ad0  bsshader/shaders/BSImagespaceShaderCopy.h:138
namespace ns_BSImagespaceShaderCopyVisAlpha_GetImagespaceFXMacros {
struct Table;
extern const Table str_empty;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "VIS_ALPHA" entry.  src: STRING "VIS_ALPHA"
Descriptor* BSImagespaceShaderCopyVisAlpha_GetImagespaceFXMacros(Describer* describer, Descriptor* apMacros)
{
    apMacros->name = "VIS_ALPHA";
    apMacros->table = &str_empty;
    apMacros->first = 0;
    apMacros->second = 0;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderCopyVisAlpha_GetImagespaceFXMacros

// @f4 0x142802b00  bsshader/shaders/BSImagespaceShaderCopy.h:418
namespace ns_BSImagespaceShaderCopyWaterMask_GetImagespaceFXMacros {
struct Table;
extern const Table str_empty;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "COPY_STENCIL_AND_WATER_MAT_ID" entry.  src: STRING "COPY_STENCIL_AND_WATER_MAT_ID"
Descriptor* BSImagespaceShaderCopyWaterMask_GetImagespaceFXMacros(Describer* describer, Descriptor* apMacros)
{
    apMacros->name = "COPY_STENCIL_AND_WATER_MAT_ID";
    apMacros->table = &str_empty;
    apMacros->first = 0;
    apMacros->second = 0;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderCopyWaterMask_GetImagespaceFXMacros

// @f4 0x142802b30  bsshader/shaders/BSImagespaceShaderDepthOfField.h:57
namespace ns_BSImagespaceShaderDepthOfField_GetImagespaceFXMacros {
class BSImagespaceShaderDepthOfField;
struct ShaderMacro {
    void* first;
    void* second;
};

// src: reasoned - zero-initialises a two-pointer object and returns it.
ShaderMacro* BSImagespaceShaderDepthOfField_GetImagespaceFXMacros(BSImagespaceShaderDepthOfField* self, ShaderMacro* apMacros)
{
    apMacros->first = 0;
    apMacros->second = 0;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderDepthOfField_GetImagespaceFXMacros

// @f4 0x142802b40  bsshader/shaders/BSImagespaceShaderDepthOfField.h:94
namespace ns_BSImagespaceShaderDepthOfFieldFogged_GetImagespaceFXMacros {
struct Table;
extern const Table str_empty;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "FOGGED" entry.  src: STRING "FOGGED"
Descriptor* BSImagespaceShaderDepthOfFieldFogged_GetImagespaceFXMacros(Describer* describer, Descriptor* apMacros)
{
    apMacros->name = "FOGGED";
    apMacros->table = &str_empty;
    apMacros->first = 0;
    apMacros->second = 0;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderDepthOfFieldFogged_GetImagespaceFXMacros

// @f4 0x142802b70  bsshader/shaders/BSImagespaceShaderDepthOfField.h:132
namespace ns_BSImagespaceShaderDepthOfFieldSplitScreen_GetImagespaceFXMacros {
struct BSImagespaceShaderDepthOfFieldSplitScreen {
    char m_pad[1];
};
void* BSImagespaceShaderDepthOfFieldSplitScreen_GetImagespaceFXMacros(BSImagespaceShaderDepthOfFieldSplitScreen* self, void** apMacros) { apMacros[0] = 0; apMacros[1] = 0; return apMacros; }
}   // namespace ns_BSImagespaceShaderDepthOfFieldSplitScreen_GetImagespaceFXMacros

// @f4 0x142802b80  bsshader/shaders/BSImagespaceShaderDepthOfField.h:168
namespace ns_BSImagespaceShaderDistantBlur_GetImagespaceFXMacros {
struct Table;
extern const Table str_empty;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "DISTANT" entry.  src: STRING "DISTANT"
Descriptor* BSImagespaceShaderDistantBlur_GetImagespaceFXMacros(Describer* describer, Descriptor* apMacros)
{
    apMacros->name = "DISTANT";
    apMacros->table = &str_empty;
    apMacros->first = 0;
    apMacros->second = 0;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderDistantBlur_GetImagespaceFXMacros

// @f4 0x142802bb0  bsshader/shaders/BSImagespaceShaderDepthOfField.h:206
namespace ns_BSImagespaceShaderDistantBlurFogged_GetImagespaceFXMacros {
struct ShaderMacroTable {
    ShaderMacro entries[3];
};

extern const char str_DISTANT[];  // "DISTANT"
extern const char str_FOGGED[];  // "FOGGED"
extern const char str_empty[];  // ""

// src: RTTI owner, virtual function slot 17 (returns the shader's define table)
struct BSImagespaceShaderDistantBlurFogged {
    ShaderMacroTable GetImagespaceFXMacros();
};

ShaderMacroTable BSImagespaceShaderDistantBlurFogged::GetImagespaceFXMacros()
{
    ShaderMacroTable defines = { {
        ShaderMacro(str_DISTANT, str_empty),
        ShaderMacro(str_FOGGED, str_empty),
        ShaderMacro(0, 0)
    } };
    return defines;
}
}   // namespace ns_BSImagespaceShaderDistantBlurFogged_GetImagespaceFXMacros

// @f4 0x142802bf0  bsshader/shaders/BSImagespaceShaderDoubleVision.h:49
namespace ns_BSImagespaceShaderDoubleVision_GetImagespaceFXMacros {
struct BSImagespaceShaderDoubleVision {
    char m_pad[1];
};
void* BSImagespaceShaderDoubleVision_GetImagespaceFXMacros(BSImagespaceShaderDoubleVision* self, void** apMacros) { apMacros[0] = 0; apMacros[1] = 0; return apMacros; }
}   // namespace ns_BSImagespaceShaderDoubleVision_GetImagespaceFXMacros

// @f4 0x142802c00  bsshader/shaders/BSImagespaceShaderCopy.h:259
namespace ns_BSImagespaceShaderDownsampleDepth_GetImagespaceFXMacros {
struct Table;
extern const Table str_empty;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "DOWNSAMPLE_DEPTH" entry.  src: STRING "DOWNSAMPLE_DEPTH"
Descriptor* BSImagespaceShaderDownsampleDepth_GetImagespaceFXMacros(Describer* describer, Descriptor* apMacros)
{
    apMacros->name = "DOWNSAMPLE_DEPTH";
    apMacros->table = &str_empty;
    apMacros->first = 0;
    apMacros->second = 0;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderDownsampleDepth_GetImagespaceFXMacros

// @f4 0x142802c30  bsshader/shaders/BSImagespaceShaderFXAA.h:53
namespace ns_BSImagespaceShaderFXAA_GetImagespaceFXMacros {
struct BSImagespaceShaderFXAA {
    char m_pad[1];
};
void* BSImagespaceShaderFXAA_GetImagespaceFXMacros(BSImagespaceShaderFXAA* self, void** apMacros) { apMacros[0] = 0; apMacros[1] = 0; return apMacros; }
}   // namespace ns_BSImagespaceShaderFXAA_GetImagespaceFXMacros

// @f4 0x142802c40  bsshader/shaders/BSImagespaceShaderFullScreenColor.h:47
void* BSImagespaceShaderFullScreenColor_GetImagespaceFXMacros(BSImagespaceShaderFullScreenColor* self, void** dst) { dst[0] = 0; dst[1] = 0; return dst; }

// @f4 0x142802c50  bsshader/shaders/BSImagespaceShaderGammaCorrect.h:39
namespace ns_BSImagespaceShaderGammaCorrect_GetImagespaceFXMacros {
struct BSImagespaceShaderGammaCorrect {
    char m_pad[1];
};
void* BSImagespaceShaderGammaCorrect_GetImagespaceFXMacros(BSImagespaceShaderGammaCorrect* self, void** apMacros) { apMacros[0] = 0; apMacros[1] = 0; return apMacros; }
}   // namespace ns_BSImagespaceShaderGammaCorrect_GetImagespaceFXMacros

// @f4 0x142802c60  bsshader/shaders/BSImagespaceShaderGammaCorrect.h:144
namespace ns_BSImagespaceShaderGammaCorrectLUT_GetImagespaceFXMacros {
struct Table;
extern const Table str_empty;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "LUT" entry.  src: STRING "LUT"
Descriptor* BSImagespaceShaderGammaCorrectLUT_GetImagespaceFXMacros(Describer* describer, Descriptor* apMacros)
{
    apMacros->name = "LUT";
    apMacros->table = &str_empty;
    apMacros->first = 0;
    apMacros->second = 0;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderGammaCorrectLUT_GetImagespaceFXMacros

// @f4 0x142802c90  bsshader/shaders/BSImagespaceShaderGammaCorrect.h:67
namespace ns_BSImagespaceShaderGammaCorrectResize_GetImagespaceFXMacros {
struct Table;
extern const Table str_empty;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "RESIZE" entry.  src: STRING "RESIZE"
Descriptor* BSImagespaceShaderGammaCorrectResize_GetImagespaceFXMacros(Describer* describer, Descriptor* apMacros)
{
    apMacros->name = "RESIZE";
    apMacros->table = &str_empty;
    apMacros->first = 0;
    apMacros->second = 0;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderGammaCorrectResize_GetImagespaceFXMacros

// @f4 0x142802cc0  bsshader/shaders/BSImagespaceShaderGammaCorrect.h:114
namespace ns_BSImagespaceShaderGammaLinearize_GetImagespaceFXMacros {
typedef void (*Callback)();
struct CallbackDescriptor { const void* first; const void* second; void* firstValue; void* secondValue; };
extern const char str_LINEARIZE[];
extern const char str_empty[];

CallbackDescriptor* BSImagespaceShaderGammaLinearize_GetImagespaceFXMacros(void*, CallbackDescriptor* apMacros)
{
    apMacros->first = str_LINEARIZE;
    apMacros->second = str_empty;
    apMacros->firstValue = nullptr;
    apMacros->secondValue = nullptr;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderGammaLinearize_GetImagespaceFXMacros

// @f4 0x142802cf0  bsshader/shaders/BSImagespaceShaderCopy.h:196
namespace ns_BSImagespaceShaderGreyScale_GetImagespaceFXMacros {
struct Table;
extern const Table str_empty;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "GREYSCALE" entry.  src: STRING "GREYSCALE"
Descriptor* BSImagespaceShaderGreyScale_GetImagespaceFXMacros(Describer* describer, Descriptor* apMacros)
{
    apMacros->name = "GREYSCALE";
    apMacros->table = &str_empty;
    apMacros->first = 0;
    apMacros->second = 0;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderGreyScale_GetImagespaceFXMacros

// @f4 0x142802d20  bsshader/shaders/bsimagespaceshaderblurcs.h:111
extern const char str_TEXTAP[];
extern const char str_15[];
extern const char str_GRIDSIZE_X[];
extern const char str_1010[];
extern const char str_HDR[];
extern const char str_empty[];

// src: REASONED stores the referenced strings and clears the two terminating descriptor slots.
const char** BuildStringDescriptor(const void*, const char** fields) {
    fields[0] = str_TEXTAP;
    fields[1] = str_15;
    fields[2] = str_GRIDSIZE_X;
    fields[3] = str_1010;
    fields[4] = str_HDR;
    fields[5] = str_empty;
    fields[6] = nullptr;
    fields[7] = nullptr;
    return fields;
}

// @f4 0x142802d70  bsshader/shaders/bsimagespaceshaderblurcs.h:50
namespace ns_BSImagespaceShaderHDRBlurX15_320CS_GetImagespaceFXMacros {
extern const char str_TEXTAP[];
extern const char str_15[];
extern const char str_GRIDSIZE_X[];
extern const char str_320[];
extern const char str_HDR[];
extern const char str_empty[];

// src: REASONED stores the referenced strings and clears the two terminating descriptor slots.
const char** BuildStringDescriptor(const void*, const char** apMacros) {
    apMacros[0] = str_TEXTAP;
    apMacros[1] = str_15;
    apMacros[2] = str_GRIDSIZE_X;
    apMacros[3] = str_320;
    apMacros[4] = str_HDR;
    apMacros[5] = str_empty;
    apMacros[6] = nullptr;
    apMacros[7] = nullptr;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderHDRBlurX15_320CS_GetImagespaceFXMacros

// @f4 0x142802dc0  bsshader/shaders/bsimagespaceshaderblurcs.h:81
namespace ns_BSImagespaceShaderHDRBlurX15_480CS_GetImagespaceFXMacros {
extern const char str_TEXTAP[];
extern const char str_15[];
extern const char str_GRIDSIZE_X[];
extern const char str_480[];
extern const char str_HDR[];
extern const char str_empty[];

// src: REASONED stores the referenced strings and clears the two terminating descriptor slots.
const char** BuildStringDescriptor(const void*, const char** apMacros) {
    apMacros[0] = str_TEXTAP;
    apMacros[1] = str_15;
    apMacros[2] = str_GRIDSIZE_X;
    apMacros[3] = str_480;
    apMacros[4] = str_HDR;
    apMacros[5] = str_empty;
    apMacros[6] = nullptr;
    apMacros[7] = nullptr;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderHDRBlurX15_480CS_GetImagespaceFXMacros

// @f4 0x142802e10  bsshader/shaders/bsimagespaceshaderhdr.h:199
namespace ns_BSImagespaceShaderHDRDownSample16_GetImagespaceFXMacros {
struct Table;
extern const Table str_16;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "DOWNSAMPLE" entry.  src: STRING "DOWNSAMPLE"
Descriptor* BSImagespaceShaderHDRDownSample16_GetImagespaceFXMacros(Describer* describer, Descriptor* apMacros)
{
    apMacros->name = "DOWNSAMPLE";
    apMacros->table = &str_16;
    apMacros->first = 0;
    apMacros->second = 0;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderHDRDownSample16_GetImagespaceFXMacros

// @f4 0x142802e40  bsshader/shaders/bsimagespaceshaderhdr.h:396
namespace ns_BSImagespaceShaderHDRDownSample16LightAdapt_GetImagespaceFXMacros {
struct ShaderDefines {
    ShaderMacro macros[4];
};

extern const char str_16[];
extern const char str_empty[];
extern const char str_LUM[];

class BSImagespaceShaderHDRDownSample16LightAdapt {
public:
    ShaderDefines GetImagespaceFXMacros();
};
ShaderDefines BSImagespaceShaderHDRDownSample16LightAdapt::GetImagespaceFXMacros()
{
    ShaderDefines result = { {
        ShaderMacro("DOWNSAMPLE", str_16),
        ShaderMacro("DOWNADAPT", str_empty),
        ShaderMacro(str_LUM, str_empty),
        ShaderMacro(NULL, NULL)
    } };
    return result;
}
}   // namespace ns_BSImagespaceShaderHDRDownSample16LightAdapt_GetImagespaceFXMacros

// @f4 0x142802e90  bsshader/shaders/bsimagespaceshaderhdr.h:109
namespace ns_BSImagespaceShaderHDRDownSample16Lum_GetImagespaceFXMacros {
extern const char str_DOWNSAMPLE[];
extern const char str_16[];
extern const char str_LUM[];
extern const char str_empty[];

// src: REASONED stores the referenced strings and clears the two terminating descriptor slots.
const char** BuildStringDescriptor(const void*, const char** apMacros) {
    apMacros[0] = str_DOWNSAMPLE;
    apMacros[1] = str_16;
    apMacros[2] = str_LUM;
    apMacros[3] = str_empty;
    apMacros[4] = nullptr;
    apMacros[5] = nullptr;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderHDRDownSample16Lum_GetImagespaceFXMacros

// @f4 0x142802ed0  bsshader/shaders/bsimagespaceshaderhdrcs.h:108
namespace ns_BSImagespaceShaderHDRDownSample16LumCS_GetImagespaceFXMacros {
extern const char str_DOWNSAMPLE[];
extern const char str_16[];
extern const char str_LUM[];
extern const char str_empty[];

// src: REASONED stores the referenced strings and clears the two terminating descriptor slots.
const char** BuildStringDescriptor(const void*, const char** apMacros) {
    apMacros[0] = str_DOWNSAMPLE;
    apMacros[1] = str_16;
    apMacros[2] = str_LUM;
    apMacros[3] = str_empty;
    apMacros[4] = nullptr;
    apMacros[5] = nullptr;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderHDRDownSample16LumCS_GetImagespaceFXMacros

// @f4 0x142802f10  bsshader/shaders/bsimagespaceshaderhdr.h:294
namespace ns_BSImagespaceShaderHDRDownSample16LumClamp_GetImagespaceFXMacros {
struct ShaderDefines {
    ShaderMacro macros[4];
};

extern const char str_16[];
extern const char str_empty[];
extern const char str_LUM[];

class BSImagespaceShaderHDRDownSample16LumClamp {
public:
    ShaderDefines BSImagespaceShaderHDRDownSample16LumClamp_GetImagespaceFXMacros();
};
ShaderDefines BSImagespaceShaderHDRDownSample16LumClamp::BSImagespaceShaderHDRDownSample16LumClamp_GetImagespaceFXMacros()
{
    ShaderDefines result = { {
        ShaderMacro("DOWNSAMPLE", str_16),
        ShaderMacro("LUMCLAMP", str_empty),
        ShaderMacro(str_LUM, str_empty),
        ShaderMacro(NULL, NULL)
    } };
    return result;
}
}   // namespace ns_BSImagespaceShaderHDRDownSample16LumClamp_GetImagespaceFXMacros

// @f4 0x142802f60  bsshader/shaders/bsimagespaceshaderhdrcs.h:182
namespace ns_BSImagespaceShaderHDRDownSample2LightAdaptCS_GetImagespaceFXMacros {
struct ShaderDefines {
    ShaderMacro macros[4];
};

extern const char str_2[];
extern const char str_empty[];
extern const char str_LUM[];

class BSImagespaceShaderHDRDownSample2LightAdaptCS {
public:
    ShaderDefines GetImagespaceFXMacros();
};
ShaderDefines BSImagespaceShaderHDRDownSample2LightAdaptCS::GetImagespaceFXMacros()
{
    ShaderDefines result = { {
        ShaderMacro("DOWNSAMPLE", str_2),
        ShaderMacro("DOWNADAPT", str_empty),
        ShaderMacro(str_LUM, str_empty),
        ShaderMacro(NULL, NULL)
    } };
    return result;
}
}   // namespace ns_BSImagespaceShaderHDRDownSample2LightAdaptCS_GetImagespaceFXMacros

// @f4 0x142802fb0  bsshader/shaders/bsimagespaceshaderhdr.h:60
namespace ns_BSImagespaceShaderHDRDownSample4_GetImagespaceFXMacros {
struct Table;
extern const Table str_4_2;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "DOWNSAMPLE" entry.  src: STRING "DOWNSAMPLE"
Descriptor* BSImagespaceShaderHDRDownSample4_GetImagespaceFXMacros(Describer* describer, Descriptor* apMacros)
{
    apMacros->name = "DOWNSAMPLE";
    apMacros->table = &str_4_2;
    apMacros->first = 0;
    apMacros->second = 0;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderHDRDownSample4_GetImagespaceFXMacros

// @f4 0x142802fe0  bsshader/shaders/bsimagespaceshaderhdrcs.h:47
namespace ns_BSImagespaceShaderHDRDownSample4CS_GetImagespaceFXMacros {
struct Table;
extern const Table str_4_2;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "DOWNSAMPLE" entry.  src: STRING "DOWNSAMPLE"
Descriptor* BSImagespaceShaderHDRDownSample4CS_GetImagespaceFXMacros(Describer* describer, Descriptor* apMacros)
{
    apMacros->name = "DOWNSAMPLE";
    apMacros->table = &str_4_2;
    apMacros->first = 0;
    apMacros->second = 0;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderHDRDownSample4CS_GetImagespaceFXMacros

// @f4 0x142803010  bsshader/shaders/bsimagespaceshaderhdr.h:343
namespace ns_BSImagespaceShaderHDRDownSample4LightAdapt_GetImagespaceFXMacros {
extern const char str_DOWNSAMPLE[];
extern const char str_4_2[];
extern const char str_DOWNADAPT[];
extern const char str_empty[];

// src: REASONED stores the referenced strings and clears the two terminating descriptor slots.
const char** BuildStringDescriptor(const void*, const char** apMacros) {
    apMacros[0] = str_DOWNSAMPLE;
    apMacros[1] = str_4_2;
    apMacros[2] = str_DOWNADAPT;
    apMacros[3] = str_empty;
    apMacros[4] = nullptr;
    apMacros[5] = nullptr;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderHDRDownSample4LightAdapt_GetImagespaceFXMacros

// @f4 0x142803050  bsshader/shaders/bsimagespaceshaderhdrcs.h:77
namespace ns_BSImagespaceShaderHDRDownSample4LumCS_GetImagespaceFXMacros {
extern const char str_DOWNSAMPLE[];
extern const char str_4_2[];
extern const char str_LUM[];
extern const char str_empty[];

// src: REASONED stores the referenced strings and clears the two terminating descriptor slots.
const char** BuildStringDescriptor(const void*, const char** apMacros) {
    apMacros[0] = str_DOWNSAMPLE;
    apMacros[1] = str_4_2;
    apMacros[2] = str_LUM;
    apMacros[3] = str_empty;
    apMacros[4] = nullptr;
    apMacros[5] = nullptr;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderHDRDownSample4LumCS_GetImagespaceFXMacros

// @f4 0x142803090  bsshader/shaders/bsimagespaceshaderhdr.h:243
namespace ns_BSImagespaceShaderHDRDownSample4LumClamp_GetImagespaceFXMacros {
extern const char str_DOWNSAMPLE[];
extern const char str_4_2[];
extern const char str_LUMCLAMP[];
extern const char str_empty[];

// src: REASONED stores the referenced strings and clears the two terminating descriptor slots.
const char** BuildStringDescriptor(const void*, const char** apMacros) {
    apMacros[0] = str_DOWNSAMPLE;
    apMacros[1] = str_4_2;
    apMacros[2] = str_LUMCLAMP;
    apMacros[3] = str_empty;
    apMacros[4] = nullptr;
    apMacros[5] = nullptr;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderHDRDownSample4LumClamp_GetImagespaceFXMacros

// @f4 0x1428030d0  bsshader/shaders/bsimagespaceshaderhdr.h:147
namespace ns_BSImagespaceShaderHDRDownSample4RGB2Lum_GetImagespaceFXMacros {
struct ShaderMacroTable {
    ShaderMacro entries[4];
};

extern const char str_DOWNSAMPLE[];
extern const char str_4_2[];
extern const char str_empty[];
extern const char str_LUM[];
extern const char str_RGB2LUM[];

struct BSImagespaceShaderHDRDownSample4RGB2Lum {
    ShaderMacroTable GetImagespaceFXMacros();
};

ShaderMacroTable BSImagespaceShaderHDRDownSample4RGB2Lum::GetImagespaceFXMacros()
{
    ShaderMacroTable defines = { {
        ShaderMacro(str_DOWNSAMPLE, str_4_2),
        ShaderMacro(str_LUM, str_empty),
        ShaderMacro(str_RGB2LUM, str_empty),
        ShaderMacro(0, 0)
    } };
    return defines;
}
}   // namespace ns_BSImagespaceShaderHDRDownSample4RGB2Lum_GetImagespaceFXMacros

// @f4 0x142803120  bsshader/shaders/bsimagespaceshaderhdrcs.h:139
// src: PC_PDB_2019 0x142803120
// BSImagespaceShaderHDRDownSample64RGB2LumCS::GetImagespaceFXMacros (BSShader/ImageSpaceManager.cpp):
// fills the compute shader's preprocessor macros and ends the list with an empty entry.

namespace BSGraphics
{
    // src: PC_PDB_2019 (BSGraphics::ShaderMacro)
    struct ShaderMacro
    {
        const char* Name;          // 00
        const char* Definition;    // 08
    };
}

// src: PC_PDB_2019 (BSImagespaceShaderHDRDownSample64RGB2LumCS, reduced)
class BSImagespaceShaderHDRDownSample64RGB2LumCS
{
public:
    virtual BSGraphics::ShaderMacro* GetImagespaceFXMacros(BSGraphics::ShaderMacro* apMacros);
};

BSGraphics::ShaderMacro* BSImagespaceShaderHDRDownSample64RGB2LumCS::GetImagespaceFXMacros(BSGraphics::ShaderMacro* apMacros)
{
    int i = 0;
    apMacros[i].Name = "DOWNSAMPLE";
    apMacros[i++].Definition = "64";
    apMacros[i].Name = "LUM";
    apMacros[i++].Definition = "";
    apMacros[i].Name = "RGB2LUM";
    apMacros[i++].Definition = "";
    apMacros[i].Name = 0;
    apMacros[i].Definition = 0;
    return apMacros;
}

// @f4 0x142803170  bsshader/shaders/bsimagespaceshaderhdr.h:439
namespace ns_BSImagespaceShaderHDRTonemapBlendCinematic_GetImagespaceFXMacros {
struct Table;
extern const Table str_4_2;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "BLEND" entry.  src: STRING "BLEND"
Descriptor* BSImagespaceShaderHDRTonemapBlendCinematic_GetImagespaceFXMacros(Describer* describer, Descriptor* apMacros)
{
    apMacros->name = "BLEND";
    apMacros->table = &str_4_2;
    apMacros->first = 0;
    apMacros->second = 0;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderHDRTonemapBlendCinematic_GetImagespaceFXMacros

// @f4 0x1428031a0  bsshader/shaders/bsimagespaceshaderhdr.h:472
namespace ns_BSImagespaceShaderHDRTonemapBlendCinematicFade_GetImagespaceFXMacros {
extern const char str_BLEND[];
extern const char str_4_2[];
extern const char str_FADE[];
extern const char str_empty[];

// src: REASONED stores the referenced strings and clears the two terminating descriptor slots.
const char** BuildStringDescriptor(const void*, const char** apMacros) {
    apMacros[0] = str_BLEND;
    apMacros[1] = str_4_2;
    apMacros[2] = str_FADE;
    apMacros[3] = str_empty;
    apMacros[4] = nullptr;
    apMacros[5] = nullptr;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderHDRTonemapBlendCinematicFade_GetImagespaceFXMacros

// @f4 0x1428031e0  bsshader/shaders/BSImagespaceShaderHUDGlass.h:46
namespace ns_BSImagespaceShaderHUDGlass_GetImagespaceFXMacros {
struct BSImagespaceShaderHUDGlass {
    char m_pad[1];
};
void* BSImagespaceShaderHUDGlass_GetImagespaceFXMacros(BSImagespaceShaderHUDGlass* self, void** apMacros) { apMacros[0] = 0; apMacros[1] = 0; return apMacros; }
}   // namespace ns_BSImagespaceShaderHUDGlass_GetImagespaceFXMacros

// @f4 0x1428031f0  bsshader/shaders/BSImagespaceShaderHUDGlass.h:118
namespace ns_BSImagespaceShaderHUDGlassBlurX_GetImagespaceFXMacros {
struct Table;
extern const Table str_empty;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "BLURX" entry.  src: STRING "BLURX"
Descriptor* BSImagespaceShaderHUDGlassBlurX_GetImagespaceFXMacros(Describer* describer, Descriptor* apMacros)
{
    apMacros->name = "BLURX";
    apMacros->table = &str_empty;
    apMacros->first = 0;
    apMacros->second = 0;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderHUDGlassBlurX_GetImagespaceFXMacros

// @f4 0x142803220  bsshader/shaders/BSImagespaceShaderHUDGlass.h:93
namespace ns_BSImagespaceShaderHUDGlassBlurY_GetImagespaceFXMacros {
struct Table;
extern const Table str_empty;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "BLURY" entry.  src: STRING "BLURY"
Descriptor* BSImagespaceShaderHUDGlassBlurY_GetImagespaceFXMacros(Describer* describer, Descriptor* apMacros)
{
    apMacros->name = "BLURY";
    apMacros->table = &str_empty;
    apMacros->first = 0;
    apMacros->second = 0;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderHUDGlassBlurY_GetImagespaceFXMacros

// @f4 0x142803250  bsshader/shaders/BSImagespaceShaderHUDGlass.h:195
namespace ns_BSImagespaceShaderHUDGlassClear_GetImagespaceFXMacros {
struct Table;
extern const Table str_empty;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "CLEAR" entry.  src: STRING "CLEAR"
Descriptor* BSImagespaceShaderHUDGlassClear_GetImagespaceFXMacros(Describer* describer, Descriptor* apMacros)
{
    apMacros->name = "CLEAR";
    apMacros->table = &str_empty;
    apMacros->first = 0;
    apMacros->second = 0;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderHUDGlassClear_GetImagespaceFXMacros
