// BSNavmeshReferenceObstacleArray: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiPointer.h"
#include "NiRefObject.h"

class BSNavmeshObstacleData;

class BSNavmeshReferenceObstacleArray : public NiRefObject
{
public:
    virtual ~BSNavmeshReferenceObstacleArray();

    unsigned int SourceFormID;   // 0x10
    float SourceScale;   // 0x14
    BSTArray<NiPointer<BSNavmeshObstacleData>,BSTArrayHeapAllocator> Obstacles;   // 0x18
};   // 0x30
