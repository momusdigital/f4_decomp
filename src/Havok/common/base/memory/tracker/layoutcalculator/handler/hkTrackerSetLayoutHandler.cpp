// Functions of Havok/common/base/memory/tracker/layoutcalculator/handler/hkTrackerSetLayoutHandler in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "shared/hkSubString.h"
#include "types/hkTrackerLayoutHandler.h"
#include "types/hkTrackerTypeTreeNode.h"
#include "types/hkTrackerLayoutBlock.h"
#include "types/hkTrackerLayoutCalculator.h"
#include "types/hkTrackerTypeTreeCache.h"

// @f4 0x141ac61a0  Havok/common/base/memory/tracker/layoutcalculator/handler/hkTrackerSetLayoutHandler.cpp:18





struct hkTrackerLayoutCalculatorLayout
{
    char pad00[0x30];
    hkTrackerTypeTreeCache* m_typeCache;
    char pad38[0x28];
};

struct hkTrackerTypeTreeNodeLayout
{
    int m_type;
    char pad04[4];
    hkSubString m_name;
    int m_dimension;
    char pad1c[4];
    const hkTrackerTypeTreeNodeLayout* m_contains;
    const hkTrackerTypeTreeNodeLayout* m_next;
};

extern const char str_hkArray[];

extern "C" hkTrackerTypeTreeNodeLayout* hkTrackerTypeTreeCache_newNode(hkTrackerTypeTreeCache* cache, int type);
extern "C" const char* hkTrackerTypeTreeCache_newText(hkTrackerTypeTreeCache* cache, const char* text);
extern "C" void hkSubString_operator_assign(hkSubString* substring, const char* text);
extern "C" void hkTrackerLayoutCalculator_getReferencesRecursive(hkTrackerLayoutCalculator* calculator, hkTrackerLayoutBlock* curBlock, const void* curData, const hkTrackerTypeTreeNode* curType, hkArray<const hkTrackerLayoutBlock*, hkContainerTempAllocator>& newBlocks);

class hkTrackerSetLayoutHandler : public hkTrackerLayoutHandler
{
public:
    virtual void getReferences(hkTrackerLayoutBlock* curBlock, const void* curData, const hkTrackerTypeTreeNode* curType, hkTrackerLayoutCalculator* layoutCalc, hkArray<const hkTrackerLayoutBlock*, hkContainerTempAllocator>& newBlocks);
};

// src: PC_PDB_2019 0x141ac61a0
void hkTrackerSetLayoutHandler::getReferences(hkTrackerLayoutBlock* curBlock, const void* curData, const hkTrackerTypeTreeNode* curType, hkTrackerLayoutCalculator* layoutCalc, hkArray<const hkTrackerLayoutBlock*, hkContainerTempAllocator>& newBlocks)
{
    hkTrackerLayoutCalculatorLayout* calc = (hkTrackerLayoutCalculatorLayout*)layoutCalc;
    hkTrackerTypeTreeCache* cache = calc->m_typeCache;
    const hkTrackerTypeTreeNodeLayout* contains = ((const hkTrackerTypeTreeNodeLayout*)curType)->m_contains;
    hkTrackerTypeTreeNodeLayout* node = hkTrackerTypeTreeCache_newNode(cache, hkTrackerTypeTreeNode::TYPE_CLASS_TEMPLATE);
    node->m_contains = contains;
    hkSubString_operator_assign(&node->m_name, hkTrackerTypeTreeCache_newText(cache, str_hkArray));
    hkTrackerLayoutCalculator_getReferencesRecursive(layoutCalc, curBlock, curData, (const hkTrackerTypeTreeNode*)node, newBlocks);
}

// @f4 0x141ac6240  Havok/common/base/memory/tracker/layoutcalculator/handler/hkTrackerSetLayoutHandler.cpp:37
// Returns the fixed layout size reported for this handler.
unsigned int hkTrackerSetLayoutHandler_getSize()
{
    return 24u;
}
