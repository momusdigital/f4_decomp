// BGSPropertySheet: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BaseFormComponent.h"

class ActorValueInfo;
class BaseFormComponent;
class TESFile;
class TESForm;

class BGSPropertySheet : public BaseFormComponent
{
public:
    virtual ~BGSPropertySheet();
    virtual unsigned int GetFormComponentType() const;
    float GetPropertyValue(const ActorValueInfo &) const;
    void SetPropertyValue(const ActorValueInfo &, float);
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void CopyComponent(BaseFormComponent *, TESForm *);
    virtual void CopyComponent(BaseFormComponent *);
    static void Load(BGSPropertySheet *, TESFile *);
    virtual void InitComponent(TESForm *);

    void *pProperties;   // BSTArray<BSTTuple<TESForm *,BGSTypedFormValuePair::SharedVal>,BSTArrayHeapAllocator> *, 0x8
};   // 0x10
