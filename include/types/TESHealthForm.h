// TESHealthForm: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BaseFormComponent.h"

class BaseFormComponent;
class TBO_InstanceData;
class TESForm;

class TESHealthForm : public BaseFormComponent
{
public:
    virtual ~TESHealthForm();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void CopyComponent(BaseFormComponent *);
    unsigned int GetFormHealth() const;
    static unsigned int GetFormHealth(const TESForm *, const TBO_InstanceData *);

    unsigned int uiHealth;   // 0x8
};   // 0x10
