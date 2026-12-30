// Functions of Scaleform/kernel/heapmh/HeapMH_FreeBin in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <errno.h>
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <cstring>

// @f4 0x14241cc80  Scaleform/kernel/heapmh/HeapMH_FreeBin.cpp:26
void memset_2(char*, uint32_t, uint32_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* Scaleform_HeapMH_ListBinMH_ctor(char* self)
{
    *reinterpret_cast<char**>(self) = 0;
    memset_2((self + 0x8), 0, 0x200);
    return self;
}

// @f4 0x14241ccf0  Scaleform/kernel/heapmh/HeapMH_FreeBin.cpp:80
// src: reasoned - rounds up using the supplied alignment mask.
unsigned __int64 RoundUpByMask(unsigned __int64 value, unsigned __int64 mask)
{
    return (value + mask) & ~mask;
}

// @f4 0x14241cd00  Scaleform/kernel/heapmh/HeapMH_FreeBin.h:93
struct Record
{
    unsigned __int64 field00;
    unsigned __int64 taggedValue;
};

// src: reasoned - removes the low four tag bits from the stored value.
unsigned __int64 GetValueWithoutLowTags(const Record* record)
{
    return record->taggedValue & ~15ULL;
}

// @f4 0x14241cd10  Scaleform/kernel/heapmh/HeapMH_FreeBin.h:92
// Returns the stored pointer with its low tag bits cleared, i.e. rounded down
// to a 16-byte boundary.
void* Scaleform_HeapMH_BinNodeMH_GetPrev(void* const* p)
{
    return (void*)((uintptr_t)*p & ~(uintptr_t)0xF);
}

// @f4 0x14241cd20  Scaleform/kernel/heapmh/HeapMH_FreeBin.h:55
struct Source
{
    uint32_t unknown000;
    uint8_t unknown004[4];
    uint32_t unknown008;
    uint8_t unknown00c[4];
};

uint64_t Scaleform_HeapMH_BinNodeMH_GetPrevBlocks(Source* source)
{
    uint64_t high = source[-1].unknown008 & 0xf;
    uint64_t low = source[-1].unknown000 & 0xf;
    return (high << 4) | low;
}

// @f4 0x14241cd40  Scaleform/kernel/heapmh/HeapMH_FreeBin.h:61
uint64_t Scaleform_HeapMH_BinNodeMH_GetPrevBytes(uint64_t self)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(self - 0x8);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(self - 0x10);
    return (((static_cast<uint64_t>((value1 & 15)) << 4) | static_cast<uint64_t>((value2 & 15))) << 4);
}

// @f4 0x14241cd60  Scaleform/kernel/heapmh/HeapMH_FreeBin.cpp:205
namespace ns_Scaleform_HeapMH_ListBinMH_Merge {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapMH/HeapMH_FreeBin.cpp, ListBinMH::Merge (SF_64BIT_POINTERS)
// src: PC_PDB_2019 0x14241cd60
typedef unsigned __int64 UPInt;
typedef unsigned char UByte;

namespace Scaleform {

namespace Alg {
template <typename T> inline const T Min(const T a, const T b)
{
    return (a < b) ? a : b;
}
}

namespace HeapMH {

struct PageMH
{
    enum
    {
        PageSize    = 4096,
        PageMask    = PageSize-1,
        UnitShift   = 4,
        UnitSize    = 1 << UnitShift,
        UnitMask    = UnitSize - 1,
    };
    void* pPrev;
    void* pNext;
    void* pHeap;
    UByte* Start;
};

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

    UPInt GetPrevBlocks() const
    {
        const UPInt* tail  = ((const UPInt*)this) - 2;
        return (tail[0] & 0xF) | ((tail[1] & 0xF) << 4);
    }

    UPInt GetPrevBytes() const
    {
        return GetPrevBlocks() << PageMH::UnitShift;
    }

