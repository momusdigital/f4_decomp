// Functions of Scaleform/kernel/heappt/HeapPT_AllocBitSet1 in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142458570  Scaleform/kernel/heappt/HeapPT_AllocBitSet1.cpp:25
void Scaleform_HeapPT_FreeBin_ctor(void* state);

struct Object
{
    uint64_t count;
    uint64_t mask;
    uint8_t unknown010;
};

Object* Scaleform_HeapPT_AllocBitSet1_ctor(Object* object, uint64_t count)
{
    object->count = count;
    object->mask = (uint64_t(1) << count) - 1;
    Scaleform_HeapPT_FreeBin_ctor(&object->unknown010);
    return object;
}

// @f4 0x1424585a0  Scaleform/kernel/heappt/HeapPT_AllocBitSet1.cpp:44
namespace ns_Scaleform_HeapPT_AllocBitSet1_Alloc {
struct HeapSegment {
    void* unk00;
    void* unk08;
    size_t unk10;
    size_t unk18;
    void* unk20;
    size_t unk28;
    void* unk30;
    uint8_t* data;
    uint32_t bitSet[1];
};

struct FreeNode {
    FreeNode* prev;
    FreeNode* next;
    HeapSegment* segment;
    uint32_t shortBlocks;
    uint32_t unk1c;
    size_t blocks;

    size_t GetBlocks() const
    {
        size_t count = shortBlocks;
        if (count >= 0x41)
            count = blocks;
        return count;
    }
};

struct FreeBin {
    size_t mask;

    FreeNode* PullBest(size_t blocks);
    void Push(FreeNode* node);
};

// Writes a free block's size into its header and its trailing boundary tag (long sizes keep 0x41 as a marker).
inline void SetFreeBlocks(FreeNode* node, size_t bytes, size_t blocks)
{
    uint8_t* end = reinterpret_cast<uint8_t*>(node) + bytes;
    if (blocks < 0x41) {
        *reinterpret_cast<uint32_t*>(end - 4) = static_cast<uint32_t>(blocks);
        node->shortBlocks = static_cast<uint32_t>(blocks);
    } else {
        *reinterpret_cast<uint32_t*>(end - 4) = 0x41;
        node->shortBlocks = 0x41;
        *reinterpret_cast<size_t*>(end - 0x10) = blocks;
        node->blocks = blocks;
    }
}

inline void ClearBit(uint32_t* bits, size_t index)
{
    bits[index >> 5] &= ~(1 << (index & 31));
}

inline void SetBit(uint32_t* bits, size_t index)
{
    bits[index >> 5] |= 1 << (index & 31);
}

struct AllocBitSet1 {
    size_t minAlignShift;
    void* unk08;
    FreeBin bin;

    void* Scaleform_HeapPT_AllocBitSet1_Alloc(size_t size, HeapSegment** allocSegment);
};

// Takes the best-fitting free block for the request, returns an oversized tail to the free bin and marks the first
// and last block of the allocation in the segment's bit set.
void* AllocBitSet1::Scaleform_HeapPT_AllocBitSet1_Alloc(size_t bytes, HeapSegment** allocSeg)
{
    size_t shift = minAlignShift;
    size_t blocks = bytes >> shift;
    FreeNode* best = bin.PullBest(blocks);
    if (best) {
        HeapSegment* segment = best->segment;
        size_t tailBlocks = best->GetBlocks() - blocks;
        size_t tailBytes = tailBlocks << shift;
        if (tailBytes >= 0x20) {
            FreeNode* tail = reinterpret_cast<FreeNode*>(reinterpret_cast<uint8_t*>(best) + bytes);
            SetFreeBlocks(tail, tailBytes, tailBlocks);
            tail->segment = segment;
            bin.Push(tail);
            size_t start = ((reinterpret_cast<uint8_t*>(best) - segment->data) + bytes) >> shift;
            ClearBit(segment->bitSet, start);
            ClearBit(segment->bitSet, start + tailBlocks - 1);
        } else {
            bytes += tailBytes;
        }
        ptrdiff_t first = (reinterpret_cast<uint8_t*>(best) - segment->data) >> shift;
        SetBit(segment->bitSet, first);
        SetBit(segment->bitSet, first + (bytes >> shift) - 1);
        *allocSeg = segment;
    }
    return best;
}
}   // namespace ns_Scaleform_HeapPT_AllocBitSet1_Alloc

// @f4 0x142458710  Scaleform/kernel/heappt/HeapPT_AllocBitSet1.cpp:80
namespace ns_Scaleform_HeapPT_AllocBitSet1_Free {
// src: PC_PDB_2019 0x142458710 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes)
namespace Scaleform
{
    class MemoryHeapPT;

