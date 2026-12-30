// Functions of Scaleform/kernel/heapmh/HeapMH_MemoryHeap in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <windows.h>
#include "shared/CriticalSection.h"

// @f4 0x1420390e0  Scaleform/kernel/SF_Atomic.h:1082
namespace ns_Scaleform_Lock_Locker_ctor {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);

uint64_t * Scaleform_Lock_Locker_ctor(uint64_t *self,uint64_t plock)
{
  *self = plock;
  EnterCriticalSection((void *)(plock));
  return self;
}
}   // namespace ns_Scaleform_Lock_Locker_ctor

// @f4 0x142039100  Scaleform/kernel/SF_Atomic.h:1130
namespace ns_Scaleform_LockSafe_Locker_ctor {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);

uint64_t * Scaleform_LockSafe_Locker_ctor(uint64_t *self,uint64_t lock)
{
  *self = lock;
  EnterCriticalSection((void *)(lock));
  return self;
}
}   // namespace ns_Scaleform_LockSafe_Locker_ctor

// @f4 0x142039120  Scaleform/kernel/heapmh/HeapMH_MemoryHeap.cpp:138
namespace ns_Scaleform_MemoryHeapMH_ctor {
struct MemoryHeapMH;

struct MemoryHeapMH
{
    void* m0; // +0x0
    uint8_t pad8[0xc0];
    void* mc8; // +0xc8
    void* md0; // +0xd0
};

extern unsigned char Scaleform_MemoryHeapMH_vftable[];
void Scaleform_MemoryHeap_ctor(void*);

void* Scaleform_MemoryHeapMH_ctor(MemoryHeapMH* apArg1)
{
    Scaleform_MemoryHeap_ctor(apArg1);
    apArg1->m0 = Scaleform_MemoryHeapMH_vftable;
    apArg1->mc8 = 0;
    apArg1->md0 = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_MemoryHeapMH_ctor

// @f4 0x1420391c0
namespace ns_Scaleform_MemoryHeap_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    void* m0; // +0x0
    uint8_t pad8[0x90];
    unsigned char m98; // +0x98
};

extern unsigned char Scaleform_MemoryHeap_vftable[];
void operator_delete_BGSAIWorldLocation(void*);
void Scaleform_Lock_dtor(void*, int);

void* Scaleform_MemoryHeap_scalar_deleting_dtor(MemoryHeap* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_MemoryHeap_vftable;
    Scaleform_Lock_dtor(&apArg1->m98, apArg2);
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_MemoryHeap_scalar_deleting_dtor

// @f4 0x142039210
namespace ns_Scaleform_MemoryHeapMH_scalar_deleting_dtor {
struct ResourceState;
struct ResourceDispatch;
extern const ResourceDispatch Scaleform_MemoryHeap_vftable;

struct MemoryHeapMH
{
    const ResourceDispatch* dispatch;

    ResourceState* State()
    {
        return reinterpret_cast<ResourceState*>(reinterpret_cast<uint8_t*>(this) + 0x98);
    }

    MemoryHeapMH* Scaleform_MemoryHeapMH_scalar_deleting_dtor(uint32_t deleteFlags);
};

void Scaleform_Lock_dtor(ResourceState* state);
void operator_delete_BGSAIWorldLocation(void* allocation);

MemoryHeapMH* MemoryHeapMH::Scaleform_MemoryHeapMH_scalar_deleting_dtor(uint32_t deleteFlags)
{
    dispatch = &Scaleform_MemoryHeap_vftable;
    Scaleform_Lock_dtor(State());
    if (deleteFlags & 1)
        operator_delete_BGSAIWorldLocation(this);
    return this;
}
}   // namespace ns_Scaleform_MemoryHeapMH_scalar_deleting_dtor

// @f4 0x142039260
namespace ns_Scaleform_HeapMH_RootMH_scalar_deleting_dtor {
void Scaleform_HeapMH_RootMH_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* Scaleform_HeapMH_RootMH_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_HeapMH_RootMH_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_HeapMH_RootMH_scalar_deleting_dtor

// @f4 0x142039290  Scaleform/kernel/heapmh/HeapMH_MemoryHeap.cpp:253
namespace ns_Scaleform_MemoryHeapMH_AddRef {
class hkDefaultImage;

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* section);

extern char* Scaleform_HeapMH_GlobalRootMH;  // the image manager (its critical section at +0x8)

// src: RTTI (slot 49 of hkDefaultImage's vtable); the function's name is not known. Adds a reference to the image
// (+0x20) under the manager's critical section.
void Scaleform_MemoryHeapMH_AddRef(hkDefaultImage* object)
{
    char* manager = Scaleform_HeapMH_GlobalRootMH;
    EnterCriticalSection(manager + 8);
    ++*reinterpret_cast<int*>(reinterpret_cast<char*>(object) + 0x20);
    LeaveCriticalSection(manager + 8);
}
}   // namespace ns_Scaleform_MemoryHeapMH_AddRef

// @f4 0x142039780  Scaleform/kernel/heapmh/HeapMH_MemoryHeap.cpp:155
// Always true (a trivial override).
bool Scaleform_MemoryHeapMH_ArenaIsEmpty()
{
    return true;
}

// @f4 0x142039790  Scaleform/kernel/heapmh/HeapMH_MemoryHeap.cpp:64
namespace ns_Scaleform_MemoryHeap_CleanUpMH {
extern void* Scaleform_HeapMH_GlobalRootMH;
void Scaleform_HeapMH_RootMH_dtor(void*);

void Scaleform_MemoryHeap_CleanUpMH()
{
    if (Scaleform_HeapMH_GlobalRootMH != 0)
    {
        Scaleform_HeapMH_RootMH_dtor(Scaleform_HeapMH_GlobalRootMH);
        Scaleform_HeapMH_GlobalRootMH = 0;
    }
}
}   // namespace ns_Scaleform_MemoryHeap_CleanUpMH

// @f4 0x1420397c0  Scaleform/kernel/heapmh/HeapMH_MemoryHeap.cpp:147
// Does nothing (an empty override or callback).
void Scaleform_MemoryHeapMH_CreateArena()
{
}

// @f4 0x142039890  Scaleform/kernel/heapmh/HeapMH_MemoryHeap.cpp:77
namespace ns_Scaleform_MemoryHeap_CreateRootHeapMH_HeapDesc {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* cs);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* cs);

struct RootMH {
    char pad00[8];
    char lock[0x28];            // 0x08 CRITICAL_SECTION
};

struct HeapDesc {
    uint64_t data[6];           // 0x00
    uint64_t flag;              // 0x30
    uint64_t tail;              // 0x38
};

struct Node;

extern RootMH* Scaleform_HeapMH_GlobalRootMH;
extern Node* Scaleform_Memory_pGlobalHeap;
Node* Scaleform_HeapMH_RootMH_CreateHeap(RootMH* pool, const char* name, void* owner, HeapDesc* params);

Node* Scaleform_MemoryHeap_CreateRootHeapMH_HeapDesc(const HeapDesc& desc)
{
    RootMH* pool = Scaleform_HeapMH_GlobalRootMH;
    if (!pool)
        return 0;
    EnterCriticalSection(pool->lock);
    if (Scaleform_Memory_pGlobalHeap) {
        LeaveCriticalSection(pool->lock);
        return 0;
    }
    HeapDesc d2 = desc;
    d2.flag = 1;
    Scaleform_Memory_pGlobalHeap = Scaleform_HeapMH_RootMH_CreateHeap(Scaleform_HeapMH_GlobalRootMH, "Global", 0, &d2);
    LeaveCriticalSection(pool->lock);
    return Scaleform_Memory_pGlobalHeap;
}
}   // namespace ns_Scaleform_MemoryHeap_CreateRootHeapMH_HeapDesc

