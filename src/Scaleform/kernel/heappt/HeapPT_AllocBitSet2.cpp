// Functions of Scaleform/kernel/heappt/HeapPT_AllocBitSet2 in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>
#include <intrin.h>

// @f4 0x14241eb50  Scaleform/kernel/heappt/HeapPT_AllocBitSet2.cpp:26
void Scaleform_HeapPT_FreeBin_ctor(void* state);

struct Object
{
    uint64_t count;
    uint64_t mask;
    uint8_t unknown010;
};

Object* Scaleform_HeapPT_AllocBitSet2_ctor(Object* object, uint64_t count)
{
    object->count = count;
    object->mask = (uint64_t(1) << count) - 1;
    Scaleform_HeapPT_FreeBin_ctor(&object->unknown010);
    return object;
}

// @f4 0x14241eb80  Scaleform/kernel/heappt/HeapPT_AllocBitSet2.cpp:89
namespace ns_Scaleform_HeapPT_AllocBitSet2_Alloc {
// src: PDB 1.10.155
namespace Scaleform {
namespace Heap {
class MemoryHeapPT;

struct HeapSegment
{
    void* pPrev;
    void* pNext;
    unsigned __int64 SelfSize;
    unsigned long SegType;
    unsigned long Alignment;
    unsigned __int64 UseCount;
    MemoryHeapPT* pHeap;
    unsigned __int64 DataSize;
    unsigned char* pData;
};
}

namespace HeapPT {
struct BinLNode
{
    BinLNode* pPrev;
    BinLNode* pNext;
    Scaleform::Heap::HeapSegment* pSegment;
    unsigned int ShortSize;
    unsigned int Filler;
};

struct BinTNode : BinLNode
{
    unsigned __int64 Size;
};

struct FreeBin
{
    unsigned char Opaque[1568];
};

class AllocBitSet2
{
public:
    unsigned __int64 MinAlignShift;
    unsigned __int64 MinAlignMask;
    FreeBin Bin;

