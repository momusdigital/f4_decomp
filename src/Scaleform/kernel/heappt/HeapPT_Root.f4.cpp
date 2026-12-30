// Functions of Scaleform/kernel/heappt/HeapPT_Root in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <new>
#include <windows.h>

// @f4 0x1422f39c0  Scaleform/kernel/heappt/HeapPT_Root.cpp:569
namespace ns_Scaleform_HeapPT_HeapRoot_AllocSysDirect {
extern "C" {
void __declspec(dllimport) EnterCriticalSection(void* lock);
void __declspec(dllimport) LeaveCriticalSection(void* lock);
}

namespace Scaleform {
namespace HeapPT {

// A paged system allocator: the allocation entry is the fifth virtual slot.
struct SysAllocPaged {
    virtual void slot00() {}
    virtual void slot01() {}
    virtual void slot02() {}
    virtual void slot03() {}
    virtual void* Allocate(unsigned __int64 size, unsigned __int64 alignment) { return nullptr; }
};

struct SysAllocWrapper {
    char reserved0[0x140];
    SysAllocPaged* pAllocator;        // +0x140
    char reserved1[8];
    unsigned __int64 granularity;     // +0x150
    unsigned __int64 alignment;       // +0x158
    unsigned __int64 allocatedBytes;  // +0x160
};

struct Starter {
    char reserved[200];
};

struct Bookkeeper {
    char reserved[1624];
};

struct LockSafe {
    char section[40];
};

class ScopedLock {
public:
    explicit ScopedLock(void* p) : pLock(p) { EnterCriticalSection(pLock); }
    ~ScopedLock() { LeaveCriticalSection(pLock); }
    void* pLock;
};

class HeapRoot {
public:
    void* AllocSysDirect(unsigned __int64 size);
private:
    SysAllocWrapper AllocWrapper;                 // +0x000
    Starter AllocStarter;                         // +0x168
    Bookkeeper AllocBookkeeper;                   // +0x230
    LockSafe RootLock;                            // +0x888
    char reserved[2240 - 0x8b0];
};

// src: PC_PDB_2019 0x1422f39c0
void* HeapRoot::AllocSysDirect(unsigned __int64 size)
{
    ScopedLock guard(&RootLock);
    const unsigned __int64 gran = AllocWrapper.granularity;
    const unsigned __int64 bytes = (size + gran - 1) / gran * gran;
    AllocWrapper.allocatedBytes += bytes;
    void* const p = AllocWrapper.pAllocator->Allocate(bytes, AllocWrapper.alignment);
    return p;
}

} // namespace HeapPT
} // namespace Scaleform
}   // namespace ns_Scaleform_HeapPT_HeapRoot_AllocSysDirect

// @f4 0x1422f3af0  Scaleform/kernel/heappt/HeapPT_Root.cpp:373
namespace ns_Scaleform_HeapPT_HeapRoot_ArenaIsEmpty {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapPT/HeapPT_Root.cpp, HeapRoot::ArenaIsEmpty
// src: PC_PDB_2019 0x1422f3af0

typedef size_t UPInt;

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);

namespace Scaleform {

class SysAllocBase {
public:
    virtual ~SysAllocBase() {}
    virtual void vslot1();
    virtual void vslot2();
    virtual void vslot3();
    virtual void vslot4();
    virtual void vslot5();
    virtual void vslot6();
    virtual void vslot7();
    virtual void vslot8();
    virtual void vslot9();
    virtual void vslot10();
    virtual void vslot11();
    virtual UPInt GetUsedSpace() const;
};

namespace HeapPT {

class HeapRoot {
public:
    class Locker {
        void* pLock;
    public:
        Locker(void* lock) : pLock(lock) { EnterCriticalSection(pLock); }
        ~Locker() { LeaveCriticalSection(pLock); }
    };
    SysAllocBase* GetSysAlloc(UPInt arena);
    bool ArenaIsEmpty(UPInt arena);
};

inline SysAllocBase* HeapRoot::GetSysAlloc(UPInt arena)
{
    Locker lock(this + 0x888);
    if (arena)
    {
        return ((SysAllocBase**)*(void**)(this + 0x8b0))[arena - 1];
    }
    return (SysAllocBase*)this;
}

bool HeapRoot::ArenaIsEmpty(UPInt arena)
{
    Locker lock(this + 0x888);
    return GetSysAlloc(arena)->GetUsedSpace() == 0;
}

}  // namespace HeapPT
}  // namespace Scaleform
}   // namespace ns_Scaleform_HeapPT_HeapRoot_ArenaIsEmpty