// @f4 0x142039940  Scaleform/kernel/heapmh/HeapMH_MemoryHeap.cpp:100
namespace ns_Scaleform_MemoryHeap_CreateRootHeapMH_HeapMH_MemoryHeap {
struct ScaleformHeap;
struct HeapSettings
{
    uint32_t flags;
    uint64_t alignment;
    uint64_t granularity;
    uint64_t reserve;
    uint64_t directAllocationThreshold;
    uint64_t limit;
    uint64_t heapId;
    uint64_t arena;
};

ScaleformHeap* Scaleform_MemoryHeap_CreateRootHeapMH_HeapDesc(const HeapSettings& settings);

ScaleformHeap* Scaleform_MemoryHeap_CreateRootHeapMH_HeapMH_MemoryHeap()
{
    HeapSettings desc;
    desc.arena = 0;
    desc.flags = 8;
    desc.alignment = 16;
    desc.granularity = 0x4000;
    desc.reserve = 0x4000;
    desc.directAllocationThreshold = 0x40000;
    desc.limit = 0;
    desc.heapId = 1;
    return Scaleform_MemoryHeap_CreateRootHeapMH_HeapDesc(desc);
}
}   // namespace ns_Scaleform_MemoryHeap_CreateRootHeapMH_HeapMH_MemoryHeap

// @f4 0x142039990  Scaleform/kernel/heapmh/HeapMH_MemoryHeap.cpp:151
// Does nothing (an empty override or callback).
void Scaleform_MemoryHeapMH_DestroyArena()
{
}

// @f4 0x1420399a0  Scaleform/kernel/SF_Atomic.h:983
extern void (*imp_EnterCriticalSection)(void);

void Scaleform_Lock_DoLock(void)
{
    imp_EnterCriticalSection();
    return;
}

// @f4 0x1420399b0  Scaleform/kernel/SF_Atomic.h:1104
extern void (*imp_EnterCriticalSection)(void);

void Scaleform_LockSafe_DoLock(void)
{
    imp_EnterCriticalSection();
    return;
}

