// Functions of Scaleform/kernel/heappt/HeapPT_MemoryHeap in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include "shared/ListNode.h"

// @f4 0x142120120  Scaleform/kernel/heappt/HeapPT_MemoryHeap.cpp:625
namespace ns_Scaleform_MemoryHeapPT_Alloc_HeapPT_MemoryHeap {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapPT/HeapPT_MemoryHeap.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142120120
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef unsigned long       UInt32;
}
namespace Scaleform {
class Lock
{
    CRITICAL_SECTION cs;
public:
    inline void DoLock()    { ::EnterCriticalSection(&cs); }
    inline void Unlock()    { ::LeaveCriticalSection(&cs); }
public:
    class Locker
    {
    public:
        Lock *pLock;
        inline Locker(Lock *plock)
        { pLock = plock; pLock->DoLock(); }
        inline ~Locker()
        { pLock->Unlock();  }
    };
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
};
template<class T, class B = T> class List
{
private:
    ListNode<B> Root;
};
}
namespace Scaleform {
class SysAllocBase
{
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc
    {
        unsigned        Flags;
        UPInt           MinAlign;
        UPInt           Granularity;
        UPInt           Reserve;
        UPInt           Threshold;
        UPInt           Limit;
        UPInt           HeapId;
        UPInt           Arena;
    };
    struct HeapInfo
    {
        HeapDesc        Desc;
        MemoryHeap*     pParent;
        char*           pName;
    };
protected:
    typedef List<MemoryHeap> ChildListType;
    UPInt               SelfSize;
    unsigned   RefCount;
    UPInt               OwnerThreadId;
    void*               pAutoRelease;
    HeapInfo            Info;
    ChildListType       ChildHeaps;
    mutable Lock        HeapLock;
    bool                UseLocks;
};
}
namespace Scaleform {
namespace HeapPT
{
    class  AllocEngine;
}
class MemoryHeapPT : public MemoryHeap
{
public:
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0);
private:
    void* allocMem(UPInt size, UPInt align, const AllocInfo* info);
    HeapPT::AllocEngine*  pEngine;
};
}
namespace Scaleform { namespace HeapPT {
class AllocEngine
{
public:
    void*   Alloc(UPInt size, UPInt alignSize);
};
}}
namespace Scaleform {
inline void* MemoryHeapPT::allocMem(UPInt size, UPInt align, const AllocInfo* info)
{
    void* ptr = pEngine->Alloc(size, align);
    (info);
    return ptr;
}
void* MemoryHeapPT::Alloc(UPInt size, UPInt align, const AllocInfo* info)
{
    if (UseLocks)
    {
        Lock::Locker locker(&HeapLock);
        return allocMem(size, align, info);
    };
    return allocMem(size, align, info);
}
}
}   // namespace ns_Scaleform_MemoryHeapPT_Alloc_HeapPT_MemoryHeap

// @f4 0x1421201b0  Scaleform/kernel/heappt/HeapPT_MemoryHeap.cpp:605
namespace ns_Scaleform_MemoryHeapPT_Alloc_HeapPT_MemoryHeap_2 {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapPT/HeapPT_MemoryHeap.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421201b0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef unsigned long       UInt32;
}
namespace Scaleform {
class Lock
{
    CRITICAL_SECTION cs;
public:
    inline void DoLock()    { ::EnterCriticalSection(&cs); }
    inline void Unlock()    { ::LeaveCriticalSection(&cs); }
public:
    class Locker
    {
    public:
        Lock *pLock;
        inline Locker(Lock *plock)
        { pLock = plock; pLock->DoLock(); }
        inline ~Locker()
        { pLock->Unlock();  }
    };
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
};
template<class T, class B = T> class List
{
private:
    ListNode<B> Root;
};
}
namespace Scaleform {
class SysAllocBase
{
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc
    {
        unsigned        Flags;
        UPInt           MinAlign;
        UPInt           Granularity;
        UPInt           Reserve;
        UPInt           Threshold;
        UPInt           Limit;
        UPInt           HeapId;
        UPInt           Arena;
    };
    struct HeapInfo
    {
        HeapDesc        Desc;
        MemoryHeap*     pParent;
        char*           pName;
    };
protected:
    typedef List<MemoryHeap> ChildListType;
    UPInt               SelfSize;
    unsigned   RefCount;
    UPInt               OwnerThreadId;
    void*               pAutoRelease;
    HeapInfo            Info;
    ChildListType       ChildHeaps;
    mutable Lock        HeapLock;
    bool                UseLocks;
};
}
namespace Scaleform {
namespace HeapPT
{
    class  AllocEngine;
}
class MemoryHeapPT : public MemoryHeap
{
public:
    virtual void*   Alloc(UPInt size, const AllocInfo* info = 0);
private:
    void* allocMem(UPInt size, const AllocInfo* info);
    HeapPT::AllocEngine*  pEngine;
};
}
namespace Scaleform { namespace HeapPT {
class AllocEngine
{
public:
    void*   Alloc(UPInt size);
};
}}
namespace Scaleform {
inline void* MemoryHeapPT::allocMem(UPInt size, const AllocInfo* info)
{
    void* ptr = pEngine->Alloc(size);
    (info);
    return ptr;
}
void* MemoryHeapPT::Alloc(UPInt size, const AllocInfo* info)
{
    if (UseLocks)
    {
        Lock::Locker locker(&HeapLock);
        return allocMem(size, info);
    };
    return allocMem(size, info);
}
}
}   // namespace ns_Scaleform_MemoryHeapPT_Alloc_HeapPT_MemoryHeap_2

// @f4 0x142120320  Scaleform/kernel/heappt/HeapPT_MemoryHeap.cpp:747
namespace ns_Scaleform_MemoryHeapPT_AllocAutoHeap_HeapPT_MemoryHeap_2 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* lpCriticalSection);

namespace Scaleform {
struct AllocInfo {
    unsigned StatId;
};
class Lock {
public:
    void DoLock() { EnterCriticalSection(&cs); }
    void Unlock() { LeaveCriticalSection(&cs); }
    class Locker {
    public:
        Locker(Lock* plock) : pLock(plock) { pLock->DoLock(); }
        ~Locker() { pLock->Unlock(); }
        Lock* pLock;
    };
    char cs[0x28];
};
namespace HeapPT {
class AllocEngine {
public:
    void* Alloc(size_t size);
};
}
class MemoryHeapPT;
struct HeapSegment {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    MemoryHeapPT* pHeap;   // 28
};
struct HeapHeader4 { HeapSegment* Segments[256]; };
struct HeapHeader3 { struct Entry { HeapHeader4* pTable; uint64_t Count; } Entries[256]; };
struct HeapHeader2 { struct Entry { HeapHeader3* pTable; uint64_t Count; } Entries[4096]; };
struct HeapHeader1 { struct Entry { HeapHeader2* pTable; uint64_t Count; } Entries[4096]; };
struct PageTable {
    struct Entry { uint64_t Count; HeapHeader1* pTable; } Entries[4096];
    HeapSegment* GetSegment(size_t addr) const {
        return Entries[addr >> 52].pTable->Entries[(addr >> 40) & 0xfff].pTable->Entries[(addr >> 28) & 0xfff].pTable->Entries[(addr >> 20) & 0xff].pTable->Segments[(addr >> 12) & 0xff];
    }
};
class MemoryHeap {
public:
    virtual ~MemoryHeap();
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
    Lock HeapLock;           // 98
    bool UseLocks;           // c0
};
class MemoryHeapPT : public MemoryHeap {
public:
    virtual void* AllocAutoHeap(const void* thisPtr, size_t size, const AllocInfo* info);
    HeapPT::AllocEngine* pEngine;   // c8
};
}
extern Scaleform::PageTable* Scaleform_HeapPT_GlobalPageTable;   // Scaleform::GlobalPageTable

// src: PC_PDB_2019 0x142120320
void* Scaleform::MemoryHeapPT::AllocAutoHeap(const void* thisPtr, size_t size, const AllocInfo*) {
    MemoryHeapPT* heap = Scaleform_HeapPT_GlobalPageTable->GetSegment(reinterpret_cast<size_t>(thisPtr))->pHeap;
    if (heap->UseLocks) {
        Lock::Locker lock(&heap->HeapLock);
        return heap->pEngine->Alloc(size);
    }
    return heap->pEngine->Alloc(size);
}
}   // namespace ns_Scaleform_MemoryHeapPT_AllocAutoHeap_HeapPT_MemoryHeap_2

