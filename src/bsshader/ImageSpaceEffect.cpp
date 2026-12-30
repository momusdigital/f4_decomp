// Functions of bsshader/ImageSpaceEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <type_traits>
#include "shared/ImageSpaceEffectParam.h"
#include "shared/NiTPrimitiveArray.h"
#include "shared/NiTMallocInterface.h"
#include "fields/ImageSpaceEffect.h"
#include "enums/BSGraphics.h"

// @f4 0x1428ce190  bsshader/ImageSpaceEffect.cpp:40
namespace ns_ImageSpaceEffect_dtor {
extern unsigned char NiTArray_ImageSpaceEffect_NiTMallocInterface_ImageSpaceEffect_vftable[];
extern unsigned char NiTArray_vftable_ImageSpaceEffectParam[];
extern unsigned char NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_vftable[];
extern unsigned char NiTArray_vftable_ImageSpaceEffect[];
extern unsigned char NiTArray_int_NiTMallocInterface_int_vftable[];
extern unsigned char ImageSpaceEffect_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned char MemoryManager_Instance_uiinitFence[];
void MemoryManager_Deallocate(__int64, __int64, int);
void MemoryManager_UpdateInitState(__int64, __int64);
void NiFree_NiMemoryDefines(__int64);

void ImageSpaceEffect_dtor(__int64 obj)
{
    __int64 value;
    unsigned int index;
    __int64 ptr;
    __int64 value2;
    unsigned int index2;
    __int64 ptr2;
    __int64 value3;
    unsigned int value4;
    __int64 value5;
    __int64 value6;
    __int64 value7;
    __int64 value8;
    __int64 value9;
    __int64 value10;
    value = (__int64)ImageSpaceEffect_vftable;
    *(__int64*)obj = value;
    index = 0;
    if (0 < *(unsigned short *)&((fields::ImageSpaceEffect *)obj)->pEffectInputs_m_usSize) {
        do {
            ptr = (__int64)index << 3;
            value2 = *(__int64*)(ptr + *(__int64 *)&((fields::ImageSpaceEffect *)obj)->pEffectInputs_m_pBase);
            if (value2 != 0) {
                if (*(int*)MemoryManager_Instance_uiinitFence != 2) {
                    MemoryManager_UpdateInitState((__int64)MemoryManager_Instance_cbuffer, (__int64)MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Deallocate((__int64)MemoryManager_Instance_cbuffer, value2, 0);
                if (index >= *(unsigned short *)&((fields::ImageSpaceEffect *)obj)->pEffectInputs_m_usSize) {
                    *(unsigned short *)&((fields::ImageSpaceEffect *)obj)->pEffectInputs_m_usSize = (unsigned short)(index + 1);
                    goto done;
                }
                if (*(__int64*)(ptr + *(__int64 *)&((fields::ImageSpaceEffect *)obj)->pEffectInputs_m_pBase) != 0) {
                    *(unsigned short *)&((fields::ImageSpaceEffect *)obj)->pEffectInputs_m_usESize += (unsigned short)65535;
                }
                done:
                *(__int64*)(ptr + *(__int64 *)&((fields::ImageSpaceEffect *)obj)->pEffectInputs_m_pBase) = 0;
            }
            value = (unsigned int)*(unsigned short *)&((fields::ImageSpaceEffect *)obj)->pEffectInputs_m_usSize;
            ++index;
        } while (index < (unsigned int)value);
    }
    index2 = 0;
    if (0 < *(unsigned short *)&((fields::ImageSpaceEffect *)obj)->pEffectOutput_m_usSize) {
        do {
            ptr2 = (__int64)index2 << 3;
            value3 = *(__int64*)(ptr2 + *(__int64 *)&((fields::ImageSpaceEffect *)obj)->pEffectOutput_m_pBase);
            if (value3 != 0) {
                if (*(int*)MemoryManager_Instance_uiinitFence != 2) {
                    MemoryManager_UpdateInitState((__int64)MemoryManager_Instance_cbuffer, (__int64)MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Deallocate((__int64)MemoryManager_Instance_cbuffer, value3, 0);
                if (index2 >= *(unsigned short *)&((fields::ImageSpaceEffect *)obj)->pEffectOutput_m_usSize) {
                    *(unsigned short *)&((fields::ImageSpaceEffect *)obj)->pEffectOutput_m_usSize = (unsigned short)(index2 + 1);
                    goto done2;
                }
                if (*(__int64*)(ptr2 + *(__int64 *)&((fields::ImageSpaceEffect *)obj)->pEffectOutput_m_pBase) != 0) {
                    *(unsigned short *)&((fields::ImageSpaceEffect *)obj)->pEffectOutput_m_usESize += (unsigned short)65535;
                }
                done2:
                *(__int64*)(ptr2 + *(__int64 *)&((fields::ImageSpaceEffect *)obj)->pEffectOutput_m_pBase) = 0;
            }
            value4 = *(unsigned short *)&((fields::ImageSpaceEffect *)obj)->pEffectOutput_m_usSize;
            ++index2;
        } while (index2 < value4);
    }
    value5 = *(__int64 *)&((fields::ImageSpaceEffect *)obj)->pEffectOutput_m_pBase;
    *(__int64*)(obj + 0x88) = (__int64)NiTArray_int_NiTMallocInterface_int_vftable;
    NiFree_NiMemoryDefines(value5);
    value6 = *(__int64 *)&((fields::ImageSpaceEffect *)obj)->pEffectInputs_m_pBase;
    *(__int64*)(obj + 0x70) = (__int64)NiTArray_vftable_ImageSpaceEffect;
    NiFree_NiMemoryDefines(value6);
    value7 = *(__int64 *)&((fields::ImageSpaceEffect *)obj)->pVSTextures_m_pBase;
    *(__int64*)(obj + 0x58) = (__int64)NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_vftable;
    NiFree_NiMemoryDefines(value7);
    value8 = *(__int64 *)&((fields::ImageSpaceEffect *)obj)->pTextures_m_pBase;
    *(__int64*)(obj + 0x40) = (__int64)NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_vftable;
    NiFree_NiMemoryDefines(value8);
    value9 = *(__int64 *)&((fields::ImageSpaceEffect *)obj)->pEffectParamList_m_pBase;
    *(__int64*)(obj + 0x28) = (__int64)NiTArray_vftable_ImageSpaceEffectParam;
    NiFree_NiMemoryDefines(value9);
    value10 = *(__int64 *)&((fields::ImageSpaceEffect *)obj)->pEffectList_m_pBase;
    *(__int64*)(obj + 0x10) = (__int64)NiTArray_ImageSpaceEffect_NiTMallocInterface_ImageSpaceEffect_vftable;
    NiFree_NiMemoryDefines(value10);
}
}   // namespace ns_ImageSpaceEffect_dtor

// @f4 0x1428ce3a0  bsshader/ImageSpaceEffect.cpp:242
namespace ns_ImageSpaceEffect_Render {
extern unsigned tls_index;                // _tls_index  // src: PDB 1.10.155
extern __declspec(thread) int etMemContextS;  // render-pass marker  // src: PDB 1.10.155

struct ImageSpaceEffect;
struct ImageSpaceEffectVtbl;
struct BSTriShape;

// NiTArray layout  // src: PDB 1.10.155
template <typename T>
struct NiTArray
{
    void* vftable;              // +0
    T** m_pBase;                // +8
    unsigned short m_usMaxSize; // +0x10
    unsigned short m_usSize;    // +0x12
    unsigned short m_usESize;   // +0x14
    unsigned short m_usGrowBy;  // +0x16
};

// ImageSpaceEffect  // src: PDB 1.10.155
struct ImageSpaceEffect
{
    ImageSpaceEffectVtbl* vftable;                    // +0
    bool bIsActive;                                   // +8
    bool bParamsChanged;                              // +9
    char pad0[6];                                     // +0xA
    NiTArray<ImageSpaceEffect> pEffectList;           // +0x10
    NiTArray<ImageSpaceEffectParam> pEffectParamList; // +0x28
    NiTArray<void> pTextures;                         // +0x40
    NiTArray<void> pVSTextures;                       // +0x58
    NiTArray<void> pEffectInputs;                     // +0x70
    NiTArray<void> pEffectOutput;                     // +0x88
    bool bIsComputeShader;                            // +0xA0

    void Render(BSTriShape* apGeometry, ImageSpaceEffectParam* apParam);
};

// vtable layout  // src: RTTI
struct ImageSpaceEffectVtbl
{
    void (*destructor)(ImageSpaceEffect*, int);                                     // +0x00
    void (*Render)(ImageSpaceEffect*, BSTriShape*, ImageSpaceEffectParam*);        // +0x08
    void (*Dispatch)(ImageSpaceEffect*, ImageSpaceEffectParam*, bool, int, void*); // +0x10
    void* slot18;                                                                   // +0x18
    void* slot20;                                                                   // +0x20
    void (*BorrowTextures)(ImageSpaceEffect*, ImageSpaceEffectParam*);             // +0x28
    void (*ReturnTextures)(ImageSpaceEffect*);                                     // +0x30
    void* slot38;                                                                   // +0x38
    void* slot40;                                                                   // +0x40
    void (*UpdateParams)(ImageSpaceEffect*, ImageSpaceEffectParam*);               // +0x48
    void (*SetRenderStates)(ImageSpaceEffect*, ImageSpaceEffectParam*);            // +0x50
    void (*RestoreRenderStates)(ImageSpaceEffect*, ImageSpaceEffectParam*);        // +0x58
};

extern void ImageSpaceEffect_AcquireRenderTargets(ImageSpaceEffect* apEffect);                         // AcquireRenderTargets  // src: PDB 1.10.155
extern void ImageSpaceEffect_ReleaseRenderTargets(ImageSpaceEffect* apEffect);                         // ReleaseRenderTargets  // src: PDB 1.10.155
extern void ImageSpaceEffect_ApplyEffectTextures(ImageSpaceEffect* apEffect, unsigned int auiIndex);  // ApplyEffectTextures  // src: PDB 1.10.155

// Saves and sets the thread-local render marker for the duration of the render.
struct RenderMarkerGuard
{
    int saved;
    RenderMarkerGuard() : saved(etMemContextS) { etMemContextS = 31; }
};

// ImageSpaceEffect::Render  // src: PDB 1.10.155
void ImageSpaceEffect::Render(BSTriShape* apGeometry, ImageSpaceEffectParam* apParam)
{
    RenderMarkerGuard guard;
    unsigned int i;
    __int64 v9;
    ImageSpaceEffectParam* effectParam;
    ImageSpaceEffect* effect;

    this->vftable->BorrowTextures(this, apParam);
    ImageSpaceEffect_AcquireRenderTargets(this);

    for (i = 0; i < this->pEffectList.m_usSize; ++i)
    {
        ImageSpaceEffect_ApplyEffectTextures(this, i);
        this->vftable->UpdateParams(this, apParam);

        v9 = i;
        effectParam = this->pEffectParamList.m_pBase[v9];
        this->vftable->SetRenderStates(this, effectParam);

        effect = this->pEffectList.m_pBase[v9];
        if (!effect->bIsComputeShader)
            effect->vftable->Render(effect, apGeometry, effectParam);
        else
            effect->vftable->Dispatch(effect, effectParam, false, 0, nullptr);

        this->vftable->RestoreRenderStates(this, effectParam);
    }

    ImageSpaceEffect_ReleaseRenderTargets(this);
    this->vftable->ReturnTextures(this);
    etMemContextS = guard.saved;
}
}   // namespace ns_ImageSpaceEffect_Render

// @f4 0x1428ce4d0  bsshader/ImageSpaceEffect.cpp:290
class ImageSpaceEffectVatsTarget;

void ImageSpaceEffect_Dispatch(ImageSpaceEffectVatsTarget*)
{
}

// @f4 0x1428ce4e0  bsshader/ImageSpaceEffect.cpp:483
namespace ns_ImageSpaceEffect_AcquireRenderTargets {
// An entry tracked by the owner; each entry holds three signed handle slots and a state byte.
struct ImageSpaceTexture {
    uint8_t pad00[0x10];
    int32_t iRenderTarget;
    int32_t iDepthBuffer;
    int32_t iStencilBuffer;
    uint8_t pad1C[8];
    uint8_t AcquiredTarget;
};

// The owner: a plain array of entry pointers plus a 16-bit live count.
struct ImageSpaceEffect {
    uint8_t pad00[0x48];
    ImageSpaceTexture** pTextures_m_pBase;
    uint16_t pTextures_m_usMaxSize;
    uint16_t pTextures_m_usSize;
    void AcquireRenderTargets();
};

extern uint8_t BSGraphics_gRenderTargetManager;

bool BSGraphics_RenderTargetManager_QIsAcquiredRenderTarget(void* manager, int32_t handle);
void BSGraphics_RenderTargetManager_AcquireRenderTarget(void* manager, int32_t handle);
bool BSGraphics_RenderTargetManager_QIsAcquiredDepthStencil(void* manager, int32_t handle);
void BSGraphics_RenderTargetManager_AcquireDepthStencil(void* manager, int32_t handle);

void ImageSpaceEffect::AcquireRenderTargets()
{
    uint32_t count = pTextures_m_usSize;
    for (uint32_t i = 2; i < count; ++i) {
        ImageSpaceTexture* entry = pTextures_m_pBase[i];
        if (entry->iRenderTarget >= 0) {
            bool done = !BSGraphics_RenderTargetManager_QIsAcquiredRenderTarget(&BSGraphics_gRenderTargetManager, entry->iRenderTarget);
            entry->AcquiredTarget = done;
            if (done)
                BSGraphics_RenderTargetManager_AcquireRenderTarget(&BSGraphics_gRenderTargetManager, entry->iRenderTarget);
        } else if (entry->iDepthBuffer >= 0) {
            bool done = !BSGraphics_RenderTargetManager_QIsAcquiredDepthStencil(&BSGraphics_gRenderTargetManager, entry->iDepthBuffer);
            entry->AcquiredTarget = done;
            if (done)
                BSGraphics_RenderTargetManager_AcquireDepthStencil(&BSGraphics_gRenderTargetManager, entry->iDepthBuffer);
        } else if (entry->iStencilBuffer >= 0) {
            bool done = !BSGraphics_RenderTargetManager_QIsAcquiredDepthStencil(&BSGraphics_gRenderTargetManager, entry->iStencilBuffer);
            entry->AcquiredTarget = done;
            if (done)
                BSGraphics_RenderTargetManager_AcquireDepthStencil(&BSGraphics_gRenderTargetManager, entry->iStencilBuffer);
        }
    }
}
}   // namespace ns_ImageSpaceEffect_AcquireRenderTargets

// @f4 0x1428ce5d0  bsshader/ImageSpaceEffect.cpp:495
namespace ns_ImageSpaceEffect_ReleaseRenderTargets {
struct HandlePool;
extern HandlePool BSGraphics_gRenderTargetManager;
void BSGraphics_RenderTargetManager_ReleaseRenderTarget(HandlePool* pool, int index);
void BSGraphics_RenderTargetManager_ReleaseDepthStencil(HandlePool* pool, int index);

struct ImageSpaceTexture
{
    uint64_t unk00;
    uint64_t pTexture;
    int iRenderTarget;    // 10
    int iDepthBuffer;  // 14
    int iStencilBuffer;   // 18
    uint32_t iFilterMode;
    uint32_t iClampMode;
    bool AcquiredTarget;        // 24
};

struct ImageSpaceEffect
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t pEffectList_m_pBase;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t pEffectParamList_m_pBase;
    uint64_t unk38;
    uint64_t unk40;
    ImageSpaceTexture** pTextures_m_pBase;  // 48
    uint16_t pTextures_m_usMaxSize;       // 50
    uint16_t pTextures_m_usSize;          // 52

    void ImageSpaceEffect_ReleaseRenderTargets();
};

void ImageSpaceEffect::ImageSpaceEffect_ReleaseRenderTargets()
{
    uint32_t total = pTextures_m_usSize;
    for (uint32_t i = 2; i < total; ++i)
    {
        ImageSpaceTexture* entry = pTextures_m_pBase[i];
        if (entry->AcquiredTarget)
        {
            if (entry->iRenderTarget >= 0)
                BSGraphics_RenderTargetManager_ReleaseRenderTarget(&BSGraphics_gRenderTargetManager, entry->iRenderTarget);
            else if (entry->iDepthBuffer >= 0)
                BSGraphics_RenderTargetManager_ReleaseDepthStencil(&BSGraphics_gRenderTargetManager, entry->iDepthBuffer);
            else if (entry->iStencilBuffer >= 0)
                BSGraphics_RenderTargetManager_ReleaseDepthStencil(&BSGraphics_gRenderTargetManager, entry->iStencilBuffer);
        }
        entry->AcquiredTarget = false;
    }
}
}   // namespace ns_ImageSpaceEffect_ReleaseRenderTargets

// @f4 0x1428ce670  bsshader/ImageSpaceEffect.cpp:212
namespace ns_ImageSpaceEffect_ApplyEffectTextures {
// Fills one node's child array from two per-node index tables: entries from
// the node's first index up to its max size come from (object, arg) pairs,
// then the entries before the first index come from a plain index list.

struct PtrArray
{
    void* vtbl;
    void** base;
    uint16_t maxSize;
    uint16_t size;
    uint16_t esize;
    uint16_t growBy;

    void SetAt(uint32_t index, void* element)
    {
        if (index >= size)
        {
            size = (uint16_t)(index + 1);
            if (element != 0)
                ++esize;
        }
        else if (element != 0)
        {
            if (base[index] == 0)
                ++esize;
        }
        else if (base[index] != 0)
        {
            --esize;
        }
        base[index] = element;
    }
};

struct ChildLink
{
    uint32_t object;
    int32_t arg;
};

struct Node
{
    uint8_t pad0[0x40];
    PtrArray children;  // +0x40
    uint8_t pad58[0x4c];
    uint32_t first;     // +0xa4
};

struct ImageSpaceEffect
{
    uint8_t pad0[0x10];
    PtrArray pEffectList;     // +0x10
    uint8_t pad28[0x18];
    PtrArray pTextures;   // +0x40
    uint8_t pad58[0x18];
    PtrArray pEffectInputs;     // +0x70
    PtrArray pEffectOutput;   // +0x88
    void ApplyEffectTextures(uint32_t index);
};

void ImageSpaceTexture_SetFilterMode(void* object, int32_t arg);

void ImageSpaceEffect::ApplyEffectTextures(uint32_t aiEffectIndex)
{
    Node* node = (Node*)pEffectList.base[aiEffectIndex];
    ChildLink* links = (ChildLink*)pEffectInputs.base[aiEffectIndex];
    uint32_t* indices = (uint32_t*)pEffectOutput.base[aiEffectIndex];
    uint32_t first = node->first;
    int32_t count = node->children.maxSize;
    for (int32_t i = first; i < count; ++i)
    {
        ChildLink* link = &links[i - first];
        if ((int32_t)link->object >= 0)
        {
            int32_t arg = link->arg;
            void* object = pTextures.base[link->object];
            node->children.SetAt(i, object);
            if (object)
                ImageSpaceTexture_SetFilterMode(object, arg);
        }
    }
    for (uint32_t i = 0; i < first; ++i)
    {
        void* object = pTextures.base[indices[i]];
        node->children.SetAt(i, object);
        if (object)
            ImageSpaceTexture_SetFilterMode(object, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    }
}
}   // namespace ns_ImageSpaceEffect_ApplyEffectTextures

// @f4 0x1428ce7e0  bsshader/ImageSpaceEffect.cpp:302
namespace ns_ImageSpaceEffect_SetEffectCount {
struct ImageSpaceEffect;
struct ImageSpaceTexture;
struct EffectInput;


// One image-space post process pass and the render targets it feeds.  src: PDB 1.10.155
struct ImageSpaceEffect {
    void* vftable;
    bool bIsActive;
    bool bParamsChanged;
    char pad[6];
    NiTPrimitiveArray<ImageSpaceEffect*> pEffectList;
    NiTPrimitiveArray<ImageSpaceEffectParam*> pEffectParamList;
    NiTPrimitiveArray<ImageSpaceTexture*> pTextures;
    NiTPrimitiveArray<ImageSpaceTexture*> pVSTextures;
    NiTPrimitiveArray<EffectInput*> pEffectInputs;
    NiTPrimitiveArray<int*> pEffectOutput;
    bool bIsComputeShader;
    unsigned int iNbOutput;
    bool bUseDynamicResolution;

    void SetEffectCount(int aiCount);  // src: PDB 1.10.155
};

void NiTArray_ImageSpaceEffect_NiTMallocInterface_ImageSpaceEffect_SetSize(NiTPrimitiveArray<ImageSpaceEffect*>* pList, unsigned int aiCount);
void NiTArray_SetSize_ImageSpaceEffectParam(NiTPrimitiveArray<ImageSpaceEffectParam*>* pList, unsigned int aiCount);
void NiTArray_SetSize_ImageSpaceEffect(NiTPrimitiveArray<EffectInput*>* pList, unsigned int aiCount);
void NiTArray_int_NiTMallocInterface_int_SetSize(NiTPrimitiveArray<int*>* pList, unsigned int aiCount);

// Resizes every per-pass array of this effect to the new pass count.
void ImageSpaceEffect::SetEffectCount(int aiCount)
{
    NiTArray_ImageSpaceEffect_NiTMallocInterface_ImageSpaceEffect_SetSize(&pEffectList, aiCount);
    NiTArray_SetSize_ImageSpaceEffectParam(&pEffectParamList, aiCount);
    NiTArray_SetSize_ImageSpaceEffect(&pEffectInputs, aiCount);
    NiTArray_int_NiTMallocInterface_int_SetSize(&pEffectOutput, aiCount);
}
}   // namespace ns_ImageSpaceEffect_SetEffectCount

// @f4 0x1428ce830  bsshader/ImageSpaceEffect.cpp:319
namespace ns_ImageSpaceEffect_SetEffect {
class ImageSpaceEffectParam;
// Three parallel NiTArray-style pointer arrays (base, max size, size, effective size)
// filled at the same index; the third slot gets a small 16-byte record holding an int.

struct PtrArray
{
    void* vtbl;
    void** base;
    uint16_t maxSize;
    uint16_t size;
    uint16_t esize;
    uint16_t growBy;

    void SetAt(uint32_t index, void* element)
    {
        if (index >= size)
        {
            size = (uint16_t)(index + 1);
            if (element != 0)
                ++esize;
        }
        else if (element != 0)
        {
            if (base[index] == 0)
                ++esize;
        }
        else if (base[index] != 0)
        {
            --esize;
        }
        base[index] = element;
    }
};

struct ImageSpaceEffect
{
    uint8_t pad0[0x10];
    PtrArray pEffectList;   // +0x10
    PtrArray pEffectParamList;  // +0x28
    uint8_t pad40[0x48];
    PtrArray pEffectOutput;   // +0x88
};

struct Target
{
    uint8_t pad0[0xa4];
    uint32_t dirty;   // +0xa4
};

extern void* MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

void ImageSpaceEffect_SetEffect(ImageSpaceEffect* owner, uint32_t aiEffectIndex, Target* apEffect, ImageSpaceEffectParam* apParam, int aiOutput)
{
    owner->pEffectList.SetAt(aiEffectIndex, apEffect);
    owner->pEffectParamList.SetAt(aiEffectIndex, apParam);
    int* rec = (int*)owner->pEffectOutput.base[aiEffectIndex];
    if (rec == 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        rec = (int*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x10, 0, false);
    }
    *rec = aiOutput;
    owner->pEffectOutput.SetAt(aiEffectIndex, rec);
    apEffect->dirty = 1;
}
}   // namespace ns_ImageSpaceEffect_SetEffect

// @f4 0x1428ce990  bsshader/ImageSpaceEffect.cpp:344
namespace ns_ImageSpaceEffect_SetEffect_2 {
class ImageSpaceEffectParam;
// Three parallel NiTArray-style pointer arrays (base, max size, size, effective size)
// filled at the same index; the third slot gets a small 16-byte record holding 2 ints.

struct PtrArray
{
    void* vtbl;
    void** base;
    uint16_t maxSize;
    uint16_t size;
    uint16_t esize;
    uint16_t growBy;

    void SetAt(uint32_t index, void* element)
    {
        if (index >= size)
        {
            size = (uint16_t)(index + 1);
            if (element != 0)
                ++esize;
        }
        else if (element != 0)
        {
            if (base[index] == 0)
                ++esize;
        }
        else if (base[index] != 0)
        {
            --esize;
        }
        base[index] = element;
    }
};

struct ImageSpaceEffect
{
    uint8_t pad0[0x10];
    PtrArray pEffectList;   // +0x10
    PtrArray pEffectParamList;  // +0x28
    uint8_t pad40[0x48];
    PtrArray pEffectOutput;   // +0x88
};

struct Target
{
    uint8_t pad0[0xa4];
    uint32_t dirty;   // +0xa4
};

extern void* MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

void ImageSpaceEffect_SetEffect_2(ImageSpaceEffect* owner, uint32_t aiEffectIndex, Target* apEffect, ImageSpaceEffectParam* apParam, int aiOutput1, int aiOutput2)
{
    owner->pEffectList.SetAt(aiEffectIndex, apEffect);
    owner->pEffectParamList.SetAt(aiEffectIndex, apParam);
    int* rec = (int*)owner->pEffectOutput.base[aiEffectIndex];
    if (rec == 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        rec = (int*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x10, 0, false);
    }
    rec[0] = aiOutput1;
    rec[1] = aiOutput2;
    owner->pEffectOutput.SetAt(aiEffectIndex, rec);
    apEffect->dirty = 2;
}
}   // namespace ns_ImageSpaceEffect_SetEffect_2

// @f4 0x1428ceaf0  bsshader/ImageSpaceEffect.cpp:371
namespace ns_ImageSpaceEffect_SetEffect_3 {
class ImageSpaceEffectParam;
// Three parallel NiTArray-style pointer arrays (base, max size, size, effective size)
// filled at the same index; the third slot gets a small 16-byte record holding 3 ints.

struct PtrArray
{
    void* vtbl;
    void** base;
    uint16_t maxSize;
    uint16_t size;
    uint16_t esize;
    uint16_t growBy;

    void SetAt(uint32_t index, void* element)
    {
        if (index >= size)
        {
            size = (uint16_t)(index + 1);
            if (element != 0)
                ++esize;
        }
        else if (element != 0)
        {
            if (base[index] == 0)
                ++esize;
        }
        else if (base[index] != 0)
        {
            --esize;
        }
        base[index] = element;
    }
};

struct ImageSpaceEffect
{
    uint8_t pad0[0x10];
    PtrArray pEffectList;   // +0x10
    PtrArray pEffectParamList;  // +0x28
    uint8_t pad40[0x48];
    PtrArray pEffectOutput;   // +0x88
};

struct Target
{
    uint8_t pad0[0xa4];
    uint32_t dirty;   // +0xa4
};

extern void* MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

void ImageSpaceEffect_SetEffect_3(ImageSpaceEffect* owner, uint32_t aiEffectIndex, Target* apEffect, ImageSpaceEffectParam* apParam, int aiOutput1, int aiOutput2, int aiOutput3)
{
    owner->pEffectList.SetAt(aiEffectIndex, apEffect);
    owner->pEffectParamList.SetAt(aiEffectIndex, apParam);
    int* rec = (int*)owner->pEffectOutput.base[aiEffectIndex];
    if (rec == 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        rec = (int*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x10, 0, false);
    }
    rec[0] = aiOutput1;
    rec[1] = aiOutput2;
    rec[2] = aiOutput3;
    owner->pEffectOutput.SetAt(aiEffectIndex, rec);
    apEffect->dirty = 3;
}
}   // namespace ns_ImageSpaceEffect_SetEffect_3

// @f4 0x1428cec60  bsshader/ImageSpaceEffect.cpp:400
namespace ns_ImageSpaceEffect_SetEffect_4 {
class ImageSpaceEffectParam;
// Three parallel NiTArray-style pointer arrays (base, max size, size, effective size)
// filled at the same index; the third slot gets a small 16-byte record holding 4 ints.

struct PtrArray
{
    void* vtbl;
    void** base;
    uint16_t maxSize;
    uint16_t size;
    uint16_t esize;
    uint16_t growBy;

    void SetAt(uint32_t index, void* element)
    {
        if (index >= size)
        {
            size = (uint16_t)(index + 1);
            if (element != 0)
                ++esize;
        }
        else if (element != 0)
        {
            if (base[index] == 0)
                ++esize;
        }
        else if (base[index] != 0)
        {
            --esize;
        }
        base[index] = element;
    }
};

struct ImageSpaceEffect
{
    uint8_t pad0[0x10];
    PtrArray pEffectList;   // +0x10
    PtrArray pEffectParamList;  // +0x28
    uint8_t pad40[0x48];
    PtrArray pEffectOutput;   // +0x88
};

struct Target
{
    uint8_t pad0[0xa4];
    uint32_t dirty;   // +0xa4
};

extern void* MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

void ImageSpaceEffect_SetEffect_4(ImageSpaceEffect* owner, uint32_t aiEffectIndex, Target* apEffect, ImageSpaceEffectParam* apParam, int aiOutput1, int aiOutput2, int aiOutput3, int aiOutput4)
{
    owner->pEffectList.SetAt(aiEffectIndex, apEffect);
    owner->pEffectParamList.SetAt(aiEffectIndex, apParam);
    int* rec = (int*)owner->pEffectOutput.base[aiEffectIndex];
    if (rec == 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        rec = (int*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x10, 0, false);
    }
    rec[0] = aiOutput1;
    rec[1] = aiOutput2;
    rec[2] = aiOutput3;
    rec[3] = aiOutput4;
    owner->pEffectOutput.SetAt(aiEffectIndex, rec);
    apEffect->dirty = 4;
}
}   // namespace ns_ImageSpaceEffect_SetEffect_4

// @f4 0x1428cedd0  bsshader/ImageSpaceEffect.cpp:69
namespace ns_ImageSpaceEffect_SetEffectInputs {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, uint32_t a, bool b);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct ImageSpaceEffect {
    uint8_t unk00[0x78];
    void** pEffectInputs_m_pBase;
    uint8_t unk80[2];
    uint16_t pEffectInputs_m_usSize;
    uint16_t pEffectInputs_m_usESize;
};

extern "C" void ImageSpaceEffect_SetEffectInputs(ImageSpaceEffect* self, uint32_t aiEffectIndex, uint32_t aiInput1, uint32_t aiFilterMode1)
{
    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* rax = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 8, 0, false);
    void* rdx = rax;
    *reinterpret_cast<uint32_t*>(rax) = aiInput1;
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rax) + 4) = aiFilterMode1;
    uint16_t cx = self->pEffectInputs_m_usSize;
    if (aiEffectIndex >= cx) {
        self->pEffectInputs_m_usSize = static_cast<uint16_t>(aiEffectIndex + 1);
    } else {
        void** arr = self->pEffectInputs_m_pBase;
        if (arr[aiEffectIndex] != nullptr) {
            goto store;
        }
    }
    ++self->pEffectInputs_m_usESize;
store:
    self->pEffectInputs_m_pBase[aiEffectIndex] = rdx;
}
}   // namespace ns_ImageSpaceEffect_SetEffectInputs