// @f4 0x1420399c0  Scaleform/kernel/sf_radixtree.h:203
namespace ns_Scaleform_RadixTree_FindGrEq_HeapMH {
struct NodeMH {
    void* Parent;
    NodeMH* child[2];
};

NodeMH* Scaleform_RadixTree_FindGrEq_HeapMH(NodeMH** root, uint64_t key)
{
    NodeMH* best = 0;
    uint64_t bestDist = (uint64_t)-1;
    NodeMH* node = *root;

    if (node != 0) {
        NodeMH* candidate = 0;
        uint64_t shiftedKey = key;

        for (;;) {
            uint64_t diff = (uint64_t)node - key;
            if ((uint64_t)node >= key && diff < bestDist) {
                best = node;
                bestDist = diff;
                if (diff == 0)
                    return node;
            }
            NodeMH* right = node->child[1];
            uint64_t bit = shiftedKey >> 63;
            node = node->child[bit];
            if (right != 0 && right != node)
                candidate = right;
            if (node == 0)
                break;
            shiftedKey += shiftedKey;
        }

        while (candidate != 0) {
            uint64_t diff = (uint64_t)candidate - key;
            if ((uint64_t)candidate >= key && diff < bestDist) {
                bestDist = diff;
                best = candidate;
            }
            uint64_t index = (candidate->child[0] == 0);
            candidate = candidate->child[index];
        }
    }

    return best;
}
}   // namespace ns_Scaleform_RadixTree_FindGrEq_HeapMH

// @f4 0x142039a80  Scaleform/kernel/heapmh/HeapMH_MemoryHeap.cpp:701
namespace ns_Scaleform_MemoryHeapMH_Free {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10;
};

struct Object2
{
    uint8_t pad0[0x98];
    unsigned char m98;
    uint8_t pad99[0x27];
    unsigned char mc0;
    uint8_t padc1[0x7];
    void* mc8;
};

struct Object3
{
    uint8_t pad0[0x8];
    unsigned char m8;
};

struct Object4
{
    uint8_t pad0[0x18];
    void* m18;
};

struct Object5
{
    uint8_t pad0[0x98];
    unsigned char m98;
    uint8_t pad99[0x27];
    unsigned char mc0;
    uint8_t padc1[0x7];
    void* mc8;
};

struct Object6
{
    uint8_t pad0[0x30];
    void* m30;
};

extern void* Scaleform_HeapMH_GlobalRootMH;
extern void* imp_LeaveCriticalSection;
extern void* imp_EnterCriticalSection;
Object4* Scaleform_RadixTree_FindGrEq_HeapMH(void*, void*);
Object* Scaleform_HeapMH_RootMH_ResolveAddress(uintptr_t, void*);
void Scaleform_HeapMH_AllocEngineMH_Free_NodeMH(void*, Object4*, void*, bool);
void Scaleform_HeapMH_AllocEngineMH_Free_PageMH(void*, Object*, void*, int);

void Scaleform_MemoryHeapMH_Free(void* apArg1, void* ptr)
{
    Object* result;
    Object2* value2;
    Object3* value8;
    Object4* result7;
    Object5* sub;
    void* value24;

    if (ptr == 0)
        return;

    result = Scaleform_HeapMH_RootMH_ResolveAddress((uintptr_t)Scaleform_HeapMH_GlobalRootMH, ptr);
    if (result != 0)
    {
        value2 = result->m10;
        if (value2->mc0 != 0)
        {
            ((void (__stdcall*)(void*))imp_EnterCriticalSection)(&value2->m98);
            Scaleform_HeapMH_AllocEngineMH_Free_PageMH(value2->mc8, result, ptr, 0);
            ((void (__stdcall*)(void*))imp_LeaveCriticalSection)(&value2->m98);
        }
        else
        {
            Scaleform_HeapMH_AllocEngineMH_Free_PageMH(value2->mc8, result, ptr, 0);
        }
        value24 = value2;
    }
    else
    {
        value8 = (Object3*)Scaleform_HeapMH_GlobalRootMH;
        ((void (__stdcall*)(void*))imp_EnterCriticalSection)(&value8->m8);
        result7 = Scaleform_RadixTree_FindGrEq_HeapMH((uint8_t*)Scaleform_HeapMH_GlobalRootMH + 0x48, ptr);
        sub = (Object5*)(((uintptr_t)result7->m18) & 0xfffffffffffffffc);
        ((void (__stdcall*)(void*))imp_LeaveCriticalSection)(&value8->m8);

        if (sub->mc0 != 0)
        {
            ((void (__stdcall*)(void*))imp_EnterCriticalSection)(&sub->m98);
            value8 = (Object3*)Scaleform_HeapMH_GlobalRootMH;
            ((void (__stdcall*)(void*))imp_EnterCriticalSection)(&value8->m8);
            Scaleform_HeapMH_AllocEngineMH_Free_NodeMH(sub->mc8, result7, ptr, true);
            ((void (__stdcall*)(void*))imp_LeaveCriticalSection)(&value8->m8);
            ((void (__stdcall*)(void*))imp_LeaveCriticalSection)(&sub->m98);
        }
        else
        {
            value8 = (Object3*)Scaleform_HeapMH_GlobalRootMH;
            ((void (__stdcall*)(void*))imp_EnterCriticalSection)(&value8->m8);
            Scaleform_HeapMH_AllocEngineMH_Free_NodeMH(sub->mc8, result7, ptr, true);
            ((void (__stdcall*)(void*))imp_LeaveCriticalSection)(&value8->m8);
        }
        value24 = sub;
    }

    if (ptr == ((Object6*)value24)->m30)
    {
        void** vtable = *(void***)value24;
        ((void (__fastcall*)(void*))vtable[8])(value24);
    }
}
}   // namespace ns_Scaleform_MemoryHeapMH_Free

