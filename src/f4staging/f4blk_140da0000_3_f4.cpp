// src/f4staging/f4blk_140da0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSExtraData.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140da3040
namespace f4m_140da3040 {
class ExtraDataList;
class TESFaction;
class TESForm { unsigned char formData[0x20]; };

enum FIGHT_REACTION {
    kNeutral = 0,
    kEnemy = 1,
    kAlly = 2
};

class TESReactionForm {
public:
    FIGHT_REACTION GetFactionCombatRelation(TESForm* form);
};

class TESFaction : public TESForm {
    unsigned char fullName[0x10];
public:
    TESReactionForm reactions;
};

extern "C" void FUN_141b10d00(BSTArrayBase* array);
extern "C" void FUN_141b10fc0(BSTArrayBase* array);

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : private Allocator, private BSTArrayBase {};

class BSTSmallArrayHeapAllocatorCore {
protected:
    unsigned int capacity : 31;
    unsigned int localStorage : 1;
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

    BSTSmallArrayHeapAllocator() {
        capacity = 0;
        localStorage = true;
    }

    const T* GetData() const {
        const T* data;
        if (localStorage)
            data = storage;
        else
            data = heap;
        return data;
    }
};

template <class T, unsigned int N>
class BSTSmallArray : private BSTSmallArrayHeapAllocator<T, N>, private BSTArrayBase {
public:
    BSTSmallArray() { FUN_141b10d00(this); }

    ~BSTSmallArray() {
        if (this->GetData()) {
            this->Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }

    const T* begin() const {
        const T* position;
        if (size == 0)
            position = nullptr;
        else
            position = this->GetData();
        return position;
    }

    const T* end() const {
        const T* position;
        if (size == 0)
            position = nullptr;
        else
            position = this->GetData() + size;
        return position;
    }
};

struct FACTION_RANK {
    TESFaction* faction;
    signed char rank;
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
    FIGHT_REACTION GetFactionFightReaction(TESFaction* faction);

private:
    void IntegrateFactionArrays(BSTSmallArray<TESFaction*, 128>& factions) const {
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

// src: PC_PDB_2019 0x140da3040
FIGHT_REACTION Actor::GetFactionFightReaction(TESFaction* faction) {
    FIGHT_REACTION reaction = kNeutral;
    if (faction) {
        BSTSmallArray<TESFaction*, 128> factions;
        IntegrateFactionArrays(factions);
        TESFaction* const* position = factions.begin();
        TESFaction* const* end = factions.end();
        if (position != end) {
            do {
                const FIGHT_REACTION relation = faction->reactions.GetFactionCombatRelation(*position);
                if (reaction != kAlly || relation == kEnemy) {
                    reaction = relation;
                    if (reaction == kEnemy)
                        break;
                }
            } while (++position != end);
        }
    }
    return reaction;
}
}   // namespace f4m_140da3040

// @f4 0x140da35a0
namespace f4m_140da35a0 {
// Actor::ClearCachedFactionFightReaction (0x140da35a0): forgets the cached fight reactions of the actor's
// knowledge (and, when asked, the other actors' and the player's reaction to this actor), then forces a
// detection update.

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++() { ++pItem; return *this; }
        const T& operator*() const { return *pItem; }
        const T* operator->() const { return pItem; }
        const T* pItem;
    };

    const_iterator begin() const { const T* p = 0; if (size) p = static_cast<const T*>(data); return const_iterator(p); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }
};

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

enum FIGHT_REACTION
{
    FIGHT_REACTION_NEUTRAL = 0,
    FIGHT_REACTION_ENEMY = 1,
    FIGHT_REACTION_ALLY = 2,
    FIGHT_REACTION_FRIEND = 3,
    FIGHT_REACTION_UNCALCULATED = 4
};

struct AITimeStamp
{
    AITimeStamp() {}
    explicit AITimeStamp(float afTime) : fTime(afTime) {}
    float fTime;
};

class ActorKnowledge
{
public:
    void ClearCachedFightReaction()
    {
        eFightReaction = FIGHT_REACTION_UNCALCULATED;
        kFightReactionTime = AITimeStamp(-3.402823466e+38f);
    }

    char cPad00[0x18];
    FIGHT_REACTION eFightReaction;  // 18
    AITimeStamp kFightReactionTime; // 1c
};

class Actor;

class AIProcess
{
public:
    BSReadWriteLock* FUN_140e4ba40();                                               // the knowledge array lock
    BSTArray<BSTTuple<void*, ActorKnowledge*> >* FUN_140e4ba60();                   // QKnowledgeArray
    ActorKnowledge* GetActorKnowledge(Actor* apActor) const;
    void ForceDetectionUpdate();

