#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "types/hkTrackerTypeTreeCache.h"

class hkTrackerTypeTreeNode
{
public:
    enum Type
    {
        TYPE_NAMED = 16
    };
};


class hkTrackerLayoutCalculator : public hkReferencedObject
{
public:
    char m_typeMaps[0x20];
    hkRefPtr<hkTrackerTypeTreeCache> m_typeCache;
};

struct hkTrackerLayoutBlock
{
    const hkTrackerTypeTreeNode* m_type;
    const void* m_start;
    hk_size_t m_size;
    int m_arraySize;
    hkArray<const void*, hkContainerHeapAllocator> m_references;

    hkTrackerLayoutBlock(const hkTrackerTypeTreeNode* type, const void* start, hk_size_t size)
        : m_type(type), m_start(start), m_size(size), m_arraySize(-1)
    {
    }

    void* operator new(hk_size_t size)
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(size));
    }
};

class hkTrackerStringPtrLayoutHandler
{
public:
    virtual void getReferences(hkTrackerLayoutBlock* curBlock, const void* curData,
                               const hkTrackerTypeTreeNode*, hkTrackerLayoutCalculator* layoutCalc,
                               hkArray<const hkTrackerLayoutBlock*, hkContainerTempAllocator>& newBlocks);
};

// src: PC_PDB_2019 0x141ac53c0
void hkTrackerStringPtrLayoutHandler::getReferences(
    hkTrackerLayoutBlock* curBlock, const void* curData, const hkTrackerTypeTreeNode*,
    hkTrackerLayoutCalculator* layoutCalc,
    hkArray<const hkTrackerLayoutBlock*, hkContainerTempAllocator>& newBlocks)
{
    hkTrackerTypeTreeCache* typeCache = layoutCalc->m_typeCache.val();
    const hkStringPtr* string = static_cast<const hkStringPtr*>(curData);
    if (string)
    {
        curBlock->m_references.pushBack(*string);
        if (reinterpret_cast<hkUlong>(string->m_stringAndFlag) & hkStringPtr::OWNED_FLAG)
        {
            const hkTrackerTypeTreeNode* bufferType = typeCache->newNamedNode(
                hkTrackerTypeTreeNode::TYPE_NAMED, "buffer_hkStringPtr", false);
            newBlocks.pushBack(new hkTrackerLayoutBlock(
                bufferType, string->cString(), static_cast<hk_size_t>(string->getLength() + 1)));
        }
    }
}