// @f4 0x142039c00  Scaleform/kernel/heapmh/HeapMH_MemoryHeap.cpp:945
namespace ns_Scaleform_MemoryHeapMH_FreeSysDirect {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* cs);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* cs);
extern "C" void* Scaleform_HeapMH_GlobalRootMH;

struct Cls {
    void* vtable;
    uint8_t unk08[0x18];
};

extern "C" void Scaleform_MemoryHeapMH_FreeSysDirect(void* a, void* ptr, void* size)
{
    void* rbx = Scaleform_HeapMH_GlobalRootMH;
    EnterCriticalSection(reinterpret_cast<uint8_t*>(rbx) + 8);
    void* rax = Scaleform_HeapMH_GlobalRootMH;
    void* rcx = *reinterpret_cast<void**>(rax);
    void* fn = *reinterpret_cast<void**>(rcx);
    reinterpret_cast<void(__fastcall*)(void*, void*, void*, int)>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(fn) + 0x20))(rcx, ptr, size, 8);
    LeaveCriticalSection(reinterpret_cast<uint8_t*>(rbx) + 8);
}
}   // namespace ns_Scaleform_MemoryHeapMH_FreeSysDirect

// @f4 0x142039d10  Scaleform/kernel/heapmh/HeapMH_MemoryHeap.cpp:184
class CriticalSectionGuard {
    CRITICAL_SECTION* lock_;
public:
    explicit CriticalSectionGuard(CRITICAL_SECTION* lock) : lock_(lock) { EnterCriticalSection(lock_); }
    ~CriticalSectionGuard() { LeaveCriticalSection(lock_); }
};

uint64_t Scaleform_MemoryHeapMH_GetFootprint(uint64_t self)
{
    CriticalSectionGuard lockGuard(reinterpret_cast<CRITICAL_SECTION*>(self + 0x98));
    const uint64_t value291 = *reinterpret_cast<const uint64_t*>(self + 0xc8);
    const uint64_t value391 = *reinterpret_cast<const uint64_t*>(value291 + 0x230);
    return value391;
}

// @f4 0x142039da0  Scaleform/kernel/heapmh/HeapMH_MemoryHeap.cpp:1036
namespace ns_Scaleform_MemoryHeapMH_GetRootStats {
// Layout of the root memory statistics block  // src: PDB 1.10.155
struct RootStats
{
    unsigned __int64 SysMemFootprint;
    unsigned __int64 SysMemUsedSpace;
    unsigned __int64 PageMapFootprint;
    unsigned __int64 PageMapUsedSpace;
    unsigned __int64 BookkeepingFootprint;
    unsigned __int64 BookkeepingUsedSpace;
    unsigned __int64 DebugInfoFootprint;
    unsigned __int64 DebugInfoUsedSpace;
    unsigned __int64 UserDebugFootprint;
    unsigned __int64 UserDebugUsedSpace;
};

// Virtual table of the Scaleform memory heap  // src: PDB 1.10.155
struct MemoryHeapMH
{
    virtual void dtr_MemoryHeap() = 0;
    virtual void CreateArena() = 0;
    virtual void DestroyArena() = 0;
    virtual void ArenaIsEmpty() = 0;
    virtual void CreateHeap() = 0;
    virtual void SetLimitHandler() = 0;
    virtual void SetLimit() = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void Alloc() = 0;
    virtual void Alloc_2() = 0;
    virtual void Realloc() = 0;
    virtual void Free() = 0;
    virtual void AllocAutoHeap() = 0;
    virtual void AllocAutoHeap_2() = 0;
    virtual void GetAllocHeap() = 0;
    virtual void GetUsableSize() = 0;
    virtual void AllocSysDirect() = 0;
    virtual void FreeSysDirect() = 0;
    virtual void GetStats() = 0;
    virtual unsigned __int64 GetFootprint() = 0;
    virtual unsigned __int64 GetTotalFootprint() = 0;
    virtual unsigned __int64 GetUsedSpace() = 0;
    virtual unsigned __int64 GetTotalUsedSpace() = 0;
    virtual void GetRootStats(RootStats *) = 0;
    virtual void VisitMem() = 0;
    virtual void VisitRootSegments() = 0;
    virtual void VisitHeapSegments() = 0;
    virtual void SetTracer() = 0;
    virtual void destroyItself() = 0;
    virtual void ultimateCheck() = 0;
    virtual void releaseCachedMem() = 0;
    virtual void dumpMemoryLeaks() = 0;
    virtual void checkIntegrity() = 0;
    virtual void getUserDebugStats(RootStats *) = 0;
};

// Scaleform_MemoryHeapMH_GetRootStats  // src: PDB 1.10.155 Scaleform::MemoryHeapMH::GetRootStats
void Scaleform_MemoryHeapMH_GetRootStats(MemoryHeapMH *apHeap, RootStats *stats)
{
    stats->UserDebugFootprint = 0;
    stats->UserDebugUsedSpace = 0;
    apHeap->getUserDebugStats(stats);
    stats->DebugInfoFootprint = 0;
    stats->DebugInfoUsedSpace = 0;
    stats->SysMemFootprint = apHeap->GetTotalFootprint() + stats->DebugInfoFootprint + stats->UserDebugFootprint;

    stats->SysMemUsedSpace = apHeap->GetTotalUsedSpace() + stats->DebugInfoFootprint + stats->UserDebugFootprint;
    stats->PageMapFootprint = 0;
    stats->PageMapUsedSpace = 0;
    stats->BookkeepingFootprint = 0;
    stats->BookkeepingUsedSpace = 0;
}
}   // namespace ns_Scaleform_MemoryHeapMH_GetRootStats