// @f4 0x1422f3b70  Scaleform/kernel/heappt/HeapPT_Root.cpp:304
namespace ns_Scaleform_HeapPT_HeapRoot_CreateArena {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapPT/HeapPT_Root.cpp, HeapRoot::CreateArena
// src: PC_PDB_2019 0x1422f3b70

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);
extern "C" void* memset(void*, int, size_t);
extern "C" void* memcpy(void*, const void*, size_t);

inline void* operator new(size_t, void* p) { return p; }
inline void operator delete(void*, void*) {}

namespace Scaleform {

typedef size_t UPInt;

class SysAllocPaged { public: virtual ~SysAllocPaged() {} };

class LockSafe
{
public:
    char cs[40];
    class Locker
    {
    public:
        LockSafe* pLock;
        Locker(LockSafe* p) : pLock(p) { EnterCriticalSection(pLock->cs); }
        ~Locker() { LeaveCriticalSection(pLock->cs); }
    };
};

namespace HeapPT {

class SysAllocWrapper : public SysAllocPaged
{
public:
    SysAllocWrapper(SysAllocPaged* a);
    char pad[0x168 - 8];
};

class Bookkeeper
{
public:
    void* Alloc(UPInt size);
    void Free(void* ptr, UPInt size);
};

class HeapRoot
{
public:
    char pad0[0x230];
    Bookkeeper AllocBookkeeper;
    char pad1[0x888 - 0x230 - sizeof(Bookkeeper)];
    LockSafe RootLock;
    SysAllocPaged** pArenas;
    UPInt NumArenas;
    void CreateArena(UPInt arena, SysAllocPaged* sysAlloc);
};

void HeapRoot::CreateArena(UPInt arena, SysAllocPaged* sysAlloc)
{
    LockSafe::Locker lock(&RootLock);
    if (NumArenas < arena)
    {
        UPInt newNumArenas = (arena + 15) & ~15;
        SysAllocPaged** newArenas = (SysAllocPaged**)AllocBookkeeper.Alloc(newNumArenas * sizeof(void*));
        memset(newArenas, 0, newNumArenas * sizeof(void*));
        if (pArenas)
        {
            memcpy(newArenas, pArenas, NumArenas * sizeof(void*));
            AllocBookkeeper.Free(pArenas, NumArenas * sizeof(void*));
        }
        pArenas = newArenas;
        NumArenas = newNumArenas;
    }
    pArenas[arena-1] = (SysAllocPaged*)AllocBookkeeper.Alloc(sizeof(SysAllocWrapper));
    pArenas[arena-1] = ::new(pArenas[arena-1]) SysAllocWrapper(sysAlloc);
}

}}
}   // namespace ns_Scaleform_HeapPT_HeapRoot_CreateArena

// @f4 0x1422f3ca0  Scaleform/kernel/heappt/HeapPT_Root.cpp:396
namespace ns_Scaleform_HeapPT_HeapRoot_CreateHeap {
// Creating a heap: one bookkeeper block holds the heap object, its allocation engine and a copy of its name. The
// engine takes its pages from the heap's arena (or the root allocator); a heap whose engine fails is freed again.

struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* section);

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef unsigned char UByte;

class LockSafe
{
public:
    void DoLock() { EnterCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION*>(&cs)); }
    void Unlock() { LeaveCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION*>(&cs)); }

    class Locker
    {
    public:
        Locker(LockSafe* lock) : pLock(lock) { pLock->DoLock(); }
        ~Locker() { pLock->Unlock(); }

        LockSafe* pLock;
    };

    struct CriticalSection
    {
        void* DebugInfo;
        long LockCount;
        long RecursionCount;
        void* OwningThread;
        void* LockSemaphore;
        UPInt SpinCount;
    } cs;
};

class SysAllocPaged
{
public:
    virtual ~SysAllocPaged();
};

class MemoryHeap
{
public:
    struct HeapDesc
    {
        unsigned Flags;
        UPInt MinAlign;
        UPInt Granularity;
        UPInt Reserve;
        UPInt Threshold;
        UPInt Limit;
        UPInt HeapId;
        UPInt Arena;
    };