// @f4 0x1421204a0  Scaleform/kernel/heappt/HeapPT_MemoryHeap.cpp:198
namespace ns_Scaleform_MemoryHeapPT_CreateHeap {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapPT/HeapPT_MemoryHeap.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421204a0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned long       UInt32;
}
namespace Scaleform {
class Lock
{
    CRITICAL_SECTION cs;
public:
    inline void DoLock()    { ::EnterCriticalSection(&cs); }
    inline void Unlock()    { ::LeaveCriticalSection(&cs); }
public:
    class Locker
    {
    public:
        Lock *pLock;
        inline Locker(Lock *plock)
        { pLock = plock; pLock->DoLock(); }
        inline ~Locker()
        { pLock->Unlock();  }
    };
};
class LockSafe
{
public:
    void DoLock()
    {
        mLock.DoLock();
    }
    void Unlock()
    {
        mLock.Unlock();
    }
    class Locker
    {
    public:
        LockSafe *pLock;
        Locker(LockSafe *lock)
        {
            pLock = lock;
            pLock->DoLock();
        }
        ~Locker()
        {
            pLock->Unlock();
        }
    };
private:
    Lock mLock;
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
};
template<class T, class B = T> class List
{
public:
    typedef T ValueType;
    void PushBack(ValueType* p)
    {
        p->pPrev          =  Root.pPrev;
        p->pNext          = (ValueType*)&Root;
        Root.pPrev->pNext =  p;
        Root.pPrev        =  p;
    }
private:
    ListNode<B> Root;
};
template<class T, class Accessor> class List2
{
public:
    typedef T ValueType;
private:
    ValueType Root;
};
}
namespace Scaleform {
class SysAllocBase
{
};
class SysAllocPaged : public SysAllocBase
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc
    {
        unsigned        Flags;
        UPInt           MinAlign;
        UPInt           Granularity;
        UPInt           Reserve;
        UPInt           Threshold;
        UPInt           Limit;
        UPInt           HeapId;
        UPInt           Arena;
    };
    struct HeapInfo
    {
        HeapDesc        Desc;
        MemoryHeap*     pParent;
        char*           pName;
    };
public:
    virtual UPInt   GetTotalUsedSpace() const = 0;
protected:
    typedef List<MemoryHeap> ChildListType;
    UPInt               SelfSize;
    unsigned   RefCount;
    UPInt               OwnerThreadId;
    void*               pAutoRelease;
    HeapInfo            Info;
    ChildListType       ChildHeaps;
    mutable Lock        HeapLock;
};
}
namespace Scaleform {
namespace Heap
{
    struct HeapSegment;
}
class MemoryHeapPT : public MemoryHeap
{
public:
    virtual MemoryHeap* CreateHeap(const char* name,
                                   const HeapDesc& desc);
};
}
namespace Scaleform {
namespace Heap {
typedef UInt32 UPIntHalf;
enum HeapConstants
{
    Heap_AllowTinyBlocks           = 0x10,
    Heap_AllowDynaSize             = 0x20,
    Heap_StarterGranularity        = 32*1024,
    Heap_StarterHeaderPageSize     = 8*1024,
    Heap_GranulatorHeaderPageSize  = 8*1024,
    Heap_BookkeeperGranularity     = 32*1024,
    Heap_Lv1_PageShift     = 12,
    Heap_Lv2_PageShift     = 20,
    Heap_Lv3_PageShift     = 28,
    Heap_Lv4_PageShift     = 40,
    Heap_Lv5_PageShift     = 52,
    Heap_Lv6_PageShift     = 64,
    Heap_Lv1_TableSize     = 1 << (Heap_Lv2_PageShift - Heap_Lv1_PageShift),
    Heap_Lv2_TableSize     = 1 << (Heap_Lv3_PageShift - Heap_Lv2_PageShift),
    Heap_Lv3_TableSize     = 1 << (Heap_Lv4_PageShift - Heap_Lv3_PageShift),
    Heap_Lv4_TableSize     = 1 << (Heap_Lv5_PageShift - Heap_Lv4_PageShift),
    Heap_Lv5_TableSize     = 1 << (Heap_Lv6_PageShift - Heap_Lv5_PageShift),
    Heap_Root_TableSize    = Heap_Lv5_TableSize,
    Heap_Root_PageShift    = Heap_Lv5_PageShift,
    Heap_PageShift         = Heap_Lv1_PageShift,
    Heap_PageSize          = 1 << Heap_PageShift,
    Heap_PageMask          =      Heap_PageSize-1,
    Heap_SegmentTiny1      = 0,
    Heap_SegmentTiny2      = 1,
    Heap_SegmentTiny3      = 2,
    Heap_SegmentTiny4      = 3,
    Heap_SegmentTiny5      = 4,
    Heap_SegmentTiny6      = 5,
    Heap_SegmentTiny7      = 6,
    Heap_SegmentTiny8      = 7,
    Heap_SegmentBookkeeper = 8,
    Heap_SegmentSystem     = 9,
    Heap_SegmentBitSet     = 10,
    Heap_SegmentUndefined  = 16,
    Heap_MinShift          = 5,
    Heap_MinSize           = 1 << Heap_MinShift,
    Heap_MinMask           =      Heap_MinSize-1,
    Heap_TinyBinSize      = 8,
    Heap_DummyValue
};
}}
namespace Scaleform {
template<class T, class Accessor> class RadixTree
{
public:
    T*  Root;
};
template<class T, class Accessor> class RadixTreeMulti
{
};
}
namespace Scaleform {
namespace HeapPT {
using namespace Heap;
struct HdrPage;
struct TreeSeg
{
    TreeSeg*    AddrParent;
    TreeSeg*    AddrChild[2];
    HdrPage*    Headers;
    UByte*      Buffer;
    UPInt       Size;
    UPInt       UseCount;
    UPIntHalf   HeadBytes;
};
struct DualTNode : ListNode<DualTNode>
{
};
class AllocLite
{
    typedef DualTNode FreeNode;
public:
    struct SizeAccessor
    {
    };
    struct AddrAccessor
    {
    };
private:
    typedef RadixTreeMulti<FreeNode, SizeAccessor>   SizeTreeType;
    typedef RadixTree     <FreeNode, AddrAccessor>   AddrTreeType;
    UPInt           MinShift;
    UPInt           MinSize;
    UPInt           MinMask;
    SizeTreeType    SizeTree;
    AddrTreeType    AddrTree;
    UPInt           FreeBlocks;
};
}}
namespace Scaleform { namespace HeapPT {
class Granulator
{
    typedef TreeSeg Segment;
public:
    struct SegListAccessor
    {
    };
    struct SegTreeAccessor
    {
    };
    typedef List<HdrPage>                           HdrListType;
    typedef List2<Segment, SegListAccessor>         SegListType;
    typedef RadixTree<Segment, SegTreeAccessor>     SegTreeType;
private:
    SysAllocPaged*      pSysAlloc;
    UPInt               Granularity;
    UPInt               HdrPageSize;
    UPInt               HdrCapacity;
    UPInt               MinAlign;
    UPInt               MaxAlign;
    bool                HasRealloc;
    HdrListType         HdrList;
    SegListType         FreeSeg;
    SegTreeType         UsedSeg;
    UPInt               Footprint;
    AllocLite           Allocator;
};
}}
namespace Scaleform { namespace HeapPT {
class Starter
{
private:
    Granulator Allocator;
};
}}
namespace Scaleform { namespace HeapPT {
template<class T, UPInt N> class HeapHeader
{
};
struct HeapHeader1
{
};
typedef HeapHeader<HeapHeader1, Heap_Lv1_TableSize> HeapHeader2;
}}
namespace Scaleform {
namespace HeapPT {
struct BinLNode
{
};
struct BinTNode : BinLNode
{
};
struct ListBin
{
    enum { BinSize = 8*sizeof(UPInt) };
    UPInt       Mask;
    BinLNode*   Roots[BinSize];
};
struct TreeBin
{
    enum
    {
        BinSize   = ListBin::BinSize,
        SizeShift = (sizeof(void*) > 4) ? 6 : 5,
        SizeLimit = (sizeof(void*) > 4) ? 0xFFFFFFFFU : 0xFFFFU
    };
    UPInt       Mask;
    BinTNode*   Roots[BinSize];
};
class FreeBin
{
private:
    ListBin ListBin1;
    ListBin ListBin2;
    TreeBin TreeBin1;
    UPInt   FreeBlocks;
};
}}
namespace Scaleform { namespace HeapPT {
class AllocBitSet1
{
private:
    UPInt   MinAlignShift;
    UPInt   MinAlignMask;
    FreeBin Bin;
};
}}
namespace Scaleform { namespace HeapPT {
class Bookkeeper
{
public:
    typedef List<HeapSegment> SegmentListType;
private:
    SysAllocPaged*      pSysAlloc;
    UPInt               Granularity;
    SegmentListType     SegmentList;
    AllocBitSet1        Allocator;
    UPInt               Footprint;
};
}}
namespace Scaleform { namespace HeapPT {
class SysAllocGranulator : public SysAllocPaged
{
public:
    virtual void*   Alloc(UPInt size, UPInt alignment);
private:
    Granulator* pGranulator;
    UPInt       SysDirectThreshold;
    UPInt       MaxHeapGranularity;
    UPInt       MinAlign;
    UPInt       MaxAlign;
    UPInt       SysDirectFootprint;
    UPInt       PrivateData[32];
};
class SysAllocWrapper : public SysAllocPaged
{
public:
    virtual void*   Alloc(UPInt size, UPInt align);
private:
    SysAllocGranulator  Allocator;
    SysAllocPaged*      pSrcAlloc;
    SysAllocPaged*      pSysAlloc;
    UPInt               SysGranularity;
    UPInt               MinAlign;
    UPInt               UsedSpace;
};
class HeapRoot
{
public:
    MemoryHeapPT*       CreateHeap(const char*  name,
                                   MemoryHeapPT* parent,
                                   const MemoryHeap::HeapDesc& desc);
    LockSafe*           GetLock()     { return &RootLock; }
private:
    SysAllocWrapper     AllocWrapper;
    Starter             AllocStarter;
    Bookkeeper          AllocBookkeeper;
    mutable LockSafe    RootLock;
};
extern HeapRoot* Scaleform_HeapPT_GlobalRoot;
}}
namespace Scaleform {
MemoryHeap* MemoryHeapPT::CreateHeap(const char* name,
                                     const HeapDesc& desc)
{
    MemoryHeap* heap = 0;
    {
        LockSafe::Locker lock(HeapPT::Scaleform_HeapPT_GlobalRoot->GetLock());
        heap = HeapPT::Scaleform_HeapPT_GlobalRoot->CreateHeap(name, this, desc);
        if (heap)
        {
            RefCount++;
        }
    }
    if (heap)
    {
        Lock::Locker lock(&HeapLock);
        ChildHeaps.PushBack(heap);
    }
    return heap;
}
}
}   // namespace ns_Scaleform_MemoryHeapPT_CreateHeap

