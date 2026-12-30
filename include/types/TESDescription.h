// TESDescription: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BaseFormComponent.h"
#include "shared/BGSLocalizedStringDL.h"
#include "shared/BSStringT.h"
#include "shared/DynamicMemoryManagementPol.h"

class BaseFormComponent;
class TESFile;
class TESForm;

class TESDescription : public BaseFormComponent
{
public:
    virtual ~TESDescription();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void CopyComponent(BaseFormComponent *);
    void GetDescription(BSStringT<char,-1,DynamicMemoryManagementPol> &, const TESForm *) const;
    static void LoadDescriptionData(TESDescription *, TESFile *);
    void LoadDescriptionFromFile(BSStringT<char,-1,DynamicMemoryManagementPol> &, const TESForm *) const;

    unsigned int uiFileOffset;   // 0x8
    unsigned int uiChunkOffset;   // 0xc
    BGSLocalizedStringDL DescriptionText;   // 0x10

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void GetDescriptionFormatted(BSStringT<char,-1,DynamicMemoryManagementPol> &, const char *, const char *, const TESForm *) const;
};   // 0x18
