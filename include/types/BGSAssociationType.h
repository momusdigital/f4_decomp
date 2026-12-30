// BGSAssociationType: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "SEX.h"
#include "f4_common.h"
#include "TESForm.h"
#include "types/BSFixedStringCS.h"

class TESFile;

class BGSAssociationType : public TESForm
{
public:
    // src: PC_PDB_2019
    enum MEMBER
    {
        PARENT,
        CHILD,
        MEMBER_COUNT,
    };

    virtual ~BGSAssociationType();
    virtual void InitializeData();
    virtual bool Load(TESFile *);
    bool QFamilyAssociation() const;

    BSFixedStringCS pAssociationLabel[2][2];   // 0x20
    unsigned int uiFlags;   // 0x40

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    const char *GetAssociationLabel(int, SEX) const;
};   // 0x48
