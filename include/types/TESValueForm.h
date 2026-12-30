// TESValueForm: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BaseFormComponent.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class BaseFormComponent;
class TBO_InstanceData;
class TESForm;

class TESValueForm : public BaseFormComponent
{
public:
    virtual ~TESValueForm();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void CopyComponent(BaseFormComponent *);
    static int GetFormValue(const TESForm *, const TBO_InstanceData *);
    int GetFormValue() const;
    void SetFormValue(int);
    void SaveGame(BGSSaveFormBuffer *);
    void LoadGame(BGSLoadFormBuffer *);

    int iValue;   // 0x8
};   // 0x10
