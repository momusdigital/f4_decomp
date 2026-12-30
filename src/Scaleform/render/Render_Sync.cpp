// Functions of Scaleform/render/Render_Sync in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <atomic>
#include <math.h>
#include "shared/Pointer.h"
#include "shared/TargetStruct.h"
#include "shared/TwoPointers.h"

// @f4 0x1423265a0  Scaleform/kernel/sf_array.h:430
extern "C" TargetStruct* Scaleform_ArrayBase_ctor_Fence(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;

    return self;
}

// @f4 0x1423265c0  Scaleform/kernel/sf_array.h:61
Pointer* Scaleform_ArrayConstPolicy_128_64_1_ctor(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}

// @f4 0x1423265d0  Scaleform/kernel/sf_array.h:219
extern "C" TargetStruct* Scaleform_ArrayData_ctor_Fence(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;

    return self;
}

// @f4 0x1423265f0  Scaleform/kernel/sf_array.h:88
extern "C" TargetStruct* Scaleform_ArrayDataBase_ctor_Ptr(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;

    return self;
}

// @f4 0x142326610  Scaleform/kernel/sf_array.h:873
extern "C" TargetStruct* Scaleform_ArrayLH_ctor_Fence(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;

    return self;
}

// @f4 0x142326630  Scaleform/kernel/SF_RefCount.h:387
void* Scaleform_Ptr_Scaleform_Render_Fence_ctor_Render_Sync(void** self, void* value) { *self = value; return self; }

// @f4 0x142326640  Scaleform/kernel/SF_RefCount.h:402
struct Scaleform_Ptr_Scaleform_Render_Fence_ctor_Render_Sync_2_Object
{
    uint64_t unk00;
    uint16_t refCount; // 0x08
};

// Reasoned: a counted pointer (16-bit count); the copy constructor.
struct Scaleform_Ptr_Scaleform_Render_Fence_ctor_Render_Sync_2_Ptr
{
    Scaleform_Ptr_Scaleform_Render_Fence_ctor_Render_Sync_2_Ptr* Scaleform_Ptr_Scaleform_Render_Fence_ctor_Render_Sync_2(const Scaleform_Ptr_Scaleform_Render_Fence_ctor_Render_Sync_2_Ptr& other);
    Scaleform_Ptr_Scaleform_Render_Fence_ctor_Render_Sync_2_Object* object;
};

Scaleform_Ptr_Scaleform_Render_Fence_ctor_Render_Sync_2_Ptr* Scaleform_Ptr_Scaleform_Render_Fence_ctor_Render_Sync_2_Ptr::Scaleform_Ptr_Scaleform_Render_Fence_ctor_Render_Sync_2(const Scaleform_Ptr_Scaleform_Render_Fence_ctor_Render_Sync_2_Ptr& other)
{
    if (other.object)
        ++other.object->refCount;
    object = other.object;
    return this;
}

// @f4 0x142326660  Scaleform/render/Render_Sync.h:128
namespace ns_Scaleform_Render_Fence_ctor {
struct Fence
{
	unsigned __int64 u0;
	unsigned short u8;
	unsigned char ua;
};


Fence* Scaleform_Render_Fence_ctor(Fence* apThis)
{
	apThis->u0 = 0;
	apThis->ua = 0;
	apThis->u8 = 1;
	return apThis;
}
}   // namespace ns_Scaleform_Render_Fence_ctor

// @f4 0x142326680  Scaleform/render/Render_Sync.h:158
// src: REASONED initializes the selected object fields to their observed default values.
uint8_t* InitializeFields0And8And10And18And20And28And30And38(uint8_t* fields) {
    *reinterpret_cast<uint64_t*>(fields + 0) = 0;
    *reinterpret_cast<uint64_t*>(fields + 8) = 0;
    *reinterpret_cast<uint64_t*>(fields + 16) = 0;
    fields[24] = 0;
    *reinterpret_cast<uint64_t*>(fields + 32) = 0;
    *reinterpret_cast<uint64_t*>(fields + 40) = 0;
    *reinterpret_cast<uint64_t*>(fields + 48) = 0;
    *reinterpret_cast<uint64_t*>(fields + 56) = 0;
    return fields;
}

// @f4 0x1423266b0  Scaleform/render/Render_Sync.cpp:30
namespace ns_Scaleform_Render_FenceImpl_ctor_RenderSync {
struct FenceImpl
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" FenceImpl* Scaleform_Render_FenceImpl_ctor_RenderSync(FenceImpl* self, void* ctx, void* parent, uint64_t apiHandle, void* id)
{
    self->unk00 = reinterpret_cast<uint64_t>(ctx);
    self->unk08 = reinterpret_cast<uint64_t>(parent);
    self->unk10 = apiHandle;
    self->unk18 = reinterpret_cast<uint64_t>(id);

    return self;
}
}   // namespace ns_Scaleform_Render_FenceImpl_ctor_RenderSync

// @f4 0x1423266d0  Scaleform/render/Render_Sync.cpp:25
namespace ns_Scaleform_Render_FenceImpl_ctor_Render_Sync {
struct FenceImpl
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" FenceImpl* Scaleform_Render_FenceImpl_ctor_Render_Sync(FenceImpl* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;
    self->unk18 = 0;

    return self;
}
}   // namespace ns_Scaleform_Render_FenceImpl_ctor_Render_Sync

// @f4 0x1423266f0  Scaleform/kernel/sf_array.h:647
TwoPointers* Scaleform_ArrayBase_Iterator_ctor(TwoPointers* ptr, void* first, void* second)
{
    ptr->first = first;
    ptr->second = second;
    return ptr;
}

