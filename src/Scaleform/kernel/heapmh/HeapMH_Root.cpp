// Functions of Scaleform/kernel/heapmh/HeapMH_Root in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <windows.h>
#include <new>
#include <stdint.h>
#include <Windows.h>
#include "shared/CriticalSection.h"
#include "shared/Member8_Object.h"
#include "shared/Pointer.h"

// @f4 0x14211e370  Scaleform/kernel/sf_list.h:133
struct Object
{
    Object* Scaleform_List_Scaleform_HeapMH_PageMH_Scaleform_HeapMH_PageMH_ctor();

    Object* next; // 0x00
    Object* prev; // 0x08
};

// Constructor: an empty circular list (the head points at itself).
Object* Object::Scaleform_List_Scaleform_HeapMH_PageMH_Scaleform_HeapMH_PageMH_ctor()
{
    next = this;
    prev = this;
    return this;
}

// @f4 0x14211e380  Scaleform/kernel/sf_radixtree.h:66
Pointer* Scaleform_RadixTree_ctor_HeapMH(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}

// @f4 0x14211e390  Scaleform/kernel/SF_Atomic.h:1101
void Scaleform_Lock_ctor(void* apThis);

void* Scaleform_LockSafe_ctor(void* apThis)
{
	Scaleform_Lock_ctor(apThis);
	return apThis;
}

// @f4 0x14211e3b0  Scaleform/kernel/heapmh/HeapMH_Root.cpp:71
namespace ns_Scaleform_HeapMH_RootMH_ctor {
class RootMH;
struct ResourceRegistry;

// Slot of the registry's fixed table: back-pointer to the registry and the stored object.
struct RegistrySlot {
    ResourceRegistry* registry;
    void* object;
};

struct ResourceRegistry {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    RootMH* instance;
    void* unk28;
    RegistrySlot slots[128];
};

extern ResourceRegistry Scaleform_HeapMH_GlobalEmptyPageMH;

struct ResourceListNode {
    ResourceListNode* prev;
    ResourceListNode* next;

    void Clear() {
        prev = this;
        next = this;
    }
};

// Lock around a Win32 critical section.
struct LockSafe {
    uint8_t criticalSection[0x28];

    void Scaleform_Lock_ctor(uint32_t spinCount);
};

class RootMH {
public:
    RootMH* Scaleform_HeapMH_RootMH_ctor(void* heap);

    void* heap;
    LockSafe lock;
    ResourceListNode root;
    uint32_t count;
    void* unk48;
};

RootMH* RootMH::Scaleform_HeapMH_RootMH_ctor(void* sysAlloc) {
    heap = sysAlloc;
    lock.Scaleform_Lock_ctor(0);
    root.Clear();
    count = 0;
    unk48 = 0;
    Scaleform_HeapMH_GlobalEmptyPageMH.unk10 = 0;
    Scaleform_HeapMH_GlobalEmptyPageMH.unk18 = 0;
    for (int i = 0; i < 128; ++i) {
        Scaleform_HeapMH_GlobalEmptyPageMH.slots[i].registry = &Scaleform_HeapMH_GlobalEmptyPageMH;
        Scaleform_HeapMH_GlobalEmptyPageMH.slots[i].object = 0;
    }
    Scaleform_HeapMH_GlobalEmptyPageMH.instance = this;
    return this;
}
}   // namespace ns_Scaleform_HeapMH_RootMH_ctor

// @f4 0x14211e430  Scaleform/kernel/heapmh/HeapMH_Root.cpp:86
namespace ns_Scaleform_HeapMH_RootMH_dtor {
struct RootMH;

struct RootMH
{
	char pad00[0x8];
	Member8_Object k8;
};

extern unsigned __int64 Scaleform_HeapMH_GlobalRootMH;
void Scaleform_HeapMH_RootMH_FreeTables();
void Scaleform_Lock_dtor(void*);

void Scaleform_HeapMH_RootMH_dtor(RootMH* apThis)
{
	Scaleform_HeapMH_RootMH_FreeTables();
	Scaleform_HeapMH_GlobalRootMH = 0;
	Scaleform_Lock_dtor(&apThis->k8);
}
}   // namespace ns_Scaleform_HeapMH_RootMH_dtor

