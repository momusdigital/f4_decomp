// BGSForcedLocRefType: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BaseFormComponent.h"

class BGSLocationRefType;
class BaseFormComponent;
class TESForm;

class BGSForcedLocRefType : public BaseFormComponent
{
public:
    virtual ~BGSForcedLocRefType();
    virtual unsigned int GetFormComponentType() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent(TESForm *);
    virtual void CopyComponent(BaseFormComponent *);
    virtual void CopyComponent(BaseFormComponent *, TESForm *);

    BGSLocationRefType *pForcedType;   // 0x8

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    BGSLocationRefType *QForcedType() const;
};   // 0x10
