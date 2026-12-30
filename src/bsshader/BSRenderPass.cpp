// Functions of bsshader/BSRenderPass in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include <new>
#include "Setting.h"
#include "fields/BSRenderPass.h"
#include "types/BSLight.h"

// @f4 0x14287d2a0  bsshader/BSRenderPass.cpp:142
namespace ns_BSRenderPass_ctor {
struct BSRenderPass
{
	unsigned __int64 pCommandBuffer;
	unsigned __int64 pShader;
	unsigned __int64 pShaderProperty;
	unsigned __int64 pGeometry;
	unsigned __int64 pInstanceGroupPass;
	unsigned __int64 pDebrisInstanceGroupPass;
	unsigned __int64 ppSceneLights;
	unsigned __int64 pNext;
	unsigned __int64 pPassGroupNext;
	unsigned __int64 u48;
	unsigned char ucNumLights;
};


BSRenderPass* BSRenderPass_ctor(BSRenderPass* apThis)
{
	apThis->pCommandBuffer = 0;
	apThis->pShader = 0;
	apThis->pShaderProperty = 0;
	apThis->pGeometry = 0;
	apThis->pInstanceGroupPass = 0;
	apThis->pDebrisInstanceGroupPass = 0;
	apThis->ppSceneLights = 0;
	apThis->pNext = 0;
	apThis->pPassGroupNext = 0;
	apThis->u48 = 0;
	apThis->ucNumLights = 0;
	return apThis;
}
}   // namespace ns_BSRenderPass_ctor

// @f4 0x14287d2e0  bsshader/BSRenderPass.cpp:170
namespace ns_BSRenderPass_ctor_BSShader {
class BSShader;
class BSShaderProperty;
class BSGeometry;
class BSLight;

class BSInstanceGroupPass;
class BSRenderPass
{
public:
    BSRenderPass(BSShader* shader, BSShaderProperty* property, BSGeometry* geometry, uint32_t technique, uint8_t numLights, BSLight** lights);

    void SetLights(uint8_t numLights, BSLight** lights);

    void* pCommandBuffer;
    BSShader* shader;
    BSShaderProperty* shaderProperty;
    BSGeometry* geometry;
    BSInstanceGroupPass* pInstanceGroupPass;
    struct PassLinks
    {
        void* pCommandBuffer;
        void* unk08;
        void* unk10;
        void* unk18;
        void Clear() { pCommandBuffer = 0; unk08 = 0; unk10 = 0; unk18 = 0; }
    } links;
    uint32_t technique;
    uint16_t unk4C;
    uint8_t ucLODMode;
    uint8_t bFirstPerson;
    uint8_t numLights;
};

// src: reasoned (initialises every field of the pass and returns it; BSRenderPass::SetLights is named in the symbol map)
BSRenderPass::BSRenderPass(BSShader* apShader, BSShaderProperty* apShaderProperty, BSGeometry* apGeometry, uint32_t auiPassEnum, uint8_t ausNumLights, BSLight** appSceneLights)
{
    shader = apShader;
    pCommandBuffer = 0;
    pInstanceGroupPass = 0;
    shaderProperty = apShaderProperty;
    geometry = apGeometry;
    links.Clear();
    unk4C = 0;
    ucLODMode = 3;
    bFirstPerson = 0;
    numLights = ausNumLights;
    technique = auiPassEnum;
    if (ausNumLights)
        SetLights(ausNumLights, appSceneLights);
}
}   // namespace ns_BSRenderPass_ctor_BSShader

