// Functions of game/ai/Actor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSExtraData.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSFixedString.h"
#include <stdint.h>
#include "shared/FACTION_RANK.h"
#include "BSTArray_inst.h"
#include "types/ExtraDataList.h"
#include "Actor.h"

// @f4 0x140d85d90  game/ai/Actor.cpp:35666


// addr: 0x140d85d90
// src: reasoned from PC_PDB_2019 0x140d85d90

class BSScrapArrayAllocator;

extern float fFollowerTeleportOffsetFudgeSC_uValue_str;

void BSTArrayBase_ctor(void* array);
void BSTArrayBase_InitialReserve(void* array, void* functor, uint32_t capacity, uint32_t itemSize);
void BSTArrayBase_dtor(void* array);
void BSScrapArrayAllocator_Deallocate(void* allocator);
bool Actor_CollectFollowers(void* actor, void* followers);
float Actor_ComputeOffsetForFollowers_BSScrapArray(void* actor, void* followers, float spacing);

struct ScrapArray {
    void* heap;
    void* data;
    uint32_t capacity;
    uint32_t pad14;
    BSTArrayBase base;
};

float Actor::ComputeOffsetForFollowers()
{
    float result = 0.0f;
    ScrapArray followers;
    followers.heap = 0;
    followers.data = 0;
    followers.capacity = 0;
    BSTArrayBase_ctor(&followers.base);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(reinterpret_cast<BSScrapArrayAllocator*>(&followers));
    BSTArrayBase_InitialReserve(&followers.base, &functor, 0x20, 8);
    if (Actor_CollectFollowers(this, &followers))
        result = Actor_ComputeOffsetForFollowers_BSScrapArray(this, &followers, fFollowerTeleportOffsetFudgeSC_uValue_str);
    if (followers.data) {
        BSScrapArrayAllocator_Deallocate(&followers);
        followers.base.size = 0;
    }
    BSTArrayBase_dtor(&followers.base);
    return result;
}


// @f4 0x140da2b30  game/ai/Actor.cpp:23084
namespace ns_Actor_GetFactionMinorCrime {
// addr: 0x140da2b30
// src: public symbol Actor::GetFactionMinorCrime, PC_PDB_2019 0x140da2b30


// A faction record; the minor-crime reaction is at +0xf4.
struct TESFaction {
    char reserved[0xf4];
    int minorCrime;
};

BSExtraData* ExtraDataList_GetFactionChangesExtra(const ExtraDataList*);
void FactionUtil_IntegrateFactionArrays(void* out, const void* base, const void* changes);
void FactionUtil_CopyFactionArray(void* out, const void* base);
void BSTArrayBase_ctor(BSTArrayBase* self);
void BSTArrayBase_dtor(BSTArrayBase* self);

class BSTSmallArrayHeapAllocatorCore {
public:
    void BSTSmallArrayHeapAllocatorCore_Deallocate();

    uint32_t capacity : 31;
    uint32_t isLocal : 1;
};

template <uint32_t N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    BSTSmallArrayHeapAllocator() { capacity = 0; isLocal = 1; }
    union {
        void* heap;
        char local[N];
    };
};

template <class T, class Allocator>
class LocalBSTArray : public Allocator, public BSTArrayBase {
public:
    LocalBSTArray() { BSTArrayBase_ctor(this); }
    void Clear()
    {
        if (this->isLocal || this->heap) {
            this->BSTSmallArrayHeapAllocatorCore_Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
    }
    struct iterator {
        iterator(T* p) : ptr(p) {}
        T& operator*() const { return *ptr; }
        iterator& operator++() { ++ptr; return *this; }
        bool operator!=(const iterator& rhs) const { return ptr != rhs.ptr; }
        T* ptr;
    };
    T* data() { return (*(uint32_t*)this & 0x80000000u) ? (T*)this->local : (T*)this->heap; }
    iterator begin() { return iterator(this->size == 0 ? 0 : data()); }
    iterator end() { return iterator(this->size == 0 ? 0 : data() + this->size); }
};

template <class T, uint32_t N>
class BSTSmallArray : public LocalBSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> > {
};

class Actor {
public:
    int Actor_GetFactionMinorCrime();
private:
    char reserved0[0xe0];
    char* data_pObjectReference;
    char reserved1[0x18];
    ExtraDataList* spExtraList;
};

int Actor::Actor_GetFactionMinorCrime()
{
    int result = 0;
    BSTSmallArray<TESFaction*, 128> factionsA;
    char* npc = data_pObjectReference;
    BSExtraData* changes = ExtraDataList_GetFactionChangesExtra(spExtraList);
    if (changes) {
        FactionUtil_IntegrateFactionArrays(&factionsA, npc + 0xb8, (char*)changes + 0x20);
    } else {
        FactionUtil_CopyFactionArray(&factionsA, npc + 0xb8);
    }
    BSTSmallArray<TESFaction*, 128>::iterator it = factionsA.begin();
    BSTSmallArray<TESFaction*, 128>::iterator last = factionsA.end();
    for (; it != last; ++it) {
        if (*it) {
            result += (*it)->minorCrime;
        }
    }
    factionsA.Clear();
    return result;
}
}   // namespace ns_Actor_GetFactionMinorCrime