// @f4 0x14203a0b0  Scaleform/kernel/heapmh/HeapMH_MemoryHeap.cpp:209
namespace ns_Scaleform_MemoryHeapMH_GetUsedSpace {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CriticalSection* lock);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CriticalSection* lock);

struct LockScope
{
    CriticalSection* lock;

    void Enter(CriticalSection* section)
    {
        lock = section;
        EnterCriticalSection(lock);
    }

    void Leave()
    {
        LeaveCriticalSection(lock);
    }
};

struct SharedObject;

struct AllocEngineMH
{
    unsigned char stateBeforeObject[0x238];
    SharedObject* object;
};

struct MemoryHeapMH
{
    unsigned char stateBeforeLock[0x98];
    CriticalSection lock;
    uint64_t stateAfterLock;
    AllocEngineMH* sharedState;

    SharedObject* Scaleform_MemoryHeapMH_GetUsedSpace();
};

SharedObject* MemoryHeapMH::Scaleform_MemoryHeapMH_GetUsedSpace()
{
    LockScope scope;
    scope.Enter(&lock);
    SharedObject* object = sharedState->object;
    scope.Leave();
    return object;
}
}   // namespace ns_Scaleform_MemoryHeapMH_GetUsedSpace

// @f4 0x14203a300  Scaleform/kernel/heapmh/HeapMH_MemoryHeap.cpp:262
namespace ns_Scaleform_MemoryHeapMH_Release {
// Scaleform::MemoryHeapMH::Release()
// src: PC_PDB_2019 0x14203a300 (Scaleform/Kernel/HeapMH/HeapMH_MemoryHeap.cpp)
// Drops a reference under the parent's heap lock and the root lock; the last one destroys the heap, unlinks it
// from the parent's child list and hands it back to the root, then releases the parent.

struct RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned __int64 SpinCount;
};

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(RTL_CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(RTL_CRITICAL_SECTION* lpCriticalSection);

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    // src: Scaleform SDK (Lock over a critical section, with a scoped Locker)
    class Lock
    {
    public:
        void DoLock() { EnterCriticalSection(&cs); }
        void Unlock() { LeaveCriticalSection(&cs); }

        class Locker
        {
        public:
            Locker(Lock* lock) : pLock(lock) { pLock->DoLock(); }
            ~Locker() { pLock->Unlock(); }

            Lock* pLock;
        };

        RTL_CRITICAL_SECTION cs;
    };

    // src: Scaleform SDK (MemoryHeap)
    class MemoryHeap
    {
    public:
        // src: Scaleform SDK (MemoryHeap::HeapDesc)
        struct HeapDesc
        {
            unsigned Flags;      // 38
            UPInt MinAlign;      // 40
            UPInt Granularity;   // 48
            UPInt Reserve;       // 50
            UPInt Threshold;     // 58
            UPInt Limit;         // 60
            UPInt HeapId;        // 68
            UPInt Arena;         // 70
        };

        // src: Scaleform SDK (MemoryHeap::HeapInfo)
        struct HeapInfo
        {
            HeapDesc Desc;          // 38
            MemoryHeap* pParent;    // 78
            char* pName;            // 80
        };

        virtual ~MemoryHeap() throw();
        virtual void CreateArena() throw();
        virtual void DestroyArena() throw();
        virtual bool ArenaIsEmpty() throw();
        virtual MemoryHeap* CreateHeap() throw();
        virtual void SetLimitHandler() throw();
        virtual void SetLimit() throw();
        virtual void AddRef() throw();
        virtual void Release() throw();
        virtual void* Alloc(UPInt size, const void* info) throw();
        virtual void* Alloc(UPInt size, UPInt align, const void* info) throw();
        virtual void* Realloc(void* oldPtr, UPInt newSize) throw();
        virtual void Free(void* ptr) throw();
        virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const void* info) throw();
        virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, UPInt align, const void* info) throw();
        virtual MemoryHeap* GetAllocHeap(const void* thisPtr) throw();
        virtual UPInt GetUsableSize(const void* ptr) throw();
        virtual void* AllocSysDirect(UPInt size) throw();
        virtual void FreeSysDirect(void* ptr, UPInt size) throw();
        virtual bool GetStats(void* bag) throw();
        virtual UPInt GetFootprint() const throw();
        virtual UPInt GetTotalFootprint() const throw();
        virtual UPInt GetUsedSpace() const throw();
        virtual UPInt GetTotalUsedSpace() const throw();
        virtual void GetRootStats(void* stats) throw();
        virtual void VisitMem(void* visitor, unsigned flags) throw();
        virtual void VisitRootSegments(void* visitor) throw();
        virtual void VisitHeapSegments(void* visitor) const throw();
        virtual void SetTracer(void* tracer) throw();
        virtual void ultimateCheck() throw();
        virtual void releaseCachedMem() throw();
        virtual bool dumpMemoryLeaks() throw();
        virtual void destroyItself() throw();

        // ListNode<MemoryHeap>
        void RemoveNode()
        {
            pPrev->pNext = pNext;
            pNext->pPrev = pPrev;
        }

        MemoryHeap* pPrev;          // 08
        MemoryHeap* pNext;          // 10
        UPInt SelfSize;             // 18
        volatile unsigned RefCount; // 20
        UPInt OwnerThreadId;        // 28
        void* pAutoRelease;         // 30
        HeapInfo Info;              // 38
        MemoryHeap* pChildPrev;     // 88 ChildHeaps root
        MemoryHeap* pChildNext;     // 90
        Lock HeapLock;              // 98
    };

    class MemoryHeapMH;

