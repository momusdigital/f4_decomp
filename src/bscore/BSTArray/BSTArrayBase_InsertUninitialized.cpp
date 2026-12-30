#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"

// src: PC_PDB_2019 0x141b10e10
bool BSTArrayBase::InsertUninitialized(const IAllocatorFunctor& arFunctor, void* apBuffer,
                                       uint32_t auiAllocSize, uint32_t auiIndex, uint32_t auiElemSize)
{
    bool inserted;
    if (auiIndex == size)
    {
        uint32_t index = size;
        if (size < auiAllocSize)
        {
            ++size;
        }
        else
        {
            index = UINT32_MAX;
            if (auiAllocSize == 0)
            {
                if (arFunctor.Allocate(1, auiElemSize))
                {
                    index = 0;
                    size = 1;
                }
            }
            else if (arFunctor.Reallocate(size + 1, size, 0, 0, auiElemSize))
            {
                ++size;
                index = size - 1;
            }
        }
        inserted = index != UINT32_MAX;
    }
    else
    {
        if (size == auiAllocSize)
        {
            inserted = arFunctor.Reallocate(size + 1, auiIndex, 1, size - auiIndex, auiElemSize);
            if (!inserted)
                return inserted;
        }
        else
        {
            char* buffer = static_cast<char*>(apBuffer);
            const uint32_t bytes = (size - auiIndex) * auiElemSize;
            memmove_s(buffer + (auiIndex + 1) * auiElemSize, bytes,
                      buffer + auiIndex * auiElemSize, bytes);
            inserted = true;
        }
        ++size;
    }
    return inserted;
}
