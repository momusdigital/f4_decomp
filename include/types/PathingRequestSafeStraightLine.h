// PathingRequestSafeStraightLine: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/PathingRequestClosePoint.h"

class TESObjectREFR;

class PathingRequestSafeStraightLine : public PathingRequestClosePoint
{
public:
    virtual ~PathingRequestSafeStraightLine();

    TESObjectREFR *pTarget;   // 0x188

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetTarget(TESObjectREFR *);
    TESObjectREFR *GetTarget() const;
    static unsigned int GetClassType();
};   // 0x190