    void SetBlocks(UPInt blocks)
    {
        UPInt bytes = blocks << PageMH::UnitShift;
        UPInt* tail  = ((UPInt*)this) + bytes / sizeof(UPInt) - 2;
        tail[0] = Prev = (Prev & ~UPInt(0xF)) | (blocks & 0xF);
        tail[1] = Next = (Next & ~UPInt(0xF)) | (blocks >> 4);
    }

    void SetPage(PageMH* page)
    {
        if (GetBlocks() > MinBlocks)
            Page = page;
    }

    BinNodeMH*  GetPrev() const { return (BinNodeMH*)(Prev & ~UPInt(0xF)); }
    BinNodeMH*  GetNext() const { return (BinNodeMH*)(Next & ~UPInt(0xF)); }

    void        SetPrev(BinNodeMH* prev) { Prev = UPInt(prev) | (Prev & 0xF); }
    void        SetNext(BinNodeMH* next) { Next = UPInt(next) | (Next & 0xF); }
};

struct ListBinMH
{
    enum { BinSize = 8*sizeof(UPInt) };

    void        Pull(UByte* node);
    void        Merge(UByte* node, UPInt bytes, bool left, bool right, PageMH* page);

private:
    void        pushNode(UPInt idx, BinNodeMH* node);
    BinNodeMH*  getPrevAdjacent(UByte* node) const;
    BinNodeMH*  getNextAdjacent(UByte* node) const;

    UPInt       Mask;
    BinNodeMH*  Roots[BinSize];
};

inline void ListBinMH::pushNode(UPInt idx, BinNodeMH* node)
{
    BinNodeMH* root = Roots[idx];
    if (root)
    {
        node->SetPrev(root);
        node->SetNext(root->GetNext());
        root->GetNext()->SetPrev(node);
        root->SetNext(node);
    }
    else
    {
        node->SetPrev(node);
        node->SetNext(node);
    }
    Roots[idx] = node;
    Mask |= UPInt(1) << idx;
}

inline BinNodeMH* ListBinMH::getPrevAdjacent(UByte* node) const
{
    return (BinNodeMH*)(node - ((BinNodeMH*)node)->GetPrevBytes());
}

inline BinNodeMH* ListBinMH::getNextAdjacent(UByte* node) const
{
    return (BinNodeMH*)(node + ((BinNodeMH*)node)->GetBytes());
}

void ListBinMH::Merge(UByte* node, UPInt bytes, bool left, bool right, PageMH* page)
{
    BinNodeMH* mergeNode = (BinNodeMH*)node;
    UPInt      mergeSize = bytes >> PageMH::UnitShift;

    mergeNode->SetBlocks(mergeSize);
    if (left)
    {
        mergeNode  = getPrevAdjacent(node);
        mergeSize += mergeNode->GetBlocks();
        Pull((UByte*)mergeNode);
    }
    if (right)
    {
        BinNodeMH* nextAdjacent = getNextAdjacent(node);
        mergeSize += nextAdjacent->GetBlocks();
        Pull((UByte*)nextAdjacent);
    }
    mergeNode->SetBlocks(mergeSize);
    mergeNode->SetPage(page);
    pushNode(Alg::Min<UPInt>(mergeSize-1, BinSize-1), mergeNode);
}

}}
}   // namespace ns_Scaleform_HeapMH_ListBinMH_Merge

