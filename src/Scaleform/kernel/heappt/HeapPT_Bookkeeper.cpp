// Functions of Scaleform/kernel/heappt/HeapPT_Bookkeeper in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>

// @f4 0x14241e5d0  Scaleform/kernel/heappt/HeapPT_Bookkeeper.cpp:94
namespace ns_Scaleform_HeapPT_Bookkeeper_Alloc {
namespace Scaleform {
namespace Heap {

struct HeapSegment {
    HeapSegment* pPrev;
    HeapSegment* pNext;
    uint64_t SelfSize;
    uint32_t SegType;
    uint32_t Alignment;
    uint64_t UseCount;
    void* pHeap;
    uint64_t DataSize;
    unsigned char* pData;
};

}  // namespace Heap

namespace HeapPT {

using Scaleform::Heap::HeapSegment;

struct AllocBitSet1 {
    uint64_t MinAlignShift;
    uint64_t MinAlignMask;

    uint64_t GetBitSetWords(uint64_t dataSize) const
    {
        uint64_t blocks = (dataSize + MinAlignMask) >> MinAlignShift;
        return (blocks + 31) >> 5;
    }
    uint64_t GetBitSetBytes(uint64_t dataSize) const
    {
        return GetBitSetWords(dataSize) * sizeof(uint32_t);
    }
    uint64_t AlignSize(uint64_t size) const
    {
        return (size + MinAlignMask) & ~MinAlignMask;
    }
    void* Alloc(uint64_t size, HeapSegment** allocSeg);
};

class Bookkeeper {
public:
    void* pSysAlloc;
    uint64_t Granularity;
    unsigned char SegmentList[0x10];
    AllocBitSet1 Allocator;
    unsigned char reserved[0x620];
    uint64_t Footprint;

    void* Alloc(uint64_t size);

private:
    __forceinline uint64_t getHeaderSize(uint64_t dataSize) const;
    HeapSegment* allocSegment(uint64_t size);
};

uint64_t Bookkeeper::getHeaderSize(uint64_t dataSize) const
{
    uint64_t n = (dataSize + Granularity - 1) / Granularity * Granularity;
    while (n < ((Allocator.GetBitSetBytes(n) + sizeof(HeapSegment) + 31) & ~uint64_t(31)) + dataSize)
        n += Granularity;
    return n;
}

void* Bookkeeper::Alloc(uint64_t size)
{
    uint64_t t = Allocator.AlignSize(size < 32 ? 32 : size);

    HeapSegment* seg;
    void* ptr = Allocator.Alloc(t, &seg);
    if (ptr)
    {
        ++seg->UseCount;
        return ptr;
    }
    {
        uint64_t n = getHeaderSize(t);
        seg = allocSegment(n);
        if (!seg)
            return nullptr;

        HeapSegment* allocSeg;
        ptr = Allocator.Alloc(t, &allocSeg);
    }
    ++seg->UseCount;
    return ptr;
}

}  // namespace HeapPT
}  // namespace Scaleform
}   // namespace ns_Scaleform_HeapPT_Bookkeeper_Alloc

// @f4 0x14241e6e0  Scaleform/kernel/heappt/HeapPT_Bookkeeper.cpp:133
namespace ns_Scaleform_HeapPT_Bookkeeper_Free {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapPT/HeapPT_Bookkeeper.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14241e6e0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef unsigned long       UInt32;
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
namespace Heap {
typedef UInt32 UPIntHalf;
struct HeapSegment : ListNode<HeapSegment>
{
    UPInt           SelfSize;
    UPIntHalf       SegType;
    UPInt           UseCount;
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
    inline HeapSegment*  GetSegmentSafe(UPInt address) const
    {
        UPInt i5 = address >> Heap_Lv5_PageShift;
        UPInt i4 = (address & ((UPInt(1) << Heap_Lv5_PageShift) - 1)) >> Heap_Lv4_PageShift;
        UPInt i3 = (address & ((UPInt(1) << Heap_Lv4_PageShift) - 1)) >> Heap_Lv3_PageShift;
        UPInt i2 = (address & ((UPInt(1) << Heap_Lv3_PageShift) - 1)) >> Heap_Lv2_PageShift;
        UPInt i1 = (address & ((UPInt(1) << Heap_Lv2_PageShift) - 1)) >> Heap_Lv1_PageShift;
        const HeapHeaderRoot* table5 = RootTable + i5;
        if (table5)
        {
            const HeapHeader4* table4 = table5->GetTable(i4);
            if (table4)
            {
                const HeapHeader3* table3 = table4->GetTable(i3);
                if (table3)
                {
                    const HeapHeader2* table2 = table3->GetTable(i2);
                    if (table2)
                    {
                        const HeapHeader1* table1 = table2->GetTable(i1);
                        if (table1)
                        {
                            return table1->pSegment;
                        }
                    }
                }
            }
        }
        return 0;
    }
private:
    Starter*   pStarter;
    HeapHeaderRoot RootTable[Heap_Root_TableSize];
};
extern PageTable* Scaleform_HeapPT_GlobalPageTable;
}}
namespace Scaleform { namespace HeapPT {
class AllocBitSet1
{
public:
    UPInt AlignSize(UPInt size) const
    {
        return (size + MinAlignMask) & ~MinAlignMask;
    }
    void  Free(HeapSegment* seg, void* ptr, UPInt size);
private:
    UPInt   MinAlignShift;
    UPInt   MinAlignMask;
};
}}
namespace Scaleform { namespace HeapPT {
class Bookkeeper
{
public:
    typedef List<HeapSegment> SegmentListType;
    void   Free(void* ptr, UPInt size);
private:
    void            freeSegment(HeapSegment* seg);
    SysAllocPaged*      pSysAlloc;
    UPInt               Granularity;
    SegmentListType     SegmentList;
    AllocBitSet1        Allocator;
};
}}
namespace Scaleform { namespace HeapPT {
void Bookkeeper::Free(void* ptr, UPInt size)
{
    HeapSegment* seg = Scaleform_HeapPT_GlobalPageTable->GetSegmentSafe(UPInt(ptr));
    size = Allocator.AlignSize((size < Heap_MinSize) ? Heap_MinSize : size);
    Allocator.Free(seg, ptr, size);
    if (--seg->UseCount == 0)
    {
        freeSegment(seg);
    }
}
}}
}   // namespace ns_Scaleform_HeapPT_Bookkeeper_Free

