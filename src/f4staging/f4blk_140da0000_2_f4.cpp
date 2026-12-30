// src/f4staging/f4blk_140da0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSExtraData.h"
#include "BSTArray.h"

// @f4 0x140da2800
namespace f4m_140da2800 {
class TESFaction;
class ReactionList {
public:
  int FUN_1401659e0(TESFaction *) const;
};
class TESFaction {
public:
  char formAndName[0x30];
  ReactionList reaction;
};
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
BSExtraData *GetFactionChangesExtraData(const ExtraDataList *);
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
void FUN_140147ea0(FactionArray &, const FactionRanks &, const FactionRanks &);
void FUN_140148010(FactionArray &, const FactionRanks &);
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

public:
  int GetFactionReaction(Actor *, int &, TESFaction *&, TESFaction *&);
};
// src: PC_PDB_2019 0x140da2800
int Actor::GetFactionReaction(Actor *apActor, int &airank,
                              TESFaction *&apthisfaction,
                              TESFaction *&aptargfaction) {
  int bestSelf = -100000, worstOther = 100000, result = 0;
  FactionArray myfactionsA;
  GetFactions(myfactionsA);
  FactionArray hisfactionsA;
  apActor->GetFactions(hisfactionsA);
  for (TESFaction *mine : myfactionsA) {
    if (!mine)
      continue;
    for (TESFaction *his : hisfactionsA) {
      if (!his)
        continue;
      if (mine == his) {
        int score = mine->reaction.FUN_1401659e0(mine);
        if (score > bestSelf) {
          bestSelf = score;
          airank = 1;
          apthisfaction = mine;
          aptargfaction = mine;
          result = score;
        }
      } else if (bestSelf == -100000) {
        int score = mine->reaction.FUN_1401659e0(his);
        if (score < worstOther) {
          worstOther = score;
          airank = 1;
          apthisfaction = mine;
          aptargfaction = his;
          result = score;
        }
      }
    }
  }
  return result;
}
}   // namespace f4m_140da2800

// @f4 0x140da2d50
namespace f4m_140da2d50 {
class ExtraDataList;
class TESFaction;

extern "C" void FUN_141b10d00(BSTArrayBase* array);
extern "C" void FUN_141b10fc0(BSTArrayBase* array);
extern "C" void FUN_1405a5710(TESFaction* faction, int amount);

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : private Allocator, private BSTArrayBase {};

class BSTSmallArrayHeapAllocatorCore {
protected:
    union {
        struct {
            unsigned int capacity : 31;
            unsigned int localStorage : 1;
        };
        unsigned int capacityAndFlags;
    };

public:
    void Deallocate();
};

template <class T, unsigned int N>
class BSTSmallArrayHeapAllocator : protected BSTSmallArrayHeapAllocatorCore {
protected:
    union {
        T* heap;
        T storage[N];
    };

    BSTSmallArrayHeapAllocator()
    {
        capacity = 0;
        localStorage = true;
    }

    const T* GetData() const { return (capacityAndFlags & 0x80000000u) != 0 ? storage : heap; }
};

template <class T, unsigned int N>
class BSTSmallArray : private BSTSmallArrayHeapAllocator<T, N>, private BSTArrayBase {
public:
    BSTSmallArray() { FUN_141b10d00(this); }

    ~BSTSmallArray()
    {
        if (this->GetData()) {
            this->Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }

    const T* begin() const
    {
        const T* first;
        if (size == 0)
            first = nullptr;
        else
            first = this->GetData();
        return first;
    }

    const T* end() const
    {
        const T* last;
        if (size == 0)
            last = nullptr;
        else
            last = this->GetData() + size;
        return last;
    }
};

struct FACTION_RANK {
    TESFaction* faction;
    signed char rank;
};

class TESFaction {
public:
    bool TracksCrime() const { return (factionFlags >> 6) & 1; }

private:
    unsigned char factionForm[0x58];
    unsigned int factionFlags;
};

class TESNPC {
    unsigned char beforeFactions[0xb8];

public:
    BSTArray<FACTION_RANK> factions;
};

class ExtraFactionChanges : public BSExtraData {
    unsigned char beforeFactionChanges[8];

public:
    BSTArray<FACTION_RANK> factionChanges;
};

BSExtraData* GetFactionChangesExtraData(const ExtraDataList* extraList);

namespace FactionUtil {
void IntegrateFactionArrays(BSTSmallArray<TESFaction*, 128>& factions, const BSTArray<FACTION_RANK>& base,
                            const BSTArray<FACTION_RANK>& changes);
void CopyFactionArray(BSTSmallArray<TESFaction*, 128>& factions, const BSTArray<FACTION_RANK>& base);
}

class Actor {
public:
    void AddFactionMinorCrime(int amount);

private:
    void IntegrateFactionArrays(BSTSmallArray<TESFaction*, 128>& factions) const
    {
        const ExtraDataList* list = extraList;
        const TESNPC* npc = baseObject;
        const ExtraFactionChanges* changes = static_cast<ExtraFactionChanges*>(GetFactionChangesExtraData(list));
        if (changes)
            FactionUtil::IntegrateFactionArrays(factions, npc->factions, changes->factionChanges);
        else
            FactionUtil::CopyFactionArray(factions, npc->factions);
    }