// @f4 0x1428cee80  bsshader/ImageSpaceEffect.cpp:87
namespace ns_ImageSpaceEffect_SetEffectInputs_2 {
extern "C" {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
}

// A slot record built by the index table on first use.
struct TableEntry
{
    uint32_t unk00;     // +0x00
    uint32_t unk04;     // +0x04
    uint32_t unk08;     // +0x08
    uint32_t unk0c;     // +0x0c
};

// The index table: a heap block of slot pointers, its high-water mark and
// the number of occupied slots.
struct ImageSpaceEffect
{
    uint64_t unk00[15];         // +0x00 .. +0x77
    TableEntry** pEffectInputs_m_pBase;       // +0x78
    uint16_t pEffectInputs_m_usMaxSize;             // +0x80
    uint16_t pEffectInputs_m_usSize;          // +0x82
    uint16_t pEffectInputs_m_usESize;              // +0x84
    void SetEffectInputs(uint32_t index, uint32_t value1, uint32_t value2, uint32_t value3, uint32_t value4);
};

void ImageSpaceEffect::SetEffectInputs(uint32_t aiEffectIndex, uint32_t aiInput1,
                   uint32_t aiInput2, uint32_t aiFilterMode1, uint32_t aiFilterMode2)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    TableEntry* entry = (TableEntry*)MemoryManager_Instance_cbuffer.Allocate(sizeof(TableEntry), 0, false);
    entry->unk04 = aiFilterMode1;
    entry->unk00 = aiInput1;
    entry->unk08 = aiInput2;
    entry->unk0c = aiFilterMode2;

