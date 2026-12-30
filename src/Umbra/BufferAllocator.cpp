// Functions of Umbra/BufferAllocator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <string.h>
#include <stddef.h>
#include <stdint.h>
#include <algorithm>
#include <intrin.h>

// @f4 0x14291fb60
struct Object {
    char data[0x80];
    int32_t index;     // 80
    uint32_t count;    // 84
    uint32_t capacity; // 88
};

// Clears the object with no index and a capacity of 1024.
Object* Umbra_BufferAllocator_ctor(Object* object)
{
    memset(object, 0, 0x84);
    object->index = -1;
    object->count = 0;
    object->capacity = 0x400;
    return object;
}

// @f4 0x14291fdb0
namespace ns_Umbra_BufferAllocator_allocate {
int Umbra_BufferAllocator_findFreeRun(void* object, int size);

namespace Umbra
{
    // Private stand-in until include/ has the type; fields are named by their offsets, the bitmap by its use.
    class BufferAllocator
    {
    public:
        // src: PDB 1.10.155 (function name)
        void* allocate(int size, bool allocFromTop);

    private:
        int bitmap[33];
        int unknown084;
        int unknown088;
        int unknown08C;
        uint8_t unknown090[32];
    };

    void* BufferAllocator::allocate(int size, bool allocFromTop)
    {
        int start;
        int end;

        int freeCount = unknown088 - unknown084;
        if (freeCount < size)
        {
            while (freeCount < size && unknown084 > 0)
            {
                int pos = unknown084 - 1;
                if ((bitmap[pos >> 5] & (1u << (pos & 31))) != 0)
                    break;
                --unknown084;
                ++freeCount;
            }
        }

        if (allocFromTop && freeCount >= size)
        {
            start = (unknown088 -= size);
        }
        else
        {
            if (freeCount >= size)
            {
                start = unknown084;
                end = start + size;
                unknown084 = end;
            }
            else
            {
                start = Umbra_BufferAllocator_findFreeRun(this, size);
                if (start == -1)
                    return NULL;
                end = start + size;
                unknown084 = std::max(unknown084, end);
            }

            unsigned int firstMask = ~((1u << (start & 31)) - 1u);
            int remaining = end - start;
            int* wordPtr = &bitmap[start >> 5];

            if (firstMask != 0xFFFFFFFFu && (start >> 5) != (end >> 5))
            {
                *wordPtr |= static_cast<int>(firstMask);
                ++wordPtr;
                remaining += (start & 31) - 32;
                firstMask = 0xFFFFFFFFu;
            }

            unsigned int wordCount = static_cast<unsigned int>(remaining >> 5);
            memset(wordPtr, 0xFF, wordCount * 4);

            if ((remaining & 31) != 0)
            {
                unsigned int lastMask = ((1u << (end & 31)) - 1u) & firstMask;
                wordPtr[wordCount] |= static_cast<int>(lastMask);
            }
        }

        return &unknown090[start << 5];
    }
}
}   // namespace ns_Umbra_BufferAllocator_allocate

// @f4 0x14291ff20
namespace ns_Umbra_BufferAllocator_allocateBuffer {
struct Rect
{
    uint32_t left;
    uint32_t top;
    uint32_t right;
    unsigned int bottom;
};

struct Bounds
{
    uint8_t left;
    uint8_t top;
    uint8_t right;
    uint8_t bottom;
    uint32_t unk04;
    void* buffer;
};

struct AllocContext
{
    uint8_t unk00[0x8090];
    void* fallbackBuffer;
    bool Umbra_BufferAllocator_allocateBuffer(Bounds* bounds,
                   const Rect* rect, uint8_t flags);
};

extern "C" void* Umbra_BufferAllocator_allocate(AllocContext* context, size_t byteCount, uint32_t flags);

bool AllocContext::Umbra_BufferAllocator_allocateBuffer(Bounds* bounds,
                   const Rect* rect, uint8_t flags)
{
    int32_t area = (rect->bottom - rect->top) * (rect->right - rect->left);

    bounds->left = (uint8_t)rect->left;
    bounds->top = (uint8_t)rect->top;
    bounds->right = (uint8_t)rect->right;
    bounds->bottom = (uint8_t)rect->bottom;

    int64_t scaled = (int64_t)area * 4 + 31;
    size_t byteCount = (uint64_t)scaled >> 5;
    void* buffer = Umbra_BufferAllocator_allocate(this, byteCount, flags);
    bounds->buffer = buffer;

    if (buffer == 0)
    {
        bounds->buffer = this->fallbackBuffer;
        return false;
    }
    return true;
}
}   // namespace ns_Umbra_BufferAllocator_allocateBuffer

