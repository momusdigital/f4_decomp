// BGSPickupPutdownSounds: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BaseFormComponent.h"

class BGSSoundDescriptorForm;
class BaseFormComponent;
class TESFile;
class TESForm;

class BGSPickupPutdownSounds : public BaseFormComponent
{
public:
    virtual ~BGSPickupPutdownSounds();
    void Load(TESFile *);
    virtual void CopyComponent(BaseFormComponent *);
    static BGSSoundDescriptorForm *GetPickupSound(TESForm *, bool);
    BGSSoundDescriptorForm *GetPickupSound() const;
    static BGSSoundDescriptorForm *GetPutdownSound(TESForm *, bool);
    BGSSoundDescriptorForm *GetPutdownSound() const;

    BGSSoundDescriptorForm *pPickupSound;   // 0x8
    BGSSoundDescriptorForm *pPutdownSound;   // 0x10

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetPickupSound(BGSSoundDescriptorForm *);
    void SetPutdownSound(BGSSoundDescriptorForm *);
};   // 0x18
