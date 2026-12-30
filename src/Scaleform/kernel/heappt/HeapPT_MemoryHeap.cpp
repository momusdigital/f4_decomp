// Functions of Scaleform/kernel/heappt/HeapPT_MemoryHeap in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <stdint.h>
#include "shared/Member10_Object.h"
#include "shared/CriticalSection.h"

// @f4 0x142120000  Scaleform/kernel/heappt/HeapPT_MemoryHeap.cpp:168
namespace ns_Scaleform_MemoryHeapPT_ctor {
struct MemoryHeapPT
{
	void** pVtable;
	char pad08[0xc0];
	unsigned __int64 uc8;
	unsigned __int64 ud0;
};
extern void* Scaleform_MemoryHeapPT_vftable[];
void Scaleform_MemoryHeap_ctor(MemoryHeapPT* apThis);

MemoryHeapPT* Scaleform_MemoryHeapPT_ctor(MemoryHeapPT* apThis)
{
	Scaleform_MemoryHeap_ctor(apThis);
	apThis->pVtable = Scaleform_MemoryHeapPT_vftable;
	apThis->uc8 = 0;
	apThis->ud0 = 0;
	return apThis;
}
}   // namespace ns_Scaleform_MemoryHeapPT_ctor

// @f4 0x142120060
namespace ns_Scaleform_HeapPT_HeapRoot_scalar_deleting_dtor {
void Scaleform_HeapPT_HeapRoot_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* Scaleform_HeapPT_HeapRoot_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_HeapPT_HeapRoot_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_HeapPT_HeapRoot_scalar_deleting_dtor

// @f4 0x142120090
extern "C" {
    extern char Scaleform_MemoryHeap_vftable[];
    void Scaleform_Lock_dtor(void* base);
    void operator_delete_BGSAIWorldLocation(void* block);
}

struct TargetObject {
    void* vptr;             // offset 0
    char pad[0x90];         // offsets 8..0x97
    char subobject;         // offset 0x98
};

extern "C" void* Scaleform_MemoryHeapPT_scalar_deleting_dtor(TargetObject* self, int flags) {
    self->vptr = Scaleform_MemoryHeap_vftable;
    Scaleform_Lock_dtor(&self->subobject);
    if (flags & 1)
        operator_delete_BGSAIWorldLocation(self);
    return self;
}

// @f4 0x1421200e0  Scaleform/kernel/heappt/HeapPT_MemoryHeap.cpp:293
namespace ns_Scaleform_MemoryHeapPT_AddRef {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* section);
extern "C" void* Scaleform_HeapPT_GlobalRoot;

extern "C" void Scaleform_MemoryHeapPT_AddRef(void* self)
{
    void* global = Scaleform_HeapPT_GlobalRoot;
    EnterCriticalSection(reinterpret_cast<uint8_t*>(global) + 0x888);
    ++*reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x20);
    LeaveCriticalSection(reinterpret_cast<uint8_t*>(global) + 0x888);
}
}   // namespace ns_Scaleform_MemoryHeapPT_AddRef

// @f4 0x142120230  Scaleform/kernel/heappt/HeapPT_MemoryHeap.cpp:773
namespace ns_Scaleform_MemoryHeapPT_AllocAutoHeap_HeapPT_MemoryHeap {
// A bucket of the engine's hierarchical global-object table: each bucket holds
// two pointer slots, one of which is selected at every level of the lookup.
struct TableBucket {
    void* slots[2];
};

struct TableManager;

// The leaf produced by the final index; its 0x28 field owns the manager.
struct TableEntry {
    char pad[0x28];
    TableManager* manager;
};

// The manager carries a Windows critical section and a lock-required flag.
struct TableManager {
    char pad0[0x98];
    void* lockStorage;
    char pad1[0x20];
    bool useLock;
    char pad2[7];
    void* helperTarget;
};

extern "C" TableBucket* Scaleform_HeapPT_GlobalPageTable;
extern "C" void* Scaleform_HeapPT_AllocEngine_Alloc(void* target, void* arg3, void* arg4);
extern "C" void __declspec(dllimport) EnterCriticalSection(void* lock);
extern "C" void __declspec(dllimport) LeaveCriticalSection(void* lock);

// A scoped lock over the manager's critical section.
struct LockGuard {
    void* lock;
    LockGuard(void* value) : lock(value) { EnterCriticalSection(lock); }
    ~LockGuard() { LeaveCriticalSection(lock); }
};

// src: reasoned name -- resolve a global object from the packed table key and
// dispatch into its helper, taking the object's critical section when needed.
void* LookupAndDispatchGlobal(void* /*context*/, uint64_t thisPtr, void* size, void* align)
{
    TableBucket* level0 = (TableBucket*)Scaleform_HeapPT_GlobalPageTable[(thisPtr >> 52) & 0xfff].slots[1];
    TableBucket* level1 = (TableBucket*)level0[(thisPtr >> 40) & 0xfff].slots[0];
    TableBucket* level2 = (TableBucket*)level1[(thisPtr >> 28) & 0xfff].slots[0];
    void** leaf = (void**)(level2[(thisPtr >> 20) & 0xff].slots[0]);
    TableEntry* entry = (TableEntry*)leaf[(thisPtr >> 12) & 0xff];
    TableManager* manager = entry->manager;

    if (manager->useLock) {
        LockGuard guard(&manager->lockStorage);
        return Scaleform_HeapPT_AllocEngine_Alloc(manager->helperTarget, size, align);
    }
    return Scaleform_HeapPT_AllocEngine_Alloc(manager->helperTarget, size, align);
}
}   // namespace ns_Scaleform_MemoryHeapPT_AllocAutoHeap_HeapPT_MemoryHeap