// @f4 0x142120680  Scaleform/kernel/heappt/HeapPT_MemoryHeap.cpp:674
namespace ns_Scaleform_MemoryHeapPT_Free {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapPT/HeapPT_MemoryHeap.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142120680
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef unsigned long       UInt32;
}
namespace Scaleform {
class Lock
{
    CRITICAL_SECTION cs;
public:
    inline void DoLock()    { ::EnterCriticalSection(&cs); }
    inline void Unlock()    { ::LeaveCriticalSection(&cs); }
public:
    class Locker
    {
    public:
        Lock *pLock;
        inline Locker(Lock *plock)
        { pLock = plock; pLock->DoLock(); }
        inline ~Locker()
        { pLock->Unlock();  }
    };
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
};
template<class T, class B = T> class List
{
private:
    ListNode<B> Root;
};
}
namespace Scaleform {
class SysAllocBase
{
};
class SysAllocPaged : public SysAllocBase
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc
    {
        unsigned        Flags;
        UPInt           MinAlign;
        UPInt           Granularity;
        UPInt           Reserve;
        UPInt           Threshold;
        UPInt           Limit;
        UPInt           HeapId;
        UPInt           Arena;
    };
    struct HeapInfo
    {
        HeapDesc        Desc;
        MemoryHeap*     pParent;
        char*           pName;
    };
    struct LimitHandler
    {
    };
protected:
    virtual ~MemoryHeap() ;
public:
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name,
                                   const HeapDesc& desc) = 0;
    virtual void    SetLimitHandler(LimitHandler* handler) = 0;
    virtual void    SetLimit(UPInt newLimit) = 0;
    virtual void    AddRef() = 0;
    virtual void    Release() = 0;
protected:
    typedef List<MemoryHeap> ChildListType;
    UPInt               SelfSize;
    unsigned   RefCount;
    UPInt               OwnerThreadId;
    void*               pAutoRelease;
    HeapInfo            Info;
    ChildListType       ChildHeaps;
    mutable Lock        HeapLock;
    bool                UseLocks;
};
}
namespace Scaleform {
namespace HeapPT
{
    class  AllocEngine;
}
class MemoryHeapPT : public MemoryHeap
{
public:
    virtual void    Free(void* ptr);
private:
    HeapPT::AllocEngine*  pEngine;
};
}
namespace Scaleform {
namespace Heap {
typedef UInt32 UPIntHalf;
struct HeapSegment : ListNode<HeapSegment>
{
    UPInt           SelfSize;
    UPIntHalf       SegType;
    UPInt           UseCount;
    MemoryHeapPT*   pHeap;
};
enum HeapConstants
{
    Heap_AllowTinyBlocks           = 0x10,
    Heap_AllowDynaSize             = 0x20,
    Heap_StarterGranularity        = 32*1024,
    Heap_StarterHeaderPageSize     = 8*1024,
    Heap_GranulatorHeaderPageSize  = 8*1024,
    Heap_BookkeeperGranularity     = 32*1024,
    Heap_Lv1_PageShift     = 12,
    Heap_Lv2_PageShift     = 20,
    Heap_Lv3_PageShift     = 28,
    Heap_Lv4_PageShift     = 40,
    Heap_Lv5_PageShift     = 52,
    Heap_Lv6_PageShift     = 64,
    Heap_Lv1_TableSize     = 1 << (Heap_Lv2_PageShift - Heap_Lv1_PageShift),
    Heap_Lv2_TableSize     = 1 << (Heap_Lv3_PageShift - Heap_Lv2_PageShift),
    Heap_Lv3_TableSize     = 1 << (Heap_Lv4_PageShift - Heap_Lv3_PageShift),
    Heap_Lv4_TableSize     = 1 << (Heap_Lv5_PageShift - Heap_Lv4_PageShift),
    Heap_Lv5_TableSize     = 1 << (Heap_Lv6_PageShift - Heap_Lv5_PageShift),
    Heap_Root_TableSize    = Heap_Lv5_TableSize,
    Heap_Root_PageShift    = Heap_Lv5_PageShift,
    Heap_PageShift         = Heap_Lv1_PageShift,
    Heap_PageSize          = 1 << Heap_PageShift,
    Heap_PageMask          =      Heap_PageSize-1,
    Heap_SegmentTiny1      = 0,
    Heap_SegmentTiny2      = 1,
    Heap_SegmentTiny3      = 2,
    Heap_SegmentTiny4      = 3,
    Heap_SegmentTiny5      = 4,
    Heap_SegmentTiny6      = 5,
    Heap_SegmentTiny7      = 6,
    Heap_SegmentTiny8      = 7,
    Heap_SegmentBookkeeper = 8,
    Heap_SegmentSystem     = 9,
    Heap_SegmentBitSet     = 10,
    Heap_SegmentUndefined  = 16,
    Heap_MinShift          = 5,
    Heap_MinSize           = 1 << Heap_MinShift,
    Heap_MinMask           =      Heap_MinSize-1,
    Heap_TinyBinSize      = 8,
    Heap_DummyValue
};
}}
namespace Scaleform {
namespace HeapPT {
using namespace Heap;
struct TreeSeg
{
};
}}
namespace Scaleform { namespace HeapPT {
class Starter
{
};
}}
namespace Scaleform { namespace HeapPT {
template<class T, UPInt N> class HeapHeader
{
    T*      pTable;
    UPInt   RefCount;
public:
    T*      GetTable(UPInt i) const     { return &pTable[i];                }
};
struct HeapHeader1
{
    HeapSegment*    pSegment;
};
typedef HeapHeader<HeapHeader1, Heap_Lv1_TableSize> HeapHeader2;
typedef HeapHeader<HeapHeader2, Heap_Lv2_TableSize> HeapHeader3;
typedef HeapHeader<HeapHeader3, Heap_Lv3_TableSize> HeapHeader4;
typedef HeapHeader<HeapHeader4, Heap_Lv4_TableSize> HeapHeader5;
typedef HeapHeader5 HeapHeaderRoot;
class PageTable
{
public:
    inline HeapSegment* GetSegment(UPInt address) const
    {
        UPInt i5 = address >> Heap_Lv5_PageShift;
        UPInt i4 = (address & ((UPInt(1) << Heap_Lv5_PageShift) - 1)) >> Heap_Lv4_PageShift;
        UPInt i3 = (address & ((UPInt(1) << Heap_Lv4_PageShift) - 1)) >> Heap_Lv3_PageShift;
        UPInt i2 = (address & ((UPInt(1) << Heap_Lv3_PageShift) - 1)) >> Heap_Lv2_PageShift;
        UPInt i1 = (address & ((UPInt(1) << Heap_Lv2_PageShift) - 1)) >> Heap_Lv1_PageShift;
        const HeapHeaderRoot*  rootHeader = RootTable + i5;
        return rootHeader->
            GetTable(i4)->
            GetTable(i3)->
            GetTable(i2)->
            GetTable(i1)->pSegment;
    }
private:
    Starter*   pStarter;
    HeapHeaderRoot RootTable[Heap_Root_TableSize];
};
extern PageTable* Scaleform_HeapPT_GlobalPageTable;
}}
namespace Scaleform { namespace HeapPT {
class HeapRoot
{
};
}}
namespace Scaleform { namespace HeapPT {
class AllocEngine
{
public:
    void    Free(HeapSegment* seg, void* ptr);
};
}}
namespace Scaleform {
using namespace Heap;
void  MemoryHeapPT::Free(void* ptr)
{
    if (ptr)
    {
        HeapSegment* seg = HeapPT::Scaleform_HeapPT_GlobalPageTable->GetSegment(UPInt(ptr));
        MemoryHeapPT* heap = seg->pHeap;
        if (heap->UseLocks)
        {
            {
                Lock::Locker locker(&heap->HeapLock);
                heap->pEngine->Free(seg, ptr);
            }
            if (ptr == heap->pAutoRelease)
            {
                heap->Release();
            }
        }
        else
        {;
            heap->pEngine->Free(seg, ptr);
            if (ptr == heap->pAutoRelease)
            {
                heap->Release();
            }
        }
    }
}
}
}   // namespace ns_Scaleform_MemoryHeapPT_Free