// @f4 0x14241e870  Scaleform/kernel/heappt/HeapPT_Bookkeeper.cpp:149
namespace ns_Scaleform_HeapPT_Bookkeeper_VisitMem {
// Walks the entries of a circular list and hands each one to a visitor, then hands over the
// trailing block, depending on the flag bits.

struct Link {
    uint64_t unk00;
    Link* next;       // +0x08
};

struct ListNode {
    Link link;
    uint8_t unk10[0x20];
    void* first;      // +0x30
    void* second;     // +0x38
};

class MemVisitor {
public:
    virtual void V00();
    virtual void VisitNode(ListNode* node, void* first, void* second, int kind);  // +0x08
};

struct FreeBin {
    uint8_t unk[0x20];
};

void Scaleform_HeapPT_FreeBin_VisitMem(FreeBin* block, MemVisitor* visitor, void* arg, int kind);

struct Collection {
    uint8_t unk00[0x10];
    Link sentinel;       // +0x10
    void* extra;         // +0x20
    uint8_t unk28[8];
    FreeBin block;         // +0x30
    void Accept(MemVisitor* visitor, uint32_t flags);
};

void Collection::Accept(MemVisitor* visitor, uint32_t flags)
{
    if (flags & 4) {
        ListNode* it = (ListNode*)sentinel.next;
        ListNode* end = (ListNode*)&sentinel;
        while (it != end) {
            visitor->VisitNode(it, it->second, it->first, 4);
            it = (ListNode*)it->link.next;
        }
        if (flags & 8)
            Scaleform_HeapPT_FreeBin_VisitMem(&block, visitor, extra, 5);
    }
}
}   // namespace ns_Scaleform_HeapPT_Bookkeeper_VisitMem

// @f4 0x14241e910  Scaleform/kernel/heappt/HeapPT_Bookkeeper.cpp:168
typedef void (*Callback5V)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
extern void Scaleform_HeapPT_FreeBin_VisitUnused(uint64_t, uint64_t, uint64_t, uint64_t);

void Scaleform_HeapPT_Bookkeeper_VisitSegments(int64_t self,int64_t *visitor)
{
  int64_t value1;

  for (value1 = *(int64_t *)(self + 0x18); value1 != self + 0x10;
      value1 = *(int64_t *)(value1 + 8)) {
    ((Callback5V)(*(uint64_t *)(*visitor + 8)))((uint64_t)(visitor), (uint64_t)(3), (uint64_t)(0), (uint64_t)(value1), (uint64_t)(*(uint64_t *)(value1 + 0x10)));
  }
  Scaleform_HeapPT_FreeBin_VisitUnused((uint64_t)(self + 0x30), (uint64_t)(visitor), (uint64_t)(*(uint64_t *)(self + 0x20)), (uint64_t)(0x83));
  return;
}