    struct HeapInfo
    {
        HeapDesc Desc;
        MemoryHeap* pParent;
        char* pName;
    };

    enum HeapFlags
    {
        Heap_ThreadUnsafe = 0x0001,
        Heap_FastTinyBlocks = 0x0002,
        Heap_FixedGranularity = 0x0004,
        Heap_NoDebugInfo = 0x0010
    };

    virtual ~MemoryHeap();

    void* pPrev;
    void* pNext;
    UPInt SelfSize;
    volatile unsigned RefCount;
    UPInt OwnerThreadId;
    void* pAutoRelease;
    HeapInfo Info;
    void* ChildHeapsPrev;
    void* ChildHeapsNext;
    LockSafe::CriticalSection HeapLock;
    bool UseLocks;
    bool TrackDebugInfo;
};

namespace HeapPT {
class AllocEngine;
class DebugStorage;
class HeapRoot;
}

class MemoryHeapPT : public MemoryHeap
{
    friend class HeapPT::HeapRoot;

    MemoryHeapPT();

public:
    HeapPT::AllocEngine* pEngine;
    HeapPT::DebugStorage* pDebugStorage;
};

namespace HeapPT {

class AllocEngine
{
public:
    AllocEngine(SysAllocPaged* sysAlloc, MemoryHeapPT* heap, unsigned allocFlags, UPInt minAlignSize, UPInt granularity,
                UPInt reserve, UPInt internalThreshold, UPInt limit);

    bool IsValid() const { return Valid; }

    unsigned char unk000[0x6EA];
    bool Valid;
    unsigned char unk6EB[0x65];
};

class SysAllocWrapper : public SysAllocPaged
{
public:
    unsigned char unk008[0x160];
};

class Starter
{
public:
    unsigned char unk000[0xC8];
};

class Bookkeeper
{
public:
    void* Alloc(UPInt size);
    void Free(void* p, UPInt size);

    unsigned char unk000[0x658];
};

class HeapRoot
{
public:
    MemoryHeapPT* CreateHeap(const char* name, MemoryHeapPT* parent, const MemoryHeap::HeapDesc& desc);

    SysAllocPaged* GetSysAlloc(UPInt arena)
    {
        LockSafe::Locker lock(&RootLock);
        if (arena)
            return pArenas[arena - 1];
        return &AllocWrapper;
    }

    SysAllocWrapper AllocWrapper;
    Starter AllocStarter;
    Bookkeeper AllocBookkeeper;
    LockSafe RootLock;
    SysAllocPaged** pArenas;
    UPInt NumArenas;
};

// src: PC_PDB_2019 0x1422f3ca0
MemoryHeapPT* HeapRoot::CreateHeap(const char* name, MemoryHeapPT* parent, const MemoryHeap::HeapDesc& desc)
{
    {
        LockSafe::Locker lock(&RootLock);
    }

    UPInt nameSize = strlen(name);
    UPInt totalSize = (sizeof(MemoryHeapPT) + sizeof(AllocEngine) + nameSize + 1 + 31) & ~UPInt(31);
    UByte* heapBuf = (UByte*)AllocBookkeeper.Alloc(totalSize);
    if (heapBuf == 0)
        return 0;

    unsigned allocFlags = 0;
    if (desc.Flags & MemoryHeap::Heap_FastTinyBlocks)
        allocFlags |= 0x10;
    if ((desc.Flags & MemoryHeap::Heap_FixedGranularity) == 0)
        allocFlags |= 0x20;

    MemoryHeapPT* heap = ::new (heapBuf) MemoryHeapPT;

    AllocEngine* engine = ::new (heapBuf + sizeof(MemoryHeapPT)) AllocEngine(
        GetSysAlloc(desc.Arena), heap, allocFlags, desc.MinAlign, desc.Granularity, desc.Reserve, desc.Threshold, desc.Limit);

    if (!engine->IsValid())
    {
        AllocBookkeeper.Free(heapBuf, totalSize);
        return 0;
    }

    heap->SelfSize = totalSize;
    heap->RefCount = 1;
    heap->pAutoRelease = 0;
    heap->Info.Desc = desc;
    heap->Info.pParent = parent;
    heap->Info.pName = (char*)heapBuf + sizeof(MemoryHeapPT) + sizeof(AllocEngine);
    heap->UseLocks = (desc.Flags & MemoryHeap::Heap_ThreadUnsafe) == 0;
    heap->TrackDebugInfo = (desc.Flags & MemoryHeap::Heap_NoDebugInfo) == 0;
    heap->pEngine = engine;
    memcpy(heap->Info.pName, name, strlen(name) + 1);
    return heap;
}

}
}
}   // namespace ns_Scaleform_HeapPT_HeapRoot_CreateHeap

