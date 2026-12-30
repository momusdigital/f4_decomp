// Functions of Scaleform/render/Renderer2DImpl in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <string.h>
#include "shared/TableEntry.h"
#include "shared/HandleManager.h"
#include "shared/ScaleformHeap.h"
#include "types/_RTL_CRITICAL_SECTION_DEBUG.h"
#include "types/_RTL_CRITICAL_SECTION.h"
#include "enums/Scaleform_Render.h"

// @f4 0x142323070  Scaleform/render/render_viewport.h:137
namespace ns_Scaleform_Render_Viewport_GetClippedRect_int {
namespace Scaleform
{

typedef unsigned int UInt32;

namespace Render
{

template<typename T>
class Size
{
public:
    Size(T w, T h) : Width(w), Height(h) {}

    T Width;
    T Height;
};

template<typename T>
class Rect
{
public:
    Rect(T left, T top, T right, T bottom) : x1(left), y1(top), x2(right), y2(bottom) {}

    void SetRect(T x, T y, const Size<T>& sz)
    {
        x1 = x;
        y1 = y;
        x2 = x + sz.Width;
        y2 = y + sz.Height;
    }

    void Clear() { SetRect(0, 0, Size<T>(0, 0)); }

    bool IntersectRect(Rect* result, const Rect& r) const
    {
        if (y2 >= r.y1 && r.y2 >= y1 && r.x2 >= x1 && x2 >= r.x1)
        {
            result->x1 = (x1 > r.x1) ? x1 : r.x1;
            result->x2 = (x2 > r.x2) ? r.x2 : x2;
            result->y1 = (y1 > r.y1) ? y1 : r.y1;
            result->y2 = (y2 > r.y2) ? r.y2 : y2;
            return true;
        }
        return false;
    }

    T x1;
    T y1;
    T x2;
    T y2;
};

class Viewport
{
public:
    enum
    {
        View_UseScissorRect   = 0x04,
        View_Orientation_R90  = 0x10,
        View_Orientation_L90  = 0x30,
        View_Orientation_Mask = 0x30
    };

    int GetOrientation() const { return (int)(Flags & View_Orientation_Mask); }

    template<typename T>
    bool GetClippedRect(Rect<T>* prect, bool orient) const;

    int    BufferWidth;
    int    BufferHeight;
    int    Left;
    int    Top;
    int    Width;
    int    Height;
    int    ScissorLeft;
    int    ScissorTop;
    int    ScissorWidth;
    int    ScissorHeight;
    UInt32 Flags;
};

// The viewport rectangle (width and height swapped for 90-degree orientations when orient is set) clipped to the
// buffer and, when enabled, the scissor rectangle; false (and an empty rectangle) when nothing is left.
// src: PC_PDB_2019 0x142323070
template<typename T>
bool Viewport::GetClippedRect(Rect<T>* prect, bool orient) const
{
    T w;
    T h;
    switch (orient ? GetOrientation() : 0)
    {
    case View_Orientation_R90:
    case View_Orientation_L90:
        w = Height;
        h = Width;
        break;
    default:
        h = Height;
        w = Width;
        break;
    }

    Rect<T> bufferRect(0, 0, BufferWidth, BufferHeight);
    Rect<T> viewRect(Left, Top, Left + w, Top + h);
    if (!viewRect.IntersectRect(prect, bufferRect))
    {
        prect->Clear();
        return false;
    }

    if (Flags & View_UseScissorRect)
    {
        Rect<T> scissorRect(ScissorLeft, ScissorTop, ScissorLeft + ScissorWidth, ScissorTop + ScissorHeight);
        if (!prect->IntersectRect(prect, scissorRect))
        {
            prect->Clear();
            return false;
        }
    }
    return true;
}

template bool Viewport::GetClippedRect<int>(Rect<int>* prect, bool orient) const;

}
}
}   // namespace ns_Scaleform_Render_Viewport_GetClippedRect_int

// @f4 0x142323310  Scaleform/kernel/SF_RefCount.h:397
namespace ns_Scaleform_Ptr_Scaleform_Render_HAL_ctor {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_Render_HAL_ctor(Object* other);
};

