// BGSBlockBashData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BaseFormComponent.h"

class BGSImpactDataSet;
class BGSMaterialType;
class BaseFormComponent;
class TBO_InstanceData;
class TESForm;

class BGSBlockBashData : public BaseFormComponent
{
public:
    virtual ~BGSBlockBashData();
    virtual void InitializeDataComponent();
    virtual void CopyComponent(BaseFormComponent *);
    static const BGSBlockBashData *GetBlockBashDataForForm(TESForm *, const TBO_InstanceData *);

    BGSImpactDataSet *pBlockBashImpactDataSet;   // 0x8
    BGSMaterialType *pAltBlockMaterialType;   // 0x10
};   // 0x18