namespace HeapMH
{
    // src: Scaleform SDK (RootMH, reduced)
    class RootMH
    {
    public:
        Lock* GetLock() { return &RootLock; }
        void DestroyHeap(MemoryHeapMH* heap) throw();

        void* pSysAlloc;    // 00
        Lock RootLock;      // 08
    };
}

    // src: PC_PDB_2019 (MemoryHeapMH)
    class MemoryHeapMH : public MemoryHeap
    {
    public:
        virtual void Release() throw();

        void* pEngine;        // c8
        void* pDebugStorage;  // d0
    };
}

extern Scaleform::HeapMH::RootMH* Scaleform_HeapMH_GlobalRootMH;   // Scaleform::HeapMH::GlobalRootMH

namespace Scaleform
{
    void MemoryHeapMH::Release()
    {
        MemoryHeap* parent = Info.pParent;
        if (parent)
        {
            {
                Lock::Locker parentLock(&parent->HeapLock);
                Lock::Locker rootLock(Scaleform_HeapMH_GlobalRootMH->GetLock());
                if (--RefCount == 0)
                {
                    destroyItself();
                    RemoveNode();
                    Scaleform_HeapMH_GlobalRootMH->DestroyHeap(this);
                }
                else
                {
                    parent = 0;
                }
            }
            if (parent)
                parent->Release();
        }
        else
        {
            Lock::Locker rootLock(Scaleform_HeapMH_GlobalRootMH->GetLock());
            --RefCount;
        }
    }
}
}   // namespace ns_Scaleform_MemoryHeapMH_Release

// @f4 0x14203a4a0  Scaleform/kernel/heapmh/HeapMH_MemoryHeap.cpp:241
namespace ns_Scaleform_MemoryHeapMH_SetLimit {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapMH/HeapMH_MemoryHeap.cpp, MemoryHeapMH::SetLimit
// src: PC_PDB_2019 0x14203a4a0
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

namespace HeapMH {

class AllocEngineMH
{
public:
    UPInt SetLimit(UPInt lim)  { return Limit = lim; }
    UPInt GetFootprint() const { return Footprint; }
private:
    char  pad0[0x230];
    UPInt Footprint;
    char  pad1[8];
    UPInt Limit;
};

}

class MemoryHeap
{
public:
    virtual ~MemoryHeap() {}
};

class MemoryHeapMH : public MemoryHeap
{
public:
    virtual void SetLimit(UPInt newLimit);
private:
    char                        pad0[0x58];
    struct { struct { UPInt Limit; } Desc; } Info;
    char                        pad1[0x30];
    Lock                        HeapLock;
    char                        pad2[8];
    HeapMH::AllocEngineMH*      pEngine;
};

void MemoryHeapMH::SetLimit(UPInt newLimit)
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
}   // namespace ns_Scaleform_MemoryHeapMH_SetLimit

// @f4 0x14203a570  Scaleform/kernel/heapmh/HeapMH_MemoryHeap.cpp:1058
// Does nothing (an empty override or callback).
void Scaleform_MemoryHeapMH_SetTracer()
{
}

// @f4 0x14203a580  Scaleform/kernel/SF_Atomic.h:984
extern void (*imp_LeaveCriticalSection)(void);

void Scaleform_Lock_Unlock(void)
{
    imp_LeaveCriticalSection();
    return;
}

// @f4 0x14203a590  Scaleform/kernel/SF_Atomic.h:1112
extern void (*imp_LeaveCriticalSection)(void);

void Scaleform_LockSafe_Unlock(void)
{
    imp_LeaveCriticalSection();
    return;
}

// @f4 0x14203a5a0  Scaleform/kernel/heapmh/HeapMH_MemoryHeap.cpp:1009
// Does nothing (an empty override or callback).
void Scaleform_MemoryHeapMH_VisitHeapSegments()
{
}

