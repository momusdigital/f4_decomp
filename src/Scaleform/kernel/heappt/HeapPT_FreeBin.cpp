// Functions of Scaleform/kernel/heappt/HeapPT_FreeBin in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1422f2120  Scaleform/kernel/heappt/HeapPT_FreeBin.cpp:453
namespace ns_Scaleform_HeapPT_FreeBin_ctor {
struct FreeBin;

struct FreeBin
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x1ff];
    void* m208; // +0x208
    unsigned char m210; // +0x210
    uint8_t pad211[0x1ff];
    void* m410; // +0x410
    unsigned char m418; // +0x418
    uint8_t pad419[0x1ff];
    void* m618; // +0x618
};

void memset_2(void*, int, int);

void* Scaleform_HeapPT_FreeBin_ctor(FreeBin* apArg1)
{
    apArg1->m0 = 0;
    memset_2(&apArg1->m8, 0, 0x200);
    apArg1->m208 = 0;
    memset_2(&apArg1->m210, 0, 0x200);
    apArg1->m410 = 0;
    memset_2(&apArg1->m418, 0, 0x200);
    apArg1->m618 = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_HeapPT_FreeBin_ctor

// @f4 0x1422f2190  Scaleform/kernel/heappt/HeapPT_FreeBin.cpp:27
namespace ns_Scaleform_HeapPT_ListBin_ctor {
struct ListBin;

struct ListBin
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
};

void memset_2(void*, int, int);

void* Scaleform_HeapPT_ListBin_ctor(ListBin* apArg1)
{
    apArg1->m0 = 0;
    memset_2(&apArg1->m8, 0, 0x200);
    return apArg1;
}
}   // namespace ns_Scaleform_HeapPT_ListBin_ctor

// @f4 0x1422f21c0  Scaleform/kernel/heappt/HeapPT_FreeBin.cpp:39
namespace ns_Scaleform_HeapPT_TreeBin_ctor {
struct TreeBin;

struct TreeBin
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
};

void memset_2(void*, int, int);

void* Scaleform_HeapPT_TreeBin_ctor(TreeBin* apArg1)
{
    apArg1->m0 = 0;
    memset_2(&apArg1->m8, 0, 0x200);
    return apArg1;
}
}   // namespace ns_Scaleform_HeapPT_TreeBin_ctor

// @f4 0x1422f21f0  Scaleform/kernel/heappt/HeapPT_FreeBin.cpp:64
namespace ns_Scaleform_HeapPT_ListBin_AlignmentIsOK {
struct BinLNode
{
    BinLNode* pPrev;
    BinLNode* pNext;
    void* pSegment;
    unsigned long ShortSize;
    unsigned long Filler;
};

bool Scaleform_HeapPT_ListBin_AlignmentIsOK(const BinLNode* node, unsigned __int64 blocks,
                   unsigned __int64 shift, unsigned __int64 alignMask)
{
    unsigned __int64 blockBytes = blocks << shift;
    const BinLNode* aligned =
        (const BinLNode*)((alignMask + (unsigned __int64)node) & ~alignMask);
    unsigned __int64 nodeAddr = (unsigned __int64)node;
    unsigned __int64 distance = (unsigned __int64)aligned - nodeAddr;

    if (distance != 0)
    {
        do
        {
            if (distance >= 0x20)
                break;
            aligned = (const BinLNode*)((unsigned __int64)aligned + alignMask + 1);
            distance += alignMask + 1;
        } while (distance != 0);
    }

    unsigned __int64 shortSize = node->ShortSize;
    if (shortSize >= 0x41)
        shortSize = (unsigned __int64)node[1].pPrev;

    return (unsigned __int64)aligned + blockBytes <=
           nodeAddr + (shortSize << shift);
}
}   // namespace ns_Scaleform_HeapPT_ListBin_AlignmentIsOK

// @f4 0x1422f2250  Scaleform/kernel/heappt/HeapPT_FreeBin.cpp:876
// Empty stub: returns immediately without touching any state.
void Scaleform_HeapPT_FreeBin_CheckIntegrity() {
}

// @f4 0x1422f2260  Scaleform/kernel/heappt/HeapPT_FreeBin.cpp:198
namespace ns_Scaleform_HeapPT_TreeBin_ComputeTreeIndex {
namespace Scaleform
{
	namespace Alg { unsigned char UpperBit(unsigned __int64 val); }

	namespace HeapPT
	{
		class TreeBin
		{
		public:
			enum { Shift = 6, TreeBinCount = 64 };
			static unsigned __int64 ComputeTreeIndex(unsigned __int64 blocks);
		};

		// src: PC_PDB_2019 0x1422f2260
		unsigned __int64 TreeBin::ComputeTreeIndex(unsigned __int64 blocks)
		{
			const unsigned __int64 shifts = blocks >> Shift;
			if (shifts == 0)
				return 0;
			if (shifts > ~static_cast<unsigned __int64>(0))
				return TreeBinCount - 1;
			const unsigned __int64 pos = Alg::UpperBit(shifts);
			return (pos << 1) + ((blocks >> (pos + (Shift - 1))) & 1);
		}
	}
}
}   // namespace ns_Scaleform_HeapPT_TreeBin_ComputeTreeIndex

// @f4 0x1422f22b0  Scaleform/kernel/heappt/HeapPT_FreeBin.cpp:131
namespace ns_Scaleform_HeapPT_ListBin_FindAligned {
namespace Scaleform {
namespace Heap {

struct HeapSegment;

}

namespace HeapPT {

struct BinLNode {
    BinLNode* pPrev;
    BinLNode* pNext;
    Heap::HeapSegment* pSegment;
    unsigned long ShortSize;
    unsigned long Filler;
    uint8_t data[16];
};

struct ListBin {
    uint64_t Mask;
    BinLNode* Roots[64];

    BinLNode* FindAligned(BinLNode* root, uint64_t blocks, uint64_t shift, uint64_t alignMask);
};

}
}

// src: PC_PDB_2019 0x1422f22b0
Scaleform::HeapPT::BinLNode* Scaleform::HeapPT::ListBin::FindAligned(Scaleform::HeapPT::BinLNode* root, unsigned __int64 blocks, unsigned __int64 shift, unsigned __int64 alignMask)
{
    BinLNode* start = root;
    uint64_t byteCount;
    BinLNode* node = root;

    if (root) {
        uint64_t align = alignMask;
        uint64_t invAlignMask = ~alignMask;
        byteCount = blocks << shift;
        do {
            uint64_t addr = reinterpret_cast<uint64_t>(node) + align;
            uint64_t aligned = addr & invAlignMask;
            uint64_t delta = aligned - reinterpret_cast<uint64_t>(node);
            while (delta && delta < 0x20) {
                uint64_t step = align + 1;
                aligned += step;
                delta += step;
            }

            uint64_t size = node->ShortSize;
            if (size >= 0x41)
                size = *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(node) + 0x20);

            uint64_t end = aligned + byteCount;
            uint64_t nodeEnd = (size << shift) + reinterpret_cast<uint64_t>(node);
            if (end <= nodeEnd)
                return node;

            node = node->pNext;
        } while (node != start);
    }