// @f4 0x142120400  Scaleform/kernel/heappt/HeapPT_MemoryHeap.cpp:852
namespace ns_Scaleform_MemoryHeapPT_AllocSysDirect {
extern void* Scaleform_HeapPT_GlobalRoot;
void Scaleform_HeapPT_HeapRoot_AllocSysDirect(void*);

void Scaleform_MemoryHeapPT_AllocSysDirect()
{
    Scaleform_HeapPT_HeapRoot_AllocSysDirect(Scaleform_HeapPT_GlobalRoot);
}
}   // namespace ns_Scaleform_MemoryHeapPT_AllocSysDirect

// @f4 0x142120410  Scaleform/kernel/heappt/HeapPT_MemoryHeap.cpp:189
extern void* Scaleform_HeapPT_GlobalRoot;
void Scaleform_HeapPT_HeapRoot_ArenaIsEmpty(void*);

void Scaleform_MemoryHeapPT_ArenaIsEmpty()
{
    Scaleform_HeapPT_HeapRoot_ArenaIsEmpty(Scaleform_HeapPT_GlobalRoot);
}

// @f4 0x142120420  Scaleform/kernel/heappt/HeapPT_AllocBitSet2.h:81
namespace ns_Scaleform_HeapPT_AllocBitSet2_CheckIntegrity {
struct AllocBitSet2;

struct AllocBitSet2
{
	unsigned __int64 MinAlignShift;
	char pad08[0x8];
	Member10_Object k10;
    void CheckIntegrity();
};

void Scaleform_HeapPT_FreeBin_CheckIntegrity(void*, unsigned __int64);

void AllocBitSet2::CheckIntegrity()
{
	Scaleform_HeapPT_FreeBin_CheckIntegrity(&k10, MinAlignShift);
}
}   // namespace ns_Scaleform_HeapPT_AllocBitSet2_CheckIntegrity

// @f4 0x142120430  Scaleform/kernel/heappt/HeapPT_AllocEngine.h:107
namespace ns_Scaleform_HeapPT_AllocEngine_CheckIntegrity {
struct Item;

// src: reasoned name
struct FreeBin {
    char unknown000[1];
};

// An object with a member at +0x38 and an item pointer at +0x28.  src: reasoned name
struct AllocEngine {
    char unknown000[0x28];
    Item* Allocator_MinAlignShift;
    char unknown030[0x8];
    FreeBin Allocator_Bin;

    void Scaleform_HeapPT_AllocEngine_CheckIntegrity();
};

void Scaleform_HeapPT_FreeBin_CheckIntegrity(FreeBin* member, Item* item);

// Hands the item to the member.
void AllocEngine::Scaleform_HeapPT_AllocEngine_CheckIntegrity()
{
    Scaleform_HeapPT_FreeBin_CheckIntegrity(&Allocator_Bin, Allocator_MinAlignShift);
}
}   // namespace ns_Scaleform_HeapPT_AllocEngine_CheckIntegrity