// @f4 0x14287d350  bsshader/BSRenderPass.cpp:225
namespace ns_BSRenderPass_dtor {
// src: PC_PDB_2019 0x14287d350 (declaration types; members are read and written at byte offsets)

extern uint64_t pLightArrayCacheAlloc;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t MemoryManager_Instance_uiinitFence[];
extern uint8_t BSGraphics_gRenderer[];
void MemoryManager_Deallocate(uint8_t*, uint8_t*, bool);
void MemoryManager_UpdateInitState(uint8_t*, uint8_t*);
void BSGraphics_Renderer_CleanupCommandBuffer(uint8_t*, uint8_t*);
void BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_32_BSGraphics(uint8_t*, uint8_t*);

void BSRenderPass_dtor(uint8_t* self)
{
    uint64_t v0;
    uint64_t v1;
    uint64_t t0;
    uint64_t t1;
    uint64_t t2;
    uint64_t t3;
    int32_t interlockedDecrement;
    t0 = *(uint64_t *)&((fields::BSRenderPass *)self)->ppSceneLights;
    ((fields::BSRenderPass *)self)->uiPassEnum = 0;
    if ((t0 != (uint64_t)0)) {
        if ((((fields::BSRenderPass *)self)->ucNumLights <= (uint8_t)0x4)) {
            BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_32_BSGraphics((uint8_t*)pLightArrayCacheAlloc, (uint8_t*)t0);
        } else {
            if ((*(uint32_t*)MemoryManager_Instance_uiinitFence != 2)) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, (uint8_t*)t0, false);
        }
        v0 = t0;
    } else {
        v0 = (uint64_t)0;
    }
    t1 = *(uint64_t*)(self);
    *(uint64_t *)&((fields::BSRenderPass *)self)->ppSceneLights = (uint64_t)0;
    ((fields::BSRenderPass *)self)->ucExtraParam = (uint8_t)0x0;
    if ((t1 != (uint64_t)0)) {
        BSGraphics_Renderer_CleanupCommandBuffer(BSGraphics_gRenderer, (uint8_t*)t1);
        t2 = *(uint64_t*)(self);
        if ((*(uint32_t*)MemoryManager_Instance_uiinitFence != 2)) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, (uint8_t*)t2, false);
        v1 = t2;
    } else {
        v1 = v0;
    }
    t3 = *(uint64_t *)&((fields::BSRenderPass *)self)->pDebrisInstanceGroupPass_m_pObject;
    *(uint64_t*)(self) = (uint64_t)0;
    if ((t3 != (uint64_t)0)) {
        interlockedDecrement = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t3 + 0x8));
        if ((interlockedDecrement == 0)) {
            ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t3) + 0x8))();
        }
    }
}
}   // namespace ns_BSRenderPass_dtor

// @f4 0x14287d430  bsshader/BSRenderPass.cpp:186

struct BSRenderPass
{
    uint8_t unknown000[0x08];
    uint64_t pShader;
    uint64_t pShaderProperty;
    uint64_t pGeometry;
    uint8_t unknown020[0x28];
    uint32_t uiPassEnum;
    uint8_t eAccumulationHint;
    uint8_t ucExtraParam;
    uint8_t ucLODMode;
    uint8_t bFirstPerson;
    void Set(uint64_t source, uint64_t value, uint64_t data, uint32_t flags, uint8_t count, BSLight** lights);
};

void BSRenderPass_SetLights(BSRenderPass* object, uint8_t count, BSLight** lights);

void BSRenderPass::Set(uint64_t source, uint64_t value, uint64_t data, uint32_t flags, uint8_t count, BSLight** lights)
{
    pShader = source;
    pShaderProperty = value;
    uiPassEnum = flags;
    pGeometry = data;
    eAccumulationHint = 0;
    BSRenderPass_SetLights(this, count, lights);
    ucExtraParam = 0;
    ucLODMode = 3;
    bFirstPerson = 0;
}

// @f4 0x14287d480  bsshader/BSRenderPass.cpp:203
namespace ns_BSRenderPass_SetLights {
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton
extern void* pLightArrayCacheAlloc;         // small block pool for short light lists

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_32_BSGraphics(void* pool, void* block);

class BSLight;

class BSRenderPass
{
public:
    static BSLight** AllocateLightArray(unsigned int count);  // allocates a light list

    void SetLights(unsigned char numLights, BSLight** lights);

    char m_pad[0x30];
    BSLight** m_SceneLights;    // +0x30
    char m_pad2[0x18];
    unsigned char m_NumLights;  // +0x50
};

// src: reasoned name (Skyrim/Fallout 4 BSRenderPass keeps its scene light list at this spot; the
// render pass setup function stores its light count argument here).
// Reuses the light list when it is big enough, otherwise frees it and allocates one for numLights.
void BSRenderPass::SetLights(unsigned char aucNumLights, BSLight** appSceneLights)
{
    BSLight** sceneLights = m_SceneLights;
    if (sceneLights && aucNumLights > m_NumLights)
    {
        if (m_NumLights <= 4)
        {
            BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_32_BSGraphics(pLightArrayCacheAlloc, sceneLights);
        }
        else
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, sceneLights, false);
        }
        m_SceneLights = 0;
    }
    if (!m_SceneLights && aucNumLights)
        m_SceneLights = AllocateLightArray(aucNumLights);
    m_NumLights = aucNumLights;
    for (unsigned char i = 0; i < aucNumLights; ++i)
        m_SceneLights[i] = appSceneLights[i];
}
}   // namespace ns_BSRenderPass_SetLights