// @f4 0x1421207f0  Scaleform/kernel/heappt/HeapPT_MemoryHeap.cpp:224
namespace ns_Scaleform_MemoryHeapPT_GetFootprint {
struct CRITICAL_SECTION
{
    void* DebugInfo;                                        // +0x00
    long LockCount;                                         // +0x08
    long RecursionCount;                                    // +0x0C
    void* OwningThread;                                     // +0x10
    void* LockSemaphore;                                    // +0x18
    unsigned __int64 SpinCount;                             // +0x20
};

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);

class CriticalSectionGuard
{
public:
    explicit CriticalSectionGuard(CRITICAL_SECTION& rLock) : m_pLock(&rLock) { EnterCriticalSection(m_pLock); }
    ~CriticalSectionGuard() { LeaveCriticalSection(m_pLock); }

private:
    CRITICAL_SECTION* m_pLock;
};

namespace Scaleform
{
namespace HeapPT
{
class AllocEngine
{
public:
    unsigned __int64 GetFootprint() const;
};
}

class MemoryHeapPT
{
public:
    virtual unsigned __int64 GetFootprint() const;

    unsigned char m_pad_0008[0x98 - 0x08];                   // +0x008
    mutable CRITICAL_SECTION m_Lock;                        // +0x098
    unsigned char m_pad_00C0[0xC8 - 0xC0];                  // +0x0C0
    HeapPT::AllocEngine* pEngine;                           // +0x0C8
};
}

// src: PC_PDB_2019 0x1421207f0
unsigned __int64 Scaleform::MemoryHeapPT::GetFootprint() const
{
    CriticalSectionGuard kGuard(m_Lock);

    return pEngine->GetFootprint();
}
}   // namespace ns_Scaleform_MemoryHeapPT_GetFootprint

// @f4 0x142120aa0  Scaleform/kernel/heappt/HeapPT_MemoryHeap.cpp:256
namespace ns_Scaleform_MemoryHeapPT_GetTotalUsedSpace {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapPT/HeapPT_MemoryHeap.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142120aa0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef unsigned long       UInt32;
}
namespace Scaleform {
class Lock
{
    CRITICAL_SECTION cs;
public:
    inline void DoLock()    { ::EnterCriticalSection(&cs); }
    inline void Unlock()    { ::LeaveCriticalSection(&cs); }
public:
    class Locker
    {
    public:
        Lock *pLock;
        inline Locker(Lock *plock)
        { pLock = plock; pLock->DoLock(); }
        inline ~Locker()
        { pLock->Unlock();  }
    };
};
}
namespace Scaleform {
class StatBag
{
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
};
template<class T, class B = T> class List
{
public:
    typedef T ValueType;
    const ValueType* GetFirst() const { return Root.pNext; }
    bool IsNull (const ValueType* p) const { return p == (const T*)(const B*)&Root; }
private:
    ListNode<B> Root;
};
}
namespace Scaleform {
class SysAllocBase
{
};
class SysAllocPaged : public SysAllocBase
{
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    enum HeapFlags
    {
        Heap_ThreadUnsafe       = 0x0001,
        Heap_FastTinyBlocks     = 0x0002,
        Heap_FixedGranularity   = 0x0004,
        Heap_Root               = 0x0008,
        Heap_NoDebugInfo        = 0x0010,
        Heap_UserDebug          = 0x1000
    };
    struct HeapDesc
    {
        unsigned        Flags;
        UPInt           MinAlign;
        UPInt           Granularity;
        UPInt           Reserve;
        UPInt           Threshold;
        UPInt           Limit;
        UPInt           HeapId;
        UPInt           Arena;
    };
    struct HeapInfo
    {
        HeapDesc        Desc;
        MemoryHeap*     pParent;
        char*           pName;
    };
    struct LimitHandler
    {
    };
protected:
    virtual ~MemoryHeap() ;
public:
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name,
                                   const HeapDesc& desc) = 0;
    virtual void    SetLimitHandler(LimitHandler* handler) = 0;
    virtual void    SetLimit(UPInt newLimit) = 0;
    virtual void    AddRef() = 0;
    virtual void    Release() = 0;
    virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void*   Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void    Free(void* ptr) = 0;
    virtual void*   AllocAutoHeap(const void *thisPtr, UPInt size,
                                  const AllocInfo* info = 0) = 0;
    virtual void*   AllocAutoHeap(const void *thisPtr, UPInt size, UPInt align,
                                  const AllocInfo* info = 0) = 0;
    virtual MemoryHeap* GetAllocHeap(const void *thisPtr) = 0;
    virtual UPInt   GetUsableSize(const void* ptr) = 0;
    virtual void* AllocSysDirect(UPInt size) = 0;
    virtual void  FreeSysDirect(void* ptr, UPInt size) = 0;
    virtual bool GetStats(StatBag* bag) = 0;
    virtual UPInt   GetFootprint() const = 0;
    virtual UPInt   GetTotalFootprint() const = 0;
    virtual UPInt   GetUsedSpace() const = 0;
    virtual UPInt   GetTotalUsedSpace() const = 0;
protected:
    typedef List<MemoryHeap> ChildListType;
    UPInt               SelfSize;
    unsigned   RefCount;
    UPInt               OwnerThreadId;
    void*               pAutoRelease;
    HeapInfo            Info;
    ChildListType       ChildHeaps;
    mutable Lock        HeapLock;
    bool                UseLocks;
};
}
namespace Scaleform {
namespace HeapPT
{
    class  AllocEngine;
}
class MemoryHeapPT : public MemoryHeap
{
public:
    virtual UPInt   GetTotalUsedSpace() const;
private:
    HeapPT::AllocEngine*  pEngine;
};
}
namespace Scaleform { namespace HeapPT {
class AllocEngine
{
public:
    UPInt   GetUsedSpace() const;
};
}}
namespace Scaleform {
UPInt MemoryHeapPT::GetTotalUsedSpace() const
{
    Lock::Locker lock(&HeapLock);
    UPInt space = 0;
    if (!(Info.Desc.Flags & MemoryHeap::Heap_UserDebug))
    {
        space = pEngine->GetUsedSpace();
    }
    const MemoryHeap* heap = ChildHeaps.GetFirst();
    while(!ChildHeaps.IsNull(heap))
    {
        space += heap->GetTotalUsedSpace();
        heap = heap->pNext;
    }
    return space;
}
}
}   // namespace ns_Scaleform_MemoryHeapPT_GetTotalUsedSpace