// @f4 0x142326700
namespace ns_Scaleform_ArrayBase_dtor_Fence {
struct MemoryHeap
{
	virtual void F0();
	virtual void CreateArena();
	virtual void DestroyArena();
	virtual void ArenaIsEmpty();
	virtual void CreateHeap();
	virtual void SetLimitHandler();
	virtual void SetLimit();
	virtual void AddRef();
	virtual void Release();
	virtual void F9();
	virtual void F10();
	virtual void Realloc();
	virtual void Free(void* apArg);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_ConstructorMov_DestructArray_Fence(void* apA, void* apB);

void Scaleform_ArrayBase_dtor_Fence(void** apThis)
{
	Scaleform_ConstructorMov_DestructArray_Fence(apThis[0], apThis[1]);
	Scaleform_Memory_pGlobalHeap->Free(apThis[0]);
}
}   // namespace ns_Scaleform_ArrayBase_dtor_Fence

// @f4 0x142326730
namespace ns_Scaleform_ArrayData_dtor_Fence {
struct MemoryHeap
{
	virtual void F0();
	virtual void CreateArena();
	virtual void DestroyArena();
	virtual void ArenaIsEmpty();
	virtual void CreateHeap();
	virtual void SetLimitHandler();
	virtual void SetLimit();
	virtual void AddRef();
	virtual void Release();
	virtual void F9();
	virtual void F10();
	virtual void Realloc();
	virtual void Free(void* apArg);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_ConstructorMov_DestructArray_Fence(void* apA, void* apB);

void Scaleform_ArrayData_dtor_Fence(void** apThis)
{
	Scaleform_ConstructorMov_DestructArray_Fence(apThis[0], apThis[1]);
	Scaleform_Memory_pGlobalHeap->Free(apThis[0]);
}
}   // namespace ns_Scaleform_ArrayData_dtor_Fence

// @f4 0x142326760  Scaleform/kernel/sf_array.h:94
namespace ns_Scaleform_ArrayDataBase_dtor_Fence {
struct MemoryHeap
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual void F5();
	virtual void F6();
	virtual void F7();
	virtual void F8();
	virtual void F9();
	virtual void F10();
	virtual void F11();
	virtual void F12(void* apArg);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_ConstructorMov_DestructArray_Fence(void* apA, void* apB);

void Scaleform_ArrayDataBase_dtor_Fence(void** apThis)
{
	Scaleform_ConstructorMov_DestructArray_Fence(apThis[0], apThis[1]);
	Scaleform_Memory_pGlobalHeap->F12(apThis[0]);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_Fence

// @f4 0x142326790
namespace ns_Scaleform_ArrayLH_dtor_Fence {
struct MemoryHeap
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual void F5();
	virtual void F6();
	virtual void F7();
	virtual void F8();
	virtual void F9();
	virtual void F10();
	virtual void F11();
	virtual void F12(void* apArg);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_ConstructorMov_DestructArray_Fence(void* apA, void* apB);

void Scaleform_ArrayLH_dtor_Fence(void** apThis)
{
	Scaleform_ConstructorMov_DestructArray_Fence(apThis[0], apThis[1]);
	Scaleform_Memory_pGlobalHeap->F12(apThis[0]);
}
}   // namespace ns_Scaleform_ArrayLH_dtor_Fence

// @f4 0x1423267c0  Scaleform/render/Render_Sync.cpp:84
namespace ns_Scaleform_Render_FenceFrame_dtor {
struct Allocator;

struct Node
{
    Node* unk00;
    uint8_t unk08[0x8];
    void* unk10;
    uint8_t unk18[0x28];
    void (*unk40)(void* self, void* arg);
    uint8_t unk48[0x18];
    Node* unk60;
    uint8_t unk68[0x20];
    void* unk88;
};

struct Fence
{
    Node* unk00;
    uint16_t refCount;
    uint8_t flag;
};

struct FenceArray
{
    Fence** data;
    int64_t count;
    uint64_t capacity;
};

struct FenceFrame
{
    uint8_t unk00[0x10];
    Node* context;
    uint8_t unk18[0x8];
    FenceArray fences;
    Fence* frameEndFence;
};

struct Object
{
    FenceArray* array;
    int64_t index;
};

struct MemoryHeap
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* data);
};

extern Allocator* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayDataBase_ResizeNoConstruct_Fence(void* self, void* source, uint64_t newSize);
void Scaleform_ConstructorMov_DestructArray_Fence(Fence** data, uint64_t count);

static inline Object makeIterator(FenceArray* array)
{
    Object result;
    result.index = 0;
    result.array = array;
    return result;
}

void Scaleform_Render_FenceFrame_dtor(FenceFrame* frame)
{
    FenceArray* fences = &frame->fences;
    Object item = makeIterator(fences);

    while (item.array != fences || item.index != fences->count)
    {
        if (item.array->data[item.index]->flag != 0)
        {
            item.array->data[item.index]->flag = 0;
            frame->context->unk00->unk40(frame->context,
                item.array->data[item.index]->unk00->unk10);
            Node* released = item.array->data[item.index]->unk00;
            Node* ctx2 = frame->context;
            released->unk00 = ctx2->unk60;
            ctx2->unk60 = released;
            item.array->data[item.index]->unk00 = frame->context;
        }
        if (item.index >= item.array->count)
            continue;
        ++item.index;
    }

    Scaleform_ArrayDataBase_ResizeNoConstruct_Fence(fences, fences, 0);

    Fence* endFence = frame->frameEndFence;
    if (endFence != 0)
    {
        if (--endFence->refCount == 0)
        {
            if (endFence->flag != 0)
            {
                Node* manager = endFence->unk00->unk00;
                manager->unk40(endFence->unk00, endFence->unk00->unk10);
                Node* oldHead = (&manager->unk60)[0];
                Node* nodeAfter = (&endFence->unk00)[0];
                nodeAfter->unk00 = oldHead;
                manager->unk60 = nodeAfter;
                endFence->unk00 = (Node*)(&manager->unk88)[0];
                manager->unk88 = endFence;
            }
            else
            {
                Node* node = endFence->unk00;
                endFence->unk00 = (Node*)node->unk88;
                node->unk88 = endFence;
            }
        }
    }
    frame->frameEndFence = 0;

    Scaleform_ConstructorMov_DestructArray_Fence(fences->data, fences->count);
    MemoryHeap* recycler = (*reinterpret_cast<MemoryHeap**>(&Scaleform_Memory_pGlobalHeap));
    return recycler->unk60(fences->data);
}
}   // namespace ns_Scaleform_Render_FenceFrame_dtor

// @f4 0x142326900  Scaleform/render/Render_Sync.cpp:105
namespace ns_Scaleform_Render_RenderSync_dtor {
struct MemoryHeap {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* block);
};

struct NodeA {
    uint8_t unk00[0x7f0];
    NodeA* next;
};

struct NodeB {
    uint8_t unk00[0xfe0];
    NodeB* next;
};

struct NodeC {
    uint8_t unk00[0x1fc0];
    NodeC* next;
};

struct RenderSync {
    const void* vtable;               // 0x00
    uint8_t unk08[0x18];
    NodeC* listC;           // 0x20
    uint8_t unk28[0x20];
    NodeB* listB;           // 0x48
    uint8_t unk50[0x20];
    NodeA* listA;           // 0x70
};

extern const void* Scaleform_Render_RenderSync_vftable;
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_Render_RenderSync_ReleaseOutstandingFrames(RenderSync* object);
void Scaleform_RefCountImplCore_dtor(RenderSync* object);

void Scaleform_Render_RenderSync_dtor(RenderSync* object)
{
    object->vtable = &Scaleform_Render_RenderSync_vftable;
    Scaleform_Render_RenderSync_ReleaseOutstandingFrames(object);
    NodeA* nodeA = object->listA;
    while (nodeA != 0) {
        NodeA* next = nodeA->next;
        Scaleform_Memory_pGlobalHeap->unk60(nodeA);
        nodeA = next;
    }
    NodeB* nodeB = object->listB;
    while (nodeB != 0) {
        NodeB* next = nodeB->next;
        Scaleform_Memory_pGlobalHeap->unk60(nodeB);
        nodeB = next;
    }
    NodeC* nodeC = object->listC;
    while (nodeC != 0) {
        NodeC* next = nodeC->next;
        Scaleform_Memory_pGlobalHeap->unk60(nodeC);
        nodeC = next;
    }
    Scaleform_RefCountImplCore_dtor(object);
}
}   // namespace ns_Scaleform_Render_RenderSync_dtor

// @f4 0x142326a20  Scaleform/render/Render_Sync.cpp:55
// Reasoned: orders two entries by the 64-bit key at 0x18 (greater first).
struct Scaleform_Render_FenceImpl_operator_gt_Entry
{
    bool Scaleform_Render_FenceImpl_operator_gt(const Scaleform_Render_FenceImpl_operator_gt_Entry* other) const;

