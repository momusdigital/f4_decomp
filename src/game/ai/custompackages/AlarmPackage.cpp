// Functions of game/ai/custompackages/AlarmPackage in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BaseFormComponent.h"
#include "BSReadWriteLock.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <new>
#include <float.h>
#include "Setting.h"
#include "BSSimpleList.h"
#include <intrin.h>
#include "TESForm.h"
#include <type_traits>
#include "MemoryManager.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "shared/Collector.h"
#include "shared/EntryManager.h"
#include "shared/Form.h"
#include "shared/HandleEntry.h"
#include "shared/HandleOwner.h"
#include "shared/HandleRefObject.h"
#include "shared/ManagedObject.h"
#include "shared/RefCounted.h"
#include "TESObjectREFR.h"
#include "Actor.h"
#include "TESFileContainer.h"
#include "shared/ProcessLists.h"
#include "shared/TESDataHandler.h"
#include "BSPointerHandle.h"
#include "shared/HandleManager.h"
#include "shared/ActorHandle.h"
#include "types/Calendar.h"
#include "types/TESFaction.h"
#include "types/TBO_InstanceData.h"
#include "types/ExtraDataList.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/BGSLoadFormBuffer.h"
#include "types/Crime.h"
#include "types/AlarmPackage.h"
#include "enums/BSContainer.h"

// @f4 0x140f4fea0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_AlarmPackage_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool AlarmPackage_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_AlarmPackage_lambda_3917b636_operator_call

// @f4 0x140f4fef0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AlarmPackage_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool AlarmPackage_lambda_4b841932_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_AlarmPackage_lambda_4b841932_operator_call

// @f4 0x140f4ff40  game/ai/custompackages/AlarmPackage.cpp:46
namespace ns_Crime_ctor_AlarmPackage {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern void BSTArrayBase_ctor(BSTArrayBase*);
struct ConstructedHeapAllocator : BSTArrayHeapAllocator { ConstructedHeapAllocator() { BSTArrayHeapAllocator_ctor(this); } };
struct ConstructedArrayBase : BSTArrayBase { ConstructedArrayBase() { BSTArrayBase_ctor(this); } };
struct CrimeWitnessArray : ConstructedHeapAllocator, ConstructedArrayBase {};
struct ActorHandle
{
    unsigned int value;
    ActorHandle() : value(0) {}
};
class BSReadWriteLock
{
    unsigned int uiWriterThread;
    volatile unsigned int uiLock;
public:
    BSReadWriteLock();
};
struct AITimeStamp
{
    float m_time;
    AITimeStamp() : m_time(-FLT_MAX) {}
};
extern Calendar* BSTSingletonSDMBase_pinstanceS_Calendar;
class TESBoundObject;
class Crime
{
public:
    unsigned int iRefCount;
    int ecrime;
    ActorHandle hCrimetarget, hCriminal;
    bool breported;
    TESBoundObject* pObjectStolen;
    unsigned int iNumberstolen;
    CrimeWitnessArray pActorsknowofCrime;
    TESForm* pOwnership;
    unsigned int iCrimeNumber;
    bool bguardrespond;
    unsigned int iCrimeStamp;
    AITimeStamp fCrimeTimeStamp;
    unsigned int iCrimeGoldAdded;
    TESFaction* pCrimeFaction;
    bool bCanNotRemove;
    unsigned short iNumberComments;
    unsigned int iValue;
    float fWeight;
    bool bProcessed;
    unsigned int iCrimeDay;
    BSReadWriteLock Lock;
    Crime();
};
// src: PC_PDB_2019 0x140f4ff40
Crime::Crime() : Lock(BSReadWriteLock())
{
    iRefCount = 0;
    ecrime = -1;
    hCrimetarget.value = hCriminal.value = 0;
    breported = false;
    pObjectStolen = 0;
    iNumberstolen = 0;
    pOwnership = 0;
    iCrimeNumber = 0;
    iCrimeStamp = 0;
    fCrimeTimeStamp.m_time = -FLT_MAX;
    bguardrespond = false;
    iCrimeGoldAdded = 0;
    pCrimeFaction = 0;
    bCanNotRemove = false;
    iNumberComments = 0;
    iValue = 1;
    fWeight = 0.0f;
    bProcessed = false;
    iCrimeDay = BSTSingletonSDMBase_pinstanceS_Calendar->GetDaysPassed();
}
}   // namespace ns_Crime_ctor_AlarmPackage

// @f4 0x140f4fff0  game/ai/custompackages/AlarmPackage.cpp:76
namespace ns_Crime_ctor_PackageNS {
// The handle value types.  src: PC_PDB_2019 (BSPointerHandle<T,BSUntypedPointerHandle<21,5> >, 4 bytes)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : uiHandle(0) {}

    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& aRhs) : Handle(aRhs) {}
};


class TESFile;
class TESBoundObject : public TESForm {
};

// Form type 0x2D: an actor base (NPC_).  src: modding community (form type list)
enum { FORM_TYPE_NPC = 0x2D };


template <class T> class BSTSmartPointerIntrusiveRefCount;
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};

// src: PC_PDB_2019 (layout)
class BGSObjectInstance {
public:
    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;
};

class TESValueForm {
public:
    static int GetFormValue(const TESForm* apForm, const TBO_InstanceData* apInstanceData);
};
class TESWeightForm {
public:
    static float GetFormWeight(const TESForm* apForm, const TBO_InstanceData* apInstanceData);
};

enum CALENDAR_MONTH : int;
// The day of the month (reasoned: not in the symbols; reads the day global, 17 by default).
char Calendar_GetDay(const Calendar* apCalendar);
extern Calendar* BSTSingletonSDMBase_pinstanceS_Calendar;   // Calendar::pinstanceS

// src: PC_PDB_2019 (name only); the field is reasoned: the next crime number.
class ProcessLists {
public:
    uint64_t uiUnknown00;   // meaning unknown
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    unsigned int iCrimeNumber;   // name is a guess
};
extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;   // ProcessLists::pinstanceS

// The current game time (placeholder name).
extern float AITimer_fTimer;

extern SettingT<GameSettingCollection> iCrimeGoldStealHorse;

// src: PC_PDB_2019 (BSTArray<BSPointerHandle<Actor>, BSTArrayHeapAllocator>); the allocator and the count are
// modelled as members (the constructors are not in the shared header yet).
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
void BSTArrayBase_ctor(BSTArrayBase*);
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray {
public:
    BSTArray()
    {
        BSTArrayHeapAllocator_ctor(&kAllocator);
        BSTArrayBase_ctor(&kBase);
    }

    Allocator kAllocator;
    BSTArrayBase kBase;
};

// src: PC_PDB_2019 (class BSReadWriteLock, 8 bytes; the field names are reasoned).
class BSReadWriteLock {
public:
    BSReadWriteLock();

    uint32_t uiWriterThread;
    volatile uint32_t uiLockCount;
};

