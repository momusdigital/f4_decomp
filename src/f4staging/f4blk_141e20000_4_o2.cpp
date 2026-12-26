// src/f4staging/f4blk_141e20000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include "BSFixedString.h"
#include "hkPlanarPrelude.h"

// @f4 0x141e240e0
namespace f4m_141e240e0 {
extern "C" {
__declspec(dllimport) int VirtualFree(void* lpAddress, size_t dwSize, unsigned long dwFreeType);
}

// DecommitRegionTail: releases the decommitable tail of a growable region and
// marks the region released.  src: reasoned name from VirtualFree(MEM_DECOMMIT)
// and the packed release bit in the region's state word.
void DecommitRegionTail(int /* managerState */, uint64_t* state) {
    uint64_t used = *state & 0x1fffffffffffffffULL;
    uintptr_t start = ((uintptr_t)state + 0x4003fULL) & ~0x3ffffULL;
    uintptr_t end = ((uintptr_t)state + 0x20ULL + used) & ~0x3ffffULL;
    if (start < end) {
        VirtualFree((void*)start, end - start, 0x4000UL);
        *state |= 0x2000000000000000ULL;
    }
}
}   // namespace f4m_141e240e0

// @f4 0x141e24150
namespace f4m_141e24150 {
extern "C" __declspec(dllimport) void* __stdcall VirtualAlloc(void* address, size_t size, uint32_t type, uint32_t protect);

extern BSFixedString DAT_146577398;     // AllocNameC

class HeapBlock
{
public:
    uint64_t uiMemSize;
    bool IsUncommitted() const { return (uiMemSize >> 61) & 1; }
    HeapBlock* pPrevious;
    uint64_t FreeOrUsed;
    HeapBlock* pNextFree;
};

class bhkThreadMemorySource
{
public:
    bool TryCommitPages(HeapBlock* apBlock);
};

// src: PC_PDB_2019 0x141e24150
bool bhkThreadMemorySource::TryCommitPages(HeapBlock* apBlock)
{
    bool bResult = true;
    if (apBlock->IsUncommitted())
    {
        uint64_t start = (uint64_t)apBlock & ~0x3ffffull;
        uint64_t end = ((uint64_t)apBlock + 0x4001f + (apBlock->uiMemSize & 0x1fffffffffffffffull)) & ~0x3ffffull;
        DAT_146577398.QString();
        if (VirtualAlloc((void*)start, end - start, 0x1000, 4))
            apBlock->uiMemSize &= 0xdfffffffffffffffull;
        else
            bResult = false;
    }
    return bResult;
}
}   // namespace f4m_141e24150

// @f4 0x141e24230
namespace f4m_141e24230 {
extern "C" __declspec(dllimport) void* __stdcall VirtualAlloc(void* address, size_t size, unsigned long allocationType,
                                                          unsigned long protect);

// Page allocator that commits 2 MB blocks downwards from the top of a reserved range. Each block holds 255
// pages of 8 KB, one 32-byte descriptor per page and a header; blocks with free pages sit on a circular list.

struct PageDescriptor
{
    void* owner;              // 0x00
    PageDescriptor* next;     // 0x08 next free descriptor
    uint64_t data10;          // 0x10
    uint64_t data18;          // 0x18
};

struct Page
{
    char bytes[0x2000];
};

struct PageBlock
{
    Page pages[255];                    // 0x000000
    PageDescriptor descriptors[255];    // 0x1fe000
    PageBlock* prev;                    // 0x1fffe0
    PageBlock* next;                    // 0x1fffe8
    PageDescriptor* freeDescriptors;    // 0x1ffff0
    uint16_t freePages;                 // 0x1ffff8
    uint16_t usedPages;                 // 0x1ffffa
    bool locked;                        // 0x1ffffc
};

struct LockStats;
extern LockStats DAT_146577398;
void FUN_141b41fe0(LockStats* stats);

struct PageAllocator
{
    char base00[0x90];
    PageBlock* bottom;          // 0x90 lowest address of the reserved range
    PageBlock* top;             // 0x98 lowest committed block
    uint64_t reservedSize;      // 0xa0
    PageBlock* blocks;          // 0xa8 blocks with free pages, fullest first
    PageBlock* current;         // 0xb0
    uint32_t blockCount;        // 0xb8
    uint32_t freePages;         // 0xbc
    uint32_t reservedPages;     // 0xc0
    uint32_t committedBytes;    // 0xc4