    char cPad00[0x10];
    void* pHigh;                    // 10
    char cPad18[0xdf - 0x18];
    unsigned char cProcessLevel;    // df
};

class ClearActorCachedFightReactionFunctor
{
public:
    Actor* pActor;
};

class ProcessLists
{
public:
    template <class F>
    void ForHighProcessArray(F& arFunctor) const;
};

extern ProcessLists* DAT_1458cee98;   // ProcessLists::pinstanceS

class Actor
{
public:
    void ClearCachedFactionFightReaction(bool abClearOtherActors);
    int GetProcessLevel() const { return currentProcess ? currentProcess->cProcessLevel : -1; }

    char cPad000[0x300];
    AIProcess* currentProcess;      // 300
};

extern Actor* DAT_145aa4388;   // the player

// src: PC_PDB_2019 0x140da35a0
void Actor::ClearCachedFactionFightReaction(bool abClearOtherActors)
{
    if (GetProcessLevel() == 0)
    {
        AIProcess* pProcess = currentProcess;
        if (pProcess->pHigh)
        {
            BSAutoReadLock kLock(pProcess->FUN_140e4ba40());
            const BSTArray<BSTTuple<void*, ActorKnowledge*> >& kKnowledge = *pProcess->FUN_140e4ba60();
            for (BSTArray<BSTTuple<void*, ActorKnowledge*> >::const_iterator it = kKnowledge.begin(), itEnd = kKnowledge.end(); it != itEnd; ++it)
                it->second->ClearCachedFightReaction();
        }
        if (abClearOtherActors)
        {
            {
                ClearActorCachedFightReactionFunctor kFunctor;
                kFunctor.pActor = this;
                DAT_1458cee98->ForHighProcessArray(kFunctor);
            }
            Actor* pPlayer = DAT_145aa4388;
            if (pPlayer->currentProcess)
            {
                ActorKnowledge* pKnowledge = pPlayer->currentProcess->GetActorKnowledge(this);
                if (pKnowledge)
                {
                    pKnowledge->ClearCachedFightReaction();
                    pPlayer->currentProcess->ForceDetectionUpdate();
                }
            }
        }
        currentProcess->ForceDetectionUpdate();
    }
}
}   // namespace f4m_140da35a0

// @f4 0x140da3860
namespace f4m_140da3860 {
class ExtraDataList;
class TESFaction;

extern "C" void FUN_141b10d00(BSTArrayBase* array);
extern "C" void FUN_141b10fc0(BSTArrayBase* array);

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : private Allocator, private BSTArrayBase {};

class BSTSmallArrayHeapAllocatorCore {
protected:
    unsigned int capacity : 31;
    unsigned int localStorage : 1;

public:
    void Deallocate();
};

template <class T, unsigned int N>
class BSTSmallArrayHeapAllocator : protected BSTSmallArrayHeapAllocatorCore {
protected:
    union {
        T* heap;
        unsigned char storage[sizeof(T) * N];
    };

    BSTSmallArrayHeapAllocator()
    {
        capacity = 0;
        localStorage = true;
    }

    const T* GetData() const { return localStorage ? reinterpret_cast<const T*>(storage) : heap; }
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