    return nullptr;
}
}   // namespace ns_Scaleform_HeapPT_ListBin_FindAligned

// @f4 0x1422f2350  Scaleform/kernel/heappt/HeapPT_FreeBin.cpp:342
namespace ns_Scaleform_HeapPT_TreeBin_FindBest {
namespace Scaleform
{
typedef unsigned __int64 UPInt;
typedef unsigned char UByte;

namespace Alg
{
UByte UpperBit(UPInt val);
UByte LowerBit(UPInt val);
}

namespace HeapPT
{
class HeapSegment;

struct BinLNode
{
    BinLNode* pPrev;
    BinLNode* pNext;
    HeapSegment* pSegment;
    UPInt ShortSize;
};

struct BinTNode : BinLNode
{
    UPInt Size;
    BinTNode* Parent;
    BinTNode* Child[2];
    UPInt Index;
};

struct TreeBin
{
    enum { BinSizeShift = 6, NumTreeBins = 64, SizeBits = 64 };

    static UPInt ComputeTreeIndex(UPInt size)
    {
        UPInt pageCount = size >> BinSizeShift;
        if (pageCount == 0)
            return 0;
        if (pageCount > ~UPInt(0))
            return NumTreeBins - 1;
        UPInt k = Alg::UpperBit(pageCount);
        return (k << 1) + ((size >> (k + (BinSizeShift - 1))) & 1);
    }

    static UPInt ShiftForTreeIndex(UPInt i)
    {
        return (i >= NumTreeBins - 1) ? 0 : ((SizeBits - 1) - ((i >> 1) + BinSizeShift - 2));
    }

    BinTNode* FindBest(UPInt size);

    UPInt Mask;
    BinTNode* Roots[NumTreeBins];
};

// src: PC_PDB_2019 0x1422f2350
BinTNode* TreeBin::FindBest(UPInt size)
{
    BinTNode* best = 0;
    UPInt rsize = UPInt(0) - size;
    UPInt index = ComputeTreeIndex(size);
    BinTNode* t = Roots[index];
    if (t)
    {
        BinTNode* rst = 0;
        UPInt sizeBits = size << ShiftForTreeIndex(index);
        for (;;)
        {
            UPInt trem = t->Size - size;
            if (trem < rsize)
            {
                best = t;
                if ((rsize = trem) == 0)
                    break;
            }
            BinTNode* rt = t->Child[1];
            t = t->Child[(sizeBits >> (SizeBits - 1)) & 1];
            if (rt != 0 && rt != t)
                rst = rt;
            if (t == 0)
            {
                t = rst;
                break;
            }
            sizeBits <<= 1;
        }
    }
    if (t == 0 && best == 0)
    {
        UPInt bit = UPInt(1) << (index + 1);
        UPInt leftBits = (bit | (UPInt(0) - bit)) & Mask;
        if (leftBits != 0)
            t = Roots[Alg::LowerBit(leftBits)];
    }
    while (t)
    {
        UPInt trem = t->Size - size;
        if (trem < rsize)
        {
            rsize = trem;
            best = t;
        }
        t = t->Child[t->Child[0] == 0];
    }
    return best;
}
}
}
}   // namespace ns_Scaleform_HeapPT_TreeBin_FindBest

// @f4 0x1422f24a0  Scaleform/kernel/heappt/HeapPT_FreeBin.cpp:433
namespace ns_Scaleform_HeapPT_TreeBin_FindExactSize {
namespace Scaleform {
namespace HeapPT {

struct BinLNode;

struct BinTNode {
    BinLNode* base;
    uint64_t pad18;
    uint64_t pad20;
    uint64_t pad28;
    uint64_t Size;
    BinTNode* Parent;
    BinTNode* Child[2];
    uint64_t Index;
};

struct TreeBin {
    uint64_t Mask;
    BinTNode* Roots[64];
    BinTNode const* FindExactSize(uint64_t size) const;
};

}
}

extern "C" uint8_t Scaleform_Alg_UpperBit(uint64_t value);

// src: PC_PDB_2019 0x1422f24a0
Scaleform::HeapPT::BinTNode const* Scaleform::HeapPT::TreeBin::FindExactSize(uint64_t size) const
{
    uint64_t index = size >> 6;
    uint64_t shift = 0;

    if (index == 0) {
        index = shift;
    } else if (index > 0xFFFFFFFFFFFFFFFFull) {
        index = 0x3f;
    } else {
        uint64_t highBit = Scaleform_Alg_UpperBit(index);
        uint64_t bit = (size >> (highBit + 5)) & 1;
        index = bit + highBit * 2;
    }

    BinTNode const* node = Roots[index];

    if (index < 0x3f)
        shift = 0x3b - (index >> 1);

    uint64_t key = size << shift;

    while (node != nullptr && node->Size != size) {
        node = node->Child[key >> 63];
        key += key;
    }

    return node;
}
}   // namespace ns_Scaleform_HeapPT_TreeBin_FindExactSize

// @f4 0x1422f2540  Scaleform/kernel/heappt/HeapPT_FreeBin.cpp:50
uint64_t Scaleform_HeapPT_ListBin_GetAlignedPtr(int64_t start,uint64_t alignMask)
{
  uint64_t value1;
  uint64_t value2;

  value2 = start + alignMask & ~alignMask;
  for (value1 = value2 - start; (value1 != 0 && (value1 < 0x20)); value1 = value1 + alignMask + 1) {
    value2 = value2 + alignMask + 1;
  }
  return value2;
}

// @f4 0x1422f2570  Scaleform/kernel/heappt/HeapPT_FreeBin.h:159
struct BitField {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t count;
    uint32_t unk1c;
    uint64_t extra;
};

uint64_t Scaleform_HeapPT_FreeBin_GetBytes(BitField* field, uint64_t shift)
{
    uint64_t value = field->count;
    if (value >= 0x41)
        value = field->extra;
    return value << shift;
}

// @f4 0x1422f2590  Scaleform/kernel/heappt/HeapPT_FreeBin.h:147
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct Node
{
    uint8_t unknown000[0x18];
    uint32_t unknown018;
    uint8_t unknown01c[4];
    uint64_t unknown020;
};