// @f4 0x14211e460  Scaleform/kernel/heapmh/HeapMH_Root.cpp:151
namespace ns_Scaleform_HeapMH_RootMH_AllocPage {
// src: PC_PDB_2019 0x14211e460

namespace Scaleform {

class MemoryHeapMH;

namespace HeapMH {

struct PageMH;

typedef struct {
    void* pNext;
    void* pPrev;
    bool IsEmpty() const { return pPrev == this; }
} ListNodeMH;

typedef struct {
    char pad0[0x18];
    void* (*Alloc)(void* self, unsigned __int64 size, unsigned __int64 align);
} SysAllocVtbl;

typedef struct {
    SysAllocVtbl* vtbl;
} SysAllocHolder;

class RootMH {
public:
    void* pSysAlloc;                 // 0x00
    char pad0[0x28];                 // 0x08 .. 0x30
    ListNodeMH FreePages;            // 0x30
    char pad1[0x10];                 // 0x40

    PageMH* AllocPage(MemoryHeapMH* pHead);

private:
    bool allocPagePool();
};

struct PageMH;  // forward tag for the typedef below
typedef struct PageMH {
    void* pNext;                     // 0x00
    void* pPrev;                     // 0x08
    Scaleform::MemoryHeapMH* pHeap;  // 0x10
    unsigned char* Start;            // 0x18
} PageMH;

typedef struct { PageMH* p; } PageRef;

PageMH* RootMH::AllocPage(MemoryHeapMH* heap) {
    if (FreePages.IsEmpty()) {
        if (!allocPagePool())
            return 0;
    }
    PageRef pr = { (PageMH*)FreePages.pPrev };
    SysAllocHolder* sa = (SysAllocHolder*)pSysAlloc;
    void* mem = sa->vtbl->Alloc(sa, 0x1000, 8);
    pr.p->Start = (unsigned char*)mem;
    if (!mem) {
        pr.p->pHeap = 0;
        return 0;
    }
    ((PageMH*)pr.p->pNext)->pPrev = pr.p->pPrev;
    ((PageMH*)pr.p->pPrev)->pNext = pr.p->pNext;
    pr.p->pHeap = heap;
    unsigned __int64 start = (unsigned __int64)pr.p->Start;
    typedef struct { unsigned __int64 pe, us, re; } A3;
    A3 a = { (start + 0xfff) & 0xfffffffffffff000ULL, (start + 0xf) & 0xfffffffffffffff0ULL, (start + 0x1000) & 0xfffffffffffffff0ULL };
    unsigned __int64 pageEnd = a.pe, userStart = a.us, remainder = a.re;

    void* magic1 = 0;
    void* magic2 = 0;
    if (pageEnd - userStart > 0x10)
        magic1 = (void*)(pageEnd - 0x10);
    remainder -= pageEnd;
    unsigned short m = 0x5fc0;
    if (remainder > 0x10)
        magic2 = (void*)pageEnd;
    if (magic1) *(unsigned short*)magic1 = m;
    if (magic2) *(unsigned short*)magic2 = m;
    return pr.p;
}

} // namespace HeapMH
} // namespace Scaleform
}   // namespace ns_Scaleform_HeapMH_RootMH_AllocPage

