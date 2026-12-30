// Functions of Havok/common/base/memory/tracker/layoutcalculator/handler/hkTrackerPadSpuLayoutHandler in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkTrackerLayoutCalculator.h"
#include "types/hkTrackerLayoutBlock.h"
#include "types/hkTrackerTypeTreeNode.h"

class hkTrackerPadSpuLayoutHandler;
// @f4 0x141ac5eb0  Havok/common/base/memory/tracker/layoutcalculator/handler/hkTrackerPadSpuLayoutHandler.cpp:17

void hkTrackerLayoutCalculator_getReferencesRecursive(void* apCalc, void* apBlock, const void* apData, const hkTrackerTypeTreeNode* apType, void* apArray);

// src: PC_PDB_2019 0x141ac5eb0
void hkTrackerPadSpuLayoutHandler_getReferences(hkTrackerPadSpuLayoutHandler* apThis, hkTrackerLayoutBlock* curBlock, const void* curData, const hkTrackerTypeTreeNode* curType, hkTrackerLayoutCalculator* layoutCalc, void* newBlocks)
{
    hkTrackerLayoutCalculator_getReferencesRecursive(layoutCalc, curBlock, curData, curType->m_contains, newBlocks);
}

// @f4 0x141ac5ed0  Havok/common/base/memory/tracker/layoutcalculator/handler/hkTrackerPadSpuLayoutHandler.cpp:28
// Virtual slot 1 of CombatBlackboardMember<CombatBlackboardMemberBase, NiPointer<CombatCoverLocation>>:
// a constant accessor returning 8.
int hkTrackerPadSpuLayoutHandler_getSize()
{
    return 8;
}

// @f4 0x141ac5ee0  Havok/common/base/types/hkBaseTypes.h:873
// src: PC_PDB_2019 0x141ac5ee0  void*& hkPadSpu<void*>::ref() const
struct hkPadSpu_void_ref
{
    hkPadSpu_void_ref();
};

hkPadSpu_void_ref::hkPadSpu_void_ref()
{
}