    uint8_t  unk00[0x18];
    uint64_t key; // 0x18
};

bool Scaleform_Render_FenceImpl_operator_gt_Entry::Scaleform_Render_FenceImpl_operator_gt(const Scaleform_Render_FenceImpl_operator_gt_Entry* other) const
{
    return key > other->key;
}

// @f4 0x142326a30
namespace ns_Scaleform_Ptr_Scaleform_Render_Fence_scalar_deleting_dtor {
extern "C" void Scaleform_Render_Fence_Release(void* ptr);
extern "C" void operator_delete_BGSAIWorldLocation(void* ptr);

struct Cls {
    void* unk00;
};

extern "C" Cls* Scaleform_Ptr_Scaleform_Render_Fence_scalar_deleting_dtor(Cls* self, uint32_t flags)
{
    if (self->unk00 != nullptr) {
        Scaleform_Render_Fence_Release(self->unk00);
    }
    if ((flags & 1) != 0) {
        operator_delete_BGSAIWorldLocation(self);
    }
    return self;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_Fence_scalar_deleting_dtor

// @f4 0x142326a70
namespace ns_Scaleform_Render_FenceFrame_scalar_deleting_dtor {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_Render_FenceFrame_dtor(void* apThis);

void* Scaleform_Render_FenceFrame_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_Render_FenceFrame_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_Render_FenceFrame_scalar_deleting_dtor

// @f4 0x142326ab0  Scaleform/kernel/sf_listalloc.h:122
uint64_t Scaleform_ListAllocBase_allocate_Fence();

void Scaleform_ListAllocBase_Alloc_Fence()
{
    const uint64_t callResult1 = Scaleform_ListAllocBase_allocate_Fence();
    if (callResult1 == 0) {
        return;
    }
    *reinterpret_cast<uint64_t*>(callResult1) = 0;
    *reinterpret_cast<uint8_t*>(callResult1 + 0xa) = 0;
    *reinterpret_cast<uint16_t*>(callResult1 + 0x8) = static_cast<uint16_t>(1);
    return;
}

// @f4 0x142326ae0  Scaleform/kernel/sf_listalloc.h:122
extern "C" void* Scaleform_ListAllocBase_allocate_FenceFrame();

extern "C" void* Scaleform_ListAllocBase_Alloc_FenceFrame()
{
    void* result = Scaleform_ListAllocBase_allocate_FenceFrame();
    if (result != nullptr) {
        uint8_t* p = static_cast<uint8_t*>(result);
        *reinterpret_cast<uint64_t*>(p + 0x00) = 0;
        *reinterpret_cast<uint64_t*>(p + 0x08) = 0;
        *reinterpret_cast<uint64_t*>(p + 0x10) = 0;
        *(p + 0x18) = 0;
        *reinterpret_cast<uint64_t*>(p + 0x20) = 0;
        *reinterpret_cast<uint64_t*>(p + 0x28) = 0;
        *reinterpret_cast<uint64_t*>(p + 0x30) = 0;
        *reinterpret_cast<uint64_t*>(p + 0x38) = 0;
    }
    return result;
}

// @f4 0x142326b40  Scaleform/render/Render_Sync.cpp:110
namespace ns_Scaleform_Render_RenderSync_BeginFrame {
// src: PC_PDB_2019 0x142326b40
// Scaleform::Render::RenderSync::BeginFrame

extern bool warned_Render_Sync;

namespace Scaleform
{
    template <class T, int S>
    struct AllocatorLH;

    namespace Render
    {
        class RenderSync;
    }

    template <class T, int N, class A>
    class ListAllocBase
    {
    private:
        friend class Scaleform::Render::RenderSync;
        T* allocate();
        uint8_t m_Unk[0x80];
    };
}

namespace Scaleform
{
namespace Render
{
    class FenceFrame
    {
    public:
        FenceFrame* pNext;        // +0x00
        FenceFrame** pPrev;       // +0x08
        RenderSync* pOwner;       // +0x10
        bool bInUse;              // +0x18
        uint64_t uiFrameId;       // +0x20
        uint64_t uiFenceValue;    // +0x28
        uint64_t uiSyncValue;     // +0x30
        uint64_t uiMarker;        // +0x38
    };

    template <class T>
    class List
    {
    public:
        List() : pFirst(0) {}

        void Insert(T* p)
        {
            p->pNext = pFirst;
            p->pPrev = &pFirst;
            pFirst->pPrev = &p->pNext;
            pFirst = p;
        }

    private:
        T* pFirst;
    };

    class RenderSync
    {
    public:
        virtual void BeginFrame();

    private:
        void* m_pUnk08;                                                              // +0x08
        List<FenceFrame> m_FenceList;                                                // +0x10
        void* m_pUnk18;                                                              // +0x18
        ListAllocBase<FenceFrame, 127, AllocatorLH<FenceFrame, 2> > m_FenceAllocator; // +0x20
        uint32_t m_FenceCount;                                                       // +0xa0
        bool m_bInFrame;                                                             // +0xa4
    };

    void RenderSync::BeginFrame()
    {
        m_bInFrame = true;

        FenceFrame* pFrame = m_FenceAllocator.allocate();
        if (pFrame)
        {
            pFrame->pNext = 0;
            pFrame->pPrev = 0;
            pFrame->pOwner = 0;
            pFrame->bInUse = false;
            pFrame->uiFrameId = 0;
            pFrame->uiFenceValue = 0;
            pFrame->uiSyncValue = 0;
            pFrame->uiMarker = 0;
        }

        pFrame->pOwner = this;

        m_FenceList.Insert(pFrame);

        ++m_FenceCount;

        if (!warned_Render_Sync)
            warned_Render_Sync = m_FenceCount >= 100;
    }
}
}
}   // namespace ns_Scaleform_Render_RenderSync_BeginFrame

// @f4 0x142326cd0  Scaleform/kernel/sf_allocator.h:365
namespace ns_Scaleform_ConstructorMov_DestructArray_Fence {
namespace Scaleform
{

template <class T>
class Ptr
{
public:
    T* pObject;
};

namespace Render
{

class RenderSync;
class FenceImpl;

// Pool of recycled objects: the empty list is threaded through the first field
// of the freed objects themselves.
template <class T>
class ListAllocLH
{
public:
    T* pFirstEmpty; // 0x00

    void Free(T* pNode)
    {
        *reinterpret_cast<T**>(pNode) = pFirstEmpty;
        pFirstEmpty = pNode;
    }
};

// A fence handed to the GPU. It holds a reference count and, once the render
// context has recorded it, the implementation object that tracks its progress.
class Fence
{
public:
    FenceImpl* Data;         // 0x00
    unsigned short RefCount; // 0x08
    unsigned char HasData;   // 0x0A
};

class FenceImpl
{
public:
    RenderSync* RSContext;         // 0x00
    void* field08;                 // 0x08
    unsigned __int64 APIHandle;    // 0x10
    char pad18[0x70];              // 0x18
    ListAllocLH<Fence> FenceAlloc; // 0x88
};

// The render context's per-frame state; only the allocator pieces touched by
// the fence teardown are named.
class RenderSync
{
public:
    char pad00[0x40];                                     // 0x00
    void (*FreeFenceFrame)(FenceImpl*, unsigned __int64); // 0x40
    char pad48[0x18];                                     // 0x48
    ListAllocLH<FenceImpl> FenceImplAlloc;                // 0x60
    char pad68[0x20];                                     // 0x68
    ListAllocLH<Fence> FenceAlloc;                        // 0x88
};

}

template <class T>
class ConstructorMov
{
public:
    static void DestructArray(T* p, unsigned __int64 count);
};

}

// src: PC_PDB_2019 0x142326cd0
void Scaleform::ConstructorMov<Scaleform::Ptr<Scaleform::Render::Fence> >::DestructArray(
    Scaleform::Ptr<Scaleform::Render::Fence>* p, unsigned __int64 count)
{
    using namespace Scaleform;
    using namespace Scaleform::Render;

    Ptr<Fence>* pCur = p + count - 1;
    while (count != 0)
    {
        Fence* pFence = pCur->pObject;
        if (pFence != 0 && --pFence->RefCount == 0)
        {
            FenceImpl* pImpl = pFence->Data;
            if (pFence->HasData != 0)
            {
                RenderSync* pContext = pImpl->RSContext;
                pContext->FreeFenceFrame(pImpl, pImpl->APIHandle);
                pContext->FenceImplAlloc.Free(pFence->Data);
                pContext->FenceAlloc.Free(pFence);
            }
            else
            {
                pImpl->FenceAlloc.Free(pFence);
            }
        }
        --pCur;
        --count;
    }
}
}   // namespace ns_Scaleform_ConstructorMov_DestructArray_Fence

// @f4 0x142326d90  Scaleform/render/Render_Sync.cpp:125
namespace ns_Scaleform_Render_RenderSync_EndFrame {
namespace Scaleform
{
namespace Render
{

class RenderSync;
struct FenceFrame;
struct FenceImpl;

enum FenceType
{
    FenceType_Vertex = 0,
    FenceType_Fragment = 1
};

// src: PDB 1.10.155
struct FenceImpl
{
    RenderSync* RSContext;      // 0x00
    FenceFrame* Parent;         // 0x08
    unsigned __int64 APIHandle; // 0x10
    unsigned __int64 FenceID;   // 0x18
};

// src: PDB 1.10.155
struct Fence
{
    union
    {
        FenceImpl* Data;
        RenderSync* RSContext;
    };
    unsigned short RefCount;    // 0x08
    unsigned char HasData;      // 0x0a
};

template <class T>
struct Ptr
{
    T* pObject;
};

template <class T>
struct ListNode
{
    T* pPrev;
    T* pNext;
};

template <class T>
struct List
{
    ListNode<T> Root;
};

template <class T>
struct ArrayLH
{
    T* Data;
    unsigned __int64 Size;
    unsigned __int64 Capacity;
};

struct AllocNode
{
    AllocNode* pNext;
};

// src: PDB 1.10.155
template <class T, int N>
struct ListAllocLH
{
    void* FirstPage;                // 0x00
    void* LastPage;                 // 0x08
    unsigned int NumElementsInPage; // 0x10
    unsigned int Unused14;          // 0x14
    AllocNode* FirstEmptySlot;      // 0x18
    void* pHeapOrPtr;               // 0x20

    void Free(AllocNode* p)
    {
        p->pNext = FirstEmptySlot;
        FirstEmptySlot = p;
    }
};

// src: PDB 1.10.155
struct FenceFrame : ListNode<FenceFrame>
{
    RenderSync* RSContext;          // 0x10
    bool WrappedAround;             // 0x18
    ArrayLH<Ptr<Fence> > Fences;    // 0x20
    Ptr<Fence> FrameEndFence;       // 0x38
};

// src: PDB 1.10.155
class RenderSync
{
public:
    virtual void dtr_RefCountImplCore();
    virtual void BeginFrame();
    virtual bool EndFrame();
    virtual void KickOffFences(FenceType fenceType);
    virtual bool IsPending(FenceType fenceType, unsigned __int64 apiHandle, const FenceFrame* pFrame);
    virtual void WaitFence(FenceType fenceType, unsigned __int64 apiHandle, const FenceFrame* pFrame);
    virtual unsigned __int64 SetFence();
    virtual bool CheckWraparound(unsigned __int64 apiHandle);

    int RefCount;                              // 0x08
    List<FenceFrame> FenceFrames;              // 0x10
    ListAllocLH<FenceFrame, 127> FenceFrameAlloc;  // 0x20
    ListAllocLH<FenceImpl, 127> FenceImplAlloc;    // 0x48
    ListAllocLH<Fence, 127> FenceAlloc;            // 0x70
    unsigned __int64 NextFenceID;              // 0x98
    unsigned int OutstandingFrames;            // 0xa0
    bool WithinFrame;                          // 0xa4
};

} // namespace Render
} // namespace Scaleform

extern "C" Scaleform::Render::Fence* Scaleform_Render_RenderSync_InsertFence(Scaleform::Render::RenderSync* pSync);
extern "C" void Scaleform_Render_Fence_Release(Scaleform::Render::Fence* pFence);
extern "C" void Scaleform_Render_FenceFrame_dtor(Scaleform::Render::FenceFrame* pFrame);

// src: PDB 1.10.155  Scaleform::Render::RenderSync::EndFrame
bool Scaleform::Render::RenderSync::EndFrame()
{
    using namespace Scaleform::Render;

    List<FenceFrame>* pFenceFrames = &this->FenceFrames;
    if (pFenceFrames->Root.pNext == (FenceFrame*)pFenceFrames)
        return false;

    FenceFrame* pPrev = pFenceFrames->Root.pPrev;
    Fence* inserted = Scaleform_Render_RenderSync_InsertFence(this);
    if (inserted != nullptr)
        ++inserted->RefCount;
    if (pPrev->FrameEndFence.pObject != nullptr)
        Scaleform_Render_Fence_Release(pPrev->FrameEndFence.pObject);
    pPrev->FrameEndFence.pObject = inserted;

    Fence* pLastEnd = pFenceFrames->Root.pPrev->FrameEndFence.pObject;
    FenceImpl* pLastData = pLastEnd->HasData ? pLastEnd->Data : nullptr;
    bool wrapped = this->CheckWraparound(pLastData->APIHandle);

    FenceFrame* pNext = this->FenceFrames.Root.pNext;
    if (pNext != pFenceFrames->Root.pPrev)
    {
        do
        {
            Fence* pFence = pNext->FrameEndFence.pObject;
            if (pFence == nullptr)
                break;
            if (pFence->HasData)
            {
                FenceImpl* pImpl = pFence->Data;
                if (pImpl != nullptr && pImpl->Parent != nullptr
                    && pImpl->RSContext->IsPending(FenceType_Fragment, pImpl->APIHandle, pImpl->Parent))
                    break;
            }
            FenceFrame* pLoopNext = pNext->pNext;
            pNext->pPrev->pNext = pLoopNext;
            pNext->pNext->pPrev = pNext->pPrev;
            pNext->pPrev = (FenceFrame*)-1;
            pNext->pNext = (FenceFrame*)-1;
            Scaleform_Render_FenceFrame_dtor(pNext);
            this->FenceFrameAlloc.Free((Scaleform::Render::AllocNode*)pNext);
            --this->OutstandingFrames;
            pNext = pLoopNext;
        }
        while (pNext != pFenceFrames->Root.pPrev);
    }

    if (wrapped)
    {
        for (FenceFrame* pFrame = this->FenceFrames.Root.pNext; pFrame != (FenceFrame*)pFenceFrames; pFrame = pFrame->pNext)
            pFrame->WrappedAround = true;
    }
    this->WithinFrame = false;
    return true;
}
}   // namespace ns_Scaleform_Render_RenderSync_EndFrame

// @f4 0x142326f00  Scaleform/kernel/sf_listalloc.h:144
uint64_t Scaleform_Render_FenceFrame_dtor(uint64_t);

uint64_t Scaleform_ListAllocBase_Free(uint64_t self, uint64_t element)
{
    Scaleform_Render_FenceFrame_dtor(element);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self + 0x18);
    *reinterpret_cast<uint64_t*>(element) = value2;
    *reinterpret_cast<uint64_t*>(self + 0x18) = element;
    return value2;
}

// @f4 0x1423270f0  Scaleform/render/Render_Sync.cpp:34
class Scaleform_Render_FenceImpl_IsPending_Target
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual bool Handle(void* value, void* extra, void* active); // 0x20
};

// Reasoned: forwards a value (with the extra at 0x10) to the target at 0x00 while active (0x08).
struct Scaleform_Render_FenceImpl_IsPending_Owner
{
    bool Scaleform_Render_FenceImpl_IsPending(void* value);

