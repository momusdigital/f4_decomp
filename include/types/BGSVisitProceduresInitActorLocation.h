// BGSVisitProceduresInitActorLocation: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/IVisitProcedures.h"

class IAITarget;
class IAIWorldLocation;

class BGSVisitProceduresInitActorLocation : public IVisitProcedures
{
public:
    virtual ~BGSVisitProceduresInitActorLocation();
    void SetInitialLocation(const IAIWorldLocation *);

    const IAIWorldLocation *pInitialLocation;   // 0x8
    const IAITarget *pInitialTarget;   // 0x10
    __declspec(align(4)) uint8_t hInitialRef[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x18
    bool bRandomizeLocationInInterior;   // 0x1c
    bool bRandomizeLocationAtPerimeter;   // 0x1d
    bool bPreferredTrisOnly;   // 0x1e
    bool bLookingForSafePos;   // 0x1f
    bool bAllowMovingToSafePos;   // 0x20
    bool bLocationFound;   // 0x21

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    const bool QLookingForSafePos() const;
    void SetRandomizeLocation(bool);
    void SetRandomizeLocationAtPerimeter(bool);
    void SetAllowMovingToSafePos(bool);
};   // 0x28