    void* Alloc(unsigned __int64 bytes, unsigned __int64 alignSize, Scaleform::Heap::HeapSegment** allocSeg);
};
}
}

extern "C" {
void* Scaleform_HeapPT_FreeBin_PullBest(void* pbin, unsigned __int64 size, unsigned __int64 minAlignShift, unsigned __int64 alignMask);
unsigned char* Scaleform_HeapPT_ListBin_GetAlignedPtr(void* pnode, unsigned __int64 alignMask);
void Scaleform_HeapPT_FreeBin_Push(void* pbin, void* pnode);
unsigned char Scaleform_Alg_UpperBit(unsigned __int64 size);
void Scaleform_Heap_BitSet2_MarkBusy(unsigned int* pbits, unsigned __int64 start, unsigned __int64 count, unsigned __int64 alignShift);
}

// src: PC_PDB_2019 0x14241eb80
void* Scaleform::HeapPT::AllocBitSet2::Alloc(unsigned __int64 bytes, unsigned __int64 alignSize, Scaleform::Heap::HeapSegment** allocSeg)
{
    unsigned __int64 minAlignShift = MinAlignShift;
    Scaleform::HeapPT::BinTNode* node = (Scaleform::HeapPT::BinTNode*)Scaleform_HeapPT_FreeBin_PullBest(&Bin, bytes >> minAlignShift, minAlignShift, alignSize - 1);
    if (node != nullptr)
    {
        Scaleform::Heap::HeapSegment* pSegment = node->pSegment;
        char* pData = (char*)pSegment->pData;
        unsigned char* aligned = (unsigned char*)Scaleform_HeapPT_ListBin_GetAlignedPtr(node, alignSize - 1);
        unsigned __int64 shortSize = node->ShortSize;
        unsigned __int64 headBytes = (unsigned __int64)((char*)aligned - (char*)node);
        if (shortSize >= 0x41)
            shortSize = node->Size;
        unsigned __int64 remainder = (unsigned __int64)node + (shortSize << minAlignShift) - (unsigned __int64)aligned - bytes;

        unsigned int* pbits = (unsigned int*)(pSegment + 1);
        if (headBytes != 0)
        {
            unsigned __int64 headUnits = headBytes >> minAlignShift;
            unsigned __int64 headSize = headUnits << minAlignShift;
            if (headUnits < 0x41)
            {
                *(unsigned int*)((char*)node + headSize - 4) = (unsigned int)headUnits;
                node->ShortSize = (unsigned int)headUnits;
            }
            else
            {
                *(unsigned int*)((char*)node + headSize - 4) = 0x41;
                node->ShortSize = 0x41;
                *(unsigned __int64*)((char*)node + headSize - 0x10) = headUnits;
                node->Size = headUnits;
            }
            node->pSegment = pSegment;
            Scaleform_HeapPT_FreeBin_Push(&Bin, node);

            unsigned __int64 nodeIndex = ((char*)node - pData) >> minAlignShift;
            pbits[nodeIndex >> 4] &= ~(3 << ((2 * nodeIndex) & 0x1E));
            nodeIndex += headUnits - 1;
            pbits[nodeIndex >> 4] &= ~(3 << ((2 * nodeIndex) & 0x1E));
        }
        else
        {
        }

        if (remainder >= 0x20)
        {
            unsigned __int64 tailUnits = remainder >> minAlignShift;
            unsigned __int64 tailSize = tailUnits << minAlignShift;
            Scaleform::HeapPT::BinTNode* newNode = (Scaleform::HeapPT::BinTNode*)(aligned + bytes);
            if (tailUnits < 0x41)
            {
                *(unsigned int*)((char*)newNode + tailSize - 4) = (unsigned int)tailUnits;
                newNode->ShortSize = (unsigned int)tailUnits;
            }
            else
            {
                *(unsigned int*)((char*)newNode + tailSize - 4) = 0x41;
                newNode->ShortSize = 0x41;
                *(unsigned __int64*)((char*)newNode + tailSize - 0x10) = tailUnits;
                newNode->Size = tailUnits;
            }
            newNode->pSegment = pSegment;
            Scaleform_HeapPT_FreeBin_Push(&Bin, newNode);

            unsigned __int64 newIndex = ((char*)aligned + bytes - pData) >> minAlignShift;
            pbits[newIndex >> 4] &= ~(3 << ((2 * newIndex) & 0x1E));
            newIndex += tailUnits - 1;
            pbits[newIndex >> 4] &= ~(3 << ((2 * newIndex) & 0x1E));
        }
        else
        {
            bytes += remainder;
        }

        unsigned char upperBit = Scaleform_Alg_UpperBit(alignSize);
        Scaleform_Heap_BitSet2_MarkBusy(pbits, ((char*)aligned - pData) >> minAlignShift, bytes >> minAlignShift, upperBit - minAlignShift);
        *allocSeg = pSegment;
        return aligned;
    }
    return node;
}
}   // namespace ns_Scaleform_HeapPT_AllocBitSet2_Alloc

