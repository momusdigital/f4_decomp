#include "f4_common.h"
#include "TESObjectREFR.h"
#include "Workshop_ExtraData.h"
#include "BSTSingletonImplicit.h"

// src: reasoned name from the built-in actor value registry.
class ActorValue {
public:
    enum BuiltinValue { kPowerGenerated = 104, kBuiltinValueCount };
    ActorValueInfo* builtinValues[kBuiltinValueCount];
};


namespace PowerUtils {

// src: PC_PDB_2019 0x1401fc360
bool ItemInterruptsPower(TESObjectREFR& arRefr);

// src: reasoned names for the grid adjacency table and cached powered form IDs.
struct GridAdjacencyTable {
    uint64_t hashPolicyData;
    unsigned int entryCount;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int lastFree;
    const void* sentinel;
    uint64_t allocationData;
    void* entries;
};

class PowerGrid {
public:
    bool ContainsNode(TESObjectREFR* apNode); // src: PC_PDB_2019 0x140241910
    GridAdjacencyTable connections;
    BSTArray<unsigned int, BSTArrayHeapAllocator> generators;
    float capacity;
    float load;
    BSTArray<unsigned int, BSTArrayHeapAllocator> poweredItems;
};

}

// src: reasoned name for an iterator over the occupied range of a heap array.
template <class T>
struct HeapArrayIterator {
    T* position;
    HeapArrayIterator(T* first) : position(first) {}
    T& operator*() const { return *position; }
    void operator++() { ++position; }
    bool operator!=(const HeapArrayIterator& other) const { return position != other.position; }
};

template <class T>
inline HeapArrayIterator<const T> begin(const BSTArray<T, BSTArrayHeapAllocator>& array)
{
    return array.size == 0 ? nullptr : static_cast<const T*>(array.data);
}

template <class T>
inline HeapArrayIterator<const T> end(const BSTArray<T, BSTArrayHeapAllocator>& array)
{
    return array.size == 0 ? nullptr : static_cast<const T*>(array.data) + array.size;
}

namespace {

// src: reasoned name for the first matching item index.
template <class T>
inline unsigned int FindItemIndex(const BSTArray<T, BSTArrayHeapAllocator>& array, const T& item)
{
    const unsigned int notFound = static_cast<unsigned int>(-1);
    unsigned int found = notFound;
    if (array.size != 0) {
        for (unsigned int index = 0; index < array.size && found == notFound; ++index) {
            if (static_cast<const T*>(array.data)[index] == item) {
                found = index;
            }
        }
    }
    return found;
}

}

// src: PC_PDB_2019 0x1401f7840
bool Workshop::ExtraData::IsPowered(TESObjectREFR& arRefr)
{
    const ActorValueInfo& powerGenerated =
        *BSTSingletonImplicit<ActorValue>::QInstance().builtinValues[ActorValue::kPowerGenerated];
    if (arRefr.GetBaseActorValue(powerGenerated) > 0.0f && !PowerUtils::ItemInterruptsPower(arRefr)) {
        return true;
    }

    for (PowerUtils::PowerGrid* grid : PowerGridA) {
        // Q14: Check the complete address in the signed pointer representation.
        const intptr_t address = reinterpret_cast<intptr_t>(grid);
        if ((address < 0 || address > 0) && grid->ContainsNode(&arRefr)) {
            bool powered = false;
            if (grid) {
                const unsigned int formID = arRefr.iFormID;
                if (grid->poweredItems.size != 0) {
                    powered = FindItemIndex(grid->poweredItems, formID) < static_cast<unsigned int>(-1);
                }
            }
            return powered;
        }
    }
    return false;
}
