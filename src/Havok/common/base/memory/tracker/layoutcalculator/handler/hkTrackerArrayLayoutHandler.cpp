// Functions of Havok/common/base/memory/tracker/layoutcalculator/handler/hkTrackerArrayLayoutHandler in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141ac4c40  Havok/common/base/memory/tracker/layoutcalculator/handler/hkTrackerArrayLayoutHandler.cpp:17
namespace ns_hkTrackerArrayLayoutHandler_getReferences {
struct hkSubString {
    const char *m_start;
    const char *m_end;
    hkBool operator==(const char *) const;
};
class hkTrackerTypeTreeNode {
  public:
    enum Type {
        TYPE_UNKNOWN,
        TYPE_POINTER,
        TYPE_REFERENCE,
        TYPE_CLASS_TEMPLATE,
        TYPE_INT8,
        TYPE_INT16,
        TYPE_INT32,
        TYPE_INT64,
        TYPE_UINT8,
        TYPE_UINT16,
        TYPE_UINT32,
        TYPE_UINT64,
        TYPE_FLOAT32,
        TYPE_FLOAT64,
        TYPE_BOOL,
        TYPE_VOID,
        TYPE_NAMED,
        TYPE_ENUM,
        TYPE_CLASS,
        TYPE_ARRAY,
        TYPE_INT_VALUE
    };
    Type m_type;
    hkSubString m_name;
    int m_dimension;
    const hkTrackerTypeTreeNode *m_contains;
    const hkTrackerTypeTreeNode *m_next;
};

struct hkTrackerLayoutBlock {
    const hkTrackerTypeTreeNode *m_type;
    const void *m_start;
    hk_size_t m_size;
    int m_arraySize;
    hkArray<const void *> m_references;

    void *operator new(hk_size_t n) { return hkMemoryRouter::getInstance().heap().blockAlloc(int(n)); }
    void operator delete(void *p) {
        hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkTrackerLayoutBlock));
    }
    hkTrackerLayoutBlock(const hkTrackerTypeTreeNode *type, const void *start, hk_size_t size)
        : m_type(type), m_start(start), m_size(size), m_arraySize(-1) {}
};
extern hkContainerTempAllocator::Allocator hkContainerTempAllocator_s_alloc;
typedef hkArray<const hkTrackerLayoutBlock *, hkContainerTempAllocator> BlockList;
class hkTrackerTypeTreeCache {
  public:
    const hkTrackerTypeTreeNode *newNamedNode(hkTrackerTypeTreeNode::Type, const char *, hkBool);
};
class hkTrackerTypeLayout;
class hkTrackerLayoutCalculator : public hkReferencedObject {
  public:
    hkPointerMap<const hkTrackerTypeTreeNode *, const hkTrackerTypeLayout *> m_layoutMap;
    hkPointerMap<const hkTrackerTypeTreeNode *, int> m_reportedType;
    hkTrackerTypeTreeCache *m_typeCache;
    hk_size_t calcTypeSize(const hkTrackerTypeTreeNode *);
    void getReferencesRecursive(hkTrackerLayoutBlock *, const void *, const hkTrackerTypeTreeNode *,
                                BlockList &);
};
class hkTrackerArrayLayoutHandler {
  public:
    virtual void getReferences(hkTrackerLayoutBlock *curBlock, const void *curData,
                               const hkTrackerTypeTreeNode *curType, hkTrackerLayoutCalculator *layoutCalc,
                               BlockList &newBlocks);
};

