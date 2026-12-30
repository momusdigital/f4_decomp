// CombatRayCastPath: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSPathingLocation.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"

class BSPathingLocation;
class BSPathingNode;
struct BSRayCastPathRequest;

class CombatRayCastPath
{
public:
    void BuildPath(BSRayCastPathRequest &);
    bool BuildPath(const BSPathingLocation &, const BSPathingLocation &);
    bool GetResult();
    bool GetResult(BSPathingLocation &);
    void ClearPath();

    __declspec(align(8)) uint8_t spRequest[0x8];   // BSTSmartPointer<CombatPathingRequest,BSTSmartPointerIntrusiveRefCount>, 0x0
    BSPathingLocation StartLocation;   // 0x8
    BSPathingLocation EndLocation;   // 0x38
    int eResult;   // 0x68
    BSTArray<BSPathingNode,BSTArrayHeapAllocator> PathNodeArray;   // 0x70
};   // 0x88
