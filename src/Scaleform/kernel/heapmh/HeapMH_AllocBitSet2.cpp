// Functions of Scaleform/kernel/heapmh/HeapMH_AllocBitSet2 in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1422f03a0  Scaleform/kernel/heapmh/HeapMH_AllocBitSet2.cpp:28
void Scaleform_HeapMH_ListBinMH_ctor(void*);

void* Scaleform_HeapMH_AllocBitSet2MH_ctor(void* apArg1)
{
    Scaleform_HeapMH_ListBinMH_ctor(apArg1);
    return apArg1;
}

// @f4 0x1422f03c0  Scaleform/kernel/heapmh/HeapMH_AllocBitSet2.cpp:207
namespace ns_Scaleform_HeapMH_AllocBitSet2MH_Alloc {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapMH/HeapMH_AllocBitSet2.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1422f03c0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned long       UInt32;
}
namespace Scaleform {
template<class T, class Accessor> class RadixTree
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
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
    friend class MemoryHeapMH;
};
}
namespace Scaleform {
namespace HeapMH
{
    struct NodeMH;
}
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
struct MagicHeader
{
};
struct TreeNodeAccessor
{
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
void GetMagicHeaders(UPInt pageStart, MagicHeadersInfo* headers);
class RootMH
{
public:
    PageMH* ResolveAddress(UPInt addr) const;
};
extern RootMH*      Scaleform_HeapMH_GlobalRootMH;
}}
namespace Scaleform { namespace Heap {
class BitSet2
{
public:
    inline static void ClearValue(UInt32* buf, UPInt idx)
    {
        buf[idx >> 4] &= ~(UInt32(3) << (2*idx & 30));
    }
    inline static void MarkFree(UInt32* buf, UPInt start, UPInt num)
    {
        ClearValue(buf, start);
        ClearValue(buf, start+num-1);
    }
    static void MarkBusy(UInt32* buf, UPInt start, UPInt num);
};
}}
namespace Scaleform { namespace HeapMH {
struct BinNodeMH
{
    enum { MinBlocks = 2 };
    UPInt   Prev;
    UPInt   Next;
    PageMH* Page;
    UPInt GetBlocks() const
    {
        return (Prev & 0xF) | ((Next & 0xF) << 4);
    }
    UPInt GetBytes() const
    {
        return GetBlocks() << PageMH::UnitShift;
    }
    PageMH* GetPage()
    {
        return (GetBlocks() > MinBlocks) ? Page : 0;
    }
    static BinNodeMH* MakeNode(UByte* start, UPInt bytes, PageMH* page);
};
struct ListBinMH
{
    void        Push(UByte* node);
    BinNodeMH*  PullBest(UPInt blocks, UPInt alignMask);
    static UByte* GetAlignedPtr(UByte* start, UPInt alignMask);
};
}}
namespace Scaleform { namespace HeapMH {
class AllocBitSet2MH
{
public:
    void* Alloc(UPInt size, UPInt alignSize, MagicHeadersInfo* headers);
private:
    ListBinMH Bin;
};
}}
namespace Scaleform { namespace HeapMH {
using namespace Heap;
void* AllocBitSet2MH::Alloc(UPInt bytes, UPInt alignSize,
                            MagicHeadersInfo* headers)
{
    UPInt      blocks    = bytes >> PageMH::UnitShift;
    UPInt      alignMask = alignSize-1;
    BinNodeMH* node      = Bin.PullBest(blocks, alignMask);
    UByte*     best      = 0;
    if (node)
    {
        PageMH* page = node->GetPage();
        if (page == 0)
            page = Scaleform_HeapMH_GlobalRootMH->ResolveAddress(UPInt(node));
        best = (UByte*)node;
        UByte* aligned = ListBinMH::GetAlignedPtr(best, alignMask);
        GetMagicHeaders(UPInt(page->Start), headers);
        headers->Page = page;
        UPInt headBytes = aligned - best;
        UPInt tailBytes = (best + node->GetBytes()) - (aligned + bytes);
        if (headBytes)
        {
            BinNodeMH::MakeNode(best, headBytes, page);
            Bin.Push(best);
            BitSet2::MarkFree(headers->BitSet,
                             (best - headers->AlignedStart) >> PageMH::UnitShift,
                              headBytes >> PageMH::UnitShift);
        }
        if (tailBytes)
        {
            BinNodeMH::MakeNode(aligned + bytes, tailBytes, page);
            Bin.Push(aligned + bytes);
            BitSet2::MarkFree(headers->BitSet,
                             (aligned + bytes - headers->AlignedStart) >> PageMH::UnitShift,
                              tailBytes >> PageMH::UnitShift);
        }
        BitSet2::MarkBusy(headers->BitSet,
                         (aligned - headers->AlignedStart) >> PageMH::UnitShift,
                          bytes >> PageMH::UnitShift);
        return aligned;
    }
    return 0;
}
}}
}   // namespace ns_Scaleform_HeapMH_AllocBitSet2MH_Alloc