// @f4 0x142120440  Scaleform/kernel/heappt/HeapPT_MemoryHeap.cpp:86
namespace ns_Scaleform_MemoryHeap_CleanUpPT {
extern void* Scaleform_HeapPT_GlobalPageTable;
extern void* Scaleform_HeapPT_GlobalRoot;
void Scaleform_HeapPT_HeapRoot_dtor(void*);
void Scaleform_HeapPT_HeapRoot_DestroyAllArenas(void*);

void Scaleform_MemoryHeap_CleanUpPT()
{
    if (Scaleform_HeapPT_GlobalPageTable != 0)
    {
        if (Scaleform_HeapPT_GlobalRoot != 0)
        {
            Scaleform_HeapPT_HeapRoot_DestroyAllArenas(Scaleform_HeapPT_GlobalRoot);
            Scaleform_HeapPT_GlobalPageTable = 0;
            Scaleform_HeapPT_HeapRoot_dtor(Scaleform_HeapPT_GlobalRoot);
            Scaleform_HeapPT_GlobalRoot = 0;
        }
    }
}
}   // namespace ns_Scaleform_MemoryHeap_CleanUpPT

// @f4 0x142120490  Scaleform/kernel/heappt/HeapPT_MemoryHeap.cpp:177
namespace ns_Scaleform_MemoryHeapPT_CreateArena {
extern void* Scaleform_HeapPT_GlobalRoot;
void Scaleform_HeapPT_HeapRoot_CreateArena(void*);

void Scaleform_MemoryHeapPT_CreateArena()
{
    Scaleform_HeapPT_HeapRoot_CreateArena(Scaleform_HeapPT_GlobalRoot);
}
}   // namespace ns_Scaleform_MemoryHeapPT_CreateArena

// @f4 0x142120560  Scaleform/kernel/heappt/HeapPT_MemoryHeap.cpp:105
namespace ns_Scaleform_MemoryHeap_CreateRootHeapPT_HeapDesc {
struct HeapRoot
{
    uint8_t unk00[0x888];
    CRITICAL_SECTION criticalSection;
};

struct HeapDesc
{
    uint64_t unk00;
    uint64_t MinAlign;
    uint64_t Granularity;
    uint64_t Reserve;
    uint64_t Threshold;
    uint64_t Limit;
    uint64_t HeapId;
    uint64_t Arena;
};

extern HeapRoot* Scaleform_HeapPT_GlobalRoot;
extern void* Scaleform_Memory_pGlobalHeap;

void* Scaleform_HeapPT_HeapRoot_CreateHeap(HeapRoot* manager, const char* name, int mode, HeapDesc* data);

void* Scaleform_MemoryHeap_CreateRootHeapPT(const HeapDesc* desc)
{
    if (Scaleform_HeapPT_GlobalRoot != 0)
    {
        CRITICAL_SECTION* criticalSection = &Scaleform_HeapPT_GlobalRoot->criticalSection;
        EnterCriticalSection(criticalSection);
        if (Scaleform_Memory_pGlobalHeap != 0)
        {
            LeaveCriticalSection(criticalSection);
            return 0;
        }
        HeapDesc d2 = *desc;
        d2.HeapId = 1;
        Scaleform_Memory_pGlobalHeap = Scaleform_HeapPT_HeapRoot_CreateHeap(Scaleform_HeapPT_GlobalRoot, "Global", 0, &d2);
        LeaveCriticalSection(criticalSection);
        return Scaleform_Memory_pGlobalHeap;
    }
    return 0;
}
}   // namespace ns_Scaleform_MemoryHeap_CreateRootHeapPT_HeapDesc

// @f4 0x142120620  Scaleform/kernel/heappt/HeapPT_MemoryHeap.cpp:128
namespace ns_Scaleform_MemoryHeap_CreateRootHeapPT_HeapPT_MemoryHeap {
struct DisplayHeapDescriptor {
  DisplayHeapDescriptor() {
    arena = 0;
    flags = 8;
    minimumAlignment = 16;
    granularity = 0x4000;
    reserve = 0x4000;
    threshold = 0x40000;
    limit = 0;
    heapId = 1;
  }
  uint32_t flags;
  uint64_t minimumAlignment;
  uint64_t granularity;
  uint64_t reserve;
  uint64_t threshold;
  uint64_t limit;
  uint64_t heapId;
  uint64_t arena;
};
extern void *Scaleform_MemoryHeap_CreateRootHeapPT(const DisplayHeapDescriptor *descriptor);

// src: reasoned creation of the global display heap with its default descriptor.
void *CreateDefaultDisplayHeap() {
  DisplayHeapDescriptor desc;
  return Scaleform_MemoryHeap_CreateRootHeapPT(&desc);
}
}   // namespace ns_Scaleform_MemoryHeap_CreateRootHeapPT_HeapPT_MemoryHeap