// src: PC_PDB_2019 0x141ac4c40
void hkTrackerArrayLayoutHandler::getReferences(hkTrackerLayoutBlock *curBlock, const void *curData,
                                                const hkTrackerTypeTreeNode *curType,
                                                hkTrackerLayoutCalculator *layoutCalc, BlockList &newBlocks) {
    hkTrackerTypeTreeCache *cache = layoutCalc->m_typeCache;
    const hkTrackerTypeTreeNode *element = curType->m_contains;
    hk_size_t elementSize = layoutCalc->calcTypeSize(element);
    const char *data;
    int count, capacity;
    hkTrackerLayoutBlock *block = 0;
    if (curType->m_name == "hkInplaceArray") {
        const hkArrayBase<char> *array = static_cast<const hkArrayBase<char> *>(curData);
        data = array->begin();
        count = array->getSize();
        capacity = array->getCapacity();
        if (capacity > 0) {
            block = curBlock;
            if (data != reinterpret_cast<const char *>(array + 1)) {
                hk_size_t size = capacity * elementSize;
                curBlock->m_references.pushBack(data);
                const hkTrackerTypeTreeNode *type =
                    cache->newNamedNode(hkTrackerTypeTreeNode::TYPE_NAMED, "buffer_hkInplaceArray", false);
                block = new hkTrackerLayoutBlock(type, data, size);
                newBlocks._pushBack(hkContainerTempAllocator_s_alloc, block);
            }
        }
    } else if (curType->m_name == "hkSmallArray") {
        const hkSmallArray<char> *array = static_cast<const hkSmallArray<char> *>(curData);
        data = array->begin();
        count = array->getSize();
        capacity = array->getCapacity();
        if (capacity > 0) {
            hk_size_t size = capacity * elementSize;
            curBlock->m_references.pushBack(data);
            const hkTrackerTypeTreeNode *type =
                cache->newNamedNode(hkTrackerTypeTreeNode::TYPE_NAMED, "buffer_hkSmallArray", false);
            block = new hkTrackerLayoutBlock(type, data, size);
            newBlocks._pushBack(hkContainerTempAllocator_s_alloc, block);
        }
    } else {
        const hkArrayBase<char> *array = static_cast<const hkArrayBase<char> *>(curData);
        data = array->begin();
        count = array->getSize();
        capacity = array->getCapacity();
        if (capacity > 0) {
            hk_size_t size = capacity * elementSize;
            curBlock->m_references.pushBack(data);
            const hkTrackerTypeTreeNode *type =
                cache->newNamedNode(hkTrackerTypeTreeNode::TYPE_NAMED, "buffer_hkArray", false);
            block = new hkTrackerLayoutBlock(type, data, size);
            newBlocks._pushBack(hkContainerTempAllocator_s_alloc, block);
        }
    }
    for (int i = 0; i < count; ++i, data += elementSize)
        layoutCalc->getReferencesRecursive(block, data, element, newBlocks);
}
}   // namespace ns_hkTrackerArrayLayoutHandler_getReferences

// @f4 0x141ac4ed0  Havok/common/base/memory/tracker/layoutcalculator/handler/hkTrackerArrayLayoutHandler.cpp:100
namespace ns_hkTrackerArrayLayoutHandler_getSize {

struct hkSubString
{
    hkBool operator==(const char* s) const;
    const char* m_start;
    const char* m_end;
};

class hkTrackerTypeTreeNode
{
public:
    int m_type;
    hkSubString m_name;
    int m_dimension;
    const hkTrackerTypeTreeNode* m_contains;
    const hkTrackerTypeTreeNode* m_next;
};

class hkTrackerLayoutCalculator
{
public:
    uint64_t calcTypeSize(const hkTrackerTypeTreeNode* type);
};

class hkTrackerLayoutHandler
{
public:
    virtual void slot0();
    virtual void slot1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void getReferences();
    virtual uint64_t getSize(const hkTrackerTypeTreeNode* curType, hkTrackerLayoutCalculator* layoutCalc);
};

class hkTrackerArrayLayoutHandler : public hkTrackerLayoutHandler
{
public:
    virtual uint64_t getSize(const hkTrackerTypeTreeNode* curType, hkTrackerLayoutCalculator* layoutCalc);
};

// src: PC_PDB_2019 0x141ac4ed0
uint64_t hkTrackerArrayLayoutHandler::getSize(const hkTrackerTypeTreeNode* curType, hkTrackerLayoutCalculator* layoutCalc)
{
    if (curType->m_name == "hkInplaceArray")
    {
        uint64_t size = layoutCalc->calcTypeSize(curType->m_contains);
        return size * curType->m_contains->m_next->m_dimension + 0x10;
    }
    curType->m_name == "hkSmallArray";
    return 0x10;
}
}   // namespace ns_hkTrackerArrayLayoutHandler_getSize