    PageDescriptor* FUN_141e24230(void** page, bool grow);
};

PageDescriptor* PageAllocator::FUN_141e24230(void** page, bool grow)
{
    PageDescriptor* result = 0;
    PageBlock* block = 0;
    if (freePages != 0) {
        block = current;
        if (!block) {
            PageBlock* head = blocks;
            block = head;
            for (PageBlock* candidate = head->next; candidate != head; candidate = candidate->next) {
                const uint16_t count = candidate->freePages;
                if (count == 0)
                    break;
                const uint16_t best = block->freePages;
                if (count < best || (count == best && candidate > block))
                    block = candidate;
            }
        }
    } else if (grow) {
        PageBlock* const newBlock = top - 1;
        if (newBlock >= bottom) {
            FUN_141b41fe0(&DAT_146577398);
            if (VirtualAlloc(newBlock, sizeof(PageBlock), 0x1000, 4)) {
                block = newBlock;
                top = block;
                if (blocks) {
                    block->next = blocks;
                    block->prev = blocks->prev;
                    blocks->prev->next = block;
                    blocks->prev = block;
                } else {
                    block->prev = block;
                    block->next = block;
                }
                blocks = block;
                block->freeDescriptors = 0;
                block->usedPages = 0;
                block->freePages = 255;
                block->locked = false;
                committedBytes += sizeof(PageBlock);
                freePages += 255;
            }
        }
    }

    if (block) {
        PageDescriptor* descriptor = block->freeDescriptors;
        if (descriptor) {
            const ptrdiff_t offset = reinterpret_cast<char*>(descriptor) - reinterpret_cast<char*>(block) - 0x1fe000;
            *page = reinterpret_cast<char*>(block) + ((offset << 8) & ~static_cast<ptrdiff_t>(0x1fff));
            block->freeDescriptors = descriptor->next;
        } else {
            *page = reinterpret_cast<char*>(block) + block->usedPages * static_cast<int>(sizeof(Page));
            descriptor = &block->descriptors[block->usedPages];
            ++block->usedPages;
        }

        if (--block->freePages != 0) {
            --freePages;
            current = block;
        } else if (blocks) {
            PageBlock* next = block->next;
            if (next == block) {
                --freePages;
                current = 0;
            } else {
                if (block == current)
                    current = 0;
                if (block == blocks)
                    blocks = next;
                next->prev = block->prev;
                block->prev->next = next;
                block->next = blocks;
                block->prev = blocks->prev;
                blocks->prev->next = block;
                blocks->prev = block;
                --freePages;
            }
        } else {
            block->next = block;
            block->prev = block;
            --freePages;
            blocks = block;
        }
        result = descriptor;
    }
    return result;
}
}   // namespace f4m_141e24230

