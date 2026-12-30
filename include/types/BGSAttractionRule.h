// BGSAttractionRule: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "TESForm.h"

class TESFile;

class BGSAttractionRule : public TESForm
{
public:
    virtual ~BGSAttractionRule();
    virtual bool Load(TESFile *);

    __declspec(align(8)) uint8_t Data[0x10];   // BGSAttractionRule::ATTRACTION_RULE_DATA, 0x20
    BSFixedString cFormEditorID;   // 0x30

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool QCombatTarget() const;
};   // 0x38