// @f4 0x142120b40  Scaleform/kernel/heappt/HeapPT_MemoryHeap.cpp:815
namespace ns_Scaleform_MemoryHeapPT_GetUsableSize {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapPT/HeapPT_MemoryHeap.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142120b40
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef unsigned long       UInt32;
}
namespace Scaleform {
class Lock
{
    CRITICAL_SECTION cs;
public:
    inline void DoLock()    { ::EnterCriticalSection(&cs); }
    inline void Unlock()    { ::LeaveCriticalSection(&cs); }
public:
    class Locker
    {
    public:
        Lock *pLock;
        inline Locker(Lock *plock)
        { pLock = plock; pLock->DoLock(); }
        inline ~Locker()
        { pLock->Unlock();  }
    };
};
}
namespace Scaleform {
class Stat
{
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
};
template<class T, class B = T> class List
{
private:
    ListNode<B> Root;
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc
    {
        unsigned        Flags;
        UPInt           MinAlign;
        UPInt           Granularity;
        UPInt           Reserve;
        UPInt           Threshold;
        UPInt           Limit;
        UPInt           HeapId;
        UPInt           Arena;
    };
    struct HeapInfo
    {
        HeapDesc        Desc;
        MemoryHeap*     pParent;
        char*           pName;
    };
protected:
    typedef List<MemoryHeap> ChildListType;
    UPInt               SelfSize;
    unsigned   RefCount;
    UPInt               OwnerThreadId;
    void*               pAutoRelease;
    HeapInfo            Info;
    ChildListType       ChildHeaps;
    mutable Lock        HeapLock;
    bool                UseLocks;
};
}
namespace Scaleform {
namespace HeapPT
{
    class  AllocEngine;
}
class MemoryHeapPT : public MemoryHeap
{
public:
    virtual UPInt   GetUsableSize(const void* ptr);
private:
    HeapPT::AllocEngine*  pEngine;
};
}
namespace Scaleform {
namespace Heap {
typedef UInt32 UPIntHalf;
struct HeapSegment : ListNode<HeapSegment>
{
    UPInt           SelfSize;
    UPIntHalf       SegType;
    UPInt           UseCount;
    MemoryHeapPT*   pHeap;
};
enum HeapConstants
{
    Heap_AllowTinyBlocks           = 0x10,
    Heap_AllowDynaSize             = 0x20,
    Heap_StarterGranularity        = 32*1024,
    Heap_StarterHeaderPageSize     = 8*1024,
    Heap_GranulatorHeaderPageSize  = 8*1024,
    Heap_BookkeeperGranularity     = 32*1024,
    Heap_Lv1_PageShift     = 12,
    Heap_Lv2_PageShift     = 20,
    Heap_Lv3_PageShift     = 28,
    Heap_Lv4_PageShift     = 40,
    Heap_Lv5_PageShift     = 52,
    Heap_Lv6_PageShift     = 64,
    Heap_Lv1_TableSize     = 1 << (Heap_Lv2_PageShift - Heap_Lv1_PageShift),
    Heap_Lv2_TableSize     = 1 << (Heap_Lv3_PageShift - Heap_Lv2_PageShift),
    Heap_Lv3_TableSize     = 1 << (Heap_Lv4_PageShift - Heap_Lv3_PageShift),
    Heap_Lv4_TableSize     = 1 << (Heap_Lv5_PageShift - Heap_Lv4_PageShift),
    Heap_Lv5_TableSize     = 1 << (Heap_Lv6_PageShift - Heap_Lv5_PageShift),
    Heap_Root_TableSize    = Heap_Lv5_TableSize,
    Heap_Root_PageShift    = Heap_Lv5_PageShift,
    Heap_PageShift         = Heap_Lv1_PageShift,
    Heap_PageSize          = 1 << Heap_PageShift,
    Heap_PageMask          =      Heap_PageSize-1,
    Heap_SegmentTiny1      = 0,
    Heap_SegmentTiny2      = 1,
    Heap_SegmentTiny3      = 2,
    Heap_SegmentTiny4      = 3,
    Heap_SegmentTiny5      = 4,
    Heap_SegmentTiny6      = 5,
    Heap_SegmentTiny7      = 6,
    Heap_SegmentTiny8      = 7,
    Heap_SegmentBookkeeper = 8,
    Heap_SegmentSystem     = 9,
    Heap_SegmentBitSet     = 10,
    Heap_SegmentUndefined  = 16,
    Heap_MinShift          = 5,
    Heap_MinSize           = 1 << Heap_MinShift,
    Heap_MinMask           =      Heap_MinSize-1,
    Heap_TinyBinSize      = 8,
    Heap_DummyValue
};
}}
namespace Scaleform {
namespace HeapPT {
using namespace Heap;
struct TreeSeg
{
};
}}
namespace Scaleform { namespace HeapPT {
class Starter
{
};
}}
namespace Scaleform { namespace HeapPT {
template<class T, UPInt N> class HeapHeader
{
    T*      pTable;
    UPInt   RefCount;
public:
    T*      GetTable(UPInt i) const     { return &pTable[i];                }
};
struct HeapHeader1
{
    HeapSegment*    pSegment;
};
typedef HeapHeader<HeapHeader1, Heap_Lv1_TableSize> HeapHeader2;
typedef HeapHeader<HeapHeader2, Heap_Lv2_TableSize> HeapHeader3;
typedef HeapHeader<HeapHeader3, Heap_Lv3_TableSize> HeapHeader4;
typedef HeapHeader<HeapHeader4, Heap_Lv4_TableSize> HeapHeader5;
typedef HeapHeader5 HeapHeaderRoot;
class PageTable
{
public:
    inline HeapSegment* GetSegment(UPInt address) const
    {
        UPInt i5 = address >> Heap_Lv5_PageShift;
        UPInt i4 = (address & ((UPInt(1) << Heap_Lv5_PageShift) - 1)) >> Heap_Lv4_PageShift;
        UPInt i3 = (address & ((UPInt(1) << Heap_Lv4_PageShift) - 1)) >> Heap_Lv3_PageShift;
        UPInt i2 = (address & ((UPInt(1) << Heap_Lv3_PageShift) - 1)) >> Heap_Lv2_PageShift;
        UPInt i1 = (address & ((UPInt(1) << Heap_Lv2_PageShift) - 1)) >> Heap_Lv1_PageShift;
        const HeapHeaderRoot*  rootHeader = RootTable + i5;
        return rootHeader->
            GetTable(i4)->
            GetTable(i3)->
            GetTable(i2)->
            GetTable(i1)->pSegment;
    }
private:
    Starter*   pStarter;
    HeapHeaderRoot RootTable[Heap_Root_TableSize];
};
extern PageTable* Scaleform_HeapPT_GlobalPageTable;
}}
namespace Scaleform { namespace HeapPT {
class AllocEngine
{
public:
    UPInt   GetUsableSize(HeapSegment* seg, const void* ptr);
};
}}
namespace Scaleform {
using namespace Heap;
UPInt MemoryHeapPT::GetUsableSize(const void* ptr)
{
    HeapSegment* seg = HeapPT::Scaleform_HeapPT_GlobalPageTable->GetSegment(UPInt(ptr));
    MemoryHeapPT* heap = seg->pHeap;
    if (heap->UseLocks)
    {
        Lock::Locker locker(&heap->HeapLock);
        return heap->pEngine->GetUsableSize(seg, ptr);
    }
    return heap->pEngine->GetUsableSize(seg, ptr);
}
}
}   // namespace ns_Scaleform_MemoryHeapPT_GetUsableSize

