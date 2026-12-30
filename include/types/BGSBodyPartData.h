// BGSBodyPartData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "TESForm.h"
#include "shared/BGSPreloadable.h"
#include "types/TESModel.h"

class ActorValueInfo;
class BGSBodyPart;
class BGSEquipSlot;
class TESFile;

class BGSBodyPartData : public TESForm, public TESModel, public BGSPreloadable
{
public:
    virtual ~BGSBodyPartData();
    virtual void InitializeData();
    virtual bool Load(TESFile *);
    BGSBodyPart *GetBodyPart(const BGSEquipSlot *) const;
    BGSBodyPart *GetBodyPart(const ActorValueInfo *) const;
    BGSBodyPart *GetBodyPart(int) const;

    BGSBodyPart *pPartArray[26];   // 0x58
    __declspec(align(8)) uint8_t DefaultHitReactionData[0x28];   // BGSBodyPartDefs::HitReactionData, 0x128

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void ClearParts();
    void AddBodyPart(BGSBodyPart *);
    void TestHavokLayer();
    static void GenerateDefaultBodyPartData();
};   // 0x150