// @f4 0x14211e560  Scaleform/kernel/heapmh/HeapMH_Root.cpp:263
namespace ns_Scaleform_HeapMH_RootMH_CreateHeap {
namespace Scaleform {

class SysAlloc {
public:
    virtual void Reserved0();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void* Alloc(size_t size, size_t align) throw();
};

class MemoryHeap {
public:
    struct HeapDesc {
        unsigned int Flags;
        unsigned __int64 MinAlign;
        unsigned __int64 Granularity;
        unsigned __int64 Reserve;
        unsigned __int64 Threshold;
        unsigned __int64 Limit;
        unsigned __int64 HeapId;
        unsigned __int64 Arena;
    };
    virtual void Reserved0();
    uint8_t pad8[0x10];
    unsigned __int64 SelfSize;
    int RefCount;
    unsigned __int64 pad28;
    unsigned __int64 pad30;
    HeapDesc Info;
    MemoryHeap* pParent;
    const char* pName;
    uint8_t pad88[0xc0 - 0x88];
    bool UseLocks;
    bool ThreadSafe;
    uint8_t padc2[6];
};

namespace HeapMH {
class AllocEngineMH;
class RootMH;
}

class MemoryHeapMH : public MemoryHeap {
public:
    HeapMH::AllocEngineMH* pEngine;
    uint8_t padd0[8];
private:
    friend class HeapMH::RootMH;
    MemoryHeapMH() throw();
};

namespace HeapMH {

class AllocEngineMH {
public:
    uint8_t body[0x258];
    AllocEngineMH(SysAlloc* sysAlloc, MemoryHeapMH* heap, unsigned __int64 minAlign, unsigned __int64 limit) throw();
};

class RootMH {
public:
    SysAlloc* pSysAlloc;
    MemoryHeapMH* CreateHeap(const char* name, MemoryHeapMH* parent, const MemoryHeap::HeapDesc& desc) throw();
};

// src: PC_PDB_2019 0x14211e560
MemoryHeapMH* RootMH::CreateHeap(const char* name, MemoryHeapMH* parent, const MemoryHeap::HeapDesc& desc) throw()
{
    size_t nameLen = strlen(name);
    size_t size = (sizeof(MemoryHeapMH) + sizeof(AllocEngineMH) + 0x10 + nameLen) & ~(size_t)15;
    void* mem = pSysAlloc->Alloc(size, 8);
    if (!mem)
        return 0;
    MemoryHeapMH* heap = new (mem) MemoryHeapMH();
    AllocEngineMH* engine = new ((char*)mem + 0xd8) AllocEngineMH(pSysAlloc, heap, desc.MinAlign, desc.Limit);
    heap->SelfSize = size;
    heap->pad30 = 0;
    heap->RefCount = 1;
    heap->Info = desc;
    heap->pParent = parent;
    char* nameCopy = (char*)mem + 0x330;
    heap->pName = nameCopy;
    heap->UseLocks = !(desc.Flags & 1);
    heap->ThreadSafe = !((desc.Flags >> 4) & 1);
    heap->pEngine = engine;
    memcpy(nameCopy, name, strlen(name) + 1);
    return heap;
}

}
}
}   // namespace ns_Scaleform_HeapMH_RootMH_CreateHeap

// @f4 0x14211e6c0  Scaleform/kernel/heapmh/HeapMH_Root.cpp:333
namespace ns_Scaleform_HeapMH_RootMH_DestroyHeap {
class MemoryHeapMH;
struct RootMH;
class SysAlloc;

class MemoryHeapMH
{

public:
	virtual void V0(unsigned int);
	char pad08[0x10];
	unsigned __int64 SelfSize;
	char pad20[0xa8];
	unsigned __int64 pEngine;
};

struct RootMH
{
	SysAlloc* p0;
    void DestroyHeap(MemoryHeapMH* apArg1);
};

class SysAlloc
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4(MemoryHeapMH*, unsigned __int64, unsigned int);
};

void Scaleform_HeapMH_AllocEngineMH_FreeAll(unsigned __int64);

void RootMH::DestroyHeap(MemoryHeapMH* heap)
{
	unsigned __int64 u182 = heap->SelfSize;
	Scaleform_HeapMH_AllocEngineMH_FreeAll(heap->pEngine);
	heap->V0(0);
	p0->V4(heap, u182, 8);
}
}   // namespace ns_Scaleform_HeapMH_RootMH_DestroyHeap

