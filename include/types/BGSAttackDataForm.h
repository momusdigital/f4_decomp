// BGSAttackDataForm: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BaseFormComponent.h"
#include "NiPointer.h"

class BGSAttackDataMap;
class BaseFormComponent;
class TESFile;
class TESForm;

class BGSAttackDataForm : public BaseFormComponent
{
public:
    virtual ~BGSAttackDataForm();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void CopyComponent(BaseFormComponent *);
    void Load(TESForm *, TESFile *);
    virtual void InitComponent(TESForm *);
    void AllocateData();
    void SetAttackDataMap(BGSAttackDataMap *);

    NiPointer<BGSAttackDataMap> spAttackDataMap;   // 0x8
};   // 0x10
