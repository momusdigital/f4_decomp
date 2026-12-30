// Functions of bsshader/DebrisInstanceGroup in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "NiRefObject.h"
#include <functional>
#include <new>
#include <xutility>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include "MemoryManager.h"
#include <vector>
#include <memory>
#include <xmmintrin.h>
#include "shared/CallbackCapture.h"
#include "shared/CallbackImpl.h"
#include "shared/CallbackOwner.h"
#include "shared/CopyableBlock.h"
#include "shared/OwnedRef.h"
#include "shared/RefBase.h"
#include "shared/RefStub.h"
#include "NiPointer.h"
#include "types/BSGeometry.h"
#include "types/BSRenderPass.h"

// @f4 0x1428352a0  bsshader/DebrisInstanceGroup.cpp:86
namespace ns_NVFlex_DebrisInstanceGroup_dtor {
struct DebrisInstanceGroup;
struct BSGeometry;
struct NiRefObject;

struct DebrisInstanceGroup
{
    void* m0; // +0x0
    uint8_t pad8[0x178];
    NiRefObject* m180; // +0x180
    BSGeometry* m188; // +0x188
    unsigned char m190; // +0x190
};

struct BSGeometry
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
};

struct NiRefObject
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
};


extern unsigned char NVFlex_DebrisInstanceGroup_vftable[];
void NVFlex_DebrisInstanceGroup_RemoveAll(DebrisInstanceGroup*);
void BSTArray_NiPointer_NVFlex_DebrisInstanceNode_BSTArrayHeapAllocator_dtor(void*);
void NVFlex_DebrisInstanceDataOwner_dtor(void*);

void NVFlex_DebrisInstanceGroup_dtor(DebrisInstanceGroup* apArg1)
{
    apArg1->m0 = NVFlex_DebrisInstanceGroup_vftable;
    NVFlex_DebrisInstanceGroup_RemoveAll(apArg1);
    BSTArray_NiPointer_NVFlex_DebrisInstanceNode_BSTArrayHeapAllocator_dtor(&apArg1->m190);
    BSGeometry* hoist0 = apArg1->m188;
    if (hoist0 != 0)
    {
        BSGeometry* value3 = hoist0;
        long count0 = _InterlockedDecrement((long*)&apArg1->m188->m_uiRefCount);
        if (count0 == 0)
        {
            value3->DeleteThis();
        }
    }
    if (apArg1->m180 != 0)
    {
        NiRefObject* value5 = apArg1->m180;
        if (_InterlockedDecrement((long*)&apArg1->m180->m_uiRefCount) == 0)
        {
            value5->DeleteThis();
        }
    }
    NVFlex_DebrisInstanceDataOwner_dtor(apArg1);
}
}   // namespace ns_NVFlex_DebrisInstanceGroup_dtor

// @f4 0x142835310  bsshader/DebrisInstanceGroup.cpp:94
namespace ns_NVFlex_DebrisInstanceGroup_CullInstances_BSCullingProcess {
extern const void* std_Func_impl_vftable_lambda_0130c5f5[];

struct DebrisPredicateStorage
{
    const void* vtable;
    void* capture;
    void* reserved;
    DebrisPredicateStorage* implementation;
};

extern void NVFlex_DebrisInstanceGroup_CullInstances_function(void* collection, DebrisPredicateStorage* predicate);

// src: reasoned name; constructs a captured debris predicate and visits the collection.
void VisitDebrisWithCapturedPredicate(void* collection, void* culler)
{
    DebrisPredicateStorage predicate;
    predicate.vtable = std_Func_impl_vftable_lambda_0130c5f5;
    predicate.capture = culler;
    predicate.implementation = &predicate;
    NVFlex_DebrisInstanceGroup_CullInstances_function(collection, &predicate);
}
}   // namespace ns_NVFlex_DebrisInstanceGroup_CullInstances_BSCullingProcess

// @f4 0x142835350  bsshader/DebrisInstanceGroup.cpp:105
namespace ns_NVFlex_DebrisInstanceGroup_CullInstances_BSCuller {
extern const void* std_Func_impl_vftable_lambda_caa16e10[];

struct DebrisPredicateStorage
{
    const void* vtable;
    void* capture;
    void* reserved;
    DebrisPredicateStorage* implementation;
};

extern void NVFlex_DebrisInstanceGroup_CullInstances_function(void* collection, DebrisPredicateStorage* predicate);

// src: reasoned name; constructs a captured debris predicate and visits the collection.
void VisitDebrisWithCapturedFilter(void* collection, void* culler)
{
    DebrisPredicateStorage predicate;
    predicate.vtable = std_Func_impl_vftable_lambda_caa16e10;
    predicate.capture = culler;
    predicate.implementation = &predicate;
    NVFlex_DebrisInstanceGroup_CullInstances_function(collection, &predicate);
}
}   // namespace ns_NVFlex_DebrisInstanceGroup_CullInstances_BSCuller

// @f4 0x142835390  bsshader/DebrisInstanceGroup.cpp:116
namespace ns_NVFlex_DebrisInstanceGroup_Add {
extern void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
extern uint32_t BSTArrayBase_AddUninitialized(void* base, void* functor, uint32_t capacity, uint32_t elemSize);

struct Functor {
    void* m_o0;
    void* m_o8;
};


struct DebrisInstanceNode {
    uint8_t m_o0[8];
    long m_o8;
    uint8_t m_oC[0x148 - 0xC];
    BSGeometry* m_o148;
};

struct Array {
    DebrisInstanceNode** m_o0;
    uint32_t m_o8;
    uint32_t m_oC;
    uint8_t m_o10[1];
};

struct DebrisInstanceGroup {
    uint8_t m_o0[0x190];
    Array m_o190;
    void Add(DebrisInstanceNode* instance);
};

void DebrisInstanceGroup::Add(DebrisInstanceNode* instance) {
    Array* arr = &m_o190;
    Functor functor;
    functor.m_o0 = &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.m_o8 = arr;
    uint32_t idx = BSTArrayBase_AddUninitialized(&arr->m_o10, &functor, arr->m_o8, 8);
    if (idx != 0xFFFFFFFFu) {
        DebrisInstanceNode** elem = &arr->m_o0[idx];
        if (elem) {
            *elem = instance;
            if (instance) {
                _InterlockedIncrement(&instance->m_o8);
            }
        }
    }
    instance->m_o148->m_uFlags |= 0x800000000ULL;
}
}   // namespace ns_NVFlex_DebrisInstanceGroup_Add

// @f4 0x142835420  bsshader/DebrisInstanceGroup.cpp:125
namespace ns_NVFlex_DebrisInstanceGroup_Remove {
// src: PC_PDB_2019 0x142835420
template <class T> class NiPointer
{
public:
    T* get() const { return m_pObject; }
    T* m_pObject;
};

template <class T, class A> class BSTArray : public A, public BSTArrayBase
{
public:
    template <class U> unsigned int Find(U* const& arItem) const
    {
        unsigned int uiIndex = (unsigned int)-1;
        for (unsigned int i = 0; i < size && uiIndex == (unsigned int)-1; ++i)
        {
            if (((T*)this->data)[i].get() == arItem)
                uiIndex = i;
        }
        return uiIndex;
    }
    void RemoveFast(unsigned int auiIndex, unsigned int auiCount);
};

namespace NVFlex {

class DebrisInstanceNode;

struct DebrisRenderData_x
{
    char pad[0x108];
    unsigned __int64 uiFlags; // 0x108
};

class DebrisInstanceNode
{
public:
    char pad[0x148];
    DebrisRenderData_x* pRenderData; // 0x148
};

class DebrisInstanceGroup
{
public:
    void Remove(DebrisInstanceNode* instance);
    char pad[0x190];
    BSTArray<NiPointer<DebrisInstanceNode>, BSTArrayHeapAllocator> kInstances; // 0x190
};

void DebrisInstanceGroup::Remove(DebrisInstanceNode* instance)
{
    unsigned int uiIndex = kInstances.Find(instance);
    if (uiIndex != (unsigned int)-1)
    {
        kInstances.RemoveFast(uiIndex, 1);
        instance->pRenderData->uiFlags &= ~((unsigned __int64)1 << 35);
    }
}

}
}   // namespace ns_NVFlex_DebrisInstanceGroup_Remove

// @f4 0x1428354a0  bsshader/DebrisInstanceGroup.cpp:138
namespace ns_NVFlex_DebrisInstanceGroup_RemoveAll {

class BSGeometry;

namespace NVFlex
{
template <class T, class Allocator = BSTArrayHeapAllocator>
class Array : public Allocator, public BSTArrayBase
{
public:
    class Iter
    {
    public:
        Iter(T* ap) : p(ap) {}
        Iter(const Iter& ar) : p(ar.p) {}
        bool operator!=(const Iter& ar) const { return p != ar.p; }
        bool operator==(const Iter& ar) const { return p == ar.p; }
        Iter& operator++() { ++p; return *this; }
        T& operator*() const { return *p; }
        T* p;
    };
    Iter begin() { return Iter(size == 0 ? 0 : static_cast<T*>(data)); }
    Iter end() { return Iter(size == 0 ? 0 : static_cast<T*>(data) + size); }
    // Q14: the first iterator is taken by value (it has a copy constructor), which keeps it in memory across
    // the loop as the game's code does; a plain loop over begin()/end() keeps it in a register.
    template <class F> void ForEachFrom(Iter aFirst, F aFunctor)
    {
        for (Iter itEnd = end(); aFirst != itEnd; ++aFirst)
            aFunctor(*aFirst);
    }
    template <class F> void ForEach(F aFunctor) { ForEachFrom(begin(), aFunctor); }
    void Clear()
    {
        if (data)
        {
            T* pItems = static_cast<T*>(data);
            const uint32_t uiCount = size;
            for (uint32_t i = 0; i < uiCount; ++i)
                pItems[i].~T();
            Deallocate();
            size = 0;
        }
    }
};

// Per-instance simulation data; only the flag word is needed here.
struct DebrisInstanceNodeData
{
    unsigned char pad_0000[0x108];
    unsigned __int64 uiFlags;   // 0x108
};

class DebrisInstanceNode : public NiRefObject
{
public:
    unsigned char pad_0010[0x138];
    DebrisInstanceNodeData* pData;   // 0x148
};

class DebrisInstanceData;

class DebrisInstanceDataOwner
{
public:
    unsigned char pad_0000[0x180];
};

class DebrisInstanceGroup : public DebrisInstanceDataOwner
{
public:
    void RemoveAll();

    DebrisInstanceData* m_visibleInstances;                 // 0x180 (a NiPointer in the game)
    BSGeometry* m_geometry;                                 // 0x188 (a NiPointer in the game)
    Array<NiPointer<DebrisInstanceNode> > m_instanceNodes;   // 0x190
};

// src: PC_PDB_2019 0x1428354a0
void DebrisInstanceGroup::RemoveAll()
{
    // Clear bit 35 of every node's flag word before the nodes are released.
    m_instanceNodes.ForEach([](NiPointer<DebrisInstanceNode>& arNode)
    {
        if (arNode)
            arNode->pData->uiFlags &= ~0x800000000ui64;
    });
    m_instanceNodes.Clear();
}
}
}   // namespace ns_NVFlex_DebrisInstanceGroup_RemoveAll

// @f4 0x142835570  bsshader/DebrisInstanceGroup.cpp:153
namespace ns_NVFlex_DebrisInstanceGroup_GetRenderPasses_uint {
class BSShaderAccumulator;
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern char std_Func_impl_vftable_lambda_8e243b3f[];

void MemoryManager_UpdateInitState(void*, void*);
void* MemoryManager_Allocate(void*, int, int, int);
__declspec(noalias) void* NVFlex_DebrisInstanceGroup_GetRenderPasses_function(void*, void*);

namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc(void);
}

struct Callable
{
    void* self;
    unsigned int* mode;
    void** acc;

    Callable(void* s, unsigned int& m, void** a) : self(s), mode(&m), acc(a) {}
    Callable(const Callable& o) : self(o.self), mode(o.mode), acc(o.acc) {}
};

struct Impl
{
    void* vftable;
    Callable callable;
};

struct FnObj
{
    uint8_t pad0[0x18];
    Impl* impl;
};