// @f4 0x1422f05c0  Scaleform/kernel/heapmh/HeapMH_AllocBitSet2.cpp:122
namespace ns_Scaleform_HeapMH_AllocBitSet2MH_Alloc_2 {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapMH/HeapMH_AllocBitSet2.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1422f05c0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned long       UInt32;
}
namespace Scaleform {
template<class T, class Accessor> class RadixTree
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
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
    friend class MemoryHeapMH;
};
}
namespace Scaleform {
namespace HeapMH
{
    struct NodeMH;
}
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
struct MagicHeader
{
};
struct TreeNodeAccessor
{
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
void GetMagicHeaders(UPInt pageStart, MagicHeadersInfo* headers);
class RootMH
{
public:
    PageMH* ResolveAddress(UPInt addr) const;
};
extern RootMH*      Scaleform_HeapMH_GlobalRootMH;
}}
namespace Scaleform { namespace Heap {
class BitSet2
{
public:
    inline static void ClearValue(UInt32* buf, UPInt idx)
    {
        buf[idx >> 4] &= ~(UInt32(3) << (2*idx & 30));
    }
    inline static void MarkFree(UInt32* buf, UPInt start, UPInt num)
    {
        ClearValue(buf, start);
        ClearValue(buf, start+num-1);
    }
    static void MarkBusy(UInt32* buf, UPInt start, UPInt num);
};
}}
namespace Scaleform { namespace HeapMH {
struct BinNodeMH
{
    enum { MinBlocks = 2 };
    UPInt   Prev;
    UPInt   Next;
    PageMH* Page;
    UPInt GetBlocks() const
    {
        return (Prev & 0xF) | ((Next & 0xF) << 4);
    }
    UPInt GetBytes() const
    {
        return GetBlocks() << PageMH::UnitShift;
    }
    PageMH* GetPage()
    {
        return (GetBlocks() > MinBlocks) ? Page : 0;
    }
    static BinNodeMH* MakeNode(UByte* start, UPInt bytes, PageMH* page);
};
struct ListBinMH
{
    void        Push(UByte* node);
    BinNodeMH*  PullBest(UPInt blocks);
};
}}
namespace Scaleform { namespace HeapMH {
class AllocBitSet2MH
{
public:
    void* Alloc(UPInt size, MagicHeadersInfo* headers);
private:
    ListBinMH Bin;
};
}}
namespace Scaleform { namespace HeapMH {
using namespace Heap;
void* AllocBitSet2MH::Alloc(UPInt bytes, MagicHeadersInfo* headers)
{
    UPInt      blocks = bytes >> PageMH::UnitShift;
    BinNodeMH* node   = Bin.PullBest(blocks);
    UByte*     best   = 0;
    if (node)
    {
        PageMH* page = node->GetPage();
        if (page == 0)
            page = Scaleform_HeapMH_GlobalRootMH->ResolveAddress(UPInt(node));
        best = (UByte*)node;
        GetMagicHeaders(UPInt(page->Start), headers);
        headers->Page = page;
        UPInt tailBytes = node->GetBytes() - bytes;
        if (tailBytes)
        {
            BinNodeMH::MakeNode(best + bytes, tailBytes, page);
            Bin.Push(best + bytes);
            BitSet2::MarkFree(headers->BitSet,
                             (best + bytes - headers->AlignedStart) >> PageMH::UnitShift,
                              tailBytes >> PageMH::UnitShift);
        }
        BitSet2::MarkBusy(headers->BitSet,
                         (best - headers->AlignedStart) >> PageMH::UnitShift,
                          bytes >> PageMH::UnitShift);
    }
    return best;
}
}}
}   // namespace ns_Scaleform_HeapMH_AllocBitSet2MH_Alloc_2

