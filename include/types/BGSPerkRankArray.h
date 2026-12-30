// BGSPerkRankArray: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BaseFormComponent.h"

class BaseFormComponent;
struct PerkRankData;
class TESFile;
class TESForm;

class PerkRankVisitor;
class BGSPerkRankArray : public BaseFormComponent
{
public:
    virtual ~BGSPerkRankArray();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void CopyComponent(BaseFormComponent *);
    void Load(TESFile *);
    virtual void InitComponent(TESForm *);
    void ClearPerks(bool);
    void AllocatePerkRankArray(unsigned int);

    PerkRankData *pPerksA;   // 0x8
    unsigned int uiPerkCount;   // 0x10

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void ForEachPerk(PerkRankVisitor &);
};   // 0x18