    T operator[](unsigned int index) const { return this->GetData()[index]; }
    unsigned int GetSize() const { return size; }
};

struct FACTION_RANK {
    TESFaction* faction;
    signed char rank;
};

class TESFaction {
public:
    bool IsOwnershipFaction() const { return (factionFlags >> 15) & 1; }

private:
    unsigned char factionForm[0x58];
    unsigned int factionFlags;
};

class TESNPC {
public:
    unsigned char beforeFactions[0xb8];
    BSTArray<FACTION_RANK> factions;
};

class ExtraFactionChanges : public BSExtraData {
public:
    unsigned char beforeFactionChanges[8];
    BSTArray<FACTION_RANK> factionChanges;
};

BSExtraData* GetFactionChangesExtraData(const ExtraDataList* extraList);

namespace FactionUtil {
void IntegrateFactionArrays(BSTSmallArray<TESFaction*, 128>& factions, const BSTArray<FACTION_RANK>& base,
                            const BSTArray<FACTION_RANK>& changes);
void CopyFactionArray(BSTSmallArray<TESFaction*, 128>& factions, const BSTArray<FACTION_RANK>& base);
}

class BGSRelationship {
public:
    enum RELATIONSHIP_LEVEL : int;
};

class PlayerCharacter {
public:
    void AddOwnerFactionFriendship(TESFaction* faction, BGSRelationship::RELATIONSHIP_LEVEL relationship);
    void RemoveOwnerFactionFriendship(TESFaction* faction, BGSRelationship::RELATIONSHIP_LEVEL relationship);
};

extern PlayerCharacter* DAT_145aa4388;

class Actor {
public:
    void AddRemoveRelationsonOwnershipFactionsToPlayer(bool add, unsigned int relationship);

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
    unsigned char beforeExtraList[0x100 - 0xe8];
    ExtraDataList* extraList;
};

// src: PC_PDB_2019 0x140da3860
void Actor::AddRemoveRelationsonOwnershipFactionsToPlayer(bool add, unsigned int relationship)
{
    BSTSmallArray<TESFaction*, 128> factions;
    IntegrateFactionArrays(factions);
    const BGSRelationship::RELATIONSHIP_LEVEL level = static_cast<BGSRelationship::RELATIONSHIP_LEVEL>(relationship);
    for (unsigned int index = 0; index < factions.GetSize(); ++index) {
        if (factions[index]->IsOwnershipFaction()) {
            if (add)
                DAT_145aa4388->AddOwnerFactionFriendship(factions[index], level);
            else
                DAT_145aa4388->RemoveOwnerFactionFriendship(factions[index], level);
        }
    }
}
}   // namespace f4m_140da3860

// @f4 0x140da3dd0
namespace f4m_140da3dd0 {
class AIProcess;
class Actor;
class Crime;
class ProcessLists;
class TESFaction;
class TESForm;
class TESNPC;
class TESObjectREFR;
extern class TESFaction *FUN_140d7ed10(Actor const *self);
extern class TESForm *FUN_14047ed20(TESObjectREFR const *self);
extern bool FUN_140023870(void *aHandle, void *spSmartPointerOut);
extern void FUN_140e2cc70(AIProcess *self, bool abFlag);
extern unsigned int FUN_140f51020(Crime const *self);
extern unsigned short FUN_140da4150(Actor *self, int aeType,
                                    class TESFaction *apCrimeFaction,
                                    unsigned int aiValue);
extern bool FUN_140f50a50(Crime *self);
extern void FUN_1405a55c0(TESFaction *self, bool abVal, bool abClearCrime);
extern int FUN_1400431d0(char *apDest, unsigned __int64 auiSize,
                         char const *apFormat, ...);
extern void FUN_140ae1e90(char const *apcMessageA, char const *apcSoundA,
                          bool abThrottle, bool abWarning);
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
  void DecRefCount() {
    if (((unsigned)_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
      DeleteThis();
  }
  long uiRefCount;
};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  NiPointer(const NiPointer &other) : m_pObject(other.m_pObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  NiPointer &operator=(const NiPointer &rhs) {
    if (m_pObject != rhs.m_pObject) {
      T *old = m_pObject;
      if (rhs.m_pObject)
        rhs.m_pObject->IncRefCount();
      m_pObject = rhs.m_pObject;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned iBits;
};

template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle() {}
  NiPointer<T> get() const;
  template <class U> BSPointerHandle(const BSPointerHandle<U, Handle> &aRhs) {
    this->iBits = aRhs.iBits;
  }
  template <class U>
  bool operator==(const BSPointerHandle<U, Handle> &aRhs) const {
    return this->iBits == aRhs.iBits;
  }
  template <class U>
  bool operator!=(const BSPointerHandle<U, Handle> &aRhs) const {
    return this->iBits != aRhs.iBits;
  }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectRefHandle;

class TESForm {
public:
  struct Methods {
    void *beforeCrimeGold[215];
    unsigned (*ModCrimeGoldValue)(Actor *, TESFaction *, bool, int);
  };
  virtual ~TESForm();
  Methods *GetMethods() const {
    return *reinterpret_cast<Methods *const *>(this);
  }
  char flagsAndID[0x1a - 8];
  unsigned char formType;
};
struct TESFullName {
  struct Methods {
    void *baseMethods[8];
    const char *(*GetFullName)(const TESFullName *);
  } *methods;
  const char *GetFullName() const { return methods->GetFullName(this); }
};
class TESFaction : public TESForm {
public:
  TESFullName fullName;
};
class TESNPC : public TESForm {
public:
  char actorBaseData[0x2c8 - 0x20];
  TESFaction *pCrimeFaction;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {
public:
  char actorData[0x300 - 0x30];
  AIProcess *pCurrentProcess;
  void AddCrimeTrackingFactionCrimeGold(Crime *apCrime);
};
class Crime {
public:
  unsigned iRefCount;
  int ecrime;
  unsigned hCrimetarget;
  ActorHandle hCriminal;
  char crimeData[0x58 - 0x10];
  unsigned iCrimeGoldAdded;
  TESFaction *pCrimeFaction;
};
class ProcessLists {
public:
  ActorHandle GetActorRefInHigh(TESFaction *, bool, bool);
  ActorHandle GetActorRefInHigh(TESNPC *, bool);
};
extern unsigned DAT_1438cce04;
extern ProcessLists *DAT_1458cee98;
extern Actor *DAT_1459d6fd0;
extern const char *DAT_1437321e8;
struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry DAT_1438cd030[];

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef T ObjectType;
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> HandleType;
  static HandleType CreateHandle(T *apPtr);
  static HandleType GetHandle(T *apPtr) {
    if (apPtr && (apPtr->uiRefCount & 0x3ff) == 0) {
      HandleType hNull;
      hNull.iBits = DAT_1438cce04;
      return hNull;
    }
    return CreateHandle(apPtr);
  }
  static bool GetSmartPointer(const HandleType &aHandle,
                              NiPointer<T> &spSmartPointerOut);
  static bool GetSmartPointer(HandleType &aHandle,
                              NiPointer<T> &spSmartPointerOut);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const HandleType &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    HandleType &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
      aHandle.iBits = DAT_1438cce04;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

template <class T, class H> NiPointer<T> BSPointerHandle<T, H>::get() const {
  NiPointer<T> result;
  BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(*this,
                                                                     result);
  return result;
}
template <class Interface>
class BSPointerHandleSmartPointer
    : public NiPointer<typename Interface::ObjectType> {
public:
  BSPointerHandleSmartPointer(typename Interface::HandleType aHandle) {
    const typename Interface::HandleType &rHandle = aHandle;
    Interface::GetSmartPointer(rHandle, *this);
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefManager;
typedef BSPointerHandleSmartPointer<ActorManager> ActorSmartPointer;
// src: PC_PDB_2019 0x140da3dd0
void Actor::AddCrimeTrackingFactionCrimeGold(Crime *apCrime) {
  if (!apCrime)
    return;
  TESFaction *faction = apCrime->pCrimeFaction;
  if (!faction)
    faction = FUN_140d7ed10(this);
  TESForm *owner = FUN_14047ed20(this);
  if (!faction && owner) {
    ActorHandle invalid;
    invalid.iBits = DAT_1438cce04;
    NiPointer<Actor> ownerActor = invalid.get();
    if (owner->formType == 14) {
      faction = static_cast<TESFaction *>(owner);
      ownerActor = DAT_1458cee98->GetActorRefInHigh(faction, false, true).get();
      if (ownerActor)
        faction = FUN_140d7ed10(ownerActor);
    } else {
      TESNPC *npc = static_cast<TESNPC *>(owner);
      ownerActor = DAT_1458cee98->GetActorRefInHigh(npc, false).get();
      if (!ownerActor)
        faction = npc->pCrimeFaction;
      else
        faction = FUN_140d7ed10(ownerActor);
    }
  }
  if (!faction)
    return;
  apCrime->pCrimeFaction = faction;
  ActorSmartPointer spact(apCrime->hCriminal);

  if (spact) {
    if (spact->pCurrentProcess)
      FUN_140e2cc70(spact->pCurrentProcess, false);
    if (spact == DAT_1459d6fd0) {
      TESFaction *crimeFaction = apCrime->pCrimeFaction;
      int type = apCrime->ecrime;
      unsigned short gold =
          FUN_140da4150(this, type, crimeFaction, FUN_140f51020(apCrime));
      bool violent = FUN_140f50a50(apCrime);
      apCrime->iCrimeGoldAdded = gold;
      spact->GetMethods()->ModCrimeGoldValue(spact, faction, violent, gold);
      FUN_1405a55c0(faction, true, true);
      if (gold) {
        char strTemp[260];
        const char *name = faction->fullName.GetFullName();
        FUN_1400431d0(strTemp, sizeof(strTemp), "%u %s %s", gold, DAT_1437321e8,
                      name ? name : "");
        FUN_140ae1e90(strTemp, 0, true, true);
      }
    }
  }
  apCrime->pCrimeFaction = faction;
}
}   // namespace f4m_140da3dd0