// src: PC_PDB_2019 (AITimeStamp, 4 bytes)
class AITimeStamp {
public:
    AITimeStamp() : fTime(-FLT_MAX) {}

    float fTime;   // name is a guess
};

namespace PackageNS {
enum CRIME_TYPE : int;
}

// src: PC_PDB_2019 (layout and names)
class Crime {
public:
    Crime(PackageNS::CRIME_TYPE aeCrime, BSPointerHandle<TESObjectREFR> ahTarget, BSPointerHandle<Actor> ahActor,
          BGSObjectInstance* apObject, int ainumb, TESForm* apownership);

    unsigned int iRefCount;
    PackageNS::CRIME_TYPE ecrime;
    BSPointerHandle<TESObjectREFR> hCrimetarget;
    BSPointerHandle<Actor> hCriminal;
    bool breported;
    TESBoundObject* pObjectStolen;
    unsigned int iNumberstolen;
    BSTArray<BSPointerHandle<Actor>, BSTArrayHeapAllocator> pActorsknowofCrime;
    TESForm* pOwnership;
    unsigned int iCrimeNumber;
    bool bguardrespond;
    unsigned int iCrimeStamp;
    AITimeStamp fCrimeTimeStamp;
    unsigned int iCrimeGoldAdded;
    TESFaction* pCrimeFaction;
    bool bCanNotRemove;
    unsigned short iNumberComments;
    unsigned int iValue;
    float fWeight;
    bool bProcessed;
    unsigned int iCrimeDay;
    BSReadWriteLock Lock;
};

// src: PC_PDB_2019 0x140f4fff0
Crime::Crime(PackageNS::CRIME_TYPE aeCrime, BSPointerHandle<TESObjectREFR> ahTarget, BSPointerHandle<Actor> ahActor,
             BGSObjectInstance* apObject, int ainumb, TESForm* apownership)
{
    ecrime = aeCrime;
    iRefCount = 0;
    hCriminal = ahActor;
    hCrimetarget = ahTarget;
    breported = false;
    if (apObject) {
        pObjectStolen = static_cast<TESBoundObject*>(apObject->pObject);
    } else {
        pObjectStolen = 0;
    }
    iNumberstolen = ainumb;
    pOwnership = apownership;
    unsigned int uiNumber = BSTSingletonSDMBase_pinstanceS_ProcessLists->iCrimeNumber++;
    iCrimeNumber = uiNumber;
    bguardrespond = false;
    iCrimeGoldAdded = 0;
    pCrimeFaction = 0;
    Calendar* pCalendar = BSTSingletonSDMBase_pinstanceS_Calendar;
    unsigned int uiYear = pCalendar->GetYear();
    char cDay = Calendar_GetDay(pCalendar);
    iCrimeStamp = ((uiYear << 4 | pCalendar->GetMonth()) << 9) | cDay;
    fCrimeTimeStamp.fTime = AITimer_fTimer;
    bCanNotRemove = false;
    iNumberComments = 0;
    if (pObjectStolen) {
        if (pObjectStolen->cFormType == FORM_TYPE_NPC) {
            iValue = iCrimeGoldStealHorse.uValue.i;
        } else {
            if (apObject && apObject->spInstanceData.pPtr) {
                iValue = apObject->spInstanceData.pPtr->GetValue() * iNumberstolen;
                fWeight = apObject->spInstanceData.pPtr->GetWeight() * iNumberstolen;
            } else {
                iValue = TESValueForm::GetFormValue(pObjectStolen, 0) * iNumberstolen;
                fWeight = TESWeightForm::GetFormWeight(pObjectStolen, 0) * iNumberstolen;
            }
        }
    } else {
        iValue = 1;
        fWeight = 0.0f;
    }
    bProcessed = false;
    iCrimeDay = BSTSingletonSDMBase_pinstanceS_Calendar->GetDaysPassed();
}
}   // namespace ns_Crime_ctor_PackageNS

// @f4 0x140f501a0  game/ai/custompackages/AlarmPackage.cpp:160
namespace ns_Crime_dtor {
class Crime;
class TESObjectREFR;
class TESBoundObject;

class StopActorsRespondingToCrimeVisitor {
public:
    StopActorsRespondingToCrimeVisitor(Crime *apCrime) throw() : pCrime(apCrime) {}
    Crime *pCrime;
};

extern void ProcessLists_ForAllProcessArrays_StopActorsRespondingToCrimeVisitor(ProcessLists const *self, StopActorsRespondingToCrimeVisitor &aVisitor) throw();
extern void Crime_ClearActorKnowList(Crime *self) throw();
extern void ProcessLists_RemoveCrimeGlobalCrimeList(ProcessLists *self, Crime *apCrime) throw();
extern bool ProcessLists_IsEnemyFactionofOtherCrime(ProcessLists *self, TESFaction *apFaction, Crime *apCrime) throw();
extern void TESFaction_SetPCAnEnemy(TESFaction *self, bool abVal, bool abClearCrime) throw();
extern void TESFaction_RemoveResistArrestTimeStamp(TESFaction *self) throw();
extern bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void *aHandle, void *spSmartPointerOut) throw();
extern BSSimpleList<Crime *> *ExtraDataList_GetPlayerCrimeList(ExtraDataList *self) throw();
extern void BSSimpleList_Crime_Remove(BSSimpleList<Crime *> *self, Crime *const &item, void *apDeallocateFn, void *apArg) throw();
extern void Actor_SetAngryAtPlayer(Actor *self, bool abFlag) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *self) throw();
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator *self) throw();

extern TESDataHandler *BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern ProcessLists *BSTSingletonSDMBase_pinstanceS_ProcessLists;

struct PlayerCharacter {
    char pad[0xcf8];
    Crime *pResistArrestCrime;
    char pad2[0xdff - 0xd00];
    unsigned char flags;
};
extern PlayerCharacter *pPlayer_2;


class TESObjectREFR {
public:
    char pad00[0x1a];
    unsigned char formType;
    char pad1b[5];
    BSHandleRefObject refs;
    char pad30[0x100 - 0x30];
    ExtraDataList *extraList;
};

template <class T> struct NiHolder {
    T *ptr;
    ~NiHolder() throw() {
        if (ptr)
            ptr->refs.DecRefCount();
    }
};

struct ObjectRefHandle {
    unsigned value;
};
struct ActorHandle {
    unsigned value;
};

