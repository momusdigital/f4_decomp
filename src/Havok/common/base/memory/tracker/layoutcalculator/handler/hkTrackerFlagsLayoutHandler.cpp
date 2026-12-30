// Functions of Havok/common/base/memory/tracker/layoutcalculator/handler/hkTrackerFlagsLayoutHandler in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141ac6250  Havok/common/base/memory/tracker/layoutcalculator/handler/hkTrackerFlagsLayoutHandler.cpp:17
// Empty stub: returns immediately without touching any state.
void hkTrackerFlagsLayoutHandler_getReferences() {
}

// @f4 0x141ac6260  Havok/common/base/memory/tracker/layoutcalculator/handler/hkTrackerFlagsLayoutHandler.cpp:22
// Havok's tracker layout types; the shared headers do not carry them yet.

class hkTrackerTypeTreeNode;
class hkTrackerLayoutCalculator;

// The type record a tracker node points at.
struct hkTrackerTypeInfo
{
    uint8_t m_unused00[0x28];              // 0x00
    const hkTrackerTypeTreeNode* m_pType;  // 0x28
};

// One node of the tracker type tree.
class hkTrackerTypeTreeNode
{
public:
    uint8_t m_unused00[0x20];   // 0x00
    hkTrackerTypeInfo* m_pInfo; // 0x20
};

// Computes the size of one tracker node's type.
class hkTrackerLayoutCalculator
{
public:
    uint64_t calcTypeSize(const hkTrackerTypeTreeNode* node);
};

class hkTrackerFlagsLayoutHandler
{
public:
    virtual uint64_t getSize(const hkTrackerTypeTreeNode* node, hkTrackerLayoutCalculator* calc) const;
};

// src: PC_PDB_2019 0x141ac6260
uint64_t hkTrackerFlagsLayoutHandler::getSize(const hkTrackerTypeTreeNode* curType, hkTrackerLayoutCalculator* layoutCalc) const
{
    const hkTrackerTypeTreeNode* const pType = curType->m_pInfo->m_pType;
    return layoutCalc->calcTypeSize(pType);
}