// @f4 0x1422f3ee0  Scaleform/kernel/heappt/HeapPT_Root.cpp:356
namespace ns_Scaleform_HeapPT_HeapRoot_DestroyAllArenas {
extern "C" {
void __declspec(dllimport) EnterCriticalSection(void* lock);
void __declspec(dllimport) LeaveCriticalSection(void* lock);
}

namespace Scaleform {
namespace HeapPT {

struct SysAllocPaged {
    virtual void Release(void* arg);
};

struct Bookkeeper {
    void Free(void* p, size_t n);
    char reserved[0x658];
};

struct LockSafe {
    char reserved[0x28];
};

struct CriticalGuard {
    void* lock;

    explicit CriticalGuard(void* l) : lock(l) { EnterCriticalSection(lock); }
    ~CriticalGuard() { LeaveCriticalSection(lock); }
};

struct HeapRoot {
    char reserved0[0x168];
    char reserved1[0xC8];
    Bookkeeper AllocBookkeeper;
    LockSafe RootLock;
    SysAllocPaged** pArenas;
    uint64_t NumArenas;

    bool ArenaIsEmpty(size_t index);
    void DestroyAllArenas();
};

// src: PC_PDB_2019 0x1422f3ee0
void HeapRoot::DestroyAllArenas()
{
    CriticalGuard guard(&RootLock);
    if (pArenas) {
        for (size_t i = NumArenas; i != 0; --i) {
            if (pArenas[i - 1]) {
                EnterCriticalSection(&RootLock);
                if (ArenaIsEmpty(i)) {
                    pArenas[i - 1]->Release(0);
                    AllocBookkeeper.Free(pArenas[i - 1], 0x168);
                    pArenas[i - 1] = 0;
                }
                LeaveCriticalSection(&RootLock);
            }
        }
        AllocBookkeeper.Free(pArenas, NumArenas * 8);
        pArenas = 0;
        NumArenas = 0;
    }
}

} // namespace HeapPT
} // namespace Scaleform
}   // namespace ns_Scaleform_HeapPT_HeapRoot_DestroyAllArenas

// @f4 0x1422f3ff0  Scaleform/kernel/heappt/HeapPT_Root.cpp:330
namespace ns_Scaleform_HeapPT_HeapRoot_DestroyArena {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* apSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* apSection);

namespace Scaleform {

class LockSafe
{
public:
    void DoLock() { EnterCriticalSection(this); }
    void Unlock() { LeaveCriticalSection(this); }
    char cs[0x28];

    struct Locker
    {
        explicit Locker(LockSafe* pLock) throw() : pLock(pLock) { pLock->DoLock(); }
        ~Locker() throw() { pLock->Unlock(); }
        LockSafe* pLock;
    };
};

class SysAllocPaged
{
public:
    virtual void Dtor(int flags);
};

namespace HeapPT {

class Bookkeeper
{
public:
    void Free(void* ptr, unsigned __int64 size);
    char data[1624];
};

class HeapRoot
{
public:
    int DestroyArena(unsigned __int64 arena);
    bool ArenaIsEmpty(unsigned __int64 arena);

    char pad000[0x230];
    Bookkeeper AllocBookkeeper;         // 0x230
    LockSafe RootLock;                  // 0x888
    SysAllocPaged** pArenas;            // 0x8b0
    unsigned __int64 NumArenas;         // 0x8b8
};

// src: PC_PDB_2019 0x1422f3ff0
int HeapRoot::DestroyArena(unsigned __int64 arena)
{
    LockSafe::Locker locker(&RootLock);
    int result;
    if (ArenaIsEmpty(arena))
    {
        pArenas[arena - 1]->Dtor(0);
        AllocBookkeeper.Free(pArenas[arena - 1], 0x168);
        pArenas[arena - 1] = 0;
        result = 0;
    }
    else
    {
        result = *(int*)0;
    }
    return result;
}

}}
}   // namespace ns_Scaleform_HeapPT_HeapRoot_DestroyArena