    if (aiEffectIndex >= pEffectInputs_m_usSize)
    {
        pEffectInputs_m_usSize = (uint16_t)(aiEffectIndex + 1);
        ++pEffectInputs_m_usESize;
    }
    else if (pEffectInputs_m_pBase[aiEffectIndex] == nullptr)
    {
        ++pEffectInputs_m_usESize;
    }

    pEffectInputs_m_pBase[aiEffectIndex] = entry;
}
}   // namespace ns_ImageSpaceEffect_SetEffectInputs_2

// @f4 0x1428cef40  bsshader/ImageSpaceEffect.cpp:108
namespace ns_ImageSpaceEffect_SetEffectInputs_3 {
struct LocalMemoryManager;
extern LocalMemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(LocalMemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(LocalMemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

struct ImageSpaceEffect {
    uint8_t unk00[0x78];
    void** pEffectInputs_m_pBase;
    uint8_t unk80[2];
    uint16_t pEffectInputs_m_usSize;
    uint16_t pEffectInputs_m_usESize;
    void SetEffectInputs(uint32_t index, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f);
};

struct Entry {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
};

void ImageSpaceEffect::SetEffectInputs(uint32_t aiEffectIndex, uint32_t aiInput1, uint32_t aiInput2, uint32_t aiInput3,
                   uint32_t aiFilterMode1, uint32_t aiFilterMode2, uint32_t aiFilterMode3)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    Entry* entry = (Entry*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, 0, false);
    entry->unk04 = aiFilterMode1;
    entry->unk00 = aiInput1;
    entry->unk0c = aiFilterMode2;
    entry->unk08 = aiInput2;
    entry->unk10 = aiInput3;
    entry->unk14 = aiFilterMode3;

    uint16_t capacity = pEffectInputs_m_usSize;
    if (aiEffectIndex >= capacity) {
        pEffectInputs_m_usSize = (uint16_t)(aiEffectIndex + 1);
    } else {
        if (pEffectInputs_m_pBase[aiEffectIndex] != 0)
            goto store;
    }
    ++pEffectInputs_m_usESize;

store:
    pEffectInputs_m_pBase[aiEffectIndex] = entry;
}
}   // namespace ns_ImageSpaceEffect_SetEffectInputs_3

// @f4 0x1428cf010  bsshader/ImageSpaceEffect.cpp:133
namespace ns_ImageSpaceEffect_SetEffectInputs_4 {
// src: PC_PDB_2019 0x1428cf010

namespace BSGraphics
{
    // How the renderer samples a texture bound to an effect input slot.
    enum TextureFilterMode : int
    {
        TF_Nearest = 0,
        TF_Linear = 1
    };
}

class ImageSpaceTexture;
class MemoryManager;

// The allocator singleton and the state its pools publish, at their fixed addresses: the initialisation buffer it
// writes to starts at the singleton's own address.
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

// The engine's allocator.  src: PC_PDB_2019 (callee names)
class MemoryManager
{
public:
    // A block of uninitialised memory; the first request brings the pools up.
    void* AllocateObject(unsigned __int64 auiSize)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            UpdateInitState((char*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return Allocate(auiSize, 0, false);
    }

    void* Allocate(unsigned __int64 auiSize, unsigned int auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apuiInitState);
};


// An image-space effect: the inputs it reads and the textures it binds.
class ImageSpaceEffect
{
public:
    // One input slot pair: the shader input and the filter mode it is sampled with.
    struct EffectInput
    {
        int iInput1;                                  // +0x00
        BSGraphics::TextureFilterMode eFilterMode1;   // +0x04
        int iInput2;                                  // +0x08
        BSGraphics::TextureFilterMode eFilterMode2;   // +0x0c
        int iInput3;                                  // +0x10
        BSGraphics::TextureFilterMode eFilterMode3;   // +0x14
        int iInput4;                                  // +0x18
        BSGraphics::TextureFilterMode eFilterMode4;   // +0x1c
    };