    Scaleform_Render_FenceImpl_IsPending_Target* target; // 0x00
    void*                 active; // 0x08
    void*                 extra;  // 0x10
};

bool Scaleform_Render_FenceImpl_IsPending_Owner::Scaleform_Render_FenceImpl_IsPending(void* value)
{
    if (!active)
        return false;
    return target->Handle(value, extra, active);
}

// @f4 0x142327110  Scaleform/kernel/sf_array.h:66
// Always true (a trivial override).
bool Scaleform_ArrayConstPolicy_128_64_1_NeverShrinking()
{
    return true;
}

// @f4 0x142327120  Scaleform/kernel/sf_array.h:503
namespace ns_Scaleform_ArrayBase_PushBack_Fence {
extern "C" void Scaleform_ArrayDataBase_ResizeNoConstruct_Fence(void* self, void* a, uint64_t count);

struct Cls {
    void** data;
    uint64_t size;
};

extern "C" void Scaleform_ArrayBase_PushBack_Fence(Cls* self, void** val)
{
    Scaleform_ArrayDataBase_ResizeNoConstruct_Fence(self, self, self->size + 1);
    void** slot = self->data + (self->size - 1);
    if (slot != nullptr) {
        void* p = *val;
        if (p != nullptr) {
            ++*reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(p) + 8);
        }
        *slot = *val;
    }
}
}   // namespace ns_Scaleform_ArrayBase_PushBack_Fence

// @f4 0x142327170  Scaleform/kernel/sf_array.h:242
namespace ns_Scaleform_ArrayData_PushBack_Fence {
extern "C" void Scaleform_ArrayDataBase_ResizeNoConstruct_Fence(void* self, void* a, uint64_t count);

struct Cls {
    void** data;
    uint64_t size;
};

extern "C" void Scaleform_ArrayData_PushBack_Fence(Cls* self, void** val)
{
    Scaleform_ArrayDataBase_ResizeNoConstruct_Fence(self, self, self->size + 1);
    void** slot = self->data + (self->size - 1);
    if (slot != nullptr) {
        void* p = *val;
        if (p != nullptr) {
            ++*reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(p) + 8);
        }
        *slot = *val;
    }
}
}   // namespace ns_Scaleform_ArrayData_PushBack_Fence

