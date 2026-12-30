// BSNavmeshObstacleCoverData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiRefObject.h"

class BSNavmeshCoverEdge;

class BSNavmeshObstacleCoverData : public NiRefObject
{
public:
    virtual ~BSNavmeshObstacleCoverData();
    const BSNavmeshCoverEdge &QCoverEdge(unsigned int) const;

    BSTArray<BSNavmeshCoverEdge,BSTArrayHeapAllocator> CoverEdgeArray;   // 0x10
    unsigned int uiFlags;   // 0x28
};   // 0x30