// @f4 0x140da2c40  game/ai/Actor.cpp:23100
namespace ns_Actor_GetFactionMajorCrime {
// addr: 0x140da2c40
// src: public symbol Actor::GetFactionMajorCrime, PC_PDB_2019 0x140da2c40


// A faction record; the major-crime value is at +0xf0.
struct TESFaction {
    char reserved[0xf0];
    int majorCrime;
};

BSExtraData* ExtraDataList_GetFactionChangesExtra(const ExtraDataList*);
void FactionUtil_IntegrateFactionArrays(void* out, const void* base, const void* changes);
void FactionUtil_CopyFactionArray(void* out, const void* base);
void BSTArrayBase_ctor(BSTArrayBase* self);
void BSTArrayBase_dtor(BSTArrayBase* self);

class BSTSmallArrayHeapAllocatorCore {
public:
    void BSTSmallArrayHeapAllocatorCore_Deallocate();

    uint32_t capacity : 31;
    uint32_t isLocal : 1;
};

template <uint32_t N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    BSTSmallArrayHeapAllocator() { capacity = 0; isLocal = 1; }
    union {
        void* heap;
        char local[N];
    };
};

template <class T, class Allocator>
class LocalBSTArray : public Allocator, public BSTArrayBase {
public:
    LocalBSTArray() { BSTArrayBase_ctor(this); }
    void Clear()
    {
        if (this->isLocal || this->heap) {
            this->BSTSmallArrayHeapAllocatorCore_Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
    }
    struct iterator {
        iterator(T* p) : ptr(p) {}
        T& operator*() const { return *ptr; }
        iterator& operator++() { ++ptr; return *this; }
        bool operator!=(const iterator& rhs) const { return ptr != rhs.ptr; }
        T* ptr;
    };
    T* data() { return (*(uint32_t*)this & 0x80000000u) ? (T*)this->local : (T*)this->heap; }
    iterator begin() { return iterator(this->size == 0 ? 0 : data()); }
    iterator end() { return iterator(this->size == 0 ? 0 : data() + this->size); }
};

template <class T, uint32_t N>
class BSTSmallArray : public LocalBSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> > {
};

class Actor {
public:
    int Actor_GetFactionMajorCrime();
private:
    char reserved0[0xe0];
    char* data_pObjectReference;
    char reserved1[0x18];
    ExtraDataList* spExtraList;
};

int Actor::Actor_GetFactionMajorCrime()
{
    int result = 0;
    BSTSmallArray<TESFaction*, 128> factionsA;
    char* npc = data_pObjectReference;
    BSExtraData* changes = ExtraDataList_GetFactionChangesExtra(spExtraList);
    if (changes) {
        FactionUtil_IntegrateFactionArrays(&factionsA, npc + 0xb8, (char*)changes + 0x20);
    } else {
        FactionUtil_CopyFactionArray(&factionsA, npc + 0xb8);
    }
    BSTSmallArray<TESFaction*, 128>::iterator it = factionsA.begin();
    BSTSmallArray<TESFaction*, 128>::iterator last = factionsA.end();
    for (; it != last; ++it) {
        if (*it) {
            result += (*it)->majorCrime;
        }
    }
    factionsA.Clear();
    return result;
}
}   // namespace ns_Actor_GetFactionMajorCrime