// @f4 0x14241edd0  Scaleform/kernel/heappt/HeapPT_AllocBitSet2.cpp:46
namespace ns_Scaleform_HeapPT_AllocBitSet2_Alloc_2 {
// src: PC_PDB_2019 0x14241edd0

struct HeapSegment {
    uint64_t unk00[6]; // +0x00..+0x2f
    size_t dataSize;   // +0x30
    uint8_t* pData;    // +0x38
    uint32_t bitset[1];// +0x40
};

struct TreeNode {
    uint64_t unk00[2]; // +0x00..+0x0f
    HeapSegment* seg;  // +0x10
    uint32_t shortSize;// +0x18
    uint32_t unk1c;    // +0x1c
    size_t longSize;   // +0x20
};

struct FreeBin {
    uint64_t unk00[4];
};

struct AllocBitSet2 {
    size_t minAlignShift; // +0x00
    uint64_t unk08;       // +0x08
    FreeBin bin;         // +0x10
    uint8_t* Alloc(size_t size, HeapSegment** outSeg);
};

extern "C" {
    TreeNode* Scaleform_HeapPT_FreeBin_PullBest_2(FreeBin* bin, size_t blocks);
    void Scaleform_HeapPT_FreeBin_Push(FreeBin* bin, TreeNode* node);
    void Scaleform_Heap_BitSet2_MarkBusy(uint32_t* bitset, ptrdiff_t idx, size_t blocks, int val);
}

uint8_t* AllocBitSet2::Alloc(size_t bytes, HeapSegment** allocSeg) {
    TreeNode* node = Scaleform_HeapPT_FreeBin_PullBest_2(&bin, bytes >> minAlignShift);
    if (node) {
        size_t shift = minAlignShift;
        HeapSegment* seg = node->seg;
        uint8_t* pData = seg->pData;
        size_t blocks = bytes >> shift;
        uint32_t* bitset = seg->bitset;
        size_t nodeBlocks = node->shortSize;
        if (nodeBlocks >= 0x41) {
            nodeBlocks = node->longSize;
        }
        size_t remBlocks = nodeBlocks - blocks;
        size_t remBytes = remBlocks << shift;
        if (remBytes >= 0x20) {
            uint8_t* remPtr = (uint8_t*)node + bytes;
            TreeNode* remNode = (TreeNode*)remPtr;
            if (remBlocks < 0x41) {
                *(uint32_t*)(remPtr + remBytes - 4) = (uint32_t)remBlocks;
                remNode->shortSize = (uint32_t)remBlocks;
            } else {
                *(uint32_t*)(remPtr + remBytes - 4) = 0x41;
                remNode->shortSize = 0x41;
                *(size_t*)(remPtr + remBytes - 0x10) = remBlocks;
                remNode->longSize = remBlocks;
            }
            remNode->seg = seg;
            Scaleform_HeapPT_FreeBin_Push(&bin, remNode);
            ptrdiff_t idx = ((uint8_t*)node - pData + (ptrdiff_t)bytes) >> shift;
            bitset[(size_t)idx >> 4] &= ~(3U << ((idx * 2) & 0x1e));
            size_t endIdx = (size_t)idx - 1 + remBlocks;
            bitset[endIdx >> 4] &= ~(3U << ((endIdx * 2) & 0x1e));
        } else {
            bytes += remBytes;
        }
        Scaleform_Heap_BitSet2_MarkBusy(bitset, ((uint8_t*)node - pData) >> shift, bytes >> shift, 0);
        *allocSeg = seg;
    }
    return (uint8_t*)node;
}
}   // namespace ns_Scaleform_HeapPT_AllocBitSet2_Alloc_2

// @f4 0x14241ef30  Scaleform/kernel/heappt/HeapPT_AllocBitSet2.cpp:146
namespace ns_Scaleform_HeapPT_AllocBitSet2_Free {
namespace Scaleform {
namespace Heap {

struct HeapSegment {
    char reserved[0x30];
    unsigned __int64 DataSize;
    unsigned char* pData;
    unsigned int Bits[0x100];
};

} // namespace Heap

namespace HeapPT {

struct BinTNode {
    char reserved[0x10];
    Scaleform::Heap::HeapSegment* pSegment;
    unsigned int ShortSize;
    unsigned int padding;
    unsigned __int64 Size;
};

struct FreeBin {
    void Merge(unsigned char* node, unsigned __int64 alignShift, bool left, bool right);
    void Push(unsigned char* node);
};

class AllocBitSet2 {
public:
    unsigned __int64 MinAlignShift;
    unsigned __int64 MinAlignMask;
    FreeBin Bin;