// @f4 0x142120c30  Scaleform/kernel/heappt/HeapPT_MemoryHeap.cpp:249
namespace ns_Scaleform_MemoryHeapPT_GetUsedSpace {
struct CRITICAL_SECTION
{
    void* DebugInfo;                                        // +0x00
    long LockCount;                                         // +0x08
    long RecursionCount;                                    // +0x0C
    void* OwningThread;                                     // +0x10
    void* LockSemaphore;                                    // +0x18
    unsigned __int64 SpinCount;                             // +0x20
};

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);

class CriticalSectionGuard
{
public:
    explicit CriticalSectionGuard(CRITICAL_SECTION& rLock) : m_pLock(&rLock) { EnterCriticalSection(m_pLock); }
    ~CriticalSectionGuard() { LeaveCriticalSection(m_pLock); }

private:
    CRITICAL_SECTION* m_pLock;
};

namespace Scaleform
{
namespace HeapPT
{
class AllocEngine
{
public:
    unsigned __int64 GetUsedSpace() const;
};
}

class MemoryHeapPT
{
public:
    virtual unsigned __int64 GetUsedSpace() const;

    unsigned char m_pad_0008[0x98 - 0x08];                   // +0x008
    mutable CRITICAL_SECTION m_Lock;                        // +0x098
    unsigned char m_pad_00C0[0xC8 - 0xC0];                  // +0x0C0
    HeapPT::AllocEngine* pEngine;                           // +0x0C8
};
}

// src: PC_PDB_2019 0x142120c30
unsigned __int64 Scaleform::MemoryHeapPT::GetUsedSpace() const
{
    CriticalSectionGuard kGuard(m_Lock);

    return pEngine->GetUsedSpace();
}
}   // namespace ns_Scaleform_MemoryHeapPT_GetUsedSpace

// @f4 0x142120cc0  Scaleform/kernel/heappt/HeapPT_MemoryHeap.cpp:645
namespace ns_Scaleform_MemoryHeapPT_Realloc {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapPT/HeapPT_MemoryHeap.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142120cc0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef unsigned long       UInt32;
}
namespace Scaleform {
class Lock
{
    CRITICAL_SECTION cs;
public:
    inline void DoLock()    { ::EnterCriticalSection(&cs); }
    inline void Unlock()    { ::LeaveCriticalSection(&cs); }
public:
    class Locker
    {
    public:
        Lock *pLock;
        inline Locker(Lock *plock)
        { pLock = plock; pLock->DoLock(); }
        inline ~Locker()
        { pLock->Unlock();  }
    };
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
};
template<class T, class B = T> class List
{
private:
    ListNode<B> Root;
};
}
namespace Scaleform {
class SysAllocBase
{
};
class SysAllocPaged : public SysAllocBase
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc
    {
        unsigned        Flags;
        UPInt           MinAlign;
        UPInt           Granularity;
        UPInt           Reserve;
        UPInt           Threshold;
        UPInt           Limit;
        UPInt           HeapId;
        UPInt           Arena;
    };
    struct HeapInfo
    {
        HeapDesc        Desc;
        MemoryHeap*     pParent;
        char*           pName;
    };
protected:
    typedef List<MemoryHeap> ChildListType;
    UPInt               SelfSize;
    unsigned   RefCount;
    UPInt               OwnerThreadId;
    void*               pAutoRelease;
    HeapInfo            Info;
    ChildListType       ChildHeaps;
    mutable Lock        HeapLock;
    bool                UseLocks;
};
}
namespace Scaleform {
namespace HeapPT
{
    class  AllocEngine;
}
namespace Heap
{
    struct HeapSegment;
}
class MemoryHeapPT : public MemoryHeap
{
public:
    virtual void*   Realloc(void* oldPtr, UPInt newSize);
private:
    void* reallocMem(Heap::HeapSegment* seg, void* oldPtr, UPInt newSize);
    HeapPT::AllocEngine*  pEngine;
};
}
namespace Scaleform {
namespace Heap {
typedef UInt32 UPIntHalf;
struct HeapSegment : ListNode<HeapSegment>
{
    UPInt           SelfSize;
    UPIntHalf       SegType;
    UPInt           UseCount;
    MemoryHeapPT*   pHeap;
};
enum HeapConstants
{
    Heap_AllowTinyBlocks           = 0x10,
    Heap_AllowDynaSize             = 0x20,
    Heap_StarterGranularity        = 32*1024,
    Heap_StarterHeaderPageSize     = 8*1024,
    Heap_GranulatorHeaderPageSize  = 8*1024,
    Heap_BookkeeperGranularity     = 32*1024,
    Heap_Lv1_PageShift     = 12,
    Heap_Lv2_PageShift     = 20,
    Heap_Lv3_PageShift     = 28,
    Heap_Lv4_PageShift     = 40,
    Heap_Lv5_PageShift     = 52,
    Heap_Lv6_PageShift     = 64,
    Heap_Lv1_TableSize     = 1 << (Heap_Lv2_PageShift - Heap_Lv1_PageShift),
    Heap_Lv2_TableSize     = 1 << (Heap_Lv3_PageShift - Heap_Lv2_PageShift),
    Heap_Lv3_TableSize     = 1 << (Heap_Lv4_PageShift - Heap_Lv3_PageShift),
    Heap_Lv4_TableSize     = 1 << (Heap_Lv5_PageShift - Heap_Lv4_PageShift),
    Heap_Lv5_TableSize     = 1 << (Heap_Lv6_PageShift - Heap_Lv5_PageShift),
    Heap_Root_TableSize    = Heap_Lv5_TableSize,
    Heap_Root_PageShift    = Heap_Lv5_PageShift,
    Heap_PageShift         = Heap_Lv1_PageShift,
    Heap_PageSize          = 1 << Heap_PageShift,
    Heap_PageMask          =      Heap_PageSize-1,
    Heap_SegmentTiny1      = 0,
    Heap_SegmentTiny2      = 1,
    Heap_SegmentTiny3      = 2,
    Heap_SegmentTiny4      = 3,
    Heap_SegmentTiny5      = 4,
    Heap_SegmentTiny6      = 5,
    Heap_SegmentTiny7      = 6,
    Heap_SegmentTiny8      = 7,
    Heap_SegmentBookkeeper = 8,
    Heap_SegmentSystem     = 9,
    Heap_SegmentBitSet     = 10,
    Heap_SegmentUndefined  = 16,
    Heap_MinShift          = 5,
    Heap_MinSize           = 1 << Heap_MinShift,
    Heap_MinMask           =      Heap_MinSize-1,
    Heap_TinyBinSize      = 8,
    Heap_DummyValue
};
}}
namespace Scaleform {
template<class T, class Accessor> class RadixTree
{
};
}
namespace Scaleform {
namespace HeapPT {
using namespace Heap;
struct DualTNode : ListNode<DualTNode>
{
};
}}
namespace Scaleform { namespace HeapPT {
class Starter
{
};
}}
namespace Scaleform { namespace HeapPT {
template<class T, UPInt N> class HeapHeader
{
    T*      pTable;
    UPInt   RefCount;
public:
    T*      GetTable(UPInt i) const     { return &pTable[i];                }
};
struct HeapHeader1
{
    HeapSegment*    pSegment;
};
typedef HeapHeader<HeapHeader1, Heap_Lv1_TableSize> HeapHeader2;
typedef HeapHeader<HeapHeader2, Heap_Lv2_TableSize> HeapHeader3;
typedef HeapHeader<HeapHeader3, Heap_Lv3_TableSize> HeapHeader4;
typedef HeapHeader<HeapHeader4, Heap_Lv4_TableSize> HeapHeader5;
typedef HeapHeader5 HeapHeaderRoot;
class PageTable
{
public:
    inline HeapSegment* GetSegment(UPInt address) const
    {
        UPInt i5 = address >> Heap_Lv5_PageShift;
        UPInt i4 = (address & ((UPInt(1) << Heap_Lv5_PageShift) - 1)) >> Heap_Lv4_PageShift;
        UPInt i3 = (address & ((UPInt(1) << Heap_Lv4_PageShift) - 1)) >> Heap_Lv3_PageShift;
        UPInt i2 = (address & ((UPInt(1) << Heap_Lv3_PageShift) - 1)) >> Heap_Lv2_PageShift;
        UPInt i1 = (address & ((UPInt(1) << Heap_Lv2_PageShift) - 1)) >> Heap_Lv1_PageShift;
        const HeapHeaderRoot*  rootHeader = RootTable + i5;
        return rootHeader->
            GetTable(i4)->
            GetTable(i3)->
            GetTable(i2)->
            GetTable(i1)->pSegment;
    }
private:
    Starter*   pStarter;
    HeapHeaderRoot RootTable[Heap_Root_TableSize];
};
extern PageTable* Scaleform_HeapPT_GlobalPageTable;
}}
namespace Scaleform { namespace HeapPT {
class HeapRoot
{
};
}}
namespace Scaleform { namespace HeapPT {
class AllocEngine
{
public:
    void*   Realloc(HeapSegment* seg, void* oldPtr, UPInt newSize);
};
}}
namespace Scaleform {
using namespace Heap;
inline void* MemoryHeapPT::reallocMem(HeapSegment* seg, void* oldPtr, UPInt newSize)
{
    void* newPtr = pEngine->Realloc(seg, oldPtr, newSize);
    if (newPtr)
    {
    }
    return newPtr;
}
void* MemoryHeapPT::Realloc(void* oldPtr, UPInt newSize)
{
    HeapSegment* seg = HeapPT::Scaleform_HeapPT_GlobalPageTable->GetSegment(UPInt(oldPtr));
    MemoryHeapPT* heap = seg->pHeap;
    if (heap->UseLocks)
    {
        Lock::Locker locker(&heap->HeapLock);
        return heap->reallocMem(seg, oldPtr, newSize);
    };
    return heap->reallocMem(seg, oldPtr, newSize);
}
}
}   // namespace ns_Scaleform_MemoryHeapPT_Realloc

