// BGSConstructibleObject: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "TESForm.h"
#include "shared/TESCondition.h"
#include "types/BGSPickupPutdownSounds.h"
#include "types/TESDescription.h"

class BGSArtObject;
class BGSInventoryList;
class BGSKeyword;
class TESFile;
class TESForm;
class TESObjectREFR;

class TESFurniture;
class BGSConstructibleObject : public TESForm, public BGSPickupPutdownSounds, public TESDescription
{
public:
    virtual ~BGSConstructibleObject();
    virtual void InitializeData();
    virtual bool Load(TESFile *);
    virtual void InitItemImpl();
    BGSArtObject *GetMenuArt() const;
    void SetMenuArt(BGSArtObject *);
    void CalcRequiredItemListForTier(void *&, unsigned int) const;
    bool RefHasRequiredItems(TESObjectREFR &, void *, bool) const;
    static bool RefHasRequiredItems(void *, TESObjectREFR &, void *, bool);
    static bool ListHasRequiredItems(void *, const BGSInventoryList &, void *, bool);
    bool RequiredItemArrayHasItem(unsigned int, void *, unsigned int *) const;
    static bool RequiredItemArrayHasItem(void *, unsigned int, void *, unsigned int *);
    static BGSConstructibleObject *FindRecipe(const TESForm *);

    void *pRequiredItemA;   // BSTArray<BSTTuple<TESForm *,BGSTypedFormValuePair::SharedVal>,BSTArrayHeapAllocator> *, 0x50
    TESCondition Conditions;   // 0x58
    TESForm *pCreatedItem;   // 0x60
    BGSKeyword *pBenchKeyword;   // 0x68
    __declspec(align(4)) uint8_t Data[0x4];   // BGSConstructibleObject::ConstructibleObjectData, 0x70
    __declspec(align(8)) uint8_t FilterKeywordA[0x10];   // BGSTypedKeywordValueArray<9>, 0x78

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool CanBeCreatedOnWorkbench(TESFurniture *, bool) const;
    bool PlayerPassesConditions() const;
};   // 0x88
