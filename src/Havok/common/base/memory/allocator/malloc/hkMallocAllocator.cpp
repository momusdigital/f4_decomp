// Functions of Havok/common/base/memory/allocator/malloc/hkMallocAllocator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include <malloc.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "BSTArray.h"
#include "types/hkMallocAllocator.h"

// @f4 0x1417fb100  Havok/common/base/memory/allocator/malloc/hkMallocAllocator.cpp:170
struct Object {
    uint32_t unk00;
    uint32_t unk04;
    int32_t size;
    int32_t used;
    int32_t peak;
};

void* hkMallocAllocator_blockAlloc(Object* allocator, int32_t size)
{
    int32_t previous = _InterlockedExchangeAdd((long*)&allocator->used, size);
    uint32_t total = (uint32_t)previous + (uint32_t)size;
    if (total > (uint32_t)allocator->peak)
        allocator->peak = allocator->used;

    return _aligned_malloc(size, allocator->size);
}

// @f4 0x1417fb130  Havok/common/base/memory/allocator/malloc/hkMallocAllocator.cpp:181
namespace ns_hkMallocAllocator_blockFree {
extern "C" __declspec(dllimport) void _aligned_free(void* p);


struct hkMallocAllocator : hkMemoryAllocator {
    virtual void blockFree(void* p, int numBytes);

    int m_align;
    long m_currentUsed;
    unsigned int m_peakUse;
};

// src: PC_PDB_2019 0x1417fb130
void hkMallocAllocator::blockFree(void* p, int numBytes) {
    _InterlockedExchangeAdd(&m_currentUsed, -numBytes);
    _aligned_free(p);
}
}   // namespace ns_hkMallocAllocator_blockFree

// @f4 0x1417fb150  Havok/common/base/memory/allocator/malloc/hkMallocAllocator.cpp:188
namespace ns_hkMallocAllocator_getMemoryStatistics {
// src: PC_PDB_2019 0x1417fb150

// The Havok memory allocator classes are not part of the shared headers, so the part of them
// this override needs is declared here.


// The allocator that hands every request to the C runtime, tracking the usage itself.
class hkMallocAllocator : public hkMemoryAllocator
{
public:
    virtual void getMemoryStatistics(MemoryStatistics& u) const;

    int m_align;                   // 0x08
    unsigned int m_currentUsed;    // 0x0c
    unsigned int m_peakUse;        // 0x10
};

// Reports the bytes in use and the peak, which is all this allocator tracks.
void hkMallocAllocator::getMemoryStatistics(MemoryStatistics& u) const
{
    u.m_allocated = m_currentUsed;
    u.m_peakInUse = m_peakUse;
}
}   // namespace ns_hkMallocAllocator_getMemoryStatistics

// @f4 0x1417fb170  Havok/common/base/memory/allocator/malloc/hkMallocAllocator.cpp:199

int hkMallocAllocator::getAllocatedSize(void const *, int arg1) const
{
    return arg1;
}

// @f4 0x1417fb180  Havok/common/base/memory/allocator/malloc/hkMallocAllocator.cpp:194
struct Record
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
};
void hkMallocAllocator_resetPeakMemoryStatistics(Record* record)
{
    record->unk10 = record->unk0c;
}

// @f4 0x1417fb190  Havok/common/base/memory/allocator/malloc/hkMallocAllocator.h:26
namespace ns_hkMallocAllocator_ctor {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

class hkMallocAllocator
{
public:
    virtual void* unknown008();
    virtual void blockAlloc();
    virtual void* blockFree();
    virtual void bufAlloc();
    virtual void* bufFree();
    virtual void bufRealloc();
    virtual void blockAllocBatch();
    virtual void blockFreeBatch();
    virtual void getMemoryStatistics();
    virtual void getAllocatedSize();
    virtual void resetPeakMemoryStatistics();

    int align;
    unsigned int currentUsed;
    unsigned int peakUse;

    hkMallocAllocator(int value) : align(value), currentUsed(0), peakUse(0) {}
};

hkMallocAllocator hkMallocAllocator_ctor(int align)
{
    return hkMallocAllocator(align);
}
}   // namespace ns_hkMallocAllocator_ctor

// @f4 0x1417fb1b0
void hkMemoryAllocator_dtor();

void hkMallocAllocator_dtor(void)
{
    hkMemoryAllocator_dtor();
    return;
}

// @f4 0x1417fb1c0
void hkMemoryAllocator_dtor(void*);

void* hkMallocAllocator_scalar_deleting_dtor(void* apArg1)
{
    hkMemoryAllocator_dtor(apArg1);
    return apArg1;
}

// @f4 0x142ae1ea0  Havok/common/base/memory/allocator/malloc/hkMallocAllocator.cpp:11
void atexit_s_defaultMallocAllocator();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_s_defaultMallocAllocator()
{
    atexit_atonexit(atexit_s_defaultMallocAllocator);
}

// @f4 0x142bfcab0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char s_defaultMallocAllocator;
void hkMemoryAllocator_dtor(void *object);

void atexit_s_defaultMallocAllocator() { hkMemoryAllocator_dtor(&s_defaultMallocAllocator); }