// @f4 0x14203a5b0  Scaleform/kernel/heapmh/HeapMH_MemoryHeap.cpp:1004
// Does nothing (an empty override or callback).
void Scaleform_MemoryHeapMH_VisitMem()
{
}

// @f4 0x14203a5c0  Scaleform/kernel/heapmh/HeapMH_MemoryHeap.cpp:1014
// Does nothing (an empty override or callback).
void Scaleform_MemoryHeapMH_VisitRootSegments()
{
}

// @f4 0x14203a5d0  Scaleform/kernel/heapmh/HeapMH_MemoryHeap.cpp:464
namespace ns_Scaleform_MemoryHeapMH_allocMem_HeapMH_PageInfoMH_HeapMH_MemoryHeap {
void Scaleform_HeapMH_AllocEngineMH_Alloc(void* target, void* first, void* second, void* scratch, bool flag);

// Calls Scaleform_HeapMH_AllocEngineMH_Alloc on the object's target (+0xC8) with its fourth and fifth arguments, a scratch buffer and the flag.
void Scaleform_MemoryHeapMH_allocMem_HeapMH_PageInfoMH_HeapMH_MemoryHeap(const char* object, void* parentInfo, void* thisPtr, void* size, void* align, void* info, bool globalLocked)
{
    char pageInfo[0x20];
    Scaleform_HeapMH_AllocEngineMH_Alloc(*reinterpret_cast<void* const*>(object + 0xC8), size, align, pageInfo, globalLocked);
}
}   // namespace ns_Scaleform_MemoryHeapMH_allocMem_HeapMH_PageInfoMH_HeapMH_MemoryHeap

// @f4 0x14203a610  Scaleform/kernel/heapmh/HeapMH_MemoryHeap.cpp:423
namespace ns_Scaleform_MemoryHeapMH_allocMem_HeapMH_PageInfoMH_HeapMH_MemoryHeap_2 {
// Forwards a request to the record's handler.  src: traced callee
extern "C" void Scaleform_HeapMH_AllocEngineMH_Alloc_2(void* handler, void* request, void* storage, uint8_t flag);

// The object that owns the handler at +0xc8.  src: reasoned name
struct MemoryHeapMH {
    char pad00[0xc8];
    void* handler;   // +0x0c8
    void allocMem(void* parentInfo, void* thisPtr, void* request, void* unused, bool flag);
};

// Runs one request through the owner's handler, passing a scratch buffer.
// src: reasoned name
void MemoryHeapMH::allocMem(void* parentInfo, void* thisPtr, void* size,
                   void* info, bool globalLocked)
{
    char pageInfo[0x20];
    Scaleform_HeapMH_AllocEngineMH_Alloc_2(handler, size, pageInfo, globalLocked);
}
}   // namespace ns_Scaleform_MemoryHeapMH_allocMem_HeapMH_PageInfoMH_HeapMH_MemoryHeap_2

// @f4 0x14203a640  Scaleform/kernel/heapmh/HeapMH_MemoryHeap.cpp:392
namespace ns_Scaleform_MemoryHeapMH_allocMem_HeapMH_MemoryHeap {
void Scaleform_HeapMH_AllocEngineMH_Alloc(void* target, void* first, void* second, void* scratch, bool flag);

// Calls Scaleform_HeapMH_AllocEngineMH_Alloc on the object's target (+0xC8) with the two arguments, a scratch buffer and the flag.
void Scaleform_MemoryHeapMH_allocMem_HeapMH_MemoryHeap(const char* object, void* size, void* align, void* info, bool globalLocked)
{
    char pageInfo[0x20];
    Scaleform_HeapMH_AllocEngineMH_Alloc(*reinterpret_cast<void* const*>(object + 0xC8), size, align, pageInfo, globalLocked);
}
}   // namespace ns_Scaleform_MemoryHeapMH_allocMem_HeapMH_MemoryHeap

// @f4 0x14203a670  Scaleform/kernel/heapmh/HeapMH_MemoryHeap.cpp:360
namespace ns_Scaleform_MemoryHeapMH_allocMem_HeapMH_MemoryHeap_2 {
void Scaleform_HeapMH_AllocEngineMH_Alloc_2(void* target, void* argument, void* scratch);

// Calls Scaleform_HeapMH_AllocEngineMH_Alloc_2 on the object's target (+0xC8) with the argument and a scratch buffer on the stack.
void Scaleform_MemoryHeapMH_allocMem_HeapMH_MemoryHeap_2(const char* object, void* size)
{
    char pageInfo[0x20];
    Scaleform_HeapMH_AllocEngineMH_Alloc_2(*reinterpret_cast<void* const*>(object + 0xC8), size, pageInfo);
}
}   // namespace ns_Scaleform_MemoryHeapMH_allocMem_HeapMH_MemoryHeap_2

// @f4 0x14203a690  Scaleform/kernel/heapmh/HeapMH_MemoryHeap.cpp:1073
// Does nothing (an empty override or callback).
void Scaleform_MemoryHeapMH_checkIntegrity()
{
}

