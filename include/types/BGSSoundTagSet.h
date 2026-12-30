// BGSSoundTagSet: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "TESForm.h"

class TESFile;

class BGSSoundTagSet : public TESForm
{
public:
    virtual ~BGSSoundTagSet();
    virtual bool Load(TESFile *);
    virtual void InitItemImpl();

    __declspec(align(8)) uint8_t SoundTags[0x30];   // BSTHashMap<BSFixedString,BGSSoundDescriptorForm *,BSTDefaultScatterTable>, 0x20
};   // 0x50
