// BSPathingLOSGridCell: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"

class BSNavmeshInfo;
class BSPathingLocation;
class BSPathingStreamRead;
class BSPathingStreamWrite;

class BSPathingLOSGridCell
{
public:
    virtual ~BSPathingLOSGridCell();
    virtual void Read(BSPathingStreamRead &);
    virtual void Write(BSPathingStreamWrite &) const;
    bool SetLocationSeen(const BSPathingLocation &, bool);

    bool bAllSeen;   // 0x8
    BSTArray<char,BSTArrayHeapAllocator> SeenTriangleList;   // 0x10
    BSNavmeshInfo *pNavMeshInfo;   // 0x28
    unsigned int iNavMeshGridCellIndex;   // 0x30

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void CopyTo(BSPathingLOSGridCell &) const;
    bool IsLocationSeen(const BSPathingLocation &) const;
};   // 0x38
