// hkcdSimdTree: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkAabb;
struct hkcdSimdTree : public hkBaseObject
{
public:
    virtual ~hkcdSimdTree();
    virtual void checkIntegrity() const;
    void clear();
    bool isEmpty() const;
    int countLeaves(int, bool) const;
    static void runDiagnostics();

    __declspec(align(8)) uint8_t m_nodes[0x10];   // hkArray<hkcdSimdTree::Node,hkContainerHeapAllocator>, 0x8

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void aabbOverlaps_OutOfLine(const hkAabb &, void *, unsigned int) const;
    void aabbOverlapsNearMiss_OutOfLine(const hkAabb &, void *, hkAabb &, unsigned int) const;
    static void treeOverlaps(const hkcdSimdTree &, const hkcdSimdTree &, void *, unsigned int, unsigned int);
};   // 0x18
