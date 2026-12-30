// TBO_InstanceData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"

class BGSBlockBashData;
class BGSKeywordForm;
class BGSMaterialSwap;
class EnchantmentItem;
class NiAVObject;
class TESBoundObject;
class TESObjectREFR;

class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
    virtual BGSKeywordForm *GetKeywordData() const;
    virtual void DeleteKeywordData();
    virtual void CreateKeywordData();
    virtual BGSBlockBashData *GetBlockBashData() const;
    virtual void DeleteBlockBashData();
    virtual void CreateBlockBashData();
    virtual BSTArray<EnchantmentItem *,BSTArrayHeapAllocator> *GetEnchantmentArray() const;
    virtual void DeleteEnchantmentArray();
    virtual void CreateEnchantmentArray();
    virtual BSTArray<BGSMaterialSwap *,BSTArrayHeapAllocator> *GetMaterialSwapArray() const;
    virtual void DeleteMaterialSwapArray();
    virtual void CreateMaterialSwapArray();
    virtual float GetWeight() const;
    virtual int GetValue() const;
    virtual unsigned int GetHealth() const;
    virtual float GetColorRemappingIndex() const;
    virtual void PostAttach3D(NiAVObject *, TESObjectREFR *) const;
    virtual void PostApplyMods(const TESBoundObject *);
};   // 0x10