// @f4 0x1429206f0
namespace ns_Umbra_BufferAllocator_expandBuffer {
// src: reasoned (pool of 16-byte slots; freeSlots is bound in the symbol map)
struct UmbraPoolSlot
{
    __m128 bits;
};

struct UmbraSlotRect
{
    uint8_t bounds[4];  // min x, min y, max x, max y
    UmbraPoolSlot* slots;
    ~UmbraSlotRect() {}
};

struct UmbraSlotPool
{
    void freeSlots(UmbraPoolSlot* slots, int count);
    uint8_t storage[0x8090];
    UmbraPoolSlot* emptySlots;  // 0x8090
};

// src: reasoned (reference-returning min/max as in the Umbra runtime)
template <class T> inline const T& min2(const T& a, const T& b) { return a > b ? b : a; }
template <class T> inline const T& max2(const T& a, const T& b) { return a < b ? b : a; }

extern "C" bool Umbra_BufferAllocator_allocateBuffer(UmbraSlotPool* pool, UmbraSlotRect* rect, const int* bounds, bool flag);
UmbraPoolSlot* Umbra_BufferAllocator_allocate(UmbraSlotPool* pool, int count, bool flag) throw();
void Umbra_RasterOps_expandBlit(UmbraSlotRect* rect, const UmbraSlotRect* old);

// src: reasoned (grows a slot rectangle to cover the given bounds)
bool Umbra_BufferAllocator_expandBuffer(UmbraSlotPool* pool, UmbraSlotRect* rect, const int* bounds, bool flag)
{
    if (rect->slots == NULL)
    {
        bool ok = Umbra_BufferAllocator_allocateBuffer(pool, rect, bounds, flag);
        if ((ok & ok))
        {
            float* slot = (float*)rect->slots;
            int count = ((rect->bounds[3] - rect->bounds[1]) * (rect->bounds[2] - rect->bounds[0]) + 3) >> 2;
            __m128 zero = _mm_setzero_ps();
            while (count--)
            {
                _mm_store_ps(slot, zero);
                slot += 4;
            }
        }
        return ok;
    }

    int oldBounds[4];
    oldBounds[3] = rect->bounds[3];
    oldBounds[2] = rect->bounds[2];
    oldBounds[0] = rect->bounds[0];
    oldBounds[1] = rect->bounds[1];
    const int& b3 = bounds[3];
    const int& b2 = bounds[2];
    const int& b1 = bounds[1];
    const int& b0 = bounds[0];
    int newBounds[4];
    newBounds[0] = min2(oldBounds[0], b0);
    newBounds[1] = min2(oldBounds[1], b1);
    newBounds[2] = max2(oldBounds[2], b2);
    newBounds[3] = max2(oldBounds[3], b3);

    if (newBounds[0] == oldBounds[0] && newBounds[1] == oldBounds[1] &&
        newBounds[2] == oldBounds[2] && newBounds[3] == oldBounds[3])
        return true;

    UmbraSlotRect old = *rect;
    UmbraPoolSlot* oldSlots = old.slots;
    for (int i = 0; i < 4; i++)
        rect->bounds[i] = (uint8_t)newBounds[i];

    if (rect->slots != pool->emptySlots)
    {
        int oldCount = (int)(((oldBounds[3] - oldBounds[1]) * (oldBounds[2] - oldBounds[0]) * sizeof(uint32_t) + 31) / 32);
        int newCount = (int)(((newBounds[3] - newBounds[1]) * (newBounds[2] - newBounds[0]) * sizeof(uint32_t) + 31) / 32);
        if (newCount > oldCount)
        {
            rect->slots = Umbra_BufferAllocator_allocate(pool, newCount, flag);
            if (rect->slots == NULL)
            {
                rect->slots = pool->emptySlots;
                pool->freeSlots(oldSlots, oldCount);
                return false;
            }
        }

        Umbra_RasterOps_expandBlit(rect, &old);
        if (rect->slots != old.slots)
            pool->freeSlots(old.slots, oldCount);
        return true;
    }
    return false;
}
}   // namespace ns_Umbra_BufferAllocator_expandBuffer

