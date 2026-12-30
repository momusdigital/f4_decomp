// Functions of bsmain/BSFurnitureMarker in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include <cstdlib>
#include <new>
#include "BSTArray.h"
#include "NiObject.h"
#include <stdlib.h>
#include "NiPoint3.h"
#include "types/NiCloningProcess.h"
#include "types/BGSKeyword.h"
#include "types/BSFurnitureMarker.h"
#include "NiExtraData.h"

// @f4 0x141cc66d0  bsmain/BSFurnitureMarker.cpp:58
namespace ns_BSFurnitureMarkerUtils_GetFurnitureAnimationFilterName {
class BSFixedString
{
public:
    explicit BSFixedString(const char* text);

private:
    const void* entry;
};

enum FurnitureAnimationFilterTypes : unsigned int
{
    FirstFurnitureAnimationFilter = 1
};

extern BSFixedString BSFixedString_QEmptyString_empty;
extern BSFixedString BSFurnitureMarkerUtils_FurnitureAnimationFilterNames[];
extern unsigned int BSFixedString_QEmptyString_local_static_guard;
extern const char str_empty[];

extern "C" void atexit_BSFixedString_QEmptyString_empty();

namespace BSFurnitureMarkerUtils
{
// src: PC_PDB_2019 0x141cc66d0
const BSFixedString& GetFurnitureAnimationFilterName(FurnitureAnimationFilterTypes aeFilterType)
{
    const unsigned int filterCount = 5;
    unsigned int index = 0;
    unsigned int filter = FirstFurnitureAnimationFilter;
    do
    {
        if (filter == aeFilterType)
            break;
        filter = _rotl(filter, 1);
        ++index;
    } while (index < filterCount);

    if (index < filterCount)
        return BSFurnitureMarkerUtils_FurnitureAnimationFilterNames[index];

    const unsigned int initialized = BSFixedString_QEmptyString_local_static_guard;
    if (!(initialized & 1))
    {
        BSFixedString_QEmptyString_local_static_guard = initialized | 1;
        new (&BSFixedString_QEmptyString_empty) BSFixedString(str_empty);
        std::atexit(atexit_BSFixedString_QEmptyString_empty);
    }
    return BSFixedString_QEmptyString_empty;
}
}
}   // namespace ns_BSFurnitureMarkerUtils_GetFurnitureAnimationFilterName

// @f4 0x141cc6860  bsmain/BSFurnitureMarker.cpp:104
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS



namespace
{
    // src: modding community (BSTArray over the shared allocator and base)
    template <class T>
    class MarkerArray : public BSTArrayHeapAllocator, public BSTArrayBase
    {
    public:
        T& operator[](uint32_t auiIndex) const { return static_cast<T*>(data)[auiIndex]; }

        // Grows the block to hold at least the count.
        void Reserve(uint32_t auiCount)
        {
            if (auiCount > capacity)
                SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(this), capacity, auiCount, sizeof(T));
        }

        // Appends a copy of the item.
        void Add(const T& arItem)
        {
            uint32_t uiIndex;
            {
                BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kFunctor(this);
                uiIndex = AddUninitialized(kFunctor, capacity, sizeof(T));
            }
            if (uiIndex != uint32_t(-1))
                new (&static_cast<T*>(data)[uiIndex]) T(arItem);
        }
    };
}


// src: PC_PDB_2019 (BSFurnitureMarkerNode: the markers at 0x18)
class BSFurnitureMarkerNode : public NiExtraData
{
public:
    void CopyMembers(BSFurnitureMarkerNode* apDest, NiCloningProcess& arCloning);

    MarkerArray<BSFurnitureMarker> kMarkers;   // 0x18
};

// Copies the extra data and appends this node's markers to the clone's.
// src: PC_PDB_2019 0x141cc6860
void BSFurnitureMarkerNode::CopyMembers(BSFurnitureMarkerNode* apDest, NiCloningProcess& arCloning)
{
    NiExtraData::CopyMembers(apDest, arCloning);
    const uint32_t uiCount = kMarkers.size;
    MarkerArray<BSFurnitureMarker>& rDestMarkers = apDest->kMarkers;
    rDestMarkers.Reserve(rDestMarkers.size + uiCount);
    for (uint32_t i = 0; i < uiCount; ++i)
        rDestMarkers.Add(kMarkers[i]);
}
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
