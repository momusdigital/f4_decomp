// PathingRequestLOS: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiPoint3.h"
#include "types/PathingRequest.h"

class BSPathingStreamRead;

class PathingRequestLOS : public PathingRequest
{
public:
    virtual ~PathingRequestLOS();
    virtual void Read(BSPathingStreamRead &);

    __declspec(align(8)) uint8_t spLOSGridMap[0x8];   // BSTSmartPointer<BSPathingLOSGridMap,BSTSmartPointerIntrusiveRefCount>, 0x140
    BSTArray<NiPoint3,BSTArrayHeapAllocator> IgnoreLocations;   // 0x148
    float fIgnoreLocationRadius;   // 0x160
    NiPoint3 SearchCenter;   // 0x164
    float fSearchCenterRadius;   // 0x170

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static unsigned int GetClassType();
};   // 0x178
