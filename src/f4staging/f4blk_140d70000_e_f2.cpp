// src/f4staging/f4blk_140d70000_e_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSExtraData.h"
#include "BSTArray.h"
#include <float.h>

// @f4 0x140d7ef90
namespace f4m_140d7ef90 {
class TESFaction;
struct FACTION_RANK;
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {};
typedef BSTArray<FACTION_RANK, BSTArrayHeapAllocator> FactionRanks;
class ExtraDataList;
class ExtraFactionChanges : public BSExtraData {
public:
  bool bRemoveCrimeFaction;
  FactionRanks FactionChangesA;
};
BSExtraData *GetFactionChangesExtraData(const ExtraDataList *) throw();
struct ActorBase {
  char formAndActorData[0xb8];
  FactionRanks FactionsA;
};
template <class T, unsigned N> class BSTSmallArrayHeapAllocator {
  unsigned capacity : 31;
  unsigned local : 1;
  union {
    T storage[N];
    T *heap;
  };

public:
  BSTSmallArrayHeapAllocator() {
    capacity = 0;
    local = 1;
  }
  T *data() { return local ? storage : heap; }
  void FUN_141b11be0() throw();
};
void FUN_141b10d00(BSTArrayBase *) throw();
void FUN_141b10fc0(BSTArrayBase *) throw();
template <class T, unsigned N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<T, N>,
                      public BSTArrayBase {
public:
  BSTSmallArray() { FUN_141b10d00(this); }
  ~BSTSmallArray() {
    if (this->data()) {
      this->FUN_141b11be0();
      size = 0;
    }
    FUN_141b10fc0(this);
  }
  class iterator {
    T *item;

  public:
    iterator(T *p) : item(p) {}
    bool operator!=(const iterator &other) const { return item != other.item; }
    iterator &operator++() {
      ++item;
      return *this;
    }
    T &operator*() const { return *item; }
  };
  iterator begin() { return size == 0 ? 0 : this->data(); }
  iterator end() { return size == 0 ? 0 : this->data() + size; }
};
typedef BSTSmallArray<TESFaction *, 128> FactionArray;
void FUN_140147ea0(FactionArray &, const FactionRanks &, const FactionRanks &) throw();
void FUN_140148010(FactionArray &, const FactionRanks &) throw();
class Actor;
extern bool FUN_140dcd290(Actor &arActor, TESFaction *apFaction) throw();

extern float DAT_145ac7a08;
struct AITimeStamp {
  float fTime;
  bool IsSet() const { return fTime != -FLT_MAX; }
  float GetElapsedTime() const { return DAT_145ac7a08 - fTime; }
  void SetNow() { fTime = DAT_145ac7a08; }
};

class Actor {
  char formAndComponents[0xe0];
  ActorBase *objectReference;
  char referenceState[0x18];
  ExtraDataList *spExtraList;
  void GetFactions(FactionArray &out) {
    ActorBase *base = objectReference;
    ExtraFactionChanges *changes = static_cast<ExtraFactionChanges *>(
        GetFactionChangesExtraData(spExtraList));
    if (changes)
      FUN_140147ea0(out, base->FactionsA, changes->FactionChangesA);
    else
      FUN_140148010(out, base->FactionsA);
  }
  char actorState[0x330 - 0x108];
  TESFaction *pVendorFaction;
  char actorState2[0x3a4 - 0x338];
  AITimeStamp fCalculateVendorFactionTimer;

public:
  void CalculateCurrentVendorFaction();
};

// src: PC_PDB_2019 0x140d7ef90
void Actor::CalculateCurrentVendorFaction() {
  if (fCalculateVendorFactionTimer.IsSet() &&
      fCalculateVendorFactionTimer.GetElapsedTime() < 20.0f)
    return;
  if (pVendorFaction && FUN_140dcd290(*this, pVendorFaction))
    return;
  fCalculateVendorFactionTimer.SetNow();
  pVendorFaction = 0;
  FactionArray myfactionsA;
  GetFactions(myfactionsA);
  for (TESFaction *f : myfactionsA) {
    if (FUN_140dcd290(*this, f)) {
      pVendorFaction = f;
      if (pVendorFaction)
        break;
    }
  }
}
}   // namespace f4m_140d7ef90