// @f4 0x140da3ac0  game/ai/Actor.cpp:23338
namespace ns_Actor_SetFactionRank {
class TESFaction;
typedef BSTArray<FACTION_RANK, BSTArrayHeapAllocator> FactionRanks;
class ExtraDataList {
public:
  void AddFactionChangesExtra() throw();
};
class ExtraFactionChanges : public BSExtraData {
public:
  void AddToFaction(TESFaction *, int) throw();
  void ExpelFromFaction(TESFaction *) throw();
  bool SetFactionRank(TESFaction *, int) throw();
  bool bRemoveCrimeFaction;
  FactionRanks FactionChangesA;
  TESFaction *pCrimeFaction;
};
BSExtraData *GetFactionChangesExtraData(const ExtraDataList *) throw();
struct TESActorBaseData {
  void *vtable;
  unsigned flags;
  char data[0x44];
  bool TestFlag(unsigned bit) const { return ((flags >> bit) & 1) != 0; }
  bool GetUsesLeveledTemplate(unsigned) const;
  void SetFactionRank(TESFaction *, char);
};
struct ActorBase {
  char form[0x68];
  TESActorBaseData actorData;
  FactionRanks FactionsA;
  char npcState[0x2c8 - 0xb8 - sizeof(FactionRanks)];
  TESFaction *pCrimeFaction;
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
  void BSTSmallArrayHeapAllocatorCore_Deallocate() throw();
};
void BSTArrayBase_ctor(BSTArrayBase *) throw();
void BSTArrayBase_dtor(BSTArrayBase *) throw();
template <class T, unsigned N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<T, N>,
                      public BSTArrayBase {
public:
  BSTSmallArray() { BSTArrayBase_ctor(this); }
  ~BSTSmallArray() {
    if (this->data()) {
      this->BSTSmallArrayHeapAllocatorCore_Deallocate();
      size = 0;
    }
    BSTArrayBase_dtor(this);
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
void FactionUtil_IntegrateFactionArrays(FactionArray &, const FactionRanks &,
                   const FactionRanks &) throw();

struct MiddleHighProcessData {
  char processData[0x2c];
  unsigned flags;
};
struct AIProcess {
  char processData[0x58];
  MiddleHighProcessData *middleHigh;
};
class Actor;
class TESObjectREFR {
public:
  struct Dispatch {
    void *formMethods[13];
    bool (*AddChange)(Actor *, unsigned);
    void *actorMethods[0x850 / 8 - 14];
    bool (*IsInFaction)(Actor *, TESFaction *);
  } *table;
  char formState[0x12];
  unsigned char formType;
};
class Actor : public TESObjectREFR {
  char formAndComponents[0xe0 - sizeof(TESObjectREFR)];
  ActorBase *objectReference;
  char referenceState[0x18];
  ExtraDataList *spExtraList;
  char actorState[0x2d0 - 0x108];
  unsigned m_uFlags;
  char runtimeData[0x300 - 0x2d4];
  AIProcess *currentProcess;
  char runtimeTimers[0x43c - 0x308];
  union {
    unsigned uiFlags;
    unsigned char flagBytes[4];
  };

public:
  void ClearCachedFactionFightReaction(bool);
  int GetFactionRank(const TESFaction *, bool) const;
  void SetFactionRank(TESFaction *, char);
  TESFaction *GetCrimeFaction() {
    TESFaction *f = 0;
    if (!(flagBytes[2] & 1)) {
      ExtraFactionChanges *changes = static_cast<ExtraFactionChanges *>(
          GetFactionChangesExtraData(spExtraList));
      if (changes)
        f = changes->pCrimeFaction;
      if (!f && (!changes || !changes->bRemoveCrimeFaction) && objectReference)
        f = objectReference->pCrimeFaction;
      if (f && GetFactionRank(f, false) < 0)
        f = 0;
    }
    return f;
  }
};

extern Actor *TESObjectREFR_pPlayerRefr;
struct BGSDefaultObjectManager {
  char formAndObjects[0x58];
  TESFaction *playerFaction;
};
extern BGSDefaultObjectManager &BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
namespace FactionRankChange {
struct Event {
  Actor *actor;
  TESFaction *faction;
  char rank;
};
} // namespace FactionRankChange
extern void *FactionRankChange_QEventSource() throw();
extern void BSTEventSource_FactionRankChange_Event_Notify(void *, const FactionRankChange::Event &) throw();

// src: PC_PDB_2019 0x140da3ac0
void Actor::SetFactionRank(TESFaction *apFaction, char acRank) {
  if (!apFaction)
    return;
  ActorBase *base = objectReference;
  if (base->actorData.TestFlag(5) &&
      !base->actorData.GetUsesLeveledTemplate(~0u)) {
    base->actorData.SetFactionRank(apFaction, acRank);
  } else {
    table->AddChange(this, 0x80000000u);
    FactionArray factionsA;
    ExtraFactionChanges *changes = static_cast<ExtraFactionChanges *>(
        GetFactionChangesExtraData(spExtraList));
    if (changes) {
      FactionUtil_IntegrateFactionArrays(factionsA, base->FactionsA, changes->FactionChangesA);
    } else {
      spExtraList->AddFactionChangesExtra();
      changes = static_cast<ExtraFactionChanges *>(
          GetFactionChangesExtraData(spExtraList));
    }
    bool found = false;
    for (TESFaction *faction : factionsA) {
      found = faction == apFaction;
      if (found)
        break;
    }
    if (found) {
      if (acRank == -1)
        changes->ExpelFromFaction(apFaction);
      else
        changes->SetFactionRank(apFaction, acRank);
    } else {
      changes->AddToFaction(apFaction, acRank);
    }
    if (this == TESObjectREFR_pPlayerRefr) {
      FactionRankChange::Event event = {this, apFaction, acRank};
      BSTEventSource_FactionRankChange_Event_Notify(FactionRankChange_QEventSource(), event);
    }
  }
  ClearCachedFactionFightReaction(true);
  TESFaction *crime = GetCrimeFaction();
  TESFaction *playerFaction = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance().playerFaction;
  if (playerFaction && table->IsInFaction(this, playerFaction) && crime)
    m_uFlags |= 0x40000000;
  if (currentProcess && currentProcess->middleHigh)
    currentProcess->middleHigh->flags &= ~0x08000000u;
}
}   // namespace ns_Actor_SetFactionRank