// @f4 0x1423271e0  Scaleform/render/Render_Sync.cpp:62
namespace ns_Scaleform_Render_Fence_Release {
// src: PC_PDB_2019 0x1423271e0

namespace Scaleform {
namespace Render {

class FenceImpl;
class RenderSync;

class Fence
{
public:
    union {
        FenceImpl* Data;
        RenderSync* RSContext;
    };
    unsigned short RefCount;
    unsigned char HasData;

    void Release();
};

class FenceImpl
{
public:
    RenderSync* RSContext;
    void* Parent;
    unsigned __int64 APIHandle;
    unsigned __int64 Id;
};

template<class T>
class ListAlloc
{
public:
    char pad[0x18];
    T* pFree;
    char pad2[8];

    void Free(T* p)
    {
        *(void**)p = pFree;
        pFree = p;
    }
};

class RenderSync
{
public:
    char pad1[0x40];
    void (*ReleaseFence)(FenceImpl* data, unsigned __int64 apiHandle); // 0x40
    ListAlloc<FenceImpl> FenceImplAlloc; // 0x48 (pFree at 0x60)
    ListAlloc<Fence>     FenceAlloc;     // 0x70 (pFree at 0x88)
};

void Fence::Release()
{
    if (--RefCount == 0)
    {
        if (HasData)
        {
            FenceImpl* data = Data;
            RenderSync* rs = data->RSContext;
            rs->ReleaseFence(data, data->APIHandle);

            rs->FenceImplAlloc.Free(Data);
            rs->FenceAlloc.Free(this);
        }
        else
        {
            RenderSync* rs = RSContext;
            rs->FenceAlloc.Free(this);
        }
    }
}

}
}
}   // namespace ns_Scaleform_Render_Fence_Release

