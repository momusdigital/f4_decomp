// BSPathingSearchRayCast: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSPathingLocation.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiPoint3.h"
#include "shared/BSPrecisionTimer.h"

struct BSNavmeshEdgeLocation;
struct BSRayCastPath;
struct BSRayCastPathRequest;
class NiPoint3;
class bhkPickData;
class bhkWorld;

struct BSFastNavmeshEdgeLocation;
class BSPathingSearchRayCast
{
public:
    virtual ~BSPathingSearchRayCast();
    int BuildPath(BSRayCastPathRequest &, BSRayCastPath &);
    bool InitRayCasts();
    void CleanUpRayCasts();
    bool RayCast(const NiPoint3 &, const NiPoint3 &, NiPoint3 &, float);
    void ComputeBounds(const BSTArray<BSNavmeshEdgeLocation,BSTArrayHeapAllocator> &);

    BSPathingLocation StartLocation;   // 0x8
    BSPathingLocation GoalLocation;   // 0x38
    __declspec(align(8)) uint8_t spRequest[0x8];   // BSTSmartPointer<BSPathingRequest,BSTSmartPointerIntrusiveRefCount>, 0x68
    int eType;   // 0x70
    NiPoint3 BoundsMin;   // 0x74
    NiPoint3 BoundsMax;   // 0x80
    float fActorRadius;   // 0x8c
    int iStackSize;   // 0x90
    bhkWorld *pHavokWorld;   // 0x98
    bhkPickData *pPickData;   // 0xa0
    BSPrecisionTimer UpdateTimer;   // 0xa8
    float fMaxDrop;   // 0xb8
    float fMaxStep;   // 0xbc
    float fMaxJump;   // 0xc0

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool UnderWaterRayCast(const NiPoint3 &, const NiPoint3 &);
    void RemoveDebugGeometry();
    void CreateDebugGeometryRoot();
    void UpdateAndAttachDebugGeometry();
    void DrawEdge(const BSFastNavmeshEdgeLocation &);
    bool CheckUpdateTime() const;
};   // 0xc8
