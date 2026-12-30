// BGSInstanceNamingRules: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "ENUM_FORM_ID.h"
#include "TESForm.h"
#include "shared/BSStringT.h"
#include "shared/DynamicMemoryManagementPol.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class TBO_InstanceData;
class TESBoundObject;
class TESFile;
class TESForm;

class BGSInstanceNamingRules : public TESForm
{
public:
    virtual ~BGSInstanceNamingRules();
    virtual void InitItemImpl();
    virtual void ClearData();
    virtual bool Load(TESFile *);
    virtual void Copy(TESForm *);
    static void Export();
    bool GenerateName(const TESBoundObject &, TBO_InstanceData *, BSStringT<char,-1,DynamicMemoryManagementPol> &) const;
    virtual void SaveGame(BGSSaveFormBuffer *);
    virtual void InitLoadGame(BGSLoadFormBuffer *);

    ENUM_FORM_ID eType;   // 0x20
    __declspec(align(8)) uint8_t pRuleSetA[0xf0];   // BGSInstanceNamingRules::RuleSet[240], 0x28
    BSTArray<BGSInstanceNamingRules const *,BSTArrayHeapAllocator> MergeSourceA;   // 0x118

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void MergeWith(const BGSInstanceNamingRules &);
};   // 0x130