// @f4 0x142327250  Scaleform/render/Render_Sync.cpp:178
namespace ns_Scaleform_Render_RenderSync_ReleaseOutstandingFrames {
struct ListNode {
    ListNode* prev;
    ListNode* next;
};

struct RenderSync {
    uint8_t unk00[0x10];
    ListNode FenceFrames;
    uint8_t unk20[0x18];
    ListNode* FenceFrameAlloc_FirstEmptySlot;
    uint8_t unk40[0x60];
    int32_t OutstandingFrames;
    void ReleaseOutstandingFrames();
};

void Scaleform_Render_FenceFrame_dtor(ListNode* node);

void RenderSync::ReleaseOutstandingFrames()
{
    ListNode* sentinel = &FenceFrames;
    ListNode* node = FenceFrames.next;

    while (node != sentinel)
    {
        ListNode* following = node->next;
        node->prev->next = node->next;
        node->next->prev = node->prev;

        node->prev = (ListNode*)(intptr_t)-1;
        node->next = (ListNode*)(intptr_t)-1;

        Scaleform_Render_FenceFrame_dtor(node);

        ListNode** freeSlot = &FenceFrameAlloc_FirstEmptySlot;
        node->prev = *freeSlot;
        *freeSlot = node;
        --OutstandingFrames;

        node = following;
    }
}
}   // namespace ns_Scaleform_Render_RenderSync_ReleaseOutstandingFrames

// @f4 0x142327310  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_Fence {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

