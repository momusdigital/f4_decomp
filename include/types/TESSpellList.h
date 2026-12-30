// TESSpellList: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BaseFormComponent.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class BaseFormComponent;
class SpellItem;
class TESForm;
class TESLevSpell;
class TESShout;

class TESSpellList : public BaseFormComponent
{
public:
    virtual ~TESSpellList();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void CopyComponent(BaseFormComponent *);
    virtual void InitComponent(TESForm *);
    bool AddSpell(TESForm *);
    bool AddSpell(TESShout *);
    bool AddSpell(TESLevSpell *);
    bool AddSpell(SpellItem *);
    void RemoveSpell(TESForm *, bool);
    void RemoveSpell(TESShout *, bool);
    void RemoveSpell(TESLevSpell *, bool);
    void RemoveSpell(SpellItem *, bool);
    unsigned int QSpellCount() const;
    SpellItem *GetSpellItem(unsigned int) const;
    TESLevSpell *GetLeveledSpell(unsigned int) const;
    TESShout *GetShout(unsigned int) const;
    void SaveGame(BGSSaveFormBuffer *);
    void LoadGame(BGSLoadFormBuffer *);
    void AllocateNewSpellList(unsigned int);

    void *pSpellData;   // TESSpellList::SpellData *, 0x8

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void FreeSpellList();
};   // 0x10