// @f4 0x1422f0740  Scaleform/kernel/heapmh/HeapMH_AllocBitSet2.cpp:164
namespace ns_Scaleform_HeapMH_AllocBitSet2MH_Free {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapMH/HeapMH_AllocBitSet2.cpp, AllocBitSet2MH::Free (SF_64BIT_POINTERS)
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_HeapBitSet2.h (BitSet2), HeapMH_FreeBin.h (BinNodeMH)
// src: PC_PDB_2019 0x1422f0740

typedef unsigned __int64 UPInt;
typedef unsigned char    UByte;
typedef unsigned long    UInt32;

namespace Scaleform {

namespace Heap {

class BitSet2
{
public:
    static UPInt GetBlockSize(const UInt32* buf, UPInt idx);

    inline static unsigned GetValue(const UInt32* buf, UPInt idx)
    {
        return (buf[idx >> 4] >> (2*idx & 30)) & 3;
    }

    inline static void ClearValue(UInt32* buf, UPInt idx)
    {
        buf[idx >> 4] &= ~(UInt32(3) << (2*idx & 30));
    }

    inline static void MarkFree(UInt32* buf, UPInt start, UPInt num)
    {
        ClearValue(buf, start);
        ClearValue(buf, start+num-1);
    }
};

}

namespace HeapMH {

struct MagicHeader;

struct PageMH
{
    enum
    {
        PageSize    = 4096,
        PageMask    = PageSize-1,
        UnitShift   = 4,
        UnitSize    = 1 << UnitShift,
        UnitMask    = UnitSize - 1
    };
    void*   pPrev;
    void*   pNext;
    void*   pHeap;
    UByte*  Start;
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

void GetMagicHeaders(UPInt start, MagicHeadersInfo* headers);

struct BinNodeMH
{
    enum { MinBlocks = 2 };
    UPInt   Prev;
    UPInt   Next;
    PageMH* Page;

    UPInt GetBlocks() const
    {
        return (Prev & 0xF) | ((Next & 0xF) << 4);
    }

    void SetBytes(UPInt bytes)
    {
        UPInt blocks = bytes >> PageMH::UnitShift;
        UPInt* tail  = ((UPInt*)this) + bytes / sizeof(UPInt) - 2;
        tail[0] = Prev = (Prev & ~UPInt(0xF)) | (blocks & 0xF);
        tail[1] = Next = (Next & ~UPInt(0xF)) | (blocks >> 4);
    }

    void SetPage(PageMH* page)
    {
        if (GetBlocks() > MinBlocks)
            Page = page;
    }

    static BinNodeMH* MakeNode(UByte* start, UPInt bytes, PageMH* page)
    {
        BinNodeMH* node = (BinNodeMH*)start;
        node->SetBytes(bytes);
        node->SetPage(page);
        return node;
    }
};

struct ListBinMH
{
    enum { BinSize = 8*sizeof(UPInt) };