static inline Impl* AllocateImpl()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Impl* p = (Impl*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x28, 0, 0);
    if (p == nullptr)
        std::_Xbad_alloc();
    return p;
}

void NVFlex_DebrisInstanceGroup_GetRenderPasses_uint(void* self, unsigned int auiRenderMode, void* apAccumulator)
{
    Callable c(self, auiRenderMode, &apAccumulator);
    FnObj fn;
    Impl* p = AllocateImpl();
    fn.impl = p;
    p->vftable = std_Func_impl_vftable_lambda_8e243b3f;
    (&p->callable)[0] = c;
    NVFlex_DebrisInstanceGroup_GetRenderPasses_function(self, &fn);
}
}   // namespace ns_NVFlex_DebrisInstanceGroup_GetRenderPasses_uint

// @f4 0x142835620  bsshader/DebrisInstanceGroup.cpp:164
namespace ns_NVFlex_DebrisInstanceGroup_GetRenderPasses_ShadowMapOrMask {
class BSShaderAccumulator;
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern char std_Func_impl_vftable_lambda_cc5f5a55[];

void MemoryManager_UpdateInitState(void*, void*);
void* MemoryManager_Allocate(void*, int, int, int);
__declspec(noalias) void* NVFlex_DebrisInstanceGroup_GetRenderPasses_function(void*, void*);

namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc(void);
}

struct Callable
{
    void* self;
    unsigned int* mode;
    void** acc;

    Callable(void* s, unsigned int& m, void** a) : self(s), mode(&m), acc(a) {}
    Callable(const Callable& o) : self(o.self), mode(o.mode), acc(o.acc) {}
};

struct Impl
{
    void* vftable;
    Callable callable;
};

struct FnObj
{
    uint8_t pad0[0x18];
    Impl* impl;
};

static inline Impl* AllocateImpl()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Impl* p = (Impl*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x28, 0, 0);
    if (p == nullptr)
        std::_Xbad_alloc();
    return p;
}

void NVFlex_DebrisInstanceGroup_GetRenderPasses_ShadowMapOrMask(void* self, unsigned int auiRenderMode, void* apAccumulator)
{
    Callable c(self, auiRenderMode, &apAccumulator);
    FnObj fn;
    Impl* p = AllocateImpl();
    fn.impl = p;
    p->vftable = std_Func_impl_vftable_lambda_cc5f5a55;
    (&p->callable)[0] = c;
    NVFlex_DebrisInstanceGroup_GetRenderPasses_function(self, &fn);
}
}   // namespace ns_NVFlex_DebrisInstanceGroup_GetRenderPasses_ShadowMapOrMask

// @f4 0x142835b00  bsshader/DebrisInstanceGroup.cpp:279
namespace ns_NVFlex_DebrisInstanceGroupPass_dtor {
extern "C" void* NVFlex_DebrisInstanceGroupPass_vftable;
extern "C" void* NiRefObject_vftable;
extern "C" volatile long NiRefObject_ms_uiObjects;

struct DebrisInstanceData {
    void* vtable;
    volatile long refCount;
    uint32_t unk0c;
};

struct DebrisInstanceGroupPass {
    void* vtable;
    uint64_t unk08;
    uint64_t m_renderPass;
    DebrisInstanceData* m_visibleInstances;
};

extern "C" void NVFlex_DebrisInstanceGroupPass_dtor(DebrisInstanceGroupPass* self)
{
    self->vtable = &NVFlex_DebrisInstanceGroupPass_vftable;
    DebrisInstanceData* ref = self->m_visibleInstances;
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            void** vt = *reinterpret_cast<void***>(ref);
            reinterpret_cast<void(*)(void*)>(vt[1])(ref);
        }
    }
    self->vtable = &NiRefObject_vftable;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
}
}   // namespace ns_NVFlex_DebrisInstanceGroupPass_dtor

// @f4 0x142835b50  bsshader/DebrisInstanceGroup.cpp:286
namespace ns_NVFlex_DebrisInstanceGroupPass_Render_BSShaderAccumulator {
struct DebrisInstanceGroupPass;
struct Localm28;

struct DebrisInstanceGroupPass
{
	char pad00[0x10];
	BSRenderPass* m_renderPass;
    void Render(unsigned __int64 auiArg1, unsigned int auiArg2);
};


struct Localm28
{
	void** pVtable;
	void* p8;
	char pad10[0x8];
	void* p18;
};

extern void* std_Func_impl_vftable_lambda_2e935399[];
void NVFlex_DebrisInstanceGroupPass_Render_function(DebrisInstanceGroupPass*, void*);

void DebrisInstanceGroupPass::Render(unsigned __int64 apAccumulator, unsigned int aeAccumHint)
{
	Localm28 kLocalm28;
	if (m_renderPass->eAccumulationHint == (unsigned int)aeAccumHint)
	{
	kLocalm28.pVtable = std_Func_impl_vftable_lambda_2e935399;
	kLocalm28.p8 = &apAccumulator;
	kLocalm28.p18 = &kLocalm28;
	NVFlex_DebrisInstanceGroupPass_Render_function(this, &kLocalm28);
	}
}
}   // namespace ns_NVFlex_DebrisInstanceGroupPass_Render_BSShaderAccumulator

// @f4 0x142835ba0  bsshader/DebrisInstanceGroup.cpp:310
namespace ns_NVFlex_DebrisInstanceGroupPass_Render {
uint64_t NVFlex_DebrisInstanceGroupPass_Render_function(uint64_t, uint64_t);

extern unsigned char std_Func_impl_vftable_lambda_fc0b1edd[];

uint64_t NVFlex_DebrisInstanceGroupPass_Render(uint64_t self)
{
    struct LocalRecord1 {
        uint64_t value0;
        uint8_t unusedData8[16];
        uint64_t value18;
    };
    LocalRecord1 localRecord1;
    localRecord1.value0 = reinterpret_cast<uintptr_t>(std_Func_impl_vftable_lambda_fc0b1edd);
    localRecord1.value18 = reinterpret_cast<uintptr_t>(&localRecord1);
    const uint64_t callResult311 = NVFlex_DebrisInstanceGroupPass_Render_function(self, reinterpret_cast<uintptr_t>(&localRecord1));
    return callResult311;
}
}   // namespace ns_NVFlex_DebrisInstanceGroupPass_Render

// @f4 0x142835fa0  bsshader/DebrisInstanceGroup.cpp:325
namespace ns_DebrisInstanceGroup_lambda_0f372fe2_operator_call {
struct Element {
    uint8_t data[0x90];
};

struct ElementArray {
    Element* entries;
    uint32_t capacity;
    uint32_t unk0C;
    uint32_t size;
};

struct Target {
    uint8_t unk00[0x10];
    void* sink;
};

struct Uploader {
    std::function<void(uint32_t)>* callback;
    Target* target;
};

extern uint8_t BSGraphics_gRenderer[];

void BSGraphics_Renderer_SetInstanceTransformConstants(void* buffer, const void* source, uint32_t size);
void BSBatchRenderer_RenderPassInstanceGroup(void* sink, uint32_t count);

// Sends the elements in batches of up to 455 through the shared buffer, reporting each batch.
void DebrisInstanceGroup_lambda_0f372fe2_operator_call(Uploader* uploader, ElementArray* instances)
{
    uint32_t done = 0;
    uint32_t left = instances->size;
    while (left) {
        uint32_t count = 0x1c7;
        if (left < count)
            count = left;
        BSGraphics_Renderer_SetInstanceTransformConstants(BSGraphics_gRenderer, &instances->entries[done], count * sizeof(Element));
        (*uploader->callback)(count);
        BSBatchRenderer_RenderPassInstanceGroup(uploader->target->sink, count);
        done += count;
        left = instances->size - done;
    }
}
}   // namespace ns_DebrisInstanceGroup_lambda_0f372fe2_operator_call

// @f4 0x142836060  bsmain/BSQueuedResourceCollection.h:216
namespace ns_DebrisInstanceGroup_lambda_1f72d51f_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_Streamer_RescheduleEntry_NiTexture(void* apList, void* apObject, unsigned int auiValue);

bool DebrisInstanceGroup_lambda_1f72d51f_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiTexture(BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_DebrisInstanceGroup_lambda_1f72d51f_operator_call

// @f4 0x1428360f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_DebrisInstanceGroup_lambda_12257d4a_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool DebrisInstanceGroup_lambda_12257d4a_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_DebrisInstanceGroup_lambda_12257d4a_operator_call

// @f4 0x142836110  bsmain/BSQueuedResourceCollection.h:251
namespace ns_DebrisInstanceGroup_lambda_12257d4a_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool DebrisInstanceGroup_lambda_12257d4a_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
	return true;
}
}   // namespace ns_DebrisInstanceGroup_lambda_12257d4a_helper_func_cdecl

// @f4 0x1428364b0  VC/functional:673
namespace ns_std_function_ctor_lambda_0f372fe2 {
// src: PC_PDB_2019 0x1428364b0
// std::function<void (const BSTArray<NVFlex::DebrisData, BSTAlignedHeapArrayAllocator<16>::Allocator>&)> built
// from a lambda of BSShader/DebrisInstanceGroup.cpp: the VS2012 <functional> constructor allocates the
// _Func_impl<_Callable_obj<lambda>, std::allocator<...>> with the game's operator new, constructs it from the
// lambda and stores it as the function's implementation.

// src: PC_PDB_2019 (MemoryManager, reduced)
class MemoryManager
{
public:
    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned);

    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(&MemoryManager_Instance_cbuffer);
    }

    static char MemoryManager_Instance_cbuffer;            // the singleton's storage (cbuffer)
    static unsigned int MemoryManager_Instance_uiinitFence;    // its init fence

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
};

// std::allocator::allocate with the game's operator new inlined
template <class T>
struct GameAllocator
{
    T* allocate(size_t count)
    {
        void* ptr = 0;
        if (count != 0
            && (((size_t)(-1) / sizeof(T) < count)
                || (ptr = MemoryManager::GetSingleton().Allocate(count * sizeof(T), 0, false)) == 0))
            std::_Xbad_alloc();
        return (T*)ptr;
    }
};

// the _Func_impl vtable
extern const void* const std_Func_impl_vftable_lambda_0f372fe2[];

// the lambda's captures
struct DebrisDataLambda0f372fe2
{
    void* capture00;
    void* capture08;
};

struct DebrisDataLambda0f372fe2FuncImpl
{
    DebrisDataLambda0f372fe2FuncImpl(const DebrisDataLambda0f372fe2& func) : vftable(std_Func_impl_vftable_lambda_0f372fe2), callee(func) {}

    const void* const* vftable;
    DebrisDataLambda0f372fe2 callee;
    char allocator;   // the empty std::allocator
};

// std::function<void (const BSTArray<NVFlex::DebrisData, ...>&)>
struct DebrisDataArrayFunction
{
    DebrisDataArrayFunction(DebrisDataLambda0f372fe2&& func);

    void* space[3];                            // small-object storage
    DebrisDataLambda0f372fe2FuncImpl* impl;    // 18
};

DebrisDataArrayFunction::DebrisDataArrayFunction(DebrisDataLambda0f372fe2&& _Func)
{
    GameAllocator<DebrisDataLambda0f372fe2FuncImpl> al;
    DebrisDataLambda0f372fe2FuncImpl* ptr = al.allocate(1);
    impl = ::new (ptr) DebrisDataLambda0f372fe2FuncImpl(_Func);
}
}   // namespace ns_std_function_ctor_lambda_0f372fe2