uint64_t Scaleform_HeapPT_FreeBin_GetSize(const void* node)
{
    const Node* bin = static_cast<const Node*>(node);
    uint64_t size = bin->unknown018;
    if (size < 0x41)
        return size;
    return bin->unknown020;
}

// @f4 0x1422f25a0  Scaleform/kernel/sf_alg.h:771
namespace ns_Scaleform_Alg_LowerBit {
extern "C" const unsigned char Scaleform_Alg_LowerBitTable[256];

// src: PC_PDB_2019 0x1422f25a0
namespace Scaleform
{
namespace Alg
{
unsigned char LowerBit(unsigned __int64 val)
{
    if (val & 0xffffffffULL)
    {
        if (val & 0xffffULL)
        {
            if (val & 0xffULL)
                return Scaleform_Alg_LowerBitTable[val & 0xff];
            return Scaleform_Alg_LowerBitTable[(val >> 8) & 0xff] + 8;
        }
        return (val & 0xff0000ULL) ? (Scaleform_Alg_LowerBitTable[(val >> 16) & 0xff] + 16) : (Scaleform_Alg_LowerBitTable[(val >> 24) & 0xff] + 24);
    }
    if (val & 0xffff00000000ULL)
    {
        return (val & 0xff00000000ULL) ? (Scaleform_Alg_LowerBitTable[(val >> 32) & 0xff] + 32) : (Scaleform_Alg_LowerBitTable[(val >> 40) & 0xff] + 40);
    }
    return (val & 0xff000000000000ULL) ? (Scaleform_Alg_LowerBitTable[(val >> 48) & 0xff] + 48) : (Scaleform_Alg_LowerBitTable[val >> 56] + 56);
}
}
}
}   // namespace ns_Scaleform_Alg_LowerBit

// @f4 0x1422f2670  Scaleform/kernel/heappt/HeapPT_FreeBin.cpp:667
namespace ns_Scaleform_HeapPT_FreeBin_Merge {
// src: PC_PDB_2019 0x1422f2670
namespace Scaleform {
namespace Heap {
struct HeapSegment;
}
namespace HeapPT {

typedef unsigned char UByte;
typedef unsigned __int64 UPInt;
typedef unsigned long UPIntHalf;

struct BinLNode
{
    BinLNode* pPrev;
    BinLNode* pNext;
    Heap::HeapSegment* pSegment;
    UPIntHalf ShortSize;
    UPIntHalf Filler;
};

class FreeBin
{
public:
    enum { BinSize = 8 * sizeof(UPInt) };

    static UPInt GetSize(const void* node)
    {
        UPInt size = ((const BinLNode*)node)->ShortSize;
        if (size < BinSize + 1) return size;
        return *(const UPInt*)((const UByte*)node + sizeof(BinLNode));
    }

    static void SetSize(UByte* node, UPInt blocks, UPInt shift)
    {
        UPInt bytes = blocks << shift;
        BinLNode* listNode = (BinLNode*)node;
        if (blocks < BinSize + 1)
        {
            listNode->ShortSize = *(UPIntHalf*)(node + bytes - sizeof(UPIntHalf)) = UPIntHalf(blocks);
        }
        else
        {
            listNode->ShortSize = *(UPIntHalf*)(node + bytes - sizeof(UPIntHalf)) = UPIntHalf(BinSize + 1);
            *(UPInt*)(node + sizeof(BinLNode)) = *(UPInt*)(node + bytes - 2 * sizeof(UPInt)) = blocks;
        }
    }

    static BinLNode* getPrevAdjacent(UByte* node, UPInt shift)
    {
        UPInt size = *(((const UPIntHalf*)node) - 1);
        if (size >= BinSize + 1)
            size = *(((const UPInt*)node) - 2);
        return (BinLNode*)(node - (size << shift));
    }

    static BinLNode* getNextAdjacent(UByte* node, UPInt shift)
    {
        return (BinLNode*)(node + (GetSize(node) << shift));
    }

    void Pull(UByte* node);
    void Push(UByte* node);

    void Merge(UByte* node, UPInt shift, bool left, bool right);
};

void FreeBin::Merge(UByte* node, UPInt shift, bool left, bool right)
{
    UPInt mergeSize = GetSize(node);
    BinLNode* mergeNode = (BinLNode*)node;
    if (left)
    {
        mergeNode = getPrevAdjacent(node, shift);
        mergeSize += GetSize(mergeNode);
        Pull((UByte*)mergeNode);
    }
    if (right)
    {
        BinLNode* nextAdjacent = getNextAdjacent(node, shift);
        mergeSize += GetSize(nextAdjacent);
        Pull((UByte*)nextAdjacent);
    }
    SetSize((UByte*)mergeNode, mergeSize, shift);
    Push((UByte*)mergeNode);
}

}
}
}   // namespace ns_Scaleform_HeapPT_FreeBin_Merge

// @f4 0x1422f2770  Scaleform/kernel/heappt/HeapPT_FreeBin.cpp:529
namespace ns_Scaleform_HeapPT_FreeBin_Pull {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapPT/HeapPT_FreeBin.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1422f2770
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned long       UInt32;
}
namespace Scaleform {
template<class T>
struct ListNode
{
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
namespace HeapPT {
using namespace Heap;
struct BinLNode
{
    BinLNode*       pPrev;
    BinLNode*       pNext;
    HeapSegment*    pSegment;
    UPIntHalf       ShortSize;
};
struct BinTNode : BinLNode
{
};
struct ListBin
{
    enum { BinSize = 8*sizeof(UPInt) };
    void        PullNode(UPInt idx, BinLNode* node);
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
    void        PullNode(BinTNode* node);
    UPInt       Mask;
    BinTNode*   Roots[BinSize];
};
class FreeBin
{
public:
    enum { BinSize = ListBin::BinSize };
    inline static
    UPInt GetSize(const void* node)
    {
        UPInt size = ((const BinLNode*)node)->ShortSize;
        if (size < BinSize+1)
        {
            return size;
        }
        return *(const UPInt*)((const UByte*)node + sizeof(BinLNode));
    }
    void    Pull(UByte* node);
private:
    ListBin ListBin1;
    ListBin ListBin2;
    TreeBin TreeBin1;
    UPInt   FreeBlocks;
};
}}
namespace Scaleform { namespace HeapPT {
inline void ListBin::PullNode(UPInt idx, BinLNode* node)
{
    BinLNode* root = Roots[idx];
    if (node != root)
    {
        node->pPrev->pNext = node->pNext;
        node->pNext->pPrev = node->pPrev;
        return;
    }
    if (root != root->pNext)
    {
        Roots[idx] = root->pNext;
        node->pPrev->pNext = node->pNext;
        node->pNext->pPrev = node->pPrev;
        return;
    }
    Roots[idx] = 0;
    Mask &= ~(UPInt(1) << idx);
}
void FreeBin::Pull(UByte* node)
{
    UPInt blocks = GetSize(node);
    FreeBlocks -= blocks;
    if (blocks <= 1*BinSize)
    {
        ListBin1.PullNode(blocks-1, (BinLNode*)node);
        return;
    }
    if (blocks <= 2*BinSize)
    {
        ListBin2.PullNode(blocks-BinSize-1, (BinLNode*)node);
        return;
    }
    TreeBin1.PullNode((BinTNode*)node);
}
}}
}   // namespace ns_Scaleform_HeapPT_FreeBin_Pull

