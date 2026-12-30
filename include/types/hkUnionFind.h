// hkUnionFind: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkUnionFind
{
public:
    void clear();
    void beginAddEdges();
    void addEdge(int, int);
    void endAddEdges();
    int findRootOfNode(int);
    int collapseTree();

    __declspec(align(8)) uint8_t m_parents[0x8];   // hkFixedArray<int> &, 0x0
    int m_numNodes;   // 0x8
    unsigned int m_isCollapsed;   // 0xc
    int m_numRoots;   // 0x10
    __declspec(align(4)) uint8_t m_isAddingEdges[0x4];   // hkDebugOnlyMember<unsigned int>, 0x14

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void unionRoots(int, int);
    void merge(const hkUnionFind &);
};   // 0x18