// @f4 0x1428365c0  VC/functional:673
namespace ns_std_function_ctor_lambda_2f6d6b02 {
class MemoryManager;
int64_t std_function_ctor_NVFlex(int64_t a1,uint64_t *a2);
class MemoryManager {
    friend int64_t std_function_ctor_NVFlex(int64_t a1,uint64_t *a2);
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t std_Func_impl_vftable_lambda_2f6d6b02;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

int64_t std_function_ctor_NVFlex(int64_t self,uint64_t *_Func)
{
    uint64_t *v1;

    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
    }
    v1 = (uint64_t *)(((uint8_t *)(((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Allocate(0x20, 0, false))));
    if (v1 == (uint64_t *)0x0) {

        std::_Xbad_alloc();
    }
    *v1 = (uint64_t)(&std_Func_impl_vftable_lambda_2f6d6b02);
    v1[1] = *_Func;
    v1[2] = _Func[1];
    *(uint64_t **)(self + 0x18) = v1;
    return self;
}
}   // namespace ns_std_function_ctor_lambda_2f6d6b02

// @f4 0x142836680  VC/functional:673
namespace ns_std_function_BSShaderProperty_RenderPassArray_cdecl_void_ctor_lambda_8e243b3f {
// Globals and helpers referenced by this function, named by their addresses.
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char std_Func_impl_vftable_lambda_8e243b3f;   // vftable of the stored std::function implementation

extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* a, unsigned long long b, unsigned long long c, unsigned long long d);

namespace std {
    __declspec(dllimport) __declspec(noreturn) void _Xbad_alloc(void);
}

void* std_function_BSShaderProperty_RenderPassArray_cdecl_void_ctor_lambda_8e243b3f(void* thisPtr, void* _Func) {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* raw = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x28, 0, 0);
    if (!raw)
        std::_Xbad_alloc();

    void** obj = (void**)raw;
    obj[0] = (void*)&std_Func_impl_vftable_lambda_8e243b3f;
    obj[1] = ((void**)_Func)[0];
    obj[2] = ((void**)_Func)[1];
    obj[3] = ((void**)_Func)[2];
    ((void**)thisPtr)[3] = raw;
    return thisPtr;
}
}   // namespace ns_std_function_BSShaderProperty_RenderPassArray_cdecl_void_ctor_lambda_8e243b3f

// @f4 0x1428367a0  VC/functional:673
namespace ns_std_function_BSShaderProperty_RenderPassArray_cdecl_void_ctor_lambda_cc5f5a55 {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern const void* const std_Func_impl_vftable_lambda_cc5f5a55[];

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

struct RenderPassCapture
{
    void* shaderProperty;
    void* renderContext;
    void* renderPasses;
};

struct RenderPassCallable
{
    const void* const* vtable;
    RenderPassCapture capture;
    void* allocatorState;
};

struct RenderPassFunction
{
    uint64_t inlineStorage[3];
    RenderPassCallable* callable;

    RenderPassFunction* std_function_BSShaderProperty_RenderPassArray_cdecl_void_ctor_lambda_cc5f5a55(const RenderPassCapture& capture);
};

RenderPassFunction* RenderPassFunction::std_function_BSShaderProperty_RenderPassArray_cdecl_void_ctor_lambda_cc5f5a55(const RenderPassCapture& _Func)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    RenderPassCallable* implementation = static_cast<RenderPassCallable*>(
        MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(RenderPassCallable), 0, false));
    if (!implementation)
        std::_Xbad_alloc();

    implementation->vtable = std_Func_impl_vftable_lambda_cc5f5a55;
    implementation->capture = _Func;
    callable = implementation;
    return this;
}
}   // namespace ns_std_function_BSShaderProperty_RenderPassArray_cdecl_void_ctor_lambda_cc5f5a55

// @f4 0x142836900  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_DebrisInstanceNode {
struct DebrisInstanceNode {
    void* field_00;
    unsigned int refCount;
};

struct RefPointer {
    RefPointer(DebrisInstanceNode* source) : object(source)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
    }
    DebrisInstanceNode* object;
};

struct RefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference-counted pointer to an array, taking a reference, and returns its index.
unsigned int BSTArray_Add_DebrisInstanceNode(RefArray* array, DebrisInstanceNode* aP0)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(aP0);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_DebrisInstanceNode

// @f4 0x142836970  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_DebrisData {
namespace NVFlex {
struct DebrisData {
    unsigned char storage[144];
};
}

template<unsigned Alignment>
class BSTAlignedHeapArrayAllocator {
public:
    class Allocator {
    public:
        void* data;
        unsigned capacity;
    };
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<> template<>
// src: PC_PDB_2019 0x142836970
void BSTArray<NVFlex::DebrisData, BSTAlignedHeapArrayAllocator<16>::Allocator>::ConstructItems<const NVFlex::DebrisData&>(
    unsigned aiStartIndex, unsigned aiCount, const NVFlex::DebrisData& aP0)
{
    NVFlex::DebrisData* next = static_cast<NVFlex::DebrisData*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) NVFlex::DebrisData(aP0);
}
}   // namespace ns_BSTArray_ConstructItems_DebrisData

// @f4 0x142836a80  bscore/bstarrayalg.h:197
namespace ns_Find_NiPointer_NVFlex_DebrisInstanceNode_ArrayEqualFunctor {
struct Item;

// BSTArray<Item*> on the game heap.
struct ItemArray : BSTArrayHeapAllocator, BSTArrayBase
{
    Item** items() const { return static_cast<Item**>(data); }

    int32_t Find_NiPointer_NVFlex_DebrisInstanceNode_ArrayEqualFunctor(Item* const& item, uint32_t start) const;
};

// Returns the index of the first occurrence of item at or after start, or -1.
int32_t ItemArray::Find_NiPointer_NVFlex_DebrisInstanceNode_ArrayEqualFunctor(Item* const& arValue, uint32_t aiStartIndex) const
{
    int32_t found = -1;
    for (uint32_t i = aiStartIndex; i < size && found == -1; ++i)
    {
        if (items()[i] == arValue)
            found = i;
    }
    return found;
}
}   // namespace ns_Find_NiPointer_NVFlex_DebrisInstanceNode_ArrayEqualFunctor

// @f4 0x142836ad0  bscore/bstarrayalg.h:220
struct Entry;
struct EntryArray
{
    Entry** entries;
    size_t capacity;
    uint32_t size;
};

int32_t Find_NiPointer_NVFlex_DebrisInstanceNode_BSTArray(const EntryArray* array, Entry* const& entry)
{
    int32_t result = -1;
    uint32_t index = 0;
    if (array->size)
    {
        size_t byteOffset = 0;
        do
        {
            if (result != -1)
                break;
            Entry* const* current = reinterpret_cast<Entry* const*>(
                reinterpret_cast<const uint8_t*>(array->entries) + byteOffset);
            if (*current == entry)
                result = index;
            ++index;
            byteOffset += sizeof(*current);
        } while (index < array->size);
    }
    return result;
}

