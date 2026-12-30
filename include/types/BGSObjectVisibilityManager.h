// BGSObjectVisibilityManager: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTSingletonImplicit.h"
#include "TESForm.h"

class TESFile;
class TESObjectREFR;

class NiPoint3;
class BGSObjectVisibilityManager : public TESForm, public BSTSingletonImplicit<BGSObjectVisibilityManager>
{
public:
    virtual ~BGSObjectVisibilityManager();
    virtual bool Load(TESFile *);
    virtual void InitItemImpl();
    virtual void ClearData();
    void AddReference(TESObjectREFR &);
    void RemoveReference(TESObjectREFR &);

    __declspec(align(8)) uint8_t ObjectVisibilityMap[0x30];   // BSTHashMap<unsigned int,BGSObjectVisibilityManager::ObjectVisibilityData,BSTDefaultScatter, 0x20
    __declspec(align(8)) uint8_t ReferenceVisibilityMap[0x30];   // BSTHashMap<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTTuple<CombatMat, 0x50

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    unsigned int CalculateVisibilityCount(const NiPoint3 &, const NiPoint3 &, unsigned int);
};   // 0x80