    void Free(Scaleform::Heap::HeapSegment* seg, void* ptr);
};

} // namespace HeapPT
} // namespace Scaleform

extern "C" {
unsigned __int64 Scaleform_Heap_BitSet2_GetBlockSize(const unsigned int* bits, unsigned __int64 index);
void Scaleform_HeapPT_FreeBin_Merge(void* bin, unsigned char* node, unsigned __int64 alignShift, bool left, bool right);
void Scaleform_HeapPT_FreeBin_Push(void* bin, unsigned char* node);
}

void Scaleform::HeapPT::AllocBitSet2::Free(Scaleform::Heap::HeapSegment* seg, void* ptr) // src: PC_PDB_2019 0x14241ef30
{
    unsigned __int64 shift = MinAlignShift;
    unsigned __int64 end = seg->DataSize + (unsigned __int64)seg->pData;
    unsigned int* bits = seg->Bits;
    unsigned char* node = (unsigned char*)ptr;
    unsigned __int64 index = (unsigned __int64)(((__int64)ptr - (__int64)seg->pData) >> shift);
    unsigned __int64 blockSize = Scaleform_Heap_BitSet2_GetBlockSize(bits, index);

    bits[index >> 4] &= ~(3u << ((2 * index) & 0x1E));
    bits[(blockSize + index - 1) >> 4] &= ~(3u << ((2 * (blockSize + index - 1)) & 0x1E));

    bool canMergeRight = (unsigned __int64)node + (blockSize << shift) < end;
    bool canMergeLeft = index != 0 && ((bits[(index - 1) >> 4] >> ((2 * (index - 1)) & 0x1E)) & 3) == 0;
    bool right = canMergeRight && ((bits[(blockSize + index) >> 4] >> ((2 * (blockSize + index)) & 0x1E)) & 3) == 0;

    unsigned __int64 byteSize = blockSize << shift;
    if (blockSize < 0x41) {
        *(unsigned int*)((unsigned __int64)node + byteSize - 4) = (unsigned int)blockSize;
        ((BinTNode*)node)->ShortSize = (unsigned int)blockSize;
    } else {
        *(unsigned int*)((unsigned __int64)node + byteSize - 4) = 0x41;
        ((BinTNode*)node)->ShortSize = 0x41;
        *(unsigned __int64*)((unsigned __int64)node + byteSize - 0x10) = blockSize;
        ((BinTNode*)node)->Size = blockSize;
    }
    ((BinTNode*)node)->pSegment = seg;

    if ((canMergeLeft | right) != 0)
        Scaleform_HeapPT_FreeBin_Merge(&Bin, node, shift, canMergeLeft, right);
    else
        Scaleform_HeapPT_FreeBin_Push(&Bin, node);
}
}   // namespace ns_Scaleform_HeapPT_AllocBitSet2_Free

// @f4 0x14241f0a0  Scaleform/kernel/heappt/HeapPT_AllocBitSet2.cpp:265
extern "C" uint32_t Scaleform_Heap_BitSet2_GetAlignShift(void* params, int64_t value, uint64_t raw);

struct ShiftInfo {
    int64_t shift;
};

struct Params {
    char before[0x38];
    int64_t origin;
    int64_t result;
};

uint64_t Scaleform_HeapPT_AllocBitSet2_GetAlignShift(ShiftInfo* info, Params* params, int64_t value, uint64_t raw) {
    int64_t shift = info->shift;
    uint64_t shiftedRaw = raw >> shift;
    uint32_t rounded = Scaleform_Heap_BitSet2_GetAlignShift(&params->result, (value - params->origin) >> shift, shiftedRaw);
    return rounded + shift;
}

// @f4 0x14241f0e0  Scaleform/kernel/sf_heapbitset2.h:266
namespace ns_Scaleform_Heap_BitSet2_GetAlignShift {
namespace Scaleform
{
namespace Heap
{

class BitSet2
{
public:
    // src: PC_PDB_2019 0x14241f0e0
    static unsigned int GetAlignShift(const unsigned long* buf, unsigned __int64 start, unsigned __int64 num);
};

}
}

// src: PC_PDB_2019 0x14241f0e0
unsigned int Scaleform::Heap::BitSet2::GetAlignShift(const unsigned long* buf, unsigned __int64 start, unsigned __int64 num)
{
    unsigned __int64 n = num;
    if (n < 8)
    {
        unsigned __int64 index = n - 1 + start;
        return ((buf[index >> 4] >> ((2 * index) & 0x1E)) & 3) - 1;
    }

    unsigned __int64 index1 = n + (start - 1);
    unsigned __int64 index2 = start + (n - 2);
    unsigned __int64 index3 = start + (n - 3);
    unsigned int v3 = (buf[index3 >> 4] >> ((2 * index3) & 0x1E)) & 3;
    unsigned int v2 = (buf[index2 >> 4] >> ((2 * index2) & 0x1E)) & 3;
    unsigned int v1 = buf[index1 >> 4] >> ((2 * index1) & 0x1E);
    return ((v1 & 2) != 0) | (2 * ((v3 << 2) | v2));
}
}   // namespace ns_Scaleform_Heap_BitSet2_GetAlignShift