// @f4 0x141e24550
namespace f4m_141e24550 {
struct PageFreeBlock {
    void* unk00;
    PageFreeBlock* next;
};

// A 2 MB page of equal blocks; its bookkeeping sits at the end of the page.
struct BlockPage {
    char blocks[0x1fffe0];
    BlockPage* prev;
    BlockPage* next;
    PageFreeBlock* freeList;
    unsigned short freeCount;
};

struct BlockPageAllocator {
    char pad00[0x98];
    BlockPage* decommitPage;
    char pad0a0[0x8];
    BlockPage* currentPage;
    BlockPage* firstFreePage;
    char pad0b8[0x4];
    int freeBlocks;
    char pad0c0[0x4];
    unsigned int committedBytes;
    char pad0c8[0x8];
    bool decommitEmptyPages;
};

// src: reasoned name (returns a block to its 2 MB page: free-list push, re-links a page that was full, decommits an emptied page)
void BlockPageAllocator_FreeBlock(BlockPageAllocator* allocator, PageFreeBlock* block, BlockPage* page)
{
    block->next = page->freeList;
    ++page->freeCount;
    page->freeList = block;
    ++allocator->freeBlocks;
    if (page->freeCount == 1) {
        BlockPage* next = page->next;
        if (next != page && page != allocator->currentPage) {
            next->prev = page->prev;
            page->prev->next = next;
            page->next = allocator->currentPage;
            page->prev = allocator->currentPage->prev;
            allocator->currentPage->prev->next = page;
            allocator->currentPage->prev = page;
            allocator->currentPage = page;
        }
        if (allocator->firstFreePage == 0) {
            allocator->firstFreePage = page;
        }
    } else if (page->freeCount == 0xff && allocator->decommitEmptyPages) {
        BlockPage* next = page->next;
        if (next != page && allocator->freeBlocks - 0xff > 0 && page == allocator->decommitPage) {
            if (page == allocator->firstFreePage) {
                allocator->firstFreePage = 0;
            }
            if (page == allocator->currentPage) {
                allocator->currentPage = next;
            }
            next->prev = page->prev;
            page->prev->next = next;
            allocator->decommitPage = (BlockPage*)((char*)allocator->decommitPage + 0x200000);
            VirtualFree(page, 0x200000, MEM_DECOMMIT);
            allocator->freeBlocks -= 0xff;
            allocator->committedBytes -= 0x200000;
        }
    }
}
}   // namespace f4m_141e24550

// @f4 0x141e246f0
namespace f4m_141e246f0 {
struct BlockPage;

struct PageFreeBlock
{
    PageFreeBlock* prev;        // 0x00
    PageFreeBlock* next;        // 0x08
    char pad10[8];
    uint16_t blockCount;        // 0x18
    uint16_t freeCount;         // 0x1a
};

struct PageList_141e246f0
{
    PageFreeBlock* head;        // 0x00
    PageFreeBlock* tail;        // 0x08
    uint32_t blockTotal;        // 0x10
    uint32_t pad14;
    uint32_t byteTotal;         // 0x18
};

struct BlockPageAllocator
{
    char pad00[0x78];
    char* base;                 // 0x78
};

void BlockPageAllocator_FreeBlock(BlockPageAllocator* a, PageFreeBlock* block, BlockPage* page);

void FUN_141e246f0(BlockPageAllocator* alloc, PageList_141e246f0* list)
{
    PageFreeBlock* first = list->head;
    if (!first)
        return;
    PageFreeBlock* cur = first;
    do {
        if (cur->freeCount == cur->blockCount) {
            PageFreeBlock* page = cur;
            PageFreeBlock* prev = page->prev;
            if (cur == prev) {
                cur = 0;
            } else {
                if (cur == first)
                    first = prev;
                cur = cur->next;
            }
            PageFreeBlock* next = page->next;
            if (next == page) {
                list->head = 0;
                list->tail = 0;
            } else {
                if (page == list->tail)
                    list->tail = 0;
                if (page == list->head)
                    list->head = next;
                next->prev = page->prev;
                page->prev->next = next;
            }
            uint32_t count = page->blockCount;
            page->next = 0;
            page->prev = 0;
            list->byteTotal -= 0x2000;
            list->blockTotal -= count;
            BlockPageAllocator_FreeBlock(alloc, page,
                (BlockPage*)((((char*)page - alloc->base) & 0xffffffffffe00000ULL) + (uintptr_t)alloc->base));
        } else {
            cur = cur->next;
        }
    } while (cur && cur != first);
}
}   // namespace f4m_141e246f0

