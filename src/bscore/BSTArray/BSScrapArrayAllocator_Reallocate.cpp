#include "BSScrapArray.h"
#include "MemoryManager.h"
#include <string.h>
#include "types/ScrapHeap.h"


static __forceinline bool AllocateBuffer(BSScrapArrayAllocator* apAllocator, uint32_t auiSizeInItems, uint32_t aElemSize)
{
    bool bSuccess = false;
    apAllocator->heap = MemoryManager::Instance().GetThreadScrapHeap();
    apAllocator->data = apAllocator->heap->Allocate(auiSizeInItems * aElemSize, 8);
    if (apAllocator->data) {
        apAllocator->capacity = auiSizeInItems;
        bSuccess = true;
    }
    return bSuccess;
}

// src: PC_PDB_2019 0x141b11360
bool BSScrapArrayAllocator::Reallocate(uint32_t aMinNewSizeInItems, uint32_t aFrontCopyCount, uint32_t aShiftCount, uint32_t aBackCopyCount, uint32_t aElemSize)
{
    uint32_t uiNewSize = aMinNewSizeInItems;
    if (capacity * 2 > uiNewSize)
        uiNewSize = capacity * 2;
    bool bSuccess;
    if (!data) {
        bSuccess = AllocateBuffer(this, uiNewSize, aElemSize);
    } else {
        void* pNewBuffer = heap->Allocate(uiNewSize * aElemSize, 8);
        bSuccess = pNewBuffer != 0;
        if (bSuccess) {
            if (aFrontCopyCount)
                memmove_s(pNewBuffer, aFrontCopyCount * aElemSize, data, aFrontCopyCount * aElemSize);
            if (aBackCopyCount)
                memmove_s(static_cast<char*>(pNewBuffer) + (aFrontCopyCount + aShiftCount) * aElemSize, aBackCopyCount * aElemSize,
                          static_cast<char*>(data) + aFrontCopyCount * aElemSize, aBackCopyCount * aElemSize);
            heap->Deallocate(data);
            data = pNewBuffer;
            capacity = uiNewSize;
        }
    }
    return bSuccess;
}