// @f4 0x14241cf40  Scaleform/kernel/heapmh/HeapMH_FreeBin.cpp:171
namespace ns_Scaleform_HeapMH_ListBinMH_Pull {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapMH/HeapMH_FreeBin.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: __forceinline is the library's own SF_INLINE (Kernel/SF_Types.h:388) on pullNode (kernel/heapmh/heapmh_freebin.cpp:58).
// src: PC_PDB_2019 0x14241cf40
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform { namespace HeapMH {
struct BinNodeMH
{
    UPInt   Prev;
    UPInt   Next;
    UPInt GetBlocks() const
    {
        return (Prev & 0xF) | ((Next & 0xF) << 4);
    }
    BinNodeMH*  GetPrev() const { return (BinNodeMH*)(Prev & ~UPInt(0xF)); }
    BinNodeMH*  GetNext() const { return (BinNodeMH*)(Next & ~UPInt(0xF)); }
    void        SetPrev(BinNodeMH* prev) { Prev = UPInt(prev) | (Prev & 0xF); }
    void        SetNext(BinNodeMH* next) { Next = UPInt(next) | (Next & 0xF); }
};
struct ListBinMH
{
    enum { BinSize = 8*sizeof(UPInt) };
    void        Pull(UByte* node);
private:
    void        pullNode(UPInt idx, BinNodeMH* node);
    UPInt       Mask;
    BinNodeMH*  Roots[BinSize];
};
}}
namespace Scaleform { namespace Alg {
template <typename T> inline const T Min(const T a, const T b)
    { return (a < b) ? a : b; }
}}
namespace Scaleform { namespace HeapMH {
__forceinline void ListBinMH::pullNode(UPInt idx, BinNodeMH* node)
{
    BinNodeMH* root = Roots[idx];
    if (node != root)
    {
        node->GetPrev()->SetNext(node->GetNext());
        node->GetNext()->SetPrev(node->GetPrev());
        return;
    }
    if (root != root->GetNext())
    {
        Roots[idx] = root->GetNext();
        node->GetPrev()->SetNext(node->GetNext());
        node->GetNext()->SetPrev(node->GetPrev());
        return;
    }
    Roots[idx] = 0;
    Mask &= ~(UPInt(1) << idx);
}
void ListBinMH::Pull(UByte* node)
{
    BinNodeMH* tn = (BinNodeMH*)node;
    UPInt blocks = tn->GetBlocks();
    pullNode(Alg::Min<UPInt>(blocks-1, BinSize-1), tn);
}
}}
}   // namespace ns_Scaleform_HeapMH_ListBinMH_Pull