template <int MinCapacity, int Granularity, bool NeverShrink>
struct ArrayConstPolicy
{
    UPInt GetMinCapacity() const { return MinCapacity; }
    UPInt GetGranularity() const { return Granularity; }
    bool NeverShrinking() const { return NeverShrink; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}

namespace Scaleform {
template <class C>
class Ptr
{
    C* pObject;
};

namespace Render {
class Fence;
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x142327310
template <>
void ArrayDataBase<Scaleform::Ptr<Scaleform::Render::Fence>, AllocatorLH<Scaleform::Ptr<Scaleform::Render::Fence>, 2>, ArrayConstPolicy<128, 64, true>>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::Ptr<Scaleform::Render::Fence>, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity < Policy.GetMinCapacity())
        newCapacity = Policy.GetMinCapacity();
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::Ptr<Scaleform::Render::Fence>*)Allocator::Realloc(Data, sizeof(Scaleform::Ptr<Scaleform::Render::Fence>) * newCapacity);
        } else {
            Data = (Scaleform::Ptr<Scaleform::Render::Fence>*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Ptr<Scaleform::Render::Fence>) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_Fence

// @f4 0x1423273d0  Scaleform/kernel/sf_array.h:234
namespace ns_Scaleform_ArrayData_Resize_Fence {
struct Object
{
    void** elements;
    uint64_t count;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_Fence(Object* object, Object* other, uint64_t count);

void Scaleform_ArrayData_Resize_Fence(Object* object, uint64_t newSize)
{
    uint64_t oldCount = object->count;
    Scaleform_ArrayDataBase_ResizeNoConstruct_Fence(object, object, newSize);
    if (newSize > oldCount)
    {
        void** element = object->elements + oldCount;
        uint64_t remaining = newSize - oldCount;
        for (; remaining != 0; --remaining)
        {
            if (element)
                *element = nullptr;
            ++element;
        }
    }
}
}   // namespace ns_Scaleform_ArrayData_Resize_Fence

// @f4 0x142327430  Scaleform/kernel/sf_array.h:176
uint64_t Scaleform_ArrayDataBase_Reserve_Fence(uint64_t, uint64_t, uint64_t);
uint64_t Scaleform_ConstructorMov_DestructArray_Fence(uint64_t, uint64_t);

void Scaleform_ArrayDataBase_ResizeNoConstruct_Fence(uint64_t self, uint64_t pheapAddr, uint64_t newSize)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    if (!(newSize >= value1)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self);
        const uint64_t callResult1 = Scaleform_ConstructorMov_DestructArray_Fence(value2 + (newSize * 8), (value1 - newSize));
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(self + 0x10);
        if (!(newSize >= (value4 >> 1))) {
            Scaleform_ArrayDataBase_Reserve_Fence(self, pheapAddr, newSize);
            *reinterpret_cast<uint64_t*>(self + 0x8) = newSize;
            return;
        }
        *reinterpret_cast<uint64_t*>(self + 0x8) = newSize;
        return;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self + 0x10);
    if (!(newSize <= value2)) {
        const uint64_t callResult1 = Scaleform_ArrayDataBase_Reserve_Fence(self, pheapAddr, ((newSize >> 2) + newSize));
        *reinterpret_cast<uint64_t*>(self + 0x8) = newSize;
        return;
    }
    *reinterpret_cast<uint64_t*>(self + 0x8) = newSize;
    return;
}

// @f4 0x1423274e0  Scaleform/render/Render_Sync.cpp:42
class Scaleform_Render_FenceImpl_WaitFence_Target
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();    virtual void Handle(void* value, void* extra, void* active); // 0x28
};

// Reasoned: forwards a value (with the extra at 0x10) to the target at 0x00 while active (0x08).
struct Scaleform_Render_FenceImpl_WaitFence_Owner
{
    void Scaleform_Render_FenceImpl_WaitFence(void* value);

    Scaleform_Render_FenceImpl_WaitFence_Target* target; // 0x00
    void*                 active; // 0x08
    void*                 extra;  // 0x10
};

void Scaleform_Render_FenceImpl_WaitFence_Owner::Scaleform_Render_FenceImpl_WaitFence(void* value)
{
    if (active)
        target->Handle(value, extra, active);
}