// @f4 0x1422f4110  Scaleform/kernel/heappt/HeapPT_Root.cpp:574
namespace ns_Scaleform_HeapPT_HeapRoot_FreeSysDirect {
extern "C" {
__declspec(dllimport) void __stdcall EnterCriticalSection(void* lpCriticalSection);
__declspec(dllimport) void __stdcall LeaveCriticalSection(void* lpCriticalSection);
}

namespace Scaleform {
struct LockLocker {
    void* pCS;
    LockLocker(void* cs) : pCS(cs) { EnterCriticalSection(pCS); }
    ~LockLocker() { LeaveCriticalSection(pCS); }
};

struct SysAlloc {
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual bool Free(void* ptr, unsigned __int64 size, unsigned __int64 align); // +0x28
};

struct AllocEngine {
    char pad00[0x140];
    SysAlloc* pSysAlloc; // +0x140
    unsigned __int64 pad148;
    unsigned __int64 Granularity;  // +0x150
    unsigned __int64 Alignment;    // +0x158
    unsigned __int64 Footprint;    // +0x160
    char pad168[0x720];
    char CritSec[0x28];            // +0x888

    void FreeSysDirect(void* ptr, unsigned __int64 size);
};

void AllocEngine::FreeSysDirect(void* ptr, unsigned __int64 size) {
    LockLocker lock(CritSec);
    unsigned __int64 aligned = ((size + Granularity - 1) / Granularity) * Granularity;
    Footprint -= aligned;
    pSysAlloc->Free(ptr, aligned, Alignment);
}
}
}   // namespace ns_Scaleform_HeapPT_HeapRoot_FreeSysDirect

// @f4 0x1422f4310  Scaleform/kernel/heappt/HeapPT_Root.cpp:549
namespace ns_Scaleform_HeapPT_HeapRoot_GetStats {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapPT/HeapPT_Root.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1422f4310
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
protected:
    virtual ~SysAllocBase() ;
    virtual bool initHeapEngine(const void* heapDesc) ;
    virtual bool shutdownHeapEngine() ;
};
class SysAllocPaged : public SysAllocBase
{
public:
    struct Info
    {
    };
    virtual void    GetInfo(Info* i) const = 0;
    virtual void*   Alloc(UPInt size, UPInt align) = 0;
    virtual bool    Free(void* ptr, UPInt size, UPInt align) = 0;
    virtual bool    ReallocInPlace(void* oldPtr, UPInt oldSize, UPInt newSize, UPInt align);
    virtual void*   AllocSysDirect(UPInt, UPInt, UPInt*, UPInt*) ;
    virtual bool    FreeSysDirect(void*, UPInt, UPInt)           ;
    virtual UPInt   GetBase() const ;
    virtual UPInt   GetSize() const ;
    virtual UPInt   GetFootprint() const ;
    virtual UPInt   GetUsedSpace() const ;
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct RootStats
    {
        UPInt SysMemFootprint;
        UPInt SysMemUsedSpace;
        UPInt PageMapFootprint;
        UPInt PageMapUsedSpace;
        UPInt BookkeepingFootprint;
        UPInt BookkeepingUsedSpace;
        UPInt DebugInfoFootprint;
        UPInt DebugInfoUsedSpace;
    };
};
}
namespace Scaleform {
namespace Heap {
typedef UInt32 UPIntHalf;
struct HeapSegment : ListNode<HeapSegment>
{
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
    UPIntHalf   AlignShift;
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
public:
    UPInt GetFreeBytes() const { return FreeBlocks << MinShift; }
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
public:
    UPInt   GetFootprint() const { return Footprint; }
    UPInt   GetUsedSpace() const { return Footprint - Allocator.GetFreeBytes(); }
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
public:
    UPInt   GetFootprint() const { return Allocator.GetFootprint(); }
    UPInt   GetUsedSpace() const { return Allocator.GetUsedSpace(); }
private:
    Granulator Allocator;
};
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
public:
    UPInt   GetTotalFreeSpace(UPInt shift) const
    {
        return FreeBlocks << shift;
    }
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
public:
    UPInt GetTotalFreeSpace() const
    {
        return Bin.GetTotalFreeSpace(MinAlignShift);
    }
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
    UPInt  GetFootprint() const { return Footprint; }
    UPInt  GetUsedSpace() const { return Footprint - Allocator.GetTotalFreeSpace(); }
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
    virtual void    GetInfo(Info* i) const;
    virtual void*   Alloc(UPInt size, UPInt alignment);
    virtual bool    Free(void* ptr, UPInt size, UPInt alignment);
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
    virtual void    GetInfo(Info* i) const;
    virtual void*   Alloc(UPInt size, UPInt align);
    virtual bool    Free(void* ptr, UPInt size, UPInt align);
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
    void                GetStats(MemoryHeap::RootStats* stats) const;
private:
    SysAllocWrapper     AllocWrapper;
    Starter             AllocStarter;
    Bookkeeper          AllocBookkeeper;
    mutable LockSafe    RootLock;
};
}}
namespace Scaleform { namespace HeapPT {
void HeapRoot::GetStats(MemoryHeap::RootStats* stats) const
{
    LockSafe::Locker lock(&RootLock);
    stats->SysMemFootprint      = AllocWrapper.GetFootprint();
    stats->SysMemUsedSpace      = AllocWrapper.GetUsedSpace();
    stats->PageMapFootprint     = AllocStarter.GetFootprint();
    stats->PageMapUsedSpace     = AllocStarter.GetUsedSpace();
    stats->BookkeepingFootprint = AllocBookkeeper.GetFootprint();
    stats->BookkeepingUsedSpace = AllocBookkeeper.GetUsedSpace();
    stats->DebugInfoFootprint   = 0;
    stats->DebugInfoUsedSpace   = 0;
}
}}
}   // namespace ns_Scaleform_HeapPT_HeapRoot_GetStats

