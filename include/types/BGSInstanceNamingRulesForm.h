// BGSInstanceNamingRulesForm: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BaseFormComponent.h"

class BGSInstanceNamingRules;
class BaseFormComponent;

class BGSInstanceNamingRulesForm : public BaseFormComponent
{
public:
    virtual ~BGSInstanceNamingRulesForm();
    virtual void CopyComponent(BaseFormComponent *);

    BGSInstanceNamingRules *pInstanceNamingRules;   // 0x8

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    const BGSInstanceNamingRules *QInstanceNamingRules() const;
};   // 0x10
