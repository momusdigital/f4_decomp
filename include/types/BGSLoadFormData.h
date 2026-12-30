// BGSLoadFormData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BGSChangeFlags.h"
#include "types/BGSSaveLoadFormInfo.h"

class Actor;
class BGSSaveLoadFile;
class TESForm;
class TESObjectREFR;

class BGSChangeFlags;
class BGSLoadFormData
{
public:
    BGSLoadFormData *CreateDataCopy() const;
    void LoadHeader(BGSSaveLoadFile *);
    void SkipData(BGSSaveLoadFile *, unsigned int);
    unsigned int GetFormID();
    void SetFormID(unsigned int);
    TESForm *GetForm();
    TESObjectREFR *GetReference();
    Actor *GetActor();
    bool GetRevertOnly();

    unsigned int iFormID;   // 0x0
    unsigned int uiDataSize;   // 0x4
    unsigned int uiUncompressedSize;   // 0x8
    TESForm *pForm;   // 0x10
    BGSChangeFlags iChangeFlags;   // 0x18
    BGSChangeFlags iOldChangeFlags;   // 0x1c
    unsigned short usFlags;   // 0x20
    BGSSaveLoadFormInfo FormInfo;   // 0x22
    unsigned char cVersion;   // 0x23

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    BGSChangeFlags GetChangeFlags();
    BGSChangeFlags GetOldChangeFlags();
    void SetOldChangeFlags(BGSChangeFlags);
    bool GetSkipForm();
    void SetReconstructedForm(bool);
    bool GetReconstructedForm();
    void SetLoadingPackageFromExtraData(bool);
    bool GetLoadingPackageFromExtraData();
};   // 0x28