    virtual void Update();   // the class is polymorphic

    void SetEffectInputs(int aiEffectIndex, int aiInput1, int aiInput2, int aiInput3, int aiInput4,
                         BSGraphics::TextureFilterMode aiFilterMode1, BSGraphics::TextureFilterMode aiFilterMode2,
                         BSGraphics::TextureFilterMode aiFilterMode3, BSGraphics::TextureFilterMode aiFilterMode4);

    bool bIsActive;                                              // +0x08
    bool bParamsChanged;                                         // +0x09
    NiTPrimitiveArray<ImageSpaceEffect*> pEffectList;            // +0x10
    NiTPrimitiveArray<ImageSpaceEffectParam*> pEffectParamList;  // +0x28
    NiTPrimitiveArray<ImageSpaceTexture*> pTextures;             // +0x40
    NiTPrimitiveArray<ImageSpaceTexture*> pVSTextures;           // +0x58
    NiTPrimitiveArray<EffectInput*> pEffectInputs;               // +0x70
    NiTPrimitiveArray<int*> pEffectOutput;                       // +0x88
    bool bIsComputeShader;                                       // +0xa0
    unsigned int iNbOutput;                                      // +0xa4
    bool bUseDynamicResolution;                                  // +0xa8
};

// Points the effect's input slot aiEffectIndex at a new pair of inputs and filter modes.
void ImageSpaceEffect::SetEffectInputs(int aiEffectIndex, int aiInput1, int aiInput2, int aiInput3, int aiInput4,
                                       BSGraphics::TextureFilterMode aiFilterMode1, BSGraphics::TextureFilterMode aiFilterMode2,
                                       BSGraphics::TextureFilterMode aiFilterMode3, BSGraphics::TextureFilterMode aiFilterMode4)
{
    EffectInput* pInput = (EffectInput*)MemoryManager_Instance_cbuffer.AllocateObject(sizeof(EffectInput));

    pInput->iInput1 = aiInput1;
    pInput->eFilterMode1 = aiFilterMode1;
    pInput->iInput2 = aiInput2;
    pInput->eFilterMode2 = aiFilterMode2;
    pInput->iInput3 = aiInput3;
    pInput->eFilterMode3 = aiFilterMode3;
    pInput->iInput4 = aiInput4;
    pInput->eFilterMode4 = aiFilterMode4;

    const unsigned int uiIndex = (unsigned int)aiEffectIndex;

    // A slot past the filled part extends it; a slot that was empty counts as newly used.
    if (uiIndex >= (unsigned int)pEffectInputs.m_usSize)
    {
        pEffectInputs.m_usSize = (unsigned short)(uiIndex + 1);
        ++pEffectInputs.m_usESize;
    }
    else if (pEffectInputs.m_pBase[uiIndex] == 0)
    {
        ++pEffectInputs.m_usESize;
    }

    pEffectInputs.m_pBase[uiIndex] = pInput;
}
}   // namespace ns_ImageSpaceEffect_SetEffectInputs_4

// @f4 0x1428cf0e0  bsshader/ImageSpaceEffect.cpp:160
namespace ns_ImageSpaceEffect_SetEffectInputs_5 {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* mgr, void* fence);
void* MemoryManager_Allocate(void* mgr, unsigned int size, void* arg, bool zero);

// ImageSpaceEffect::EffectInput  // src: PDB 1.10.155
struct EffectInput
{
    int iTexIndex;   // +0
    int iFilterMode; // +4
};

// NiTArray<EffectInput*> layout  // src: PDB 1.10.155
struct EffectInputArray
{
    void* vftable;              // +0
    EffectInput** m_pBase;      // +8
    unsigned short m_usMaxSize; // +0x10
    unsigned short m_usSize;    // +0x12
    unsigned short m_usESize;   // +0x14
    unsigned short m_usGrowBy;  // +0x16
};

// ImageSpaceEffect  // src: PDB 1.10.155
struct ImageSpaceEffect
{
    void* vftable;                     // +0
    bool bIsActive;                    // +8
    bool bParamsChanged;               // +9
    char pad0[6];                      // +0xA
    EffectInputArray pEffectList;      // +0x10
    EffectInputArray pEffectParamList; // +0x28
    EffectInputArray pTextures;        // +0x40
    EffectInputArray pVSTextures;      // +0x58
    EffectInputArray pEffectInputs;    // +0x70
    void SetEffectInputs(unsigned int aiEffectIndex, int aiInput1, int aiInput2, int aiInput3, int aiInput4, int aiInput5, int aiFilterMode1, int aiFilterMode2, int aiFilterMode3, int aiFilterMode4, int aiFilterMode5);
};

// ImageSpaceEffect::SetEffectInputs  // src: PDB 1.10.155
void ImageSpaceEffect::SetEffectInputs(unsigned int aiEffectIndex,
                   int aiInput1, int aiInput2, int aiInput3, int aiInput4, int aiInput5,
                   int aiFilterMode1, int aiFilterMode2, int aiFilterMode3,
                   int aiFilterMode4, int aiFilterMode5)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    EffectInput* inputs = (EffectInput*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x28, nullptr, false);
    inputs[0].iFilterMode = aiFilterMode1;
    inputs[1].iFilterMode = aiFilterMode2;
    inputs[0].iTexIndex = aiInput1;
    inputs[2].iTexIndex = aiInput3;
    inputs[1].iTexIndex = aiInput2;
    inputs[2].iFilterMode = aiFilterMode3;
    inputs[3].iTexIndex = aiInput4;
    inputs[3].iFilterMode = aiFilterMode4;
    inputs[4].iTexIndex = aiInput5;
    inputs[4].iFilterMode = aiFilterMode5;

