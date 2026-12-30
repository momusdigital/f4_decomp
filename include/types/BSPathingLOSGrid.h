// BSPathingLOSGrid: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"

class BSNavmeshInfo;
class BSPathingLOSGridCell;
class BSPathingLocation;
class BSPathingStreamRead;
class BSPathingStreamWrite;

class BSPathingLOSGrid
{
public:
    virtual ~BSPathingLOSGrid();
    virtual void Read(BSPathingStreamRead &);
    virtual void Write(BSPathingStreamWrite &) const;
    void Setup(BSNavmeshInfo *);
    bool SetLocationSeen(const BSPathingLocation &, bool);

    BSTArray<BSPathingLOSGridCell *,BSTArrayHeapAllocator> LOSGridCells;   // 0x8
    BSNavmeshInfo *pNavMeshInfo;   // 0x20

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void CopyTo(BSPathingLOSGrid &) const;
    bool IsLocationSeen(const BSPathingLocation &) const;
};   // 0x28