// @f4 0x14241f180  Scaleform/kernel/heappt/HeapPT_AllocBitSet2.h:38
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint8_t unk40;
};

void* Scaleform_HeapPT_AllocBitSet2_GetBitSet(UnkObject* self) {
    return &self->unk40;
}

// @f4 0x14241f190  Scaleform/kernel/heappt/HeapPT_AllocBitSet2.cpp:258
namespace ns_Scaleform_HeapPT_AllocBitSet2_GetUsableSize {
struct PageBlock
{
    char pad00[0x38];
    __int64 base;   // 38: start address of the block's memory
    char table[8];  // 40: page table passed to the lookup
};

__int64 Scaleform_Heap_BitSet2_GetBlockSize(void* table, __int64 page);

// Converts an address inside a block to a page index (by the shift held in
// the first member), looks the page up and returns the result as a byte offset.
__int64 Scaleform_HeapPT_AllocBitSet2_GetUsableSize(__int64* shift, PageBlock* seg, __int64 ptr)
{
    __int64 s = *shift;
    return Scaleform_Heap_BitSet2_GetBlockSize(seg->table, (ptr - seg->base) >> s) << s;
}
}   // namespace ns_Scaleform_HeapPT_AllocBitSet2_GetUsableSize

// @f4 0x14241f1c0  Scaleform/kernel/heappt/HeapPT_AllocBitSet2.cpp:32
namespace ns_Scaleform_HeapPT_AllocBitSet2_InitSegment {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapPT/HeapPT_AllocBitSet2.cpp, AllocBitSet2::InitSegment
// src: PC_PDB_2019 0x14241f1c0
namespace Scaleform {

typedef unsigned long long UPInt;
typedef unsigned long      UInt32;
typedef unsigned long      UPIntHalf;
typedef unsigned char      UByte;

namespace Heap {

struct HeapSegment
{
    char            ListNode[16];
    UPInt           SelfSize;
    unsigned long   SegType;
    unsigned long   Alignment;
    UPInt           UseCount;
    void*           pHeap;
    UPInt           DataSize;
    UByte*          pData;
};

}

namespace HeapPT {

struct BinLNode
{
    BinLNode*           pPrev;
    BinLNode*           pNext;
    Heap::HeapSegment*  pSegment;
    UPIntHalf           ShortSize;
    UPIntHalf           Filler;
};

class BitSet2
{
public:
    static void ClearValue(UInt32* buf, UPInt idx)
    {
        buf[idx >> 4] &= ~(UInt32(3) << (2*idx & 30));
    }

    static void MarkFree(UInt32* buf, UPInt start, UPInt num)
    {
        ClearValue(buf, start);
        ClearValue(buf, start+num-1);
    }
};

class FreeBin
{
public:
    enum { BinSize = 8*sizeof(UPInt) };

    void Push(UByte* node);

    void SetSize(UByte* node, UPInt blocks, UPInt shift)
    {
        UPInt bytes = blocks << shift;
        BinLNode* listNode = (BinLNode*)node;
        if (blocks < BinSize+1)
        {
            listNode->ShortSize =
            *(UPIntHalf*)(node + bytes - sizeof(UPIntHalf)) = UPIntHalf(blocks);
        }
        else
        {
            listNode->ShortSize =
            *(UPIntHalf*)(node + bytes - sizeof(UPIntHalf)) = UPIntHalf(BinSize+1);

            *(UPInt*)(node + sizeof(BinLNode)) =
            *(UPInt*)(node + bytes - 2*sizeof(UPInt)) = blocks;
        }
    }

