// The heap allocator's accessors are inlined by the game's code.
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiPoint3.h"
#include <new>

class TESObjectCELL;

// Copies the three coordinates of a_src into a_dst.
inline void CopyPoint(NiPoint3& a_dst, const NiPoint3& a_src)
{
    a_dst.x = a_src.x;
    a_dst.y = a_src.y;
    a_dst.z = a_src.z;
}

namespace NVFlex
{
    struct SpawnCreatureEvent
    {
        SpawnCreatureEvent(const SpawnCreatureEvent& a_other)
            : cell(a_other.cell), creatureName(a_other.creatureName)
        {
            CopyPoint(origin, a_other.origin);
            CopyPoint(velocity, a_other.velocity);
        }

        TESObjectCELL* cell;        // 0x00
        const char* creatureName;   // 0x08
        NiPoint3 origin;            // 0x10
        NiPoint3 velocity;          // 0x1C
    };
}

template <> class BSTArray<NVFlex::SpawnCreatureEvent, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    unsigned int Add(const NVFlex::SpawnCreatureEvent& aValue);
};

// src: PC_PDB_2019 0x14026a440
unsigned int BSTArray<NVFlex::SpawnCreatureEvent, BSTArrayHeapAllocator>::Add(const NVFlex::SpawnCreatureEvent& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    unsigned int uiIndex = AddUninitialized(functor, QAllocSize(), sizeof(NVFlex::SpawnCreatureEvent));
    if (uiIndex != -1) {
        NVFlex::SpawnCreatureEvent* pItem = static_cast<NVFlex::SpawnCreatureEvent*>(QBuffer()) + uiIndex;
        if (pItem)
            new (pItem) NVFlex::SpawnCreatureEvent(aValue);
    }
    return uiIndex;
}
