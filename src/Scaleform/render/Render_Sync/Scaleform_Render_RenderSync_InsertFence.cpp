#include "f4_common.h"

// src: PC_PDB_2019 0x142326fd0
// RenderSync::InsertFence (Scaleform/Render/Render_Sync.cpp): adds a fence to the current fence frame.

inline void* operator new(size_t, void* p) { return p; }
inline void operator delete(void*, void*) {}

namespace Scaleform {

// src: Scaleform SDK (ArrayDataBase<T, Allocator, SizePolicy>)
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize);

    T* Data;
    unsigned __int64 Size;
    SizePolicy Policy;
};

template <class T, int SID>
struct AllocatorLH
{
    template <class S>
    static void ConstructAlt(void* p, const S& source) { ::new (p) T(source); }
};
template <int MinCapacity, int Granularity, bool NeverShrink> struct ArrayConstPolicy { unsigned __int64 Capacity; };

// src: Scaleform SDK (Ptr<C>)
template <class C>
class Ptr
{
public:
    Ptr(C* p)
    {
        p->AddRef();
        pObject = p;
    }

    C* pObject;
};

// src: Scaleform SDK (ArrayDataDH-style PushBack on ArrayDataBase)
template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    template <class S>
    void PushBack(const S& val)
    {
        this->ResizeNoConstruct(this, this->Size + 1);
        Allocator::ConstructAlt(this->Data + this->Size - 1, val);
    }
};

namespace Render {

class RenderSync;
class FenceFrame;
class Fence;

// src: PC_PDB_2019 (Scaleform::Render::FenceImpl)
class FenceImpl
{
public:
    FenceImpl(RenderSync* ctx, FenceFrame* parent, unsigned __int64 apiHandle, unsigned __int64 fenceID) :
        RSContext(ctx), Parent(parent), APIHandle(apiHandle), FenceID(fenceID)
    {
    }

    RenderSync* RSContext;
    FenceFrame* Parent;
    unsigned __int64 APIHandle;
    unsigned __int64 FenceID;
};

// src: PC_PDB_2019 (Scaleform::Render::Fence)
class Fence
{
public:
    Fence() : Data(0), RefCount(1), HasData(false) {}

    void AddRef() { ++RefCount; }
    void Release();

    void SetFenceImpl(FenceImpl* impl)
    {
        HasData = true;
        Data = impl;
    }

    FenceImpl* Data;
    unsigned short RefCount;
    bool HasData;
};

// src: PC_PDB_2019 (Scaleform::Render::FenceFrame: ListNode, then the fences of the frame)
class FenceFrame
{
public:
    FenceFrame* pPrev;
    FenceFrame* pNext;
    RenderSync* RSContext;
    char unk18[0x20 - 0x18];
    ArrayData<Ptr<Fence>, AllocatorLH<Ptr<Fence>, 2>, ArrayConstPolicy<128, 64, true> > Fences;
};

}

// src: Scaleform SDK (List<T, B>: the root node is a ListNode with pPrev, pNext)
template <class T>
class List
{
public:
    T* GetFirst() const { return Root.pNext; }
    T* GetLast() const { return Root.pPrev; }
    bool IsNull(const T* p) const { return p == reinterpret_cast<const T*>(&Root); }
    bool IsEmpty() const { return IsNull(GetFirst()); }

    struct
    {
        T* pPrev;
        T* pNext;
    } Root;
};

// src: PC_PDB_2019 (the ListAllocLH / ListAllocLH_POD page allocators of RenderSync, 0x28 bytes each)
struct FenceFrameAllocator { char data[0x28]; };
struct FenceImplAllocator { char data[0x28]; };
struct FenceAllocator { char data[0x28]; };

}

// ListAllocBase<FenceImpl, 127, AllocatorLH_POD<FenceImpl, 2>>::allocate and ListAllocBase<Fence, 127, AllocatorLH<Fence, 2>>::allocate
void* Scaleform_ListAllocBase_allocate_FenceImpl(Scaleform::FenceImplAllocator* alloc);
void* Scaleform_ListAllocBase_allocate_Fence(Scaleform::FenceAllocator* alloc);

namespace Scaleform {
namespace Render {

class RenderSync
{
public:
    virtual ~RenderSync();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual unsigned __int64 SetFence();

    Fence* InsertFence();

    volatile int RefCount;                   // 08
    List<FenceFrame> FenceFrames;            // 10
    FenceFrameAllocator FenceFrameAlloc;     // 20
    FenceImplAllocator FenceImplAlloc;       // 48
    FenceAllocator FenceAlloc;               // 70
    unsigned __int64 NextFenceID;            // 98
};

Fence* RenderSync::InsertFence()
{
    if (FenceFrames.IsEmpty())
        return 0;

    unsigned __int64 apiHandle = SetFence();
    FenceImpl* fenceImpl = new (Scaleform_ListAllocBase_allocate_FenceImpl(&FenceImplAlloc)) FenceImpl(this, FenceFrames.GetLast(), apiHandle, ++NextFenceID);
    Fence* fence = static_cast<Fence*>(Scaleform_ListAllocBase_allocate_Fence(&FenceAlloc));
    new (fence) Fence();
    fence->SetFenceImpl(fenceImpl);
    FenceFrames.GetLast()->Fences.PushBack(fence);
    fence->Release();
    return fence;
}

}
}
