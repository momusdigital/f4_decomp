// TESLoadScreen: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "TESForm.h"
#include "shared/BGSLocalizedString.h"
#include "shared/TESCondition.h"

class TESModel;

class TESLoadScreen : public TESForm
{
public:
    virtual ~TESLoadScreen();
    virtual void InitItemImpl();
    bool CanDisplay() const;
    bool IsDefaultLoadScreen() const;
    const TESModel *GetLoadNIF() const;
    const char *GetLoadingText() const;

    TESCondition Conditions;   // 0x20
    void *pLoadNIFData;   // TESLoadScreen::LoadNIFData *, 0x28
    BGSLocalizedString LoadingText;   // 0x30
};   // 0x38