// @f4 0x1422f2840  Scaleform/kernel/heappt/HeapPT_FreeBin.cpp:578
namespace ns_Scaleform_HeapPT_FreeBin_PullBest {
// src: PC_PDB_2019 0x1422f2840
// unsigned char* Scaleform::HeapPT::FreeBin::PullBest(unsigned __int64 blocks, unsigned __int64 shift, unsigned __int64 alignMask)
// Original source file: Scaleform/Kernel/HeapPT/HeapPT_FreeBin.cpp

namespace Scaleform
{
	typedef unsigned __int64 UPInt;
	typedef unsigned int UInt32;
	typedef unsigned char UByte;

	namespace HeapPT
	{
		struct BinLNode
		{
			BinLNode* pPrev;     // 00
			BinLNode* pNext;     // 08
			void* pSegment;      // 10
			UInt32 ShortSize;    // 18
			UInt32 Filler;       // 1C
			UPInt Size;          // 20
		};

		struct BinTNode : BinLNode
		{
		};

		class ListBin
		{
		public:
			BinLNode* PullBest(UPInt idx, UPInt blocks, UPInt shift, UPInt alignMask);

			UByte pad[0x208];
		};

		class TreeBin
		{
		public:
			BinTNode* FindBest(UPInt blocks);
			void PullNode(BinTNode* node);

			UByte pad[0x208];
		};

		class FreeBin
		{
		public:
			enum { BinSize = 64, MinBlockSize = 32 };

			static UPInt GetSize(const BinLNode* node)
			{
				UPInt size = node->ShortSize;
				return (size < BinSize + 1) ? size : node->Size;
			}

			UByte* PullBest(UPInt blocks, UPInt shift, UPInt alignMask);

			ListBin ListBin1;    // 000
			ListBin ListBin2;    // 208
			TreeBin TreeBin1;    // 410
			UPInt FreeBlocks;    // 618
		};
	}
}

Scaleform::UByte* Scaleform::HeapPT::FreeBin::PullBest(UPInt blocks, UPInt shift, UPInt alignMask)
{
	if (blocks <= 2 * BinSize)
	{
		BinLNode* node;
		UPInt idx;
		if (blocks <= BinSize)
		{
			node = ListBin1.PullBest(blocks - 1, blocks, shift, alignMask);
			if (node)
			{
				FreeBlocks -= node->ShortSize;
				return (UByte*)node;
			}
			idx = 0;
		}
		else
		{
			idx = blocks - BinSize - 1;
		}
		node = ListBin2.PullBest(idx, blocks, shift, alignMask);
		if (node)
		{
			FreeBlocks -= node->Size;
			return (UByte*)node;
		}
	}

	BinTNode* node = TreeBin1.FindBest(blocks);
	BinTNode* first = node;
	while (node)
	{
		do
		{
			UByte* start = (UByte*)node;
			UPInt bytes = blocks << shift;
			UByte* aligned = (UByte*)(((UPInt)start + alignMask) & ~alignMask);
			UPInt head = aligned - start;
			while (head && head < MinBlockSize)
			{
				aligned += alignMask + 1;
				head += alignMask + 1;
			}
			if (aligned + bytes <= start + (GetSize(node) << shift))
			{
				TreeBin1.PullNode(node);
				FreeBlocks -= node->Size;
				return start;
			}
			node = (BinTNode*)node->pNext;
		}
		while (node != first);
		first = node = TreeBin1.FindBest(node->Size + 1);
	}
	return 0;
}
}   // namespace ns_Scaleform_HeapPT_FreeBin_PullBest

// @f4 0x1422f29c0  Scaleform/kernel/heappt/HeapPT_FreeBin.cpp:548
namespace ns_Scaleform_HeapPT_FreeBin_PullBest_2 {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapPT/HeapPT_FreeBin.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: __forceinline is the library's own SF_INLINE (Kernel/SF_Types.h:388) on PullBest (kernel/heappt/heappt_freebin.cpp:112).
// src: PC_PDB_2019 0x1422f29c0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned long       UInt32;
}
namespace Scaleform {
template<class T>
struct ListNode
{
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
namespace HeapPT {
using namespace Heap;
struct BinLNode
{
    BinLNode*       pPrev;
    BinLNode*       pNext;
    HeapSegment*    pSegment;
    UPIntHalf       ShortSize;
};
struct BinTNode : BinLNode
{
    UPInt           Size;
};
struct ListBin
{
    enum { BinSize = 8*sizeof(UPInt) };
    void        PullNode(UPInt idx, BinLNode* node);
    BinLNode*   PullBest(UPInt idx);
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
    void        PullNode(BinTNode* node);
    BinTNode*   FindBest(UPInt size);
    BinTNode*   PullBest(UPInt size);
    UPInt       Mask;
    BinTNode*   Roots[BinSize];
};
class FreeBin
{
public:
    enum { BinSize = ListBin::BinSize };
    UByte*  PullBest(UPInt blocks);
private:
    ListBin ListBin1;
    ListBin ListBin2;
    TreeBin TreeBin1;
    UPInt   FreeBlocks;
};
}}
namespace Scaleform { namespace Alg {
inline UByte LowerBit(UPInt val);
}}
namespace Scaleform { namespace HeapPT {
inline void ListBin::PullNode(UPInt idx, BinLNode* node)
{
    BinLNode* root = Roots[idx];
    if (node != root)
    {
        node->pPrev->pNext = node->pNext;
        node->pNext->pPrev = node->pPrev;
        return;
    }
    if (root != root->pNext)
    {
        Roots[idx] = root->pNext;
        node->pPrev->pNext = node->pNext;
        node->pNext->pPrev = node->pPrev;
        return;
    }
    Roots[idx] = 0;
    Mask &= ~(UPInt(1) << idx);
}
__forceinline BinLNode* ListBin::PullBest(UPInt idx)
{
    BinLNode* best = 0;
    UPInt bits = Mask >> idx;
    if (bits)
    {
        UPInt i = idx + Alg::LowerBit(bits);
        best = Roots[i];
        PullNode(i, best);
    }
    return best;
}
inline BinTNode* TreeBin::PullBest(UPInt size)
{
    BinTNode* best = FindBest(size);
    if (best)
    {
        best = (BinTNode*)best->pNext;
        PullNode(best);
    }
    return best;
}
UByte* FreeBin::PullBest(UPInt blocks)
{
    BinLNode* best = 0;
    if (blocks <= 2*BinSize)
    {
        if (blocks <= 1*BinSize &&
           (best = ListBin1.PullBest(blocks-1)) != 0)
        {
            FreeBlocks -= UPInt(best->ShortSize);
            return (UByte*)best;
        }
        UPInt idx = (blocks <= BinSize) ? 0 : blocks-BinSize-1;
        if ((best = ListBin2.PullBest(idx)) != 0)
        {
            FreeBlocks -= ((BinTNode*)best)->Size;
            return (UByte*)best;
        }
    }
    best = TreeBin1.PullBest(blocks);
    if (best)
    {
        FreeBlocks -= ((BinTNode*)best)->Size;
    }
    return (UByte*)best;
}
}}
}   // namespace ns_Scaleform_HeapPT_FreeBin_PullBest_2

