// Functions of Havok/common/base/memory/allocator/hkMemoryAllocator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>
#include "havok_base.h"

// @f4 0x14174c980  Havok/common/base/memory/allocator/hkMemoryAllocator.cpp:19
namespace ns_hkMemoryAllocator_dtor {
struct hkMemoryAllocator;

struct hkMemoryAllocator
{
    void* m0; // +0x0
};

extern unsigned char hkMemoryAllocator_vftable[];

void* hkMemoryAllocator_dtor(hkMemoryAllocator* apArg1)
{
    apArg1->m0 = hkMemoryAllocator_vftable;
    return hkMemoryAllocator_vftable;
}
}   // namespace ns_hkMemoryAllocator_dtor

// @f4 0x14174c9a0  Havok/common/base/memory/allocator/hkMemoryAllocator.cpp:23
struct Object2;


struct Object2
{
    int m0; // +0x0
};


void hkMemoryAllocator_bufAlloc(hkMemoryAllocator* apArg1, Object2* apArg2)
{
    apArg1->blockAlloc(apArg2->m0);
}

// @f4 0x14174c9c0  Havok/common/base/memory/allocator/hkMemoryAllocator.cpp:31
namespace hkMemUtil
{
    void memCpy(void* dst, const void* src, int nbytes);
}


// src: PC_PDB_2019 0x14174c9c0
void* hkMemoryAllocator::bufRealloc(void* pold, int oldNumBytes, int& reqBytesInOut)
{
    void* pnew = bufAlloc(reqBytesInOut);
    if (pnew)
    {
        int n = oldNumBytes < reqBytesInOut ? oldNumBytes : reqBytesInOut;
        hkMemUtil::memCpy(pnew, pold, n);
    }
    bufFree(pold, oldNumBytes);
    return pnew;
}

// @f4 0x14174ca40  Havok/common/base/memory/allocator/hkMemoryAllocator.cpp:42

void hkMemoryAllocator::blockAllocBatch(void** ptrsOut, int numPtrs, int blockSize)
{
    for (int i = 0; i < numPtrs; ++i)
    {
        ptrsOut[i] = blockAlloc(blockSize);
    }
}

// @f4 0x14174cab0  Havok/common/base/memory/allocator/hkMemoryAllocator.cpp:49
struct Receiver
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10(void* item, int value) = 0;
};

void hkMemoryAllocator_blockFreeBatch(Receiver* receiver, void** items, uint32_t count, int value)
{
    if ((int)count <= 0)
        return;

    void** cursor = items;
    size_t remaining = count;

    do {
        void* item = *cursor;
        if (item != 0)
            receiver->unk10(item, value);
        cursor += 1;
        --remaining;
    } while (remaining != 0);
}