// @f4 0x141e247e0
namespace f4m_141e247e0 {
struct Local20;

struct Local20
{
	unsigned char u0;
	char pad01[0x7];
};

extern unsigned int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(void*, void*);
void FUN_141b0eb00(void*, unsigned __int64, unsigned int, void*, unsigned __int64);

void FUN_141e247e0(unsigned __int64 auiArg0, unsigned int auiArg1, unsigned __int64 auiArg2)
{
	Local20 kLocal20;
	kLocal20.u0 = 0;
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
	}
	FUN_141b0eb00(DAT_1438cc980, auiArg0, (unsigned int)auiArg1, &kLocal20, auiArg2);
}
}   // namespace f4m_141e247e0

// @f4 0x141e24850
namespace f4m_141e24850 {
// True for 1024, 2048, 4096 and 8192.  src: reasoned name
// What the sizes are used for is not known yet.
bool IsSize1KTo8K(int size)
{
    switch (size) {
    case 0x400:
    case 0x800:
    case 0x1000:
    case 0x2000:
        return true;
    default:
        return false;
    }
}
}   // namespace f4m_141e24850

// @f4 0x141e24880
namespace f4m_141e24880 {
struct Bool_141e24880 {
    char value;
    Bool_141e24880(bool b) : value(b) {}
};

bool FUN_141b0e930(bool flag);

// Returns FUN_141b0e930's answer for `true` as a one-byte boolean returned by value.
Bool_141e24880 FUN_141e24880()
{
    return Bool_141e24880(FUN_141b0e930(true));
}
}   // namespace f4m_141e24880

// @f4 0x141e248c0
namespace f4m_141e248c0 {
void FUN_141e21cd0(void* apThis);

void* FUN_141e248c0(void* apThis)
{
	FUN_141e21cd0(apThis);
	return apThis;
}
}   // namespace f4m_141e248c0

// @f4 0x141e249b0
namespace f4m_141e249b0 {
extern __m128 DAT_142db9e00;
extern __m128 DAT_142db9e40;
extern __m128 DAT_142db9e50;
extern __m128 DAT_142db9e60;
extern __m128 DAT_142db9e70;
extern __m128i DAT_142db9ec0;
extern __m128 DAT_142db9dd0;
extern __m128 DAT_142db9de0;
extern __m128 DAT_142db9df0;
extern __m128 DAT_142db9eb0;
extern __m128 DAT_142db9e80;
extern __m128 DAT_142db9da0;
extern __m128 DAT_142db9db0;
extern __m128 DAT_142db9dc0;

// Four-lane math routine driven by constant tables.
__m128 FUN_141e249b0(const __m128* input)
{
    __m128 x = _mm_andnot_ps(DAT_142db9e00, *input);
    __m128 signBit = _mm_and_ps(DAT_142db9e00, *input);

    __m128 y = _mm_mul_ps(x, DAT_142db9e40);

    __m128i one = DAT_142db9ec0;
    __m128i two = _mm_add_epi32(one, one);
    __m128i four = _mm_add_epi32(two, two);
    __m128i quadrant = _mm_cvttps_epi32(y);
    quadrant = _mm_add_epi32(quadrant, one);
    quadrant = _mm_andnot_si128(one, quadrant);
    y = _mm_cvtepi32_ps(quadrant);
    __m128i swap = _mm_and_si128(quadrant, four);
    swap = _mm_slli_epi32(swap, 29);
    signBit = _mm_xor_ps(signBit, _mm_castsi128_ps(swap));

    __m128 reduce1 = DAT_142db9e50;
    __m128 reduce2 = DAT_142db9e60;
    __m128 reduce3 = DAT_142db9e70;
    reduce1 = _mm_mul_ps(y, reduce1);
    reduce2 = _mm_mul_ps(y, reduce2);
    reduce3 = _mm_mul_ps(y, reduce3);
    x = _mm_add_ps(x, reduce1);
    x = _mm_add_ps(x, reduce2);
    x = _mm_add_ps(x, reduce3);

    y = DAT_142db9dd0;
    __m128 z = _mm_mul_ps(x, x);
    y = _mm_mul_ps(y, z);
    y = _mm_add_ps(y, DAT_142db9de0);
    y = _mm_mul_ps(y, z);
    y = _mm_add_ps(y, DAT_142db9df0);
    y = _mm_mul_ps(y, z);
    y = _mm_mul_ps(y, z);
    __m128 half = _mm_mul_ps(z, DAT_142db9eb0);
    y = _mm_sub_ps(y, half);
    y = _mm_add_ps(y, DAT_142db9e80);

    __m128 y2 = DAT_142db9da0;
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, DAT_142db9db0);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, DAT_142db9dc0);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_mul_ps(y2, x);
    y2 = _mm_add_ps(y2, x);

    quadrant = _mm_and_si128(quadrant, two);
    quadrant = _mm_cmpeq_epi32(quadrant, _mm_setzero_si128());
    __m128 polyMask = _mm_castsi128_ps(quadrant);
    y2 = _mm_and_ps(polyMask, y2);
    y = _mm_andnot_ps(polyMask, y);
    y = _mm_or_ps(y, y2);

    y = _mm_min_ps(y, DAT_142db9e80);
    y = _mm_xor_ps(y, signBit);
    return y;
}
}   // namespace f4m_141e249b0