// @f4 0x1422f4650  Scaleform/kernel/heappt/HeapPT_Root.cpp:532
namespace ns_Scaleform_HeapPT_HeapRoot_VisitSegments {
extern "C" {
void __declspec(dllimport) EnterCriticalSection(void* lock);
void __declspec(dllimport) LeaveCriticalSection(void* lock);
}

namespace Scaleform {
namespace Heap {
class SegVisitor {
public:
    virtual ~SegVisitor() {}
};
} // namespace Heap

namespace HeapPT {

// SysAllocWrapper: the first member of HeapRoot. Its virtual dispatch table holds
// VisitSegments at slot 14 (byte offset 0x70).
class SysAllocWrapper {
public:
    virtual void slot00() {}
    virtual void slot01() {}
    virtual void slot02() {}
    virtual void slot03() {}
    virtual void slot04() {}
    virtual void slot05() {}
    virtual void slot06() {}
    virtual void slot07() {}
    virtual void slot08() {}
    virtual void slot09() {}
    virtual void slot10() {}
    virtual void slot11() {}
    virtual void slot12() {}
    virtual void slot13() {}
    virtual void VisitSegments(Heap::SegVisitor* visitor, unsigned __int64 a, unsigned __int64 b) const {}
};

class Starter {
public:
    void VisitSegments(Heap::SegVisitor* visitor) const;
};

void Scaleform_HeapPT_Starter_VisitSegments(const Starter* self, Heap::SegVisitor* visitor);

class Bookkeeper {
public:
    void VisitSegments(Heap::SegVisitor* visitor) const;
};

class ScopedLock {
public:
    explicit ScopedLock(void* p) : pLock(p) { EnterCriticalSection(pLock); }
    ~ScopedLock() { LeaveCriticalSection(pLock); }
    void* pLock;
};

class HeapRoot {
public:
    void VisitSegments(Heap::SegVisitor* visitor) const;
private:
    SysAllocWrapper AllocWrapper;                 // +0x000
    char pad0[360 - sizeof(SysAllocWrapper)];
    Starter AllocStarter;                         // +0x168
    char pad1[560 - 360 - sizeof(Starter)];
    Bookkeeper AllocBookkeeper;                   // +0x230
    char pad2[2184 - 560 - sizeof(Bookkeeper)];
    char RootLock[40];                            // +0x888
    char pad3[2240 - 2184 - 40];
};

// src: PC_PDB_2019 0x1422f4650
void HeapRoot::VisitSegments(Heap::SegVisitor* visitor) const
{
    ScopedLock guard(const_cast<char*>(RootLock));
    AllocWrapper.VisitSegments(visitor, 1, 0x81);
    Scaleform_HeapPT_Starter_VisitSegments(&AllocStarter, visitor);
    AllocBookkeeper.VisitSegments(visitor);
}

} // namespace HeapPT
} // namespace Scaleform
}   // namespace ns_Scaleform_HeapPT_HeapRoot_VisitSegments