// @f4 0x14241e9a0  Scaleform/kernel/heappt/HeapPT_Bookkeeper.cpp:50
namespace ns_Scaleform_HeapPT_Bookkeeper_allocSegment {
namespace Scaleform {
namespace Heap {
struct HeapSegment {
    struct {
        void* value;
        void assign(void* p) { value = p; }
    } pPrev;
    HeapSegment* pNext;
    unsigned __int64 SelfSize;
    unsigned long SegType;
    unsigned long Alignment;
    unsigned __int64 UseCount;
    void* pHeap;
    unsigned __int64 DataSize;
    unsigned char* pData;
};
}
namespace HeapPT {
typedef struct {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual Heap::HeapSegment* Alloc(unsigned __int64, unsigned int);
    virtual void Free(Heap::HeapSegment*, unsigned __int64, unsigned int);
} SysAllocPaged;
typedef struct {
    bool MapRange(void*, unsigned __int64);
    void SetSegmentInRange(unsigned __int64, unsigned __int64, Heap::HeapSegment*);
} PageTable;
typedef struct {
    unsigned __int64 shift;
    unsigned __int64 base;
    void InitSegment(Heap::HeapSegment*);
} AllocBitSet1;
typedef struct {
    Heap::HeapSegment* pNext;
    Heap::HeapSegment* pPrev;
} SegmentList;
typedef struct {
    SysAllocPaged* pSysAlloc;
    unsigned __int64 Granularity;
    SegmentList SegmentListHead;
    AllocBitSet1 Allocator;
    char padAfterAllocator[0x620];
    unsigned __int64 Footprint;
private:
    Heap::HeapSegment* allocSegment(unsigned __int64 dataSize);
} Bookkeeper;
}
}

extern "C" Scaleform::HeapPT::PageTable* Scaleform_HeapPT_GlobalPageTable;

// src: PC_PDB_2019 0x14241e9a0
Scaleform::Heap::HeapSegment* Scaleform::HeapPT::Bookkeeper::allocSegment(unsigned __int64 dataSize)
{
    Scaleform::Heap::HeapSegment* segment = pSysAlloc->Alloc(dataSize, 0x1000);
    if (!segment)
        return 0;

    segment->SelfSize = dataSize;
    segment->SegType = 8;
    segment->Alignment = 0xc;
    segment->UseCount = 0;
    segment->pHeap = 0;
    segment->DataSize = 0;
    segment->pData = 0;

    bool mapped = Scaleform_HeapPT_GlobalPageTable->MapRange(segment, dataSize);
    if (!mapped) {
        pSysAlloc->Free(segment, dataSize, 0x1000);
        return 0;
    }

    Scaleform_HeapPT_GlobalPageTable->SetSegmentInRange((unsigned __int64)segment, dataSize, segment);
    SegmentList* list = &SegmentListHead;
    unsigned __int64 tableShift = Allocator.shift;
    unsigned __int64 tableBase = Allocator.base;
    unsigned __int64 tableSize = (tableBase + dataSize) >> tableShift;
    tableSize = (tableSize + 0x1f) >> 5;
    tableSize = (tableSize * 4 + 0x5f) & ~0x1full;
    segment->DataSize = dataSize - tableSize;
    segment->pData = (unsigned char*)((char*)segment + tableSize);

    segment->pNext = list->pPrev;
    segment->pPrev.assign(list);
    list->pPrev->pPrev.value = segment;
    list->pPrev = segment;
    Allocator.InitSegment(segment);
    Footprint += segment->SelfSize;
    return segment;
}
}   // namespace ns_Scaleform_HeapPT_Bookkeeper_allocSegment

// @f4 0x14241eab0  Scaleform/kernel/heappt/HeapPT_Bookkeeper.cpp:83
namespace ns_Scaleform_HeapPT_Bookkeeper_freeSegment {
uint64_t Scaleform_HeapPT_AllocBitSet1_ReleaseSegment(uint64_t);
uint64_t Scaleform_HeapPT_PageTable_UnmapRange(uint64_t, uint64_t, uint64_t);
class SysAllocPaged {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Free(uint64_t, uint64_t, uint32_t) = 0;
};

extern uint64_t Scaleform_HeapPT_GlobalPageTable;

uint64_t Scaleform_HeapPT_Bookkeeper_freeSegment(uint64_t self, uint64_t seg)
{
    Scaleform_HeapPT_AllocBitSet1_ReleaseSegment((self + 0x20));
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(seg);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(seg + 0x8);
    *reinterpret_cast<uint64_t*>(value2 + 0x8) = value3;
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(seg + 0x8);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(seg);
    *reinterpret_cast<uint64_t*>(value5) = value6;
    const uint64_t value8 = *reinterpret_cast<const uint64_t*>(seg + 0x10);
    const uint64_t value9 = Scaleform_HeapPT_GlobalPageTable;
    Scaleform_HeapPT_PageTable_UnmapRange(value9, seg, value8);
    const uint64_t value11 = *reinterpret_cast<const uint64_t*>(seg + 0x10);
    const uint64_t value12 = *reinterpret_cast<const uint64_t*>(self);
    *reinterpret_cast<uint64_t*>(self + 0x650) = (*reinterpret_cast<const uint64_t*>(self + 0x650) - value11);
    const uint64_t value15 = *reinterpret_cast<const uint64_t*>(seg + 0x10);
    return reinterpret_cast<SysAllocPaged*>(value12)->Free(seg, value15, 0x1000);
}
}   // namespace ns_Scaleform_HeapPT_Bookkeeper_freeSegment