    namespace Heap
    {
        // src: PDB 1.10.155 (members; the list-node base as its gap)
        struct HeapSegment
        {
            uint8_t unknown000[0x10];
            unsigned __int64 SelfSize;
            unsigned long SegType;
            unsigned long Alignment;
            unsigned __int64 UseCount;
            MemoryHeapPT* pHeap;
            unsigned __int64 DataSize;
            unsigned char* pData;
        };
    }

    namespace HeapPT
    {
        // src: PDB 1.10.155 (members)
        struct BinLNode
        {
            BinLNode* pPrev;
            BinLNode* pNext;
            Heap::HeapSegment* pSegment;
            unsigned long ShortSize;
            unsigned long Filler;
        };

        // src: PDB 1.10.155 (layout, SetSize, MakeNode, Push, Merge)
        class FreeBin
        {
        public:
            // the size in blocks goes in the node's head and tail: short sizes in one word, longer runs flagged as
            // 65 (one past the 64 list bins) with the full count in the next word at both ends
            static __forceinline void SetSize(unsigned char* node, unsigned __int64 blocks, unsigned __int64 shift)
            {
                unsigned __int64 bytes = blocks << shift;
                BinLNode* listNode = reinterpret_cast<BinLNode*>(node);
                unsigned long* tailSize = reinterpret_cast<unsigned long*>(node + bytes) - 1;
                if (blocks < 64 + 1)
                {
                    listNode->ShortSize = *tailSize = static_cast<unsigned long>(blocks);
                }
                else
                {
                    listNode->ShortSize = *tailSize = 64 + 1;

                    unsigned __int64* headCount = reinterpret_cast<unsigned __int64*>(listNode + 1);
                    unsigned __int64* tailCount = reinterpret_cast<unsigned __int64*>(node + bytes) - 2;
                    *headCount = *tailCount = blocks;
                }
            }

            static __forceinline void MakeNode(Heap::HeapSegment* seg, unsigned char* data, unsigned __int64 blocks,
                                               unsigned __int64 shift)
            {
                SetSize(data, blocks, shift);
                reinterpret_cast<BinLNode*>(data)->pSegment = seg;
            }

            void Push(unsigned char* node);
            void Merge(unsigned char* node, unsigned __int64 shift, bool left, bool right);

            uint8_t unknown000[0x620];
        };

        // src: PDB 1.10.155 (members, GetBitSet, clrBit, markFree, isZero, Free)
        class AllocBitSet1
        {
        public:
            void Free(Heap::HeapSegment* seg, void* ptr, unsigned __int64 bytes);

            // the segment's bit set follows its header
            static unsigned long* GetBitSet(const Heap::HeapSegment* seg)
            {
                return reinterpret_cast<unsigned long*>(const_cast<Heap::HeapSegment*>(seg) + 1);
            }

            unsigned __int64 MinAlignShift;
            unsigned __int64 MinAlignMask;
            FreeBin Bin;

        private:
            static __forceinline void clrBit(unsigned long* bitSet, unsigned __int64 idx)
            {
                bitSet[idx >> 5] &= ~(1UL << (idx & 31));
            }

            // a free run has its first and last block bits cleared
            static __forceinline void markFree(unsigned long* bitSet, unsigned __int64 start, unsigned __int64 size)
            {
                clrBit(bitSet, start);
                clrBit(bitSet, start + size - 1);
            }

            static __forceinline bool isZero(const unsigned long* bitSet, unsigned __int64 idx)
            {
                return (bitSet[idx >> 5] & (1UL << (idx & 31))) == 0;
            }
        };

        // the run is marked free in the bit set, made a bin node and merged with free neighbours, or pushed alone
        void AllocBitSet1::Free(Heap::HeapSegment* seg, void* ptr, unsigned __int64 bytes)
        {
            bool freeBefore, freeAfter, notLast;
            unsigned __int64 count;
            unsigned char* dataStart = seg->pData;
            unsigned char* dataEnd = dataStart + seg->DataSize;
            unsigned long* bits = GetBitSet(seg);
            unsigned __int64 first = (static_cast<unsigned char*>(ptr) - dataStart) >> MinAlignShift;
            count = bytes >> MinAlignShift;
            markFree(bits, first, count);
            notLast = static_cast<unsigned char*>(ptr) + bytes < dataEnd;
            freeBefore = first && isZero(bits, first - 1);
            freeAfter = notLast && isZero(bits, first + count);
            Bin.MakeNode(seg, static_cast<unsigned char*>(ptr), count, MinAlignShift);
            if (freeBefore | freeAfter)
            {
                Bin.Merge(static_cast<unsigned char*>(ptr), MinAlignShift, freeBefore, freeAfter);
            }
            else
            {
                Bin.Push(static_cast<unsigned char*>(ptr));
            }
        }
    }
}
}   // namespace ns_Scaleform_HeapPT_AllocBitSet1_Free

