// Functions of bnet/CustomArrayAllocator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <algorithm>
#include <cstring>
#include <new>
#include <type_traits>

// @f4 0x142682600
// One 0x48-byte record handed to the sub-object reset.  src: reasoned name
struct Record
{
    uint8_t m_auGap00[0x28];
    uint8_t m_auField28[0x20];
};

extern "C" void bnet_impl_Array_clear_ElementNode_CustomArrayAllocator(uint8_t* pField, uint32_t uiFlags);

// Resets every record of the batch, then forwards the batch to the owner's
// second virtual slot.  src: reasoned name
void bnet_CustomArrayAllocator_bnet_ElementNode_DeleteArray(void** ppOwner, Record* pRecords, uint64_t uiCount)
{
    if (uiCount != 0)
    {
        Record* pRecord = pRecords;
        for (uint64_t i = 0; i < uiCount; i++)
        {
            if (pRecord != 0)
                bnet_impl_Array_clear_ElementNode_CustomArrayAllocator(pRecord->m_auField28, 0);
            pRecord++;
        }
    }

    void* pOwner = *ppOwner;
    ((void (__fastcall*)(void*, Record*))(*(void***)pOwner)[1])(pOwner, pRecords);
}

// @f4 0x142682eb0
// Allocator interface whose first virtual allocates raw bytes.
struct LocalAllocator
{
    virtual void* Allocate(size_t uiSize) = 0;
};

// 16-byte pair of zero-initialized fields inside each entry.
struct Pair
{
    uint64_t uiFirst;
    uint64_t uiSecond;

    Pair() : uiFirst(0), uiSecond(0) {}
};

// 0x48-byte element: a state word (starts at 1) followed by four pairs.
struct Entry
{
    uint32_t uiState;
    Pair kPair08;
    Pair kPair18;
    Pair kPair28;
    Pair kPair38;

    Entry() : uiState(1) {}
};

struct Owner
{
    LocalAllocator* pAllocator;
};

// Allocates uiCount entries from the owner's allocator and constructs each one in place.
Entry* bnet_CustomArrayAllocator_bnet_ElementNode_NewArray(Owner* pOwner, size_t uiCount)
{
    Entry* pEntries = (Entry*)pOwner->pAllocator->Allocate(uiCount * sizeof(Entry));
    Entry* pEntry = pEntries;
    for (size_t n = uiCount; n; --n, ++pEntry)
    {
        new (pEntry) Entry;
    }
    return pEntries;
}