template <class T> struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
    __forceinline void Clear() throw() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
    __forceinline ~BSTArray() throw() {
        Clear();
        Clear();
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

class Crime {
public:
    ~Crime();
    void ClearActorKnowList() { Crime_ClearActorKnowList(this); }

    unsigned iRefCount;
    int ecrime;
    ObjectRefHandle hCrimetarget;
    ActorHandle hCriminal;
    bool breported;
    TESBoundObject *pObjectStolen;
    unsigned iNumberstolen;
    BSTArray<ActorHandle> pActorsknowofCrime;
    TESForm *pOwnership;
    unsigned iCrimeNumber;
    bool bguardrespond;
    unsigned iCrimeStamp;
    float fCrimeTimeStamp;
    unsigned iCrimeGoldAdded;
    TESFaction *pCrimeFaction;
};

// src: PC_PDB_2019 0x140f501a0
Crime::~Crime() {
    if (BSTSingletonSDMBase_pinstanceS_TESDataHandler && !BSTSingletonSDMBase_pinstanceS_TESDataHandler->bClearingData) {
        StopActorsRespondingToCrimeVisitor StopActors(this);
        ProcessLists_ForAllProcessArrays_StopActorsRespondingToCrimeVisitor(BSTSingletonSDMBase_pinstanceS_ProcessLists, StopActors);
        ClearActorKnowList();
        ProcessLists_RemoveCrimeGlobalCrimeList(BSTSingletonSDMBase_pinstanceS_ProcessLists, this);
        if (pCrimeFaction && !ProcessLists_IsEnemyFactionofOtherCrime(BSTSingletonSDMBase_pinstanceS_ProcessLists, pCrimeFaction, this)) {
            TESFaction_SetPCAnEnemy(pCrimeFaction, false, false);
            TESFaction_RemoveResistArrestTimeStamp(pCrimeFaction);
        }
        TESObjectREFR *pTarget = 0;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&hCrimetarget, &pTarget);
        NiHolder<TESObjectREFR> spcrimetarget = { pTarget };
        if (spcrimetarget.ptr) {
            BSSimpleList<Crime *> *list = ExtraDataList_GetPlayerCrimeList(spcrimetarget.ptr->extraList);
            if (list)
                BSSimpleList_Crime_Remove(list, this, 0, 0);
            Actor *actor = spcrimetarget.ptr->formType == 0x41 ? reinterpret_cast<Actor *>(spcrimetarget.ptr) : 0;
            if (actor) {
                Actor_SetAngryAtPlayer(actor, false);
                list = ExtraDataList_GetPlayerCrimeList(reinterpret_cast<TESObjectREFR *>(actor)->extraList);
                if (list)
                    BSSimpleList_Crime_Remove(list, this, 0, 0);
            }
        }
        if (this == pPlayer_2->pResistArrestCrime) {
            pPlayer_2->pResistArrestCrime = 0;
            pPlayer_2->flags &= ~4;
        }
        hCrimetarget.value = 0;
        hCriminal.value = 0;
    }
}
}   // namespace ns_Crime_dtor

// @f4 0x140f50380  game/ai/custompackages/AlarmPackage.cpp:290
namespace ns_Crime_DoesActorKnowaboutCrime {

struct BSAutoReadLock {
    BSReadWriteLock* lock;
    BSAutoReadLock(BSReadWriteLock* l) : lock(l) { lock->LockForRead(); }
    ~BSAutoReadLock() { if (lock) lock->UnlockRead(); }
};

template <int A, int B> class BSUntypedPointerHandle { public: uint32_t handle; BSUntypedPointerHandle(const BSUntypedPointerHandle& r) : handle(r.handle) {} };

class Crime {
public:
    uint8_t unk00[0x28];
    struct HandleArray {
        uint32_t* data;
        uint64_t capacity;
        uint32_t size;
        uint32_t Find(const uint32_t& h) const
        {
            uint32_t found = 0xFFFFFFFF;
            for (uint32_t i = 0; i < size; ++i)
            {
                if (found != 0xFFFFFFFF) break;
                if (data[i] == h) found = i;
            }
            return found;
        }
    } actors;
    uint8_t unk40[0x7c - 0x40];
    BSReadWriteLock lock;
    bool DoesActorKnowaboutCrime(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor) const;
};


// src: PC_PDB_2019 0x140f50380
bool Crime::DoesActorKnowaboutCrime(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor) const
{
    BSAutoReadLock guard(const_cast<BSReadWriteLock*>(&lock));
    return actors.Find(ahActor.handle) != 0xFFFFFFFF;
}
}   // namespace ns_Crime_DoesActorKnowaboutCrime

// @f4 0x140f505c0  game/ai/custompackages/AlarmPackage.cpp:322
namespace ns_Crime_ClearActorKnowList {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis() throw();
  long refCount;
  void IncRefHandle() throw() { _InterlockedIncrement(&refCount); }
  void DecRefHandle() throw() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};
class TESFileArray;
class AIProcess;
class ExtraDataList;
class Crime;
class Actor : public TESForm, public BSHandleRefObject {
public:
  char actorData0[0x100 - 0x30];
  ExtraDataList *extraList;
  char actorData1[0x300 - 0x108];
  AIProcess *currentProcess;
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() throw() {
    if (ptr)
      ptr->DecRefHandle();
  }
  NiPointer &operator=(T *apObject) throw() {
    T *pOld = ptr;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefHandle();
      ptr = apObject;
      if (pOld)
        pOld->DecRefHandle();
    }
    return *this;
  }
  T *operator->() const { return ptr; }
  operator T *() const { return ptr; }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle,
                              NiPointer<T> &spSmartPointerOut) throw();
};
struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned iBits = aHandle.value;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pPointer);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (static_cast<unsigned>(spSmartPointerOut.ptr->refCount) >> 11) != iIndex) {
      aHandle.value = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.ptr != 0;
}
class BSAutoWriteLock {
  BSReadWriteLock *lock;

public:
  BSAutoWriteLock(BSReadWriteLock *p) : lock(p) { lock->LockForWrite(); }
  ~BSAutoWriteLock() throw() {
    if (lock)
      lock->UnlockWrite();
  }
};
class AIProcess {
public:
  Crime *GetCrimeReaction() throw();
  void SetCrimeReaction(Crime *apCrime) throw();
};
class ExtraDataList {
public:
  BSSimpleList<Crime *> *GetPlayerCrimeList() throw();
};
template <> class BSSimpleList<Crime *> {
public:
  Crime *m_item;
  BSSimpleList<Crime *> *m_pkNext;
  void RemoveAll(void (*apDeallocateFn)(BSSimpleList<Crime *> *, void *), void *apArg) throw();
};
class MemoryManager {
public:
  void Deallocate(void *apMem, bool abAlignmentRequired) throw();
};
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned *apuiInitFence) throw();

typedef BSSimpleList<Crime *> CrimeList;
static __forceinline void FreeNode(CrimeList *node) {
  node->m_pkNext = 0;
  node->RemoveAll(0, 0);
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer)->Deallocate(node, false);
}
static __forceinline void RemoveCrime(CrimeList *head, Crime *ref) {
  if (head->m_pkNext || head->m_item) {
    CrimeList *node = head;
    CrimeList *previous = head;
    do {
      if (node->m_item == ref) {
        if (node == head) {
          CrimeList *second = head->m_pkNext;
          if (second) {
            head->m_pkNext = second->m_pkNext;
            head->m_item = second->m_item;
            FreeNode(second);
          } else {
            head->m_item = 0;
          }
        } else {
          previous->m_pkNext = node->m_pkNext;
          FreeNode(node);
        }
        return;
      }
      previous = node;
      node = node->m_pkNext;
    } while (node);
  }
}

