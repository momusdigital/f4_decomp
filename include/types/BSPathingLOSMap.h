// BSPathingLOSMap: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"

class BSGeometryConstructor;

class BSPathingLOSMap
{
public:
    char GetAt(unsigned int, unsigned short) const;
    char GetAt(unsigned int) const;
    char *GetArrayForNavMesh(unsigned int);
    bool GetOffsetForNavMesh(unsigned int, unsigned int &);
    void ClearUnseenTriangles();
    void CreateDebugGeometry(BSGeometryConstructor &);
    bool IsNavMeshInMap(unsigned int) const;
    void IncRef();
    unsigned int DecRef();

    __declspec(align(8)) uint8_t NavMeshToOffsetMap[0x30];   // BSTHashMap<unsigned int,unsigned int,BSTDefaultScatterTable>, 0x0
    char *pTriangleScores;   // 0x30
    __declspec(align(8)) uint8_t NavMeshes[0x18];   // BSTArray<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator, 0x38
    unsigned int iTotalTriangleCount;   // 0x50
    unsigned int iTotalTrianglesSeen;   // 0x54
    unsigned int iTotalTrianglesUnseen;   // 0x58
    char iMaxScore;   // 0x5c
    char iMinScore;   // 0x5d
    NiPoint3 Center;   // 0x60
    float fRadius;   // 0x6c
    unsigned int iRefCount;   // 0x70
};   // 0x78
