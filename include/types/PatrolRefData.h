// PatrolRefData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/PackageEventAction.h"

class TESForm;

class TESObjectREFR;
class TESTopicInfo;
class PatrolRefData
{
public:
    void InitItem(TESForm *);

    float fTimeAtRef;   // 0x0
    PackageEventAction OnPatrol;   // 0x8

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Copy(PatrolRefData *);
    bool Compare(PatrolRefData *);
    float GetTimeAtRef() const;
    TESTopicInfo *GetOnPatrolTopicInfo(TESObjectREFR *) const;
};   // 0x20
