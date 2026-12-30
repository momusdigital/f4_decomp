// Functions of shared/formcomponents/TESSpellList in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include <new>
#include "types/TESShout.h"

// @f4 0x140166c80  shared/formcomponents/TESSpellList.cpp:248
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

extern TESFile *TESForm_GetFile(const TESForm *self, int aiIndex);
extern void TESForm_AddCompileIndex(unsigned &aiID, TESFile *apFile);
extern TESForm *TESForm_GetFormByNumericID(unsigned aiSearchID);

class SpellItem : public TESForm {};
class TESLevSpell : public TESForm {};

template<class T>
union SpellSlot {
  unsigned formID;
  T *spell;

  SpellSlot &operator=(T *value) { spell = value; return *this; }
  unsigned GetFormID() const { return formID; }

  static SpellSlot *Allocate(unsigned count) {
    return new SpellSlot[count];
  }
  static T *Cast(TESForm *form) { return dynamic_cast<T *>(form); }
  static void *operator new[](size_t size) {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
  static void operator delete[](void *memory) {
    MemoryManager::Instance().Deallocate(memory, false);
  }
};

template<class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  ~BSScrapArray() { Clear(); }
  void Clear() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
  template<class U> void CopyTo(U *dest) {
    for (unsigned i = 0; i < Count(); ++i)
      dest[i] = (*this)[i];
  }
  explicit BSScrapArray(unsigned count) { Reserve(count); }
  void Reserve(unsigned count) {
    InitialReserve(GetAllocatorFunctor(), count, ElementSize());
  }
  void push_back(const T &value) {
    unsigned index = Add();
    if (index != 0xFFFFFFFF)
      new (&(*this)[index]) T(value);
  }
  const BSTArrayAllocatorFunctor<BSScrapArrayAllocator> GetAllocatorFunctor() {
    return BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this);
  }
  unsigned Add() {
    const unsigned allocSize = QAllocSize();
    return AddUninitialized(GetAllocatorFunctor(), allocSize, ElementSize());
  }
  T *items() { return static_cast<T *>(QBuffer()); }
  T *begin() { return items(); }
  T &operator[](unsigned i) { return begin()[i]; }
  static unsigned ElementSize() { return sizeof(T); }
  unsigned Count() const { return size; }
  bool empty() const { return Count() == 0; }
};

static inline int GetFormType(const TESForm *form) {
  return static_cast<int>(form->cFormType);
}

class TESSpellList : public BaseFormComponent {
public:
  struct SpellData {
    SpellSlot<SpellItem> *spells;
    SpellSlot<TESLevSpell> *levSpells;
    SpellSlot<TESShout> *shouts;
    unsigned numSpells;
    unsigned numLevSpells;
    unsigned numShouts;

    unsigned GetSpellCount() const { return numSpells; }

    SpellSlot<TESLevSpell> &GetLeveledSpell(unsigned i) { return levSpells[i]; }
    SpellSlot<TESShout> &GetShout(unsigned i) { return shouts[i]; }
    SpellSlot<SpellItem> &GetSpell(unsigned index) { return spells[index]; }
  };
  SpellData *pSpellData;
  SpellData *GetSpellData() const { return pSpellData; }
  void SetSpell(unsigned i, SpellItem *item) { GetSpellData()->GetSpell(i) = item; }
  unsigned GetSpellCount() const { return GetSpellData()->GetSpellCount(); }
  virtual void InitComponent(TESForm *apOwner);
};

// src: PC_PDB_2019 0x140166c80
void TESSpellList::InitComponent(TESForm *apOwner) {
  if (!GetSpellData())
    return;
  TESFile *file = apOwner ? TESForm_GetFile(apOwner, -1) : 0;
  BSScrapArray<SpellItem *> spellsA(GetSpellCount());
  BSScrapArray<TESLevSpell *> leveledSpellsA(GetSpellCount());
  BSScrapArray<TESShout *> shoutsA(GetSpellCount());

  for (unsigned i = 0; i < GetSpellCount(); ++i) {
    unsigned tempint = GetSpellData()->GetSpell(i).GetFormID();
    TESForm_AddCompileIndex(tempint, file);
    TESForm *form = TESForm_GetFormByNumericID(tempint);

    if (!form) {
      SetSpell(i, 0);
      if (apOwner)
        apOwner->GetFormEditorIDLength();
      continue;
    }
    SetSpell(i, 0);
    switch (GetFormType(form)) {
    case 0x19: {
      SpellItem *spell = SpellSlot<SpellItem>::Cast(form);
      SetSpell(i, spell);
      spellsA.push_back(spell);
      break;
    }
    case 0x55: {
      TESLevSpell *levSpell = SpellSlot<TESLevSpell>::Cast(form);
      if (levSpell)
        leveledSpellsA.push_back(levSpell);
      break;
    }
    case 0x7b: {
      TESShout *shout = SpellSlot<TESShout>::Cast(form);
      if (shout)
        shoutsA.push_back(shout);
      break;
    }
    }
  }
  const unsigned otherCount = shoutsA.Count() + leveledSpellsA.Count();
  const unsigned numLev = leveledSpellsA.Count();
  const unsigned numShouts = shoutsA.Count();

  if (otherCount != 0 || spellsA.Count() != GetSpellCount()) {
    SpellSlot<SpellItem> *newSpells = 0;
    if (!spellsA.empty()) {
      newSpells = SpellSlot<SpellItem>::Allocate(spellsA.Count());
      spellsA.CopyTo(newSpells);
    }
    delete[] GetSpellData()->spells;
    GetSpellData()->spells = newSpells;
    GetSpellData()->numSpells = spellsA.Count();
  }
  if (numLev) {
    GetSpellData()->levSpells = SpellSlot<TESLevSpell>::Allocate(numLev);
    for (unsigned i = 0; i < numLev; ++i)
      GetSpellData()->GetLeveledSpell(i) = leveledSpellsA[i];
    GetSpellData()->numLevSpells = numLev;
  }
  if (numShouts) {
    GetSpellData()->shouts = SpellSlot<TESShout>::Allocate(numShouts);
    for (unsigned i = 0; i < numShouts; ++i)
      GetSpellData()->GetShout(i) = shoutsA[i];
    GetSpellData()->numShouts = numShouts;
  }
}
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
