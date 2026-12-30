// hkcdDynamicSimdTree: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkCriticalSection.h"
#include "types/hkcdSimdTree.h"

class hkAabb;

struct hkcdDynamicSimdTree : public hkcdSimdTree
{
public:
    virtual ~hkcdDynamicSimdTree();
    void clear(bool);
    int allocateLeaf();
    void releaseLeaf(int);
    virtual void checkIntegrity() const;
    void getLeafAabb(int, hkAabb *) const;
    int insertLeaf(int, const hkAabb &, int, void *);
    bool updateLeaf(int, const hkAabb &, bool, void *);
    int refitLeaf(int, const hkAabb &);
    int refitAllLeaves(int, void *, int *);
    int removeLeaf(int, void *);
    void initializeThreadContexts(void *, int, int);
    void releaseThreadContexts(void *, int);
    int refitBranch(int);
    int findInsertionPoint(const hkAabb &, int) const;
    int allocateNode(bool);

    __declspec(align(8)) uint8_t m_freeLeaves[0x110];   // hkInplaceArray<int,64,hkContainerHeapAllocator>, 0x18
    __declspec(align(8)) uint8_t m_freeNodes[0x110];   // hkInplaceArray<int,64,hkContainerHeapAllocator>, 0x128
    __declspec(align(8)) uint8_t m_nodesParents[0x10];   // hkArray<hkcdDynamicSimdTree::Location,hkContainerHeapAllocator>, 0x238
    __declspec(align(8)) uint8_t m_leavesLocations[0x10];   // hkArray<hkcdDynamicSimdTree::Location,hkContainerHeapAllocator>, 0x248
    hkCriticalSection m_allocationLock;   // 0x258
    int m_numAllocations;   // 0x280

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void reserveLeaves(int, bool);
};   // 0x288
