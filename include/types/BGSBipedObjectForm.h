// BGSBipedObjectForm: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BaseFormComponent.h"
#include "types/BIPED_MODEL.h"

class BaseFormComponent;

class TESForm;
class BGSBipedObjectForm : public BaseFormComponent
{
public:
    virtual ~BGSBipedObjectForm();
    virtual bool FillsBipedSlot(int) const;
    virtual void CopyComponent(BaseFormComponent *);
    bool FillsMatchingBipedSlots(BGSBipedObjectForm *);

    BIPED_MODEL bipedModelData;   // 0x8

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetFillsBipedSlot(int, bool);
    static const BGSBipedObjectForm *GetFormAsBipedObject(const TESForm *);
    static BGSBipedObjectForm *GetFormAsBipedObject(TESForm *);
};   // 0x10