    void        Push(UByte* node);
    void        Merge(UByte* node, UPInt bytes, bool left, bool right, PageMH* page);

private:
    UPInt       Mask;
    BinNodeMH*  Roots[BinSize];
};

class AllocBitSet2MH
{
public:
    void  Free(PageMH* page, void* ptr, MagicHeadersInfo* headers, UPInt* oldSize);
private:
    ListBinMH Bin;
};

void AllocBitSet2MH::Free(PageMH* page, void* ptr,
                          MagicHeadersInfo* headers,
                          UPInt* oldSize)
{
    GetMagicHeaders(UPInt(page->Start), headers);
    headers->Page = page;
    bool  left, right, tail;
    UPInt blocks, bytes, start;

    start  = ((UByte*)ptr - headers->AlignedStart) >> PageMH::UnitShift;
    blocks = Heap::BitSet2::GetBlockSize(headers->BitSet, start);

    bytes  = *oldSize = blocks << PageMH::UnitShift;

    Heap::BitSet2::MarkFree(headers->BitSet, start, blocks);
    tail  = (UByte*)ptr + bytes < headers->AlignedEnd;
    left  = start && Heap::BitSet2::GetValue(headers->BitSet, start - 1     ) == 0;
    right = tail  && Heap::BitSet2::GetValue(headers->BitSet, start + blocks) == 0;
    if (left | right)
    {
        Bin.Merge((UByte*)ptr, bytes, left, right, page);
    }
    else
    {
        BinNodeMH::MakeNode((UByte*)ptr, bytes, page);
        Bin.Push((UByte*)ptr);
    }
}

}}
}   // namespace ns_Scaleform_HeapMH_AllocBitSet2MH_Free

// @f4 0x1422f08e0  Scaleform/kernel/sf_heapbitset2.h:242
namespace ns_Scaleform_Heap_BitSet2_GetBlockSize {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef unsigned long UInt32;

    namespace Heap
    {
        class BitSet2
        {
        public:
            static UInt32 GetValue(const UInt32* buf, UPInt num)
            {
                return (buf[num >> 4] >> (2 * num & 30)) & 3;
            }

            static UPInt GetBlockSize(const UInt32* buf, UPInt start);
        };

        // src: PC_PDB_2019 0x1422f08e0
        UPInt BitSet2::GetBlockSize(const UInt32* buf, UPInt start)
        {
            UInt32 v = GetValue(buf, start);
            if (v < 3)
                return v;
            v = GetValue(buf, start + 1);
            if (v < 3)
                return v + 3;
            v = GetValue(buf, start + 2);
            if (v < 3)
                return ((v << 4) | (GetValue(buf, start + 3) << 2) | GetValue(buf, start + 4)) + 6;
            return buf[(start * 2 + 37) >> 5];
        }
    }
}
}   // namespace ns_Scaleform_Heap_BitSet2_GetBlockSize

// @f4 0x1422f0a30  Scaleform/kernel/heapmh/HeapMH_AllocBitSet2.cpp:194
namespace ns_Scaleform_HeapMH_AllocBitSet2MH_GetUsableSize {
struct Local {
    uint8_t unk00[0x10];
    void* base;
    uint8_t* end;
    uint8_t unk20[0x20];
};

struct PageMH {
    uint8_t unk00[0x18];
    void* container;
};

void Scaleform_HeapMH_GetMagicHeaders(void* container, Local* out);
int64_t Scaleform_Heap_BitSet2_GetBlockSize(void* base, int64_t count);

int64_t Scaleform_HeapMH_AllocBitSet2MH_GetUsableSize(void* unused, PageMH* page, uint8_t* ptr)
{
    Local headers;
    Scaleform_HeapMH_GetMagicHeaders(page->container, &headers);
    int64_t count = (ptr - headers.end) >> 4;
    return Scaleform_Heap_BitSet2_GetBlockSize(headers.base, count) << 4;
}
}   // namespace ns_Scaleform_HeapMH_AllocBitSet2MH_GetUsableSize

// @f4 0x1422f0a90  Scaleform/kernel/heapmh/HeapMH_AllocBitSet2.cpp:34
namespace ns_Scaleform_HeapMH_AllocBitSet2MH_InitPage {
namespace Scaleform {
namespace HeapMH {

typedef unsigned char UByte;
typedef unsigned long long UPInt;
typedef unsigned int UInt32;
typedef unsigned short UInt16;

struct MemoryHeapMH;

// src: PC_PDB_2019 0x1422f0a90, PageMH is a list node with the heap and page start
struct PageMH
{
    PageMH* pPrev;
    PageMH* pNext;
    MemoryHeapMH* pHeap;
    UByte* Start;

    enum
    {
        PageSize = 4096,
        UnitShift = 4,
        UnitSize = 1 << UnitShift,
        UnitMask = UnitSize - 1,
        BitSetBytes = PageSize / UnitSize / 4,
        MaxBytes = 512
    };
};

struct DebugDataMH;

struct MagicHeader
{
    enum { MagicValue = 0x5FC0 };

