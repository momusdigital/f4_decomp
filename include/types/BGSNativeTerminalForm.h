// BGSNativeTerminalForm: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BaseFormComponent.h"

class BGSTerminal;
class BaseFormComponent;
class TESForm;

class BGSNativeTerminalForm : public BaseFormComponent
{
public:
    virtual ~BGSNativeTerminalForm();
    virtual unsigned int GetFormComponentType() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent(TESForm *);
    virtual void CopyComponent(BaseFormComponent *, TESForm *);
    virtual void CopyComponent(BaseFormComponent *);

    BGSTerminal *pTerminal;   // 0x8
};   // 0x10