// @f4 0x142458880  Scaleform/kernel/heappt/HeapPT_AllocBitSet1.cpp:30
namespace ns_Scaleform_HeapPT_AllocBitSet1_InitSegment {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapPT/HeapPT_AllocBitSet1.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142458880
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
class MemoryHeapPT;
namespace Heap {
typedef UInt32 UPIntHalf;
struct HeapSegment : ListNode<HeapSegment>
{
    UPInt           SelfSize;
    UPIntHalf       SegType;
    UPInt           UseCount;
    MemoryHeapPT*   pHeap;
    UPInt           DataSize;
    UByte*          pData;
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
struct ListBin
{
    enum { BinSize = 8*sizeof(UPInt) };
};
class FreeBin
{
public:
    enum { BinSize = ListBin::BinSize };
    inline static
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
    inline static void
    MakeNode(HeapSegment* seg, UByte* data, UPInt blocks, UPInt shift)
    {
        SetSize(data, blocks, shift);
        ((BinLNode*)data)->pSegment = seg;
    }
              void Push(UByte* node);
    inline void Push(HeapSegment* seg, UByte* node,
                        UPInt blocks, UPInt shift)
    {
        MakeNode(seg, node, blocks, shift);
        Push(node);
    }
};
}}
namespace Scaleform { namespace HeapPT {
class AllocBitSet1
{
public:
    static UInt32* GetBitSet(const HeapSegment* seg)
    {
        return (UInt32*)(((UByte*)seg) + sizeof(HeapSegment));
    }
    void  InitSegment(HeapSegment* seg);
private:
    inline static void clrBit(UInt32* bitSet, UPInt idx)
    {
        bitSet[idx >> 5] &= ~(UInt32(1) << (idx & 31));
    }
    inline static void markFree(UInt32* bitSet, UPInt start, UPInt size)
    {
        clrBit(bitSet, start);
        clrBit(bitSet, start+size-1);
    }
    UPInt   MinAlignShift;
    UPInt   MinAlignMask;
    FreeBin Bin;
};
}}
namespace Scaleform { namespace HeapPT {
void AllocBitSet1::InitSegment(HeapSegment* seg)
{
    UPInt blocks = seg->DataSize >> MinAlignShift;
    markFree(GetBitSet(seg), 0, blocks);
    Bin.Push(seg, seg->pData, blocks, MinAlignShift);
}
}}
}   // namespace ns_Scaleform_HeapPT_AllocBitSet1_InitSegment

// @f4 0x142458920  Scaleform/kernel/heappt/HeapPT_AllocBitSet1.cpp:38
// One allocated block descriptor.  src: reasoned name
struct Block
{
    uint8_t m_auGap00[0x38];
    void* m_pMemory;   // 0x38
};

// The allocator embedded in the owner at +0x10.  src: reasoned name
struct Allocator
{
    uint8_t m_auData[8];
};

// The object whose allocator returns the block.  src: reasoned name
struct Owner
{
    uint8_t m_auGap00[0x10];
    Allocator m_kAllocator;   // 0x10
};

// Returns the block's memory to the allocator.  src: reasoned name
extern "C" void Scaleform_HeapPT_FreeBin_Pull(Allocator* allocator, void* memory);

// src: reasoned name — frees the block through the owner's allocator.
void Scaleform_HeapPT_AllocBitSet1_ReleaseSegment(Owner* self, Block* block)
{
    Scaleform_HeapPT_FreeBin_Pull(&self->m_kAllocator, block->m_pMemory);
}

// @f4 0x142458930  Scaleform/kernel/heappt/HeapPT_AllocBitSet1.h:76
// name: solver name, address-suffixed

// src: reasoned name (clears one bit of a bit array indexed by a bit number)
void ClearBit(uint32_t* bits, uint64_t bit)
{
    bits[bit >> 5] &= ~(1u << (bit & 0x1f));
}

// @f4 0x142458950  Scaleform/kernel/heappt/HeapPT_AllocBitSet1.h:98
bool Scaleform_HeapPT_AllocBitSet1_isZero(uint32_t* __restrict bits, uint64_t index)
{
    uint8_t low = (unsigned int)index;
    uint64_t bit = 0x1f & low;
    return ((bits[index >> 5]) & (1u << bit)) == 0;
}