    UInt16 Magic;
    UInt16 UseCount;
    UInt32 Index;
    DebugDataMH* DebugHeader;
};

struct MagicHeadersInfo
{
    MagicHeader* Header1;
    MagicHeader* Header2;
    UInt32* BitSet;
    UByte* AlignedStart;
    UByte* AlignedEnd;
    UByte* Bound;
    PageMH* Page;
};

void GetMagicHeaders(UPInt pageStart, MagicHeadersInfo* headers);

struct BinNodeMH
{
    enum { MinBlocks = 2 };

    UPInt Prev;
    UPInt Next;
    PageMH* Page;

    UPInt GetBlocks() const
    {
        return (Prev & 0xF) | ((Next & 0xF) << 4);
    }

    void SetBytes(UPInt bytes)
    {
        UPInt blocks = bytes >> PageMH::UnitShift;
        UPInt* tail = ((UPInt*)this) + bytes / sizeof(UPInt) - 2;
        tail[0] = Prev = (Prev & ~UPInt(0xF)) | (blocks & 0xF);
        tail[1] = Next = (Next & ~UPInt(0xF)) | (blocks >> 4);
    }

    void SetPage(PageMH* page)
    {
        if (GetBlocks() > MinBlocks)
            Page = page;
    }

    static BinNodeMH* MakeNode(UByte* start, UPInt bytes, PageMH* page)
    {
        BinNodeMH* node = (BinNodeMH*)start;
        node->SetBytes(bytes);
        node->SetPage(page);
        return node;
    }
};

struct ListBinMH
{
    enum { BinSize = 8 * sizeof(UPInt) };

    UPInt Mask;
    BinNodeMH* Roots[BinSize];

    void Push(UByte* node);
};

class BitSet2
{
public:
    static void ClearValue(UInt32* buf, UPInt idx)
    {
        buf[idx >> 4] &= ~(UInt32(3) << (2 * idx & 30));
    }

    static void MarkFree(UInt32* buf, UPInt start, UPInt num)
    {
        ClearValue(buf, start);
        ClearValue(buf, start + num - 1);
    }
};

// src: PC_PDB_2019 0x1422f0a90, the allocator keeps its free-bin table at offset 0
class AllocBitSet2MH
{
public:
    ListBinMH Bin;

    void InitPage(PageMH* page, unsigned long index);
};

// src: PC_PDB_2019 0x1422f0a90
void AllocBitSet2MH::InitPage(PageMH* page, unsigned long index)
{
    MagicHeadersInfo headers;
    GetMagicHeaders((UPInt)page->Start, &headers);
    memset(headers.BitSet, 0x55, PageMH::BitSetBytes);

    if (headers.Header1)
    {
        headers.Header1->Magic = (UInt16)MagicHeader::MagicValue;
        headers.Header1->UseCount = 0;
        headers.Header1->Index = index;
        headers.Header1->DebugHeader = 0;
    }

    if (headers.Header2)
    {
        headers.Header2->Magic = (UInt16)MagicHeader::MagicValue;
        headers.Header2->UseCount = 0;
        headers.Header2->Index = index;
        headers.Header2->DebugHeader = 0;
    }

    UByte* start1 = 0;
    UByte* end1 = 0;
    UByte* start2 = 0;
    UByte* end2 = 0;

    if (headers.Header1)
    {
        start1 = headers.AlignedStart;
        end1 = (UByte*)headers.Header1;
    }

    if (headers.Header2)
    {
        start2 = ((UByte*)headers.Header2) + sizeof(MagicHeader);
        end2 = headers.AlignedEnd;
    }

    if ((UByte*)headers.BitSet < headers.Bound)
    {
        end1 -= PageMH::BitSetBytes;
    }
    else
    {
        start2 += PageMH::BitSetBytes;
    }

    if (start1)
    {
        BinNodeMH::MakeNode(start1, end1 - start1, page);
        Bin.Push(start1);
        BitSet2::MarkFree(headers.BitSet, (start1 - headers.AlignedStart) >> PageMH::UnitShift,
                          (end1 - start1) >> PageMH::UnitShift);
    }

    if (start2)
    {
        BinNodeMH::MakeNode(start2, end2 - start2, page);
        Bin.Push(start2);
        BitSet2::MarkFree(headers.BitSet, (start2 - headers.AlignedStart) >> PageMH::UnitShift,
                          (end2 - start2) >> PageMH::UnitShift);
    }
}

}  // namespace HeapMH
}  // namespace Scaleform
}   // namespace ns_Scaleform_HeapMH_AllocBitSet2MH_InitPage

