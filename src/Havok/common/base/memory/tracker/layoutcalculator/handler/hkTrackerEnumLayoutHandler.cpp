// Functions of Havok/common/base/memory/tracker/layoutcalculator/handler/hkTrackerEnumLayoutHandler in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "shared/hkSubString.h"
#include "types/hkTrackerTypeTreeNode.h"
#include "types/hkTrackerLayoutCalculator.h"
#include "types/hkTrackerLayoutHandler.h"

// @f4 0x141ac6270  Havok/common/base/memory/tracker/layoutcalculator/handler/hkTrackerEnumLayoutHandler.cpp:17
// Empty stub: returns immediately without touching any state.
void hkTrackerEnumLayoutHandler_getReferences() {
}

// @f4 0x141ac6280  Havok/common/base/memory/tracker/layoutcalculator/handler/hkTrackerEnumLayoutHandler.cpp:22
// src: PC_PDB_2019 0x141ac6280





class hkTrackerEnumLayoutHandler : public hkTrackerLayoutHandler
{
public:
    virtual unsigned __int64 getSize(const hkTrackerTypeTreeNode* curType, hkTrackerLayoutCalculator* layoutCalc);
};

unsigned __int64 hkTrackerEnumLayoutHandler::getSize(const hkTrackerTypeTreeNode* curType,
                                                     hkTrackerLayoutCalculator* layoutCalc)
{
    const hkTrackerTypeTreeNode* containedType = curType->m_contains;
    const hkTrackerTypeTreeNode* nextType = containedType->m_next;
    return layoutCalc->calcTypeSize(nextType);
}
