// BGSSoundTagComponent: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BaseFormComponent.h"

class BaseFormComponent;
class TESFile;
class TESForm;

class BGSSoundDescriptorForm;
class BGSSoundTagSet;
class BSFixedString;
class BGSSoundTagComponent : public BaseFormComponent
{
public:
    virtual ~BGSSoundTagComponent();
    void Load(TESFile *);
    virtual void InitComponent(TESForm *);
    virtual void CopyComponent(BaseFormComponent *, TESForm *);
    virtual void CopyComponent(BaseFormComponent *);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    BGSSoundDescriptorForm *LookupTag(const BSFixedString &) const;
    BGSSoundTagSet *GetTagSet() const;
    void SetTagSet(BGSSoundTagSet *);
};   // 0x8