// @f4 0x1422f0d20  Scaleform/kernel/heapmh/HeapMH_FreeBin.h:99
namespace ns_Scaleform_HeapMH_BinNodeMH_MakeNode {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform
{
    namespace HeapMH
    {
        struct PageMH;

        struct BinNodeMH
        {
            uint64_t unknown000;
            uint64_t unknown008;
            uint64_t unknown010;
        };
    }
}

Scaleform::HeapMH::BinNodeMH* Scaleform_HeapMH_BinNodeMH_MakeNode(Scaleform::HeapMH::BinNodeMH* start, uint64_t bytes, Scaleform::HeapMH::PageMH* page)
{
    uint64_t* slots = &start->unknown000;
    uint64_t value = start->unknown000;
    uint64_t slot = bytes >> 4;
    uint64_t index = bytes >> 3;
    value ^= slot;
    slot >>= 4;
    uint64_t tag = value & 0xf;
    start->unknown000 ^= tag;
    uint64_t first = start->unknown000;
    slots[index - 2] = first;
    uint64_t second = start->unknown008;
    second &= 0xfffffffffffffff0;
    second |= slot;
    start->unknown008 = second;
    slots[index - 1] = second;
    uint64_t combined = ((uint64_t)(uint32_t)start->unknown008 & 0xf) << 4;
    combined |= (uint32_t)start->unknown000 & 0xf;
    if (combined > 2)
        start->unknown010 = (uint64_t)page;
    return start;
}
}   // namespace ns_Scaleform_HeapMH_BinNodeMH_MakeNode

// @f4 0x1422f0d80  Scaleform/kernel/sf_heapbitset2.h:133
namespace ns_Scaleform_Heap_BitSet2_MarkBusy_HeapMH_AllocBitSet2 {
namespace Scaleform {
namespace Heap {

// Allocation bit map with two bits per block. A busy block starts with a
// non-zero value at its first block, ends with a non-zero value at its last
// block, and the block count is packed between them in base four.
class BitSet2
{
public:
    static void MarkBusy(unsigned long* buf, unsigned __int64 start, unsigned __int64 num);

private:
    static void SetValue(unsigned long* buf, unsigned __int64 idx, unsigned val)
    {
        unsigned __int64 wrd = idx >> 4;
        unsigned __int64 rem = 2 * idx & 30;
        buf[wrd] = (buf[wrd] & ~(static_cast<unsigned long>(3) << rem)) |
                   (static_cast<unsigned long>(val) << rem);
    }
};

// src: PC_PDB_2019 0x1422f0d80
void BitSet2::MarkBusy(unsigned long* buf, unsigned __int64 start, unsigned __int64 num)
{
    switch (num)
    {
    case 0:
    case 1:
        SetValue(buf, start, 1);
        return;

    case 2:
        SetValue(buf, start, 2);
        break;

    case 3:
    case 4:
    case 5:
        SetValue(buf, start, 3);
        SetValue(buf, start + 1, unsigned(num - 3));
        break;

    default:
        if (num < 38)
        {
            unsigned n6 = unsigned(num - 6);
            SetValue(buf, start, 3);
            SetValue(buf, start + 1, 3);
            SetValue(buf, start + 2, n6 >> 4);
            SetValue(buf, start + 3, (n6 >> 2) & 3);
            SetValue(buf, start + 4, n6 & 3);
        }
        else
        {
            SetValue(buf, start, 3);
            SetValue(buf, start + 1, 3);
            SetValue(buf, start + 2, 3);
            buf[(2 * start + 6 + 31) >> 5] = static_cast<unsigned long>(num);
        }
        break;
    }
    SetValue(buf, start + num - 1, 1);
}

}  // namespace Heap
}  // namespace Scaleform
}   // namespace ns_Scaleform_Heap_BitSet2_MarkBusy_HeapMH_AllocBitSet2

