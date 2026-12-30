// BSNavmeshObstacleUndoData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiPointer.h"
#include "NiRefObject.h"

struct BSNavmeshEdgeHandle;
class BSNavmeshObstacleData;
struct PortalEdgeSwap;

class BSNavmeshObstacleUndoData : public NiRefObject
{
public:
    // src: PC_PDB_2019
    enum OBSTACLE_UNDO_STATE
    {
        OBSTACLE_UNDO_STATE_INVALID,
        OBSTACLE_UNDO_STATE_ACTIVE,
        OBSTACLE_UNDO_STATE_UNDONE,
        OBSTACLE_UNDO_STATE_RESET,
    };

    virtual ~BSNavmeshObstacleUndoData();

    int eState;   // 0x10
    NiPointer<BSNavmeshObstacleData> spObstacle;   // 0x18
    int iFirstAddedVertexIndex;   // 0x20
    int iAddedVertexCount;   // 0x24
    int iFirstAddedTriangleIndex;   // 0x28
    int iAddedTriangleCount;   // 0x2c
    int iFirstAddedCoverEdgeIndex;   // 0x30
    int iAddedCoverEdgeCount;   // 0x34
    BSTArray<unsigned short,BSTArrayHeapAllocator> DisabledTrianglesA;   // 0x38
    BSTArray<unsigned short,BSTArrayHeapAllocator> BoundsTrianglesA;   // 0x50
    __declspec(align(8)) uint8_t RemovedTriangleToObstacleMap[0x30];   // BSTHashMap<unsigned short,NiPointer<BSNavmeshObstacleData>,BSTDefaultScatterTable>, 0x68
    __declspec(align(8)) uint8_t PreviousEdgeMap[0x30];   // BSTHashMap<BSNavmeshEdgeHandle,unsigned short,BSTDefaultScatterTable>, 0x98
    __declspec(align(8)) uint8_t PreviousCoverEdgeMap[0x30];   // BSTHashMap<BSNavmeshEdgeHandle,unsigned short,BSTDefaultScatterTable>, 0xc8
    BSTArray<PortalEdgeSwap,BSTArrayHeapAllocator> PortalSwapsA;   // 0xf8
    BSTArray<BSNavmeshEdgeHandle,BSTArrayHeapAllocator> BrokenPortalsA;   // 0x110
};   // 0x128