// @f4 0x14211e720  Scaleform/kernel/heapmh/HeapMH_Root.cpp:173
namespace ns_Scaleform_HeapMH_RootMH_FreePage {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapMH/HeapMH_Root.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14211e720
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
}
namespace Scaleform {
class Lock
{
    CRITICAL_SECTION cs;
};
class LockSafe
{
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
}
namespace Scaleform {
class SysAllocBase
{
protected:
    virtual ~SysAllocBase() ;
    virtual bool initHeapEngine(const void* heapDesc) ;
    virtual bool shutdownHeapEngine() ;
};
class SysAlloc : public SysAllocBase
{
public:
    virtual void* Alloc(UPInt size, UPInt align) = 0;
    virtual void  Free(void* ptr, UPInt size, UPInt align) = 0;
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
    friend class MemoryHeapMH;
};
}
namespace Scaleform { namespace HeapMH {
struct PageMH : public ListNode<PageMH>
{
    enum
    {
        PageSize    = 4096,
        PageMask    = PageSize-1,
        UnitShift   = 4,
        UnitSize    = 1 << UnitShift,
        UnitMask    = UnitSize - 1,
        BitSetBytes = PageSize/UnitSize/4,
        MaxBytes    = 512
    };
    MemoryHeapMH   *pHeap;
    UByte*         Start;
};
struct DebugDataMH;
struct MagicHeader
{
    UInt16 Magic;
    UInt16 UseCount;
    UInt32 Index;
    DebugDataMH* DebugHeader;
};
struct MagicHeadersInfo
{
    MagicHeader* Header1;
    MagicHeader* Header2;
    UInt32*      BitSet;
    UByte*       AlignedStart;
    UByte*       AlignedEnd;
    UByte*       Bound;
    PageMH*      Page;
};
class RootMH
{
public:
    void    FreePage(PageMH* page);
private:
    static void clearMagic(UByte* pageStart);
    SysAlloc*          pSysAlloc;
    mutable LockSafe   RootLock;
    List<PageMH>       FreePages;
};
}}
namespace Scaleform { namespace HeapMH {
void GetMagicHeaders(UPInt pageStart, MagicHeadersInfo* headers)
{
    headers->Header1 = 0;
    headers->Header2 = 0;
    UPInt start = (pageStart + PageMH::UnitMask) & ~UPInt(PageMH::UnitMask);
    UPInt end   = (pageStart + PageMH::PageSize) & ~UPInt(PageMH::UnitMask);
    UPInt bound = (pageStart + PageMH::PageMask) & ~UPInt(PageMH::PageMask);
    if (bound-start > PageMH::UnitSize)
    {
        headers->Header1 = (MagicHeader*)(bound - sizeof(MagicHeader));
    }
    if (end-bound > PageMH::UnitSize)
    {
        headers->Header2 = (MagicHeader*)bound;
    }
    headers->BitSet = (UInt32*)((bound-start > end-bound)?
                                (bound - sizeof(MagicHeader) - PageMH::BitSetBytes):
                                (bound + sizeof(MagicHeader)));
    headers->AlignedStart = (UByte*)start;
    headers->AlignedEnd   = (UByte*)end;
    headers->Bound = (UByte*)bound;
    headers->Page  = 0;
}
void RootMH::FreePage(PageMH* page)
{
    clearMagic(page->Start);
    UByte* p = page->Start;
    page->Start = 0;
    page->pHeap = 0;
    pSysAlloc->Free(p, PageMH::PageSize, sizeof(void*));
    FreePages.PushBack(page);
}
void RootMH::clearMagic(UByte* pageStart)
{
    MagicHeadersInfo headers;
    GetMagicHeaders(UPInt(pageStart), &headers);
    if (headers.Header1)
    {
        headers.Header1->Magic = 0;
        headers.Header1->UseCount = 0;
        headers.Header1->Index = 0;
        headers.Header1->DebugHeader = 0;
    }
    if (headers.Header2)
    {
        headers.Header2->Magic = 0;
        headers.Header2->UseCount = 0;
        headers.Header2->Index = 0;
        headers.Header2->DebugHeader = 0;
    }
}
}}
}   // namespace ns_Scaleform_HeapMH_RootMH_FreePage

// @f4 0x14211e7e0  Scaleform/kernel/heapmh/HeapMH_Root.cpp:93
namespace ns_Scaleform_HeapMH_RootMH_FreeTables {
extern "C" void* Scaleform_HeapMH_GlobalEmptyPageMH;
extern "C" void* Scaleform_HeapMH_GlobalPageTableMH_Entries_0_SizeMask;

struct RootMH {
    void* pSysAlloc;
};

extern "C" void Scaleform_HeapMH_RootMH_FreeTables(RootMH* self)
{
    void** rbx = &Scaleform_HeapMH_GlobalPageTableMH_Entries_0_SizeMask;
    uint64_t edi = 0x80;
    void* rbp = &Scaleform_HeapMH_GlobalEmptyPageMH;
    uint64_t r14 = 0;
    do {
        void* rdx = rbx[-1];
        if (rdx != rbp) {
            void* rcx = self->pSysAlloc;
            uint64_t r8 = reinterpret_cast<uint64_t>(rbx[0]);
            void** rax = *static_cast<void***>(rcx);
            r8 = (r8 + 1) << 5;
            typedef void (*Fn)(void*, void*, uint64_t, uint32_t);
            reinterpret_cast<Fn>(rax[4])(rcx, rdx, r8, 8);
        }
        rbx[-1] = rbp;
        rbx[0] = reinterpret_cast<void*>(r14);
        rbx += 2;
        --edi;
    } while (edi != 0);
}
}   // namespace ns_Scaleform_HeapMH_RootMH_FreeTables

// @f4 0x14211e890  Scaleform/kernel/heapmh/HeapMH_Root.cpp:35
// The regions of a page-sized block.
struct PageLayout {
    uint64_t headGuard;
    uint64_t tailGuard;
    uint64_t header;
    uint64_t start;
    uint64_t end;
    uint64_t page;
    uint64_t unused;
};