// @f4 0x14287d570  bsshader/BSRenderPass.cpp:180
struct RenderResource;

struct RenderState {
    uint64_t state[38];
    RenderResource* resource;
};

struct RenderContext {
    uint64_t contextState[3];
    RenderState* state;

    RenderResource* BSRenderPass_GetAlphaProperty() const;
};

RenderResource* RenderContext::BSRenderPass_GetAlphaProperty() const
{
    return state->resource;
}

// @f4 0x14287d590  bsshader/BSRenderPass.cpp:255
struct Node
{
    uint8_t unknown000[0x38];
    Node* next;
};

void BSRenderPass_SetNext(Node* object, Node* next)
{
    if (next != nullptr)
    {
        next->next = object->next;
    }
    object->next = next;
}

// @f4 0x14287d5b0  bsshader/BSRenderPass.cpp:89
namespace ns_BSRenderPass_operator_new {
extern __declspec(thread) uint32_t etMemContextS;
struct Counter {
    char pad00[0x34];
    volatile long count;  // 34
};
extern Counter* pRenderPassCacheAlloc;
void BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_88_BSGraphics(Counter* counter);

// Runs BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_88_BSGraphics on the object at 0x146732b70 in allocation context 0x1c.
void BSRenderPass_operator_new()
{
    const uint32_t savedContext = etMemContextS;
    etMemContextS = 0x1C;
    BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_88_BSGraphics(pRenderPassCacheAlloc);
    etMemContextS = savedContext;
}
}   // namespace ns_BSRenderPass_operator_new

// @f4 0x14287d600  bsshader/BSRenderPass.cpp:108
extern void* pRenderPassCacheAlloc;
void BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_88_BSGraphics(void*, void*);

void BSRenderPass_operator_delete(void* apArg1)
{
    BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_88_BSGraphics(pRenderPassCacheAlloc, apArg1);
}

// @f4 0x14287d620  bsshader/BSRenderPass.cpp:267
namespace ns_BSRenderPass_InitSDM {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t iRenderPassCacheSize_uValue_str;
extern void* cbuffer_1072;
void MemoryManager_UpdateInitState(MemoryManager*, uint32_t*) throw();

class BSNonReentrantSpinLock;
namespace BSGraphics { struct ResourceCacheAllocator; }

class __declspec(novtable) BSSmallBlockAllocatorUtil_UserPoolBase_ctor_
{
public:
    BSSmallBlockAllocatorUtil_UserPoolBase_ctor_(void* manager, uint32_t size, uint32_t count) throw();
    virtual void Dummy() = 0;
    char pad[0x30];
    uint32_t extra;
};

namespace BSSmallBlockAllocatorUtil
{
    template <int N, class A, class L>
    class TLockingUserPool : public BSSmallBlockAllocatorUtil_UserPoolBase_ctor_
    {
    public:
        TLockingUserPool(void* manager, uint32_t count) throw()
            : BSSmallBlockAllocatorUtil_UserPoolBase_ctor_(manager, N, count) { extra = 0; }
        virtual void Dummy();
    };
    template <int N, class A, class L>
    void TLockingUserPool<N, A, L>::Dummy() {}
}

typedef BSSmallBlockAllocatorUtil::TLockingUserPool<0x58, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock> Pool58;
typedef BSSmallBlockAllocatorUtil::TLockingUserPool<0x20, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock> Pool20;
template class BSSmallBlockAllocatorUtil::TLockingUserPool<0x58, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>;
template class BSSmallBlockAllocatorUtil::TLockingUserPool<0x20, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>;

extern uint8_t bInitialized_5;
extern Pool58 renderPassCacheAllocInstanceBuffer;
extern Pool20 lightArrayCacheAllocInstanceBuffer;
extern Pool58* pRenderPassCacheAlloc;
extern Pool20* pLightArrayCacheAlloc;

void BSRenderPass_InitSDM()
{
    if (!bInitialized_5)
    {
        uint32_t count = iRenderPassCacheSize_uValue_str;
        bInitialized_5 = 1;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        new (&renderPassCacheAllocInstanceBuffer) Pool58(cbuffer_1072, count);
        pRenderPassCacheAlloc = &renderPassCacheAllocInstanceBuffer;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        new (&lightArrayCacheAllocInstanceBuffer) Pool20(cbuffer_1072, 0x1000);
        pLightArrayCacheAlloc = &lightArrayCacheAllocInstanceBuffer;
    }
}
}   // namespace ns_BSRenderPass_InitSDM