// @f4 0x142120670  Scaleform/kernel/heappt/HeapPT_MemoryHeap.cpp:183
namespace ns_Scaleform_MemoryHeapPT_DestroyArena {
extern void* Scaleform_HeapPT_GlobalRoot;
void Scaleform_HeapPT_HeapRoot_DestroyArena(void*);

void Scaleform_MemoryHeapPT_DestroyArena()
{
    Scaleform_HeapPT_HeapRoot_DestroyArena(Scaleform_HeapPT_GlobalRoot);
}
}   // namespace ns_Scaleform_MemoryHeapPT_DestroyArena

// @f4 0x142120770  Scaleform/kernel/heappt/HeapPT_MemoryHeap.cpp:856
extern void* Scaleform_HeapPT_GlobalRoot;
void Scaleform_HeapPT_HeapRoot_FreeSysDirect(void*);

void Scaleform_MemoryHeapPT_FreeSysDirect()
{
    Scaleform_HeapPT_HeapRoot_FreeSysDirect(Scaleform_HeapPT_GlobalRoot);
}

// @f4 0x142120780  Scaleform/kernel/heappt/HeapPT_MemoryHeap.cpp:798
namespace ns_Scaleform_MemoryHeapPT_GetAllocHeap {
extern uint64_t Scaleform_HeapPT_GlobalPageTable;

uint64_t Scaleform_MemoryHeapPT_GetAllocHeap(uint64_t self,uint64_t thisPtr)

{

  return *(uint64_t *)

          (*(int64_t *)

            (*(int64_t *)

              (*(int64_t *)

                (*(int64_t *)

                  (*(int64_t *)(Scaleform_HeapPT_GlobalPageTable + 8 + (thisPtr >> 0x34) * 0x10) +

                  (uint64_t)((uint32_t)(thisPtr >> 0x28) & 0xfff) * 0x10) +

                (uint64_t)((uint32_t)(thisPtr >> 0x1c) & 0xfff) * 0x10) +

              (thisPtr >> 0x14 & 0xff) * 0x10) + (thisPtr >> 0xc & 0xff) * 8) + 0x28);

}
}   // namespace ns_Scaleform_MemoryHeapPT_GetAllocHeap

// @f4 0x142120850  Scaleform/kernel/heappt/HeapPT_MemoryHeap.cpp:980
namespace ns_Scaleform_MemoryHeapPT_GetRootStats {
struct Arg1;
class MemoryHeap;

struct Arg1
{
	char pad00[0x40];
	unsigned __int64 u40;
	unsigned __int64 u48;
};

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
	virtual void releaseCachedMem();
	virtual void dumpMemoryLeaks();
	virtual void checkIntegrity();
	virtual void getUserDebugStats(Arg1*);
};

extern unsigned __int64 Scaleform_HeapPT_GlobalRoot;
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_HeapPT_HeapRoot_GetStats(unsigned __int64);

void Scaleform_MemoryHeapPT_GetRootStats(void*, Arg1* stats)
{
	Scaleform_HeapPT_HeapRoot_GetStats(Scaleform_HeapPT_GlobalRoot);
	stats->u40 = 0;
	stats->u48 = 0;
	Scaleform_Memory_pGlobalHeap->getUserDebugStats(stats);
}
}   // namespace ns_Scaleform_MemoryHeapPT_GetRootStats

// @f4 0x142120a00  Scaleform/kernel/heappt/HeapPT_MemoryHeap.cpp:231
namespace ns_Scaleform_MemoryHeapPT_GetTotalFootprint {
class MemoryHeap;


extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CriticalSection* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CriticalSection* section);

// The link part of a list node.
struct ListLink {
    __forceinline MemoryHeap* End() throw();

    uint64_t unk00;
    MemoryHeap* next;
};

// A list node; the 22nd virtual function reports how large it is.
class MemoryHeap : public ListLink {
public:
    virtual void Slot00() throw();
    virtual void Size() throw();
    virtual void GetMemoryStats() throw();
    virtual void ContainsBlockImpl() throw();
    virtual void AllocateAlignImpl() throw();
    virtual void DeallocateAlignImpl() throw();
    virtual void TryAllocateImpl() throw();
    virtual void GetName() throw();
    virtual void Allocate() throw();
    virtual void Deallocate() throw();
    virtual void PointerInHeap() throw();
    virtual void TotalSize() throw();
    virtual void GetHeapStats() throw();
    virtual void ShouldTrySmallBlockPools() throw();
    virtual void GetPageSize() throw();
    virtual void DoHeapAllocation() throw();
    virtual void DoHeapFree() throw();
    virtual void CreateMorePages() throw();
    virtual void CleanExtraPages() throw();
    virtual void DecommitPages() throw();
    virtual void CommitPages() throw();
    virtual size_t GetSize() throw();
};