// @f4 0x1422f1040  Scaleform/kernel/heapmh/HeapMH_AllocBitSet2.cpp:262
namespace ns_Scaleform_HeapMH_AllocBitSet2MH_ReallocInPlace {
namespace Scaleform {
namespace HeapMH {

typedef unsigned char  UByte;
typedef unsigned long  UInt32;
typedef unsigned __int64 UPInt;

struct MagicHeader;
struct PageMH;
struct MagicHeadersInfo;
struct BinNodeMH;
struct ListBinMH;

// Trivial header prepended to an allocation; only its size matters here.
struct MagicHeader
{
    unsigned short Magic;
    unsigned short UseCount;
    UInt32         Index;
    void*          DebugHeader;
};

// A 4 KB page tracked by the magic-header allocator.
struct PageMH
{
    enum
    {
        PageSize    = 4096,
        UnitShift   = 4,
        UnitSize    = 1 << UnitShift,
        UnitMask    = UnitSize - 1,
        BitSetBytes = PageSize / UnitSize / 4,
        MaxBytes    = 512
    };

    PageMH* pPrev;
    PageMH* pNext;
    void*   pHeap;
    UByte*  Start;
};

// Pointers to the magic headers and the block bit-set found for a page.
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

// Free-block node embedded in the free memory itself.
struct BinNodeMH
{
    UPInt   Prev;
    UPInt   Next;
    PageMH* Page;

    UPInt GetBlocks() const
    {
        return (Prev & 0xF) | ((Next & 0xF) << 4);
    }

    UPInt GetBytes() const
    {
        return GetBlocks() << PageMH::UnitShift;
    }

    static BinNodeMH* MakeNode(UByte* start, UPInt bytes, PageMH* page);
};

// Segregated free lists for the magic-header allocator.
struct ListBinMH
{
    enum { BinSize = 8 * sizeof(UPInt) };

    void Push(UByte* node);
    void Pull(UByte* node);

    UPInt      Mask;
    BinNodeMH* Roots[BinSize];
};

void GetMagicHeaders(UPInt pageStart, MagicHeadersInfo* headers);

}  // namespace HeapMH

namespace Heap {

typedef unsigned long    UInt32;
typedef unsigned __int64 UPInt;

// Two bits per block allocation bit-set operations.
class BitSet2
{
public:
    static unsigned GetValue(const UInt32* buf, UPInt idx)
    {
        return (buf[idx >> 4] >> (2 * idx & 30)) & 3;
    }

    static void ClearValue(UInt32* buf, UPInt idx)
    {
        buf[idx >> 4] &= ~(UInt32(3) << (2 * idx & 30));
    }

    // Marks the first and last block of a free run as empty.
    static void MarkFree(UInt32* buf, UPInt start, UPInt num)
    {
        ClearValue(buf, start);
        ClearValue(buf, start + num - 1);
    }

