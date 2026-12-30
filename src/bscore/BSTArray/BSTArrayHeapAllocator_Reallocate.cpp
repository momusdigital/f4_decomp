#include <string.h>
#include "BSTArray.h"
#include "MemoryManager.h"

// src: PC_PDB_2019 0x141b11070
bool BSTArrayHeapAllocator::Reallocate(uint32_t aiMinNewSizeInItems, uint32_t aiFrontCopyCount, uint32_t aiShiftCount, uint32_t aiBackCopyCount, uint32_t aiElemSize)
{
    uint32_t newCapacity = capacity * 2 > aiMinNewSizeInItems ? capacity * 2 : aiMinNewSizeInItems;
    bool result;

    if (!data) {
        uint32_t count = newCapacity > 4 ? newCapacity : 4;
        void* block = MemoryManager::Instance().Allocate(count * aiElemSize, 0, false);
        data = block;
        if (block)
            capacity = count;
        result = block != 0;
    } else {
        char* newData = static_cast<char*>(MemoryManager::Instance().Allocate(newCapacity * aiElemSize, 0, false));
        result = newData != 0;
        if (result) {
            if (aiFrontCopyCount)
                memmove_s(newData, aiFrontCopyCount * aiElemSize, data, aiFrontCopyCount * aiElemSize);
            if (aiBackCopyCount)
                memmove_s(newData + (aiFrontCopyCount + aiShiftCount) * aiElemSize, aiBackCopyCount * aiElemSize,
                          static_cast<char*>(data) + aiFrontCopyCount * aiElemSize, aiBackCopyCount * aiElemSize);
            void* oldData = data;
            MemoryManager::Instance().Deallocate(oldData, false);
            data = newData;
            capacity = newCapacity;
        }
    }
    return result;
}