    void MakeNode(Heap::HeapSegment* seg, UByte* data, UPInt blocks, UPInt shift)
    {
        SetSize(data, blocks, shift);
        ((BinLNode*)data)->pSegment = seg;
    }

    void Push(Heap::HeapSegment* seg, UByte* node, UPInt blocks, UPInt shift)
    {
        MakeNode(seg, node, blocks, shift);
        Push(node);
    }

private:
    char Roots[1568];
};

class AllocBitSet2
{
public:
    static UInt32* GetBitSet(const Heap::HeapSegment* seg)
    {
        return (UInt32*)(((UByte*)seg) + sizeof(Heap::HeapSegment));
    }

    void InitSegment(Heap::HeapSegment* seg);

private:
    UPInt   MinAlignShift;
    UPInt   MinAlignMask;
    FreeBin Bin;
};

void AllocBitSet2::InitSegment(Heap::HeapSegment* seg)
{
    BitSet2::MarkFree(GetBitSet(seg), 0, seg->DataSize >> MinAlignShift);
    Bin.Push(seg, seg->pData, seg->DataSize >> MinAlignShift, MinAlignShift);
}

}
}
}   // namespace ns_Scaleform_HeapPT_AllocBitSet2_InitSegment

// @f4 0x14241f250  Scaleform/kernel/heappt/HeapPT_FreeBin.h:187
struct SsoString {
    char           inlineData[0x10];
    const void*    source;
    uint32_t       length;
    uint32_t       reserved;
    uint64_t       capacity;
};

void Scaleform_HeapPT_FreeBin_MakeNode(const void* src, SsoString* dest, uint64_t count, uint64_t shift)
{
    uint64_t bytes = count << shift;
    if (count < 0x41) {
        *(uint32_t*)((char*)dest + bytes - 4) = (uint32_t)count;
        dest->length = (uint32_t)count;
        dest->source = src;
    } else {
        *(uint32_t*)((char*)dest + bytes - 4) = 0x41;
        dest->length = 0x41;
        *(uint64_t*)((char*)dest + bytes - 0x10) = count;
        dest->capacity = count;
        dest->source = src;
    }
}

// @f4 0x14241f290  Scaleform/kernel/sf_heapbitset2.h:180
// Writes one 2-bit symbol into a packed array of 32-bit words, sixteen symbols per word.
static inline void SetSymbol(uint32_t* words, size_t index, uint32_t symbol)
{
    size_t wordIndex = index / 16;
    size_t shift = index * 2 & 0x1e;
    words[wordIndex] = (words[wordIndex] & ~(3u << shift)) | (symbol << shift);
}

// Encodes a run of `length` symbols starting at `index`: a prefix that gives the length, then the value at the end.
void Scaleform_Heap_BitSet2_MarkBusy(uint32_t* words, size_t index, size_t length, size_t value)
{
    switch (length) {
    case 0:
    case 1:
        SetSymbol(words, index, 1);
        break;
    case 2:
        SetSymbol(words, index, 2);
        SetSymbol(words, index + 1, (uint32_t)value + 1);
        break;
    case 3:
    case 4:
    case 5:
        SetSymbol(words, index, 3);
        SetSymbol(words, index + 1, (uint32_t)length - 3);
        SetSymbol(words, index + length - 1, (uint32_t)value + 1);
        break;
    case 6:
    case 7:
        SetSymbol(words, index, 3);
        SetSymbol(words, index + 1, 3);
        SetSymbol(words, index + 2, 0);
        SetSymbol(words, index + 3, 0);
        SetSymbol(words, index + 4, (uint32_t)length - 6);
        SetSymbol(words, index + length - 1, (uint32_t)value + 1);
        break;
    default: {
        if (length < 38) {
            uint32_t extra = (uint32_t)length - 6;
            SetSymbol(words, index, 3);
            SetSymbol(words, index + 1, 3);
            SetSymbol(words, index + 2, extra >> 4);
            SetSymbol(words, index + 3, (extra >> 2) & 3);
            SetSymbol(words, index + 4, extra & 3);
        } else {
            SetSymbol(words, index, 3);
            SetSymbol(words, index + 1, 3);
            SetSymbol(words, index + 2, 3);
            words[(index * 2 + 6 + 31) / 32] = (uint32_t)length;
        }
        uint32_t code = (uint32_t)(value << 1) | 1;
        SetSymbol(words, index + length - 3, code >> 4);
        SetSymbol(words, index + length - 2, (code >> 2) & 3);
        SetSymbol(words, index + length - 1, code & 3);
        break;
    }
    }
}