// @f4 0x141e24b00
namespace f4m_141e24b00 {
extern __m128 DAT_142db9e00;
extern __m128 DAT_142db9e40;
extern __m128 DAT_142db9e50;
extern __m128 DAT_142db9e60;
extern __m128 DAT_142db9e70;
extern __m128 DAT_142db9e80;
extern __m128i DAT_142db9ec0;
extern __m128 DAT_142db9da0;
extern __m128 DAT_142db9db0;
extern __m128 DAT_142db9dc0;
extern __m128 DAT_142db9dd0;
extern __m128 DAT_142db9de0;
extern __m128 DAT_142db9df0;
extern __m128 DAT_142db9eb0;

// Four-lane polynomial approximation of a periodic function of a scalar input.
__m128 FUN_141e24b00(float input)
{
    __m128 value = _mm_load_ss(&input);
    __m128 sign = _mm_and_ps(DAT_142db9e00, value);
    __m128 magnitude = _mm_andnot_ps(DAT_142db9e00, value);
    __m128i one = DAT_142db9ec0;
    __m128i two = _mm_add_epi32(one, one);
    __m128i four = _mm_add_epi32(two, two);
    __m128i quadrant = _mm_cvttps_epi32(_mm_mul_ps(DAT_142db9e40, magnitude));
    quadrant = _mm_andnot_si128(one, _mm_add_epi32(quadrant, one));
    __m128 steps = _mm_cvtepi32_ps(quadrant);
    __m128i flip = _mm_slli_epi32(_mm_and_si128(quadrant, four), 29);
    __m128i useSine = _mm_cmpeq_epi32(_mm_and_si128(quadrant, two), _mm_setzero_si128());
    __m128 reduced = _mm_add_ps(_mm_add_ps(_mm_add_ps(_mm_mul_ps(DAT_142db9e50, steps), magnitude),
        _mm_mul_ps(DAT_142db9e60, steps)), _mm_mul_ps(DAT_142db9e70, steps));
    __m128 square = _mm_mul_ps(reduced, reduced);
    __m128 cosPoly = _mm_add_ps(_mm_mul_ps(square, DAT_142db9dd0), DAT_142db9de0);
    cosPoly = _mm_add_ps(_mm_mul_ps(cosPoly, square), DAT_142db9df0);
    cosPoly = _mm_mul_ps(_mm_mul_ps(cosPoly, square), square);
    cosPoly = _mm_add_ps(_mm_sub_ps(cosPoly, _mm_mul_ps(square, DAT_142db9eb0)), DAT_142db9e80);
    __m128 sinPoly = _mm_add_ps(_mm_mul_ps(square, DAT_142db9da0), DAT_142db9db0);
    sinPoly = _mm_add_ps(_mm_mul_ps(sinPoly, square), DAT_142db9dc0);
    sinPoly = _mm_add_ps(_mm_mul_ps(_mm_mul_ps(sinPoly, square), reduced), reduced);
    __m128 mask = _mm_castsi128_ps(useSine);
    __m128 result = _mm_or_ps(_mm_and_ps(mask, sinPoly), _mm_andnot_ps(mask, cosPoly));
    result = _mm_min_ps(result, DAT_142db9e80);
    return _mm_xor_ps(result, _mm_xor_ps(_mm_castsi128_ps(flip), sign));
}

}   // namespace f4m_141e24b00

