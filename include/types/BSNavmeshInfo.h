// BSNavmeshInfo: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiPoint3.h"

class BSCompressedNavmeshBounds;
class BSNavmesh;
class BSNavmeshBounds;
class BSPathingStreamRead;
class BSPathingStreamWrite;

class BSPathingNumericIDVisitor;
class BSNavmeshInfo
{
public:
    void Read(BSPathingStreamRead &);
    void Write(BSPathingStreamWrite &);
    bool HasNavMesh() const;
    bool GetNavMesh(BSNavmesh *&) const;
    void SetNavMesh(BSNavmesh *);
    bool GetBounds(BSNavmeshBounds &) const;
    void SetBounds(BSNavmeshBounds *);
    bool ContainsAdjacentMesh(unsigned int) const;
    unsigned short QAdjacentMeshCount() const;
    unsigned int QAdjacentMesh(const unsigned short) const;
    unsigned short QConnectedDoorCount() const;
    void RemoveAdjacentDynamicMesh(const unsigned int);
    void RemoveAdjacentMeshByIndex(unsigned short);
    void PrintDebugText(char *, unsigned int) const;

    unsigned int NavMeshID;   // 0x0
    NiPoint3 ApproxLocation;   // 0x4
    void *pConnectedDoorsA;   // BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount> *, 0x10
    unsigned int *pAdjacentMeshesA;   // 0x18
    BSTArray<unsigned int,BSTArrayHeapAllocator> AdjacentDynamicMeshesA;   // 0x20
    unsigned short usConnectedDoorCount;   // 0x38
    unsigned short usAdjacentMeshCount;   // 0x3a
    float fPreferredPercent;   // 0x3c
    BSNavmesh *pNavMesh;   // 0x40
    BSCompressedNavmeshBounds *pBounds;   // 0x48
    __declspec(align(8)) uint8_t spCell[0x8];   // BSTSmartPointer<BSPathingCell,BSTSmartPointerIntrusiveRefCount>, 0x50
    unsigned short usPreferredStartIndex;   // 0x58
    unsigned char uiFlags;   // 0x5a

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void FixupNumericIDs(BSPathingNumericIDVisitor &);
    bool IsAttached() const;
    bool HasPrefferedConnections() const;
    bool QHasPrecomputedPaths() const;
    void AddAdjacentDynamicMesh(const unsigned int);
};   // 0x60