// Splits the 4 KB region at base into an aligned page with head/tail guards and a header placement.
void Scaleform_HeapMH_GetMagicHeaders(uint64_t base, PageLayout* layout) {
    uint64_t page = (base + 0xfff) & ~static_cast<uint64_t>(0xfff);
    uint64_t start = (base + 0xf) & ~static_cast<uint64_t>(0xf);
    uint64_t end = (base + 0x1000) & ~static_cast<uint64_t>(0xf);
    layout->headGuard = 0;
    layout->tailGuard = 0;
    uint64_t head = page - start;
    if (head > 0x10) {
        layout->headGuard = page - 0x10;
    }
    uint64_t tail = end - page;
    if (tail > 0x10) {
        layout->tailGuard = page;
    }
    layout->header = head > tail ? page - 0x50 : page + 0x10;
    layout->start = start;
    layout->end = end;
    layout->page = page;
    layout->unused = 0;
}

// @f4 0x14211e910  Scaleform/kernel/heapmh/HeapMH_Root.cpp:184
namespace ns_Scaleform_HeapMH_RootMH_GetPageIndex {
// A 32-byte allocation unit of a block pool.
struct PageMH
{
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
};

// One pool of blocks: the first block and the largest valid block index.
struct BlockPool
{
    const PageMH* blocks;  // 00
    uint64_t indexMask;       // 08
};

extern BlockPool Scaleform_HeapMH_GlobalPageTableMH[];

struct RootMH
{
    uint64_t unk00;          // 00
    CriticalSection lock;    // 08
    uint64_t unk30;          // 30
    uint64_t unk38;          // 38
    uint32_t poolCount;      // 40

    uint32_t Scaleform_HeapMH_RootMH_GetPageIndex(const PageMH* block) const;
};

// Builds a block handle (block index above bit 7, pool index in the low seven
// bits) for a block address, or returns 0xFFFFFFFF when no pool holds it.
uint32_t RootMH::Scaleform_HeapMH_RootMH_GetPageIndex(const PageMH* page) const
{
    for (uint32_t pool = 0; pool < poolCount; ++pool) {
        const BlockPool& entry = Scaleform_HeapMH_GlobalPageTableMH[pool];
        uint64_t index = static_cast<uint64_t>(page - entry.blocks);
        if (index <= entry.indexMask)
            return static_cast<uint32_t>((index << 7) | pool);
    }
    return 0xFFFFFFFF;
}
}   // namespace ns_Scaleform_HeapMH_RootMH_GetPageIndex

// @f4 0x14211e960  Scaleform/kernel/sf_list.h:151
// Self-linked entry: the link at offset 8 points back at the entry itself.
struct SelfLinkedEntry {
    void* unk00;
    SelfLinkedEntry* unk08;
};

bool Scaleform_List_Scaleform_HeapMH_PageMH_Scaleform_HeapMH_PageMH_IsEmpty(SelfLinkedEntry* entry) {
    return entry->unk08 == entry;
}

// @f4 0x14211e970  Scaleform/kernel/heapmh/HeapMH_AllocEngine.h:43
// Always true (a trivial override).
bool Scaleform_HeapMH_AllocEngineMH_IsValid()
{
    return true;
}

// @f4 0x14211e980  Scaleform/kernel/sf_list.h:170
namespace ns_Scaleform_List_Scaleform_HeapMH_PageMH_Scaleform_HeapMH_PageMH_PushBack {
struct ListNode {
    ListNode* next;
    ListNode* prev;
};

void Scaleform_List_Scaleform_HeapMH_PageMH_Scaleform_HeapMH_PageMH_PushBack(ListNode* node, ListNode* p)
{
    ListNode* next = node->next;

    p->prev = node;
    p->next = next;

    next = node->next;
    next->prev = p;
    node->next = p;
}
}   // namespace ns_Scaleform_List_Scaleform_HeapMH_PageMH_Scaleform_HeapMH_PageMH_PushBack

// @f4 0x14211e9a0  Scaleform/kernel/sf_list.h:178
void Scaleform_List_Scaleform_HeapMH_PageMH_Scaleform_HeapMH_PageMH_Remove(uint64_t p)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(p);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(p + 0x8);
    *reinterpret_cast<uint64_t*>(value1 + 0x8) = value2;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(p + 0x8);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(p);
    *reinterpret_cast<uint64_t*>(value4) = value5;
}