// @f4 0x141e24d30
namespace f4m_141e24d30 {
// An object with a float accumulator at +0x40.
struct Accumulator_141e24d30
{
	void* m_unk00;   // 00
	void* m_unk08;   // 08
	void* m_unk10;   // 10
	void* m_unk18;   // 18
	void* m_unk20;   // 20
	void* m_unk28;   // 28
	void* m_unk30;   // 30
	void* m_unk38;   // 38
	float m_value;   // 40

	void FUN_141e24d30(float a_delta);
	void FUN_141e24ef0();
};

// Adds to the accumulator, then lets FUN_141e24ef0 act on the new value.
void Accumulator_141e24d30::FUN_141e24d30(float a_delta)
{
	m_value += a_delta;
	FUN_141e24ef0();
}
}   // namespace f4m_141e24d30

// @f4 0x141e24d50
namespace f4m_141e24d50 {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    char unk30;
};

void* FUN_141e24d50(C* self)
{
    return &self->unk30;
}
}   // namespace f4m_141e24d50

// @f4 0x141e24ee0
namespace f4m_141e24ee0 {
class hclBSClothParameterizedWindAction;

unsigned int FUN_141e24ee0(const hclBSClothParameterizedWindAction*)
{
    return 0x1u;
}
}   // namespace f4m_141e24ee0