// Holds a critical section for as long as it lives.
struct LockGuard {
    LockGuard(CriticalSection* section) throw() : section(section) { EnterCriticalSection(section); }
    ~LockGuard() throw() { LeaveCriticalSection(section); }

    CriticalSection* section;
};

__forceinline MemoryHeap* ListLink::End() throw() { return static_cast<MemoryHeap*>(this); }

size_t Scaleform_HeapPT_AllocEngine_GetFootprint(void* source) throw();

struct MemoryHeapPT {
    size_t Scaleform_MemoryHeapPT_GetTotalFootprint() throw();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t flags;
    uint32_t unk3C;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    ListLink list;
    CriticalSection lock;
    uint64_t unkC0;
    void* source;
};

// Adds up the size of the source and of every node in the list while holding the lock.
size_t MemoryHeapPT::Scaleform_MemoryHeapPT_GetTotalFootprint() throw()
{
    LockGuard guard(&lock);
    size_t total = 0;
    if (!(flags & 0x1000)) {
        total = Scaleform_HeapPT_AllocEngine_GetFootprint(source);
    }
    for (MemoryHeap* node = list.next; node != list.End(); node = node->next) {
        total += node->GetSize();
    }
    return total;
}
}   // namespace ns_Scaleform_MemoryHeapPT_GetTotalFootprint

// @f4 0x142120c80  Scaleform/kernel/heappt/HeapPT_MemoryHeap.cpp:65
namespace ns_Scaleform_MemoryHeap_InitPT {
extern unsigned char RootMem[];
extern void* Scaleform_HeapPT_GlobalPageTable;
extern void* Scaleform_HeapPT_GlobalRoot;

void Scaleform_HeapPT_PageTable_Init(void*);
void Scaleform_HeapPT_HeapRoot_ctor(void*, void*);

void Scaleform_MemoryHeap_InitPT(void* sysAlloc)
{
    if (Scaleform_HeapPT_GlobalPageTable == 0) {
        if (Scaleform_HeapPT_GlobalRoot == 0) {
            Scaleform_HeapPT_PageTable_Init(sysAlloc);
            Scaleform_HeapPT_HeapRoot_ctor(RootMem, sysAlloc);
        }
    }
}
}   // namespace ns_Scaleform_MemoryHeap_InitPT

// @f4 0x142120fd0  Scaleform/kernel/heappt/HeapPT_MemoryHeap.cpp:274
namespace ns_Scaleform_MemoryHeapPT_SetLimitHandler {
// Scaleform::MemoryHeapPT::SetLimitHandler  // src: PDB 1.10.155

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* section);

struct CriticalSectionGuard {
    explicit CriticalSectionGuard(void* section) : target(section) { EnterCriticalSection(target); }
    ~CriticalSectionGuard() { LeaveCriticalSection(target); }
    void* target;
};

void Scaleform_MemoryHeapPT_SetLimitHandler(void* heap, void* handler)
{
    CriticalSectionGuard guard((char*)heap + 0x98);
    *(void**)((char*)(*(void**)((char*)heap + 0xc8)) + 0x748) = handler;
}
}   // namespace ns_Scaleform_MemoryHeapPT_SetLimitHandler

// @f4 0x142121020  Scaleform/kernel/heappt/HeapPT_MemoryHeap.cpp:1006
namespace ns_Scaleform_MemoryHeapPT_SetTracer {
class DebugText;

// src: RTTI (slot 67 of DebugText's vtable); the function's name is not known. It does nothing (an empty virtual function).
void Scaleform_MemoryHeapPT_SetTracer(DebugText* object)
{
}
}   // namespace ns_Scaleform_MemoryHeapPT_SetTracer

// @f4 0x142121030  Scaleform/kernel/heappt/HeapPT_MemoryHeap.cpp:950
namespace ns_Scaleform_MemoryHeapPT_VisitHeapSegments {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapPT/HeapPT_MemoryHeap.cpp, MemoryHeapPT::VisitHeapSegments
// src: PC_PDB_2019 0x142121030

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);

