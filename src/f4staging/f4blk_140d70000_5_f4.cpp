// src/f4staging/f4blk_140d70000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSExtraData.h"
#include "BSSimpleList.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSScrapArray.h"

// @f4 0x140d75280
namespace f4m_140d75280 {
class BSHandleRefObject : public NiRefObject {
  public:
    void DecRefCount() {
        if ((_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

template <class T> class NiPointer {
  public:
    NiPointer() : m_pObject(0) {}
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
    operator T *() const { return m_pObject; }
    T *operator->() const { return m_pObject; }
    T *m_pObject;
};

template <int IndexBits, int AgeBits> class BSUntypedPointerHandle {
  public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
    unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};
class TESObjectREFR;
class HandleManager;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

template <class T, class Manager> class BSPointerHandleManagerInterface {
  public:
    typedef T ObjectType;
    typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > HandleType;
    static bool GetSmartPointer(const HandleType &aHandle, NiPointer<T> &spSmartPointerOut);
};
struct HandleEntry {
    unsigned int iHandleEntryBits;
    BSHandleRefObject *pObject;
};
extern HandleEntry DAT_1438cd030[];
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const HandleType &aHandle,
                                                                  NiPointer<T> &spSmartPointerOut) {
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry &rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T *>(rEntry.pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex)
            spSmartPointerOut = 0;
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut.m_pObject != 0;
}
template <class Interface> class BSPointerHandleSmartPointer : public NiPointer<typename Interface::ObjectType> {
  public:
    BSPointerHandleSmartPointer(const typename Interface::HandleType &aHandle) { Interface::GetSmartPointer(aHandle, *this); }
};
typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > ObjectRefSmartPointer;

typedef BSSimpleList<ObjectRefHandle> ObjectRefHandleList;
extern bool FUN_1400b3420(ObjectRefHandleList *self); // BSSimpleList::IsEmpty
extern void FUN_1400b4c40(ObjectRefHandleList *self, void *apDeallocateFn, void *apArg); // BSSimpleList::RemoveAll

class ExtraDataList {
  public:
    ObjectRefHandleList *GetDroppedItemList();
    void SetItemDropper(ObjectRefHandle ahDropper);
};
extern bool FUN_14008cc70(ExtraDataList *self); // RemoveDroppedItemListExtraData

class TESForm {
  public:
    virtual ~TESForm();
    char pad08[0x20 - 0x08];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
  public:
    bool GetQuestObject() const;
    void MarkAsDeleted();

    char pad30[0x100 - 0x30];
    ExtraDataList *spExtraList;
    char pad108[8];
};
class Actor : public TESObjectREFR {
  public:
    void HideDroppedItems();
};

// src: PC_PDB_2019 0x140d75280
void Actor::HideDroppedItems() {
    ObjectRefHandleList *pDroppedItems = spExtraList->GetDroppedItemList();
    while (pDroppedItems) {
        if (FUN_1400b3420(pDroppedItems)) {
            FUN_14008cc70(spExtraList);
            break;
        }
        ObjectRefSmartPointer spdropref(pDroppedItems->m_item);
        if (spdropref) {
            spdropref->spExtraList->SetItemDropper(ObjectRefHandle());
            if (!spdropref->GetQuestObject())
                spdropref->MarkAsDeleted();
        }
        ObjectRefHandleList *pNext = pDroppedItems->m_pkNext;
        if (pNext) {
            pDroppedItems->m_pkNext = pNext->m_pkNext;
            pDroppedItems->m_item.iBits = pNext->m_item.iBits;
            pNext->m_pkNext = 0;
            FUN_1400b4c40(pNext, 0, 0);
            MemoryManager::Instance().Deallocate(pNext, false);
        } else {
            pDroppedItems->m_item.iBits = 0;
        }
    }
}
}   // namespace f4m_140d75280

// @f4 0x140d75700
namespace f4m_140d75700 {
namespace PackageNS {
enum CRIME_TYPE {
  CRIME_STEAL,
  CRIME_PICKPOCKET,
  CRIME_TRESPASS,
  CRIME_ATTACK,
  CRIME_MURDER
};
}
class TESFaction {
public:
  char formAndReaction[0x58];
  unsigned flags;
  bool flagClear(unsigned bit) const { return !(flags & (1u << bit)); }
  bool FUN_1405a5690(PackageNS::CRIME_TYPE) const;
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
  TESFaction *pCrimeFaction;
};
BSExtraData *GetFactionChangesExtraData(const ExtraDataList *);
struct ActorBase {
  char formAndActorData[0xb8];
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
class Actor;
class TESObjectREFR {
public:
  struct Dispatch {
    void *methods[0x850 / 8];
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
  void GetFactions(FactionArray &out) {
    ActorBase *base = objectReference;
    ExtraFactionChanges *changes = static_cast<ExtraFactionChanges *>(
        GetFactionChangesExtraData(spExtraList));
    if (changes)
      FUN_140147ea0(out, base->FactionsA, changes->FactionChangesA);
    else
      FUN_140148010(out, base->FactionsA);
  }

  char actorState[0x43c - 0x108];
  union {
    unsigned uiFlags;
    unsigned char flagBytes[4];
  };

public:
  int FUN_140da3a30(const TESFaction *, bool) const;
  bool FUN_140d7e7a0(unsigned, TESObjectREFR *);
  bool GetIgnoreCrime(PackageNS::CRIME_TYPE, Actor *, TESObjectREFR *,
                      unsigned);
  TESFaction *GetCrimeFaction() {
    TESFaction *f = 0;
    if (!(flagBytes[2] & 1)) {
      ExtraFactionChanges *changes = static_cast<ExtraFactionChanges *>(
          GetFactionChangesExtraData(spExtraList));
      if (changes)
        f = changes->pCrimeFaction;
      if (!f && (!changes || !changes->bRemoveCrimeFaction) && objectReference)
        f = objectReference->pCrimeFaction;
      if (f && FUN_140da3a30(f, false) < 0)
        f = 0;
    }
    return f;
  }
};
extern Actor *DAT_145aa4388;
static __forceinline bool ignores(TESFaction *f, Actor *victim,
                                  PackageNS::CRIME_TYPE type) {
  return (victim && !f->flagClear(11) &&
          victim->table->IsInFaction(victim, f)) ||
         (f->FUN_1405a5690(type) && victim &&
          !victim->table->IsInFaction(victim, f));
}
// src: PC_PDB_2019 0x140d75700
bool Actor::GetIgnoreCrime(PackageNS::CRIME_TYPE aeType, Actor *apCriminal,
                           TESObjectREFR *apTarget, unsigned aiCrimeGold) {
  bool result = false;
  if (apCriminal) {
    Actor *victim = 0;
    if (apTarget) {
      if (apTarget->formType == 0x41)
        victim = static_cast<Actor *>(apTarget);
    }
    FactionArray myfactionsA;
    GetFactions(myfactionsA);
    for (TESFaction *f : myfactionsA) {
      result = f && ignores(f, victim, aeType);
      if (result)
        break;
    }
    TESFaction *crime = GetCrimeFaction();
    if (!result) {
      if (crime)
        result = ignores(crime, victim, aeType);
      if (!result && aeType != PackageNS::CRIME_PICKPOCKET &&
          (aeType != PackageNS::CRIME_ATTACK || apTarget != this))
        result =
            apCriminal == DAT_145aa4388 && FUN_140d7e7a0(aiCrimeGold, apTarget);
    }
  }
  return result;
}
}   // namespace f4m_140d75700

// @f4 0x140d759f0
namespace f4m_140d759f0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;  // thread memory context

struct ScopedMemoryContext {
  explicit ScopedMemoryContext(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
  ~ScopedMemoryContext() throw() { DAT_146a8c9c0 = saved; }

  uint32_t saved;
};

template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer() : m_pObject(0) {}
  NiPointer(const NiPointer &arOther) : m_pObject(arOther.m_pObject) {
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
};

class NiAVObject;

struct NiCollisionObjectVtbl {
  void *slots[40];
  void (*SetSceneGraphObject)(class NiCollisionObject *, NiAVObject *);
};

class NiCollisionObject : public NiRefObject {
public:
  NiAVObject *m_pSceneObject;  // 0x10
  void SetSceneGraphObject(NiAVObject *apSceneObject) {
    (*reinterpret_cast<NiCollisionObjectVtbl **>(this))->SetSceneGraphObject(this, apSceneObject);
  }
};

class NiAVObject : public NiRefObject {
public:
  char avPad[0x100 - sizeof(NiRefObject)];
  NiPointer<NiCollisionObject> spCollisionObject;  // 0x100
  void SetCollisionObject(NiCollisionObject *apCollisionObject) {
    spCollisionObject = apCollisionObject;
    if (spCollisionObject.m_pObject && spCollisionObject.m_pObject->m_pSceneObject != this)
      spCollisionObject.m_pObject->SetSceneGraphObject(this);
  }
};

class bhkWorld;

class hknpCharacterState {
public:
  enum hknpCharacterStateType {};
};

class hknpCharacterContext {
public:
  hknpCharacterState::hknpCharacterStateType getState() const;
};

class bhkCharacterStateChangeEvent {
public:
  hknpCharacterState::hknpCharacterStateType eFromState;  // 0x0
  hknpCharacterState::hknpCharacterStateType eToState;    // 0x4
};

class bhkCharacterController : public NiCollisionObject {
public:
  char controllerPad[0x30 - sizeof(NiCollisionObject)];
  char moveFinishSource[0xe0 - 0x30];
  char stateChangeSource[0x2a0 - 0xe0];
  hknpCharacterContext Context;  // 0x2a0
  void SetWorld(bhkWorld *apWorld);
  void ReleaseCachedCollisionObjects();
  void SetSceneGraphObject(NiAVObject *apSceneObject) {
    NiCollisionObject::SetSceneGraphObject(apSceneObject);
  }
};

class AIProcess {
public:
  bhkCharacterController *GetCharController();
  void SetCharController(NiPointer<bhkCharacterController> aspController);
};

class Actor;

extern hknpCharacterState::hknpCharacterStateType FUN_140dc5e80(const Actor &arActor);  // GetCCWantState
extern void FUN_140dee980(void *self, const bhkCharacterStateChangeEvent &arEvent);  // BSTEventSource<bhkCharacterStateChangeEvent>::Notify
extern void FUN_140df5190(void *self, void *pSink);  // BSTEventSource<bhkCharacterMoveFinishEvent>::UnregisterSink
extern void FUN_140df5330(void *self, void *pSink);  // BSTEventSource<bhkCharacterStateChangeEvent>::UnregisterSink

class Actor {
public:
  char actorPad[0x150];
  char moveFinishSink[0x10];    // 0x150
  char stateChangeSink[0x10];   // 0x160
  char actorPad2[0x300 - 0x170];
  AIProcess *pCurrentProcess;   // 0x300
  bool RemoveCharController();
};

// src: PC_PDB_2019 0x140d759f0
bool Actor::RemoveCharController() {
  ScopedMemoryContext context(0x38);
  bool bRemoved = false;
  if (pCurrentProcess) {
    bhkCharacterController *pController = pCurrentProcess->GetCharController();
    if (pController) {
      pController->SetWorld(0);
      bRemoved = true;
    }
  }
  if (pCurrentProcess) {
    bhkCharacterController *pController = pCurrentProcess->GetCharController();
    if (pController) {
      pController->ReleaseCachedCollisionObjects();
      NiAVObject *pSceneObject = pController->m_pSceneObject;
      if (pSceneObject)
        pSceneObject->SetCollisionObject(0);
      pController->SetSceneGraphObject(0);
      hknpCharacterState::hknpCharacterStateType eFromState = pController->Context.getState();
      hknpCharacterState::hknpCharacterStateType eToState = FUN_140dc5e80(*this);
      if (eFromState != eToState) {
        bhkCharacterStateChangeEvent stateChange;
        stateChange.eFromState = eFromState;
        stateChange.eToState = eToState;
        FUN_140dee980(pController->stateChangeSource, stateChange);
      }
      FUN_140df5190(pController->moveFinishSource, moveFinishSink);
      FUN_140df5330(pController->stateChangeSource, stateChangeSink);
    }
  }
  if (pCurrentProcess)
    pCurrentProcess->SetCharController(NiPointer<bhkCharacterController>());
  return bRemoved;
}
}   // namespace f4m_140d759f0

// @f4 0x140d75da0
namespace f4m_140d75da0 {
class NiAVObject;
class BSFixedString;


void FUN_141b10d00(BSTArrayBase* apArray);
void FUN_141b10fc0(BSTArrayBase* apArray);
bool FUN_141b10d50(BSTArrayBase* apArray, const BSTArrayBase::IAllocatorFunctor& arFunctor, uint32_t auiCount, uint32_t auiItemSize);

template <class T>
class BSScrapArray : public BSScrapArrayAllocator
{
public:
    BSScrapArray()
    {
        heap = 0;
        data = 0;
        capacity = 0;
        FUN_141b10d00(&kBase);
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kFunctor(this);
        FUN_141b10d50(&kBase, kFunctor, 2, sizeof(T));
    }

    ~BSScrapArray()
    {
        if (data)
        {
            Deallocate();
            kBase.size = 0;
        }
        FUN_141b10fc0(&kBase);
    }

    class iterator
    {
    public:
        iterator(T* apCurrent) { pCurrent[0] = apCurrent; }
        T& operator*() const { return *pCurrent[0]; }
        iterator& operator++()
        {
            ++pCurrent[0];
            return *this;
        }
        bool operator!=(const iterator& arOther) const { return pCurrent[0] != arOther.pCurrent[0]; }

        T* pCurrent[1];
    };

    iterator begin() { return iterator(!kBase.size ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(!kBase.size ? 0 : static_cast<T*>(data) + kBase.size); }

    BSTArrayBase kBase;
};

class bhkNPCollisionObject
{
public:
    void ReleaseSystemInstance();
};

class AIProcess
{
public:
    bhkNPCollisionObject* GetPoseBound() const;
};

class BSAnimationGraphManager
{
public:
    virtual ~BSAnimationGraphManager();

    struct DetachFunctor
    {
    };

    void FUN_140dd4c70(const DetachFunctor& arFunctor);

    volatile long lRefCount;
};

template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer()
    {
        T* pReleased = pObject;
        if (pReleased && _InterlockedDecrement(&pReleased->lRefCount) == 0)
            delete pReleased;
    }

    T* operator->() const { return pObject; }

    T* pObject;
};

class TESForm
{
public:
    virtual ~TESForm();
    virtual void VirtualSlot001();
    virtual void VirtualSlot002();
    virtual void VirtualSlot003();
    virtual void VirtualSlot004();
    virtual void VirtualSlot005();
    virtual void VirtualSlot006();
    virtual void VirtualSlot007();
    virtual void VirtualSlot008();
    virtual void VirtualSlot009();
    virtual void VirtualSlot010();
    virtual void VirtualSlot011();
    virtual void VirtualSlot012();
    virtual void VirtualSlot013();
    virtual void VirtualSlot014();
    virtual void VirtualSlot015();
    virtual void VirtualSlot016();
    virtual void VirtualSlot017();
    virtual void VirtualSlot018();
    virtual void VirtualSlot019();
    virtual void VirtualSlot020();
    virtual void VirtualSlot021();
    virtual void VirtualSlot022();
    virtual void VirtualSlot023();
    virtual void VirtualSlot024();
    virtual void VirtualSlot025();
    virtual void VirtualSlot026();
    virtual void VirtualSlot027();
    virtual void VirtualSlot028();
    virtual void VirtualSlot029();
    virtual void VirtualSlot030();
    virtual void VirtualSlot031();
    virtual void VirtualSlot032();
    virtual void VirtualSlot033();
    virtual void VirtualSlot034();
    virtual void VirtualSlot035();
    virtual void VirtualSlot036();
    virtual void VirtualSlot037();
    virtual void VirtualSlot038();
    virtual void VirtualSlot039();
    virtual void VirtualSlot040();
    virtual void VirtualSlot041();
    virtual void VirtualSlot042();
    virtual void VirtualSlot043();
    virtual void VirtualSlot044();
    virtual void VirtualSlot045();
    virtual void VirtualSlot046();
    virtual void VirtualSlot047();
    virtual void VirtualSlot048();
    virtual void VirtualSlot049();
    virtual void VirtualSlot050();
    virtual void VirtualSlot051();
    virtual void VirtualSlot052();
    virtual void VirtualSlot053();
    virtual void VirtualSlot054();
    virtual void VirtualSlot055();
    virtual void VirtualSlot056();
    virtual void VirtualSlot057();
    virtual void VirtualSlot058();
    virtual void VirtualSlot059();
    virtual void VirtualSlot060();
    virtual void VirtualSlot061();
    virtual void VirtualSlot062();
    virtual void VirtualSlot063();
    virtual void VirtualSlot064();
    virtual void VirtualSlot065();
    virtual void VirtualSlot066();
    virtual void VirtualSlot067();
    virtual void VirtualSlot068();
    virtual void VirtualSlot069();
    virtual void VirtualSlot070();
    virtual void VirtualSlot071();
    virtual void VirtualSlot072();
    virtual void VirtualSlot073();
    virtual void VirtualSlot074();
    virtual void VirtualSlot075();
    virtual void VirtualSlot076();
    virtual void VirtualSlot077();
    virtual void VirtualSlot078();
    virtual void VirtualSlot079();
    virtual void VirtualSlot080();
    virtual void VirtualSlot081();
    virtual void VirtualSlot082();
    virtual void VirtualSlot083();
    virtual void VirtualSlot084();
    virtual void VirtualSlot085();
    virtual void VirtualSlot086();
    virtual void VirtualSlot087();
    virtual void VirtualSlot088();
    virtual void VirtualSlot089();
    virtual void VirtualSlot090();
    virtual void VirtualSlot091();
    virtual void VirtualSlot092();
    virtual void VirtualSlot093();
    virtual void VirtualSlot094();
    virtual void VirtualSlot095();
    virtual void VirtualSlot096();
    virtual void VirtualSlot097();
    virtual void VirtualSlot098();
    virtual void VirtualSlot099();
    virtual void VirtualSlot100();
    virtual void VirtualSlot101();
    virtual void VirtualSlot102();
    virtual void VirtualSlot103();
    virtual void VirtualSlot104();
    virtual void VirtualSlot105();
    virtual void VirtualSlot106();
    virtual void VirtualSlot107();
    virtual void VirtualSlot108();
    virtual void VirtualSlot109();
    virtual void VirtualSlot110();
    virtual void VirtualSlot111();
    virtual void VirtualSlot112();
    virtual void VirtualSlot113();
    virtual void VirtualSlot114();
    virtual void VirtualSlot115();
    virtual void VirtualSlot116();
    virtual void VirtualSlot117();
    virtual void VirtualSlot118();
    virtual void VirtualSlot119();
    virtual void VirtualSlot120();
    virtual void VirtualSlot121();
    virtual void VirtualSlot122();
    virtual void VirtualSlot123();
    virtual void VirtualSlot124();
    virtual void VirtualSlot125();
    virtual void VirtualSlot126();
    virtual void VirtualSlot127();
    virtual void VirtualSlot128();
    virtual void VirtualSlot129();
    virtual void VirtualSlot130();
    virtual void VirtualSlot131();
    virtual void VirtualSlot132();
    virtual void VirtualSlot133();
    virtual void VirtualSlot134();
    virtual void VirtualSlot135();
    virtual void VirtualSlot136();
    virtual void VirtualSlot137();
    virtual void VirtualSlot138();
    virtual void VirtualSlot139();
    virtual NiAVObject* GetCurrent3D() const;

    void* pSourceFiles;
    uint32_t uiFormFlags;
    uint32_t uiFormID;
    uint16_t usInGameFormFlags;
    uint8_t ucFormType;
};

class NiRefObject
{
public:
    virtual ~NiRefObject();

    volatile long lRefCount;
};

class BSHandleRefObject : public NiRefObject
{
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
struct BGSInventoryListEvent;

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager>& arManager) const;
};

struct LoadedRefData
{
    void* pReserved00;
    void* pReserved08;
    void* pReserved10;
    void* pReserved18;
    uint16_t usFlags;
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent>,
                      public IAnimationGraphManagerHolder
{
public:
    bool GeneratePhysicsSaveExtra();
    bool Get3D(BSScrapArray<NiAVObject*>& arObjects) const;

    void* pReserved50[20];
    LoadedRefData* pLoadedData;
};

class hknpBSWorld
{
public:
    void FUN_141d6d8f0();
    void FUN_141d6d8b0();
    void unmarkForRead() { FUN_141d6d8f0(); }
    void unmarkForWrite() { FUN_141d6d8b0(); }
};

struct WorldMark
{
    WorldMark() : pWorld(0), iMode(2) {}
    ~WorldMark()
    {
        if (pWorld)
        {
            if (iMode == 0)
                pWorld->unmarkForRead();
            else
                pWorld->unmarkForWrite();
        }
    }

    hknpBSWorld* pWorld;
    int iMode;
};

struct ReleaseCollisionFunctor
{
    WorldMark* pMark;
};

struct ResetCollisionFunctor
{
    bool bEnable;
};

void FUN_140dddca0(NiAVObject* apRoot, ReleaseCollisionFunctor& arFunctor);
void FUN_140dddbd0(NiAVObject* apRoot, const ResetCollisionFunctor& arFunctor);

namespace BSClothUtils
{
    bool RemoveClothFromWorld(NiAVObject& arObject);
}

class BSRagdollContactListenerModifierInterface
{
public:
    static bool ReleaseRagdoll(NiAVObject* apObject);
};

class BSUtilities
{
public:
    static NiAVObject* GetObjectByName(NiAVObject* apRoot, const BSFixedString& arName, bool abTestScenegraph, bool abDepthFirst);
};

extern const BSFixedString DAT_1458d5010;

class Actor : public TESObjectREFR
{
public:
    virtual bool DetachHavok(NiAVObject* ap3d);
    bool RemoveCharController();

    void* pReservedF8[65];
    AIProcess* pCurrentProcess;
};

// src: PC_PDB_2019 0x140d75da0
bool Actor::DetachHavok(NiAVObject* ap3d)
{
    bool bResult = false;
    NiAVObject* pCurrent3D = GetCurrent3D();
    bool bOther3D = ap3d && pCurrent3D && pCurrent3D != ap3d;
    NiAVObject* p3D = ap3d ? ap3d : pCurrent3D;
    if (!bOther3D)
    {
        GeneratePhysicsSaveExtra();
        if (pCurrentProcess && pCurrentProcess->GetPoseBound())
            pCurrentProcess->GetPoseBound()->ReleaseSystemInstance();
        bResult = RemoveCharController();

        BSScrapArray<NiAVObject*> avObjA;
        Get3D(avObjA);
        for (auto pObject : avObjA)
            BSClothUtils::RemoveClothFromWorld(*pObject);

        BSRagdollContactListenerModifierInterface::ReleaseRagdoll(p3D);

        {
            BSTSmartPointer<BSAnimationGraphManager> spManager;
            if (GetAnimationGraphManagerImpl(spManager))
            {
                BSAnimationGraphManager::DetachFunctor kDetach;
                spManager->FUN_140dd4c70(kDetach);
            }
        }

        if (pLoadedData)
            pLoadedData->usFlags &= 0xfffe;
    }

    if (p3D)
    {
        WorldMark mark;
        ReleaseCollisionFunctor kRelease = { &mark };
        FUN_140dddca0(p3D, kRelease);
        if (NiAVObject* pNode = BSUtilities::GetObjectByName(p3D, DAT_1458d5010, true, true))
            FUN_140dddbd0(pNode, ResetCollisionFunctor());
        bResult = true;
    }
    return bResult;
}
}   // namespace f4m_140d75da0