// @f4 0x14241d010  Scaleform/kernel/heapmh/HeapMH_FreeBin.cpp:131
namespace ns_Scaleform_HeapMH_ListBinMH_PullBest_HeapMH_FreeBin {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapMH/HeapMH_FreeBin.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14241d010
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
}
namespace Scaleform {
template<class T>
struct ListNode
{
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
};
}}
namespace Scaleform { namespace HeapMH {
struct BinNodeMH
{
    UPInt   Prev;
    UPInt   Next;
    UPInt GetBlocks() const
    {
        return (Prev & 0xF) | ((Next & 0xF) << 4);
    }
    UPInt GetBytes() const
    {
        return GetBlocks() << PageMH::UnitShift;
    }
    BinNodeMH*  GetPrev() const { return (BinNodeMH*)(Prev & ~UPInt(0xF)); }
    BinNodeMH*  GetNext() const { return (BinNodeMH*)(Next & ~UPInt(0xF)); }
    void        SetPrev(BinNodeMH* prev) { Prev = UPInt(prev) | (Prev & 0xF); }
    void        SetNext(BinNodeMH* next) { Next = UPInt(next) | (Next & 0xF); }
};
struct ListBinMH
{
    enum { BinSize = 8*sizeof(UPInt) };
    BinNodeMH*  PullBest(UPInt blocks, UPInt alignMask);
    static UByte* GetAlignedPtr(UByte* start, UPInt alignMask);
    static bool   AlignmentIsOK(const BinNodeMH* node, UPInt blocks, UPInt alignMask);
private:
    void        pullNode(UPInt idx, BinNodeMH* node);
    BinNodeMH*  findAligned(BinNodeMH* root, UPInt blocks, UPInt alignMask);
    UPInt       Mask;
    BinNodeMH*  Roots[BinSize];
};
}}
namespace Scaleform { namespace Alg {
template <typename T> inline const T Min(const T a, const T b)
    { return (a < b) ? a : b; }
inline UByte LowerBit(UPInt val);
}}
namespace Scaleform { namespace HeapMH {
inline void ListBinMH::pullNode(UPInt idx, BinNodeMH* node)
{
    BinNodeMH* root = Roots[idx];
    if (node != root)
    {
        node->GetPrev()->SetNext(node->GetNext());
        node->GetNext()->SetPrev(node->GetPrev());
        return;
    }
    if (root != root->GetNext())
    {
        Roots[idx] = root->GetNext();
        node->GetPrev()->SetNext(node->GetNext());
        node->GetNext()->SetPrev(node->GetPrev());
        return;
    }
    Roots[idx] = 0;
    Mask &= ~(UPInt(1) << idx);
}
// @f4-second-body 0x14241ccf0
UByte* ListBinMH::GetAlignedPtr(UByte* start, UPInt alignMask)
{
    UPInt aligned = (UPInt(start) + alignMask) & ~alignMask;
    return (UByte*)aligned;
}
bool ListBinMH::AlignmentIsOK(const BinNodeMH* node, UPInt blocks, UPInt alignMask)
{
    UPInt  bytes   = blocks << PageMH::UnitShift;
    UPInt  aligned = UPInt(GetAlignedPtr((UByte*)node, alignMask));
    return aligned + bytes <= UPInt(node) + node->GetBytes();
}
// @f4-second-body 0x14241d390
BinNodeMH* ListBinMH::findAligned(BinNodeMH* root, UPInt blocks, UPInt alignMask)
{
    BinNodeMH* node = root;
    if (node) do
    {
        if (AlignmentIsOK(node, blocks, alignMask))
        {
            return node;
        }
        node = node->GetNext();
    }
    while(node != root);
    return 0;
}
BinNodeMH* ListBinMH::PullBest(UPInt blocks, UPInt alignMask)
{
    UPInt idx = Alg::Min<UPInt>(blocks-1, BinSize-1);
    BinNodeMH* best = 0;
    UPInt bits = Mask >> idx;
    if (bits)
    {
        UPInt i = idx + Alg::LowerBit(bits);
        do
        {
            best = findAligned(Roots[i], blocks, alignMask);
            if (best)
            {
                pullNode(i, best);
                break;
            }
        }
        while(++i < BinSize);
    }
    return best;
}
}}
}   // namespace ns_Scaleform_HeapMH_ListBinMH_PullBest_HeapMH_FreeBin

// @f4 0x14241d180  Scaleform/kernel/heapmh/HeapMH_FreeBin.cpp:112
namespace ns_Scaleform_HeapMH_ListBinMH_PullBest_HeapMH_FreeBin_2 {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapMH/HeapMH_FreeBin.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: __forceinline is the library's own SF_INLINE (Kernel/SF_Types.h:388) on pullNode (kernel/heapmh/heapmh_freebin.cpp:58).
// src: PC_PDB_2019 0x14241d180
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform { namespace HeapMH {
struct BinNodeMH
{
    UPInt   Prev;
    UPInt   Next;
    BinNodeMH*  GetPrev() const { return (BinNodeMH*)(Prev & ~UPInt(0xF)); }
    BinNodeMH*  GetNext() const { return (BinNodeMH*)(Next & ~UPInt(0xF)); }
    void        SetPrev(BinNodeMH* prev) { Prev = UPInt(prev) | (Prev & 0xF); }
    void        SetNext(BinNodeMH* next) { Next = UPInt(next) | (Next & 0xF); }
};
struct ListBinMH
{
    enum { BinSize = 8*sizeof(UPInt) };
    BinNodeMH*  PullBest(UPInt blocks);
private:
    void        pullNode(UPInt idx, BinNodeMH* node);
    UPInt       Mask;
    BinNodeMH*  Roots[BinSize];
};
}}
namespace Scaleform { namespace Alg {
template <typename T> inline const T Min(const T a, const T b)
    { return (a < b) ? a : b; }
inline UByte LowerBit(UPInt val);
}}
namespace Scaleform { namespace HeapMH {
__forceinline void ListBinMH::pullNode(UPInt idx, BinNodeMH* node)
{
    BinNodeMH* root = Roots[idx];
    if (node != root)
    {
        node->GetPrev()->SetNext(node->GetNext());
        node->GetNext()->SetPrev(node->GetPrev());
        return;
    }
    if (root != root->GetNext())
    {
        Roots[idx] = root->GetNext();
        node->GetPrev()->SetNext(node->GetNext());
        node->GetNext()->SetPrev(node->GetPrev());
        return;
    }
    Roots[idx] = 0;
    Mask &= ~(UPInt(1) << idx);
}
BinNodeMH* ListBinMH::PullBest(UPInt blocks)
{
    UPInt idx = Alg::Min<UPInt>(blocks-1, BinSize-1);
    BinNodeMH* best = 0;
    UPInt bits = Mask >> idx;
    if (bits)
    {
        UPInt i = idx + Alg::LowerBit(bits);
        best = Roots[i];
        pullNode(i, best);
    }
    return best;
}
}}
}   // namespace ns_Scaleform_HeapMH_ListBinMH_PullBest_HeapMH_FreeBin_2

