// TESImageSpaceModifiableForm: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BaseFormComponent.h"

class BaseFormComponent;
class TESImageSpaceModifier;

class TESImageSpaceModifiableForm : public BaseFormComponent
{
public:
    virtual ~TESImageSpaceModifiableForm();
    virtual void CopyComponent(BaseFormComponent *);

    TESImageSpaceModifier *pFormImageSpaceModifying;   // 0x8
};   // 0x10
