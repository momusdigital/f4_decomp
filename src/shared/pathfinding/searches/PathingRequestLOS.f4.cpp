// Functions of shared/pathfinding/searches/PathingRequestLOS in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "types/BSPathingLOSGridMap.h"

// @f4 0x140796c60  shared/pathfinding/searches/PathingRequestLOS.cpp:27
namespace ns_PathingRequestLOS_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apAllocator);
void BSTArrayBase_ctor(BSTArrayBase* apBase);

// The base of all pathing requests.  src: PC_PDB_2019
class PathingRequest {
public:
    PathingRequest();
    virtual ~PathingRequest();

    char pad008[0x138];
};

// A reference-counted pointer.  src: PC_PDB_2019
template <class T>
struct BSTSmartPointer {
    BSTSmartPointer() : pT(0) {}
    T* pT;
};

// A dynamic array.  src: PC_PDB_2019
// The allocator part of a BSTArray, built by its out-of-line constructor.  src: reasoned name
struct BSTArrayHeapAllocatorPart : BSTArrayHeapAllocator {
    BSTArrayHeapAllocatorPart() { BSTArrayHeapAllocator_ctor(this); }
};

// The count part of a BSTArray, built by its out-of-line constructor.  src: reasoned name
struct BSTArrayBasePart : BSTArrayBase {
    BSTArrayBasePart() { BSTArrayBase_ctor(this); }
};

template <class T>
struct BSTArray : BSTArrayHeapAllocatorPart, BSTArrayBasePart {
};


// A pathing request that needs a line of sight.  src: PC_PDB_2019
class PathingRequestLOS : public PathingRequest {
public:
    PathingRequestLOS();

    BSTSmartPointer<BSPathingLOSGridMap> spLOSGridMap;  // 0x140
    BSTArray<NiPoint3> IgnoreLocations;                 // 0x148
    float fIgnoreLocationRadius;                        // 0x160
    NiPoint3 SearchCenter;                              // 0x164
    float fSearchCenterRadius;                          // 0x170
};

// src: PC_PDB_2019 0x140796c60
PathingRequestLOS::PathingRequestLOS() : fIgnoreLocationRadius(500.0f), fSearchCenterRadius(0.0f)
{
}
}   // namespace ns_PathingRequestLOS_ctor
