// BGSSoundDescriptorForm: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "TESForm.h"
#include "shared/BSISoundDescriptor.h"

class BGSSoundDescriptor;
class TESFile;
class TESForm;

class BGSSoundDescriptorForm : public TESForm, public BSISoundDescriptor
{
public:
    virtual ~BGSSoundDescriptorForm();
    virtual void ClearData();
    virtual bool Load(TESFile *);
    float GetMaxAudibleDistance() const;
    bool GetIsLoop() const;
    bool HasChildForm(const TESForm *, unsigned int) const;

    BGSSoundDescriptor *pImpl;   // 0x28
};   // 0x30