    unsigned char referenceState[0xe0];
    TESNPC* baseObject;
    unsigned char inventoryState[0x18];
    ExtraDataList* extraList;
};

// src: PC_PDB_2019 0x140da2d50
void Actor::AddFactionMinorCrime(int amount)
{
    BSTSmallArray<TESFaction*, 128> factions;
    IntegrateFactionArrays(factions);
    for (TESFaction* faction : factions) {
        if (faction && faction->TracksCrime())
            FUN_1405a5710(faction, amount);
    }
}
}   // namespace f4m_140da2d50

// @f4 0x140da2e80
namespace f4m_140da2e80 {
class ExtraDataList;
class TESFaction;

extern "C" void FUN_141b10d00(BSTArrayBase* array);
extern "C" void FUN_141b10fc0(BSTArrayBase* array);
extern "C" void FUN_1405a5750(TESFaction* faction, int amount);

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : private Allocator, private BSTArrayBase {};

class BSTSmallArrayHeapAllocatorCore {
protected:
    union {
        struct {
            unsigned int capacity : 31;
            unsigned int localStorage : 1;
        };
        unsigned int capacityAndFlags;
    };

public:
    void Deallocate();
};

template <class T, unsigned int N>
class BSTSmallArrayHeapAllocator : protected BSTSmallArrayHeapAllocatorCore {
protected:
    union {
        T* heap;
        T storage[N];
    };

    BSTSmallArrayHeapAllocator()
    {
        capacity = 0;
        localStorage = true;
    }

    const T* GetData() const { return (capacityAndFlags & 0x80000000u) != 0 ? storage : heap; }
};

template <class T, unsigned int N>
class BSTSmallArray : private BSTSmallArrayHeapAllocator<T, N>, private BSTArrayBase {
public:
    BSTSmallArray() { FUN_141b10d00(this); }

    ~BSTSmallArray()
    {
        if (this->GetData()) {
            this->Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }

    const T* begin() const
    {
        const T* first;
        if (size == 0)
            first = nullptr;
        else
            first = this->GetData();
        return first;
    }

    const T* end() const
    {
        const T* last;
        if (size == 0)
            last = nullptr;
        else
            last = this->GetData() + size;
        return last;
    }
};

struct FACTION_RANK {
    TESFaction* faction;
    signed char rank;
};

class TESFaction {
public:
    bool TracksCrime() const { return (factionFlags >> 6) & 1; }

private:
    unsigned char factionForm[0x58];
    unsigned int factionFlags;
};

class TESNPC {
    unsigned char beforeFactions[0xb8];

public:
    BSTArray<FACTION_RANK> factions;
};

class ExtraFactionChanges : public BSExtraData {
    unsigned char beforeFactionChanges[8];

public:
    BSTArray<FACTION_RANK> factionChanges;
};

BSExtraData* GetFactionChangesExtraData(const ExtraDataList* extraList);

namespace FactionUtil {
void IntegrateFactionArrays(BSTSmallArray<TESFaction*, 128>& factions, const BSTArray<FACTION_RANK>& base,
                            const BSTArray<FACTION_RANK>& changes);
void CopyFactionArray(BSTSmallArray<TESFaction*, 128>& factions, const BSTArray<FACTION_RANK>& base);
}

class Actor {
public:
    void AddFactionMajorCrime(int amount);

private:
    void IntegrateFactionArrays(BSTSmallArray<TESFaction*, 128>& factions) const
    {
        const ExtraDataList* list = extraList;
        const TESNPC* npc = baseObject;
        const ExtraFactionChanges* changes = static_cast<ExtraFactionChanges*>(GetFactionChangesExtraData(list));
        if (changes)
            FactionUtil::IntegrateFactionArrays(factions, npc->factions, changes->factionChanges);
        else
            FactionUtil::CopyFactionArray(factions, npc->factions);
    }

    unsigned char referenceState[0xe0];
    TESNPC* baseObject;
    unsigned char inventoryState[0x18];
    ExtraDataList* extraList;
};

// src: PC_PDB_2019 0x140da2d50
void Actor::AddFactionMajorCrime(int amount)
{
    BSTSmallArray<TESFaction*, 128> factions;
    IntegrateFactionArrays(factions);
    for (TESFaction* faction : factions) {
        if (faction && faction->TracksCrime())
            FUN_1405a5750(faction, amount);
    }
}
}   // namespace f4m_140da2e80
