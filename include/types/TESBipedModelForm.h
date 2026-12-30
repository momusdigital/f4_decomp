// TESBipedModelForm: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BaseFormComponent.h"
#include "SEX.h"
#include "shared/BSStringT.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "types/BGSMessageIcon.h"
#include "types/BGSModelMaterialSwap.h"
#include "types/TESIcon.h"
#include "types/TESModelRDT.h"

class BGSModelMaterialSwap;
class BaseFormComponent;
class TESForm;
class TESObjectREFR;

class TESBipedModelForm : public BaseFormComponent
{
public:
    virtual ~TESBipedModelForm();
    virtual void CopyComponent(BaseFormComponent *);
    const char *GetMessageIcon(SEX);
    static const char *GetMessageIcon(TESForm *, TESObjectREFR *);
    const char *GetWorldModel(SEX);
    static const char *GetWorldModel(TESForm *, TESObjectREFR *);
    BGSModelMaterialSwap *GetWorldTESModel(SEX);
    static BGSModelMaterialSwap *GetWorldTESModel(TESForm *, TESObjectREFR *);
    static void CalcFemaleFilename(const char *, BSStringT<char,-1,DynamicMemoryManagementPol> &);

    BGSModelMaterialSwap worldModel[2];   // 0x8
    TESIcon inventoryIcon[2];   // 0x88
    BGSMessageIcon messageIcon[2];   // 0xa8
    TESModelRDT ConstraintTemplate;   // 0xd8

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    const char *GetIcon(SEX);
    static const char *GetIcon(TESForm *, TESObjectREFR *);
};   // 0x108