    if (aiEffectIndex >= pEffectInputs.m_usSize)
    {
        pEffectInputs.m_usSize = static_cast<unsigned short>(aiEffectIndex + 1);
        ++pEffectInputs.m_usESize;
    }
    else if (pEffectInputs.m_pBase[aiEffectIndex] == nullptr)
    {
        ++pEffectInputs.m_usESize;
    }
    pEffectInputs.m_pBase[aiEffectIndex] = inputs;
}
}   // namespace ns_ImageSpaceEffect_SetEffectInputs_5

// @f4 0x1428cf1d0  bsshader/ImageSpaceEffect.cpp:189
namespace ns_ImageSpaceEffect_SetEffectInputs_6 {
// src: PC_PDB_2019 0x1428cf1d0

namespace BSGraphics
{
    enum TextureFilterMode
    {
        TF_None,
        TF_Point,
        TF_Linear,
        TF_Anisotropic
    };
}

class ImageSpaceTexture;

class MemoryManager
{
public:
    void* Allocate(unsigned __int64 auiSize, unsigned int auiAlignment, bool abAlignUp);

protected:
    static void UpdateInitState(char* apBase, unsigned int* apuiFence);

    friend class ImageSpaceEffect;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;


class ImageSpaceEffect
{
public:
    // One texture input of an image space effect: a texture index and the filter mode it is sampled with.
    struct EffectInput
    {
        int iInput1;
        BSGraphics::TextureFilterMode eFilterMode1;
        int iInput2;
        BSGraphics::TextureFilterMode eFilterMode2;
        int iInput3;
        BSGraphics::TextureFilterMode eFilterMode3;
        int iInput4;
        BSGraphics::TextureFilterMode eFilterMode4;
        int iInput5;
        BSGraphics::TextureFilterMode eFilterMode5;
        int iInput6;
        BSGraphics::TextureFilterMode eFilterMode6;
    };

    void SetEffectInputs(int aiEffectIndex, int aiInput1, int aiInput2, int aiInput3, int aiInput4, int aiInput5,
                         int aiInput6, BSGraphics::TextureFilterMode aiFilterMode1,
                         BSGraphics::TextureFilterMode aiFilterMode2, BSGraphics::TextureFilterMode aiFilterMode3,
                         BSGraphics::TextureFilterMode aiFilterMode4, BSGraphics::TextureFilterMode aiFilterMode5,
                         BSGraphics::TextureFilterMode aiFilterMode6);

    void* m_pVTable;                                                     // 0x00
    bool m_bIsActive;                                                    // 0x08
    bool m_bParamsChanged;                                               // 0x09
    NiTPrimitiveArray<ImageSpaceEffect*> m_EffectList;                   // 0x10
    NiTPrimitiveArray<ImageSpaceEffectParam*> m_EffectParamList;         // 0x28
    NiTPrimitiveArray<ImageSpaceTexture*> m_Textures;                    // 0x40
    NiTPrimitiveArray<ImageSpaceTexture*> m_VSTextures;                  // 0x58
    NiTPrimitiveArray<EffectInput*> m_EffectInputs;                      // 0x70
};

void ImageSpaceEffect::SetEffectInputs(int aiEffectIndex, int aiInput1, int aiInput2, int aiInput3, int aiInput4,
                                       int aiInput5, int aiInput6, BSGraphics::TextureFilterMode aiFilterMode1,
                                       BSGraphics::TextureFilterMode aiFilterMode2,
                                       BSGraphics::TextureFilterMode aiFilterMode3,
                                       BSGraphics::TextureFilterMode aiFilterMode4,
                                       BSGraphics::TextureFilterMode aiFilterMode5,
                                       BSGraphics::TextureFilterMode aiFilterMode6)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager::UpdateInitState((char*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    EffectInput* pInput = (EffectInput*)MemoryManager_Instance_cbuffer.Allocate(sizeof(EffectInput), 0, false);

    pInput->iInput1 = aiInput1;
    pInput->eFilterMode1 = aiFilterMode1;
    pInput->iInput2 = aiInput2;
    pInput->eFilterMode2 = aiFilterMode2;
    pInput->iInput3 = aiInput3;
    pInput->eFilterMode3 = aiFilterMode3;
    pInput->iInput4 = aiInput4;
    pInput->eFilterMode4 = aiFilterMode4;
    pInput->iInput5 = aiInput5;
    pInput->eFilterMode5 = aiFilterMode5;
    pInput->iInput6 = aiInput6;
    pInput->eFilterMode6 = aiFilterMode6;

    unsigned int uiIndex = (unsigned int)aiEffectIndex;

    if (uiIndex >= (unsigned int)m_EffectInputs.m_usSize)
    {
        m_EffectInputs.m_usSize = (uint16_t)(uiIndex + 1);
        ++m_EffectInputs.m_usESize;
    }
    else if (m_EffectInputs.m_pBase[uiIndex] == nullptr)
    {
        ++m_EffectInputs.m_usESize;
    }

    m_EffectInputs.m_pBase[uiIndex] = pInput;
}
}   // namespace ns_ImageSpaceEffect_SetEffectInputs_6

// @f4 0x1428cf2d0  bsshader/ImageSpaceEffect.cpp:426
namespace ns_ImageSpaceEffect_SetTexture {
class ImageSpaceTexture;
struct ImageSpaceEffect {
    uint8_t unk00[0x48];
    void** pTextures_m_pBase;
    uint16_t pTextures_m_usMaxSize;
    uint16_t pTextures_m_usSize;
    uint16_t pTextures_m_usESize;
    void SetTexture(uint32_t index, ImageSpaceTexture* object, uint32_t arg);
};

void ImageSpaceTexture_SetFilterMode(void* object, uint32_t index);

void ImageSpaceEffect::SetTexture(uint32_t aiIndex, ImageSpaceTexture* apTex, uint32_t aiFilterMode)
{
    uint16_t highWater = pTextures_m_usSize;
    if (aiIndex >= highWater) {
        pTextures_m_usSize = (uint16_t)(aiIndex + 1);
        if (apTex != 0)
            ++pTextures_m_usESize;
    } else {
        void** slot = &pTextures_m_pBase[aiIndex];
        if (apTex != 0) {
            if (*slot == 0)
                ++pTextures_m_usESize;
        } else {
            if (*slot != 0)
                pTextures_m_usESize += 0xffff;
        }
    }

    pTextures_m_pBase[aiIndex] = apTex;

    if (apTex != 0)
        ImageSpaceTexture_SetFilterMode(apTex, aiFilterMode);
}
}   // namespace ns_ImageSpaceEffect_SetTexture

// @f4 0x1428cf340  bsshader/ImageSpaceEffect.cpp:436
namespace ns_ImageSpaceEffect_SetVSTexture {
struct IndexedEntry;
void ImageSpaceTexture_SetFilterMode(IndexedEntry* entry, uint32_t ownerIndex);

struct ImageSpaceEffect
{
    std::aligned_storage<0x60, 8>::type ownerState;
    IndexedEntry** pVSTextures_m_pBase;
    uint16_t pVSTextures_m_usMaxSize;
    uint16_t pVSTextures_m_usSize;
    uint16_t pVSTextures_m_usESize;

    void ImageSpaceEffect_SetVSTexture(uint32_t slot, IndexedEntry* entry, uint32_t ownerIndex);
};

void ImageSpaceEffect::ImageSpaceEffect_SetVSTexture(uint32_t aiIndex, IndexedEntry* apTex, uint32_t aiFilterMode)
{
    if (aiIndex >= pVSTextures_m_usSize)
    {
        pVSTextures_m_usSize = static_cast<uint16_t>(aiIndex + 1);
        if (apTex)
        {
            ++pVSTextures_m_usESize;
        }
    }
    else if (apTex)
    {
        if (!pVSTextures_m_pBase[aiIndex])
        {
            ++pVSTextures_m_usESize;
        }
    }
    else if (pVSTextures_m_pBase[aiIndex])
    {
        pVSTextures_m_usESize += static_cast<uint16_t>(-1);
    }

    pVSTextures_m_pBase[aiIndex] = apTex;
    if (apTex)
    {
        return ImageSpaceTexture_SetFilterMode(apTex, aiFilterMode);
    }
}
}   // namespace ns_ImageSpaceEffect_SetVSTexture

// @f4 0x1428cf3b0  bsshader/ImageSpaceEffect.cpp:453
namespace ns_ImageSpaceEffectOption_Render {
class BSTriShape;
class ImageSpaceTexture;
class ImageSpaceManager;
void ImageSpaceTexture_SetFilterMode(ImageSpaceTexture*, int);

template<class T> struct NiTPrimitiveArray {
    void* vtable;
    T* data;
    unsigned short capacity, end, count, growBy;
    void SetAt(unsigned i, T value) {
        if (i >= end) {
            end = static_cast<unsigned short>(i + 1);
            if (value)
                ++count;
        } else if (value) {
            if (!data[i])
                ++count;
        } else if (data[i]) {
            --count;
        }
        data[i] = value;
    }
};
class ImageSpaceEffect {
public:
    struct EffectInput { int index, mode; };
    virtual ~ImageSpaceEffect();
    virtual void Render(BSTriShape*, ImageSpaceEffectParam*);
    struct EffectDesc;
    virtual void Dispatch(ImageSpaceEffectParam*, bool, unsigned, EffectDesc*);
    virtual void Setup(ImageSpaceManager*, ImageSpaceEffectParam*);
    virtual void Shutdown();
    virtual void BorrowTextures(ImageSpaceEffectParam*);
    virtual void ReturnTextures();
    virtual void UpdateComputeShaderParam(unsigned);
    virtual bool IsActive();
    virtual bool UpdateParams(ImageSpaceEffectParam*);
    virtual bool SetRenderStates(ImageSpaceEffectParam*);
    virtual bool RestoreRenderStates(ImageSpaceEffectParam*);

