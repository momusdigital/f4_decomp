// BGSPackageDataTopic: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BGSNamedPackageData.h"
#include "shared/IPackageData.h"
#include "types/BGSTopicSubtypeUnion.h"

class IPackageData;

class BGSTopicSubtypeUnion;
class BSFixedString;
class TESObjectREFR;
class TESTopicInfo;
class BGSPackageDataTopic : public BGSNamedPackageData<IPackageData>
{
public:
    virtual ~BGSPackageDataTopic();
    virtual bool Compare(const IPackageData *) const;

    BGSTopicSubtypeUnion Data;   // 0x10

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    const BGSTopicSubtypeUnion &QData() const;
    TESTopicInfo *GetTopicInfo(TESObjectREFR *, TESObjectREFR *, bool &) const;
    static const BSFixedString &QTypeS();
};   // 0x18
