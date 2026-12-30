// TESRaceForm: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BaseFormComponent.h"

class BaseFormComponent;
class TESForm;
class TESRace;

class TESRaceForm : public BaseFormComponent
{
public:
    virtual ~TESRaceForm();
    virtual bool SwitchRace(TESRace *);
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void CopyComponent(BaseFormComponent *);
    virtual void InitComponent(TESForm *);
    static TESRace *GetFormRace(TESForm *);
    TESRace *GetFormRace() const;
    void SetFormRace(TESRace *);

    TESRace *pFormRace;   // 0x8

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const char *GetFormRaceEditorID(TESForm *);
    const char *GetFormRaceEditorID();
};   // 0x10