// @f4 0x1422f2b80  Scaleform/kernel/heappt/HeapPT_FreeBin.cpp:147
namespace ns_Scaleform_HeapPT_ListBin_PullBest_HeapPT_FreeBin {
// src: PC_PDB_2019 0x1422f2b80 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, member and layout of the stand-in types)
namespace Scaleform
{
    // src: PDB 1.10.155 (function LowerBit)
    namespace Alg
    {
        unsigned char LowerBit(unsigned __int64 value);
    }

    namespace HeapPT
    {
        class HeapSegment;

        // src: PDB 1.10.155 (struct and members)
        struct BinLNode
        {
            BinLNode* pPrev;
            BinLNode* pNext;
            HeapSegment* pSegment;
            unsigned __int64 ShortSize;
        };

        // src: PDB 1.10.155 (struct, members Mask and Roots, PullNode, FindAligned, PullBest)
        struct ListBin
        {
            enum { BinSize = 8 * sizeof(unsigned __int64) };

            void PullNode(unsigned __int64 idx, BinLNode* node);
            BinLNode* FindAligned(BinLNode* root, unsigned __int64 blocks, unsigned __int64 shift, unsigned __int64 alignMask);
            BinLNode* PullBest(unsigned __int64 idx, unsigned __int64 blocks, unsigned __int64 shift, unsigned __int64 alignMask);

            unsigned __int64 Mask;
            BinLNode* Roots[BinSize];
        };

        // PullNode is defined here as the library's unit defines it; the compiler inlines it into PullBest, as in the game.
        void ListBin::PullNode(unsigned __int64 idx, BinLNode* node)
        {
            BinLNode* root = Roots[idx];
            if (node != root)
            {
                node->pPrev->pNext = node->pNext;
                node->pNext->pPrev = node->pPrev;
                return;
            }
            if (root != root->pNext)
            {
                Roots[idx] = root->pNext;
                node->pPrev->pNext = node->pNext;
                node->pNext->pPrev = node->pPrev;
                return;
            }
            Roots[idx] = 0;
            Mask &= ~(unsigned __int64(1) << idx);
        }

        BinLNode* ListBin::PullBest(unsigned __int64 idx, unsigned __int64 blocks, unsigned __int64 shift, unsigned __int64 alignMask)
        {
            BinLNode* best = 0;
            unsigned __int64 bits = Mask >> idx;
            if (bits)
            {
                unsigned __int64 i = idx + Alg::LowerBit(bits);
                do
                {
                    best = FindAligned(Roots[i], blocks, shift, alignMask);
                    if (best)
                    {
                        PullNode(i, best);
                        break;
                    }
                }
                while (++i < BinSize);
            }
            return best;
        }
    }
}
}   // namespace ns_Scaleform_HeapPT_ListBin_PullBest_HeapPT_FreeBin

// @f4 0x1422f2c80  Scaleform/kernel/heappt/HeapPT_FreeBin.cpp:113
namespace ns_Scaleform_HeapPT_ListBin_PullBest_HeapPT_FreeBin_2 {
// src: PC_PDB_2019 0x1422f2c80 (function name, parameter name)
// src: PDB 1.10.155 (struct, member, method names, layouts of the stand-in types)
namespace Scaleform
{
namespace Alg
{
// The index of the lowest set bit of a word; the shared map names it, the body is not needed here
unsigned char LowerBit(unsigned __int64 val);
}

namespace Heap
{
struct HeapSegment;
}

namespace HeapPT
{

// src: PDB 1.10.155 (struct, members pPrev, pNext, pSegment, ShortSize and Filler)
struct BinLNode
{
    BinLNode* pPrev;
    BinLNode* pNext;
    Heap::HeapSegment* pSegment;
    unsigned long ShortSize;
    unsigned long Filler;
};

// src: PDB 1.10.155 (struct, members Mask and Roots, PullNode, PullBest)
struct ListBin
{
    enum { BinSize = 8 * sizeof(unsigned __int64) };

    void PullNode(unsigned __int64 idx, BinLNode* node);
    BinLNode* PullBest(unsigned __int64 idx);

    unsigned __int64 Mask;
    BinLNode* Roots[BinSize];
};

// The node leaves the list of one size class; the last node of a list empties the class
void ListBin::PullNode(unsigned __int64 idx, BinLNode* node)
{
    BinLNode* head = Roots[idx];

    if (node != head)
    {
        node->pPrev->pNext = node->pNext;
        node->pNext->pPrev = node->pPrev;
        return;
    }

    if (head != head->pNext)
    {
        Roots[idx] = head->pNext;
        node->pPrev->pNext = node->pNext;
        node->pNext->pPrev = node->pPrev;
        return;
    }

    Roots[idx] = 0;
    Mask &= ~(unsigned __int64(1) << idx);
}

// The best fitting free node of the lists from idx up: the first not empty list is found straight from the mask
// src: PC_PDB_2019 0x1422f2c80 (function name)
// written after the Scaleform GFx 4.3 source
BinLNode* ListBin::PullBest(unsigned __int64 idx)
{
    BinLNode* found = 0;
    unsigned __int64 candidates = Mask >> idx;

    if (candidates)
    {
        unsigned __int64 slot = idx + Alg::LowerBit(candidates);
        found = Roots[slot];
        PullNode(slot, found);
    }

    return found;
}
}
}
}   // namespace ns_Scaleform_HeapPT_ListBin_PullBest_HeapPT_FreeBin_2