// @f4 0x142327500  Scaleform/kernel/sf_listalloc.h:156
namespace ns_Scaleform_ListAllocBase_allocate_Fence {
// A 16-byte slot handed out by the pool.
struct PoolSlot
{
    uint64_t value0;
    uint64_t value1;
};

// Recycled slots form a singly linked list through their first word.
struct PoolFreeSlot
{
    PoolFreeSlot* next;
    uint64_t unused;
};

// A chunk holds 127 slots followed by the link to the next chunk.
struct PoolChunk
{
    PoolSlot slots[127];
    PoolChunk* nextChunk;
};

// The global allocator's vtable: the allocation routine is slot 14 (0x70).
struct MemoryHeap
{
    virtual void unk0() = 0;
    virtual void unk1() = 0;
    virtual void unk2() = 0;
    virtual void unk3() = 0;
    virtual void unk4() = 0;
    virtual void unk5() = 0;
    virtual void unk6() = 0;
    virtual void unk7() = 0;
    virtual void unk8() = 0;
    virtual void unk9() = 0;
    virtual void unk10() = 0;
    virtual void unk11() = 0;
    virtual void unk12() = 0;
    virtual void unk13() = 0;
    virtual void* allocate(void* tag, uint32_t size, uint32_t* flags) = 0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// A chunked, free-list backed pool of 16-byte slots.  src: reasoned name from the
// chunk size (0x7f8), the 127-slot fast path and the per-slot recycling list.
struct SlotPool
{
    PoolChunk* firstChunk;
    PoolChunk* currentChunk;
    uint32_t used;
    PoolFreeSlot* freeList;
    void* allocationTag;
};

// Hands out one 16-byte slot: recycle a freed one, bump the current chunk, or grow the chunk chain.
// src: reasoned name from the 0x7f8 chunk size, 127-slot fast path and per-slot free list.
void* AcquireSlot(SlotPool* self)
{
    PoolFreeSlot* recycled = self->freeList;
    if (recycled)
    {
        self->freeList = recycled->next;
        return recycled;
    }

    uint32_t used = self->used;
    if (used < 127)
        return &self->currentChunk->slots[self->used++];

    uint32_t flags = 2;
    PoolChunk* chunk = static_cast<PoolChunk*>(Scaleform_Memory_pGlobalHeap->allocate(self->allocationTag, 0x7f8, &flags));
    chunk->nextChunk = 0;

    PoolChunk* previous = self->currentChunk;
    if (previous)
        previous->nextChunk = chunk;
    else
        self->firstChunk = chunk;

    self->currentChunk = chunk;
    self->used = 1;
    return chunk;
}
}   // namespace ns_Scaleform_ListAllocBase_allocate_Fence

// @f4 0x1423275a0  Scaleform/kernel/sf_listalloc.h:156
namespace ns_Scaleform_ListAllocBase_allocate_FenceFrame {
struct Object;
struct Object2;
struct MemoryHeap;
struct Object4;
struct Object5;

struct Object
{
    void* m0; // +0x0
    Object5* m8; // +0x8
    unsigned int m10; // +0x10
    uint8_t pad14[0x4];
    Object2* m18; // +0x18
    void* m20; // +0x20
};

struct Object2
{
    void* m0; // +0x0
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual Object4* vf14(void*, int, void*);
};

struct Object4
{
    uint8_t pad0[0x1fc0];
    void* m1fc0; // +0x1fc0
};

struct Object5
{
    uint8_t pad0[0x1fc0];
    void* m1fc0; // +0x1fc0
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void* Scaleform_ListAllocBase_allocate_FenceFrame(Object* apArg1)
{
    int tmp;
    if (apArg1->m18 != 0)
    {
        void* value = apArg1->m18;
        apArg1->m18 = (Object2*)apArg1->m18->m0;
        return value;
    }
    if (apArg1->m10 < 0x7f)
    {
        void* value2 = (uint8_t*)apArg1->m8 + (((unsigned __int64)(unsigned int)apArg1->m10) << 6);
        apArg1->m10 = apArg1->m10 + 1;
        return value2;
    }
    void* value4 = apArg1->m20;
    tmp = 2;
    Object4* result = (Object4*)(Scaleform_Memory_pGlobalHeap->vf14(value4, 0x1fc8, &tmp));
    result->m1fc0 = 0;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->m1fc0 = result;
        apArg1->m8 = (Object5*)result;
        (&apArg1->m10)[0] = 1;
        return result;
    }
    apArg1->m0 = result;
    apArg1->m8 = (Object5*)result;
    apArg1->m10 = 1;
    return result;
}
}   // namespace ns_Scaleform_ListAllocBase_allocate_FenceFrame

// @f4 0x142327640  Scaleform/kernel/sf_listalloc.h:156
namespace ns_Scaleform_ListAllocBase_allocate_FenceImpl {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    // src: Scaleform SDK (AllocInfo)
    struct AllocInfo
    {
        AllocInfo(unsigned statId) : StatId(statId) {}

        unsigned StatId;
    };

    // src: Scaleform SDK (MemoryHeap)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap() throw();
        virtual void CreateArena() throw();
        virtual void DestroyArena() throw();
        virtual bool ArenaIsEmpty() throw();
        virtual MemoryHeap* CreateHeap() throw();
        virtual void SetLimitHandler() throw();
        virtual void SetLimit() throw();
        virtual void AddRef() throw();
        virtual void Release() throw();
        virtual void* Alloc(UPInt size, const AllocInfo* info) throw();
        virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info) throw();
        virtual void* Realloc(void* oldPtr, UPInt newSize) throw();
        virtual void Free(void* ptr) throw();
        virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info) throw();
        virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, UPInt align, const AllocInfo* info) throw();
    };

    // src: Scaleform SDK (Memory::pGlobalHeap)
    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

    // src: Scaleform SDK (AllocatorLH_POD: allocates from the heap that owns the given address)
    template <class T, int StatId>
    struct AllocatorLH_POD
    {
        static void* Alloc(const void* pHeapAddr, UPInt size)
        {
            AllocInfo info(StatId);
            return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pHeapAddr, size, &info);
        }
    };

    namespace Render
    {
        // src: Scaleform SDK (Render::FenceImpl); only its 32-byte size matters here
        class FenceImpl
        {
        public:
            void* RSContext;      // 00
            void* Parent;         // 08
            UPInt APIHandle;      // 10
            UPInt FenceID;        // 18
        };
    }

    // src: Scaleform SDK (ListAllocBase: a free list over pages of PageSize nodes)
    template <class T, int PageSize, class Allocator>
    class ListAllocBase
    {
    public:
        struct NodeType
        {
            NodeType* pNext;
        };

        struct PageType
        {
            T Nodes[PageSize];
            PageType* pNext;
        };

    private:
        T* allocate();

        PageType* FirstPage;          // 00
        PageType* LastPage;           // 08
        unsigned NumElementsInPage;   // 10
        NodeType* FirstEmptySlot;     // 18
        void* pHeapOrPtr;             // 20
    };

    // src: PC_PDB_2019 0x142327640
    // Takes a freed node if there is one, else the next node of the last page, else a new page.
    template <class T, int PageSize, class Allocator>
    T* ListAllocBase<T, PageSize, Allocator>::allocate()
    {
        if (FirstEmptySlot) {
            T* ret = (T*)FirstEmptySlot;
            FirstEmptySlot = FirstEmptySlot->pNext;
            return ret;
        }
        if (NumElementsInPage < PageSize)
            return &LastPage->Nodes[NumElementsInPage++];

        PageType* page = (PageType*)Allocator::Alloc(pHeapOrPtr, sizeof(PageType));
        page->pNext = 0;
        if (LastPage)
            LastPage->pNext = page;
        else
            FirstPage = page;
        LastPage = page;
        NumElementsInPage = 1;
        return page->Nodes;
    }

    template class ListAllocBase<Render::FenceImpl, 127, AllocatorLH_POD<Render::FenceImpl, 2> >;
}
}   // namespace ns_Scaleform_ListAllocBase_allocate_FenceImpl