// @f4 0x14211e9c0  Scaleform/kernel/heapmh/HeapMH_Root.cpp:230
namespace ns_Scaleform_HeapMH_RootMH_ResolveAddress {
namespace Scaleform {
namespace HeapMH {

struct PageMH {
    struct ListNode {
        void* pNext;
        void* pPrev;
    } link;
    void* pHeap;          // src: PDB 1.10.155
    unsigned char* Start; // src: PDB 1.10.155
};

struct PageTableEntryMH {
    PageMH* FirstPage;         // src: PDB 1.10.155
    unsigned __int64 SizeMask; // src: PDB 1.10.155
};

} // namespace HeapMH
} // namespace Scaleform

extern "C" Scaleform::HeapMH::PageTableEntryMH Scaleform_HeapMH_GlobalPageTableMH[128];

namespace Scaleform {
namespace HeapMH {

inline PageMH* PageForMagic(unsigned int raw) {
    const PageTableEntryMH& entry = Scaleform_HeapMH_GlobalPageTableMH[raw & 0x7f];
    return &entry.FirstPage[((unsigned __int64)raw >> 7) & entry.SizeMask];
}

struct RootMH {
    PageMH* ResolveAddress(unsigned __int64 addr) const; // src: PC_PDB_2019 0x14211e9c0
};

PageMH* RootMH::ResolveAddress(unsigned __int64 addr) const {
    const unsigned __int64 pageBase = addr & 0xFFFFFFFFFFFFF000ull;

    if (*(const unsigned short*)pageBase == 0x5fc0) {
        PageMH* page = PageForMagic(*(const unsigned int*)(pageBase + 4));
        if (addr - (unsigned __int64)page->Start < 0x1000)
            return page;
    }

    if (*(const unsigned short*)(pageBase + 0xff0) == 0x5fc0) {
        PageMH* page = PageForMagic(*(const unsigned int*)(pageBase + 0xff4));
        if (addr - (unsigned __int64)page->Start < 0x1000)
            return page;
    }
    return nullptr;
}

} // namespace HeapMH
} // namespace Scaleform
}   // namespace ns_Scaleform_HeapMH_RootMH_ResolveAddress

// @f4 0x14211ea50  Scaleform/kernel/heapmh/HeapMH_Root.cpp:122
namespace ns_Scaleform_HeapMH_RootMH_allocPagePool {
// Link of an intrusive doubly linked list.
struct ListLink
{
    ListLink* next;
    ListLink* prev;
};

// A pooled node: its free-list link and two payload pointers.
struct PoolNode
{
    ListLink link;
    void* payload10;
    void* payload18;
};

// A block of nodes handed out by the allocator.
struct NodeBlock
{
    PoolNode* nodes;
    int64_t lastIndex;
};

extern NodeBlock Scaleform_HeapMH_GlobalPageTableMH[];

class SysAlloc
{
public:
    virtual void Slot00();
    virtual void initHeapEngine();
    virtual void shutdownHeapEngine();
    virtual void* Allocate(size_t size, size_t alignment);  // slot 3
};

// Pool that grows by blocks of 128 << (block / 16) nodes.
struct RootMH
{
    SysAlloc* allocator;
    uint8_t pad08[0x28];
    ListLink freeList;    // 0x30
    uint32_t blockCount;  // 0x40

    bool Scaleform_HeapMH_RootMH_allocPagePool();
};

// Stops the program by writing through a null object.
inline void ForceCrash()
{
    *reinterpret_cast<int*>(4) = 0;
}

// Allocates the next block and threads all of its nodes onto the free list.
bool RootMH::Scaleform_HeapMH_RootMH_allocPagePool()
{
    if (blockCount >= 128)
    {
        ForceCrash();
        return false;
    }
    size_t count = 128 << (blockCount >> 4);
    PoolNode* nodes = static_cast<PoolNode*>(allocator->Allocate(count * sizeof(PoolNode), 8));
    if (!nodes)
        return false;
    Scaleform_HeapMH_GlobalPageTableMH[blockCount].nodes = nodes;
    Scaleform_HeapMH_GlobalPageTableMH[blockCount].lastIndex = count - 1;
    for (size_t i = 0; i < count; ++i)
    {
        PoolNode* node = &nodes[i];
        node->payload10 = 0;
        node->payload18 = 0;
        node->link.next = freeList.next;
        node->link.prev = &freeList;
        freeList.next->prev = &node->link;
        freeList.next = &node->link;
    }
    ++blockCount;
    return true;
}
}   // namespace ns_Scaleform_HeapMH_RootMH_allocPagePool