    bool bIsActive, bParamsChanged;
    NiTPrimitiveArray<ImageSpaceEffect*> pEffectList;
    NiTPrimitiveArray<ImageSpaceEffectParam*> pEffectParamList;
    NiTPrimitiveArray<ImageSpaceTexture*> pTextures, pVSTextures;
    NiTPrimitiveArray<EffectInput*> pEffectInputs;
    NiTPrimitiveArray<int*> pEffectOutput;
    bool bIsComputeShader;
    unsigned iNbOutput;
    bool bUseDynamicResolution;
};
class ImageSpaceEffectOption : public ImageSpaceEffect {
    NiTPrimitiveArray<bool> pEffectOn;
    virtual void Render(BSTriShape* apGeometry, ImageSpaceEffectParam* apParam);
};

// src: PC_PDB_2019 0x1428cf3b0
void ImageSpaceEffectOption::Render(BSTriShape* apGeometry, ImageSpaceEffectParam* apParam)
{
    BorrowTextures(apParam);
    for (unsigned i = 0; i < pEffectList.end; ++i) {
        if (!pEffectOn.data[i])
            continue;
        ImageSpaceEffect* effect = pEffectList.data[i];
        EffectInput* inputs = pEffectInputs.data[i];
        int* outputs = pEffectOutput.data[i];
        unsigned outputCount = effect->iNbOutput;
        int capacity = effect->pTextures.capacity;
        for (int j = outputCount; j < capacity; ++j) {
            EffectInput& input = inputs[j - outputCount];
            if (input.index >= 0) {
                int mode = input.mode;
                ImageSpaceTexture* texture = pTextures.data[static_cast<unsigned>(input.index)];
                effect->pTextures.SetAt(j, texture);
                if (texture)
                    ImageSpaceTexture_SetFilterMode(texture, mode);
            }
        }
        for (unsigned j = 0; j < outputCount; ++j) {
            ImageSpaceTexture* texture = pTextures.data[static_cast<unsigned>(outputs[j])];
            effect->pTextures.SetAt(j, texture);
            if (texture)
                ImageSpaceTexture_SetFilterMode(texture, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        }
        UpdateParams(apParam);
        ImageSpaceEffectParam* pass = pEffectParamList.data[i];
        SetRenderStates(pass);
        pEffectList.data[i]->Render(apGeometry, pass);
        RestoreRenderStates(pass);
    }
    ReturnTextures();
}
}   // namespace ns_ImageSpaceEffectOption_Render

// @f4 0x1428cf600  gamebryo/corelibs/nimain/NiTArray.inl:19
namespace ns_NiTArray_int_NiTMallocInterface_int_ctor {
// NiTArray<int*, NiTMallocInterface<int*>> (Gamebryo array of 8-byte int* elements: base, max size, size, used size, grow-by).  src: RTTI
struct NiTArray_int {
    const void* const* vtable;
    void** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// vtable of NiTArray<int*, NiTMallocInterface<int*>> (src: RTTI)
extern const void* const NiTArray_int_NiTMallocInterface_int_vftable[];
// NiTMallocInterface allocation
void* NiMalloc_uint64(size_t bytes);

// src: RTTI: constructor of NiTArray<int*, NiTMallocInterface<int*>>(maxSize, growBy)
NiTArray_int* ConstructNiTArray_int(NiTArray_int* array, uint16_t uiMaxSize, uint16_t uiGrowBy)
{
    array->vtable = NiTArray_int_NiTMallocInterface_int_vftable;
    array->m_usMaxSize = uiMaxSize;
    array->m_usGrowBy = uiGrowBy;
    array->m_usSize = 0;
    array->m_usESize = 0;
    if (uiMaxSize) {
        array->m_pBase = (void**)NiMalloc_uint64(sizeof(void*) * uiMaxSize);
    } else {
        array->m_pBase = nullptr;
    }
    return array;
}
}   // namespace ns_NiTArray_int_NiTMallocInterface_int_ctor

// @f4 0x1428cf650  gamebryo/corelibs/nimain/NiTArray.inl:19
namespace ns_NiTArray_ctor_ImageSpaceEffect {
// NiTArray<ImageSpaceEffect::EffectInput*, NiTMallocInterface<ImageSpaceEffect::EffectInput*>> (Gamebryo array of 8-byte ImageSpaceEffect::EffectInput* elements: base, max size, size, used size, grow-by).  src: RTTI
struct NiTArray_ImageSpaceEffectEffectInput {
    const void* const* vtable;
    void** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// vtable of NiTArray<ImageSpaceEffect::EffectInput*, NiTMallocInterface<ImageSpaceEffect::EffectInput*>> (src: RTTI)
extern const void* const NiTArray_vftable_ImageSpaceEffect[];
// NiTMallocInterface allocation
void* NiMalloc_uint64(size_t bytes);

// src: RTTI: constructor of NiTArray<ImageSpaceEffect::EffectInput*, NiTMallocInterface<ImageSpaceEffect::EffectInput*>>(maxSize, growBy)
NiTArray_ImageSpaceEffectEffectInput* ConstructNiTArray_ImageSpaceEffectEffectInput(NiTArray_ImageSpaceEffectEffectInput* array, uint16_t uiMaxSize, uint16_t uiGrowBy)
{
    array->vtable = NiTArray_vftable_ImageSpaceEffect;
    array->m_usMaxSize = uiMaxSize;
    array->m_usGrowBy = uiGrowBy;
    array->m_usSize = 0;
    array->m_usESize = 0;
    if (uiMaxSize) {
        array->m_pBase = (void**)NiMalloc_uint64(sizeof(void*) * uiMaxSize);
    } else {
        array->m_pBase = nullptr;
    }
    return array;
}
}   // namespace ns_NiTArray_ctor_ImageSpaceEffect

// @f4 0x1428cf6a0  gamebryo/corelibs/nimain/NiTArray.inl:19
namespace ns_NiTArray_ctor_ImageSpaceEffectParam {
// NiTArray<ImageSpaceEffectParam*, NiTMallocInterface<ImageSpaceEffectParam*>> (Gamebryo array of 8-byte ImageSpaceEffectParam* elements: base, max size, size, used size, grow-by).  src: RTTI
struct NiTArray_ImageSpaceEffectParam {
    const void* const* vtable;
    void** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// vtable of NiTArray<ImageSpaceEffectParam*, NiTMallocInterface<ImageSpaceEffectParam*>> (src: RTTI)
extern const void* const NiTArray_vftable_ImageSpaceEffectParam[];
// NiTMallocInterface allocation
void* NiMalloc_uint64(size_t bytes);

// src: RTTI: constructor of NiTArray<ImageSpaceEffectParam*, NiTMallocInterface<ImageSpaceEffectParam*>>(maxSize, growBy)
NiTArray_ImageSpaceEffectParam* ConstructNiTArray_ImageSpaceEffectParam(NiTArray_ImageSpaceEffectParam* array, uint16_t uiMaxSize, uint16_t uiGrowBy)
{
    array->vtable = NiTArray_vftable_ImageSpaceEffectParam;
    array->m_usMaxSize = uiMaxSize;
    array->m_usGrowBy = uiGrowBy;
    array->m_usSize = 0;
    array->m_usESize = 0;
    if (uiMaxSize) {
        array->m_pBase = (void**)NiMalloc_uint64(sizeof(void*) * uiMaxSize);
    } else {
        array->m_pBase = nullptr;
    }
    return array;
}
}   // namespace ns_NiTArray_ctor_ImageSpaceEffectParam

// @f4 0x1428cf6f0  gamebryo/corelibs/nimain/NiTArray.inl:19
namespace ns_NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_ctor {
// NiTArray<ImageSpaceTexture*, NiTMallocInterface<ImageSpaceTexture*>> (Gamebryo array of 8-byte ImageSpaceTexture* elements: base, max size, size, used size, grow-by).  src: RTTI
struct NiTArray_ImageSpaceTexture {
    const void* const* vtable;
    void** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// vtable of NiTArray<ImageSpaceTexture*, NiTMallocInterface<ImageSpaceTexture*>> (src: RTTI)
extern const void* const NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_vftable[];
// NiTMallocInterface allocation
void* NiMalloc_uint64(size_t bytes);

// src: RTTI: constructor of NiTArray<ImageSpaceTexture*, NiTMallocInterface<ImageSpaceTexture*>>(maxSize, growBy)
NiTArray_ImageSpaceTexture* ConstructNiTArray_ImageSpaceTexture(NiTArray_ImageSpaceTexture* array, uint16_t uiMaxSize, uint16_t uiGrowBy)
{
    array->vtable = NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_vftable;
    array->m_usMaxSize = uiMaxSize;
    array->m_usGrowBy = uiGrowBy;
    array->m_usSize = 0;
    array->m_usESize = 0;
    if (uiMaxSize) {
        array->m_pBase = (void**)NiMalloc_uint64(sizeof(void*) * uiMaxSize);
    } else {
        array->m_pBase = nullptr;
    }
    return array;
}
}   // namespace ns_NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_ctor

// @f4 0x1428cf740  gamebryo/corelibs/nimain/NiTArray.inl:471
namespace ns_NiTPrimitiveArray_int_ctor {
// NiTPrimitiveArray<int*>, a NiTArray<int*, NiTMallocInterface<int*>> (Gamebryo array of 8-byte elements: base, max size, size, used size,
// grow-by).  src: RTTI
struct NiTPrimitiveArray_int {
    const void* const* vtable;
    void** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// vtables of the NiTArray<int*, NiTMallocInterface<int*>> base and of NiTPrimitiveArray<int*> (src: RTTI)
extern const void* const NiTArray_int_NiTMallocInterface_int_vftable[];
extern const void* const NiTPrimitiveArray_int_vftable[];
// NiTMallocInterface allocation
void* NiMalloc_uint64(size_t bytes);

// src: RTTI: constructor of NiTPrimitiveArray<int*>(maxSize, growBy) (base constructor inlined)
NiTPrimitiveArray_int* ConstructNiTPrimitiveArray_int(NiTPrimitiveArray_int* array, uint16_t uiMaxSize, uint16_t uiGrowBy)
{
    array->vtable = NiTArray_int_NiTMallocInterface_int_vftable;
    array->m_usMaxSize = uiMaxSize;
    array->m_usGrowBy = uiGrowBy;
    array->m_usSize = 0;
    array->m_usESize = 0;
    if (uiMaxSize) {
        array->m_pBase = (void**)NiMalloc_uint64(sizeof(void*) * uiMaxSize);
    } else {
        array->m_pBase = nullptr;
    }
    array->vtable = NiTPrimitiveArray_int_vftable;
    return array;
}
}   // namespace ns_NiTPrimitiveArray_int_ctor

// @f4 0x1428cf7a0  gamebryo/corelibs/nimain/NiTArray.inl:471
namespace ns_NiTPrimitiveArray_ImageSpaceEffect_EffectInput_ctor {
// NiTPrimitiveArray<ImageSpaceEffect::EffectInput*>, a NiTArray<ImageSpaceEffect::EffectInput*, NiTMallocInterface<ImageSpaceEffect::EffectInput*>> (Gamebryo array of 8-byte elements: base, max size, size, used size,
// grow-by).  src: RTTI
struct NiTPrimitiveArray_ImageSpaceEffectEffectInput {
    const void* const* vtable;
    void** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// vtables of the NiTArray<ImageSpaceEffect::EffectInput*, NiTMallocInterface<ImageSpaceEffect::EffectInput*>> base and of NiTPrimitiveArray<ImageSpaceEffect::EffectInput*> (src: RTTI)
extern const void* const NiTArray_vftable_ImageSpaceEffect[];
extern const void* const NiTPrimitiveArray_ImageSpaceEffect_EffectInput_vftable[];
// NiTMallocInterface allocation
void* NiMalloc_uint64(size_t bytes);

// src: RTTI: constructor of NiTPrimitiveArray<ImageSpaceEffect::EffectInput*>(maxSize, growBy) (base constructor inlined)
NiTPrimitiveArray_ImageSpaceEffectEffectInput* ConstructNiTPrimitiveArray_ImageSpaceEffectEffectInput(NiTPrimitiveArray_ImageSpaceEffectEffectInput* array, uint16_t uiMaxSize, uint16_t uiGrowBy)
{
    array->vtable = NiTArray_vftable_ImageSpaceEffect;
    array->m_usMaxSize = uiMaxSize;
    array->m_usGrowBy = uiGrowBy;
    array->m_usSize = 0;
    array->m_usESize = 0;
    if (uiMaxSize) {
        array->m_pBase = (void**)NiMalloc_uint64(sizeof(void*) * uiMaxSize);
    } else {
        array->m_pBase = nullptr;
    }
    array->vtable = NiTPrimitiveArray_ImageSpaceEffect_EffectInput_vftable;
    return array;
}
}   // namespace ns_NiTPrimitiveArray_ImageSpaceEffect_EffectInput_ctor

// @f4 0x1428cf800  gamebryo/corelibs/nimain/NiTArray.inl:471
namespace ns_NiTPrimitiveArray_ImageSpaceEffectParam_ctor {
// NiTPrimitiveArray<ImageSpaceEffectParam*>, a NiTArray<ImageSpaceEffectParam*, NiTMallocInterface<ImageSpaceEffectParam*>> (Gamebryo array of 8-byte elements: base, max size, size, used size,
// grow-by).  src: RTTI
struct NiTPrimitiveArray_ImageSpaceEffectParam {
    const void* const* vtable;
    void** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// vtables of the NiTArray<ImageSpaceEffectParam*, NiTMallocInterface<ImageSpaceEffectParam*>> base and of NiTPrimitiveArray<ImageSpaceEffectParam*> (src: RTTI)
extern const void* const NiTArray_vftable_ImageSpaceEffectParam[];
extern const void* const NiTPrimitiveArray_ImageSpaceEffectParam_vftable[];
// NiTMallocInterface allocation
void* NiMalloc_uint64(size_t bytes);

// src: RTTI: constructor of NiTPrimitiveArray<ImageSpaceEffectParam*>(maxSize, growBy) (base constructor inlined)
NiTPrimitiveArray_ImageSpaceEffectParam* ConstructNiTPrimitiveArray_ImageSpaceEffectParam(NiTPrimitiveArray_ImageSpaceEffectParam* array, uint16_t uiMaxSize, uint16_t uiGrowBy)
{
    array->vtable = NiTArray_vftable_ImageSpaceEffectParam;
    array->m_usMaxSize = uiMaxSize;
    array->m_usGrowBy = uiGrowBy;
    array->m_usSize = 0;
    array->m_usESize = 0;
    if (uiMaxSize) {
        array->m_pBase = (void**)NiMalloc_uint64(sizeof(void*) * uiMaxSize);
    } else {
        array->m_pBase = nullptr;
    }
    array->vtable = NiTPrimitiveArray_ImageSpaceEffectParam_vftable;
    return array;
}
}   // namespace ns_NiTPrimitiveArray_ImageSpaceEffectParam_ctor

// @f4 0x1428cf860  gamebryo/corelibs/nimain/NiTArray.inl:471
namespace ns_NiTPrimitiveArray_ImageSpaceTexture_ctor {
// NiTPrimitiveArray<ImageSpaceTexture*>, a NiTArray<ImageSpaceTexture*, NiTMallocInterface<ImageSpaceTexture*>> (Gamebryo array of 8-byte elements: base, max size, size, used size,
// grow-by).  src: RTTI
struct NiTPrimitiveArray_ImageSpaceTexture {
    const void* const* vtable;
    void** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// vtables of the NiTArray<ImageSpaceTexture*, NiTMallocInterface<ImageSpaceTexture*>> base and of NiTPrimitiveArray<ImageSpaceTexture*> (src: RTTI)
extern const void* const NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_vftable[];
extern const void* const NiTPrimitiveArray_ImageSpaceTexture_vftable[];
// NiTMallocInterface allocation
void* NiMalloc_uint64(size_t bytes);

// src: RTTI: constructor of NiTPrimitiveArray<ImageSpaceTexture*>(maxSize, growBy) (base constructor inlined)
NiTPrimitiveArray_ImageSpaceTexture* ConstructNiTPrimitiveArray_ImageSpaceTexture(NiTPrimitiveArray_ImageSpaceTexture* array, uint16_t uiMaxSize, uint16_t uiGrowBy)
{
    array->vtable = NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_vftable;
    array->m_usMaxSize = uiMaxSize;
    array->m_usGrowBy = uiGrowBy;
    array->m_usSize = 0;
    array->m_usESize = 0;
    if (uiMaxSize) {
        array->m_pBase = (void**)NiMalloc_uint64(sizeof(void*) * uiMaxSize);
    } else {
        array->m_pBase = nullptr;
    }
    array->vtable = NiTPrimitiveArray_ImageSpaceTexture_vftable;
    return array;
}
}   // namespace ns_NiTPrimitiveArray_ImageSpaceTexture_ctor

// @f4 0x1428cf9c0
namespace ns_NiTArray_int_NiTMallocInterface_int_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t NiTArray_int_NiTMallocInterface_int_vftable[];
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

void* NiTArray_int_NiTMallocInterface_int_scalar_deleting_dtor(void** self, uint32_t flags) {
    self[0] = NiTArray_int_NiTMallocInterface_int_vftable;
    NiFree_NiMemoryDefines(self[1]);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_NiTArray_int_NiTMallocInterface_int_scalar_deleting_dtor

// @f4 0x1428cfa30
namespace ns_NiTArray_scalar_deleting_dtor_EffectInput {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t NiTArray_vftable_ImageSpaceEffect[];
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

void* NiTArray_scalar_deleting_dtor_EffectInput(void** self, uint32_t flags) {
    self[0] = NiTArray_vftable_ImageSpaceEffect;
    NiFree_NiMemoryDefines(self[1]);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_NiTArray_scalar_deleting_dtor_EffectInput

// @f4 0x1428cfaa0
namespace ns_NiTArray_scalar_deleting_dtor_ImageSpaceEffectParam {
// The engine heap: its manager object and the state word of its one-time setup.
extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
// The vtable of NiTArray<ImageSpaceEffectParam*, NiTMallocInterface<ImageSpaceEffectParam*>>.
extern void* NiTArray_vftable_ImageSpaceEffectParam[];

void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
void* MemoryManager_Deallocate(void* manager, void* memory, bool aligned);
void NiFree_NiMemoryDefines(void* memory);

// The parameter array: its vtable and the block it owns.
class NiTArray_ImageSpaceEffectParam {
public:
    void** vftable;
    void* base;
};

// src: RTTI (?$NiTArray@PEAVImageSpaceEffectParam@@V?$NiTMallocInterface@PEAVImageSpaceEffectParam@@@@,
// virtual function slot 0). The array's deleting destructor: rebind the vtable, release the block, then release
// the array itself when the caller asked for it.
void* NiTArray_ImageSpaceEffectParam_Delete(NiTArray_ImageSpaceEffectParam* array, uint32_t flags)
{
    array->vftable = NiTArray_vftable_ImageSpaceEffectParam;
    NiFree_NiMemoryDefines(array->base);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, array, false);
    }
    return array;
}
}   // namespace ns_NiTArray_scalar_deleting_dtor_ImageSpaceEffectParam

// @f4 0x1428cfb10
namespace ns_NiTArray_scalar_deleting_dtor_ImageSpaceTexture {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_vftable[];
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

void* NiTArray_scalar_deleting_dtor_ImageSpaceTexture(void** self, uint32_t flags) {
    self[0] = NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_vftable;
    NiFree_NiMemoryDefines(self[1]);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_NiTArray_scalar_deleting_dtor_ImageSpaceTexture

// @f4 0x1428cfb80
namespace ns_NiTPrimitiveArray_int_scalar_deleting_dtor {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern const void* const NiTArray_int_NiTMallocInterface_int_vftable[];

void NiFree_NiMemoryDefines(void* elements);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, uint32_t options);

struct NiTPrimitiveIntPointerArray
{
    const void* dispatch;
    int32_t** elements;

    NiTPrimitiveIntPointerArray* NiTPrimitiveArray_int_scalar_deleting_dtor(uint32_t deleteFlags);
};

NiTPrimitiveIntPointerArray* NiTPrimitiveIntPointerArray::NiTPrimitiveArray_int_scalar_deleting_dtor(uint32_t deleteFlags)
{
    dispatch = NiTArray_int_NiTMallocInterface_int_vftable;
    NiFree_NiMemoryDefines(elements);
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
}   // namespace ns_NiTPrimitiveArray_int_scalar_deleting_dtor

// @f4 0x1428cfbf0
namespace ns_NiTPrimitiveArray_ImageSpaceEffect_EffectInput_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t NiTArray_vftable_ImageSpaceEffect[];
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

void* NiTPrimitiveArray_ImageSpaceEffect_EffectInput_scalar_deleting_dtor(void** self, uint32_t flags) {
    self[0] = NiTArray_vftable_ImageSpaceEffect;
    NiFree_NiMemoryDefines(self[1]);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_NiTPrimitiveArray_ImageSpaceEffect_EffectInput_scalar_deleting_dtor

// @f4 0x1428cfc60
namespace ns_NiTPrimitiveArray_ImageSpaceEffectParam_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t NiTArray_vftable_ImageSpaceEffectParam[];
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

void* NiTPrimitiveArray_ImageSpaceEffectParam_scalar_deleting_dtor(void** self, uint32_t flags) {
    self[0] = NiTArray_vftable_ImageSpaceEffectParam;
    NiFree_NiMemoryDefines(self[1]);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_NiTPrimitiveArray_ImageSpaceEffectParam_scalar_deleting_dtor

// @f4 0x1428cfcd0
namespace ns_NiTPrimitiveArray_ImageSpaceTexture_scalar_deleting_dtor {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline MemoryManager* GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return &MemoryManager_Instance_cbuffer;
}

class ImageSpaceTexture;

void NiFree_NiMemoryDefines(void* memory);


// src: RTTI
template <class T, class Allocator>
class NiTArray {
public:
    virtual ~NiTArray() { NiFree_NiMemoryDefines(m_pBase); }

    T* m_pBase;
};

typedef NiTArray<ImageSpaceTexture*, NiTMallocInterface<ImageSpaceTexture*> > TextureArray;

// Deleting destructor of the image-space texture array: frees its storage, then itself when asked to.
TextureArray* NiTPrimitiveArray_ImageSpaceTexture_scalar_deleting_dtor(TextureArray* array, uint32_t flags)
{
    array->TextureArray::~NiTArray();
    if (flags & 1)
        MemoryManager_Deallocate(GetMemoryManager(), array, false);
    return array;
}
}   // namespace ns_NiTPrimitiveArray_ImageSpaceTexture_scalar_deleting_dtor

// @f4 0x1428cfd40
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void ImageSpaceEffect_dtor(void*, int);

void* ImageSpaceEffect_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    ImageSpaceEffect_dtor(apArg1, apArg2);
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

// @f4 0x1428cff60  gamebryo/corelibs/nimain/NiTArray.inl:77
namespace ns_NiTArray_int_NiTMallocInterface_int_SetSize {
// Resizes a pointer array. Entries above the new size are cleared before the
// block is reallocated, and the vacated slots of the new block are nulled.
// count tracks the number of non-null entries in the array.

struct PointerArray
{
    void* vtable;
    void** data;
    uint16_t capacity;
    uint16_t size;
    uint16_t count;
};

void* NiMalloc_uint64(size_t size);
void NiFree_NiMemoryDefines(void* memory);

void NiTArray_int_NiTMallocInterface_int_SetSize(PointerArray* array, uint16_t uiMaxSize)
{
    if (uiMaxSize == array->capacity)
        return;

    if (uiMaxSize < array->size)
    {
        for (uint16_t i = uiMaxSize; i < array->size; ++i)
        {
            if (array->data[i])
            {
                array->data[i] = 0;
                --array->count;
            }
        }
        array->size = uiMaxSize;
    }

    void** oldData = array->data;
    array->capacity = uiMaxSize;

    if (uiMaxSize != 0)
    {
        array->data = static_cast<void**>(NiMalloc_uint64(static_cast<size_t>(uiMaxSize) * 8));
        for (uint16_t i = 0; i < array->size; ++i)
            array->data[i] = oldData[i];
        for (uint16_t j = array->size; j < array->capacity; ++j)
            array->data[j] = 0;
    }
    else
    {
        array->data = 0;
    }

    NiFree_NiMemoryDefines(oldData);
}
}   // namespace ns_NiTArray_int_NiTMallocInterface_int_SetSize

// @f4 0x1428d0050  gamebryo/corelibs/nimain/NiTArray.inl:77
namespace ns_NiTArray_SetSize_ImageSpaceEffect {
// Resizes a pointer array. Entries above the new size are cleared before the
// block is reallocated, and the vacated slots of the new block are nulled.
// count tracks the number of non-null entries in the array.

struct PointerArray
{
    void* vtable;
    void** data;
    uint16_t capacity;
    uint16_t size;
    uint16_t count;
};

void* NiMalloc_uint64(size_t size);
void NiFree_NiMemoryDefines(void* memory);

void NiTArray_SetSize_ImageSpaceEffect(PointerArray* array, uint16_t uiMaxSize)
{
    if (uiMaxSize == array->capacity)
        return;

    if (uiMaxSize < array->size)
    {
        for (uint16_t i = uiMaxSize; i < array->size; ++i)
        {
            if (array->data[i])
            {
                array->data[i] = 0;
                --array->count;
            }
        }
        array->size = uiMaxSize;
    }

    void** oldData = array->data;
    array->capacity = uiMaxSize;

    if (uiMaxSize != 0)
    {
        array->data = static_cast<void**>(NiMalloc_uint64(static_cast<size_t>(uiMaxSize) * 8));
        for (uint16_t i = 0; i < array->size; ++i)
            array->data[i] = oldData[i];
        for (uint16_t j = array->size; j < array->capacity; ++j)
            array->data[j] = 0;
    }
    else
    {
        array->data = 0;
    }

    NiFree_NiMemoryDefines(oldData);
}
}   // namespace ns_NiTArray_SetSize_ImageSpaceEffect

// @f4 0x1428d0140  gamebryo/corelibs/nimain/NiTArray.inl:77
namespace ns_NiTArray_ImageSpaceEffect_NiTMallocInterface_ImageSpaceEffect_SetSize {
// Resizes a pointer array. Entries above the new size are cleared before the
// block is reallocated, and the vacated slots of the new block are nulled.
// count tracks the number of non-null entries in the array.

struct PointerArray
{
    void* vtable;
    void** data;
    uint16_t capacity;
    uint16_t size;
    uint16_t count;
};

void* NiMalloc_uint64(size_t size);
void NiFree_NiMemoryDefines(void* memory);

void NiTArray_ImageSpaceEffect_NiTMallocInterface_ImageSpaceEffect_SetSize(PointerArray* array, uint16_t uiMaxSize)
{
    if (uiMaxSize == array->capacity)
        return;

    if (uiMaxSize < array->size)
    {
        for (uint16_t i = uiMaxSize; i < array->size; ++i)
        {
            if (array->data[i])
            {
                array->data[i] = 0;
                --array->count;
            }
        }
        array->size = uiMaxSize;
    }

    void** oldData = array->data;
    array->capacity = uiMaxSize;

    if (uiMaxSize != 0)
    {
        array->data = static_cast<void**>(NiMalloc_uint64(static_cast<size_t>(uiMaxSize) * 8));
        for (uint16_t i = 0; i < array->size; ++i)
            array->data[i] = oldData[i];
        for (uint16_t j = array->size; j < array->capacity; ++j)
            array->data[j] = 0;
    }
    else
    {
        array->data = 0;
    }

    NiFree_NiMemoryDefines(oldData);
}
}   // namespace ns_NiTArray_ImageSpaceEffect_NiTMallocInterface_ImageSpaceEffect_SetSize

// @f4 0x1428d0230  gamebryo/corelibs/nimain/NiTArray.inl:77
namespace ns_NiTArray_SetSize_ImageSpaceEffectParam {
// Resizes a pointer array. Entries above the new size are cleared before the
// block is reallocated, and the vacated slots of the new block are nulled.
// count tracks the number of non-null entries in the array.

struct PointerArray
{
    void* vtable;
    void** data;
    uint16_t capacity;
    uint16_t size;
    uint16_t count;
};

void* NiMalloc_uint64(size_t size);
void NiFree_NiMemoryDefines(void* memory);

void NiTArray_SetSize_ImageSpaceEffectParam(PointerArray* array, uint16_t uiMaxSize)
{
    if (uiMaxSize == array->capacity)
        return;

    if (uiMaxSize < array->size)
    {
        for (uint16_t i = uiMaxSize; i < array->size; ++i)
        {
            if (array->data[i])
            {
                array->data[i] = 0;
                --array->count;
            }
        }
        array->size = uiMaxSize;
    }

    void** oldData = array->data;
    array->capacity = uiMaxSize;

    if (uiMaxSize != 0)
    {
        array->data = static_cast<void**>(NiMalloc_uint64(static_cast<size_t>(uiMaxSize) * 8));
        for (uint16_t i = 0; i < array->size; ++i)
            array->data[i] = oldData[i];
        for (uint16_t j = array->size; j < array->capacity; ++j)
            array->data[j] = 0;
    }
    else
    {
        array->data = 0;
    }

    NiFree_NiMemoryDefines(oldData);
}
}   // namespace ns_NiTArray_SetSize_ImageSpaceEffectParam
