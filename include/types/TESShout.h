// TESShout: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "TESForm.h"
#include "types/BGSEquipType.h"
#include "types/BGSMenuDisplayObject.h"
#include "types/TESDescription.h"
#include "types/TESFullName.h"

class BGSEquipSlot;
class SpellItem;
class TESFile;

class TESShout : public TESForm, public TESFullName, public BGSMenuDisplayObject, public BGSEquipType, public TESDescription
{
public:
    // src: PC_PDB_2019
    enum VariationID
    {
        SHOUT_VARIATION_NONE = -1,
        SHOUT_VARIATION_ONE,
        SHOUT_VARIATION_TWO,
        SHOUT_VARIATION_THREE,
        SHOUT_VARIATION_COUNT,
    };

    virtual ~TESShout();
    virtual bool Load(TESFile *);
    virtual void InitItemImpl();
    int GetHighestVariation() const;
    bool BuildWordDisplayString(char *, unsigned int);
    SpellItem *GetHighestVariationSpell() const;
    virtual void SetEquipSlot(BGSEquipSlot *);
    static void Rumble(int);
    const char *GetWordText(int, unsigned int *) const;

    __declspec(align(8)) uint8_t pVariationsA[0x48];   // TESShout::Variation[72], 0x68

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    int GetHighestKnownVariation() const;
    int GetLowestVariation() const;
    void Preload();
    void Unload();
};   // 0xb0
