// ExtraDismemberedLimbs: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"

class BSFixedString;
class DismemberedLimb;
class TESForm;
class TESObjectREFR;

class ExtraDismemberedLimbs : public BSExtraData
{
public:
    virtual ~ExtraDismemberedLimbs();
    void Dismember(TESObjectREFR *, int, bool, const BSFixedString &, float);
    DismemberedLimb *GetDismemberedLimb(int) const;
    DismemberedLimb *GetDismemberedLimb(unsigned int) const;
    bool GetExplodedTorso();

    unsigned short sLimbs;   // 0x18
    unsigned short AppliedTo3D;   // 0x1a
    bool bEaten;   // 0x1c
    BSTArray<DismemberedLimb *,BSTArrayHeapAllocator> DismemberedLimbs;   // 0x20
    TESForm *pDeathObject;   // 0x38
    int eCauseofDeath;   // 0x40
    int eLastHitLimb;   // 0x44

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetCauseofDeath(int);
    int GetCauseofDeath() const;
    void SetDeathObject(TESForm *);
    void SetLastHitLimb(int);
    int GetLastHitLimb() const;
    void SetEaten(bool);
    bool CheckDismemberedLimbsIdentical(ExtraDismemberedLimbs *);
};   // 0x48
