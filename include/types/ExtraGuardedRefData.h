// ExtraGuardedRefData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"

class Actor;
class BSExtraData;

class TESObjectREFR;
class ExtraGuardedRefData : public BSExtraData
{
public:
    virtual ~ExtraGuardedRefData();
    void AddGuard(Actor *, unsigned __int64, bool);
    void RemoveGuard(Actor *);
    bool IsEmpty() const;
    virtual bool CompareImpl(const BSExtraData &) const;

    __declspec(align(8)) uint8_t Guards[0x18];   // BSTArray<ExtraGuardedRefData::GuardInfo,BSTArrayHeapAllocator>, 0x18

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void NotifyGuardsAboutActivation(TESObjectREFR *, TESObjectREFR *);
};   // 0x30
