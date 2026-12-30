// Functions of bssystem/BSFixedString in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "Setting.h"
#include <string.h>

// @f4 0x141b433a0  bssystem/BSFixedString.cpp:544
// Files the allocations of a scope under one memory context.
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

namespace BSStringPool {

class Entry {
public:
    static Entry* Allocate(unsigned int auiStringLength, unsigned int auiLenInBytesWithNull);

    Entry* pLeft;
    unsigned int uiFlags;
    unsigned __int64 uiLengthOrPtr;
};

}

// src: PC_PDB_2019 0x141b433a0
// A new, zeroed string pool entry with room for the string after it, filed under memory context 6.
BSStringPool::Entry* BSStringPool::Entry::Allocate(unsigned int auiStringLength, unsigned int auiLenInBytesWithNull)
{
    MemoryContextScope kContext(6);
    const unsigned __int64 uiSize = auiLenInBytesWithNull + sizeof(Entry);
    Entry* pEntry = static_cast<Entry*>(MemoryManager::Instance().Allocate(uiSize, 0, false));
    memset(pEntry, 0, uiSize);
    pEntry->uiLengthOrPtr = auiStringLength;
    return pEntry;
}
