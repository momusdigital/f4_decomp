// BGSSoundCategory: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "TESForm.h"
#include "shared/BSISoundCategory.h"
#include "types/TESFullName.h"

class BSISoundCategory;
class TESFile;

class BGSSoundCategory : public TESForm, public TESFullName, public BSISoundCategory
{
public:
    virtual ~BGSSoundCategory();
    virtual bool Load(TESFile *);
    virtual void InitItemImpl();
    virtual void InitializeData();
    virtual bool Matches(const BSISoundCategory *, bool) const;
    virtual void SetCategoryFrequency(float);
    virtual unsigned short GetCategoryAttenuation(int) const;
    virtual bool CategoryMute() const;
    virtual void SetCategoryPaused(bool, bool);
    void LoadVolumeFromSettings(float);

    BGSSoundCategory *pParentCategory;   // 0x38
    BGSSoundCategory *pSliderCategory;   // 0x40
    float fVolumeMult;   // 0x48
    float fSnapshotMult;   // 0x4c
    float fCurrCompressionMult;   // 0x50
    float fFullyCompressedMult;   // 0x54
    float fFrequencyMult;   // 0x58
    float fMinFrequencyMult;   // 0x5c
    unsigned int uiAppFlags;   // 0x60
    unsigned short usAttenuation[6];   // 0x64
    unsigned short usStateFlags;   // 0x70
    unsigned short usStaticMult;   // 0x72
    unsigned short usDefaultMenuValue;   // 0x74

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool QMuteWhenSubmerged() const;
    void SetMinFrequencyMult(float);
};   // 0x78
