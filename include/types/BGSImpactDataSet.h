// BGSImpactDataSet: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "TESForm.h"
#include "shared/BGSPreloadable.h"

class BGSImpactData;
class BGSMaterialType;
class TESFile;

class BGSImpactDataSet : public TESForm, public BGSPreloadable
{
public:
    virtual ~BGSImpactDataSet();
    static void CreateDefaultImpactDataSet();
    virtual void ClearData();
    virtual bool Load(TESFile *);
    virtual void InitItemImpl();
    BGSImpactData *GetImpactData(unsigned int);
    BGSImpactData *GetImpactData(const BGSMaterialType *);
    void TestHavokLayer();

    __declspec(align(8)) uint8_t ImpactMap[0x30];   // BSTHashMap<BGSMaterialType const *,BGSImpactData *,BSTDefaultScatterTable>, 0x28
};   // 0x58
