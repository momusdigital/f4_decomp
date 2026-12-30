// Functions of Scaleform/kernel/SF_MemoryHeap in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <memory>
#include <string.h>
#include <stdint.h>
#include <windows.h>
#include <intrin.h>

// @f4 0x14210e7e0  Scaleform/kernel/SF_MemoryHeap.cpp:68
// Scaleform::MemoryHeap's virtual function table.
extern const void* const Scaleform_MemoryHeap_vftable[];

namespace Scaleform {

typedef size_t UPInt;

template <class T>
struct ListNode
{
    T* pPrev;
    T* pNext;
};

template <class T, class B = T>
class List
{
public:
    List() { Clear(); }
    void Clear() { Root.pNext = Root.pPrev = GetListRoot(); }
    T* GetListRoot() { return static_cast<T*>(&Root); }

    ListNode<B> Root;
};

class Lock
{
public:
    Lock(unsigned spinCount = 0);

    void* cs[5];
};

// The virtual function table pointer of MemoryHeap (its abstract interface is not modelled here).
struct MemoryHeapVTable
{
    MemoryHeapVTable() : vtable(Scaleform_MemoryHeap_vftable) {}

    const void* const* vtable;
};

class MemoryHeap : public MemoryHeapVTable, public ListNode<MemoryHeap>
{
public:
    struct HeapDesc
    {
        HeapDesc(unsigned flags = 0, UPInt minAlign = 16, UPInt granularity = 8 * 1024,
                 UPInt reserve = 8 * 1024, UPInt threshold = ~UPInt(0), UPInt limit = 0,
                 UPInt heapId = 0, UPInt arena = 0)
            : Flags(flags), MinAlign(minAlign), Granularity(granularity), Reserve(reserve),
              Threshold(threshold), Limit(limit), HeapId(heapId), Arena(arena) {}

        unsigned Flags;
        UPInt    MinAlign;
        UPInt    Granularity;
        UPInt    Reserve;
        UPInt    Threshold;
        UPInt    Limit;
        UPInt    HeapId;
        UPInt    Arena;
    };

    struct HeapInfo
    {
        HeapDesc    Desc;
        MemoryHeap* pParent;
        char*       pName;
    };

    MemoryHeap();

    UPInt                         SelfSize;
    volatile unsigned             RefCount;
    UPInt                         OwnerThreadId;
    void*                         pAutoRelease;
    HeapInfo                      Info;
    List<MemoryHeap, MemoryHeap>  ChildHeaps;
    Lock                          HeapLock;
    bool                          UseLocks;
    bool                          TrackDebugInfo;
};

// src: PC_PDB_2019 0x14210e7e0
MemoryHeap::MemoryHeap()
    : SelfSize(0),
      RefCount(1),
      OwnerThreadId(0),
      pAutoRelease(0),
      UseLocks(true),
      TrackDebugInfo(true)
{
    memset(&Info, 0, sizeof(Info));
}

} // namespace Scaleform

// @f4 0x14210e890  Scaleform/kernel/SF_MemoryHeap.cpp:86
void Scaleform_MemoryHeap_AssignToCurrentThread(uint64_t self)
{
    const uint32_t callResult1 = static_cast<uint32_t>(GetCurrentThreadId());
    *reinterpret_cast<uint64_t*>(self + 0x28) = static_cast<uint64_t>(callResult1);
    return;
}

// @f4 0x14210ea00  Scaleform/kernel/SF_MemoryHeap.cpp:80
// mov qword ptr [rcx + 0x30], rdx. // src: reasoned name

void Scaleform_MemoryHeap_ReleaseOnFree(void* self, void* ptr, void* a3, void* a4)
{
    *(void**)((char*)self + 0x30) = ptr;
}

// @f4 0x14210ea10  Scaleform/kernel/SF_MemoryHeap.cpp:127
class MemoryHeap;

class MemoryHeap
{

public:
	virtual void V0();
	virtual void CreateArena();
	virtual void DestroyArena();
	virtual void ArenaIsEmpty();
	virtual void CreateHeap();
	virtual void SetLimitHandler();
	virtual void SetLimit();
	virtual void AddRef();
	virtual void Release();
	virtual void V9();
	virtual void V10();
	virtual void Realloc();
	virtual void Free();
	virtual void V13();
	virtual void V14();
	virtual void GetAllocHeap();
	virtual void GetUsableSize();
	virtual void AllocSysDirect();
	virtual void FreeSysDirect();
	virtual void GetStats();
	virtual void GetFootprint();
	virtual void GetTotalFootprint();
	virtual void GetUsedSpace();
	virtual void GetTotalUsedSpace();
	virtual void GetRootStats();
	virtual void VisitMem();
	virtual void VisitRootSegments();
	virtual void VisitHeapSegments();
	virtual void SetTracer();
	virtual void destroyItself();
	virtual void ultimateCheck();
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_MemoryHeap_UltimateCheck()
{
	Scaleform_Memory_pGlobalHeap->ultimateCheck();
}
