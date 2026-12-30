// PackageEventAction: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BGSTopicSubtypeUnion.h"

class TESFile;
class TESForm;
class TESIdleForm;

class TESObjectREFR;
class TESTopicInfo;
class PackageEventAction
{
public:
    void Load(TESFile *);
    void InitItem(TESForm *);

    TESIdleForm *pIdle;   // 0x0
    int eType;   // 0x8
    BGSTopicSubtypeUnion TopicSubtypeUnion;   // 0xc

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    TESTopicInfo *GetTopicInfo(TESObjectREFR *) const;
    void SetType(int);
    bool Compare(PackageEventAction *);
    void Copy(PackageEventAction *);
};   // 0x18
