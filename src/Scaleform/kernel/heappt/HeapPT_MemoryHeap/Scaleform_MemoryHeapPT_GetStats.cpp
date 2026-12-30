// src: Scaleform GFx 4.3.28, Src/Kernel/HeapPT/HeapPT_MemoryHeap.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421208f0
#include <windows.h>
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
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
class Stat
{
};
class CounterStat : public Stat
{
public:
    CounterStat(UPInt) { }
};
class StatBag
{
public:
    inline bool AddStat(unsigned, const Stat&)      { return false;                     }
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
          ValueType* GetFirst()       { return Root.pNext; }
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
enum StatHeap
{
    StatHeap_Summary = StatHeap_Start,
        StatHeap_TotalFootprint,
        StatHeap_LocalFootprint,
        StatHeap_ChildFootprint,
        StatHeap_ChildHeaps,
        StatHeap_LocalUsedSpace,
        StatHeap_SysDirectSpace,
        StatHeap_Bookkeeping,
        StatHeap_DebugInfo,
        StatHeap_Segments,
        StatHeap_Granularity,
        StatHeap_DynamicGranularity,
        StatHeap_Reserve
};
class MemoryHeap : public ListNode<MemoryHeap>
{
    friend class MemoryHeapPT;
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
    virtual bool    GetStats(StatBag* bag);
private:
    HeapPT::AllocEngine*  pEngine;
};
}
namespace Scaleform { namespace HeapPT {
class HeapRoot
{
};
}}
namespace Scaleform { namespace HeapPT {
struct HeapOtherStats
{
    UPInt Segments;
    UPInt Bookkeeping;
    UPInt DynamicGranularity;
    UPInt SysDirectSpace;
};
class AllocEngine
{
public:
    UPInt   GetFootprint() const;
    UPInt   GetUsedSpace() const;
    void    GetHeapOtherStats(HeapOtherStats* otherStats) const;
};
}}
namespace Scaleform {
bool MemoryHeapPT::GetStats(StatBag* bag)
{
    Lock::Locker locker(&HeapLock);
    UPInt footprint = pEngine->GetFootprint();
    bag->AddStat(StatHeap_LocalFootprint,   CounterStat(footprint));
    bag->AddStat(StatHeap_LocalUsedSpace,   CounterStat(pEngine->GetUsedSpace()));
    bag->AddStat(StatHeap_Granularity,      CounterStat(Info.Desc.Granularity));
    bag->AddStat(StatHeap_Reserve,          CounterStat(Info.Desc.Reserve));
    HeapPT::HeapOtherStats otherStats;
    pEngine->GetHeapOtherStats(&otherStats);
    otherStats.Bookkeeping += SelfSize;
    bag->AddStat(StatHeap_Bookkeeping,        CounterStat(otherStats.Bookkeeping));
    bag->AddStat(StatHeap_Segments,           CounterStat(otherStats.Segments));
    bag->AddStat(StatHeap_DynamicGranularity, CounterStat(otherStats.DynamicGranularity));
    bag->AddStat(StatHeap_SysDirectSpace,     CounterStat(otherStats.SysDirectSpace));
    UPInt childHeapCount = 0;
    UPInt childFootprint = 0;
    MemoryHeap* heap = ChildHeaps.GetFirst();
    while(!ChildHeaps.IsNull(heap))
    {
        if (!(heap->Info.Desc.Flags & MemoryHeap::Heap_UserDebug))
        {
            childHeapCount++;
            childFootprint += heap->GetTotalFootprint();
        }
        heap = heap->pNext;
    }
    if (childHeapCount)
    {
        bag->AddStat(StatHeap_ChildHeaps,    CounterStat(childHeapCount));
        bag->AddStat(StatHeap_ChildFootprint,CounterStat(childFootprint));
    }
    bag->AddStat(StatHeap_TotalFootprint,   CounterStat(childFootprint + footprint));
    return true;
}
}