// @f4 0x1429209b0
// Target: Umbra_BufferAllocator_findFreeRun (161 bytes)
// Finds the first run of `count` clear bits in a fixed bit array (bit count stored at +0x88).

int Umbra_BufferAllocator_findFreeRun(unsigned int* bits, int count)
{
    int pos = 0;
    int run = 0;
    int nWords = *(int*)((char*)bits + 0x88) >> 5;
    for (int i = 0; i < nWords; ++i) {
        unsigned int w = bits[i];
        if (run >= count)
            return pos;
        if (w == 0) {
            run += 32;
        } else if (w == 0xFFFFFFFF) {
            run = 0;
            pos = (i + 1) * 32;
        } else {
            do {
                unsigned long c;
                _BitScanForward(&c, w);
                run += c;
                if (run >= count)
                    return pos;
                w >>= c;
                pos += run;
                run = 0;
                _BitScanForward(&c, ~w);
                w >>= c;
                pos += c;
            } while (w);
            run = (-pos) & 31;
        }
    }
    return -1;
}

// @f4 0x142924c50
namespace ns_Umbra_BufferAllocator_release {
// Umbra fixed-size slot pool: a bit per 32-byte slot marks it used; slotsEnd is one past the last used slot.
struct __declspec(align(16)) UmbraPoolSlot
{
    uint8_t data[32];
};

struct UmbraSlotPool
{
    uint32_t usedBits[33];  // 0x00
    int slotsEnd;                // 0x84
    UmbraPoolSlot slots[1];      // 0x90

    void freeSlots(UmbraPoolSlot* first, int count);
};

static __forceinline void clearBitRange(uint32_t* bits, int start, int end)
{
    uint32_t* word = bits + (start >> 5);
    int shift = start & 31;
    int left = end - start;
    uint32_t mask = ~((1u << shift) - 1);
    if (mask != 0xFFFFFFFF && ((end ^ start) & ~31) != 0)
    {
        *word++ &= ~mask;
        left += shift - 32;
        mask = 0xFFFFFFFF;
    }
    while (left >= 32)
    {
        *word++ = 0;
        left -= 32;
    }
    if (left != 0)
        *word &= ~(((1u << (end & 31)) - 1) & mask);
}

// src: reasoned name (Umbra slot pool release; clears the used bits of count slots starting at first)
void UmbraSlotPool::freeSlots(UmbraPoolSlot* first, int count)
{
    int index = (int)((char*)first - (char*)slots) >> 5;
    if (index >= slotsEnd)
        return;
    int end = index + count;
    clearBitRange(usedBits, index, end);
    if (end == slotsEnd)
        slotsEnd = index;
}
}   // namespace ns_Umbra_BufferAllocator_release

// @f4 0x142924d30
namespace ns_Umbra_BufferAllocator_releaseBuffer {
struct UmbraPoolSlot;

// src: PC_PDB_2019 0x142924d30
struct UmbraAreaRef
{
    uint8_t m_x0;
    uint8_t m_y0;
    uint8_t m_x1;
    uint8_t m_y1;
    uint32_t m_unknown04;
    UmbraPoolSlot* m_pSlot;
};

class UmbraSlotPool
{
public:
    void freeSlots(UmbraPoolSlot* apSlot, int aiCount);

    void Umbra_BufferAllocator_releaseBuffer(const UmbraAreaRef& aArea);

private:
    char m_unknown000[0x8090];
    UmbraPoolSlot* m_pUnusedSlotHead;
};

void UmbraSlotPool::Umbra_BufferAllocator_releaseBuffer(const UmbraAreaRef& aArea)
{
    UmbraPoolSlot* pSlot = aArea.m_pSlot;
    if (!pSlot || pSlot == m_pUnusedSlotHead)
        return;
    int b[4];
    b[0] = aArea.m_x0;
    b[1] = aArea.m_y0;
    b[2] = aArea.m_x1;
    b[3] = aArea.m_y1;
    const int slots = (b[2] - b[0]) * (b[3] - b[1]);
    freeSlots(pSlot, (int)(((unsigned __int64)((__int64)slots * 4) + 0x1f) >> 5));
}
}   // namespace ns_Umbra_BufferAllocator_releaseBuffer
