// TESWeightForm: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BaseFormComponent.h"

class TBO_InstanceData;
class TESForm;

class TESWeightForm : public BaseFormComponent
{
public:
    virtual ~TESWeightForm();
    static float GetFormWeight(const TESForm *, const TBO_InstanceData *);
    float GetFormWeight() const;

    float fWeight;   // 0x8
};   // 0x10