// @f4 0x142458970  Scaleform/kernel/heappt/HeapPT_AllocBitSet1.h:86
// Scaleform::HeapPT::AllocBitSet1::markBusy  // src: PDB 1.10.155
// Marks bits [start, start + size) busy in the allocation bit set.
void Scaleform_HeapPT_AllocBitSet1_markBusy(unsigned int* bitSet, unsigned __int64 start, unsigned __int64 size)
{
    bitSet[start >> 5] |= 1u << (start & 0x1F);
    unsigned __int64 last = size - 1 + start;
    bitSet[last >> 5] |= 1u << (last & 0x1F);
}

// @f4 0x1424589b0  Scaleform/kernel/heappt/HeapPT_AllocBitSet1.h:92
struct BitSet {
    uint32_t* bits;
    void Clear(uint64_t i) { bits[i >> 5] &= ~(1u << (i & 31)); }
};

void Scaleform_HeapPT_AllocBitSet1_markFree(uint32_t* bits, uint64_t start, uint64_t count) {
    BitSet set = { bits };
    set.Clear(start);
    set.Clear(start + count - 1);
}

// @f4 0x14245b130
extern "C" void* png_create_struct_2(uint32_t type, void* a, void* b);
extern "C" void* memset_2(void* dst, int value, size_t size);

extern "C" void* png_create_info_struct(uint8_t* self)
{
    if (self == nullptr) {
        return nullptr;
    }
    void* r8 = *reinterpret_cast<void**>(self + 0x430);
    void* rdx = *reinterpret_cast<void**>(self + 0x438);
    void* result = png_create_struct_2(2, rdx, r8);
    if (result != nullptr) {
        memset_2(result, 0, 0x138);
    }
    return result;
}

// @f4 0x14245cfc0
void png_create_read_struct_2(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);

void png_create_read_struct(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	png_create_read_struct_2(auiArg0, auiArg1, auiArg2, auiArg3, 0, 0, 0);
}

// @f4 0x14245f320
void png_create_write_struct_2(void* a, void* b, void* c, void* d, void* e, void* f, void* g);

void png_create_write_struct(void* a, void* b, void* c, void* d)
{
    png_create_write_struct_2(a, b, c, d, 0, 0, 0);
}

// @f4 0x14245f850
namespace ns_png_longjmp {
extern "C" __declspec(dllimport) __declspec(noreturn) void __stdcall ExitProcess(unsigned int code);

// Reasoned: runs the shutdown callback (0x100) if any, then exits the process.
struct png_longjmp_Context
{
    uint8_t unk00[0x100];
    void (*shutdown)(); // 0x100
};

__declspec(noreturn) void png_longjmp(png_longjmp_Context* context)
{
    if (context && context->shutdown)
        context->shutdown();
    ExitProcess(0);
}
}   // namespace ns_png_longjmp

// @f4 0x14245fc40
namespace ns_png_error {
struct FileStream
{
    char* cursor;
    int available;
    char* buffer;
    int flags;
    int descriptor;
    int characterBuffer;
    int bufferSize;
    char* temporaryName;
};

extern "C" FileStream* __iob_func();
extern "C" int fprintf(FileStream* stream, const char* format, ...);
extern "C" __declspec(dllimport) __declspec(noreturn) void __stdcall ExitProcess(unsigned int exitCode);

struct PngContext
{
    uint64_t jumpBuffer[32];
    void (*jump)(void* buffer, int code);
    void (*onError)(PngContext* context, const char* message);
};

void png_error(PngContext* context, const char* message)
{
    if (context && context->onError)
        context->onError(context, message);

    const char* diagnostic = message ? message : "undefined";
    fprintf(&__iob_func()[2], "libpng error: %s", diagnostic);
    fprintf(&__iob_func()[2], "\n");

    if (context && context->jump)
        context->jump(context->jumpBuffer, 1);
    ExitProcess(0);
}
}   // namespace ns_png_error

// @f4 0x14245fcf0
__declspec(noreturn) void png_error(void* png_ptr, const char* message); // png_error
void png_format_buffer(void* png_ptr, char* buffer, const char* message);          // png_format_buffer

// libpng png_chunk_error
__declspec(noreturn) void png_chunk_error(void* png_ptr, const char* error_message)
{
    char msg[18 + 64];
    if (png_ptr == NULL)
    {
        png_error(png_ptr, error_message);
    }
    else
    {
        png_format_buffer(png_ptr, msg, error_message);
        png_error(png_ptr, msg);
    }
}