// @f4 0x1422f2d20  Scaleform/kernel/heappt/HeapPT_FreeBin.cpp:420
namespace ns_Scaleform_HeapPT_TreeBin_PullBest {
// Scaleform_HeapPT_TreeBin_PullBest: TreeBin::PullBest — pull the best fitting node from the bin.
extern "C"
{
    struct BinTNode;
    BinTNode* Scaleform_HeapPT_TreeBin_FindBest(void* bin, unsigned __int64 size);
    void Scaleform_HeapPT_TreeBin_PullNode(void* bin, BinTNode* node);
}

struct BinTNode
{
    void* unk00;
    void* unk08;
};

struct PullBinResult
{
    BinTNode* m_node;
};

PullBinResult Scaleform_HeapPT_TreeBin_PullBest(void* self, unsigned __int64 size)
{
    PullBinResult result;
    BinTNode* found = Scaleform_HeapPT_TreeBin_FindBest(self, size);
    result.m_node = found;
    if (found != 0)
    {
        BinTNode* node = (BinTNode*)found->unk08;
        Scaleform_HeapPT_TreeBin_PullNode(self, node);
        result.m_node = node;
    }
    return result;
}
}   // namespace ns_Scaleform_HeapPT_TreeBin_PullBest

// @f4 0x1422f2dc0  Scaleform/kernel/heappt/HeapPT_FreeBin.cpp:273
namespace ns_Scaleform_HeapPT_TreeBin_PullNode {
namespace Scaleform { namespace HeapPT {

struct BinLNode {
	BinLNode* pNext;
	BinLNode* pPrev;
	void* pad[2];
};

struct BinTNode : BinLNode {
	unsigned __int64 Size;
	BinTNode* Parent;
	BinTNode* Child[2];
	unsigned __int64 Index;
};

struct TreeBin {
	void PullNode(BinTNode* node);
	unsigned __int64 Mask;
	BinTNode* Roots[64];
};

// src: PC_PDB_2019 0x1422f2dc0
void TreeBin::PullNode(BinTNode* node)
{
	BinTNode* parent = node->Parent;
	BinTNode* r;
	if (node->pNext != node) {
		r = (BinTNode*)node->pNext;
		BinLNode* prev = node->pPrev;
		prev->pNext = r;
		r->pPrev = prev;
	} else {
		BinTNode** rp;
		if (((r = *(rp = &node->Child[1])) != 0) || ((r = *(rp = &node->Child[0])) != 0)) {
			BinTNode** cp;
			while ((*(cp = &r->Child[1]) != 0) || (*(cp = &r->Child[0]) != 0)) {
				rp = cp;
				r = *rp;
			}
			*rp = 0;
		}
	}
	if (parent) {
		BinTNode** root = &Roots[node->Index];
		if (node == *root) {
			*root = r;
			if (!r) {
				Mask &= ~(1ULL << node->Index);
				return;
			}
		} else {
			parent->Child[parent->Child[0] != node] = r;
		}
		if (r) {
			r->Parent = parent;
			BinTNode* c0 = node->Child[0];
			if (c0) {
				r->Child[0] = c0;
				c0->Parent = r;
			}
			BinTNode* c1 = node->Child[1];
			if (c1) {
				r->Child[1] = c1;
				c1->Parent = r;
			}
		}
	}
}

}}
}   // namespace ns_Scaleform_HeapPT_TreeBin_PullNode

// @f4 0x1422f2ea0  Scaleform/kernel/heappt/HeapPT_FreeBin.cpp:510
namespace ns_Scaleform_HeapPT_FreeBin_Push {
namespace Scaleform { namespace HeapPT {
struct BinLNode {
    BinLNode* pNext;      // 00
    BinLNode* pPrev;      // 08
    uint64_t unk10;
    uint32_t ShortSize;   // 18
    uint32_t unk1c;
    size_t Size;          // 20
};
struct BinTNode;
struct ListBin {
    void PushNode(BinLNode* node, size_t idx) {
        BinLNode* root = Roots[idx];
        if (root) {
            node->pNext = root;
            node->pPrev = root->pPrev;
            root->pPrev->pNext = node;
            root->pPrev = node;
        } else {
            node->pNext = node->pPrev = node;
        }
        Roots[idx] = node;
        Mask |= size_t(1) << idx;
    }
    size_t Mask;            // 00
    BinLNode* Roots[64];    // 08
};
struct TreeBin {
    void PushNode(BinTNode* node);
    uint8_t data[0x208];
};
class FreeBin {
public:
    static size_t GetSize(const uint8_t* node) {
        size_t size = reinterpret_cast<const BinLNode*>(node)->ShortSize;
        if (size >= 65)
            size = reinterpret_cast<const BinLNode*>(node)->Size;
        return size;
    }
    void Push(uint8_t* node);
    ListBin ListBin1;     // 000
    ListBin ListBin2;     // 208
    TreeBin TreeBin1;     // 410
    size_t FreeBlocks;    // 618
};
}}

// src: PC_PDB_2019 0x1422f2ea0
void Scaleform::HeapPT::FreeBin::Push(uint8_t* node) {
    size_t size = GetSize(node);
    FreeBlocks += size;
    if (size <= 64) {
        ListBin1.PushNode(reinterpret_cast<BinLNode*>(node), size - 1);
        return;
    }
    if (size <= 128) {
        ListBin2.PushNode(reinterpret_cast<BinLNode*>(node), size - 65);
        return;
    }
    TreeBin1.PushNode(reinterpret_cast<BinTNode*>(node));
}
}   // namespace ns_Scaleform_HeapPT_FreeBin_Push

// @f4 0x1422f2f60  Scaleform/kernel/heappt/HeapPT_FreeBin.cpp:73
namespace ns_Scaleform_HeapPT_ListBin_PushNode {
struct BinLNode
{
    BinLNode* prev;
    BinLNode* next;
};

struct ListBin
{
    uint64_t bitmask;
    BinLNode* buckets[1];
    void PushNode(uint64_t index, BinLNode* node);
};

void ListBin::PushNode(uint64_t idx, BinLNode* node)
{
    BinLNode* existing = buckets[idx];

    if (existing != 0)
    {
        node->prev = existing;
        node->next = existing->next;
        existing->next->prev = node;
        existing->next = node;
    }
    else
    {
        node->next = node;
        node->prev = node;
    }

    buckets[idx] = node;
    bitmask |= (uint64_t)1 << idx;
}
}   // namespace ns_Scaleform_HeapPT_ListBin_PushNode