// @f4 0x142120db0  Scaleform/kernel/heappt/HeapPT_MemoryHeap.cpp:305
namespace ns_Scaleform_MemoryHeapPT_Release {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);

struct Lock
{
    uint8_t cs[40];
    void DoLock() { EnterCriticalSection(cs); }
    void Unlock() { LeaveCriticalSection(cs); }
};

struct Locker
{
    Lock* pLock;
    Locker(Lock* lock) : pLock(lock) { pLock->DoLock(); }
    ~Locker() { pLock->Unlock(); }
};

struct HeapRoot
{
    uint8_t pad0[0x888];
    Lock lock;
};

extern HeapRoot* Scaleform_HeapPT_GlobalRoot;
void Scaleform_HeapPT_HeapRoot_DestroyHeap(HeapRoot*, void*) throw();

struct MemoryHeapPT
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
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32() throw();

    void Release();

    MemoryHeapPT* pPrev;
    MemoryHeapPT* pNext;
    uint8_t pad18[0x8];
    volatile uint32_t refCount;
    uint8_t pad24[0x54];
    MemoryHeapPT* pOwner;
    uint8_t pad80[0x18];
    Lock lock;
};

void MemoryHeapPT::Release()
{
    MemoryHeapPT* owner = pOwner;
    if (owner)
    {
        Locker lock1(&owner->lock);
        Locker lock2(&Scaleform_HeapPT_GlobalRoot->lock);
        if (--refCount == 0)
        {
            vf32();
            pPrev->pNext = pNext;
            pNext->pPrev = pPrev;
            Scaleform_HeapPT_HeapRoot_DestroyHeap(Scaleform_HeapPT_GlobalRoot, this);
        }
        else
        {
            owner = 0;
        }
    }
    else
    {
        Locker lock2(&Scaleform_HeapPT_GlobalRoot->lock);
        --refCount;
    }
    if (owner)
    {
        owner->vf8();
    }
}
}   // namespace ns_Scaleform_MemoryHeapPT_Release

// @f4 0x142120eb0  Scaleform/kernel/heappt/HeapPT_MemoryHeap.cpp:142
namespace ns_Scaleform_MemoryHeap_ReleaseRootHeapPT {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* cs);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* cs);

namespace Scaleform {

class MemoryHeap
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v1a(); virtual void v1b();
    virtual void v1c();
    virtual void Release();                 // 0xe8
    virtual void v1e(); virtual void v1f();
    virtual bool IsEmpty();                 // 0x100

    static bool ReleaseRootHeapPT();
};

}

namespace Scaleform {
class Lock
{
public:
    char cs[0x28];
    void DoLock() { EnterCriticalSection(cs); }
    void Unlock() { LeaveCriticalSection(cs); }
    struct Locker
    {
        Lock* pLock;
        Locker(Lock* p) : pLock(p) { pLock->DoLock(); }
        ~Locker() { pLock->Unlock(); }
    };
};
}
struct GlobalRootImpl
{
    char pad00[0x888];
    Scaleform::Lock lock;                   // 0x888
};

extern GlobalRootImpl* Scaleform_HeapPT_GlobalRoot;
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

// src: PC_PDB_2019 0x142120eb0
bool Scaleform::MemoryHeap::ReleaseRootHeapPT()
{
    GlobalRootImpl* root = Scaleform_HeapPT_GlobalRoot;
    if (!root)
        return true;
    Scaleform::Lock::Locker locker(&root->lock);
    bool result;
    if (!Scaleform_Memory_pGlobalHeap)
    {
        result = true;
    }
    else
    {
        result = !Scaleform_Memory_pGlobalHeap->IsEmpty();
        Scaleform_Memory_pGlobalHeap->Release();
        Scaleform_Memory_pGlobalHeap = 0;
    }
    return result;
}
}   // namespace ns_Scaleform_MemoryHeap_ReleaseRootHeapPT

// @f4 0x142120f40  Scaleform/kernel/heappt/HeapPT_MemoryHeap.cpp:281
namespace ns_Scaleform_MemoryHeapPT_SetLimit {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapPT/HeapPT_MemoryHeap.cpp, MemoryHeapPT::SetLimit
// src: PC_PDB_2019 0x142120f40
namespace Scaleform {

typedef unsigned __int64 UPInt;

struct CRITICAL_SECTION {
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned __int64 SpinCount;
};
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION*);

class Lock {
public:
    CRITICAL_SECTION cs;
    void DoLock() { EnterCriticalSection(&cs); }
    void Unlock() { LeaveCriticalSection(&cs); }
    class Locker {
    public:
        Lock* pLock;
        inline Locker(Lock* plock) { pLock = plock; pLock->DoLock(); }
        inline ~Locker() { pLock->Unlock(); }
    };
};

namespace HeapPT {

class AllocEngine
{
public:
    UPInt SetLimit(UPInt lim);
    UPInt GetFootprint() const;
};

}

class MemoryHeap
{
public:
    virtual ~MemoryHeap() {}
};

class MemoryHeapPT : public MemoryHeap
{
public:
    virtual void SetLimit(UPInt newLimit);
private:
    char                        pad0[0x58];
    struct { struct { UPInt Limit; } Desc; } Info;
    char                        pad1[0x30];
    Lock                        HeapLock;
    char                        pad2[8];
    HeapPT::AllocEngine*        pEngine;
};

void MemoryHeapPT::SetLimit(UPInt newLimit)
{
    Lock::Locker locker(&HeapLock);
    if (newLimit < Info.Desc.Limit)
    {
        if (newLimit < pEngine->GetFootprint())
            newLimit = pEngine->GetFootprint();
    }
    Info.Desc.Limit = pEngine->SetLimit(newLimit);
}

}
}   // namespace ns_Scaleform_MemoryHeapPT_SetLimit