// @f4 0x142836b20  VC/xmemory0:22
namespace ns_std_Allocate_lambda_0130c5f5 {
// std_Allocate_lambda_0130c5f5: allocates room for a_count 24-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

Item* std_Allocate_lambda_0130c5f5(size_t _Count)
{
    void* block = 0;
    if (_Count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < _Count ||
               (block = HeapAllocate(_Count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_Allocate_lambda_0130c5f5

// @f4 0x142836b90  VC/xmemory0:22
namespace ns_std_Allocate_lambda_0f372fe2 {
// std_Allocate_lambda_0f372fe2: allocates room for a_count 32-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

Item* std_Allocate_lambda_0f372fe2(size_t _Count)
{
    void* block = 0;
    if (_Count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < _Count ||
               (block = HeapAllocate(_Count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_Allocate_lambda_0f372fe2

// @f4 0x142836c00  VC/xmemory0:22
namespace ns_std_Allocate_lambda_2e935399 {
// std_Allocate_lambda_2e935399: allocates room for a_count 24-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

Item* std_Allocate_lambda_2e935399(size_t _Count)
{
    void* block = 0;
    if (_Count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < _Count ||
               (block = HeapAllocate(_Count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_Allocate_lambda_2e935399

// @f4 0x142836c70  VC/xmemory0:22
namespace ns_std_Allocate_lambda_2f6d6b02 {
// std_Allocate_lambda_2f6d6b02: allocates room for a_count 32-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

Item* std_Allocate_lambda_2f6d6b02(size_t _Count)
{
    void* block = 0;
    if (_Count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < _Count ||
               (block = HeapAllocate(_Count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_Allocate_lambda_2f6d6b02

// @f4 0x142836ce0  VC/xmemory0:22
namespace ns_std_Allocate_lambda_8e243b3f {
// std_Allocate_lambda_8e243b3f: allocates room for a_count 40-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

Item* std_Allocate_lambda_8e243b3f(size_t _Count)
{
    void* block = 0;
    if (_Count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < _Count ||
               (block = HeapAllocate(_Count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_Allocate_lambda_8e243b3f

// @f4 0x142836d50  VC/xmemory0:22
namespace ns_std_Allocate_lambda_caa16e10 {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

struct ArrayStorage
{
    void* first;
    void* end;
    void* limit;
};

inline ArrayStorage* AllocateStorage(size_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return static_cast<ArrayStorage*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * sizeof(ArrayStorage), 0, false));
}

ArrayStorage* std_Allocate_lambda_caa16e10(size_t _Count)
{
    ArrayStorage* storage = 0;
    if (_Count != 0)
    {
        if (_Count > size_t(-1) / sizeof(ArrayStorage) || !(storage = AllocateStorage(_Count)))
            std::_Xbad_alloc();
    }
    return storage;
}
}   // namespace ns_std_Allocate_lambda_caa16e10

// @f4 0x142836dc0  VC/xmemory0:22
namespace ns_std_Allocate_lambda_cc5f5a55 {
// std_Allocate_lambda_cc5f5a55: allocates room for a_count 40-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

Item* std_Allocate_lambda_cc5f5a55(size_t _Count)
{
    void* block = 0;
    if (_Count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < _Count ||
               (block = HeapAllocate(_Count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_Allocate_lambda_cc5f5a55

// @f4 0x142836e30  VC/xmemory0:22
namespace ns_std_Allocate_lambda_fc0b1edd {
// std_Allocate_lambda_fc0b1edd: allocates room for a_count 16-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

Item* std_Allocate_lambda_fc0b1edd(size_t _Count)
{
    void* block = 0;
    if (_Count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < _Count ||
               (block = HeapAllocate(_Count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_Allocate_lambda_fc0b1edd

// @f4 0x142836fa0  VC/functional:515
namespace ns_std_Func_class_Do_alloc_lambda_0f372fe2 {
// Shared engine heap manager and its one-time setup guard.
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
// Vtable of the callback implementation class.
extern char std_Func_impl_vftable_lambda_0f372fe2;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

// Stores a new callback implementation holding a copy of the capture.
void std_Func_class_Do_alloc_lambda_0f372fe2(CallbackOwner* owner, const CallbackCapture* _Val)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &std_Func_impl_vftable_lambda_0f372fe2;
    impl->field_08 = _Val->field_00;
    impl->field_10 = _Val->field_08;
    owner->impl = impl;
}
}   // namespace ns_std_Func_class_Do_alloc_lambda_0f372fe2

// @f4 0x142837050  VC/functional:515
namespace ns_std_Func_class_Do_alloc_lambda_2f6d6b02 {
// Shared engine heap manager and its one-time setup guard.
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
// Vtable of the callback implementation class.
extern char std_Func_impl_vftable_lambda_2f6d6b02;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

// Stores a new callback implementation holding a copy of the capture.
void std_Func_class_Do_alloc_lambda_2f6d6b02(CallbackOwner* owner, const CallbackCapture* _Val)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &std_Func_impl_vftable_lambda_2f6d6b02;
    impl->field_08 = _Val->field_00;
    impl->field_10 = _Val->field_08;
    owner->impl = impl;
}
}   // namespace ns_std_Func_class_Do_alloc_lambda_2f6d6b02

// @f4 0x142837270  VC/functional:515
namespace ns_std_Func_class_Reset_lambda_0f372fe2 {
// Shared engine heap manager and its one-time setup guard.
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
// Vtable of the callback implementation class.
extern char std_Func_impl_vftable_lambda_0f372fe2;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

// Stores a new callback implementation holding a copy of the capture.
void std_Func_class_Reset_lambda_0f372fe2(CallbackOwner* owner, const CallbackCapture* _Val)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &std_Func_impl_vftable_lambda_0f372fe2;
    impl->field_08 = _Val->field_00;
    impl->field_10 = _Val->field_08;
    owner->impl = impl;
}
}   // namespace ns_std_Func_class_Reset_lambda_0f372fe2

// @f4 0x142837320  VC/functional:515
namespace ns_std_Func_class_Reset_lambda_2f6d6b02 {
// Shared engine heap manager and its one-time setup guard.
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
// Vtable of the callback implementation class.
extern char std_Func_impl_vftable_lambda_2f6d6b02;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

// Stores a new callback implementation holding a copy of the capture.
void std_Func_class_Reset_lambda_2f6d6b02(CallbackOwner* owner, const CallbackCapture* _Val)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &std_Func_impl_vftable_lambda_2f6d6b02;
    impl->field_08 = _Val->field_00;
    impl->field_10 = _Val->field_08;
    owner->impl = impl;
}
}   // namespace ns_std_Func_class_Reset_lambda_2f6d6b02

// @f4 0x142837540  VC/functional:515
namespace ns_std_Func_class_Reset_alloc_lambda_0f372fe2 {
// Shared engine heap manager and its one-time setup guard.
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
// Vtable of the callback implementation class.
extern char std_Func_impl_vftable_lambda_0f372fe2;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

// Stores a new callback implementation holding a copy of the capture.
void std_Func_class_Reset_alloc_lambda_0f372fe2(CallbackOwner* owner, const CallbackCapture* _Val)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &std_Func_impl_vftable_lambda_0f372fe2;
    impl->field_08 = _Val->field_00;
    impl->field_10 = _Val->field_08;
    owner->impl = impl;
}
}   // namespace ns_std_Func_class_Reset_alloc_lambda_0f372fe2

// @f4 0x1428375f0  VC/functional:515
namespace ns_std_Func_class_Reset_alloc_lambda_2f6d6b02 {
// Shared engine heap manager and its one-time setup guard.
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
// Vtable of the callback implementation class.
extern char std_Func_impl_vftable_lambda_2f6d6b02;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

// Stores a new callback implementation holding a copy of the capture.
void std_Func_class_Reset_alloc_lambda_2f6d6b02(CallbackOwner* owner, const CallbackCapture* _Val)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &std_Func_impl_vftable_lambda_2f6d6b02;
    impl->field_08 = _Val->field_00;
    impl->field_10 = _Val->field_08;
    owner->impl = impl;
}
}   // namespace ns_std_Func_class_Reset_alloc_lambda_2f6d6b02

// @f4 0x142837b10  bscore/BSTArray.inl:43
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_NiPointer_NVFlex_DebrisInstanceNode_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_NiPointer_NVFlex_DebrisInstanceNode_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x142838020  bscore/BSTArray.inl:155
namespace ns_BSTArray_NiPointer_NVFlex_DebrisInstanceNode_BSTArrayHeapAllocator_dtor {
struct Elem { RefBase* obj; };

struct ScrapArr {
    Elem* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_NiPointer_NVFlex_DebrisInstanceNode_BSTArrayHeapAllocator_dtor();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr::BSTArray_NiPointer_NVFlex_DebrisInstanceNode_BSTArrayHeapAllocator_dtor() {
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
}   // namespace ns_BSTArray_NiPointer_NVFlex_DebrisInstanceNode_BSTArrayHeapAllocator_dtor

// @f4 0x142838120  VC/functional:514
namespace ns_std_Func_class_dtor_BSShaderProperty {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_BSShaderProperty(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != self);
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_dtor_BSShaderProperty

// @f4 0x142838150  VC/functional:515
namespace ns_std_Func_class_dtor_BSTArray_NVFlex_DebrisData_DebrisInstanceGroup {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_BSTArray_NVFlex_DebrisData_DebrisInstanceGroup(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != self);
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_dtor_BSTArray_NVFlex_DebrisData_DebrisInstanceGroup

// @f4 0x142838180  VC/functional:515
namespace ns_std_Func_class_dtor_BSTArray_NVFlex_DebrisData_DebrisInstanceGroup_2 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_BSTArray_NVFlex_DebrisData_DebrisInstanceGroup_2(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != self);
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_dtor_BSTArray_NVFlex_DebrisData_DebrisInstanceGroup_2

// @f4 0x1428381b0  VC/functional:515
namespace ns_std_Func_class_dtor_uint {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_uint(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != self);
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_dtor_uint

// @f4 0x1428381e0  VC/functional:515
namespace ns_std_Func_class_dtor_DebrisInstanceNode {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_DebrisInstanceNode(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != self);
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_dtor_DebrisInstanceNode

// @f4 0x142838290  VC/functional:637
namespace ns_std_function_BSShaderProperty_RenderPassArray_cdecl_void_dtor {
struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void std_function_BSShaderProperty_RenderPassArray_cdecl_void_dtor();
};

void ObjectStub::std_function_BSShaderProperty_RenderPassArray_cdecl_void_dtor()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace ns_std_function_BSShaderProperty_RenderPassArray_cdecl_void_dtor

// @f4 0x1428382e0  VC/functional:637
namespace ns_std_function_dtor_BSTArray_NVFlex_DebrisData_DebrisInstanceGroup {
struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void std_function_dtor_BSTArray_NVFlex_DebrisData_DebrisInstanceGroup();
};

void ObjectStub::std_function_dtor_BSTArray_NVFlex_DebrisData_DebrisInstanceGroup()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace ns_std_function_dtor_BSTArray_NVFlex_DebrisData_DebrisInstanceGroup

// @f4 0x142838330  VC/functional:637
namespace ns_std_function_dtor_BSTArray_NVFlex_DebrisData_DebrisInstanceGroup_2 {
struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void std_function_dtor_BSTArray_NVFlex_DebrisData_DebrisInstanceGroup_2();
};

void ObjectStub::std_function_dtor_BSTArray_NVFlex_DebrisData_DebrisInstanceGroup_2()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace ns_std_function_dtor_BSTArray_NVFlex_DebrisData_DebrisInstanceGroup_2

// @f4 0x142838380  VC/functional:637
namespace ns_std_function_void_cdecl_unsigned_int_dtor {
struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void std_function_void_cdecl_unsigned_int_dtor();
};

void ObjectStub::std_function_void_cdecl_unsigned_int_dtor()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace ns_std_function_void_cdecl_unsigned_int_dtor

// @f4 0x1428383d0  VC/functional:637
namespace ns_std_function_bool_cdecl_NVFlex_DebrisInstanceNode_dtor {
struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void std_function_bool_cdecl_NVFlex_DebrisInstanceNode_dtor();
};

void ObjectStub::std_function_bool_cdecl_NVFlex_DebrisInstanceNode_dtor()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace ns_std_function_bool_cdecl_NVFlex_DebrisInstanceNode_dtor

// @f4 0x142838420  gamebryo/corelibs/nimain/nismartpointer.h:143
// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_NVFlex_DebrisInstanceData_operator_assign_DebrisInstanceGroup(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}

// @f4 0x142838460  gamebryo/corelibs/nimain/nismartpointer.h:155
struct NiPointer_NVFlex_DebrisInstanceData_operator_assign_DebrisInstanceGroup_2_RefObject {
    virtual void Unknown00();
    virtual void Destroy();
    volatile long refCount;
};

struct NiPointer_NVFlex_DebrisInstanceData_operator_assign_DebrisInstanceGroup_2_Pointer {
    NiPointer_NVFlex_DebrisInstanceData_operator_assign_DebrisInstanceGroup_2_RefObject* object;
};

// Smart pointer assignment: takes a reference on the new object, then releases the previous one.
NiPointer_NVFlex_DebrisInstanceData_operator_assign_DebrisInstanceGroup_2_Pointer* NiPointer_NVFlex_DebrisInstanceData_operator_assign_DebrisInstanceGroup_2(NiPointer_NVFlex_DebrisInstanceData_operator_assign_DebrisInstanceGroup_2_Pointer* pointer, NiPointer_NVFlex_DebrisInstanceData_operator_assign_DebrisInstanceGroup_2_RefObject* object)
{
    NiPointer_NVFlex_DebrisInstanceData_operator_assign_DebrisInstanceGroup_2_RefObject* previous = pointer->object;
    if (previous != object) {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
        pointer->object = object;
        if (previous && _InterlockedDecrement(&previous->refCount) == 0) {
            previous->Destroy();
        }
    }
    return pointer;
}

// @f4 0x1428384a0  gamebryo/corelibs/nimain/nismartpointer.h:155
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_NVFlex_DebrisInstanceGroupPass_operator_assign(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}

// @f4 0x1428385a0  VC/functional:514
namespace ns_std_Func_class_operator_call_BSShaderProperty {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_function_call();
}
struct Virtual3
{
	virtual void _Copy();
	virtual void _Move();
	virtual void _Do_call();
};

void std_Func_class_operator_call_BSShaderProperty(char* apThis)
{
	Virtual3* pImpl = *reinterpret_cast<Virtual3**>(apThis + 0x18);
	if (!pImpl)
		std::_Xbad_function_call();
	pImpl->_Do_call();
}
}   // namespace ns_std_Func_class_operator_call_BSShaderProperty

// @f4 0x1428385c0  VC/functional:515
// src: reasoned name. An object whose std::function callback (taking an int by reference) sits at its start.
struct CallbackHolder {
    std::function<void(int&)> callback;
};

// Calls the holder's callback with value; an empty callback throws std::bad_function_call.
void std_Func_class_operator_call_uint(CallbackHolder* holder, int value)
{
    holder->callback(value);
}

// @f4 0x1428385f0  VC/functional:515
namespace ns_std_Func_class_operator_call_DebrisInstanceNode {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_function_call();
}
struct Virtual3
{
	virtual void _Copy();
	virtual void _Move();
	virtual void _Do_call();
};

void std_Func_class_operator_call_DebrisInstanceNode(char* apThis)
{
	Virtual3* pImpl = *reinterpret_cast<Virtual3**>(apThis + 0x18);
	if (!pImpl)
		std::_Xbad_function_call();
	pImpl->_Do_call();
}
}   // namespace ns_std_Func_class_operator_call_DebrisInstanceNode

// @f4 0x142838610
namespace ns_NiPointer_NVFlex_DebrisInstanceNode_scalar_deleting_dtor {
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

void* NiPointer_NVFlex_DebrisInstanceNode_scalar_deleting_dtor(void** self, uint32_t flags) {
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
}   // namespace ns_NiPointer_NVFlex_DebrisInstanceNode_scalar_deleting_dtor

// @f4 0x142838680
namespace ns_std_Func_base_scalar_deleting_dtor_BSShaderProperty {
// The event sink's virtual table.
extern const void* const std_Func_base_vftable_BSShaderProperty[];

extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

struct TriggerEnterEventSink
{
    const void* const* vtable; // 0x00
};

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, TriggerEnterEventSink* object, int mode);

void* std_Func_base_scalar_deleting_dtor_BSShaderProperty(TriggerEnterEventSink* sink, uint32_t flags)
{
    sink->vtable = std_Func_base_vftable_BSShaderProperty;

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, sink, 0);
    }
    return sink;
}
}   // namespace ns_std_Func_base_scalar_deleting_dtor_BSShaderProperty

// @f4 0x1428386d0
namespace ns_std_Func_base_scalar_deleting_dtor_BSTArray_NVFlex_DebrisData_DebrisInstanceGroup {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const std_Func_base_vftable_BSTArray_NVFlex_DebrisData[];

// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
// Initialise the heap singleton.
void MemoryManager_UpdateInitState(void* heap, int* state);
// Free a block: heap, block, aligned.
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink {
    const void* const* vftable;

    EventSink* std_Func_base_scalar_deleting_dtor_BSTArray_NVFlex_DebrisData_DebrisInstanceGroup(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink* EventSink::std_Func_base_scalar_deleting_dtor_BSTArray_NVFlex_DebrisData_DebrisInstanceGroup(uint32_t flags)
{
    vftable = std_Func_base_vftable_BSTArray_NVFlex_DebrisData;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_std_Func_base_scalar_deleting_dtor_BSTArray_NVFlex_DebrisData_DebrisInstanceGroup

// @f4 0x142838720
namespace ns_std_Func_base_scalar_deleting_dtor_BSTArray_NVFlex_DebrisData_DebrisInstanceGroup_2 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSTArray_NVFlex_DebrisData_2[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_base_scalar_deleting_dtor_BSTArray_NVFlex_DebrisData_DebrisInstanceGroup_2(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSTArray_NVFlex_DebrisData_2;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_base_scalar_deleting_dtor_BSTArray_NVFlex_DebrisData_DebrisInstanceGroup_2

// @f4 0x142838770
namespace ns_std_Func_base_scalar_deleting_dtor_DebrisInstanceGroup {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_uint[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_base_scalar_deleting_dtor_DebrisInstanceGroup(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_uint;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_base_scalar_deleting_dtor_DebrisInstanceGroup

// @f4 0x1428387c0
namespace ns_std_Func_base_scalar_deleting_dtor_DebrisInstanceNode {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_DebrisInstanceNode[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_base_scalar_deleting_dtor_DebrisInstanceNode(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_DebrisInstanceNode;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_base_scalar_deleting_dtor_DebrisInstanceNode

// @f4 0x142838810
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_DebrisInstanceNode[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_lambda_0130c5f5(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_DebrisInstanceNode;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}

// @f4 0x142838860
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_0f372fe2 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSTArray_NVFlex_DebrisData_2[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_lambda_0f372fe2(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSTArray_NVFlex_DebrisData_2;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_0f372fe2

// @f4 0x1428388b0
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_2e935399 {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const std_Func_base_vftable_uint[];

// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
// Initialise the heap singleton.
void MemoryManager_UpdateInitState(void* heap, int* state);
// Free a block: heap, block, aligned.
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink {
    const void* const* vftable;

    EventSink* std_Func_impl_scalar_deleting_dtor_lambda_2e935399(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink* EventSink::std_Func_impl_scalar_deleting_dtor_lambda_2e935399(uint32_t flags)
{
    vftable = std_Func_base_vftable_uint;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_2e935399

// @f4 0x142838900
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_2f6d6b02 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSTArray_NVFlex_DebrisData[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_lambda_2f6d6b02(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSTArray_NVFlex_DebrisData;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_2f6d6b02

// @f4 0x142838950
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_8e243b3f {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSShaderProperty[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_lambda_8e243b3f(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSShaderProperty;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_8e243b3f

// @f4 0x1428389a0
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_caa16e10 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_DebrisInstanceNode[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_lambda_caa16e10(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_DebrisInstanceNode;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_caa16e10

// @f4 0x1428389f0
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_cc5f5a55 {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern const void* const std_Func_base_vftable_BSShaderProperty[];

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* initializationState);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

struct RenderPassFactoryBase
{
    const void* const* dispatch;

    RenderPassFactoryBase* std_Func_impl_scalar_deleting_dtor_lambda_cc5f5a55(uint32_t destructionFlags);
};

RenderPassFactoryBase* RenderPassFactoryBase::std_Func_impl_scalar_deleting_dtor_lambda_cc5f5a55(uint32_t destructionFlags)
{
    dispatch = std_Func_base_vftable_BSShaderProperty;
    if (destructionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_cc5f5a55

// @f4 0x142838a40
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_fc0b1edd {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_uint[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_lambda_fc0b1edd(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_uint;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_fc0b1edd

// @f4 0x142838a90
namespace ns_NVFlex_DebrisInstanceGroup_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);
void NVFlex_DebrisInstanceGroup_dtor(void*, int);

void* NVFlex_DebrisInstanceGroup_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    NVFlex_DebrisInstanceGroup_dtor(apArg1, apArg2);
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
}   // namespace ns_NVFlex_DebrisInstanceGroup_scalar_deleting_dtor

// @f4 0x142838af0
namespace ns_NVFlex_DebrisInstanceGroupPass_scalar_deleting_dtor {
struct DebrisInstanceGroupPass;
struct DebrisInstanceData;

struct DebrisInstanceGroupPass
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    DebrisInstanceData* m_visibleInstances; // +0x18
};

struct DebrisInstanceData
{
    virtual void vf0();
    virtual void* vf1(int);
    int m8; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern int NiRefObject_ms_uiObjects;
extern unsigned char NiRefObject_vftable[];
extern unsigned char NVFlex_DebrisInstanceGroupPass_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* NVFlex_DebrisInstanceGroupPass_scalar_deleting_dtor(DebrisInstanceGroupPass* apArg1, int apArg2)
{
    apArg1->m0 = NVFlex_DebrisInstanceGroupPass_vftable;
    if (apArg1->m_visibleInstances != 0)
    {
        DebrisInstanceData* value = apArg1->m_visibleInstances;
        if (_InterlockedDecrement((long*)&apArg1->m_visibleInstances->m8) == 0)
        {
            value->vf1(apArg2);
        }
    }
    apArg1->m0 = NiRefObject_vftable;
    _InterlockedDecrement((long*)&NiRefObject_ms_uiObjects);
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
}   // namespace ns_NVFlex_DebrisInstanceGroupPass_scalar_deleting_dtor

// @f4 0x142838ba0  bscore/BSTArray.inl:584
namespace ns_BSTArray_NVFlex_DebrisData_BSTAlignedHeapArrayAllocator_16_Allocator_Add {
extern void BSTArray_ConstructItems_DebrisData(uint8_t*, uint32_t, uint32_t, const void*);
extern const void* const BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable[];

// src: REASONED adds a slot, copies one entry into it on success, and returns the index.
uint32_t InsertAlignedArrayValueOfSize90(uint8_t* fields, const void* aValue) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 8);
    const void* callback[] = {BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable, fields};
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    uint32_t index = entries->AddUninitialized(*reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x90);
    if (index != UINT32_MAX) {
        BSTArray_ConstructItems_DebrisData(fields, index, 1, aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_NVFlex_DebrisData_BSTAlignedHeapArrayAllocator_16_Allocator_Add

// @f4 0x142838c10  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_DebrisData {
extern const void* const BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable[];

// src: REASONED grows the array using the allocator identified by RTTI and returns the new entry index.
uint32_t AppendAlignedEntryOfSize90(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 8);
    const void* callback[] = {BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x10)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x90);
}
}   // namespace ns_BSTArray_AddUninitialized_DebrisData

// @f4 0x142838c50  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_DebrisInstanceNode {
struct NiPointerNVFlex_DebrisInstanceNode;  // NiPointer<NVFlex::DebrisInstanceNode>

// BSTArray<NiPointer<NVFlex::DebrisInstanceNode>, BSTArrayHeapAllocator>
struct NiPointerNVFlex_DebrisInstanceNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerNVFlex_DebrisInstanceNodeArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<NVFlex::DebrisInstanceNode>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_DebrisInstanceNode

// @f4 0x142838c90  bscore/BSTArray.inl:1188
namespace ns_BSTArray_NiPointer_NVFlex_DebrisInstanceNode_BSTArrayHeapAllocator_Clear {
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
    void BSTArray_NiPointer_NVFlex_DebrisInstanceNode_BSTArrayHeapAllocator_Clear(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr::BSTArray_NiPointer_NVFlex_DebrisInstanceNode_BSTArrayHeapAllocator_Clear(bool abFreeMemory) {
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
}   // namespace ns_BSTArray_NiPointer_NVFlex_DebrisInstanceNode_BSTArrayHeapAllocator_Clear

// @f4 0x142838d10  bscore/BSTArray.inl:1452
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void BSTArray_DestructItems_DebrisInstanceNode(RefCounted*** apThis, unsigned int auiStart, unsigned int auiCount)
{
	RefCounted** ppEntry = *apThis + auiStart;
	for (unsigned int i = 0; i < auiCount; ++i)
	{
		RefCounted* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
			pObject->DeleteThis();
	}
}

// @f4 0x142838d60  bsshader/DebrisInstanceGroup.h:38
namespace ns_NVFlex_DebrisInstanceGroup_GetRTTI {
class NiRTTI;
extern char NVFlex_DebrisInstanceGroup_ms_RTTI;

class BGSProcedureRangeExecState
{
public:
    const void* NVFlex_DebrisInstanceGroup_GetRTTI() const;
};

const void* BGSProcedureRangeExecState::NVFlex_DebrisInstanceGroup_GetRTTI() const
{
    return &NVFlex_DebrisInstanceGroup_ms_RTTI;
}
}   // namespace ns_NVFlex_DebrisInstanceGroup_GetRTTI

// @f4 0x142838d70  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_NVFlex {
struct NiPointerNVFlex_DebrisInstanceNode;  // NiPointer<NVFlex::DebrisInstanceNode>

// BSTArray<NiPointer<NVFlex::DebrisInstanceNode>, BSTArrayHeapAllocator>
struct NiPointerNVFlex_DebrisInstanceNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void NiPointerNVFlex_DebrisInstanceNodeArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 8  /* sizeof(NiPointer<NVFlex::DebrisInstanceNode>) */);
}
}   // namespace ns_BSTArray_MoveItems_NVFlex

// @f4 0x142838e10  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_NVFlex {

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

// A BSTArray of counted pointers.
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
	void BSTArray_RemoveFast_NVFlex(uint32_t a_index, uint32_t a_count);
};

// Removes a_count elements from a_index: releases them, then moves the last elements of the array into the gap.
void PointerArray::BSTArray_RemoveFast_NVFlex(uint32_t aiIndex, uint32_t aiHowMany)
{
	uint32_t tail = size - aiIndex - aiHowMany;
	uint32_t moveCount = tail < aiHowMany ? tail : aiHowMany;
	NiPointer<NiRefObject>* items = static_cast<NiPointer<NiRefObject>*>(data) + aiIndex;
	for (uint32_t i = 0; i < aiHowMany; ++i)
		items[i].Release();
	MoveItems(data, aiIndex, size - moveCount, moveCount, sizeof(NiPointer<NiRefObject>));
	size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_NVFlex

// @f4 0x142838f10  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_0130c5f5 {
extern char std_Func_impl_vftable_lambda_0130c5f5;
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Copy_lambda_0130c5f5(CopyableBlock* source, CopyableBlock* _Where) {
    if (_Where == nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        _Where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, 0, false));
        if (_Where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    _Where->vtable = &std_Func_impl_vftable_lambda_0130c5f5;
    _Where->payload = source->payload;
    return _Where;
}
}   // namespace ns_std_Func_impl_Copy_lambda_0130c5f5

// @f4 0x142838f80  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_0f372fe2 {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char std_Func_impl_vftable_lambda_0f372fe2;
extern void MemoryManager_UpdateInitState(char* scratch, int* flag);
extern void* MemoryManager_Allocate(char* scratch, size_t size, size_t align, size_t hint);

namespace std
{
	__declspec(noreturn) __declspec(dllimport) void _Xbad_alloc();
}

struct FuncImpl
{
	void* vftable;
	void* field08;
	void* field10;

	FuncImpl* std_Func_impl_Copy_lambda_0f372fe2(FuncImpl* dest);
};

FuncImpl* FuncImpl::std_Func_impl_Copy_lambda_0f372fe2(FuncImpl* _Where)
{
	if (_Where == 0)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

		_Where = (FuncImpl*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, 0);
		if (_Where == 0)
			std::_Xbad_alloc();
	}

	_Where->vftable = &std_Func_impl_vftable_lambda_0f372fe2;
	_Where->field08 = this->field08;
	_Where->field10 = this->field10;
	return _Where;
}
}   // namespace ns_std_Func_impl_Copy_lambda_0f372fe2

// @f4 0x142839000  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_2e935399 {
// The one-time setup guard and the engine's scrap-heap manager.  src: modding community
extern uint32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];

// Game allocator: manager pointer, byte count, alignment, aligned flag.
extern "C" void* MemoryManager_Allocate(void* mgr, uint32_t bytes, uint32_t align, uint32_t aligned);
// Local-static initializer: manager pointer and guard word.
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* guard);

namespace std {
    __declspec(dllimport) __declspec(noreturn) void _Xbad_alloc(void);
}

// vtable of the std::function implementation that holds the callable.  src: RTTI/vtable
extern void* std_Func_impl_vftable_lambda_2e935399;

// Clone the stored callable into dest, or into a fresh block when dest is null.
// src: RTTI (virtual slot 0 of std::_Func_impl for lambda_2e9353996ef31dba39c8029ef29317a4)
void* CloneStoredCallable(void* self, void* _Where)
{
    if (!_Where) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        _Where = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, 0, 0);
        if (!_Where)
            std::_Xbad_alloc();
    }
    void** out = (void**)_Where;
    out[0] = &std_Func_impl_vftable_lambda_2e935399;
    out[1] = ((void**)self)[1];
    return _Where;
}
}   // namespace ns_std_Func_impl_Copy_lambda_2e935399

// @f4 0x142839070  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_2f6d6b02 {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char std_Func_impl_vftable_lambda_2f6d6b02;
extern void MemoryManager_UpdateInitState(char* scratch, int* flag);
extern void* MemoryManager_Allocate(char* scratch, size_t size, size_t align, size_t hint);

namespace std
{
	__declspec(noreturn) __declspec(dllimport) void _Xbad_alloc();
}

struct FuncImpl
{
	void* vftable;
	void* field08;
	void* field10;

	FuncImpl* std_Func_impl_Copy_lambda_2f6d6b02(FuncImpl* dest);
};

FuncImpl* FuncImpl::std_Func_impl_Copy_lambda_2f6d6b02(FuncImpl* _Where)
{
	if (_Where == 0)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

		_Where = (FuncImpl*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, 0);
		if (_Where == 0)
			std::_Xbad_alloc();
	}

	_Where->vftable = &std_Func_impl_vftable_lambda_2f6d6b02;
	_Where->field08 = this->field08;
	_Where->field10 = this->field10;
	return _Where;
}
}   // namespace ns_std_Func_impl_Copy_lambda_2f6d6b02

// @f4 0x1428390f0  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_8e243b3f {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	char pad20[0x8];
};
extern void* std_Func_impl_vftable_lambda_8e243b3f[];

Object* std_Func_impl_Copy_lambda_8e243b3f(Object* apThis, void* _Where)
{
	if (!_Where)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		_Where = MemoryManager_Instance_cbuffer.Allocate(0x28, 0, false);
		if (!_Where)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(_Where);
	pObject->pVtable = std_Func_impl_vftable_lambda_8e243b3f;
	pObject->u8 = apThis->u8;
	pObject->u10 = apThis->u10;
	pObject->u18 = apThis->u18;
	return pObject;
}
}   // namespace ns_std_Func_impl_Copy_lambda_8e243b3f

// @f4 0x142839170  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_caa16e10 {
extern char std_Func_impl_vftable_lambda_caa16e10;
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Copy_lambda_caa16e10(CopyableBlock* source, CopyableBlock* _Where) {
    if (_Where == nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        _Where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, 0, false));
        if (_Where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    _Where->vtable = &std_Func_impl_vftable_lambda_caa16e10;
    _Where->payload = source->payload;
    return _Where;
}
}   // namespace ns_std_Func_impl_Copy_lambda_caa16e10

// @f4 0x1428391e0  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_cc5f5a55 {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	char pad20[0x8];
};
extern void* std_Func_impl_vftable_lambda_cc5f5a55[];

Object* std_Func_impl_Copy_lambda_cc5f5a55(Object* apThis, void* _Where)
{
	if (!_Where)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		_Where = MemoryManager_Instance_cbuffer.Allocate(0x28, 0, false);
		if (!_Where)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(_Where);
	pObject->pVtable = std_Func_impl_vftable_lambda_cc5f5a55;
	pObject->u8 = apThis->u8;
	pObject->u10 = apThis->u10;
	pObject->u18 = apThis->u18;
	return pObject;
}
}   // namespace ns_std_Func_impl_Copy_lambda_cc5f5a55

// @f4 0x142839260  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_fc0b1edd {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	char pad08[0x8];
};
extern void* std_Func_impl_vftable_lambda_fc0b1edd[];

Object* std_Func_impl_Copy_lambda_fc0b1edd(Object* apThis, void* _Where)
{
	if (!_Where)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		_Where = MemoryManager_Instance_cbuffer.Allocate(0x10, 0, false);
		if (!_Where)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(_Where);
	pObject->pVtable = std_Func_impl_vftable_lambda_fc0b1edd;
	return pObject;
}
}   // namespace ns_std_Func_impl_Copy_lambda_fc0b1edd

// @f4 0x1428392c0  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_0130c5f5 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_0130c5f5...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }
};

struct Lambda0130c5f5FuncImpl
{
    virtual Lambda0130c5f5FuncImpl* _Copy(void* where) = 0;
    virtual Lambda0130c5f5FuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda0130c5f5FuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambda0130c5f5FuncImpl::_Delete_this(bool _Deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_0130c5f5

// @f4 0x142839320  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_0f372fe2 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_0f372fe2...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }
};

struct Lambda0f372fe2FuncImpl
{
    virtual Lambda0f372fe2FuncImpl* _Copy(void* where) = 0;
    virtual Lambda0f372fe2FuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda0f372fe2FuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambda0f372fe2FuncImpl::_Delete_this(bool _Deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_0f372fe2

// @f4 0x142839380  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_2e935399 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_2e935399...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }
};

struct Lambda2e935399FuncImpl
{
    virtual Lambda2e935399FuncImpl* _Copy(void* where) = 0;
    virtual Lambda2e935399FuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda2e935399FuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambda2e935399FuncImpl::_Delete_this(bool _Deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_2e935399

// @f4 0x1428393e0  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_2f6d6b02 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_2f6d6b02...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }
};

struct Lambda2f6d6b02FuncImpl
{
    virtual Lambda2f6d6b02FuncImpl* _Copy(void* where) = 0;
    virtual Lambda2f6d6b02FuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda2f6d6b02FuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambda2f6d6b02FuncImpl::_Delete_this(bool _Deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_2f6d6b02

// @f4 0x142839440  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_8e243b3f {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_8e243b3f...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }
};

struct Lambda8e243b3fFuncImpl
{
    virtual Lambda8e243b3fFuncImpl* _Copy(void* where) = 0;
    virtual Lambda8e243b3fFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda8e243b3fFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambda8e243b3fFuncImpl::_Delete_this(bool _Deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_8e243b3f

// @f4 0x1428394a0  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_caa16e10 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_caa16e10...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }
};

struct Lambdacaa16e10FuncImpl
{
    virtual Lambdacaa16e10FuncImpl* _Copy(void* where) = 0;
    virtual Lambdacaa16e10FuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdacaa16e10FuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambdacaa16e10FuncImpl::_Delete_this(bool _Deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_caa16e10

// @f4 0x142839500  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_cc5f5a55 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_cc5f5a55...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }
};

struct Lambdacc5f5a55FuncImpl
{
    virtual Lambdacc5f5a55FuncImpl* _Copy(void* where) = 0;
    virtual Lambdacc5f5a55FuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdacc5f5a55FuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambdacc5f5a55FuncImpl::_Delete_this(bool _Deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_cc5f5a55

// @f4 0x142839560  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_fc0b1edd {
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

// Stored callable of a std::function kept on the game heap; the destructor is virtual slot 5.
class StoredCallable
{
public:
    virtual void Copy();
    virtual void Move();
    virtual void Call(uint32_t value);
    virtual void Target();
    virtual void DeleteThis(bool deallocate);
    virtual ~StoredCallable();

    void std_Func_impl_Delete_this_uint(bool deallocate);
};

// Destroys the callable and, when asked to, returns its memory to the heap.
void StoredCallable::std_Func_impl_Delete_this_uint(bool _Deallocate)
{
    this->~StoredCallable();
    if (_Deallocate)
        GameHeapFree(this);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_fc0b1edd

// @f4 0x1428395c0  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_0130c5f5 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_0130c5f5...>, std::allocator<...>,
// bool (NVFlex::DebrisInstanceNode&)>, virtual slot 2: _Do_call (VS2012 <functional>:
// invoke the stored lambda with the forwarded argument).

namespace NVFlex
{
    struct DebrisInstanceData
    {
        char   pad00[0xb0];
        char   key[1];          // B0
    };

    struct DebrisInstanceNode
    {
        char                pad000[0x148];
        DebrisInstanceData* data;   // 148
    };
}

// The object the lambda captured.
class BSCullingProcess
{
public:
    virtual void GetRTTI(); virtual void Unk01(); virtual void Unk02(); virtual void IsSwitchNode();
    virtual void IsFadeNode(); virtual void IsMultiBoundNode(); virtual void IsGeometry(); virtual void IsTriStrips();
    virtual void IsTriShape(); virtual void IsDynamicTriShape(); virtual void IsSegmentedTriShape(); virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry(); virtual void IsNiTriBasedGeom(); virtual void IsNiTriShape(); virtual void IsParticlesGeom();
    virtual void IsParticleSystem(); virtual void IsLinesGeom(); virtual void IsLight(); virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject(); virtual void IsBhkRigidBody(); virtual void IsBhkLimitedHingeConstraint(); virtual void IsbhkNPCollisionObject();
    virtual void Unk18(); virtual void Unk19(); virtual void Unk1A(); virtual void AppendVirtual();
    virtual void AppendNonAccum(); virtual void Unk1D(); virtual void Unk1E();
    virtual bool Visit(void* key);  // F8
};

struct Lambda0130c5f5
{
    BSCullingProcess* visitor;

    bool operator()(NVFlex::DebrisInstanceNode& node) const
    {
        return visitor->Visit(node.data->key);
    }
};

struct Lambda0130c5f5FuncImpl
{
    virtual Lambda0130c5f5FuncImpl* _Copy(void* where) const;
    virtual Lambda0130c5f5FuncImpl* _Move(void* where);
    virtual bool _Do_call(NVFlex::DebrisInstanceNode& node);
    virtual const void* _Target_type() const;
    virtual void _Delete_this(bool deallocate);

    Lambda0130c5f5 callee;
};

bool Lambda0130c5f5FuncImpl::_Do_call(NVFlex::DebrisInstanceNode& _V0)
{
    return callee(_V0);
}
}   // namespace ns_std_Func_impl_Do_call_lambda_0130c5f5

// @f4 0x1428395e0  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_0f372fe2 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void DebrisInstanceGroup_lambda_0f372fe2_operator_call(void*);

void std_Func_impl_Do_call_lambda_0f372fe2(Object* apArg1)
{
    DebrisInstanceGroup_lambda_0f372fe2_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_lambda_0f372fe2

// @f4 0x1428395f0  VC/functional:239
// Does nothing (an empty override or callback).
void std_Func_impl_Do_call_lambda_2e935399()
{
}

// @f4 0x142839600  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_2f6d6b02 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void DebrisInstanceGroup_lambda_2f6d6b02_operator_call(void*);

void std_Func_impl_Do_call_lambda_2f6d6b02(Object* apArg1)
{
    DebrisInstanceGroup_lambda_2f6d6b02_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_lambda_2f6d6b02

// @f4 0x142839610  VC/functional:239
class RenderPassArray;

// The renderer this callback asks for passes.
class PassSource {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual RenderPassArray* GetPasses(void* geometry, uint32_t technique, void* material);
};

struct PassOwner;

inline PassSource* GetSource(PassOwner* owner) {
    return *reinterpret_cast<PassSource**>(reinterpret_cast<char*>(owner) + 0x138);
}

inline void* GetGeometry(PassOwner* owner) {
    return *reinterpret_cast<void**>(reinterpret_cast<char*>(owner) + 0x188);
}

// The captures of the callback: the owner, the technique and the material.
struct PassCallback {
    void* vtable;
    PassOwner* owner;
    uint32_t* technique;
    void** material;
};

// Runs the callback: asks the owner's renderer for the passes of its geometry.
RenderPassArray* std_Func_impl_Do_call_BSShaderProperty(PassCallback* callback) {
    return GetSource(callback->owner)->GetPasses(GetGeometry(callback->owner), *callback->technique, *callback->material);
}

// @f4 0x142839640  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_caa16e10 {
struct DebrisInstanceNode {
    char pad00[0x148];
    void* m_geom;  // 148
};
struct Object {
    char pad00[8];
    void* target;  // 08
};
void BSCuller_TestSingle(void* target, void* value);

// Calls BSCuller_TestSingle with the target at +8 and the source's value at +0x148.
void std_Func_impl_Do_call_DebrisInstanceNode(Object* object, DebrisInstanceNode* _V0)
{
    BSCuller_TestSingle(object->target, _V0->m_geom);
}
}   // namespace ns_std_Func_impl_Do_call_lambda_caa16e10

// @f4 0x142839680  VC/functional:239
// Does nothing (an empty override or callback).
void std_Func_impl_Do_call_lambda_fc0b1edd()
{
}

// @f4 0x142839690  VC/xrefwrap:326
void* std_Callable_base_lambda_0130c5f5_0_Get_DebrisInstanceGroup(void* self) {
    return self;
}

// @f4 0x1428396a0  VC/xrefwrap:321
void* std_Callable_base_lambda_0130c5f5_0_Get_DebrisInstanceGroup_2(void* self) {
    return self;
}

// @f4 0x1428396b0  VC/xrefwrap:326
void* std_Callable_base_lambda_0f372fe2_0_Get_DebrisInstanceGroup(void* self) {
    return self;
}

// @f4 0x1428396c0  VC/xrefwrap:321
void* std_Callable_base_lambda_0f372fe2_0_Get_DebrisInstanceGroup_2(void* self) {
    return self;
}

// @f4 0x1428396d0  VC/xrefwrap:326
void* std_Callable_base_lambda_2e935399_0_Get_DebrisInstanceGroup(void* self) {
    return self;
}

// @f4 0x1428396e0  VC/xrefwrap:321
void* std_Callable_base_lambda_2e935399_0_Get_DebrisInstanceGroup_2(void* self) {
    return self;
}

// @f4 0x1428396f0  VC/xrefwrap:326
void* std_Callable_base_lambda_2f6d6b02_0_Get_DebrisInstanceGroup(void* self) {
    return self;
}

// @f4 0x142839700  VC/xrefwrap:321
void* std_Callable_base_lambda_2f6d6b02_0_Get_DebrisInstanceGroup_2(void* self) {
    return self;
}

// @f4 0x142839710  VC/xrefwrap:326
void* std_Callable_base_lambda_8e243b3f_0_Get_DebrisInstanceGroup(void* self) {
    return self;
}

// @f4 0x142839720  VC/xrefwrap:321
void* std_Callable_base_lambda_8e243b3f_0_Get_DebrisInstanceGroup_2(void* self) {
    return self;
}

// @f4 0x142839730  VC/xrefwrap:326
void* std_Callable_base_lambda_caa16e10_0_Get_DebrisInstanceGroup(void* self) {
    return self;
}

// @f4 0x142839740  VC/xrefwrap:321
void* std_Callable_base_lambda_caa16e10_0_Get_DebrisInstanceGroup_2(void* self) {
    return self;
}

// @f4 0x142839750  VC/xrefwrap:326
void* std_Callable_base_lambda_cc5f5a55_0_Get_DebrisInstanceGroup(void* self) {
    return self;
}

// @f4 0x142839760  VC/xrefwrap:321
void* std_Callable_base_lambda_cc5f5a55_0_Get_DebrisInstanceGroup_2(void* self) {
    return self;
}

// @f4 0x142839770  VC/xrefwrap:326
void* std_Callable_base_lambda_fc0b1edd_0_Get_DebrisInstanceGroup(void* self) {
    return self;
}

// @f4 0x142839780  VC/xrefwrap:321
void* std_Callable_base_lambda_fc0b1edd_0_Get_DebrisInstanceGroup_2(void* self) {
    return self;
}

// @f4 0x142839790  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_0130c5f5 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_0130c5f5(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_0130c5f5

// @f4 0x1428397a0  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_0f372fe2 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_0f372fe2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_0f372fe2

// @f4 0x1428397b0  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_2e935399 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_2e935399(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_2e935399

// @f4 0x1428397c0  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_2f6d6b02 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_2f6d6b02(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_2f6d6b02

// @f4 0x1428397d0  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_8e243b3f {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_8e243b3f(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_8e243b3f

// @f4 0x1428397e0  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_caa16e10 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_caa16e10(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_caa16e10

// @f4 0x1428397f0  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_cc5f5a55 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_cc5f5a55(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_cc5f5a55

// @f4 0x142839800  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_fc0b1edd {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_fc0b1edd(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_fc0b1edd

// @f4 0x142839810  VC/functional:514
namespace ns_std_Func_class_Local_BSShaderProperty {
class NiPointer {
public:
    bool std_Func_class_Local_BSShaderProperty();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::std_Func_class_Local_BSShaderProperty()
{
    return pointer == this;
}
}   // namespace ns_std_Func_class_Local_BSShaderProperty

// @f4 0x142839820  VC/functional:515
namespace ns_std_Func_class_Local_BSTArray_NVFlex_DebrisData_DebrisInstanceGroup {
class NiPointer {
public:
    bool std_Func_class_Local_BSTArray_NVFlex_DebrisData_DebrisInstanceGroup();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::std_Func_class_Local_BSTArray_NVFlex_DebrisData_DebrisInstanceGroup()
{
    return pointer == this;
}
}   // namespace ns_std_Func_class_Local_BSTArray_NVFlex_DebrisData_DebrisInstanceGroup

// @f4 0x142839830  VC/functional:515
namespace ns_std_Func_class_Local_BSTArray_NVFlex_DebrisData_DebrisInstanceGroup_2 {
class NiPointer {
public:
    bool std_Func_class_Local_BSTArray_NVFlex_DebrisData_DebrisInstanceGroup_2();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::std_Func_class_Local_BSTArray_NVFlex_DebrisData_DebrisInstanceGroup_2()
{
    return pointer == this;
}
}   // namespace ns_std_Func_class_Local_BSTArray_NVFlex_DebrisData_DebrisInstanceGroup_2

// @f4 0x142839840  VC/functional:515
namespace ns_std_Func_class_Local_uint {
class NiPointer {
public:
    bool std_Func_class_Local_uint();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::std_Func_class_Local_uint()
{
    return pointer == this;
}
}   // namespace ns_std_Func_class_Local_uint

// @f4 0x142839850  VC/functional:515
namespace ns_std_Func_class_Local_DebrisInstanceNode {
class NiPointer {
public:
    bool IsNull();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::IsNull()
{
    return pointer == this;
}
}   // namespace ns_std_Func_class_Local_DebrisInstanceNode

// @f4 0x142839860  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_0130c5f5 {
extern char std_Func_impl_vftable_lambda_0130c5f5;
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Move_lambda_0130c5f5(CopyableBlock* source, CopyableBlock* _Where) {
    if (_Where == nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        _Where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, 0, false));
        if (_Where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    _Where->vtable = &std_Func_impl_vftable_lambda_0130c5f5;
    _Where->payload = source->payload;
    return _Where;
}
}   // namespace ns_std_Func_impl_Move_lambda_0130c5f5

// @f4 0x1428398d0  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_0f372fe2 {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char std_Func_impl_vftable_lambda_0f372fe2;
extern void MemoryManager_UpdateInitState(char* scratch, int* flag);
extern void* MemoryManager_Allocate(char* scratch, size_t size, size_t align, size_t hint);

namespace std
{
	__declspec(noreturn) __declspec(dllimport) void _Xbad_alloc();
}

struct FuncImpl
{
	void* vftable;
	void* field08;
	void* field10;

	FuncImpl* std_Func_impl_Move_lambda_0f372fe2(FuncImpl* dest);
};

FuncImpl* FuncImpl::std_Func_impl_Move_lambda_0f372fe2(FuncImpl* _Where)
{
	if (_Where == 0)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

		_Where = (FuncImpl*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, 0);
		if (_Where == 0)
			std::_Xbad_alloc();
	}

	_Where->vftable = &std_Func_impl_vftable_lambda_0f372fe2;
	_Where->field08 = this->field08;
	_Where->field10 = this->field10;
	return _Where;
}
}   // namespace ns_std_Func_impl_Move_lambda_0f372fe2

// @f4 0x142839950  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_2e935399 {
// std_Func_impl_Move_lambda_2e935399: virtual slot 1 of std::_Func_impl for the stateless lambda
// <lambda_2e9353996ef31dba39c8029ef29317a4>.  It produces a heap clone of the
// functor, or initialises a caller supplied block when one is given.
// src: RTTI (vtable and owner symbol of the function)
extern char MemoryManager_Instance_cbuffer[];
extern int  MemoryManager_Instance_uiinitFence;
extern char std_Func_impl_vftable_lambda_2e935399[];   // vtable of this _Func_impl

void MemoryManager_UpdateInitState(void* manager, void* state);
void* MemoryManager_Allocate(void* manager, uint32_t bytes, uint32_t count, uint32_t flags);

namespace std {
    __declspec(noreturn) void __declspec(dllimport) _Xbad_alloc();
}

struct FuncImplClone {
    void* vptr;
    void* callable;
};

FuncImplClone* std_Func_impl_Move_lambda_2e935399(FuncImplClone* self, FuncImplClone* _Where)
{
    if (!_Where) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        _Where = static_cast<FuncImplClone*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, 0, 0));
        if (!_Where)
            std::_Xbad_alloc();
    }
    _Where->vptr = &std_Func_impl_vftable_lambda_2e935399;
    _Where->callable = self->callable;
    return _Where;
}
}   // namespace ns_std_Func_impl_Move_lambda_2e935399

// @f4 0x1428399c0  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_2f6d6b02 {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char std_Func_impl_vftable_lambda_2f6d6b02;
extern void MemoryManager_UpdateInitState(char* scratch, int* flag);
extern void* MemoryManager_Allocate(char* scratch, size_t size, size_t align, size_t hint);

namespace std
{
	__declspec(noreturn) __declspec(dllimport) void _Xbad_alloc();
}

struct FuncImpl
{
	void* vftable;
	void* field08;
	void* field10;

	FuncImpl* std_Func_impl_Move_lambda_2f6d6b02(FuncImpl* dest);
};

FuncImpl* FuncImpl::std_Func_impl_Move_lambda_2f6d6b02(FuncImpl* _Where)
{
	if (_Where == 0)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

		_Where = (FuncImpl*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, 0);
		if (_Where == 0)
			std::_Xbad_alloc();
	}

	_Where->vftable = &std_Func_impl_vftable_lambda_2f6d6b02;
	_Where->field08 = this->field08;
	_Where->field10 = this->field10;
	return _Where;
}
}   // namespace ns_std_Func_impl_Move_lambda_2f6d6b02

// @f4 0x142839a40  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_8e243b3f {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	char pad20[0x8];
};
extern void* std_Func_impl_vftable_lambda_8e243b3f[];

Object* std_Func_impl_Move_lambda_8e243b3f(Object* apThis, void* _Where)
{
	if (!_Where)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		_Where = MemoryManager_Instance_cbuffer.Allocate(0x28, 0, false);
		if (!_Where)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(_Where);
	pObject->pVtable = std_Func_impl_vftable_lambda_8e243b3f;
	pObject->u8 = apThis->u8;
	pObject->u10 = apThis->u10;
	pObject->u18 = apThis->u18;
	return pObject;
}
}   // namespace ns_std_Func_impl_Move_lambda_8e243b3f

// @f4 0x142839ac0  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_caa16e10 {
extern char std_Func_impl_vftable_lambda_caa16e10;
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Move_lambda_caa16e10(CopyableBlock* source, CopyableBlock* _Where) {
    if (_Where == nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        _Where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, 0, false));
        if (_Where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    _Where->vtable = &std_Func_impl_vftable_lambda_caa16e10;
    _Where->payload = source->payload;
    return _Where;
}
}   // namespace ns_std_Func_impl_Move_lambda_caa16e10

// @f4 0x142839b30  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_cc5f5a55 {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	char pad20[0x8];
};
extern void* std_Func_impl_vftable_lambda_cc5f5a55[];

Object* std_Func_impl_Move_lambda_cc5f5a55(Object* apThis, void* _Where)
{
	if (!_Where)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		_Where = MemoryManager_Instance_cbuffer.Allocate(0x28, 0, false);
		if (!_Where)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(_Where);
	pObject->pVtable = std_Func_impl_vftable_lambda_cc5f5a55;
	pObject->u8 = apThis->u8;
	pObject->u10 = apThis->u10;
	pObject->u18 = apThis->u18;
	return pObject;
}
}   // namespace ns_std_Func_impl_Move_lambda_cc5f5a55

// @f4 0x142839bb0  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_fc0b1edd {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	char pad08[0x8];
};
extern void* std_Func_impl_vftable_lambda_fc0b1edd[];

Object* std_Func_impl_Move_lambda_fc0b1edd(Object* apThis, void* _Where)
{
	if (!_Where)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		_Where = MemoryManager_Instance_cbuffer.Allocate(0x10, 0, false);
		if (!_Where)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(_Where);
	pObject->pVtable = std_Func_impl_vftable_lambda_fc0b1edd;
	return pObject;
}
}   // namespace ns_std_Func_impl_Move_lambda_fc0b1edd

// @f4 0x142839c60  VC/functional:239
// src: reasoned name

extern unsigned char lambda_0130c5f5_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_0130c5f5()
{
    return lambda_0130c5f5_RTTI_Type_Descriptor;
}

// @f4 0x142839c70  VC/functional:239
// src: reasoned name

extern unsigned char lambda_0f372fe2_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_0f372fe2()
{
    return lambda_0f372fe2_RTTI_Type_Descriptor;
}

// @f4 0x142839c80  VC/functional:239
// src: reasoned name

extern unsigned char lambda_2e935399_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_2e935399()
{
    return lambda_2e935399_RTTI_Type_Descriptor;
}

// @f4 0x142839c90  VC/functional:239
// A global singleton instance.
extern char lambda_2f6d6b02_RTTI_Type_Descriptor[];

// Returns the global instance at lambda_2f6d6b02_RTTI_Type_Descriptor.
void* std_Func_impl_Target_type_lambda_2f6d6b02()
{
    return lambda_2f6d6b02_RTTI_Type_Descriptor;
}

// @f4 0x142839ca0  VC/functional:239
// src: reasoned name

extern unsigned char lambda_8e243b3f_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_8e243b3f()
{
    return lambda_8e243b3f_RTTI_Type_Descriptor;
}

// @f4 0x142839cb0  VC/functional:239
// src: reasoned name

extern unsigned char lambda_caa16e10_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_caa16e10()
{
    return lambda_caa16e10_RTTI_Type_Descriptor;
}

// @f4 0x142839cc0  VC/functional:239
// src: reasoned name

extern unsigned char lambda_cc5f5a55_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_cc5f5a55()
{
    return lambda_cc5f5a55_RTTI_Type_Descriptor;
}

// @f4 0x142839cd0  VC/functional:239
// src: reasoned name

extern unsigned char lambda_fc0b1edd_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_fc0b1edd()
{
    return lambda_fc0b1edd_RTTI_Type_Descriptor;
}

// @f4 0x142839ce0  VC/functional:514
namespace ns_std_Func_class_Tidy_BSShaderProperty {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_BSShaderProperty(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != self);
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_Tidy_BSShaderProperty

// @f4 0x142839d10  VC/functional:515
namespace ns_std_Func_class_Tidy_BSTArray_NVFlex_DebrisData_DebrisInstanceGroup {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_BSTArray_NVFlex_DebrisData_DebrisInstanceGroup(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != self);
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_Tidy_BSTArray_NVFlex_DebrisData_DebrisInstanceGroup

// @f4 0x142839d40  VC/functional:515
namespace ns_std_Func_class_Tidy_BSTArray_NVFlex_DebrisData_DebrisInstanceGroup_2 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_BSTArray_NVFlex_DebrisData_DebrisInstanceGroup_2(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != self);
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_Tidy_BSTArray_NVFlex_DebrisData_DebrisInstanceGroup_2

// @f4 0x142839d70  VC/functional:515
namespace ns_std_Func_class_Tidy_uint {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_uint(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != self);
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_Tidy_uint

// @f4 0x142839da0  VC/functional:515
namespace ns_std_Func_class_Tidy_DebrisInstanceNode {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_DebrisInstanceNode(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != self);
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_Tidy_DebrisInstanceNode

// @f4 0x142839dd0  VC/xmemory0:590
namespace ns_std_allocator_allocate_lambda_0130c5f5 {
class MemoryManager;
class GameAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// src: reasoned name from the element size and bad_alloc on overflow or allocation failure.
void* Allocate24ByteElements(GameAllocator*, size_t _Count)
{
    const size_t elementSize = 24;
    void* memory = nullptr;
    if (_Count != 0) {
        if (_Count <= SIZE_MAX / elementSize) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, _Count * elementSize, 0, false);
        }
        if (!memory) {
            std::_Xbad_alloc();
        }
    }
    return memory;
}
}   // namespace ns_std_allocator_allocate_lambda_0130c5f5

// @f4 0x142839e40  VC/xmemory0:590
namespace ns_std_allocator_allocate_lambda_0f372fe2 {
// std_allocator_allocate_lambda_0f372fe2: allocates room for a_count 32-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator {
    Item* std_allocator_allocate_lambda_0f372fe2(size_t a_count);
};

Item* Allocator::std_allocator_allocate_lambda_0f372fe2(size_t _Count)
{
    void* block = 0;
    if (_Count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < _Count ||
               (block = HeapAllocate(_Count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_allocator_allocate_lambda_0f372fe2

// @f4 0x142839eb0  VC/xmemory0:590
namespace ns_std_allocator_allocate_lambda_2e935399 {
class MemoryManager;
class GameAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// src: reasoned name from the element size and bad_alloc on overflow or allocation failure.
void* Allocate24ByteElements(GameAllocator*, size_t _Count)
{
    const size_t elementSize = 24;
    void* memory = nullptr;
    if (_Count != 0) {
        if (_Count <= SIZE_MAX / elementSize) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, _Count * elementSize, 0, false);
        }
        if (!memory) {
            std::_Xbad_alloc();
        }
    }
    return memory;
}
}   // namespace ns_std_allocator_allocate_lambda_2e935399

// @f4 0x142839f20  VC/xmemory0:590
namespace ns_std_allocator_allocate_lambda_2f6d6b02 {
// std_allocator_allocate_lambda_2f6d6b02: allocates room for a_count 32-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator {
    Item* std_allocator_allocate_lambda_2f6d6b02(size_t a_count);
};

Item* Allocator::std_allocator_allocate_lambda_2f6d6b02(size_t _Count)
{
    void* block = 0;
    if (_Count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < _Count ||
               (block = HeapAllocate(_Count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_allocator_allocate_lambda_2f6d6b02

// @f4 0x142839f90  VC/xmemory0:590
namespace ns_std_allocator_allocate_lambda_8e243b3f {
// std_allocator_allocate_lambda_8e243b3f: allocates room for a_count 40-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator {
    Item* std_allocator_allocate_lambda_8e243b3f(size_t a_count);
};

Item* Allocator::std_allocator_allocate_lambda_8e243b3f(size_t _Count)
{
    void* block = 0;
    if (_Count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < _Count ||
               (block = HeapAllocate(_Count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_allocator_allocate_lambda_8e243b3f

// @f4 0x14283a000  VC/xmemory0:590
namespace ns_std_allocator_allocate_lambda_caa16e10 {
struct MemoryManager;
struct Allocator;
struct RenderPassCapture
{
    void* shaderProperty;
    void* renderContext;
    void* renderPasses;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline RenderPassCapture* AllocateCaptures(size_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    return static_cast<RenderPassCapture*>(
        MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * sizeof(RenderPassCapture), 0, false));
}

RenderPassCapture* std_allocator_allocate_DebrisInstanceNode(Allocator*, size_t _Count)
{
    RenderPassCapture* captures = 0;
    if (_Count)
    {
        if (_Count > static_cast<size_t>(-1) / sizeof(RenderPassCapture) ||
            !(captures = AllocateCaptures(_Count)))
        {
            std::_Xbad_alloc();
        }
    }
    return captures;
}
}   // namespace ns_std_allocator_allocate_lambda_caa16e10

// @f4 0x14283a070  VC/xmemory0:590
namespace ns_std_allocator_allocate_lambda_cc5f5a55 {
// std_allocator_allocate_lambda_cc5f5a55: allocates room for a_count 40-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator {
    Item* std_allocator_allocate_lambda_cc5f5a55(size_t a_count);
};

Item* Allocator::std_allocator_allocate_lambda_cc5f5a55(size_t _Count)
{
    void* block = 0;
    if (_Count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < _Count ||
               (block = HeapAllocate(_Count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_allocator_allocate_lambda_cc5f5a55

// @f4 0x14283a0e0  VC/xmemory0:590
namespace ns_std_allocator_allocate_lambda_fc0b1edd {
// std_allocator_allocate_lambda_fc0b1edd: allocates room for a_count 16-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator {
    Item* std_allocator_allocate_lambda_fc0b1edd(size_t a_count);
};

Item* Allocator::std_allocator_allocate_lambda_fc0b1edd(size_t _Count)
{
    void* block = 0;
    if (_Count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < _Count ||
               (block = HeapAllocate(_Count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_allocator_allocate_lambda_fc0b1edd

// @f4 0x14283a170  VC/xmemory0:585
namespace ns_std_allocator_deallocate_lambda_0130c5f5 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_lambda_0130c5f5(void*, void* _Ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Ptr, false);
}
}   // namespace ns_std_allocator_deallocate_lambda_0130c5f5

// @f4 0x14283a1b0  VC/xmemory0:585
namespace ns_std_allocator_deallocate_lambda_0f372fe2 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_lambda_0f372fe2(void*, void* _Ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Ptr, false);
}
}   // namespace ns_std_allocator_deallocate_lambda_0f372fe2

// @f4 0x14283a1f0  VC/xmemory0:585
namespace ns_std_allocator_deallocate_lambda_2e935399 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_lambda_2e935399(void*, void* _Ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Ptr, false);
}
}   // namespace ns_std_allocator_deallocate_lambda_2e935399

// @f4 0x14283a230  VC/xmemory0:585
namespace ns_std_allocator_deallocate_lambda_2f6d6b02 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_lambda_2f6d6b02(void*, void* _Ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Ptr, false);
}
}   // namespace ns_std_allocator_deallocate_lambda_2f6d6b02

// @f4 0x14283a270  VC/xmemory0:585
namespace ns_std_allocator_deallocate_lambda_8e243b3f {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_lambda_8e243b3f(void*, void* _Ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Ptr, false);
}
}   // namespace ns_std_allocator_deallocate_lambda_8e243b3f

// @f4 0x14283a2b0  VC/xmemory0:585
namespace ns_std_allocator_deallocate_lambda_caa16e10 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_lambda_caa16e10(void*, void* _Ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Ptr, false);
}
}   // namespace ns_std_allocator_deallocate_lambda_caa16e10

// @f4 0x14283a2f0  VC/xmemory0:585
namespace ns_std_allocator_deallocate_lambda_cc5f5a55 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_lambda_cc5f5a55(void*, void* _Ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Ptr, false);
}
}   // namespace ns_std_allocator_deallocate_lambda_cc5f5a55

// @f4 0x14283a330  VC/xmemory0:585
namespace ns_std_allocator_deallocate_lambda_fc0b1edd {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_lambda_fc0b1edd(void*, void* _Ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Ptr, false);
}
}   // namespace ns_std_allocator_deallocate_lambda_fc0b1edd

// @f4 0x142b4bd90  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_DebrisInstanceGroup {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_DebrisInstanceGroup();

void init_BSResource_StreamerTraits_MaxKeyValue_DebrisInstanceGroup()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_DebrisInstanceGroup);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_DebrisInstanceGroup

// @f4 0x142b4bda0  bsshader/DebrisInstanceGroup.cpp:58
namespace ns_init_NVFlex_DebrisInstanceGroup_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NVFlex_DebrisInstanceGroup_ms_RTTI;
extern TypeInfo NVFlex_DebrisInstanceDataOwner_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the DebrisInstanceGroup type by name.  src: STRING "DebrisInstanceGroup"
void init_NVFlex_DebrisInstanceGroup_ms_RTTI()
{
    NiRTTI_ctor(&NVFlex_DebrisInstanceGroup_ms_RTTI, "DebrisInstanceGroup", &NVFlex_DebrisInstanceDataOwner_ms_RTTI);
}
}   // namespace ns_init_NVFlex_DebrisInstanceGroup_ms_RTTI

// @f4 0x142c09480
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_DebrisInstanceGroup {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_DebrisInstanceGroup()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_DebrisInstanceGroup
