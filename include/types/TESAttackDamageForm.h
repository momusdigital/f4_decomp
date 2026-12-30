// TESAttackDamageForm: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BaseFormComponent.h"

class BaseFormComponent;

class TESAttackDamageForm : public BaseFormComponent
{
public:
    virtual ~TESAttackDamageForm();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void CopyComponent(BaseFormComponent *);

    unsigned short usAttackDamage;   // 0x8
};   // 0x10