// @f4 0x14203a6a0  Scaleform/kernel/heapmh/HeapMH_MemoryHeap.cpp:332
namespace ns_Scaleform_MemoryHeapMH_destroyItself {
class MemoryHeap;

struct ListLink {
    MemoryHeap* prev;
    MemoryHeap* next;
};

class NodeBase {
public:
    virtual void v00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void Realloc();
    virtual void Free();
    virtual void v0d();
    virtual void v0e();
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
    virtual void Release();
};

class MemoryHeap : public NodeBase, public ListLink {
};

struct NodeManager;
extern NodeManager* Scaleform_HeapMH_GlobalRootMH;
struct MemoryHeapMH;
void Scaleform_HeapMH_RootMH_DestroyHeap(NodeManager* manager, MemoryHeapMH* owner);

struct MemoryHeapMH {
    void Scaleform_MemoryHeapMH_destroyItself();

    uint8_t unk00[0x88];
    ListLink nodes;
};

// Releases every node, then unregisters.
void MemoryHeapMH::Scaleform_MemoryHeapMH_destroyItself() {
    MemoryHeap* node = nodes.next;
    ListLink* sentinel = &nodes;
    while (node != static_cast<MemoryHeap*>(sentinel)) {
        MemoryHeap* next = node->next;
        node->Release();
        node = next;
    }
    Scaleform_HeapMH_RootMH_DestroyHeap(Scaleform_HeapMH_GlobalRootMH, this);
}
}   // namespace ns_Scaleform_MemoryHeapMH_destroyItself

// @f4 0x14203a710  Scaleform/kernel/heapmh/HeapMH_MemoryHeap.cpp:303
// Always false (a trivial override).
bool Scaleform_MemoryHeapMH_dumpMemoryLeaks()
{
    return false;
}

// @f4 0x14203a890  Scaleform/kernel/heapmh/HeapMH_MemoryHeap.cpp:1086
namespace ns_Scaleform_SysAlloc_initHeapEngine {
extern unsigned char HeapRootMemMH[];
extern void* Scaleform_HeapMH_GlobalRootMH;
void* Scaleform_MemoryHeap_CreateRootHeapMH_HeapDesc(void*);
void Scaleform_HeapMH_RootMH_ctor(void*, void*);

bool Scaleform_SysAlloc_initHeapEngine(void* apArg1, void* heapDesc)
{
    if (Scaleform_HeapMH_GlobalRootMH == 0)
    {
        Scaleform_HeapMH_RootMH_ctor(HeapRootMemMH, apArg1);
    }
    return (Scaleform_MemoryHeap_CreateRootHeapMH_HeapDesc(heapDesc) != 0);
}
}   // namespace ns_Scaleform_SysAlloc_initHeapEngine

// @f4 0x14203a8d0  Scaleform/kernel/heapmh/HeapMH_MemoryHeap.cpp:813
namespace ns_Scaleform_MemoryHeapMH_reallocMem_NodeMH {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {

namespace HeapMH {

struct NodeMH;

struct PageInfoMH
{
    uint8_t unknown000[0x20];
};

class AllocEngineMH
{
public:
    void* ReallocInNode(NodeMH* node, void* oldPtr, uint64_t newSize, PageInfoMH* pageInfo, bool canMove);
};

}

class MemoryHeapMH
{
public:
    uint8_t unknown000[0xc8];
    Scaleform::HeapMH::AllocEngineMH* allocator;
};

}

void* Scaleform_MemoryHeapMH_reallocMem(Scaleform::MemoryHeapMH* object, Scaleform::HeapMH::NodeMH* node, void* oldPtr, uint64_t newSize, bool globalLocked)
{
    Scaleform::HeapMH::PageInfoMH newPageInfo;
    return object->allocator->ReallocInNode(node, oldPtr, newSize, &newPageInfo, globalLocked);
}
}   // namespace ns_Scaleform_MemoryHeapMH_reallocMem_NodeMH

// @f4 0x14203a9e0  Scaleform/kernel/heapmh/HeapMH_MemoryHeap.cpp:1078
// Empty stub: returns immediately without touching any state.
void Scaleform_MemoryHeapMH_releaseCachedMem() {
}

// @f4 0x14203a9f0  Scaleform/kernel/heapmh/HeapMH_MemoryHeap.cpp:1094
extern void* Scaleform_HeapMH_GlobalRootMH;

bool Scaleform_MemoryHeap_ReleaseRootHeapMH();
void Scaleform_HeapMH_RootMH_dtor(void* ptr);

bool Scaleform_SysAlloc_shutdownHeapEngine()
{
    bool result = Scaleform_MemoryHeap_ReleaseRootHeapMH();
    void* ptr = Scaleform_HeapMH_GlobalRootMH;
    if (ptr != 0) {
        Scaleform_HeapMH_RootMH_dtor(ptr);
        Scaleform_HeapMH_GlobalRootMH = 0;
    }
    return result;
}

// @f4 0x14203aa30  Scaleform/kernel/heapmh/HeapMH_MemoryHeap.cpp:1068
// Empty stub: returns immediately without touching any state.
void Scaleform_MemoryHeapMH_ultimateCheck() {
}