// Takes a reference to the new object.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_Render_HAL_ctor(Object* pobj)
{
    if (pobj)
        Scaleform_RefCountImpl_AddRef(pobj);
    object = pobj;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_HAL_ctor

// @f4 0x142323420  Scaleform/render/render_tessgen.h:63
namespace ns_Scaleform_Render_MeshGenerator_ctor {
namespace Scaleform {

class MemoryHeap;

namespace Render {

class LinearHeap
{
public:
    LinearHeap(MemoryHeap* heap, uint64_t pageSize = 0x2000) throw()
        : pHeap(heap), PageSize(pageSize), pRootPage(0), pCurPage(0), pCurPos(0) {}

    MemoryHeap* pHeap;
    uint64_t PageSize;
    void* pRootPage;
    void* pCurPage;
    void* pCurPos;
};

class Tessellator
{
public:
    Tessellator(LinearHeap* heap1, LinearHeap* heap2) throw();
    char data[0x568];
};

class Stroker
{
public:
    Stroker(LinearHeap* heap) throw();
    char data[0x58];
};

class StrokeSorter
{
public:
    StrokeSorter(LinearHeap* heap) throw();
    char data[0xd0];
};

class Hairliner
{
public:
    Hairliner(LinearHeap* heap) throw();
    char data[0x2a0];
};

class StrokerAA
{
public:
    StrokerAA(LinearHeap* heap) throw();
    char data[0xd8];
};

struct MeshGenerator
{
    // src: PC_PDB_2019 0x142323420
    MeshGenerator(MemoryHeap* h) throw();

    LinearHeap Heap1;
    LinearHeap Heap2;
    LinearHeap Heap3;
    LinearHeap Heap4;
    Tessellator mTess;
    Stroker mStroker;
    StrokeSorter mStrokeSorter;
    Hairliner mHairliner;
    StrokerAA mStrokerAA;
};

MeshGenerator::MeshGenerator(MemoryHeap* h) throw()
    : Heap1(h), Heap2(h), Heap3(h), Heap4(h),
      mTess(&Heap1, &Heap2),
      mStroker(&Heap3),
      mStrokeSorter(&Heap4),
      mHairliner(&Heap3),
      mStrokerAA(&Heap3)
{
}

}
}
}   // namespace ns_Scaleform_Render_MeshGenerator_ctor

// @f4 0x142323510  Scaleform/render/Render_MeshKey.h:257
namespace ns_Scaleform_Render_MeshKeyManager_ctor {
struct Object
{
    void* volatile vtable; // +0x0
    uint32_t refCount; // +0x8
};

struct PadTo8 { char pad[8]; };
struct BaseAt8 { char b; };
struct DerivedWithBaseAt8 : PadTo8, BaseAt8 { };
inline __int64 nullcast_down8(__int64 p) { return (__int64)static_cast<DerivedWithBaseAt8*>((BaseAt8*)p); }

extern unsigned char Scaleform_RefCountImplCore_vftable[];
extern unsigned char Scaleform_Render_MeshKeyManager_vftable[];
void Scaleform_Lock_ctor(__int64, int);

__int64 Scaleform_Render_MeshKeyManager_ctor(__int64 selfAddr, __int64 renderHeap)
{
    Object* self = (Object*)selfAddr;
    (&self->vtable)[0] = Scaleform_RefCountImplCore_vftable;
    void* derivedVtable = Scaleform_Render_MeshKeyManager_vftable;
    (&self->vtable)[0] = derivedVtable;
    (&self->refCount)[0] = 1;
    __int64 lockAddr = (__int64)(selfAddr + (__int64)16);
    unsigned int noFlags = (unsigned int)((unsigned int)0);
    Scaleform_Lock_ctor((__int64)(lockAddr), (int)((int)(noFlags)));
    __int64 node = (__int64)(selfAddr + (__int64)56);
    __int64 nullNode = (unsigned int)((unsigned int)0);
    __int64 adjustedNode = nullcast_down8(node);
    *(__int64*)((char*)(node) + 8) = (__int64)(adjustedNode);
    *(__int64*)((char*)(node)) = (__int64)(adjustedNode);
    __int64 nextNode = (__int64)(node + (__int64)16);
    __int64 prevNode = (__int64)(node + (__int64)8);
    __int64 resultNode = (__int64)((nextNode != (__int64)0) ? prevNode : nullNode);
    *(__int64*)((char*)(nextNode)) = (__int64)(resultNode);
    *(__int64*)((char*)(node) + 24) = (__int64)(resultNode);
    *(__int64*)((char*)(selfAddr) + 88) = (__int64)(renderHeap);
    return (__int64)(selfAddr);
}
}   // namespace ns_Scaleform_Render_MeshKeyManager_ctor

// @f4 0x1423239d0  Scaleform/render/render_tessgen.h:95
namespace ns_Scaleform_Render_StrokeGenerator_ctor {
struct StrokeGenerator;

struct StrokeGenerator
{
    void* Heap1_pHeap; // +0x0
    __int64 Heap1_Granularity; // +0x8
    void* Heap1_pPagePool; // +0x10
    void* Heap1_pLastPage; // +0x18
    void* Heap1_MaxPages; // +0x20
    void* Heap2_pHeap; // +0x28
    __int64 Heap2_Granularity; // +0x30
    void* Heap2_pPagePool; // +0x38
    void* Heap2_pLastPage; // +0x40
    void* Heap2_MaxPages; // +0x48
    unsigned char m50; // +0x50
    uint8_t pad51[0x57];
    bool ma8; // +0xa8
    uint8_t pada9[0xcf];
    void* m178; // +0x178
    void* mPath_Vertices_pHeap; // +0x180
    void* mPath_Vertices_Size; // +0x188
    void* mPath_Vertices_NumPages; // +0x190
    void* mPath_Vertices_MaxPages; // +0x198
    void* mPath_Vertices_Pages; // +0x1a0
    void* __restrict m1a8; // +0x1a8
    void* __restrict m1b0; // +0x1b0
    void* mPath_Paths_NumPages; // +0x1b8
    void* mPath_Paths_MaxPages; // +0x1c0
    void* mPath_Paths_Pages; // +0x1c8
};

extern uint8_t Scaleform_Render_VertexPath_vftable[];
void Scaleform_Render_StrokeSorter_ctor(void*, void*);
void Scaleform_Render_Stroker_ctor(void*, StrokeGenerator*);

StrokeGenerator* Scaleform_Render_StrokeGenerator_ctor(StrokeGenerator* apArg1, void* __restrict h)
{
    apArg1->Heap1_Granularity = 0x2000;
    apArg1->Heap1_pHeap = h;
    (&apArg1->Heap1_pPagePool)[0] = 0;
    apArg1->Heap1_pLastPage = 0;
    apArg1->Heap1_MaxPages = 0;
    (&apArg1->Heap2_pHeap)[0] = h;
    (&apArg1->Heap2_Granularity)[0] = 0x2000;
    (&apArg1->Heap2_pPagePool)[0] = 0;
    (&apArg1->Heap2_pLastPage)[0] = 0;
    (&apArg1->Heap2_MaxPages)[0] = 0;
    Scaleform_Render_Stroker_ctor(&apArg1->m50, apArg1);
    Scaleform_Render_StrokeSorter_ctor(&apArg1->ma8, &apArg1->Heap2_pHeap);
    (&apArg1->m178)[0] = Scaleform_Render_VertexPath_vftable;
    apArg1->mPath_Vertices_Size = 0;
    apArg1->mPath_Vertices_NumPages = 0;
    (&apArg1->mPath_Vertices_MaxPages)[0] = 0;
    apArg1->mPath_Vertices_Pages = 0;
    (&apArg1->mPath_Vertices_pHeap)[0] = apArg1;
    apArg1->m1b0 = 0;
    apArg1->mPath_Paths_NumPages = 0;
    (&apArg1->mPath_Paths_MaxPages)[0] = 0;
    apArg1->mPath_Paths_Pages = 0;
    apArg1->m1a8 = apArg1;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_StrokeGenerator_ctor

// @f4 0x142323b40  Scaleform/render/Render_TreeCacheNode.h:496
namespace ns_Scaleform_Render_TreeCacheRoot_ctor {
struct Allocator;

struct Sub
{
    void* unk00;
    void* unk08;
};

struct Object2
{
    void* first;
    void* second;
};

struct TreeCacheRoot
{
    void* vtable;
    uint64_t pPrev;
    uint64_t pNext;
    uint64_t pRoot;
    uint64_t pNode;
    uint64_t pRenderer2D;
    uint64_t pParent;
    uint64_t Effects;
    uint64_t pMask;
    uint64_t unk48;
    uint64_t pNextUpdate;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    Sub Children;
    void* CachedChildPattern_pFirst;
    void* CachedChildPattern_pLast;
    uint32_t CachedChildPattern_Length;
    uint32_t unk94;
    void* pHAL;
    void* unkA0;
    void* unkA8;
    uint64_t unkB0;
    void* pUpdateList;
    uint8_t DepthUpdatesChained;
    uint8_t unkC1;
    uint8_t unkC2;
    uint8_t unkC3;
    uint8_t unkC4;
    uint8_t unkC5;
    uint8_t unkC6;
    uint8_t unkC7;
    void* DepthUpdates_pDepth;
    uint32_t DepthUpdates_DepthUsed;
    uint32_t DepthUpdates_DepthAvailable;
    void* DepthUpdates_pHeap;
    void* DepthUpdates_NullValue;
    Object2 pairs[16];
};

struct MemoryHeap
{
    virtual void unk00() = 0;
    virtual void CreateArena() = 0;
    virtual void DestroyArena() = 0;
    virtual void ArenaIsEmpty() = 0;
    virtual void CreateHeap() = 0;
    virtual void SetLimitHandler() = 0;
    virtual void SetLimit() = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void Realloc() = 0;
    virtual void Free() = 0;
    virtual void unk68() = 0;
    virtual void unk70() = 0;
    virtual void* GetAllocHeap(TreeCacheRoot* object) = 0;
};

extern void* Scaleform_Render_TreeCacheContainer_vftable;
extern void* Scaleform_Render_TreeCacheRoot_vftable;
extern Allocator* Scaleform_Memory_pGlobalHeap;

void Scaleform_Render_TreeCacheNode_ctor(TreeCacheRoot* object, void* arg5, void* arg2, void* arg4);

TreeCacheRoot* Scaleform_Render_TreeCacheRoot_ctor(TreeCacheRoot* object, void* prenderer2D, void* phal, void* flags, void* pnode)
{
    Scaleform_Render_TreeCacheNode_ctor(object, pnode, prenderer2D, flags);

    object->vtable = &Scaleform_Render_TreeCacheContainer_vftable;
    Sub* sub = &object->Children;
    void* anchor = sub ? (reinterpret_cast<char*>(sub) - 8) : 0;
    sub->unk00 = anchor;
    sub->unk08 = anchor;
    object->CachedChildPattern_pFirst = 0;
    object->CachedChildPattern_pLast = 0;
    object->CachedChildPattern_Length = 0x80000000u;
    object->pHAL = phal;

    (&object->vtable)[0] = &Scaleform_Render_TreeCacheRoot_vftable;
    object->unkA0 = 0;
    object->unkA8 = 0;
    object->pUpdateList = 0;
    object->DepthUpdatesChained = 0;

    void* result = (*reinterpret_cast<MemoryHeap**>(&Scaleform_Memory_pGlobalHeap))->GetAllocHeap(object);

    object->DepthUpdates_DepthUsed = 0;
    object->DepthUpdates_pDepth = object->pairs;
    object->DepthUpdates_DepthAvailable = 0x20;
    object->DepthUpdates_NullValue = 0;
    object->DepthUpdates_pHeap = result;

    for (uint32_t index = 0; index < 16; ++index) {
        object->pairs[index].first = object->DepthUpdates_NullValue;
        object->pairs[index].second = object->DepthUpdates_NullValue;
    }

    (&object->pRoot)[0] = reinterpret_cast<uint64_t>(object);
    object->CachedChildPattern_pLast = 0;
    object->CachedChildPattern_pFirst = 0;
    object->CachedChildPattern_Length = 0;

    return object;
}
}   // namespace ns_Scaleform_Render_TreeCacheRoot_ctor

// @f4 0x142323cc0  Scaleform/kernel/sf_hash.h:919
namespace ns_Scaleform_HashSet_dtor_GradientImage {
class MemoryHeap
{
public:
    virtual void Func00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void Func09();
    virtual void Func10();
    virtual void Realloc();
    virtual void Deallocate(void* block);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;


struct TableData
{
    void* reserved;
    unsigned long long lastIndex;
    TableEntry entries[1];
};

struct TableOwner
{
    TableData* data;
};

void Scaleform_HashSet_dtor_GradientImage(TableOwner* owner)
{
    if (owner->data != 0)
    {
        unsigned long long lastIndex = owner->data->lastIndex;
        for (unsigned long long i = 0; i <= lastIndex; ++i)
        {
            if (owner->data->entries[i].key != 0xfffffffffffffffeULL)
            {
                owner->data->entries[i].key = 0xfffffffffffffffeULL;
            }
        }
        Scaleform_Memory_pGlobalHeap->Deallocate(owner->data);
        owner->data = 0;
    }
}
}   // namespace ns_Scaleform_HashSet_dtor_GradientImage

// @f4 0x142323d20  Scaleform/kernel/sf_hash.h:919
namespace ns_Scaleform_HashSet_dtor_PrimitiveFill {
class MemoryHeap
{
public:
    virtual void Func00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void Func09();
    virtual void Func10();
    virtual void Realloc();
    virtual void Deallocate(void* block);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;


struct TableData
{
    void* reserved;
    unsigned long long lastIndex;
    TableEntry entries[1];
};

struct TableOwner
{
    TableData* data;
};

void Scaleform_HashSet_dtor_PrimitiveFill(TableOwner* owner)
{
    if (owner->data != 0)
    {
        unsigned long long lastIndex = owner->data->lastIndex;
        for (unsigned long long i = 0; i <= lastIndex; ++i)
        {
            if (owner->data->entries[i].key != 0xfffffffffffffffeULL)
            {
                owner->data->entries[i].key = 0xfffffffffffffffeULL;
            }
        }
        Scaleform_Memory_pGlobalHeap->Deallocate(owner->data);
        owner->data = 0;
    }
}
}   // namespace ns_Scaleform_HashSet_dtor_PrimitiveFill

// @f4 0x142323d80  Scaleform/kernel/sf_hash.h:202
namespace ns_Scaleform_HashSetBase_dtor_GradientImage {
class MemoryHeap
{
public:
    virtual void Func00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void Func09();
    virtual void Func10();
    virtual void Realloc();
    virtual void Deallocate(void* block);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;


struct TableData
{
    void* reserved;
    unsigned long long lastIndex;
    TableEntry entries[1];
};

struct TableOwner
{
    TableData* data;
};

void Scaleform_HashSetBase_dtor_GradientImage(TableOwner* owner)
{
    if (owner->data != 0)
    {
        unsigned long long lastIndex = owner->data->lastIndex;
        for (unsigned long long i = 0; i <= lastIndex; ++i)
        {
            if (owner->data->entries[i].key != 0xfffffffffffffffeULL)
            {
                owner->data->entries[i].key = 0xfffffffffffffffeULL;
            }
        }
        Scaleform_Memory_pGlobalHeap->Deallocate(owner->data);
        owner->data = 0;
    }
}
}   // namespace ns_Scaleform_HashSetBase_dtor_GradientImage

// @f4 0x142323de0  Scaleform/kernel/sf_hash.h:202
namespace ns_Scaleform_HashSetBase_dtor_PrimitiveFill {
class MemoryHeap
{
public:
    virtual void Func00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void Func09();
    virtual void Func10();
    virtual void Realloc();
    virtual void Deallocate(void* block);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;


struct TableData
{
    void* reserved;
    unsigned long long lastIndex;
    TableEntry entries[1];
};

struct TableOwner
{
    TableData* data;
};

void Scaleform_HashSetBase_dtor_PrimitiveFill(TableOwner* owner)
{
    if (owner->data != 0)
    {
        unsigned long long lastIndex = owner->data->lastIndex;
        for (unsigned long long i = 0; i <= lastIndex; ++i)
        {
            if (owner->data->entries[i].key != 0xfffffffffffffffeULL)
            {
                owner->data->entries[i].key = 0xfffffffffffffffeULL;
            }
        }
        Scaleform_Memory_pGlobalHeap->Deallocate(owner->data);
        owner->data = 0;
    }
}
}   // namespace ns_Scaleform_HashSetBase_dtor_PrimitiveFill

// @f4 0x142323e40  Scaleform/kernel/sf_hash.h:976
namespace ns_Scaleform_HashSetLH_dtor_GradientImage {
class MemoryHeap
{
public:
    virtual void Func00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void Func09();
    virtual void Func10();
    virtual void Realloc();
    virtual void Deallocate(void* block);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;


struct TableData
{
    void* reserved;
    unsigned long long lastIndex;
    TableEntry entries[1];
};

struct TableOwner
{
    TableData* data;
};

void Scaleform_HashSetLH_dtor_GradientImage(TableOwner* owner)
{
    if (owner->data != 0)
    {
        unsigned long long lastIndex = owner->data->lastIndex;
        for (unsigned long long i = 0; i <= lastIndex; ++i)
        {
            if (owner->data->entries[i].key != 0xfffffffffffffffeULL)
            {
                owner->data->entries[i].key = 0xfffffffffffffffeULL;
            }
        }
        Scaleform_Memory_pGlobalHeap->Deallocate(owner->data);
        owner->data = 0;
    }
}
}   // namespace ns_Scaleform_HashSetLH_dtor_GradientImage

// @f4 0x142323ea0  Scaleform/kernel/sf_hash.h:976
namespace ns_Scaleform_HashSetLH_dtor_PrimitiveFill {
class MemoryHeap
{
public:
    virtual void Func00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void Func09();
    virtual void Func10();
    virtual void Realloc();
    virtual void Deallocate(void* block);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;


struct TableData
{
    void* reserved;
    unsigned long long lastIndex;
    TableEntry entries[1];
};

struct TableOwner
{
    TableData* data;
};

void Scaleform_HashSetLH_dtor_PrimitiveFill(TableOwner* owner)
{
    if (owner->data != 0)
    {
        unsigned long long lastIndex = owner->data->lastIndex;
        for (unsigned long long i = 0; i <= lastIndex; ++i)
        {
            if (owner->data->entries[i].key != 0xfffffffffffffffeULL)
            {
                owner->data->entries[i].key = 0xfffffffffffffffeULL;
            }
        }
        Scaleform_Memory_pGlobalHeap->Deallocate(owner->data);
        owner->data = 0;
    }
}
}   // namespace ns_Scaleform_HashSetLH_dtor_PrimitiveFill

// @f4 0x142323f60
namespace ns_Scaleform_Render_MeshGenerator_dtor {
struct LinearHeap
{
	char data[0x28];
};

struct Member50
{
	char data[0x28];
};

struct Member78
{
	char data[0x28];
};

struct MeshGenerator
{
	char pad00[0x28];
	LinearHeap Heap2;
	Member50 Heap3;
	Member78 Heap4;
	void** pVtablea0;
	char pada8[0x560];
	void** pVtable608;
	char pad610[0x50];
	void** pVtable660;
	char pad668[0xc8];
	void** pVtable730;
	char pad738[0x298];
	void** pVtable9d0;
};
extern void* Scaleform_Render_TessBase_vftable[];
void Scaleform_Render_LinearHeap_ClearAndRelease(void* apThis);

void Scaleform_Render_MeshGenerator_dtor(MeshGenerator* apThis)
{
	apThis->pVtable9d0 = Scaleform_Render_TessBase_vftable;
	apThis->pVtable730 = Scaleform_Render_TessBase_vftable;
	apThis->pVtable660 = Scaleform_Render_TessBase_vftable;
	apThis->pVtable608 = Scaleform_Render_TessBase_vftable;
	apThis->pVtablea0 = Scaleform_Render_TessBase_vftable;
	Scaleform_Render_LinearHeap_ClearAndRelease(&apThis->Heap4);
	Scaleform_Render_LinearHeap_ClearAndRelease(&apThis->Heap3);
	Scaleform_Render_LinearHeap_ClearAndRelease(&apThis->Heap2);
	Scaleform_Render_LinearHeap_ClearAndRelease(apThis);
}
}   // namespace ns_Scaleform_Render_MeshGenerator_dtor

// @f4 0x142323fc0  Scaleform/render/Render_MeshKey.h:259
namespace ns_Scaleform_Render_MeshKeyManager_dtor {
// Vtable of the derived object.  src: reasoned name
extern "C" char Scaleform_Render_MeshKeyManager_vftable[];

// Releases the object's resources.  src: reasoned name
void Scaleform_Render_MeshKeyManager_DestroyAllKeys(void* self);

// Destroys the array member at +0x10.  src: reasoned name
void Scaleform_Lock_dtor(void* member);

// Base destructor.  src: reasoned name
void Scaleform_RefCountImplCore_dtor(void* self);

// Object torn down here.  src: reasoned name
struct MeshKeyManager {
    void** vtable;      // +0
    char pad008[8];
    void* KeySetLock_cs_DebugInfo;     // +0x10
};

// Tears the object down: derived vtable, member, then the base destructor.  src: reasoned name
void Scaleform_Render_MeshKeyManager_dtor(MeshKeyManager* self)
{
    self->vtable = (void**)Scaleform_Render_MeshKeyManager_vftable;
    Scaleform_Render_MeshKeyManager_DestroyAllKeys(self);
    Scaleform_Lock_dtor(&self->KeySetLock_cs_DebugInfo);
    Scaleform_RefCountImplCore_dtor(self);
}
}   // namespace ns_Scaleform_Render_MeshKeyManager_dtor

// @f4 0x142323ff0  Scaleform/render/Render_Primitive.h:726
namespace ns_Scaleform_Render_PrimitiveFillManager_dtor {

class MemoryHeap
{
public:
    virtual void unk00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void unk48();
    virtual void unk50();
    virtual void Realloc();
    virtual void Free(void* block);
};

extern HandleManager* Scaleform_Memory_pGlobalHeap;


struct Table
{
    uint64_t unk00;
    uint64_t lastIndex;
    TableEntry entries[1];
};

struct TableRef
{
    Table* table;

    void Clear()
    {
        if (table)
        {
            uint64_t last = table->lastIndex;
            for (uint64_t index = 0; index <= last; ++index)
            {
                if (table->entries[index].key != -2)
                    table->entries[index].key = -2;
            }

            ((MemoryHeap*)Scaleform_Memory_pGlobalHeap)->Free(table);
            table = 0;
        }
    }
};

struct Object
{
    const void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    TableRef second;
    TableRef first;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

extern const char Scaleform_Render_PrimitiveFillManager_vftable;

void Scaleform_RefCountImplCore_dtor(void* object);

void Scaleform_Render_PrimitiveFillManager_dtor(Object* object)
{
    object->vtable = &Scaleform_Render_PrimitiveFillManager_vftable;
    object->first.Clear();
    object->second.Clear();
    Scaleform_RefCountImplCore_dtor(object);
}
}   // namespace ns_Scaleform_Render_PrimitiveFillManager_dtor

// @f4 0x142324210
namespace ns_Scaleform_Render_StrokeGenerator_dtor {
struct LinearHeap
{
	char data[0x28];
};

struct StrokeGenerator
{
	char pad00[0x28];
	LinearHeap Heap2;
	void** pVtable50;
	char pad58[0x50];
	void** pVtablea8;
	char padb0[0xc8];
	void** pVtable178;
};
extern void* Scaleform_Render_TessBase_vftable[];
void Scaleform_Render_LinearHeap_ClearAndRelease(void* apThis);

void Scaleform_Render_StrokeGenerator_dtor(StrokeGenerator* apThis)
{
	apThis->pVtable178 = Scaleform_Render_TessBase_vftable;
	apThis->pVtablea8 = Scaleform_Render_TessBase_vftable;
	apThis->pVtable50 = Scaleform_Render_TessBase_vftable;
	Scaleform_Render_LinearHeap_ClearAndRelease(&apThis->Heap2);
	Scaleform_Render_LinearHeap_ClearAndRelease(apThis);
}
}   // namespace ns_Scaleform_Render_StrokeGenerator_dtor

// @f4 0x142324330  Scaleform/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_Scaleform_Render_GlyphCache_operator_assign {
struct Object;
void Scaleform_RefCountImpl_Release(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_Render_GlyphCache_operator_assign(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_Render_GlyphCache_operator_assign(Object* src)
{
    if (object)
        Scaleform_RefCountImpl_Release(object);
    object = src;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_GlyphCache_operator_assign

// @f4 0x142324370  Scaleform/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_Scaleform_Render_MeshKeyManager_operator_assign {
struct Object;
void Scaleform_RefCountImpl_Release(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_Render_MeshKeyManager_operator_assign(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_Render_MeshKeyManager_operator_assign(Object* src)
{
    if (object)
        Scaleform_RefCountImpl_Release(object);
    object = src;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_MeshKeyManager_operator_assign

// @f4 0x1423243d0
namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_MeshKeyManager {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Size();
	virtual void GetMemoryStats();
	virtual void ContainsBlockImpl();
	virtual void AllocateAlignImpl();
	virtual void DeallocateAlignImpl();
	virtual void TryAllocateImpl();
	virtual void GetName();
	virtual void Allocate();
	virtual void Unknown09();
	virtual void PointerInHeap();
	virtual void TotalSize();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void* apThis);

void* Scaleform_RefCountBase_scalar_deleting_dtor_MeshKeyManager(void* apThis, unsigned int auiFlags)
{
	Scaleform_RefCountImplCore_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_MeshKeyManager

// @f4 0x142324410
namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_PrimitiveFillManager {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Size();
	virtual void GetMemoryStats();
	virtual void ContainsBlockImpl();
	virtual void AllocateAlignImpl();
	virtual void DeallocateAlignImpl();
	virtual void TryAllocateImpl();
	virtual void GetName();
	virtual void Allocate();
	virtual void Unknown09();
	virtual void PointerInHeap();
	virtual void TotalSize();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void* apThis);

void* Scaleform_RefCountBase_scalar_deleting_dtor_PrimitiveFillManager(void* apThis, unsigned int auiFlags)
{
	Scaleform_RefCountImplCore_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_PrimitiveFillManager

// @f4 0x142324450
void operator_delete_BGSAIWorldLocation(void *object);

extern void *Scaleform_Render_HALNotify_vftable;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *Scaleform_Render_HALNotify_scalar_deleting_dtor(UnkObject *object, unsigned char flags)
{
    object->vftable = &Scaleform_Render_HALNotify_vftable;
    if (flags & 1)
        operator_delete_BGSAIWorldLocation(object);
    return object;
}

// @f4 0x142324480
namespace ns_Scaleform_Render_MeshKeyManager_scalar_deleting_dtor {

struct ResourceState;

struct MeshKeyManager
{
    const void* vtable;
    uintptr_t resourceFlags;

    ResourceState& State() { return *reinterpret_cast<ResourceState*>(this + 1); }
    MeshKeyManager* Scaleform_Render_MeshKeyManager_scalar_deleting_dtor(uint32_t deleteFlags);
};

extern const void* Scaleform_Render_MeshKeyManager_vftable;
extern ScaleformHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_Render_MeshKeyManager_DestroyAllKeys(MeshKeyManager* resource);
void Scaleform_Lock_dtor(ResourceState* state);
void Scaleform_RefCountImplCore_dtor(MeshKeyManager* resource);

MeshKeyManager* MeshKeyManager::Scaleform_Render_MeshKeyManager_scalar_deleting_dtor(uint32_t deleteFlags)
{
    vtable = &Scaleform_Render_MeshKeyManager_vftable;
    Scaleform_Render_MeshKeyManager_DestroyAllKeys(this);
    Scaleform_Lock_dtor(&State());
    Scaleform_RefCountImplCore_dtor(this);
    if (deleteFlags & 1)
    {
        Scaleform_Memory_pGlobalHeap->Free(this);
    }
    return this;
}
}   // namespace ns_Scaleform_Render_MeshKeyManager_scalar_deleting_dtor

// @f4 0x1423244e0
namespace ns_Scaleform_Render_PrimitiveFillManager_scalar_deleting_dtor {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Size();
	virtual void GetMemoryStats();
	virtual void ContainsBlockImpl();
	virtual void AllocateAlignImpl();
	virtual void DeallocateAlignImpl();
	virtual void TryAllocateImpl();
	virtual void GetName();
	virtual void Allocate();
	virtual void Unknown09();
	virtual void PointerInHeap();
	virtual void TotalSize();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_Render_PrimitiveFillManager_dtor(void* apThis);

void* Scaleform_Render_PrimitiveFillManager_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_Render_PrimitiveFillManager_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_Render_PrimitiveFillManager_scalar_deleting_dtor

// @f4 0x142324520
namespace ns_Scaleform_Render_Renderer2DImpl_scalar_deleting_dtor {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Size();
	virtual void GetMemoryStats();
	virtual void ContainsBlockImpl();
	virtual void AllocateAlignImpl();
	virtual void DeallocateAlignImpl();
	virtual void TryAllocateImpl();
	virtual void GetName();
	virtual void Allocate();
	virtual void Unknown09();
	virtual void PointerInHeap();
	virtual void TotalSize();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_Render_Renderer2DImpl_dtor(void* apThis);

void* Scaleform_Render_Renderer2DImpl_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_Render_Renderer2DImpl_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_Render_Renderer2DImpl_scalar_deleting_dtor

// @f4 0x142324560
namespace ns_Scaleform_Render_ContextImpl_RenderNotify_ServiceCommand_scalar_deleting_dtor {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Size();
	virtual void GetMemoryStats();
	virtual void ContainsBlockImpl();
	virtual void AllocateAlignImpl();
	virtual void DeallocateAlignImpl();
	virtual void TryAllocateImpl();
	virtual void GetName();
	virtual void Allocate();
	virtual void Unknown09();
	virtual void PointerInHeap();
	virtual void TotalSize();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void* apThis);

void* Scaleform_Render_ContextImpl_RenderNotify_ServiceCommand_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_RefCountImplCore_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_Render_ContextImpl_RenderNotify_ServiceCommand_scalar_deleting_dtor

// @f4 0x1423245a0
extern void* Scaleform_Render_TessBase_vftable[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** Scaleform_Render_TessBase_scalar_deleting_dtor(void** apThis, unsigned int auiFlags)
{
	*apThis = Scaleform_Render_TessBase_vftable;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}

// @f4 0x1423245d0
namespace ns_Scaleform_Render_TreeCacheRoot_scalar_deleting_dtor {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Size();
	virtual void GetMemoryStats();
	virtual void ContainsBlockImpl();
	virtual void AllocateAlignImpl();
	virtual void DeallocateAlignImpl();
	virtual void TryAllocateImpl();
	virtual void GetName();
	virtual void Allocate();
	virtual void Unknown09();
	virtual void PointerInHeap();
	virtual void TotalSize();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_Render_TreeCacheRoot_dtor(void* apThis);

void* Scaleform_Render_TreeCacheRoot_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_Render_TreeCacheRoot_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_Render_TreeCacheRoot_scalar_deleting_dtor

// @f4 0x142324610
extern void* Scaleform_Render_TessBase_vftable[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** Scaleform_Render_VertexPath_scalar_deleting_dtor(void** apThis, unsigned int auiFlags)
{
	*apThis = Scaleform_Render_TessBase_vftable;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}

// @f4 0x142324640  Scaleform/render/Renderer2DImpl.cpp:425
void Scaleform_Render_Renderer2DImpl_AddComplexMeshToUpdateList(uint64_t self, uint64_t meshNode)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(meshNode);
    if (!(value1 != 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>((self + 0xe18));
        *reinterpret_cast<uint64_t*>(meshNode + 0x8) = (self + 0xe18);
        *reinterpret_cast<uint64_t*>(meshNode) = value2;
        const uint64_t value5 = *reinterpret_cast<const uint64_t*>((self + 0xe18));
        *reinterpret_cast<uint64_t*>(value5 + 0x8) = meshNode;
        *reinterpret_cast<uint64_t*>((self + 0xe18)) = meshNode;
    }
}

// @f4 0x142324670  Scaleform/render/Render_HAL.h:642
uint64_t Scaleform_Render_HAL_AddNotify(uint64_t self, uint64_t notify)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x18);
    *reinterpret_cast<uint64_t*>(notify + 0x8) = value1;
    *reinterpret_cast<uint64_t*>(notify + 0x10) = self + 0x10;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(self + 0x18);
    *reinterpret_cast<uint64_t*>(value4 + 0x10) = notify;
    *reinterpret_cast<uint64_t*>(self + 0x18) = notify;
    return value4;
}

// @f4 0x142324690  Scaleform/render/render_containers.h:235
// Array stored in pages of 16 pointer-sized items.
struct PagedArray
{
    void* unk00;
    size_t size;
    size_t unk10;
    size_t unk18;
    void*** pages;

    void*& Scaleform_Render_ArrayPaged_Scaleform_Render_VertexBasic_4_16_Back();
};

// Returns the last item.
void*& PagedArray::Scaleform_Render_ArrayPaged_Scaleform_Render_VertexBasic_4_16_Back()
{
    size_t index = size - 1;
    return pages[index >> 4][index & 15];
}

// @f4 0x1423246b0  Scaleform/render/Renderer2DImpl.cpp:104
namespace ns_Scaleform_Render_Renderer2DImpl_BeginDisplay {
struct Handle
{
    uint32_t value;

    Handle(const Handle& other) : value(other.value) {}
};

struct Viewport
{
    uint32_t values[11];
};

struct Renderer2DImpl
{
    char pad000[0x50];
    void* registry;             // 0x50
    char pad058[0xe28 - 0x58];
    Viewport settings;   // 0xE28
    void BeginDisplay(const Handle* handle, const Viewport* settings);
};

void Scaleform_Render_HAL_BeginDisplay(void* registry, Handle handle);

// Registers the handle and stores the settings block.
void Renderer2DImpl::BeginDisplay(const Handle* backgroundColor, const Viewport* viewport)
{
    Scaleform_Render_HAL_BeginDisplay(registry, *backgroundColor);
    this->settings = *viewport;
}
}   // namespace ns_Scaleform_Render_Renderer2DImpl_BeginDisplay

// @f4 0x142324750  Scaleform/render/Renderer2DImpl.cpp:71
extern "C" void Scaleform_Render_MeshKeyManager_ProcessKillList(void* self);
extern "C" void Scaleform_Render_GlyphCache_OnBeginFrame(void* self);

struct Cls {
    uint8_t unk00[0x50];
    void* unk50;
    uint8_t unk58[0xdd0 - 0x58];
    void* unkdd0;
    void* unkdd8;
};

extern "C" void Scaleform_Render_Renderer2DImpl_BeginFrame(Cls* self)
{
    Scaleform_Render_MeshKeyManager_ProcessKillList(self->unkdd0);
    if (self->unkdd8 != nullptr) {
        Scaleform_Render_GlyphCache_OnBeginFrame(self->unkdd8);
    }
    void** vtbl = *reinterpret_cast<void***>(self->unk50);
    reinterpret_cast<void(*)(void*)>(vtbl[5])(self->unk50);
}

// @f4 0x142324b60  Scaleform/render/Renderer2DImpl.cpp:109
namespace ns_Scaleform_Render_Renderer2DImpl_EndDisplay {
struct Renderer2DImpl;

struct MatrixPool
{
	char data[0x8];
};

struct Renderer2DImpl
{
	char pad00[0x50];
	unsigned __int64 u50;
	char pad58[0xcf0];
	MatrixPool kd48;
    void EndDisplay();
};

void Scaleform_Render_HAL_EndDisplay(unsigned __int64);
void Scaleform_Render_MatrixPoolImpl_MatrixPool_MemorySqueeze(void*, unsigned int);

void Renderer2DImpl::EndDisplay()
{
	Scaleform_Render_HAL_EndDisplay(u50);
	Scaleform_Render_MatrixPoolImpl_MatrixPool_MemorySqueeze(&kd48, 0);
}
}   // namespace ns_Scaleform_Render_Renderer2DImpl_EndDisplay

// @f4 0x142324b90  Scaleform/render/Renderer2DImpl.cpp:79
namespace ns_Scaleform_Render_Renderer2DImpl_EndFrame {
struct HAL
{
    virtual void unk00();
    virtual void initHAL();
    virtual void initMatrices();
    virtual void shutdownHAL();
    virtual void IsInitialized();
    virtual void BeginFrame();
    virtual void Shutdown(); // slot 6
};

struct Part;

void Scaleform_Render_GlyphCache_OnEndFrame(Part* part);

struct Renderer2DImpl
{
    void Scaleform_Render_Renderer2DImpl_EndFrame();
    void Scaleform_Render_ContextImpl_RenderNotify_EndFrameContextNotify();

    uint8_t           unk000[0x50];
    HAL* helper; // 0x50
    uint8_t           unk058[0xD80];
    Part*   part;   // 0xDD8
};

// Shuts the helper down, then releases the part when there is one.
void Renderer2DImpl::Scaleform_Render_Renderer2DImpl_EndFrame()
{
    helper->Shutdown();
    Scaleform_Render_ContextImpl_RenderNotify_EndFrameContextNotify();
    if (part)
    {
        Scaleform_Render_GlyphCache_OnEndFrame(part);
    }
}
}   // namespace ns_Scaleform_Render_Renderer2DImpl_EndFrame

// @f4 0x142324e90  Scaleform/render/Renderer2DImpl.cpp:219
class DispatchInterface_1a {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

void Scaleform_Render_Renderer2DImpl_EntryDestroy(uint64_t self, uint64_t p)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(p + 0x18);
    if (value1 == 0) {
        return;
    }
    reinterpret_cast<DispatchInterface_1a*>(value1)->Invoke(1);
    *reinterpret_cast<uint64_t*>(p + 0x18) = 0;
    return;
}

// @f4 0x142324ec0  Scaleform/render/Renderer2DImpl.cpp:231
namespace ns_Scaleform_Render_Renderer2DImpl_EntryFlush {
namespace Scaleform {
namespace Render {
namespace ContextImpl {
    class Entry;
}

// src: PC_PDB_2019 0x142324ec0
class Renderer2DImpl
{
protected:
    // src: reasoned from the virtual dispatch order and entry lifetime.
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void EntryDestroy(ContextImpl::Entry* p);
    virtual void EntryFlush(ContextImpl::Entry* p);
};

// src: PC_PDB_2019 0x142324ec0
void Renderer2DImpl::EntryFlush(ContextImpl::Entry* p)
{
    EntryDestroy(p);
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_Renderer2DImpl_EntryFlush

// @f4 0x142324ed0  Scaleform/render/Render_Context.h:498
// Scaleform_Render_ContextImpl_RenderNotify_ServiceCommand_Execute: calls virtual function 3 of the object held at +0x10.
// src: reasoned (name unknown)
class RenderNotify {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();  // 18
};

struct ServiceCommand {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    RenderNotify* inner;  // 10

    void Scaleform_Render_ContextImpl_RenderNotify_ServiceCommand_Execute();
};

void ServiceCommand::Scaleform_Render_ContextImpl_RenderNotify_ServiceCommand_Execute()
{
    inner->Unk03();
}

// @f4 0x142324ee0  Scaleform/render/Renderer2DImpl.cpp:99
namespace ns_Scaleform_Render_Renderer2DImpl_FinishFrame {
// Scaleform_Render_Renderer2DImpl_FinishFrame: calls virtual function 7 of the object held at +0x50.
// src: reasoned (name unknown)
class HAL {
public:
    virtual void Unk00();
    virtual void initHAL();
    virtual void initMatrices();
    virtual void shutdownHAL();
    virtual void IsInitialized();
    virtual void BeginFrame();
    virtual void EndFrame();
    virtual void FinishFrame();  // 38
};

struct Renderer2DImpl {
    uint64_t unk00;  // 00
    uint64_t ActiveContextSet_Root_pPrev;  // 08
    uint64_t ActiveContextSet_Root_pNext;  // 10
    uint64_t pRTCommandQueue;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t ServiceCommandInstance_pNotify;  // 30
    uint64_t unk38;  // 38
    uint64_t pPrev;  // 40
    uint64_t pNext;  // 48
    HAL* inner;  // 50

    void Scaleform_Render_Renderer2DImpl_FinishFrame();
};

void Renderer2DImpl::Scaleform_Render_Renderer2DImpl_FinishFrame()
{
    inner->FinishFrame();
}
}   // namespace ns_Scaleform_Render_Renderer2DImpl_FinishFrame

// @f4 0x142324ef0  Scaleform/render/Renderer2DImpl.cpp:366
namespace ns_Scaleform_Render_Renderer2DImpl_ForceUpdateImages {
struct TreeCacheRoot;

// The links of an intrusive list; they point at the listed objects themselves.
struct ListLinks {
    TreeCacheRoot* prev;
    TreeCacheRoot* next;
};

// The polymorphic part of a listed object.
struct TreeCacheContainer {
    virtual void Function0();
    virtual void Function1();
    virtual void Function2();
    virtual void Function3();
    virtual void Function4();
    virtual void Function5();
    virtual void Function6();
    virtual void Function7();
    virtual void Function8();
    virtual void Function9();
    virtual void Function10();
    virtual void Function11();
    virtual void Function12();
};

// An object kept in the owner's list: vtable, list links, then its source.
struct TreeCacheRoot : TreeCacheContainer, ListLinks {
    void* pRoot;
    void* pNode;
};

void* Scaleform_Render_ContextImpl_Entry_GetContext(void* source);
void Scaleform_Render_TreeCacheRoot_ChainUpdatesByDepth(TreeCacheRoot* object);
void Scaleform_Render_TreeCacheRoot_UpdateTreeData(TreeCacheRoot* object);

// The owner of the list.
struct Renderer2DImpl {
    void Scaleform_Render_Renderer2DImpl_ForceUpdateImages(void* match);

    ListLinks& Objects() { return *reinterpret_cast<ListLinks*>(reinterpret_cast<char*>(this) + 0xe58); }
};

void Scaleform_Render_Renderer2DImpl_UpdateComplexMeshes(Renderer2DImpl* owner, void* match);

// Shuts down every listed object whose source resolves to match (every object when match is null).
void Renderer2DImpl::Scaleform_Render_Renderer2DImpl_ForceUpdateImages(void* pcontext) {
    Scaleform_Render_Renderer2DImpl_UpdateComplexMeshes(this, pcontext);
    for (TreeCacheRoot* object = Objects().next; object != static_cast<TreeCacheRoot*>(&Objects());
         object = object->next) {
        if (!pcontext || pcontext == Scaleform_Render_ContextImpl_Entry_GetContext(object->pNode)) {
            object->Function12();
            Scaleform_Render_TreeCacheRoot_ChainUpdatesByDepth(object);
            Scaleform_Render_TreeCacheRoot_UpdateTreeData(object);
        }
    }
}
}   // namespace ns_Scaleform_Render_Renderer2DImpl_ForceUpdateImages

// @f4 0x142324f90  Scaleform/render/render_viewport.h:193
namespace ns_Scaleform_Render_Viewport_GetCullRectF {
namespace Scaleform
{

typedef unsigned int UInt32;

namespace Render
{

template<typename T>
class Rect
{
public:
    Rect() : x1(0), y1(0), x2(0), y2(0) {}

    Rect(T left, T top, T right, T bottom) : x1(left), y1(top), x2(right), y2(bottom) {}

    void SetRect(T left, T top, T right, T bottom)
    {
        x1 = left;
        y1 = top;
        x2 = right;
        y2 = bottom;
    }

    T x1;
    T y1;
    T x2;
    T y2;
};

class Viewport
{
public:
    template<typename T>
    bool GetClippedRect(Rect<T>* prect, bool orient) const;

    bool GetCullRectF(Rect<float>* prect, bool orient) const;

    int    BufferWidth;
    int    BufferHeight;
    int    Left;
    int    Top;
    int    Width;
    int    Height;
    int    ScissorLeft;
    int    ScissorTop;
    int    ScissorWidth;
    int    ScissorHeight;
    UInt32 Flags;
};

// The clipped viewport rectangle relative to the viewport's top-left corner, as floats; false when it is empty.
// src: PC_PDB_2019 0x142324f90
bool Viewport::GetCullRectF(Rect<float>* prect, bool orient) const
{
    Rect<int> clipRect;
    if (!GetClippedRect(&clipRect, orient))
    {
        return false;
    }
    prect->SetRect((float)(clipRect.x1 - Left), (float)(clipRect.y1 - Top), (float)(clipRect.x2 - Left), (float)(clipRect.y2 - Top));
    return true;
}

}
}
}   // namespace ns_Scaleform_Render_Viewport_GetCullRectF

// @f4 0x142325030  Scaleform/render/render_tessdefs.h:122
struct Scaleform_Render_VertexPath_GetLastX_Entry
{
    float    value;
    uint32_t unk04;
};

// Reasoned: a deque of 16-entry blocks; the value of the last entry.
struct Scaleform_Render_VertexPath_GetLastX_Deque
{
    float Scaleform_Render_VertexPath_GetLastX() const;

    uint8_t          unk00[0x10];
    uint64_t         count; // 0x10
    uint8_t          unkPad[0x10];
    Scaleform_Render_VertexPath_GetLastX_Entry**   map;   // 0x28
};

float Scaleform_Render_VertexPath_GetLastX_Deque::Scaleform_Render_VertexPath_GetLastX() const
{
    uint64_t i = count - 1;
    return map[i >> 4][i & 0xf].value;
}

// @f4 0x142325060  Scaleform/render/render_tessdefs.h:123
struct Scaleform_Render_VertexPath_GetLastY_Entry
{
    float    first;
    float    value;
};

// Reasoned: a deque of 16-entry blocks; the value of the last entry.
struct Scaleform_Render_VertexPath_GetLastY_Deque
{
    float Scaleform_Render_VertexPath_GetLastY() const;

    uint8_t          unk00[0x10];
    uint64_t         count; // 0x10
    uint8_t          unkPad[0x10];
    Scaleform_Render_VertexPath_GetLastY_Entry**   map;   // 0x28
};

float Scaleform_Render_VertexPath_GetLastY_Deque::Scaleform_Render_VertexPath_GetLastY() const
{
    uint64_t i = count - 1;
    return map[i >> 4][i & 0xf].value;
}

// @f4 0x142325090  Scaleform/render/Render_Primitive.h:1135
struct UpdateNode
{
    uint8_t unk00;
};

struct ComplexMesh
{
    uint8_t unk00[0xA0];
    UpdateNode UpdateListNode; // 0xA0
};

// The owner of the member (the member lives at 0xA0).
ComplexMesh* Scaleform_Render_ComplexMesh_UpdateNode_GetMesh(UpdateNode* member)
{
    return reinterpret_cast<ComplexMesh*>(reinterpret_cast<uint8_t*>(member) - 0xA0);
}

// @f4 0x1423250a0  Scaleform/render/render_tessdefs.h:135
// Does nothing (an empty override or callback).
void Scaleform_Render_VertexPath_GetMesh()
{
}

// @f4 0x1423250b0  Scaleform/render/Renderer2DImpl.cpp:66
struct Scaleform_Render_Renderer2DImpl_GetMeshCacheConfig_Data
{
    uint64_t unk00;
    uint8_t  part[8]; // 0x08
};

class Scaleform_Render_Renderer2DImpl_GetMeshCacheConfig_Source
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01A();
    virtual void Unk01B();
    virtual void Unk01C();
    virtual void Unk01D();
    virtual void Unk01E();
    virtual void Unk01F();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk02A();
    virtual void Unk02B();
    virtual void Unk02C();
    virtual void Unk02D();
    virtual void Unk02E();
    virtual void Unk02F();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk03A();
    virtual void Unk03B();
    virtual void Unk03C();
    virtual void Unk03D();    virtual Scaleform_Render_Renderer2DImpl_GetMeshCacheConfig_Data* GetData(); // 0x1f0
};

// Reasoned: the part (0x08) of the source's (0x50) data, or none.
struct Scaleform_Render_Renderer2DImpl_GetMeshCacheConfig_Object
{
    void* Scaleform_Render_Renderer2DImpl_GetMeshCacheConfig() const;

    uint8_t               unk00[0x50];
    Scaleform_Render_Renderer2DImpl_GetMeshCacheConfig_Source* source; // 0x50
};

void* Scaleform_Render_Renderer2DImpl_GetMeshCacheConfig_Object::Scaleform_Render_Renderer2DImpl_GetMeshCacheConfig() const
{
    Scaleform_Render_Renderer2DImpl_GetMeshCacheConfig_Data* data = source->GetData();
    return data ? data->part : NULL;
}

// @f4 0x1423250e0  Scaleform/render/render_tessdefs.h:132
// Returns zero.
int Scaleform_Render_VertexPath_GetMeshCount() { return 0; }

// @f4 0x1423250f0  Scaleform/render/render_tessdefs.h:134
// Returns zero.
int Scaleform_Render_VertexPath_GetMeshTriangleCount() { return 0; }

// @f4 0x142325100  Scaleform/render/render_tessdefs.h:133
// Returns zero.
int Scaleform_Render_VertexPath_GetMeshVertexCount() { return 0; }

// @f4 0x142325110  Scaleform/render/Render_TreeCacheNode.h:518
// Returns its argument unchanged.
void* Scaleform_Render_TreeCacheRoot_GetThis(void* object)
{
    return object;
}

// @f4 0x142325120  Scaleform/render/Render_HAL.h:700
// Stand-in for the class that owns Scaleform_Render_HAL_GetThreadCommandQueue; its layout is not yet in the
// shared headers. Only the slot this getter reads is meaningful here.
class Unk {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;

    void* Scaleform_Render_HAL_GetThreadCommandQueue();
};

// Returns the pointer stored at offset 0x78.
void* Unk::Scaleform_Render_HAL_GetThreadCommandQueue()
{
    return unk78;
}

// @f4 0x142325130  Scaleform/render/render_tessdefs.h:137
// Does nothing (an empty override or callback).
void Scaleform_Render_VertexPath_GetTrianglesI16()
{
}

// @f4 0x142325140  Scaleform/render/render_tessdefs.h:131
// Returns zero.
int Scaleform_Render_VertexPath_GetVertexCount() { return 0; }

// @f4 0x142325150  Scaleform/render/render_tessdefs.h:136
// Returns zero.
int Scaleform_Render_VertexPath_GetVertices() { return 0; }

// @f4 0x142325160  Scaleform/render/Render_TreeNode.h:586
struct TargetStruct
{
    uint8_t unk00[0xa0];
    uint32_t unk0a0;
    uint32_t unk0a4;
};

extern "C" bool Scaleform_Render_TreeRoot_NodeData_HasViewport(TargetStruct* self)
{
    if (self->unk0a0 != 0 && self->unk0a4 != 0)
    {
        return true;
    }

    return false;
}

// @f4 0x142325180  Scaleform/render/render_types2d.h:754
uint8_t Scaleform_Render_Rect_int_IntersectRect(uint64_t self, uint64_t pdest, uint64_t r)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(r + 0x4);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(self + 0xc);
    if (!(static_cast<int32_t>(value2) < static_cast<int32_t>(value1))) {
        const uint32_t value3 = *reinterpret_cast<const uint32_t*>(self + 0x4);
        const uint32_t value4 = *reinterpret_cast<const uint32_t*>(r + 0xc);
        if (!(static_cast<int32_t>(value4) < static_cast<int32_t>(value3))) {
            const uint32_t value5 = *reinterpret_cast<const uint32_t*>(self);
            const uint32_t value6 = *reinterpret_cast<const uint32_t*>(r + 0x8);
            if (!(static_cast<int32_t>(value6) < static_cast<int32_t>(value5))) {
                const uint32_t value7 = *reinterpret_cast<const uint32_t*>(r);
                const uint32_t value8 = *reinterpret_cast<const uint32_t*>(self + 0x8);
                if (!(static_cast<int32_t>(value8) < static_cast<int32_t>(value7))) {
                    *reinterpret_cast<uint32_t*>(pdest) = (static_cast<int32_t>(value5) > static_cast<int32_t>(value7)) ? value5 : value7;
                    const uint32_t value10 = *reinterpret_cast<const uint32_t*>(self + 0x8);
                    const uint32_t value11 = *reinterpret_cast<const uint32_t*>(r + 0x8);
                    const uint32_t value12 = *reinterpret_cast<const uint32_t*>(r + 0x8);
                    *reinterpret_cast<uint32_t*>(pdest + 0x8) = (static_cast<int32_t>(value10) > static_cast<int32_t>(value11)) ? value12 : value10;
                    const uint32_t value14 = *reinterpret_cast<const uint32_t*>(r + 0x4);
                    const uint32_t value15 = *reinterpret_cast<const uint32_t*>(self + 0x4);
                    const uint32_t value16 = *reinterpret_cast<const uint32_t*>(self + 0x4);
                    *reinterpret_cast<uint32_t*>(pdest + 0x4) = (static_cast<int32_t>(value15) > static_cast<int32_t>(value14)) ? value16 : value14;
                    const uint32_t value18 = *reinterpret_cast<const uint32_t*>(r + 0xc);
                    const uint32_t value19 = *reinterpret_cast<const uint32_t*>(self + 0xc);
                    *reinterpret_cast<uint32_t*>(pdest + 0xc) = (static_cast<int32_t>(value19) > static_cast<int32_t>(value18)) ? value18 : value19;
                    return 1;
                }
                return 0;
            }
            return 0;
        }
        return 0;
    }
    return 0;
}

// @f4 0x1423251f0  Scaleform/render/render_types2d.h:727
namespace ns_Scaleform_Render_Rect_int_Intersects {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
};

struct Object
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
};

unsigned char Scaleform_Render_Rect_int_Intersects(Object* apThis, Arg1* r)
{
	if ((int)apThis->uc >= (int)r->u4)
	{
	if ((int)r->uc >= (int)apThis->u4)
	{
	if ((int)r->u8 >= (int)apThis->u0)
	{
	unsigned int v0 = r->u0;
	if ((int)apThis->u8 >= (int)v0)
	{
	return 1;
	}
	}
	}
	}
	return 0;
}
}   // namespace ns_Scaleform_Render_Rect_int_Intersects

// @f4 0x142325220  Scaleform/kernel/sf_hash.h:157
bool Scaleform_HashsetCachedEntry_IsEmpty_GradientImage(const uint64_t* self)
{
    return *self == 0xfffffffffffffffeULL;
}

// @f4 0x142325230  Scaleform/kernel/sf_hash.h:157
bool Scaleform_HashsetCachedEntry_IsEmpty_PrimitiveFill(const uint64_t* self)
{
    return *self == 0xfffffffffffffffeULL;
}

// @f4 0x142325240  Scaleform/render/Render_TreeCacheNode.h:271
// An object with packed flags at +0x4a.  src: reasoned name
struct TreeCacheNode {
    char unknown000[0x4a];
    uint16_t Flags;

    uint32_t Scaleform_Render_TreeCacheNode_IsMaskNode() const;
};

// The 1-bit field at bit 5.
uint32_t TreeCacheNode::Scaleform_Render_TreeCacheNode_IsMaskNode() const
{
    return (Flags >> 5) & 1;
}

// @f4 0x142325250  Scaleform/kernel/sf_list.h:154
// Whether the two pointers are equal.
bool Scaleform_List_IsNull_ComplexMesh(const void* a, const void* b)
{
    return b == a;
}

// @f4 0x142325260  Scaleform/render/render_viewport.h:127
// Reasoned: whether both words are nonzero.
struct Scaleform_Render_Viewport_IsValid_Pair
{
    bool Scaleform_Render_Viewport_IsValid() const;

    uint32_t first;  // 0x00
    uint32_t second; // 0x04
};

bool Scaleform_Render_Viewport_IsValid_Pair::Scaleform_Render_Viewport_IsValid() const
{
    if (first && second)
        return true;
    return false;
}

// @f4 0x142325280  Scaleform/render/Renderer2DImpl.cpp:401
namespace ns_Scaleform_Render_Renderer2DImpl_OnHALEvent {
struct Renderer2DImpl {
    char pad0[0x18];
    void* pRTCommandQueue;
    char pad1[0xce8 - 0x20];
    char block[0xb0];
    void* MPool_HandleTable_PartiallyFreePages_Root_pPrev;
    void* MPool_HandleTable_PartiallyFreePages_Root_pNext;
};

extern void Scaleform_Render_GlyphCache_Initialize(void*, void*, void*);
extern void Scaleform_Render_GlyphCache_Destroy(void*);
extern void Scaleform_Render_ContextImpl_RenderNotify_ReleaseAllContextData(void*);
extern void Scaleform_Render_MeshKeyManager_DestroyAllKeys(void*);

void Scaleform_Render_Renderer2DImpl_OnHALEvent(Renderer2DImpl* self, int type) {
    switch (type) {
    case Scaleform::Render::HAL_Initialize:
    case Scaleform::Render::HAL_RestoreAfterReset:
        Scaleform_Render_GlyphCache_Initialize(self->MPool_HandleTable_PartiallyFreePages_Root_pNext, self->pRTCommandQueue, self->block);
        break;
    case Scaleform::Render::HAL_Shutdown:
        Scaleform_Render_ContextImpl_RenderNotify_ReleaseAllContextData((char*)self - 0x38);
        Scaleform_Render_MeshKeyManager_DestroyAllKeys(self->MPool_HandleTable_PartiallyFreePages_Root_pPrev);
        Scaleform_Render_GlyphCache_Destroy(self->MPool_HandleTable_PartiallyFreePages_Root_pNext);
        break;
    case Scaleform::Render::HAL_PrepareForReset:
        Scaleform_Render_GlyphCache_Destroy(self->MPool_HandleTable_PartiallyFreePages_Root_pNext);
        break;
    }
}
}   // namespace ns_Scaleform_Render_Renderer2DImpl_OnHALEvent

// @f4 0x142325400  Scaleform/render/Renderer2DImpl.cpp:115
namespace ns_Scaleform_Render_Renderer2DImpl_SetGlyphCacheParam {
class HAL {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t IsInitialized() = 0;
};
uint64_t Scaleform_Render_GlyphCache_Initialize(uint64_t, uint64_t, uint64_t);

uint64_t Scaleform_Render_Renderer2DImpl_SetGlyphCacheParam(uint64_t self, uint64_t param)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(param);
    *reinterpret_cast<uint32_t*>(self + 0xde0) = value1;
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(param + 0x4);
    *reinterpret_cast<uint32_t*>(self + 0xde4) = value3;
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(param + 0x8);
    *reinterpret_cast<uint32_t*>(self + 0xde8) = value5;
    const uint32_t value7 = *reinterpret_cast<const uint32_t*>(param + 0xc);
    *reinterpret_cast<uint32_t*>(self + 0xdec) = value7;
    const uint32_t value9 = *reinterpret_cast<const uint32_t*>(param + 0x10);
    *reinterpret_cast<uint32_t*>(self + 0xdf0) = value9;
    const uint32_t value11 = *reinterpret_cast<const uint32_t*>(param + 0x14);
    *reinterpret_cast<uint32_t*>(self + 0xdf4) = value11;
    const uint32_t value13 = *reinterpret_cast<const uint32_t*>(param + 0x18);
    *reinterpret_cast<uint32_t*>(self + 0xdf8) = value13;
    const uint32_t value15 = *reinterpret_cast<const uint32_t*>(param + 0x1c);
    *reinterpret_cast<uint32_t*>(self + 0xdfc) = value15;
    const uint32_t value17 = *reinterpret_cast<const uint32_t*>(param + 0x20);
    *reinterpret_cast<uint32_t*>(self + 0xe00) = value17;
    const uint32_t value19 = *reinterpret_cast<const uint32_t*>(param + 0x24);
    *reinterpret_cast<uint32_t*>(self + 0xe04) = value19;
    const uint32_t value21 = *reinterpret_cast<const uint32_t*>(param + 0x28);
    *reinterpret_cast<uint32_t*>(self + 0xe08) = value21;
    const uint32_t value23 = *reinterpret_cast<const uint32_t*>(param + 0x2c);
    *reinterpret_cast<uint32_t*>(self + 0xe0c) = value23;
    const uint32_t value25 = *reinterpret_cast<const uint32_t*>(param + 0x30);
    *reinterpret_cast<uint32_t*>(self + 0xe10) = value25;
    const uint32_t value27 = *reinterpret_cast<const uint32_t*>(param + 0x34);
    *reinterpret_cast<uint32_t*>(self + 0xe14) = value27;
    const uint64_t value29 = *reinterpret_cast<const uint64_t*>(self + 0x50);
    const uint64_t callResult1 = reinterpret_cast<HAL*>(value29)->IsInitialized();
    if (static_cast<uint8_t>(callResult1) == 0) {
        return callResult1;
    }
    const uint64_t value32 = *reinterpret_cast<const uint64_t*>(self + 0x50);
    const uint64_t value33 = *reinterpret_cast<const uint64_t*>(self + 0xdd8);
    return Scaleform_Render_GlyphCache_Initialize(value33, value32, self + 0xd20);
}
}   // namespace ns_Scaleform_Render_Renderer2DImpl_SetGlyphCacheParam

// @f4 0x142325520  Scaleform/render/render_tessdefs.h:129
namespace ns_Scaleform_Render_VertexPath_StretchTo {
struct Arg1;

#pragma pack(push, 1)
struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned int u10;
	unsigned __int64 u14;
	unsigned int u1c;
};
#pragma pack(pop)

Arg1* Scaleform_Render_VertexPath_StretchTo(void*, Arg1* apArg1)
{
	apArg1->u0 = 0x3f800000;
	apArg1->u14 = 0x3f800000;
	apArg1->u8 = 0;
	apArg1->u10 = 0;
	apArg1->u1c = 0;
	return apArg1;
}
}   // namespace ns_Scaleform_Render_VertexPath_StretchTo

// @f4 0x142325540  Scaleform/render/render_tessdefs.h:128
// Does nothing (an empty override or callback).
void Scaleform_Render_VertexPath_Transform()
{
}

// @f4 0x142325550  Scaleform/render/Renderer2DImpl.cpp:433
namespace ns_Scaleform_Render_Renderer2DImpl_UpdateComplexMeshes {
// Win32 critical section (40 bytes on x64).
typedef _RTL_CRITICAL_SECTION CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* section) throw();
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* section) throw();

// Intrusive doubly linked list node (Scaleform style: prev, next).
struct ListNode
{
    ListNode* pPrev;  // 00
    ListNode* pNext;  // 08
};

// Scaleform-style lock: a critical section with a scoped locker.
class Lock
{
public:
    class Locker
    {
    public:
        Locker(Lock* lock) : pLock(lock) { EnterCriticalSection(&pLock->cs); }
        ~Locker() { LeaveCriticalSection(&pLock->cs); }

        Lock* pLock;
    };

    CRITICAL_SECTION cs;  // 00
};

struct MeshKeyManager
{
    void*    pVtable;  // 00
    uint64_t uiOwner;  // 08
    Lock     lock;     // 10
};

struct ListedItem;
void Scaleform_Render_ComplexMesh_updateFills(ListedItem* item) throw();

struct ListedItem
{
    char     header[0xa0];
    ListNode node;  // A0
};

struct Renderer2DImpl
{
    char        header[0xdd0];
    MeshKeyManager* pMeshKeyManager;   // DD0
    char        gap[0x40];
    ListNode    mComplexMeshUpdateList;   // E18
    void UpdateComplexMeshes();
};

void Renderer2DImpl::UpdateComplexMeshes()
{
    Lock::Locker guard(&pMeshKeyManager->lock);
    for (ListNode* node = mComplexMeshUpdateList.pNext; node != &mComplexMeshUpdateList; node = node->pNext) {
        Scaleform_Render_ComplexMesh_updateFills((ListedItem*)((char*)node - 0xa0));
    }
}
}   // namespace ns_Scaleform_Render_Renderer2DImpl_UpdateComplexMeshes

// @f4 0x142b24630  Scaleform/kernel/sf_array.h:61
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 Scaleform_Render_Matrix3x4_float_Identity;

// Sets the global matrix to identity.
void init_Scaleform_Render_Matrix3x4_float_Identity_Renderer2DImpl()
{
    memset(&Scaleform_Render_Matrix3x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix3x4_float_Identity));
    Scaleform_Render_Matrix3x4_float_Identity.entry[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[2][2] = 1.0f;
}