struct ActorHandleArray {
  ActorHandle *data;
  unsigned capacity;
  char pad[4];
  unsigned size;
};

class TESBoundObject;
class Crime {
public:
  unsigned iRefCount;
  int ecrime;
  unsigned hCrimetarget;
  ActorHandle hCriminal;
  bool breported;
  TESBoundObject* pObjectStolen;
  unsigned iNumberstolen;
  ActorHandleArray pActorsknowofCrime;
  TESForm* pOwnership;
  unsigned iCrimeNumber;
  bool bguardrespond;
  unsigned iCrimeStamp;
  float fCrimeTimeStamp;
  unsigned iCrimeGoldAdded;
  TESFaction* pCrimeFaction;
  bool bCanNotRemove;
  unsigned short iNumberComments;
  unsigned iValue;
  float fWeight;
  bool bProcessed;
  unsigned iCrimeDay;
  BSReadWriteLock Lock;
  void ClearActorKnowList();
};

// src: PC_PDB_2019 0x140f505c0
void Crime::ClearActorKnowList() {
  BSAutoWriteLock lock(&Lock);
  for (unsigned i = 0; i < pActorsknowofCrime.size; ++i) {
    NiPointer<Actor> spact;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
        pActorsknowofCrime.data[i], spact);
    if (spact) {
      if (spact->currentProcess &&
          spact->currentProcess->GetCrimeReaction() == this)
        spact->currentProcess->SetCrimeReaction(0);
      CrimeList *list = spact->extraList->GetPlayerCrimeList();
      if (list)
        RemoveCrime(list, this);
    }
  }
  iRefCount = 0;
}
}   // namespace ns_Crime_ClearActorKnowList

// @f4 0x140f50a50  game/ai/custompackages/AlarmPackage.cpp:207
// Reasoned: 1 when the state at 0x04 is 3 or 4, else 0.
struct Crime_IsCrimeViolent_Object
{
    uint32_t Crime_IsCrimeViolent() const;

    uint32_t unk00;
    int32_t  state; // 0x04
};

uint32_t Crime_IsCrimeViolent_Object::Crime_IsCrimeViolent() const
{
    bool result = false;
    int32_t s = state;
    if (s >= 3 && s <= 4)
        result = true;
    return result;
}

// @f4 0x140f50dd0  game/ai/custompackages/AlarmPackage.cpp:380
namespace ns_Crime_LoadGame {
// Loads a saved record from a save-game reader: plain fields, three forms, a counted list of form IDs, and two
// fields that only exist in newer save versions.

// src: RTTI TESBoundObject
class TESBoundObject : public TESForm
{
public:
    virtual ~TESBoundObject();
};


void BGSLoadGameBuffer_LoadDataEndian(BGSLoadGameBuffer* reader, void* destination, uint32_t size, uint32_t align);
void BGSLoadGameBuffer_LoadFormID(BGSLoadGameBuffer* reader, uint32_t* value);
uint32_t BGSLoadGameBuffer_LoadVariableSizedValue(BGSLoadGameBuffer* reader);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);
void BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(BGSLoadGameBuffer* reader, uint32_t* formID);
void BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(BGSLoadGameBuffer* reader, uint32_t* value);

// Reads a form ID from the reader and resolves it.
inline TESForm* ReadForm(BGSLoadGameBuffer* reader)
{
    uint32_t formID = 0;
    BGSLoadGameBuffer_LoadFormID(reader, &formID);
    return TESForm_GetFormByNumericID(formID);
}

// A growable array of form IDs: the shared BSTArray heap block and count.
struct FormIDArray
{
    BSTArrayHeapAllocator heap; // 00
    BSTArrayBase base;          // 10
};

struct Crime
{
    uint32_t iRefCount;                 // 00
    uint32_t ecrime;                 // 04
    uint32_t hCrimetarget;                 // 08
    uint32_t hCriminal;                 // 0C
    uint8_t breported;                  // 10
    TESBoundObject* pObjectStolen;    // 18
    uint32_t iNumberstolen;                 // 20
    FormIDArray pActorsknowofCrime;  // 28
    TESForm* pOwnership;                  // 40
    uint32_t iCrimeNumber;                 // 48
    uint8_t bguardrespond;                  // 4C
    uint32_t iCrimeStamp;                 // 50
    uint32_t fCrimeTimeStamp;                 // 54
    uint32_t iCrimeGoldAdded;                 // 58
    TESFaction* pCrimeFaction;            // 60
    uint8_t bCanNotRemove;                  // 68
    uint16_t iNumberComments;                 // 6A
    uint32_t iValue;                 // 6C
    uint32_t fWeight;                 // 70
    uint8_t bProcessed;                  // 74
    uint32_t iCrimeDay;                 // 78
    void LoadGame(BGSLoadGameBuffer* reader);
};

void AITimeStamp_LoadGame(uint32_t* field, BGSLoadGameBuffer* reader);
void BSTArray_SetSize_Actor(FormIDArray* array, uint32_t count);

void Crime::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &iRefCount, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &ecrime, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &breported, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &iNumberstolen, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &iCrimeNumber, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &bguardrespond, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &iCrimeStamp, 4, 4);
    AITimeStamp_LoadGame(&fCrimeTimeStamp, apLoadGameBuffer);
    BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(apLoadGameBuffer, &hCrimetarget);
    BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(apLoadGameBuffer, &hCriminal);
    pObjectStolen = dynamic_cast<TESBoundObject*>(ReadForm(apLoadGameBuffer));
    pOwnership = ReadForm(apLoadGameBuffer);

    uint32_t count = BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
    BSTArray_SetSize_Actor(&pActorsknowofCrime, count);
    for (uint32_t i = 0; i < count; ++i)
        BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(apLoadGameBuffer, &((uint32_t*)pActorsknowofCrime.heap.data)[i]);

    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &iCrimeGoldAdded, 4, 4);
    pCrimeFaction = dynamic_cast<TESFaction*>(ReadForm(apLoadGameBuffer));
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &bCanNotRemove, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &iNumberComments, 2, 2);
    if (apLoadGameBuffer->GetVersion() >= 0x1B)
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &bProcessed, 1, 1);
    if (apLoadGameBuffer->GetVersion() >= 0x22)
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &iCrimeDay, 4, 4);
}
}   // namespace ns_Crime_LoadGame

// @f4 0x140f51020  game/ai/custompackages/AlarmPackage.cpp:124
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    int unk60;
    int unk64;
    int unk68;
    int unk6c;
};
int Crime_CalculateValueofStolenItem(const UnknownRecord* record)
{
    return record->unk6c;
}

