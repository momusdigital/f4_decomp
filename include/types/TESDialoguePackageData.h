// TESDialoguePackageData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/TESPackageData.h"

class BGSSaveFormBuffer;
class PackageLocation;
class TESPackageData;
class TESTopic;

class TESDialoguePackageData : public TESPackageData
{
public:
    virtual ~TESDialoguePackageData();
    virtual bool Compare(TESPackageData *);
    virtual void SaveGame(BGSSaveFormBuffer *);

    float fFov;   // 0x8
    TESTopic *ptopic;   // 0x10
    PackageLocation *pTargetLocation;   // 0x18
    bool bNOHeadtracking;   // 0x20
    bool bDoNotControlTarget;   // 0x21
    bool bSpeakerMoveTalk;   // 0x22
    float fDistanceStartTalking;   // 0x24
    bool bSayTo;   // 0x28
    int eTriggerType;   // 0x2c
};   // 0x30