namespace Scaleform {

namespace Heap {
class SegVisitor;
}

namespace HeapPT {
class AllocEngine;
}

class MemoryHeapPT {
public:
    class Locker {
        void* pLock;
    public:
        Locker(void* lock) : pLock(lock) { EnterCriticalSection(pLock); }
        ~Locker() { LeaveCriticalSection(pLock); }
    };
    void VisitHeapSegments(Heap::SegVisitor* visitor) const;
};

}  // namespace Scaleform

extern "C" void Scaleform_HeapPT_AllocEngine_VisitSegments(void* engine, Scaleform::Heap::SegVisitor* visitor);

void Scaleform::MemoryHeapPT::VisitHeapSegments(Heap::SegVisitor* visitor) const
{
    Locker locker((void*)(this + 0x98));
    Scaleform_HeapPT_AllocEngine_VisitSegments(*(void**)(this + 0xc8), visitor);
}
}   // namespace ns_Scaleform_MemoryHeapPT_VisitHeapSegments

// @f4 0x142121080  Scaleform/kernel/heappt/HeapPT_MemoryHeap.cpp:940
namespace ns_Scaleform_MemoryHeapPT_VisitMem {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* section);

struct ScopedCS
{
    explicit ScopedCS(void* cs) throw() : section(cs) { EnterCriticalSection(section); }
    ~ScopedCS() throw() { LeaveCriticalSection(section); }
    void* section;
};

struct Target;
void Scaleform_HeapPT_AllocEngine_VisitMem(Target* target, void* a, uint32_t b) throw();

struct MemoryHeapPT
{
    char pad00[0x98];
    char lock[0x30];                // 0x98: CRITICAL_SECTION
    Target* pEngine;       // 0xc8

    void Scaleform_MemoryHeapPT_VisitMem(void* a, uint32_t b);
};

void MemoryHeapPT::Scaleform_MemoryHeapPT_VisitMem(void* visitor, uint32_t flags)
{
    ScopedCS guard(lock);
    Scaleform_HeapPT_AllocEngine_VisitMem(pEngine, visitor, flags);
}
}   // namespace ns_Scaleform_MemoryHeapPT_VisitMem

// @f4 0x1421210e0  Scaleform/kernel/heappt/HeapPT_MemoryHeap.cpp:957
extern void* Scaleform_HeapPT_GlobalRoot;
void Scaleform_HeapPT_HeapRoot_VisitSegments(void*);

void Scaleform_MemoryHeapPT_VisitRootSegments()
{
    Scaleform_HeapPT_HeapRoot_VisitSegments(Scaleform_HeapPT_GlobalRoot);
}

// @f4 0x1421210f0  Scaleform/kernel/heappt/HeapPT_MemoryHeap.cpp:501
namespace ns_Scaleform_MemoryHeapPT_allocMem_HeapPT_MemoryHeap {
struct Object;

struct Object
{
	char pad00[0xc8];
	unsigned __int64 uc8;
};

void Scaleform_HeapPT_AllocEngine_Alloc(unsigned __int64, unsigned __int64, unsigned __int64);

void Scaleform_MemoryHeapPT_allocMem_HeapPT_MemoryHeap(Object* apThis, void*, unsigned __int64 size, unsigned __int64 align)
{
	Scaleform_HeapPT_AllocEngine_Alloc(apThis->uc8, size, align);
}
}   // namespace ns_Scaleform_MemoryHeapPT_allocMem_HeapPT_MemoryHeap

// @f4 0x142121110  Scaleform/kernel/heappt/HeapPT_MemoryHeap.cpp:460
namespace ns_Scaleform_MemoryHeapPT_allocMem_HeapPT_MemoryHeap_2 {
struct Object;

struct Object
{
	char pad00[0xc8];
	unsigned __int64 uc8;
};

void Scaleform_HeapPT_AllocEngine_Alloc_2(unsigned __int64, unsigned __int64);

void Scaleform_MemoryHeapPT_allocMem_HeapPT_MemoryHeap_2(Object* apThis, void*, unsigned __int64 size)
{
	Scaleform_HeapPT_AllocEngine_Alloc_2(apThis->uc8, size);
}
}   // namespace ns_Scaleform_MemoryHeapPT_allocMem_HeapPT_MemoryHeap_2

// @f4 0x142121120  Scaleform/kernel/heappt/HeapPT_MemoryHeap.cpp:427
namespace ns_Scaleform_MemoryHeapPT_allocMem_HeapPT_MemoryHeap_3 {
struct Allocator;
void* Scaleform_HeapPT_AllocEngine_Alloc(Allocator* a_allocator, size_t a_size, size_t a_alignment);

struct MemoryHeapPT
{
	void* Scaleform_MemoryHeapPT_allocMem_HeapPT_MemoryHeap_3(size_t a_size, size_t a_alignment);