// @f4 0x14241d280  Scaleform/kernel/heapmh/HeapMH_FreeBin.cpp:162
namespace ns_Scaleform_HeapMH_ListBinMH_Push {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapMH/HeapMH_FreeBin.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14241d280
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
}
namespace Scaleform { namespace HeapMH {
struct BinNodeMH
{
    UPInt   Prev;
    UPInt   Next;
    UPInt GetBlocks() const
    {
        return (Prev & 0xF) | ((Next & 0xF) << 4);
    }
    BinNodeMH*  GetNext() const { return (BinNodeMH*)(Next & ~UPInt(0xF)); }
    void        SetPrev(BinNodeMH* prev) { Prev = UPInt(prev) | (Prev & 0xF); }
    void        SetNext(BinNodeMH* next) { Next = UPInt(next) | (Next & 0xF); }
};
struct ListBinMH
{
    enum { BinSize = 8*sizeof(UPInt) };
    void        Push(UByte* node);
private:
    void        pushNode(UPInt idx, BinNodeMH* node);
    UPInt       Mask;
    BinNodeMH*  Roots[BinSize];
};
}}
namespace Scaleform { namespace Alg {
template <typename T> inline const T Min(const T a, const T b)
    { return (a < b) ? a : b; }
}}
namespace Scaleform { namespace HeapMH {
inline void ListBinMH::pushNode(UPInt idx, BinNodeMH* node)
{
    BinNodeMH* root = Roots[idx];
    if (root)
    {
        node->SetPrev(root);
        node->SetNext(root->GetNext());
        root->GetNext()->SetPrev(node);
        root->SetNext(node);
    }
    else
    {
        node->SetPrev(node);
        node->SetNext(node);
    }
    Roots[idx] = node;
    Mask |= UPInt(1) << idx;
}
void ListBinMH::Push(UByte* node)
{
    BinNodeMH* tn = (BinNodeMH*)node;
    UPInt blocks = tn->GetBlocks();
    pushNode(Alg::Min<UPInt>(blocks-1, BinSize-1), tn);
}
}}
}   // namespace ns_Scaleform_HeapMH_ListBinMH_Push

// @f4 0x14241d310  Scaleform/kernel/heapmh/HeapMH_FreeBin.cpp:31
struct Table
{
    void Scaleform_HeapMH_ListBinMH_Reset();

    uint64_t header;            // 0x00
    char data[0x200];           // 0x08
};

void Table::Scaleform_HeapMH_ListBinMH_Reset()
{
    header = 0;
    memset(data, 0, sizeof(data));
}

