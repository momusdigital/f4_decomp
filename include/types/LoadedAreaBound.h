// LoadedAreaBound: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiRefObject.h"
#include "types/hkAabb.h"

class GridCellArray;
class NiPoint3;
class TESObjectCELL;
class TESObjectREFR;
class hkAabb;
class hkVector4f;
class hknpBSWorld;
struct hknpBodyId;
struct hknpEvent;
struct hknpEventHandlerInput;

class Actor;
class LoadedAreaBound : public NiRefObject
{
public:
    virtual ~LoadedAreaBound();
    void Update(TESObjectCELL *, GridCellArray *);
    void Clear();
    static void KillSDM();
    void Create(TESObjectCELL &, const hkAabb &);
    void CheckForDynamicBodiesOutsideBound();
    void WarpBodiesNotOverlappingBound(const hkAabb &);
    void FindWarpLocation(TESObjectREFR *, const NiPoint3 &, NiPoint3 &, const hkAabb &);
    bool GetBoundFromCell(TESObjectCELL *, GridCellArray *, hkAabb &);
    void ClearBound(unsigned int);
    static void ContactEvent(const hknpEventHandlerInput &, const hknpEvent &);
    static void BroadphaseExit(const hknpEventHandlerInput &, const hknpEvent &);
    hkVector4f ComputeSpeedReflector(const hknpBodyId &) const;

    hkAabb LoadedBounds;   // 0x10
    TESObjectCELL *pCurrentCell;   // 0x30
    hknpBSWorld *pWorld;   // 0x38
    bool bRecomputeBounds;   // 0x40

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static void InitSDM();
    void WarpActor(Actor *, const hkAabb &);
};   // 0x50