	void* unk000;  // 00
	void* pPrev;  // 08
	void* pNext;  // 10
	void* SelfSize;  // 18
	void* unk020;  // 20
	void* OwnerThreadId;  // 28
	void* pAutoRelease;  // 30
	void* unk038;  // 38
	void* Info_Desc_MinAlign;  // 40
	void* Info_Desc_Granularity;  // 48
	void* Info_Desc_Reserve;  // 50
	void* Info_Desc_Threshold;  // 58
	void* Info_Desc_Limit;  // 60
	void* Info_Desc_HeapId;  // 68
	void* Info_Desc_Arena;  // 70
	void* Info_pParent;  // 78
	void* Info_pName;  // 80
	void* ChildHeaps_Root_pPrev;  // 88
	void* ChildHeaps_Root_pNext;  // 90
	void* HeapLock_cs_DebugInfo;  // 98
	void* unk0A0;  // A0
	void* HeapLock_cs_OwningThread;  // A8
	void* HeapLock_cs_LockSemaphore;  // B0
	void* HeapLock_cs_SpinCount;  // B8
	void* unk0C0;  // C0
	Allocator* pEngine;  // C8
};

// Allocates through the allocator held at +0xC8 (size and alignment passed on).
void* MemoryHeapPT::Scaleform_MemoryHeapPT_allocMem_HeapPT_MemoryHeap_3(size_t size, size_t align)
{
	return Scaleform_HeapPT_AllocEngine_Alloc(pEngine, size, align);
}
}   // namespace ns_Scaleform_MemoryHeapPT_allocMem_HeapPT_MemoryHeap_3

// @f4 0x142121130  Scaleform/kernel/heappt/HeapPT_MemoryHeap.cpp:392
namespace ns_Scaleform_MemoryHeapPT_allocMem_HeapPT_MemoryHeap_4 {
// Scaleform_MemoryHeapPT_allocMem_HeapPT_MemoryHeap_4: passes the call on to the object held at +0xC8.
// src: reasoned (name unknown)
struct AllocEngine {
    uint64_t pHeap;  // 00

    void Scaleform_HeapPT_AllocEngine_Alloc_2();
};

struct MemoryHeapPT {
    uint64_t unk00;  // 00
    uint64_t pPrev;  // 08
    uint64_t pNext;  // 10
    uint64_t SelfSize;  // 18
    uint64_t unk20;  // 20
    uint64_t OwnerThreadId;  // 28
    uint64_t pAutoRelease;  // 30
    uint64_t unk38;  // 38
    uint64_t Info_Desc_MinAlign;  // 40
    uint64_t Info_Desc_Granularity;  // 48
    uint64_t Info_Desc_Reserve;  // 50
    uint64_t Info_Desc_Threshold;  // 58
    uint64_t Info_Desc_Limit;  // 60
    uint64_t Info_Desc_HeapId;  // 68
    uint64_t Info_Desc_Arena;  // 70
    uint64_t Info_pParent;  // 78
    uint64_t Info_pName;  // 80
    uint64_t ChildHeaps_Root_pPrev;  // 88
    uint64_t ChildHeaps_Root_pNext;  // 90
    uint64_t HeapLock_cs_DebugInfo;  // 98
    uint64_t unkA0;  // A0
    uint64_t HeapLock_cs_OwningThread;  // A8
    uint64_t HeapLock_cs_LockSemaphore;  // B0
    uint64_t HeapLock_cs_SpinCount;  // B8
    uint64_t unkC0;  // C0
    AllocEngine* inner;  // C8

    void Scaleform_MemoryHeapPT_allocMem_HeapPT_MemoryHeap_4();
};

void MemoryHeapPT::Scaleform_MemoryHeapPT_allocMem_HeapPT_MemoryHeap_4()
{
    inner->Scaleform_HeapPT_AllocEngine_Alloc_2();
}
}   // namespace ns_Scaleform_MemoryHeapPT_allocMem_HeapPT_MemoryHeap_4

