// src/f4staging/f4blk_140030000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <string.h>
#include "BSScrapArray.h"

// @f4 0x140033510
namespace f4m_140033510 {
struct SortedRange {
    char pad[0x10];
    unsigned int count;
};

unsigned int FUN_1400333c0(SortedRange* range, void* items, unsigned int low, unsigned int high);

void FUN_140033510(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = FUN_1400333c0(range, items, low, high);
        if (split != 0) {
            FUN_140033510(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}
}   // namespace f4m_140033510

// @f4 0x1400335a0
namespace f4m_1400335a0 {
extern "C" void FUN_141b107a0(uint32_t*, uint32_t, uint32_t);
uint32_t FUN_1400335a0(uint32_t* a1, uint32_t a2)
{
    uint32_t out;
    FUN_141b107a0(&out, *a1, a2);
    return out;
}
}   // namespace f4m_1400335a0

// @f4 0x1400335c0
namespace f4m_1400335c0 {
extern "C" void FUN_141b107a0(uint32_t*, uint32_t, uint32_t);
uint32_t FUN_1400335c0(uint32_t* a1, uint32_t a2, uint32_t a3)
{
    uint32_t out;
    FUN_141b107a0(&out, *a1, a2);
    return out;
}
}   // namespace f4m_1400335c0

// @f4 0x1400335e0
namespace f4m_1400335e0 {
struct FixedString
{
    const char* text;

    bool operator==(const FixedString& other) const
    {
        return text == other.text;
    }
};

struct SmallStringArray
{
    uint32_t capacityAndFlags;
    union
    {
        FixedString local[1];
        FixedString* heap;
    };
    uint32_t count;
};

const FixedString& FUN_140035370(const SmallStringArray* array, uint32_t index);

bool FUN_1400335e0(const SmallStringArray* expected, const SmallStringArray* actual)
{
    const uint32_t actualCount = actual->count;
    const uint32_t expectedCount = expected->count;
    if (actualCount == expectedCount)
    {
        bool matches = true;
        for (uint32_t index = 0; index < expectedCount && matches; ++index)
        {
            matches = false;
            for (uint32_t other = 0; other < actualCount && !matches; ++other)
            {
                const FixedString* entries = (actual->capacityAndFlags & 0x80000000) ? actual->local : actual->heap;
                const FixedString& candidate = entries[other];
                matches = FUN_140035370(expected, index) == candidate;
            }
        }
        return matches;
    }
    return false;
}
}   // namespace f4m_1400335e0

// @f4 0x1400336a0
namespace f4m_1400336a0 {
struct ElementList
{
    void* vtable;       // 0x00
    void** items;       // 0x08
    uint32_t unused10;  // 0x10
    uint32_t unused14;  // 0x14
    uint32_t count;     // 0x18
};

struct PackedList
{
    uint32_t flags;     // 0x00
    uint32_t unused04;  // 0x04
    void* items;        // 0x08
    uint32_t count;     // 0x10
};

bool FUN_1400336a0(ElementList* left, PackedList* right)
{
    uint32_t rightCount = right->count;
    uint32_t leftCount = left->count;
    if (rightCount == leftCount)
    {
        bool allFound = true;
        for (uint32_t i = 0; i < leftCount; ++i)
        {
            if (!allFound)
                break;
            allFound = false;
            for (uint32_t j = 0; j < rightCount; ++j)
            {
                if (allFound)
                    break;
                void** rightItems = (right->flags & 0x80000000u)
                    ? reinterpret_cast<void**>(&right->items)
                    : *reinterpret_cast<void***>(&right->items);
                allFound = (left->items[i] == rightItems[j]);
            }
        }
        return allFound;
    }
    return false;
}
}   // namespace f4m_1400336a0

// @f4 0x140033750
namespace f4m_140033750 {
struct Record;

struct RecordSet
{
    void* allocator;
    Record** records;
    size_t capacity;
    uint32_t count;
};

struct SmallRecordSet
{
    uint32_t storageFlags;
    union
    {
        Record* inlineRecords[1];
        Record** heapRecords;
    };
    uint32_t count;

    Record* At(uint32_t index) const
    {
        return ((storageFlags & 0x80000000) ? inlineRecords : heapRecords)[index];
    }
};

bool FUN_140033750(const RecordSet* left, const SmallRecordSet* right)
{
    const uint32_t rightCount = right->count;
    const uint32_t leftCount = left->count;
    if (rightCount == leftCount)
    {
        bool matches = true;
        for (uint32_t index = 0; index < leftCount && matches; ++index)
        {
            matches = false;
            for (uint32_t candidateIndex = 0; candidateIndex < rightCount && !matches; ++candidateIndex)
                matches = left->records[index] == right->At(candidateIndex);
        }
        return matches;
    }
    return false;
}
}   // namespace f4m_140033750

// @f4 0x1400337f0
namespace f4m_1400337f0 {
// One animation sub-graph entry of the array, 112 bytes.  // src: PDB 1.10.155
struct SubGraphData
{
    unsigned char pad00[0x68];
    unsigned short OwnedRaceIndex;  // src: PDB 1.10.155
    unsigned char pad6A[6];
};

// The removal predicate: the race index whose sub-graph goes away.  // src: PC_PDB_2019
struct SubGraphRemoveFunctor
{
    unsigned int indexForRace;
};

// BSTArray<SubGraphData, BSTArrayHeapAllocator>  // src: PC_PDB_2019
struct SubGraphArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Iteration guard kept in memory by the original loop.  // src: reasoned
struct IterState
{
    volatile unsigned int marker;
};

// BSTArray<SubGraphData, BSTArrayHeapAllocator>::DestructItems  // src: PC_PDB_2019
void FUN_140035ce0(SubGraphArray* apArray, unsigned int auiStartIndex, unsigned int auiCount);
void FUN_141b10d10(BSTArrayBase* base, void* data, unsigned int dst, unsigned int src, unsigned int count,
                   unsigned int itemSize);

// BSTArray<SubGraphData,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_40e38f26af1abd738c14f692b03e1f6b> >
// src: PC_PDB_2019 0x1400337f0
void FUN_1400337f0(SubGraphArray* apArray, const SubGraphRemoveFunctor* apFunctor, bool abRemoveFast)
{
    unsigned int iterFlags = 0;
    IterState state;
    state.marker = 0;
    SubGraphData* pCursor;
    if (apArray->base.size == 0)
        pCursor = nullptr;
    else
        pCursor = (SubGraphData*)apArray->allocator.data;

    for (;;)
    {
        iterFlags |= 1u;
        unsigned int size = apArray->base.size;
        SubGraphData* pEnd;
        if (size == 0)
            pEnd = nullptr;
        else
            pEnd = (SubGraphData*)apArray->allocator.data + size;
        bool bNotAtEnd = pCursor != pEnd;
        if ((iterFlags & 1u) != 0)
            iterFlags &= ~1u;
        if (!bNotAtEnd)
            break;

        if (pCursor->OwnedRaceIndex == apFunctor->indexForRace)
        {
            if (abRemoveFast)
            {
                unsigned int index = (unsigned int)(((const char*)pCursor - (const char*)apArray->allocator.data) / 0x70);
                unsigned int toRemove = 1;
                unsigned int remaining = size - index - 1;
                if (remaining < toRemove)
                    toRemove = remaining;
                FUN_140035ce0(apArray, index, 1);
                apArray->base.MoveItems(apArray->allocator.data, index, apArray->base.size - toRemove, toRemove, 0x70);
                if (--apArray->base.size == 0)
                {
                    pCursor = nullptr;
                    continue;
                }
                pCursor = (SubGraphData*)apArray->allocator.data + index;
                continue;
            }

            unsigned int index = (unsigned int)(((const char*)pCursor - (const char*)apArray->allocator.data) / 0x70);
            if (size == 1)
            {
                if (apArray->allocator.data != nullptr)
                {
                    FUN_140035ce0(apArray, 0, 1);
                    apArray->base.size = 0;
                    pCursor = nullptr;
                    continue;
                }
            }
            else
            {
                FUN_140035ce0(apArray, index, 1);
                apArray->base.MoveItems(apArray->allocator.data, index, index + 1, apArray->base.size - index - 1, 0x70);
                --apArray->base.size;
            }
            if (apArray->base.size == 0)
            {
                pCursor = nullptr;
                continue;
            }
            pCursor = (SubGraphData*)apArray->allocator.data + index;
            continue;
        }

        ++pCursor;
    }
}
}   // namespace f4m_1400337f0

// @f4 0x140033c50
namespace f4m_140033c50 {
struct HashEntry
{
    uint32_t key;
    uint32_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

uint32_t FUN_140033c50(HashTable* table, HashEntry* entries, uint32_t hash,
                   const uint32_t& key, uint32_t* const& removedValue)
{
    bool removed = false;
    if (entries)
    {
        HashEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next)
        {
            const uint32_t lookupKey = key;
            HashEntry* previous = nullptr;
            do
            {
                if (entry->key == lookupKey)
                {
                    removed = true;
                    *removedValue = entry->value;
                    HashEntry* next = entry->next;
                    HashEntry* chainEnd = table->chainEnd;
                    if (next == chainEnd)
                    {
                        if (previous)
                        {
                            previous->next = chainEnd;
                        }
                        entry->next = nullptr;
                    }
                    else
                    {
                        entry->next = nullptr;
                        memcpy_s(entry, sizeof(HashEntry), next, sizeof(HashEntry));
                        next->next = nullptr;
                    }
                    ++table->freeCount;
                }
                else
                {
                    previous = entry;
                    entry = entry->next;
                }
            }
            while (!removed && entry != table->chainEnd);
        }
    }
    return removed;
}
}   // namespace f4m_140033c50

// @f4 0x140033dd0
namespace f4m_140033dd0 {
extern BSFixedString* FUN_141b41d70(BSFixedString*, const BSFixedString&);

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class Arg> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, Arg aP0);
};

template<> template<>
// src: PC_PDB_2019 0x140033dd0
void BSTArray<BSFixedString, BSScrapArrayAllocator>::ConstructItems<const BSFixedString&>(
    unsigned aiStartIndex, unsigned aiCount, const BSFixedString& aP0)
{
    BSFixedString* next = static_cast<BSFixedString*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next) {
        if (next)
            FUN_141b41d70(next, aP0);
    }
}
}   // namespace f4m_140033dd0