// @f4 0x140f51030  game/ai/custompackages/AlarmPackage.cpp:413
namespace ns_AlarmPackage_ctor {
extern const void* const AlarmPackage_vftable[];
extern uint8_t* TESPackage_ctor(uint8_t*);

// src: REASONED invokes the base constructor, installs the class dispatch identified by RTTI, and clears the state.
uint8_t* InitializeAlarmPackage(uint8_t* fields) {
    TESPackage_ctor(fields);
    *reinterpret_cast<const void* const**>(fields) = AlarmPackage_vftable;
    *reinterpret_cast<uint64_t*>(fields + 0xc8) = 0;
    *reinterpret_cast<uint64_t*>(fields + 0xd0) = 0;
    return fields;
}
}   // namespace ns_AlarmPackage_ctor

// @f4 0x140f51070  game/ai/custompackages/AlarmPackage.cpp:418
namespace ns_AlarmPackage_ctor_Crime {
class Crime;
extern void TESPackage_ctor(void *package);
extern const void *const AlarmPackage_vftable[];

// src: RTTI AlarmPackage; reasoned initialization of its optional reference.
void *InitializeAlarmPackage(AlarmPackage* package, Crime* apcrime) {
  TESPackage_ctor(package);
  uint8_t *data = reinterpret_cast<uint8_t *>(package);
  *reinterpret_cast<const void *const **>(reinterpret_cast<char*>(package)) = AlarmPackage_vftable;
  package->Crimes.m_item = 0;
  package->Crimes.m_pkNext = 0;
  if (apcrime)
    *reinterpret_cast<void **>(data + 0xC8) = apcrime;
  data[0xD8] = 0;
  return package;
}
}   // namespace ns_AlarmPackage_ctor_Crime

// @f4 0x140f510d0  game/ai/custompackages/AlarmPackage.cpp:426
namespace ns_AlarmPackage_dtor {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct AlarmEntry;

struct AlarmList
{
    AlarmEntry* value;
    AlarmList* next;

    void BSSimpleList_Crime_dtor();
};

struct AlarmPackage
{
    const void* const* dispatch;
    std::aligned_storage<0xc0, 8>::type packageState;
    AlarmList alarms;
};

extern const void* const AlarmPackage_vftable[];
void TESPackage_dtor(AlarmPackage* package);

inline void ReleaseListNode(AlarmList* node)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, false);
}

void AlarmPackage_dtor(AlarmPackage* package)
{
    package->dispatch = AlarmPackage_vftable;
    AlarmList& alarms = package->alarms;
    while (alarms.next)
    {
        AlarmList* remaining = alarms.next->next;
        alarms.next->next = 0;
        AlarmList* detached = alarms.next;
        if (detached)
        {
            detached->BSSimpleList_Crime_dtor();
            ReleaseListNode(detached);
        }
        alarms.next = remaining;
    }
    alarms.value = 0;
    alarms.BSSimpleList_Crime_dtor();
    TESPackage_dtor(package);
}
}   // namespace ns_AlarmPackage_dtor

// @f4 0x140f511a0  game/ai/custompackages/AlarmPackage.cpp:434
namespace ns_AlarmPackage_Copy {
typedef uint64_t vfunc_t(...);

class AlarmPackage;
class MemoryManager;
class AlarmPackage {
public:
    virtual void Copy(TESForm * apCopy);
};
class MemoryManager {
    friend class AlarmPackage;
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
    void Deallocate(void *, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t TESForm_RTTI_Type_Descriptor;
extern uint8_t AlarmPackage_RTTI_Type_Descriptor;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void BSSimpleList_Crime_RemoveAll(uint8_t *, vfunc_t *, uint8_t *);

int64_t RTDynamicCast(uint8_t *, uint64_t, uint8_t * *, uint8_t * *, uint32_t);

// src: PC_PDB_2019 0x140f511a0
void AlarmPackage::Copy(TESForm * apCopy)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)apCopy;
    int64_t *v1;
    uint8_t *this_00;
    uint64_t v2;
    int64_t v3;
    uint64_t *v4;
    uint64_t *v5;

    ((TESForm *)(self))->TESForm::Copy((TESForm *)(a1));
    v3 = *(int64_t *)(self + 0xd0);
    while (v3 != 0) {
        v3 = *(int64_t *)(*(int64_t *)(self + 0xd0) + 8);
        *(uint64_t *)(*(int64_t *)(self + 0xd0) + 8) = 0;
        this_00 = *(uint8_t **)(self + 0xd0);
        if (this_00 != (uint8_t *)0x0) {
            BSSimpleList_Crime_RemoveAll(this_00,(vfunc_t *)0x0, (uint8_t *)0x0);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
            }
            ((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Deallocate((void *)(this_00), false);
        }
        *(int64_t *)(self + 0xd0) = v3;
    }
    *(uint64_t *)(self + 200) = 0;
    v3 = RTDynamicCast(a1,0,(uint8_t **)(&TESForm_RTTI_Type_Descriptor), (uint8_t **)(&AlarmPackage_RTTI_Type_Descriptor),0);
    if (v3 != 0) {
        for (v1 = (int64_t *)(v3 + 200); (v1 != (int64_t *)0x0 && (v3 = *v1, v3 != 0)); v1 = (int64_t *)v1[1]) {
            if (*(int64_t *)(self + 200) != 0) {
                if (MemoryManager_Instance_uiinitFence != 2) {
                    MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
                }
                v4 = (uint64_t *)(((uint8_t *)(((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Allocate(0x10, 0, false))));
                if (v4 != (uint64_t *)0x0) {
                    v2 = *(uint64_t *)(self + 200);
                    v4[1] = 0;
                    *v4 = v2;
                    v5 = v4;
                }
                else {
                    v5 = (uint64_t *)0x0;
                }
                v5[1] = *(uint64_t *)(self + 0xd0);
                *(uint64_t **)(self + 0xd0) = v5;
                v3 = *v1;
            }
            *(int64_t *)(self + 200) = v3;
        }
    }
    return;
}
}   // namespace ns_AlarmPackage_Copy

// @f4 0x140f51320  game/ai/custompackages/AlarmPackage.cpp:461
namespace ns_AlarmPackage_AddCrime {
struct AlarmPackage;
struct Result1;

struct AlarmPackage
{
	char pad00[0xc8];
	unsigned __int64 Crimes_m_item;
	unsigned __int64 Crimes_m_pkNext;
    void AddCrime(unsigned __int64 auiArg1);
};

struct Result1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void*, void*);

void AlarmPackage::AddCrime(unsigned __int64 apcrime)
{
	if (apcrime)
	{
	if (Crimes_m_item)
	{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	Result1* r1 = static_cast<Result1*>(MemoryManager_Instance_cbuffer.Allocate(0x10, 0, false));
	Result1* v1;
	if (r1)
	{
	unsigned __int64 uc82 = Crimes_m_item;
	r1->u8 = 0;
	r1->u0 = (unsigned __int64)uc82;
	v1 = r1;
	}
	else
	{
	v1 = 0;
	}
	unsigned __int64 ud02 = Crimes_m_pkNext;
	v1->u8 = ud02;
	Crimes_m_pkNext = (unsigned __int64)v1;
	Crimes_m_item = apcrime;
	return;
	}
	Crimes_m_item = apcrime;
	}
}
}   // namespace ns_AlarmPackage_AddCrime

// @f4 0x140f513d0  game/ai/custompackages/AlarmPackage.cpp:466
namespace ns_AlarmPackage_RemoveCrime {
struct PendingPairStorage
{
    void* first;
    void* second;
};

extern void BSSimpleList_Crime_Remove(PendingPairStorage* pair, void** value, void* context, void* flags);
extern void Actor_EndInterruptPackage(void* receiver, void* value);

// src: reasoned name; processes a pending pair and clears the receiver once both entries are empty.
void ProcessPendingPairAndClearReceiver(void* owner, void* apcrime, void* apActor)
{
    PendingPairStorage* pair = reinterpret_cast<PendingPairStorage*>(
        static_cast<char*>(owner) + 0xc8);
    BSSimpleList_Crime_Remove(pair, &apcrime, 0, 0);
    if (!pair->second && !pair->first)
        Actor_EndInterruptPackage(apActor, 0);
}
}   // namespace ns_AlarmPackage_RemoveCrime

// @f4 0x140f51430  game/ai/custompackages/AlarmPackage.cpp:455
struct AlarmPackage_IsCrimeInList_Node
{
    void*               item; // 0x00
    AlarmPackage_IsCrimeInList_Node* next; // 0x08
};

// Reasoned: whether the list at 0xc8 contains the item.
struct AlarmPackage_IsCrimeInList_Object
{
    bool AlarmPackage_IsCrimeInList(void* item) const;