// @f4 0x14241f790  Scaleform/kernel/heappt/HeapPT_AllocBitSet2.cpp:178
namespace ns_Scaleform_HeapPT_AllocBitSet2_ReallocInPlace {
namespace Scaleform {

namespace Heap {

typedef unsigned char  UByte;
typedef unsigned long  UInt32;
typedef unsigned int   UInt32Half;
typedef unsigned __int64 UPInt;

class MemoryHeapPT;

// A mapped memory segment with an embedded bit-set right behind it.
struct HeapSegment
{
    HeapSegment* pPrev;
    HeapSegment* pNext;
    UPInt        SelfSize;
    UInt32       SegType;
    UInt32       Alignment;
    UPInt        UseCount;
    MemoryHeapPT* pHeap;
    UPInt        DataSize;
    UByte*       pData;
};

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

    static UPInt    GetBlockSize(const UInt32* buf, UPInt start);
    static void     MarkBusy(UInt32* buf, UPInt start, UPInt num, UPInt alignShift);
    static unsigned GetAlignShift(const UInt32* buf, UPInt start, UPInt num);
};

}  // namespace Heap

namespace HeapPT {

typedef unsigned char  UByte;
typedef unsigned long  UInt32;
typedef unsigned int   UInt32Half;
typedef unsigned __int64 UPInt;

using Scaleform::Heap::HeapSegment;

// Node embedded in a free block; the size follows it for big blocks.
struct BinLNode
{
    BinLNode*    pPrev;
    BinLNode*    pNext;
    HeapSegment* pSegment;
    UInt32Half   ShortSize;
    UInt32Half   Filler;
};

// Free-block container used by the page-table allocator.
class FreeBin
{
public:
    enum { BinSize = 8 * sizeof(UPInt) };

    static UInt32* GetBitSet(const HeapSegment* seg)
    {
        return (UInt32*)(((UByte*)seg) + sizeof(HeapSegment));
    }

    __forceinline static UPInt GetSize(const void* node)
    {
        UPInt size = ((const BinLNode*)node)->ShortSize;
        if (size < BinSize + 1)
        {
            return size;
        }
        return *(const UPInt*)((const UByte*)node + sizeof(BinLNode));
    }

    __forceinline static void SetSize(UByte* node, UPInt blocks, UPInt shift)
    {
        UPInt bytes = blocks << shift;
        BinLNode* listNode = (BinLNode*)node;
        if (blocks < BinSize + 1)
        {
            listNode->ShortSize =
            *(UInt32Half*)(node + bytes - sizeof(UInt32Half)) = UInt32Half(blocks);
        }
        else
        {
            listNode->ShortSize =
            *(UInt32Half*)(node + bytes - sizeof(UInt32Half)) = UInt32Half(BinSize + 1);

            *(UPInt*)(node + sizeof(BinLNode)) =
            *(UPInt*)(node + bytes - 2 * sizeof(UPInt)) = blocks;
        }
    }

    __forceinline static void MakeNode(HeapSegment* seg, UByte* data, UPInt blocks, UPInt shift)
    {
        SetSize(data, blocks, shift);
        ((BinLNode*)data)->pSegment = seg;
    }

