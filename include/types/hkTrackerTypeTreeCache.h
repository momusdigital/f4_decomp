// hkTrackerTypeTreeCache: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkFreeList.h"

class hkBool;
struct hkSubString;
class hkTrackerTypeTreeNode;

class hkTrackerTypeTreeCache : public hkReferencedObject
{
public:
    virtual ~hkTrackerTypeTreeCache();
    const hkTrackerTypeTreeNode *getTypeExpressionTree(const char *) const;
    hkBool getTypeExpressionTree(const char *, const hkTrackerTypeTreeNode **) const;
    void setTypeExpressionTree(const char *, const hkTrackerTypeTreeNode *);
    hkTrackerTypeTreeNode *newNode(int);
    const hkTrackerTypeTreeNode *newNamedNode(int, const char *, hkBool);
    const hkTrackerTypeTreeNode *newNamedNode(int, const hkSubString &, hkBool);
    const hkTrackerTypeTreeNode *getNamedNode(const char *) const;
    const char *newText(const char *);

    const hkTrackerTypeTreeNode *m_builtInTypes[21];   // 0x10
    hkFreeList m_nodeFreeList;   // 0xb8
    __declspec(align(8)) uint8_t m_textMap[0x18];   // hkStorageStringMap<int,hkContainerHeapAllocator>, 0x128
    __declspec(align(8)) uint8_t m_namedTypeMap[0x18];   // hkStringMap<hkTrackerTypeTreeNode const *,hkContainerHeapAllocator>, 0x140
    __declspec(align(8)) uint8_t m_expressionTypeMap[0x18];   // hkStringMap<hkTrackerTypeTreeNode const *,hkContainerHeapAllocator>, 0x158

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void clear();
};   // 0x170