    uint8_t            unk00[0xc8];
    AlarmPackage_IsCrimeInList_Node list; // 0xc8
};

bool AlarmPackage_IsCrimeInList_Object::AlarmPackage_IsCrimeInList(void* item) const
{
    const AlarmPackage_IsCrimeInList_Node* node = &list;
    while (node && node->item != item)
        node = node->next;
    return node != NULL;
}

// @f4 0x140f51460  game/ai/custompackages/AlarmPackage.cpp:476
namespace ns_AlarmPackage_SaveGame {
// src: PC_PDB_2019
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    uint32_t StartVariableSizedValue();
    void SaveVariableSizedValue(uint32_t auiValue, uint32_t auiPosition);
    void SaveDataEndian(const void* apData, uint32_t auiSize, uint32_t auiElementSize, uint32_t auiFlags);

    // writes count copies of a value; values wider than 8 bytes go through SaveDataEndian
    template <class T>
    void Write(const T& aValue, uint32_t auiCount = 1)
    {
        for (uint32_t i = 0; i < auiCount; ++i) {
            if (sizeof(T) > 8) {
                SaveDataEndian(&aValue, sizeof(T), sizeof(T), 0);
            } else {
                const T copy = aValue;
                const uint32_t uiSize = m_size + sizeof(T);
                if (uiSize > m_capacity)
                    ExpandBuffer(uiSize);
                *(T*)(m_buffer + m_size) = copy;
                m_size = uiSize;
            }
        }
    }

protected:
    void ExpandBuffer(uint32_t auiSize);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    uint8_t pad18[0x30 - 0x18];
};

// src: PC_PDB_2019
namespace PackageNS
{
    enum CRIME_TYPE
    {
        CRIME_NONE = -1,
    };
}

// src: PC_PDB_2019 (Crime; layout from the code)
class Crime
{
public:
    uint8_t pad00[0x04];
    char cCrimeType;    // 04  src: reasoned name
};

// src: PC_PDB_2019
class ProcessLists
{
public:
    uint16_t GetCrimeIndex(PackageNS::CRIME_TYPE aeType, Crime* apCrime);
};

extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;     // the process lists singleton

// src: PC_PDB_2019
class TESPackage
{
public:
    virtual ~TESPackage();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    uint8_t pad08[0xc8 - 0x08];
};

// src: PC_PDB_2019
class AlarmPackage : public TESPackage
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    BSSimpleList<Crime*> Crimes;    // c8
    bool bForceGreet;               // d8
};

// src: PC_PDB_2019 0x140f51460
void AlarmPackage::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    TESPackage::SaveGame(apSaveGameBuffer);
    uint32_t uiCount = 0;
    const uint32_t uiPosition = apSaveGameBuffer->StartVariableSizedValue();
    for (const BSSimpleList<Crime*>* pNode = &Crimes; pNode; pNode = pNode->m_pkNext) {
        Crime* pCrime = pNode->m_item;
        if (pCrime) {
            const char ccrimeType = pCrime->cCrimeType;
            const uint16_t icrimeIndex = BSTSingletonSDMBase_pinstanceS_ProcessLists->GetCrimeIndex((PackageNS::CRIME_TYPE)ccrimeType, pCrime);
            apSaveGameBuffer->Write(ccrimeType);
            apSaveGameBuffer->Write(icrimeIndex);
            ++uiCount;
        }
    }
    apSaveGameBuffer->SaveVariableSizedValue(uiCount, uiPosition);
    apSaveGameBuffer->Write(bForceGreet);
}
}   // namespace ns_AlarmPackage_SaveGame

// @f4 0x140f51580  game/ai/custompackages/AlarmPackage.cpp:491
namespace ns_AlarmPackage_LoadGame {
void MemoryManager_UpdateInitState(MemoryManager* apInstance, uint32_t* apState);     // UpdateInitState: creates the singleton
extern MemoryManager MemoryManager_Instance_cbuffer;                                   // the memory manager singleton
extern uint32_t MemoryManager_Instance_uiinitFence;                                        // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}


// src: PC_PDB_2019
namespace PackageNS
{
    enum CRIME_TYPE
    {
        CRIME_NONE = -1,
    };
}


// src: PC_PDB_2019
class ProcessLists
{
public:
    Crime* GetCrimeByIndex(PackageNS::CRIME_TYPE aeType, uint16_t auiIndex);
};

extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;     // the process lists singleton

// src: PC_PDB_2019
class TESPackage
{
public:
    virtual ~TESPackage();
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    uint8_t pad08[0xc8 - 0x08];
};

// src: reasoned name (the node constructor, inlined)
template <class T>
__forceinline BSSimpleList<T>* InitNode(void* apMemory, T aItem)
{
    BSSimpleList<T>* pNode = static_cast<BSSimpleList<T>*>(apMemory);
    pNode->m_item = aItem;
    pNode->m_pkNext = 0;
    return pNode;
}

// src: reasoned name (pushes an item to the front of a BSSimpleList, inlined)
template <class T>
__forceinline void AddHead(BSSimpleList<T>& arList, T aItem)
{
    if (arList.m_item) {
        void* pMemory = GetMemoryManager().Allocate(sizeof(BSSimpleList<T>), 0, false);
        BSSimpleList<T>* pNode = pMemory ? InitNode(pMemory, arList.m_item) : 0;
        pNode->m_pkNext = arList.m_pkNext;
        arList.m_pkNext = pNode;
        arList.m_item = aItem;
    } else {
        arList.m_item = aItem;
    }
}

// src: PC_PDB_2019
class AlarmPackage : public TESPackage
{
public:
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    BSSimpleList<Crime*> Crimes;    // c8
    bool bForceGreet;               // d8
};

// src: PC_PDB_2019 0x140f51580
void AlarmPackage::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    TESPackage::LoadGame(apLoadGameBuffer);
    const uint32_t uiCount = apLoadGameBuffer->LoadVariableSizedValue();
    for (uint32_t i = 0; i < uiCount; ++i) {
        char ccrimeType = 0;
        uint16_t icrimeIndex = 0;
        apLoadGameBuffer->LoadDataEndian(&ccrimeType, sizeof(ccrimeType), sizeof(ccrimeType));
        apLoadGameBuffer->LoadDataEndian(&icrimeIndex, sizeof(icrimeIndex), sizeof(icrimeIndex));
        Crime* pCrime = BSTSingletonSDMBase_pinstanceS_ProcessLists->GetCrimeByIndex((PackageNS::CRIME_TYPE)ccrimeType, icrimeIndex);
        if (pCrime)
            AddHead(Crimes, pCrime);
    }
    apLoadGameBuffer->LoadDataEndian(&bForceGreet, sizeof(bForceGreet), sizeof(bForceGreet));
}
}   // namespace ns_AlarmPackage_LoadGame