    static UPInt GetBlockSize(const UInt32* buf, UPInt start);
    static void  MarkBusy(UInt32* buf, UPInt start, UPInt num);
};

}  // namespace Heap

namespace HeapMH {

// Magic-header bit-set allocator with two bits per block.
class AllocBitSet2MH
{
public:
    void* ReallocInPlace(PageMH* page, void* oldPtr, UPInt newSize,
                         UPInt* oldSize, MagicHeadersInfo* headers);

private:
    ListBinMH Bin;
};

// src: PC_PDB_2019 0x1422f1040
void* AllocBitSet2MH::ReallocInPlace(PageMH* page, void* oldPtr, UPInt newSize,
                                     UPInt* oldSize, MagicHeadersInfo* headers)
{
    GetMagicHeaders(UPInt(page->Start), headers);
    headers->Page = page;

    UPInt  newBytes = newSize;
    UByte* base     = headers->AlignedStart;
    UByte* end      = headers->AlignedEnd;
    if (oldPtr < headers->Bound)
    {
        end = headers->Bound - sizeof(MagicHeader);
        if ((UByte*)headers->BitSet < headers->Bound)
            end -= PageMH::BitSetBytes;
    }

    UInt32* bitSet   = headers->BitSet;
    UPInt   start    = ((UByte*)oldPtr - base) >> PageMH::UnitShift;
    UPInt   blocks   = Heap::BitSet2::GetBlockSize(bitSet, start);
    UPInt   oldBytes = blocks << PageMH::UnitShift;
    UByte*  nextAdj;
    BinNodeMH* nextNode;
    UPInt   nextBytes;

    *oldSize = oldBytes;

    if (newBytes > oldBytes)                // Grow
    {
        nextAdj = (UByte*)oldPtr + oldBytes;
        if (nextAdj < end &&
            Heap::BitSet2::GetValue(bitSet, start + blocks) == 0)
        {
            nextNode  = (BinNodeMH*)nextAdj;
            nextBytes = nextNode->GetBytes();

            if (newBytes <= oldBytes + nextBytes)
            {
                Bin.Pull(nextAdj);
                UPInt tailBytes = oldBytes + nextBytes - newBytes;

                if (tailBytes)
                {
                    UByte* tailBlock = (UByte*)oldPtr + newBytes;
                    BinNodeMH::MakeNode(tailBlock, tailBytes, page);
                    Bin.Push(tailBlock);
                    Heap::BitSet2::MarkFree(bitSet,
                                            (tailBlock - base) >> PageMH::UnitShift,
                                            tailBytes >> PageMH::UnitShift);
                }
                Heap::BitSet2::MarkBusy(bitSet, start,
                                        newBytes >> PageMH::UnitShift);
                return oldPtr;
            }
        }
        return 0;   // Can't grow
    }

    if (newBytes < oldBytes)                // Shrink
    {
        UPInt thisTail = oldBytes - newBytes;
        UPInt nextTail = 0;

        nextAdj = (UByte*)oldPtr + oldBytes;
        if (nextAdj < end &&
            Heap::BitSet2::GetValue(bitSet, start + blocks) == 0)
        {
            nextNode = (BinNodeMH*)nextAdj;
            nextTail = nextNode->GetBytes();
        }
        if (thisTail + nextTail)
        {
            if (nextTail)
            {
                Bin.Pull(nextAdj);
            }
            nextAdj   = (UByte*)oldPtr + newBytes;
            thisTail += nextTail;

            BinNodeMH::MakeNode(nextAdj, thisTail, page);
            Bin.Push(nextAdj);
            Heap::BitSet2::MarkBusy(bitSet, start,
                                    newBytes >> PageMH::UnitShift);
            Heap::BitSet2::MarkFree(bitSet,
                                    (nextAdj - base) >> PageMH::UnitShift,
                                    thisTail >> PageMH::UnitShift);
        }
    }
    return oldPtr;
}

}  // namespace HeapMH
}  // namespace Scaleform
}   // namespace ns_Scaleform_HeapMH_AllocBitSet2MH_ReallocInPlace

// @f4 0x1422f12d0  Scaleform/kernel/heapmh/HeapMH_AllocBitSet2.cpp:95
namespace ns_Scaleform_HeapMH_AllocBitSet2MH_ReleasePage {
struct Local;

struct Result
{
    void* unk00;
    void* unk08;
    uint64_t unk10;
    void* unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};
void Scaleform_HeapMH_GetMagicHeaders(void*,Local*);
void Scaleform_HeapMH_ListBinMH_Pull(void* manager, void* pointer);

void Scaleform_HeapMH_AllocBitSet2MH_ReleasePage(void* manager, void* start)
{
    Result headers;
    Scaleform_HeapMH_GetMagicHeaders(start, (Local*)&headers);

    if (headers.unk00 != 0)
        Scaleform_HeapMH_ListBinMH_Pull(manager, headers.unk18);

    if (headers.unk08 != 0)
    {
        uint64_t capacity = headers.unk28;
        void* pointer = (char*)headers.unk08 + 0x10;
        if (headers.unk10 > capacity)
            pointer = (char*)pointer + 0x40;
        Scaleform_HeapMH_ListBinMH_Pull(manager, pointer);
    }
}
}   // namespace ns_Scaleform_HeapMH_AllocBitSet2MH_ReleasePage