// @f4 0x14287d710  bsshader/BSRenderPass.cpp:289
namespace ns_BSRenderPass_KillSDM {
struct Object
{
    virtual ~Object();
};

extern Object* pRenderPassCacheAlloc;
extern Object* pLightArrayCacheAlloc;
extern bool              bInitialized_5; // set while the two objects exist

// Destroys the two objects in place, when they exist.
void BSRenderPass_KillSDM()
{
    if (bInitialized_5)
    {
        pRenderPassCacheAlloc->~Object();
        pRenderPassCacheAlloc = NULL;
        pLightArrayCacheAlloc->~Object();
        pLightArrayCacheAlloc = NULL;
        bInitialized_5 = false;
    }
}
}   // namespace ns_BSRenderPass_KillSDM

// @f4 0x14287d770  bsshader/BSRenderPass.cpp:306
namespace ns_BSRenderPass_EnableBatchAllocMode {
struct RefCounted
{
    char pad00[0x34];
    long refCount;
};

extern RefCounted* pRenderPassCacheAlloc;
extern RefCounted* pLightArrayCacheAlloc;

void BSRenderPass_EnableBatchAllocMode(bool abEnable)
{
    if (abEnable)
    {
        _InterlockedIncrement(&pRenderPassCacheAlloc->refCount);
        _InterlockedIncrement(&pLightArrayCacheAlloc->refCount);
    }
    else
    {
        _InterlockedDecrement(&pLightArrayCacheAlloc->refCount);
        _InterlockedDecrement(&pRenderPassCacheAlloc->refCount);
    }
}
}   // namespace ns_BSRenderPass_EnableBatchAllocMode

// @f4 0x14287d7b0  bsshader/BSRenderPass.cpp:56
namespace ns_AllocateLightArray {
void* MemoryManager_Allocate(void* pool, size_t size, size_t alignment, int flags);
void MemoryManager_UpdateInitState(void* pool, void* flag);
void* BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_32_BSGraphics(void* heap);

extern void* pLightArrayCacheAlloc;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

struct PoolSlot {
    void* value;

    static void* operator new[](size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, 0);
    }
};

// Returns a shared small-array block for counts up to four, otherwise allocates count pointer slots from the pool.
void* AllocateLightArray(unsigned int aCount)
{
    if (aCount <= 4) {
        return BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_32_BSGraphics(pLightArrayCacheAlloc);
    }
    return new PoolSlot[aCount];
}
}   // namespace ns_AllocateLightArray

// @f4 0x14287d830  bsshader/BSRenderPass.cpp:71
namespace ns_DeallocateLightArray {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void* pLightArrayCacheAlloc;

void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_32_BSGraphics(void*, void*);

void DeallocateLightArray(void* appLights, uint32_t aCount)
{
    if (aCount <= 4) {
        BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_32_BSGraphics(pLightArrayCacheAlloc, appLights);
        return;
    }
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, appLights, 0);
}
}   // namespace ns_DeallocateLightArray

// @f4 0x142b4e1a0  bsshader/BSRenderPass.cpp:48


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting iRenderPassCacheSize;   // INISetting "iRenderPassCacheSize:Display"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_iRenderPassCacheSize();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "iRenderPassCacheSize:Display": registers it with the INISettingCollection.
// src: STRING "iRenderPassCacheSize:Display" (the key of the setting at iRenderPassCacheSize)
void InitINISetting_iRenderPassCacheSize_Display()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&iRenderPassCacheSize);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_iRenderPassCacheSize);
}

// @f4 0x142c0adb0
namespace ns_atexit_iRenderPassCacheSize {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* iRenderPassCacheSize;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "iRenderPassCacheSize:Display" (the key of the setting at iRenderPassCacheSize)
void DestroyINISetting_iRenderPassCacheSize_Display()
{
	iRenderPassCacheSize = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&iRenderPassCacheSize));
	Setting_dtor(&iRenderPassCacheSize);
}
}   // namespace ns_atexit_iRenderPassCacheSize
