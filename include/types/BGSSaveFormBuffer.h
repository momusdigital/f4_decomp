// BGSSaveFormBuffer: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "ENUM_FORM_ID.h"
#include "types/BGSSaveGameBuffer.h"
#include "types/BGSSaveLoadFormHeader.h"

class Actor;
class BGSChangeFlags;
class BGSSaveLoadFile;
class TESForm;
class TESObjectREFR;

class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveFormBuffer();
    void Save(BGSSaveLoadFile *, bool);
    void SetHeader(unsigned int, BGSChangeFlags, ENUM_FORM_ID, unsigned char);
    BGSChangeFlags GetChangeFlags();
    void SetChangeFlags(BGSChangeFlags);
    unsigned char GetVersion();
    void SetForm(TESForm *);
    virtual TESForm *GetForm();
    virtual TESObjectREFR *GetReference();
    virtual Actor *GetActor();
    unsigned int GetOverhead();

    BGSSaveLoadFormHeader Header;   // 0x18
    TESForm *pForm;   // 0x28

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    ENUM_FORM_ID GetFormType();
};   // 0x30