// @f4 0x1421211d0  Scaleform/kernel/heappt/HeapPT_MemoryHeap.cpp:378
namespace ns_Scaleform_MemoryHeapPT_destroyItself {
extern "C" void* Scaleform_HeapPT_GlobalRoot;
extern "C" void Scaleform_HeapPT_HeapRoot_DestroyHeap(void* a, void* b);

struct MemoryHeapPT {
    uint8_t unk00[0x88];
    uint64_t ChildHeaps_Root_pPrev;
    uint64_t ChildHeaps_Root_pNext;
};

extern "C" void Scaleform_MemoryHeapPT_destroyItself(MemoryHeapPT* self)
{
    void* rcx = reinterpret_cast<void*>(self->ChildHeaps_Root_pNext);
    uint64_t* rdi = &self->ChildHeaps_Root_pPrev;
    for (;;) {
        uint64_t* rax;
        if (rdi != nullptr) {
            rax = rdi - 1;
        } else {
            rax = nullptr;
        }
        if (rcx == rax) {
            break;
        }
        void** vtable = *reinterpret_cast<void***>(rcx);
        void* rbx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rcx) + 0x10);
        reinterpret_cast<void(*)(void*)>(vtable[0x1d])(rcx);
        rcx = rbx;
    }
    Scaleform_HeapPT_HeapRoot_DestroyHeap(Scaleform_HeapPT_GlobalRoot, self);
}
}   // namespace ns_Scaleform_MemoryHeapPT_destroyItself

// @f4 0x142121240  Scaleform/kernel/heappt/HeapPT_MemoryHeap.cpp:349
namespace ns_Scaleform_MemoryHeapPT_dumpMemoryLeaks {
class DebugText;

// src: RTTI (slot 71 of DebugText's vtable); the function's name is not known. It returns false.
bool Scaleform_MemoryHeapPT_dumpMemoryLeaks(DebugText* object)
{
    return false;
}
}   // namespace ns_Scaleform_MemoryHeapPT_dumpMemoryLeaks

// @f4 0x142121300  Scaleform/kernel/heappt/HeapPT_MemoryHeap.cpp:1019
namespace ns_Scaleform_SysAllocPaged_initHeapEngine {
extern uint8_t RootMem[];
extern uint64_t Scaleform_HeapPT_GlobalPageTable;
extern uint64_t Scaleform_HeapPT_GlobalRoot;
extern uint64_t Scaleform_MemoryHeap_CreateRootHeapPT(uint64_t);
extern void Scaleform_HeapPT_PageTable_Init(void);
extern void Scaleform_HeapPT_HeapRoot_ctor(uint64_t, uint64_t);

bool Scaleform_SysAllocPaged_initHeapEngine(uint64_t self,uint64_t heapDesc)
{
  int64_t createRootHeapPT;

  if ((Scaleform_HeapPT_GlobalPageTable == 0) && (Scaleform_HeapPT_GlobalRoot == 0)) {
    Scaleform_HeapPT_PageTable_Init();
    Scaleform_HeapPT_HeapRoot_ctor((uint64_t)(RootMem), (uint64_t)(self));
  }
  createRootHeapPT = Scaleform_MemoryHeap_CreateRootHeapPT((uint64_t)(heapDesc));
  return createRootHeapPT != 0;
}
}   // namespace ns_Scaleform_SysAllocPaged_initHeapEngine

// @f4 0x142121400  Scaleform/kernel/heappt/HeapPT_MemoryHeap.cpp:1027
namespace ns_Scaleform_SysAllocPaged_shutdownHeapEngine {
extern void* Scaleform_HeapPT_GlobalPageTable;
extern void* Scaleform_HeapPT_GlobalRoot;

bool Scaleform_MemoryHeap_ReleaseRootHeapPT();
void Scaleform_HeapPT_HeapRoot_DestroyAllArenas(void* ptr);
void Scaleform_HeapPT_HeapRoot_dtor(void* ptr);

bool Scaleform_SysAllocPaged_shutdownHeapEngine()
{
    bool result = Scaleform_MemoryHeap_ReleaseRootHeapPT();
    if (Scaleform_HeapPT_GlobalPageTable != 0) {
        void* ptr = Scaleform_HeapPT_GlobalRoot;
        if (ptr != 0) {
            Scaleform_HeapPT_HeapRoot_DestroyAllArenas(ptr);
            Scaleform_HeapPT_GlobalPageTable = 0;
            Scaleform_HeapPT_HeapRoot_dtor(Scaleform_HeapPT_GlobalRoot);
            Scaleform_HeapPT_GlobalRoot = 0;
        }
    }
    return result;
}
}   // namespace ns_Scaleform_SysAllocPaged_shutdownHeapEngine

// @f4 0x142121460  Scaleform/kernel/heappt/HeapPT_MemoryHeap.cpp:923
// Empty stub: returns immediately without touching any state.
void Scaleform_MemoryHeapPT_ultimateCheck() {
}
