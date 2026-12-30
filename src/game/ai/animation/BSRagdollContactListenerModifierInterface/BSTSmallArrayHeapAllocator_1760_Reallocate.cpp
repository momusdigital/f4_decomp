#include "f4_common.h"
#include "BSTArray.h"

// The part of a small-buffer array block that does not depend on the buffer size.  src: modding community (Buffout 4 PDB)
class BSTSmallArrayHeapAllocatorCore {
public:
    // BSTSmallArrayHeapAllocatorCore::Reallocate  // src: modding community (Buffout 4 PDB)
    bool BSTSmallArrayHeapAllocatorCore_Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize, uint32_t localSize);
};

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
};

// Moves the items into a block with room for minCount (local or on the heap).  src: modding community (Buffout 4 PDB)
template <>
bool BSTSmallArrayHeapAllocator<1760>::Reallocate(uint32_t auiMinNewSizeInItems, uint32_t auiFrontCopyCount, uint32_t auiShiftCount, uint32_t auiBackCopyCount, uint32_t auiElemSize)
{
    return BSTSmallArrayHeapAllocatorCore_Reallocate(auiMinNewSizeInItems, auiFrontCopyCount, auiShiftCount, auiBackCopyCount, auiElemSize, 1760);
}
