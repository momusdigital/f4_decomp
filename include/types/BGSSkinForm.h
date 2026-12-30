// BGSSkinForm: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BaseFormComponent.h"

class BaseFormComponent;
class TESForm;
class TESObjectARMO;

class BGSSkinForm : public BaseFormComponent
{
public:
    virtual ~BGSSkinForm();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void CopyComponent(BaseFormComponent *);
    virtual void InitComponent(TESForm *);

    TESObjectARMO *pFormSkin;   // 0x8

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static TESObjectARMO *QFormSkin(TESForm *);
    TESObjectARMO *QFormSkin() const;
    static const char *GetFormSkinEditorID(TESForm *);
    const char *GetFormSkinEditorID();
};   // 0x10