// @f4 0x140f516d0  game/ai/custompackages/AlarmPackage.cpp:509
void TESForm_InitLoadGame();

void AlarmPackage_InitLoadGame(void)
{
    TESForm_InitLoadGame();
    return;
}

// @f4 0x140f516e0  game/ai/AIProcess.h:1380
void* AlarmPackage_lambda_b807a286_ctor(void** self, void* value) { *self = value; return self; }

// @f4 0x140f516f0  game/ai/AIProcess.h:1380
namespace ns_AlarmPackage_lambda_b807a286_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int AlarmPackage_lambda_b807a286_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_AlarmPackage_lambda_b807a286_operator_call

// @f4 0x140f51720  game/ai/AIProcess.h:1395
namespace ns_AlarmPackage_lambda_cff21b62_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int AlarmPackage_lambda_cff21b62_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_AlarmPackage_lambda_cff21b62_operator_call

// @f4 0x140f51750  bsmain/BSQueuedResourceCollection.h:216
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool AlarmPackage_lambda_5bd19d54_operator_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB((char*)BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, entry, owner->key);
    }
    return false;
}

// @f4 0x140f517d0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_AlarmPackage_lambda_f73ad0f8_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool AlarmPackage_lambda_f73ad0f8_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_AlarmPackage_lambda_f73ad0f8_operator_call

// @f4 0x140f51880  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AlarmPackage_lambda_45567118_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool AlarmPackage_lambda_45567118_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_AlarmPackage_lambda_45567118_operator_call

// @f4 0x140f518a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AlarmPackage_lambda_45567118_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool AlarmPackage_lambda_45567118_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_AlarmPackage_lambda_45567118_helper_func_cdecl

// @f4 0x140f518f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AlarmPackage_lambda_470832f2_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool AlarmPackage_lambda_470832f2_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_AlarmPackage_lambda_470832f2_operator_call

// @f4 0x140f51940  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AlarmPackage_lambda_470832f2_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool AlarmPackage_lambda_470832f2_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_AlarmPackage_lambda_470832f2_helper_func_cdecl

// @f4 0x140f519c0  game/ai/AIProcess.h:1441
namespace ns_AlarmPackage_lambda_3e5c5e4e_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int AlarmPackage_lambda_3e5c5e4e_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_AlarmPackage_lambda_3e5c5e4e_operator_call

// @f4 0x140f51a00  game/ai/AIProcess.h:1453
namespace ns_AlarmPackage_lambda_f94c3867_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int AlarmPackage_lambda_f94c3867_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_AlarmPackage_lambda_f94c3867_operator_call

// @f4 0x140f51a40  game/ai/AIProcess.h:1441
namespace ns_AlarmPackage_lambda_085aacb3_operator_call {

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* collector, Form** form);

struct Functor
{
    const uint8_t* formType;
    Collector** collector;

    uint32_t operator()(Form** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add((*collector)->unk00, form);
        return 1;
    }
};

uint32_t AlarmPackage_lambda_085aacb3_operator_call(Functor* self, Form** arEquippedItem)
{
    return (*self)(arEquippedItem);
}
}   // namespace ns_AlarmPackage_lambda_085aacb3_operator_call

// @f4 0x140f51a80  game/ai/ProcessLists.h:397
namespace ns_ProcessLists_ForAllProcessArrays_StopActorsRespondingToCrimeVisitor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, int*) throw();
void MemoryManager_Deallocate(MemoryManager*, void*, bool) throw();
void BSSimpleList_Crime_RemoveAll(void*, int, int) throw();


__declspec(noalias) void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle*, NiPointer<Actor>&) throw();

template <class T> struct BSSimpleList {
    struct Node {
        T item;
        Node* next;
        __forceinline ~Node() { BSSimpleList_Crime_RemoveAll(this, 0, 0); }
        static void* operator new(size_t);
        __forceinline static void operator delete(void* p) {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
    };
    Node head;

    __forceinline bool IsEmpty() const { return !head.next && !head.item; }
    __forceinline Node* Find(const T& item) {
        for (Node* n = &head; n; n = n->next)
            if (n->item == item)
                return n;
        return 0;
    }
    __forceinline void Remove(const T& item) {
        if (!item || IsEmpty())
            return;
        Node* n = &head;
        Node* prev = &head;
        for (; n; n = n->next) {
            if (n->item == item) {
                if (n == &head) {
                    Node* next = head.next;
                    if (next) {
                        head.next = next->next;
                        head.item = next->item;
                        next->next = 0;
                        delete next;
                    } else {
                        head.item = 0;
                    }
                } else {
                    prev->next = n->next;
                    n->next = 0;
                    delete n;
                }
                return;
            }
            prev = n;
        }
    }
};

struct Crime;

struct TESPackage {
    char pad[0x24];
    unsigned char type;
    char pad2[0xc8 - 0x25];
    BSSimpleList<Crime*> crimes;
};

TESPackage* Actor_GetCurrentPackage(Actor*) throw();
void Actor_EndInterruptPackage(Actor*, bool) throw();

struct StopActorsRespondingToCrimeVisitor {
    Crime* pCrime;
    __forceinline bool operator()(Actor* a) {
        TESPackage* pkg = Actor_GetCurrentPackage(a);
        if (pkg && pkg->type == 0x15) {
            Crime* crime = pCrime;
            if (pkg->crimes.Find(crime)) {
                pkg->crimes.Remove(crime);
                if (pkg->crimes.IsEmpty())
                    Actor_EndInterruptPackage(a, false);
            }
        }
        return true;
    }
};

template <class T> struct BSTArray {
    T* data;
    unsigned capacity;
    unsigned pad;
    unsigned count;
    unsigned size() const { return count; }
    T& operator[](unsigned i) { return data[i]; }
};

struct ProcessLists {
    char pad[0xa0];
    BSTArray<ActorHandle>* AllProcessArrays[4];
    void ForAllProcessArrays(StopActorsRespondingToCrimeVisitor& aVisitor) const;
};

void ProcessLists::ForAllProcessArrays(StopActorsRespondingToCrimeVisitor& aVisitor) const
{
    bool bContinue = true;
    for (unsigned i = 0; i < 4 && bContinue; ++i) {
        BSTArray<ActorHandle>& arr = *AllProcessArrays[i];
        for (unsigned j = 0; j < arr.size() && bContinue; ++j) {
            NiPointer<Actor> spActor;
            BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(&arr[j], spActor);
            if (spActor)
                { if (!aVisitor(spActor)) bContinue = false; }
        }
    }
}
}   // namespace ns_ProcessLists_ForAllProcessArrays_StopActorsRespondingToCrimeVisitor