// @f4 0x141e24ef0
namespace f4m_141e24ef0 {
extern const __m128 DAT_142db9da0;
extern const __m128 DAT_142db9db0;
extern const __m128 DAT_142db9dc0;
extern const hkVector4f DAT_142db9dd0;
extern const __m128 DAT_142db9de0;
extern const __m128 DAT_142db9df0;
extern const __m128 DAT_142db9e00;
extern const __m128 DAT_142db9e40;
extern const __m128 DAT_142db9e50;
extern const __m128 DAT_142db9e60;
extern const __m128 DAT_142db9e70;
extern const __m128 DAT_142db9e80;
extern const hkVector4f DAT_142db9eb0;
extern const __m128 DAT_142db9ec0;
extern const float DAT_142c48d60;
extern const float DAT_142c49180;
extern const float DAT_142c49dd8;
extern const float DAT_142c4b1a0;

// hclSimpleWindAction::_updateAirVelocity
// src: PC_PDB_2019 0x141e24ef0
class hclSimpleWindAction
{
public:
    void _updateAirVelocity();

private:
    char m_action[16];           // hclAction base
    hkVector4f m_windDirection;  // 0x10
    float m_windMinSpeed;        // 0x20
    float m_windMaxSpeed;        // 0x24
    float m_windFrequency;       // 0x28
    float m_maximumDrag;         // 0x2c
    hkVector4f m_airVelocity;    // 0x30
    float m_currentTime;         // 0x40
};

void hclSimpleWindAction::_updateAirVelocity()
{
    // Angle of the wind oscillation at the current time.
    float phase = m_currentTime * m_windFrequency * DAT_142c49180 * DAT_142c49dd8;

    __m128 input = _mm_load_ss(&phase);
    __m128 signMask = DAT_142db9e00;
    __m128 signBits = _mm_and_ps(signMask, input);
    __m128 angle = _mm_andnot_ps(signMask, input);

    // Reduce the angle to the first quadrant and count the quadrant.
    __m128i one = _mm_castps_si128(DAT_142db9ec0);
    __m128i two = _mm_add_epi32(one, one);
    __m128i quad = _mm_andnot_si128(
        one,
        _mm_add_epi32(
            _mm_cvttps_epi32(_mm_mul_ps(DAT_142db9e40, angle)),
            one));
    __m128 quadF = _mm_cvtepi32_ps(quad);
    __m128i quadrantBits = _mm_and_si128(quad, two);

    __m128 xValue = _mm_add_ps(
        _mm_add_ps(
            _mm_add_ps(_mm_mul_ps(DAT_142db9e50, quadF), angle),
            _mm_mul_ps(DAT_142db9e60, quadF)),
        _mm_mul_ps(DAT_142db9e70, quadF));

    hkVector4f x;
    x.m_quad = xValue;
    hkVector4f x2;
    x2.setMul(x, x);

    // Taylor expansion of the cosine.
    hkVector4f halfX2;
    halfX2.setMul(x2, DAT_142db9eb0);
    hkVector4f cosine;
    cosine.setMul(x2, DAT_142db9dd0);
    cosine.m_quad = _mm_add_ps(cosine.m_quad, DAT_142db9de0);
    cosine.m_quad = _mm_mul_ps(cosine.m_quad, x2.m_quad);
    cosine.m_quad = _mm_add_ps(cosine.m_quad, DAT_142db9df0);
    cosine.m_quad = _mm_mul_ps(cosine.m_quad, x2.m_quad);
    cosine.m_quad = _mm_mul_ps(cosine.m_quad, x2.m_quad);
    cosine.m_quad = _mm_sub_ps(cosine.m_quad, halfX2.m_quad);
    cosine.m_quad = _mm_add_ps(cosine.m_quad, DAT_142db9e80);

    // Taylor expansion of the sine.
    hkVector4f sine;
    sine.m_quad = _mm_mul_ps(x2.m_quad, DAT_142db9da0);
    sine.m_quad = _mm_add_ps(sine.m_quad, DAT_142db9db0);
    sine.m_quad = _mm_mul_ps(sine.m_quad, x2.m_quad);
    sine.m_quad = _mm_add_ps(sine.m_quad, DAT_142db9dc0);
    sine.m_quad = _mm_mul_ps(sine.m_quad, x2.m_quad);
    sine.m_quad = _mm_mul_ps(sine.m_quad, x.m_quad);
    sine.m_quad = _mm_add_ps(sine.m_quad, x.m_quad);

    __m128i evenQuadrant = _mm_cmpeq_epi32(quadrantBits, _mm_setzero_si128());
    __m128 resultSign = _mm_xor_ps(
        _mm_castsi128_ps(_mm_slli_epi32(_mm_and_si128(_mm_add_epi32(two, two), quad), 29)),
        signBits);

    __m128 trig = _mm_or_ps(
        _mm_andnot_ps(_mm_castsi128_ps(evenQuadrant), cosine.m_quad),
        _mm_and_ps(sine.m_quad, _mm_castsi128_ps(evenQuadrant)));
    trig = _mm_min_ps(trig, DAT_142db9e80);
    trig = _mm_xor_ps(trig, resultSign);

    // Map the oscillation onto the wind speed range.
    float speed = (_mm_cvtss_f32(trig) + DAT_142c48d60) * DAT_142c4b1a0;
    speed = speed * (m_windMaxSpeed - m_windMinSpeed) + m_windMinSpeed;
    m_airVelocity.m_quad = _mm_mul_ps(_mm_set1_ps(speed), m_windDirection.m_quad);
}
}   // namespace f4m_141e24ef0
