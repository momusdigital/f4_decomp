// BGSFootstep: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "TESForm.h"

class BGSImpactDataSet;
class TESFile;

class BSFixedString;
class BGSFootstep : public TESForm
{
public:
    virtual ~BGSFootstep();
    virtual bool Load(TESFile *);
    virtual void InitItemImpl();

    BSFixedString TagString;   // 0x20
    BGSImpactDataSet *pImpactSet;   // 0x28

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetTag(const BSFixedString &);
    void SetImpactSet(BGSImpactDataSet *);
};   // 0x30