// @f4 0x140f51ca0  game/ai/custompackages/AlarmPackage.cpp:142
namespace ns_StopActorsRespondingToCrimeVisitor_operator_call {
extern "C" void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(void* self, void** out);
extern "C" void* Actor_GetCurrentPackage(void* self);
extern "C" void AlarmPackage_RemoveCrime(void* a, void* b, void* c);

struct Cls {
    void* unk00;
};

extern "C" bool StopActorsRespondingToCrimeVisitor_operator_call(Cls* self, void* hActor)
{
    void* spactor = nullptr;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(hActor, &spactor);
    void* ptr = spactor;
    if (ptr != nullptr) {
        void* rax = Actor_GetCurrentPackage(ptr);
        if (rax != nullptr && *(reinterpret_cast<uint8_t*>(rax) + 0x24) == 0x15) {
            void* rdx = self->unk00;
            void** node = reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0xc8);
            if (node != nullptr) {
                do {
                    if (node[0] == rdx) {
                        AlarmPackage_RemoveCrime(rax, rdx, ptr);
                        goto done;
                    }
                    node = reinterpret_cast<void**>(node[1]);
                } while (node != nullptr);
            }
        }
    done:
        RefCounted* rc = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
    return true;
}
}   // namespace ns_StopActorsRespondingToCrimeVisitor_operator_call

// @f4 0x140f51d40
namespace ns_AlarmPackage_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class AlarmPackage;

void AlarmPackage_dtor(AlarmPackage* object);  // AlarmPackage's destructor

// src: RTTI (slot 0 of AlarmPackage's vtable, .?AVAlarmPackage@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AlarmPackage* object, unsigned int flags)
{
    AlarmPackage_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AlarmPackage_scalar_deleting_dtor

// @f4 0x142ab17d0  bscore/bscoremath.h:47
extern float DEG_1_AlarmPackage;
extern float DEG_15_AlarmPackage;

// Derives one global setting from another at startup.
void init_DEG_15_AlarmPackage()
{
    DEG_15_AlarmPackage = DEG_1_AlarmPackage * 15.0f;
}

// @f4 0x142ab17f0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_AlarmPackage {
extern float DEG_TO_RAD_AlarmPackage;
extern float DEG_1_AlarmPackage;

void init_DEG_1_AlarmPackage()
{
    DEG_1_AlarmPackage = DEG_TO_RAD_AlarmPackage;
}
}   // namespace ns_init_DEG_1_AlarmPackage

// @f4 0x142ab1810  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_AlarmPackage[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_AlarmPackage()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_AlarmPackage, 0);
}

// @f4 0x142ab1820  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_AlarmPackage {
extern float fHk2BSScaleSC_AlarmPackage;
extern float fBS2HkScaleSC_AlarmPackage;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_AlarmPackage()
{
    fBS2HkScaleSC_AlarmPackage = 1.0f / fHk2BSScaleSC_AlarmPackage;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_AlarmPackage

// @f4 0x142ab1840  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_AlarmPackage {
extern float DEG_15_AlarmPackage;
extern float fMaxAngleToConsiderForwardC_AlarmPackage;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_AlarmPackage()
{
    fMaxAngleToConsiderForwardC_AlarmPackage = DEG_15_AlarmPackage;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_AlarmPackage

// @f4 0x142ab1860  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_AlarmPackage {
extern float DEG_15_AlarmPackage;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_AlarmPackage;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_AlarmPackage()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_AlarmPackage = DEG_15_AlarmPackage;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_AlarmPackage

// @f4 0x142ab1880  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_AlarmPackage {
extern float DEG_1_AlarmPackage;
extern float fSmallAngleS_AlarmPackage;

void init_Movement_Constants_fSmallAngleS_AlarmPackage()
{
    fSmallAngleS_AlarmPackage = DEG_1_AlarmPackage;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_AlarmPackage

// @f4 0x142ab18a0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_AlarmPackage {
extern float DEG_1_AlarmPackage;
extern float fSmallAngleSpeedS_AlarmPackage;

void init_Movement_Constants_fSmallAngleSpeedS_AlarmPackage()
{
    fSmallAngleSpeedS_AlarmPackage = DEG_1_AlarmPackage;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_AlarmPackage

// @f4 0x142ab18c0  bshavok/bhkconvert.h:61
extern float fBS2HkScaleSC_AlarmPackage;
extern float vBS2HkScaleSC_AlarmPackage;
extern float vBS2HkScaleSC_m128_f32_1_AlarmPackage;
extern float vBS2HkScaleSC_m128_f32_2_AlarmPackage;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_AlarmPackage()
{
    vBS2HkScaleSC_AlarmPackage = fBS2HkScaleSC_AlarmPackage;
    vBS2HkScaleSC_m128_f32_1_AlarmPackage = fBS2HkScaleSC_AlarmPackage;
    vBS2HkScaleSC_m128_f32_2_AlarmPackage = fBS2HkScaleSC_AlarmPackage;
}

// @f4 0x142ab18f0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_AlarmPackage {
extern float fHk2BSScaleSC_AlarmPackage;
extern float vHk2BSScaleSC_AlarmPackage;
extern float vHk2BSScaleSC_m128_f32_1_AlarmPackage;
extern float vHk2BSScaleSC_m128_f32_2_AlarmPackage;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_AlarmPackage()
{
    vHk2BSScaleSC_AlarmPackage = fHk2BSScaleSC_AlarmPackage;
    vHk2BSScaleSC_m128_f32_1_AlarmPackage = fHk2BSScaleSC_AlarmPackage;
    vHk2BSScaleSC_m128_f32_2_AlarmPackage = fHk2BSScaleSC_AlarmPackage;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_AlarmPackage

// @f4 0x142be6590
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_AlarmPackage()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