// @f4 0x1422f2fa0  Scaleform/kernel/heappt/HeapPT_FreeBin.cpp:216
namespace ns_Scaleform_HeapPT_TreeBin_PushNode {
namespace Scaleform
{
	namespace Alg
	{
		unsigned char UpperBit(unsigned __int64 val);
	}

	namespace HeapPT
	{
		struct BinLNode
		{
			BinLNode* pNext;
			BinLNode* pPrev;
			unsigned __int64 unk10;
			unsigned __int64 unk18;
		};

		struct BinTNode : BinLNode
		{
			unsigned __int64 Size;
			BinTNode* Parent;
			BinTNode* Child[2];
			unsigned __int64 Index;
		};

		struct TreeBin
		{
			unsigned __int64 Mask;
			BinTNode* Roots[64];

			void PushNode(BinTNode* node);
		};

		static unsigned __int64 ComputeTreeIndex(unsigned __int64 size)
		{
			unsigned __int64 x = size >> 6;
			if (x == 0)
			{
				return 0;
			}
			if (x > (unsigned __int64)-1)
			{
				return 63;
			}
			unsigned __int64 i = Alg::UpperBit(x);
			return (i << 1) + ((size >> (i + 5)) & 1);
		}

		static unsigned __int64 LeftShiftForTreeIndex(unsigned __int64 index)
		{
			if (index >= 63)
			{
				return 0;
			}
			return 59 - (index >> 1);
		}

		// src: PC_PDB_2019 0x1422f2fa0
		void TreeBin::PushNode(BinTNode* node)
		{
			unsigned __int64 size = node->Size;
			unsigned __int64 index = ComputeTreeIndex(size);
			node->Index = index;
			node->Child[1] = 0;
			node->Child[0] = 0;
			BinTNode** root = &Roots[index];
			if (!(Mask & ((unsigned __int64)1 << index)))
			{
				Mask |= (unsigned __int64)1 << index;
				*root = node;
				node->Parent = (BinTNode*)root;
				node->pNext = node;
				node->pPrev = node;
			}
			else
			{
				BinTNode* t = *root;
				unsigned __int64 sizeBits = size << LeftShiftForTreeIndex(index);
				for (;;)
				{
					if (t->Size != size)
					{
						BinTNode** c = &t->Child[(sizeBits >> 63) & 1];
						sizeBits <<= 1;
						if (*c)
						{
							t = *c;
						}
						else
						{
							*c = node;
							node->Parent = t;
							node->pNext = node;
							node->pPrev = node;
							break;
						}
					}
					else
					{
						BinLNode* f = t->pPrev;
						f->pNext = node;
						t->pPrev = node;
						node->pPrev = f;
						node->pNext = t;
						node->Parent = 0;
						break;
					}
				}
			}
		}
	}
}
}   // namespace ns_Scaleform_HeapPT_TreeBin_PushNode

// @f4 0x1422f30e0  Scaleform/kernel/heappt/HeapPT_FreeBin.cpp:456
namespace ns_Scaleform_HeapPT_FreeBin_Reset {
struct FreeBin;

struct FreeBin
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x1ff];
    void* m208; // +0x208
    unsigned char m210; // +0x210
    uint8_t pad211[0x1ff];
    void* m410; // +0x410
    unsigned char m418; // +0x418
    uint8_t pad419[0x1ff];
    void* m618; // +0x618
    void Reset();
};

void memset_2(void*, int, int);

void FreeBin::Reset()
{
    m0 = 0;
    memset_2(&m8, 0, 0x200);
    m208 = 0;
    memset_2(&m210, 0, 0x200);
    m410 = 0;
    memset_2(&m418, 0, 0x200);
    m618 = 0;
}
}   // namespace ns_Scaleform_HeapPT_FreeBin_Reset

// @f4 0x1422f31f0  Scaleform/kernel/heappt/HeapPT_FreeBin.cpp:778
namespace ns_Scaleform_HeapPT_FreeBin_VisitMem {
namespace Scaleform {

namespace Heap {
class SegVisitor;
class MemVisitor
{
public:
    enum Category { Category_Heap };
    virtual void v0();
    virtual void Visit(const SegVisitor* seg, unsigned __int64 start, unsigned __int64 size, Category cat);
};
}

namespace HeapPT {

struct BinLNode
{
    char pad00[8];
    BinLNode* pNext;                    // 0x08
    const Heap::SegVisitor* pSegment;   // 0x10
    uint32_t Size;                      // 0x18
    uint32_t pad1c;
    unsigned __int64 BigSize;           // 0x20
};

struct BinTNode;

struct ListBin
{
    unsigned __int64 Mask;
    BinLNode* Roots[64];
};

struct TreeBin
{
    unsigned __int64 Mask;
    BinTNode* Roots[64];
};

class FreeBin
{
public:
    void VisitMem(Heap::MemVisitor* visitor, unsigned __int64 shift, Heap::MemVisitor::Category cat) const;
private:
    void visitTree(const BinTNode* root, Heap::MemVisitor* visitor, unsigned __int64 shift, Heap::MemVisitor::Category cat) const;

    ListBin ListBin1;
    ListBin ListBin2;
    TreeBin TreeBin1;
    unsigned __int64 FreeBlocks;
};

// src: PC_PDB_2019 0x1422f31f0
void FreeBin::VisitMem(Heap::MemVisitor* visitor, unsigned __int64 shift, Heap::MemVisitor::Category cat) const
{
    for (unsigned i = 0; i < 64; ++i)
    {
        const BinLNode* root = ListBin1.Roots[i];
        const BinLNode* node = root;
        if (node)
        {
            do
            {
                visitor->Visit(node->pSegment, (unsigned __int64)node, (unsigned __int64)node->Size << shift, cat);
                node = node->pNext;
            } while (node != root);
        }
        root = ListBin2.Roots[i];
        node = root;
        if (node)
        {
            do
            {
                unsigned __int64 size = node->Size;
                if (size >= 0x41)
                    size = node->BigSize;
                visitor->Visit(node->pSegment, (unsigned __int64)node, size << shift, cat);
                node = node->pNext;
            } while (node != root);
        }
        visitTree(TreeBin1.Roots[i], visitor, shift, cat);
    }
}

}
}
}   // namespace ns_Scaleform_HeapPT_FreeBin_VisitMem