// @f4 0x14241d330  Scaleform/kernel/heapmh/HeapMH_FreeBin.h:66
namespace ns_Scaleform_HeapMH_BinNodeMH_SetBlocks {
// src: PC_PDB_2019 0x14241d330 void Scaleform::HeapMH::BinNodeMH::SetBlocks(unsigned __int64 blocks)
// (Scaleform/Kernel/HeapMH/HeapMH_FreeBin.cpp). Layout from the PDB.

namespace Scaleform {
namespace HeapMH {

class PageMH;

// src: PC_PDB_2019 Scaleform::HeapMH::BinNodeMH (24 bytes). The low 4 bits of Prev and Next hold the block count;
// the game loads Prev and then updates it in memory, which a volatile Prev reproduces.
struct BinNodeMH
{
    void SetBlocks(unsigned __int64 blocks);

    volatile unsigned __int64 Prev;
    unsigned __int64 Next;
    PageMH* Page;
};

void BinNodeMH::SetBlocks(unsigned __int64 blocks)
{
    uint8_t* self = (uint8_t*)this;
    Prev ^= (Prev ^ blocks) & 0xf;
    *(unsigned __int64*)((self + ((0xfffffffffffffffull & blocks) + (0xfffffffffffffffull & blocks)) * 8) - 0x10) = Prev;
    unsigned __int64 next = Next;
    Next = (next & 0xfffffffffffffff0ull) | (blocks >> 4);
    *(unsigned __int64*)((self + ((0xfffffffffffffffull & blocks) + (0xfffffffffffffffull & blocks)) * 8) - 0x8) = (next & 0xfffffffffffffff0ull) | (blocks >> 4);
}

} // namespace HeapMH
} // namespace Scaleform
}   // namespace ns_Scaleform_HeapMH_BinNodeMH_SetBlocks

// @f4 0x14241d370  Scaleform/kernel/heapmh/HeapMH_FreeBin.h:96
struct Object;

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
};

void Scaleform_HeapMH_BinNodeMH_SetNext(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->u8 = apThis->u8 & 0xf;
	apThis->u8 = apThis->u8 | auiArg1;
}

// @f4 0x14241d380  Scaleform/kernel/heapmh/HeapMH_FreeBin.h:95
// Keep the low four bits of the word and merge in the supplied bits.
void Scaleform_HeapMH_BinNodeMH_SetPrev(uint64_t* word, uint64_t bits)
{
    *word = (*word & 0xF) | bits;
}

// @f4 0x14241d390  Scaleform/kernel/heapmh/HeapMH_FreeBin.cpp:95
namespace ns_Scaleform_HeapMH_ListBinMH_findAligned {
// src: PC_PDB_2019 0x14241d390
namespace Scaleform { namespace HeapMH {

struct BinNodeMH
{
    unsigned __int64 GetBlocks() const { return (Prev & 0xF) | ((Next & 0xF) << 4); }
    unsigned __int64 GetBytes() const { return GetBlocks() << 4; }
    BinNodeMH* GetNext() const { return (BinNodeMH*)(Next & ~(unsigned __int64)0xF); }
    unsigned __int64 Prev;
    unsigned __int64 Next;
    unsigned __int64 Unused;
};

struct ListBinMH
{
private:
    BinNodeMH* findAligned(BinNodeMH* root, unsigned __int64 blocks, unsigned __int64 alignMask);
    char data[0x208];
};

BinNodeMH* ListBinMH::findAligned(BinNodeMH* root, unsigned __int64 blocks, unsigned __int64 alignMask)
{
    BinNodeMH* node = root;
    if (node)
    {
        do
        {
            unsigned char* end = (unsigned char*)node + node->GetBytes();
            unsigned char* aligned = (unsigned char*)(((unsigned __int64)node + alignMask) & ~alignMask);
            if (aligned + (blocks << 4) <= end)
                return node;
            node = node->GetNext();
        } while (node != root);
    }
    return 0;
}

} }
}   // namespace ns_Scaleform_HeapMH_ListBinMH_findAligned
