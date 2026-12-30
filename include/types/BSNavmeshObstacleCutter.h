// BSNavmeshObstacleCutter: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiPointer.h"

class BSNavmesh;
class BSNavmeshObstacleData;
class BSNavmeshObstacleUndoData;

class BSNavmeshObstacleCutter
{
public:
    bool CutNavmesh(BSNavmesh &, const NiPointer<BSNavmeshObstacleData> &, const bool, const bool);
    bool UndoNavmeshCut(BSNavmesh &, BSNavmeshObstacleUndoData &, const bool);
    bool ResetNavmesh(BSNavmesh &, BSNavmeshObstacleUndoData &, const bool);
    void SplitEdge(BSNavmesh &, const unsigned short, const int, const unsigned short);
    void BreakTriangleAlongEdge(BSNavmesh &, const unsigned short, const int, const unsigned short, unsigned short &, unsigned short &);
    void BreakTriangleWithInteriorVert(BSNavmesh &, const unsigned short, const unsigned short);
    void DisableTriangle(BSNavmesh &, const unsigned short);
    void AddCoverToEdge(BSNavmesh &, const unsigned short, const int, const unsigned short);
    void SetEdge(BSNavmesh &, const unsigned short, const int, const unsigned short);
    void EnumerateBoundingTriangles(BSNavmesh &, const BSTArray<unsigned short,BSTArrayHeapAllocator> &, BSTArray<unsigned short,BSTArrayHeapAllocator> &);
    void CreateCoverEdges(BSNavmesh &);

    NiPointer<BSNavmeshObstacleData> spObstacle;   // 0x0
    BSNavmeshObstacleUndoData *pUndoData;   // 0x8
    BSTArray<unsigned short,BSTArrayHeapAllocator> OverlappedTriangles;   // 0x10
};   // 0x28