    void Push(UByte* node);
    void Pull(UByte* node);

private:
    UPInt     Mask;
    BinLNode* Roots[BinSize];
};

enum { Heap_MinSize = 32 };

// Bit-set based page allocator, two bits per block.
class AllocBitSet2
{
public:
    static UInt32* GetBitSet(const HeapSegment* seg)
    {
        return (UInt32*)(((UByte*)seg) + sizeof(HeapSegment));
    }

    void* ReallocInPlace(HeapSegment* seg, void* oldPtr, UPInt newSize,
                         UPInt* oldSize);

private:
    UPInt   MinAlignShift;
    UPInt   MinAlignMask;
    FreeBin Bin;
};

// src: PC_PDB_2019 0x14241f790
void* AllocBitSet2::ReallocInPlace(HeapSegment* seg, void* oldPtr,
                                   UPInt newSize, UPInt* oldSize)
{
    UPInt   newBytes = newSize;
    UByte*  base     = seg->pData;
    UByte*  end      = base + seg->DataSize;
    UInt32* bitSet   = GetBitSet(seg);
    UPInt   shift    = MinAlignShift;
    UPInt   start    = ((UByte*)oldPtr - base) >> shift;
    UPInt   blocks   = Heap::BitSet2::GetBlockSize(bitSet, start);
    unsigned alignSh = Heap::BitSet2::GetAlignShift(bitSet, start, blocks);
    UPInt   alignMsk = (UPInt(1) << (alignSh + shift)) - 1;
    UPInt   oldBytes = blocks << shift;
    UByte*  nextAdj;

    *oldSize = oldBytes;
    newBytes = (newBytes + alignMsk) & ~alignMsk;

    if (newBytes > oldBytes)                // Grow
    {
        nextAdj = (UByte*)oldPtr + oldBytes;
        if (nextAdj < end &&
            Heap::BitSet2::GetValue(bitSet, start + blocks) == 0)
        {
            UPInt nextBytes = Bin.GetSize(nextAdj) << shift;
            if (newBytes <= oldBytes + nextBytes)
            {
                Bin.Pull(nextAdj);
                UPInt tailBytes = oldBytes + nextBytes - newBytes;
                if (tailBytes >= Heap_MinSize)
                {
                    UByte* tailBlock = (UByte*)oldPtr + newBytes;
                    Bin.MakeNode(seg, tailBlock, tailBytes >> shift, shift);
                    Bin.Push(tailBlock);

                    Heap::BitSet2::MarkFree(bitSet,
                                            (tailBlock - base) >> shift,
                                            tailBytes >> shift);
                }
                else
                {
                    newBytes += tailBytes;
                }
                Heap::BitSet2::MarkBusy(bitSet, start,
                                        newBytes >> shift, alignSh);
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
            nextTail = Bin.GetSize(nextAdj) << shift;
        }
        if (thisTail + nextTail >= Heap_MinSize)
        {
            if (nextTail)
            {
                Bin.Pull(nextAdj);
            }
            nextAdj   = (UByte*)oldPtr + newBytes;
            thisTail += nextTail;

            Bin.MakeNode(seg, nextAdj, thisTail >> shift, shift);
            Bin.Push(nextAdj);
            Heap::BitSet2::MarkBusy(bitSet, start,
                                    newBytes >> shift, alignSh);
            Heap::BitSet2::MarkFree(bitSet,
                                    (nextAdj - base) >> shift,
                                    thisTail >> shift);
        }
    }
    return oldPtr;
}

}  // namespace HeapPT
}  // namespace Scaleform
}   // namespace ns_Scaleform_HeapPT_AllocBitSet2_ReallocInPlace

// @f4 0x14241fac0  Scaleform/kernel/heappt/HeapPT_AllocBitSet2.cpp:40
struct Arg1;

struct Arg1
{
	char pad00[0x38];
	unsigned __int64 u38;
};

void Scaleform_HeapPT_FreeBin_Pull(unsigned __int64, unsigned __int64);

void Scaleform_HeapPT_AllocBitSet2_ReleaseSegment(unsigned __int64 auiArg0, Arg1* apArg1)
{
	Scaleform_HeapPT_FreeBin_Pull(auiArg0 + 0x10, apArg1->u38);
}