// @f4 0x142121140  Scaleform/kernel/heappt/HeapPT_MemoryHeap.cpp:989
namespace ns_Scaleform_MemoryHeapPT_checkIntegrity {
struct MemoryHeap {
    virtual void v00(); virtual void CreateArena(); virtual void DestroyArena(); virtual void ArenaIsEmpty(); virtual void CreateHeap(); virtual void SetLimitHandler(); virtual void SetLimit(); virtual void AddRef();
    virtual void Release(); virtual void v09(); virtual void v10(); virtual void Realloc(); virtual void Free(); virtual void v13(); virtual void v14(); virtual void GetAllocHeap();
    virtual void GetUsableSize(); virtual void AllocSysDirect(); virtual void FreeSysDirect(); virtual void GetStats(); virtual void GetFootprint(); virtual void GetTotalFootprint(); virtual void GetUsedSpace(); virtual void GetTotalUsedSpace();
    virtual void GetRootStats(); virtual void VisitMem(); virtual void VisitRootSegments(); virtual void VisitHeapSegments(); virtual void SetTracer(); virtual void destroyItself(); virtual void ultimateCheck(); virtual void v31();
    virtual void v32(); virtual void Update();
};
struct ItemBase { void* vt; ListNode node; };
struct Timer { char pad[0x28]; void* arg; char pad2[8]; char clock[8]; void Scaleform_HeapPT_FreeBin_CheckIntegrity(void*); };
inline MemoryHeap* ToItem(ListNode* n) { return n ? (MemoryHeap*)((char*)n - 8) : 0; }
struct Locker {
    CRITICAL_SECTION* cs;
    Locker(CRITICAL_SECTION* c) throw() : cs(c) { EnterCriticalSection(cs); }
    ~Locker() throw() { LeaveCriticalSection(cs); }
};
struct MemoryHeapPT {
    char pad[0x88]; ListNode root; CRITICAL_SECTION cs; void* pad3; Timer* timer;
    void Scaleform_MemoryHeapPT_checkIntegrity();
};
void Scaleform_HeapPT_FreeBin_CheckIntegrity(void*, void*);
void MemoryHeapPT::Scaleform_MemoryHeapPT_checkIntegrity() {
    Locker lock(&cs);
    Scaleform_HeapPT_FreeBin_CheckIntegrity(timer->clock, timer->arg);
    for (MemoryHeap* p = (MemoryHeap*)root.next; p != ToItem(&root); p = (MemoryHeap*)((ItemBase*)p)->node.next) p->Update();
}
}   // namespace ns_Scaleform_MemoryHeapPT_checkIntegrity

// @f4 0x142121250  Scaleform/kernel/heappt/HeapPT_MemoryHeap.cpp:963
namespace ns_Scaleform_MemoryHeapPT_getUserDebugStats {
namespace Scaleform
{
namespace MemoryHeap
{
struct RootStats
{
    uint64_t SysMemFootprint;
    uint64_t SysMemUsedSpace;
    uint64_t PageMapFootprint;
    uint64_t PageMapUsedSpace;
    uint64_t BookkeepingFootprint;
    uint64_t BookkeepingUsedSpace;
    uint64_t DebugInfoFootprint;
    uint64_t DebugInfoUsedSpace;
    uint64_t UserDebugFootprint;
    uint64_t UserDebugUsedSpace;
};
}

namespace HeapPT
{
struct AllocEngine
{
};
}

struct CriticalSection
{
    uint64_t opaque[5];
};

extern "C" __declspec(dllimport) void EnterCriticalSection(CriticalSection* section);
extern "C" __declspec(dllimport) void LeaveCriticalSection(CriticalSection* section);

struct ScopedLock
{
    CriticalSection* section;

    ScopedLock(CriticalSection* s) : section(s) { EnterCriticalSection(section); }
    ~ScopedLock() { LeaveCriticalSection(section); }
};

struct DebugNode
{
    void** vfptr;
    uint64_t marker;
    DebugNode* next;
};

uint64_t Scaleform_HeapPT_AllocEngine_GetFootprint(HeapPT::AllocEngine* engine);
uint64_t Scaleform_HeapPT_AllocEngine_GetUsedSpace(HeapPT::AllocEngine* engine);

struct MemoryHeapPT
{
    virtual void getUserDebugStats(MemoryHeap::RootStats* stats) const;

    uint64_t pad08[6];
    uint32_t flags;
    uint32_t pad3c;
    uint64_t pad40[8];
    uint64_t endSentinel;
    uint64_t marker;
    DebugNode* head;
    CriticalSection criticalSection;
    uint64_t padC0;
    HeapPT::AllocEngine* engine;
};
}

void Scaleform::MemoryHeapPT::getUserDebugStats(MemoryHeap::RootStats* stats) const // src: PC_PDB_2019 0x142121250
{
    Scaleform::ScopedLock lock(&const_cast<MemoryHeapPT*>(this)->criticalSection);

    if (this->flags & 0x1000)
    {
        stats->UserDebugFootprint += Scaleform_HeapPT_AllocEngine_GetFootprint(this->engine);
        stats->UserDebugUsedSpace += Scaleform_HeapPT_AllocEngine_GetUsedSpace(this->engine);
    }

    Scaleform::DebugNode* node = this->head;
    uint64_t* endMark = &const_cast<MemoryHeapPT*>(this)->marker;
    while (node != (endMark ? reinterpret_cast<Scaleform::DebugNode*>(endMark - 1) : nullptr))
    {
        typedef void (*AddStatsFn)(Scaleform::DebugNode*, MemoryHeap::RootStats*);
        reinterpret_cast<AddStatsFn>(node->vfptr[34])(node, stats);
        node = node->next;
    }
}
}   // namespace ns_Scaleform_MemoryHeapPT_getUserDebugStats

// @f4 0x142121370  Scaleform/kernel/heappt/HeapPT_MemoryHeap.cpp:839
namespace ns_Scaleform_MemoryHeapPT_releaseCachedMem {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapPT/HeapPT_MemoryHeap.cpp, MemoryHeapPT::releaseCachedMem
// src: PC_PDB_2019 0x142121370
// Scaleform GFx is copyright Autodesk and used under the library's licence; see its LICENSE.

struct CRITICAL_SECTION {
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned __int64 SpinCount;
};
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION*);

namespace Scaleform {

class Lock {
public:
    CRITICAL_SECTION cs;
    void DoLock() { EnterCriticalSection(&cs); }
    void Unlock() { LeaveCriticalSection(&cs); }

    class Locker {
    public:
        Lock* pLock;
        Locker(Lock* plock) : pLock(plock) { pLock->DoLock(); }
        ~Locker() { pLock->Unlock(); }
    };
};

template<class T> struct ListNode {
    T* pPrev;
    T* pNext;
};

template<class T, class B = T> class List {
public:
    ListNode<B> Root;
    T* GetFirst() const { return Root.pNext; }
    T* GetNext(const T* p) const { return p->pNext; }
    bool IsNull(const T* p) const { return (p == (const T*)&Root); }
};

class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    virtual ~MemoryHeap() {}
    virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08();
    virtual void v09(); virtual void v10(); virtual void v11(); virtual void v12();
    virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16();
    virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20();
    virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28();
    virtual void v29(); virtual void v30();
    virtual void releaseCachedMem();

    char                  pre[0x70];
    List<MemoryHeap>      ChildHeaps;
    Lock                  HeapLock;
    char                  post[0x8];
};

namespace HeapPT {
class AllocEngine {
public:
    void ReleaseCachedMem();
};
}

class MemoryHeapPT : public MemoryHeap
{
public:
    virtual void releaseCachedMem();
    HeapPT::AllocEngine*  pEngine;
};

void MemoryHeapPT::releaseCachedMem()
{
    Lock::Locker locker(&HeapLock);
    MemoryHeap* heap = ChildHeaps.GetFirst();
    while(!ChildHeaps.IsNull(heap))
    {
        heap->releaseCachedMem();
        heap = heap->pNext;
    }
    pEngine->ReleaseCachedMem();
}

}
}   // namespace ns_Scaleform_MemoryHeapPT_releaseCachedMem