// @f4 0x1422f32f0  Scaleform/kernel/heappt/HeapPT_FreeBin.cpp:730
namespace ns_Scaleform_HeapPT_FreeBin_VisitUnused {
// src: PC_PDB_2019 (Scaleform HeapPT free bins)
namespace Scaleform {

typedef unsigned __int64 UPInt;

enum { Heap_PageShift = 12, Heap_PageSize = 1 << Heap_PageShift, Heap_PageMask = Heap_PageSize - 1 };

class MemoryHeap;

namespace Heap {
class SegVisitor
{
public:
    virtual ~SegVisitor() {}
    virtual void Visit(unsigned cat, MemoryHeap* heap, UPInt addr, UPInt size) = 0;
};
}

template<class T> struct ListNode
{
    T* pPrev;
    T* pNext;
};

namespace HeapPT {

struct HeapSegment
{
    char Header[0x28];
    MemoryHeap* pHeap;          // 28
};

struct BinLNode : public ListNode<BinLNode>
{
    HeapSegment* pSegment;      // 10
    unsigned ShortSize;         // 18
    unsigned Filler;            // 1C
    UPInt Size;                 // 20
};

struct BinTNode;

struct ListBin
{
    UPInt Mask;
    BinLNode* Roots[64];
};

struct TreeBin
{
    UPInt Mask;
    BinTNode* Roots[64];
};

class FreeBin
{
public:
    enum { BinSize = 64 };

    static UPInt GetSize(const void* node)
    {
        UPInt size = ((const BinLNode*)node)->ShortSize;
        if (size >= BinSize + 1)
            size = ((const BinLNode*)node)->Size;
        return size;
    }

    void VisitUnused(Heap::SegVisitor* visitor, UPInt shift, unsigned cat) const;

private:
    void visitUnusedNode(const BinLNode* root, Heap::SegVisitor* visitor, UPInt shift, unsigned cat) const
    {
        const BinLNode* node = root;
        if (node && (GetSize(node) << shift) >= Heap_PageSize)
        {
            do
            {
                UPInt start = (UPInt(node) + Heap_PageMask) & ~UPInt(Heap_PageMask);
                UPInt end   = (UPInt(node) + (GetSize(node) << shift)) & ~UPInt(Heap_PageMask);
                if (start + Heap_PageSize <= end)
                    visitor->Visit(cat, node->pSegment->pHeap, start, end - start);
                node = node->pNext;
            }
            while (node != root);
        }
    }

    void visitUnusedInTree(const BinTNode* root, Heap::SegVisitor* visitor, UPInt shift, unsigned cat) const;

    ListBin ListBin1;
    ListBin ListBin2;
    TreeBin TreeBin1;
    UPInt FreeBlocks;
};

// src: PC_PDB_2019 0x1422f32f0
void FreeBin::VisitUnused(Heap::SegVisitor* visitor, UPInt shift, unsigned cat) const
{
    for (UPInt i = 0; i < BinSize; ++i)
    {
        visitUnusedNode(ListBin1.Roots[i], visitor, shift, cat);
        visitUnusedNode(ListBin2.Roots[i], visitor, shift, cat);
        visitUnusedInTree(TreeBin1.Roots[i], visitor, shift, cat);
    }
}

}
}
}   // namespace ns_Scaleform_HeapPT_FreeBin_VisitUnused

// @f4 0x1422f3500  Scaleform/kernel/heappt/HeapPT_FreeBin.cpp:759
namespace ns_Scaleform_HeapPT_FreeBin_visitTree {
namespace Scaleform {

namespace Heap {
struct HeapSegment;
class MemVisitor {
public:
    enum Category {
        Cat_General = 0
    };
    virtual ~MemVisitor() {}
    virtual void Visit(const HeapSegment* seg, size_t ptr, size_t size, Category cat) = 0;
};
} // namespace Heap

namespace HeapPT {

struct BinLNode {
    BinLNode* pPrev;
    BinLNode* pNext;
    Heap::HeapSegment* pSegment;
    size_t ShortSize;
};

struct BinTNode : public BinLNode {
    size_t Size;
    BinTNode* Parent;
    BinTNode* Child[2];
    size_t Index;
};

class FreeBin {
    uint8_t data[1568];

    // src: PC_PDB_2019 0x1422f3500
    void visitTree(
        const BinTNode* root,
        Heap::MemVisitor* visitor,
        unsigned __int64 shift,
        Heap::MemVisitor::Category cat) const;
};

void FreeBin::visitTree(
    const BinTNode* root,
    Heap::MemVisitor* visitor,
    unsigned __int64 shift,
    Heap::MemVisitor::Category cat) const {
    if (root) {
        visitTree(root->Child[0], visitor, shift, cat);
        const BinTNode* node = root;
        do {
            visitor->Visit(node->pSegment, reinterpret_cast<size_t>(node), node->Size << shift, cat);
            node = static_cast<const BinTNode*>(node->pNext);
        } while (node != root);
        visitTree(root->Child[1], visitor, shift, cat);
    }
}

} // namespace HeapPT
} // namespace Scaleform
}   // namespace ns_Scaleform_HeapPT_FreeBin_visitTree

// @f4 0x1422f35a0  Scaleform/kernel/heappt/HeapPT_FreeBin.cpp:713
namespace ns_Scaleform_HeapPT_FreeBin_visitUnusedInTree {
namespace Scaleform { namespace Heap {
class SegVisitor
{
public:
    virtual void v00();
    virtual void Visit(unsigned int cat, void* pSeg, unsigned long long addr, unsigned long long size);
};
}
namespace HeapPT {
struct BinSeg { char unk00[0x28]; void* pData; };
struct BinLNode
{
    BinLNode* pPrev;
    BinLNode* pNext;
    BinSeg* pSegment;
    unsigned int sizeSmall;
};
struct BinTNode : BinLNode
{
    unsigned long long Size;
    BinTNode* Parent;
    BinTNode* Child[2];
    unsigned long long Index;
};
class FreeBin
{
public:
    char unk00[0x610];
    void visitUnusedInTree(const BinTNode* root, Heap::SegVisitor* visitor, unsigned long long shift, unsigned int cat) const;
};
// src: PC_PDB_2019 0x1422f35a0
void FreeBin::visitUnusedInTree(const BinTNode* root, Heap::SegVisitor* visitor, unsigned long long shift, unsigned int cat) const
{
    while (root)
    {
        visitUnusedInTree(root->Child[0], visitor, shift, cat);
        const BinLNode* n = root;
        do
        {
            unsigned long long start = ((unsigned long long)n + 0xfff) & ~0xfffULL;
            unsigned long long size = n->sizeSmall;
            if (size >= 0x41)
                size = ((const BinTNode*)n)->Size;
            unsigned long long end = ((size << shift) + (unsigned long long)n) & ~0xfffULL;
            if (start + 0x1000 <= end)
                visitor->Visit(cat, n->pSegment->pData, start, end - start);
            n = n->pNext;
        } while (n != root);
        root = root->Child[1];
    }
}
}}
}   // namespace ns_Scaleform_HeapPT_FreeBin_visitUnusedInTree
