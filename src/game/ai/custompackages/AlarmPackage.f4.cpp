// Functions of game/ai/custompackages/AlarmPackage in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "AITimeStamp.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSReadWriteLock.h"
#include "BSPointerHandle.h"
#include "Actor.h"
#include "shared/BSAutoLockWriteLockPolicy.h"
#include "TESForm.h"
#include "AIProcess.h"
#include "shared/HandleManager.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "types/TESFaction.h"
#include "types/BGSStoryEventManager.h"
#include "types/Calendar.h"

// @f4 0x140f50410  game/ai/custompackages/AlarmPackage.cpp:297
namespace ns_Crime_AddtoActorKnowList {
// src: PC_PDB_2019 0x140f50410


struct BSWriteLocker {
    BSWriteLocker(BSReadWriteLock* lock) : lock(lock) { lock->LockForWrite(); }
    ~BSWriteLocker() { if (lock) lock->UnlockWrite(); }
    BSReadWriteLock* lock;
};

template <unsigned B, unsigned S> class BSUntypedPointerHandle { public: uint32_t bits; };

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

struct PendingArrayView : BSTArrayHeapAllocator, BSTArrayBase {};

struct Crime {
    uint32_t iRefCount;
    uint8_t unk04[0x24];
    PendingArrayView pActorsknowofCrime;
    uint8_t unk40[0x3c];
    BSReadWriteLock lock;
};

void AddtoActorKnowList(Crime* registry, const ActorHandle& ahActor)
{
    BSWriteLocker locker(&registry->lock);

    PendingArrayView* array = &registry->pActorsknowofCrime;
    const uint32_t count = array->size;
    uint32_t found = UINT32_MAX;
    for (uint32_t index = 0; index < count; ++index)
    {
        if (found != UINT32_MAX)
            break;
        if (static_cast<ActorHandle*>(array->data)[index].bits == ahActor.bits)
            found = index;
    }

    if (found == UINT32_MAX)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
        uint32_t index = array->AddUninitialized(allocator, array->capacity, sizeof(ActorHandle));
        if (index != UINT32_MAX)
        {
            ActorHandle* slot = static_cast<ActorHandle*>(array->data) + index;
            if (slot)
                slot->bits = ahActor.bits;
        }
        ++registry->iRefCount;
    }
}
}   // namespace ns_Crime_AddtoActorKnowList

// @f4 0x140f504f0  game/ai/custompackages/AlarmPackage.cpp:309
namespace ns_Crime_RemoveActorKnowList {
// Removes an actor from the list of actors that know about a crime.



// src: PC_PDB_2019 (class name)
template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
public:
    // The engine's handle has a user copy constructor; the game's code for passing handles depends on it.
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : handle(other.handle) {}

    uint32_t handle;
};


// src: PC_PDB_2019 (class name)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    bool operator==(const BSPointerHandle& other) const { return handle.handle == other.handle.handle; }

    Handle handle;
};

// src: PC_PDB_2019 (class name)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin() { return static_cast<T*>(this->data); }

    uint32_t Find(const T& item)
    {
        uint32_t count = size;
        uint32_t found = 0xFFFFFFFF;
        for (uint32_t i = 0; i < count && found == 0xFFFFFFFF; ++i) {
            if (begin()[i] == item) {
                found = i;
            }
        }
        return found;
    }

    void RemoveAt(uint32_t index)
    {
        if (size == 1) {
            if (this->data) {
                size = 0;
            }
        } else {
            MoveItems(this->data, index, index + 1, size - index - 1, sizeof(T));
            --size;
        }
    }
};

// src: PC_PDB_2019 (class name)
class Crime {
public:
    void RemoveActorKnowList(BSPointerHandle<Actor> actor);

    uint32_t knowCount;  // src: reasoned name
    uint32_t ecrime;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t pObjectStolen;
    uint64_t unk20;
    BSTArray<BSPointerHandle<Actor> > actorKnowList;  // src: reasoned name
    uint64_t pOwnership;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t pCrimeFaction;
    uint64_t unk68;
    uint64_t unk70;
    uint32_t iCrimeDay;
    BSReadWriteLock lock;  // src: reasoned name
};

// src: PC_PDB_2019 0x140f504f0
void Crime::RemoveActorKnowList(BSPointerHandle<Actor> ahActor)
{
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> guard(lock);
    uint32_t found = actorKnowList.Find(ahActor);
    if (found != 0xFFFFFFFF) {
        actorKnowList.RemoveAt(found);
        --knowCount;
    }
}
}   // namespace ns_Crime_RemoveActorKnowList

// @f4 0x140f507b0  game/ai/custompackages/AlarmPackage.cpp:225
namespace ns_Crime_ShouldCrimeBeRemoved {
// Alarm package crime record: decides whether a crime has expired and can be dropped.
// src: PC_PDB_2019 0x140f507b0

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long uiRefCount;
};

class Crime;


Crime* AIProcess_GetCrimeReaction(AIProcess* process);

class TESObjectREFR;
class Actor;

// The reference's virtual table: only the slot this code calls is named.
struct ActorVirtualTable {
    void* precedingSlots[192];
    bool (*IsInCombatOrAlarmState)(Actor* actor, bool abCheckProcess);
};

class TESFileArray;
class TESObjectREFR {
public:
    void IncRefCount() { handleRefObject.IncRefCount(); }
    void DecRefCount() { handleRefObject.DecRefCount(); }

    ActorVirtualTable* vtable;
    TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint32_t formState;
    BSHandleRefObject handleRefObject;
};

class Actor : public TESObjectREFR {
public:
    uint8_t actorData[0x300 - sizeof(TESObjectREFR)];
    AIProcess* pCurrentProcess;
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* pObject)
    {
        if (m_pObject != pObject) {
            if (pObject)
                pObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <int BITS, int GEN>
class BSUntypedPointerHandle {
public:
    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    Handle handle;
};

struct BSHandleEntry {
    uint32_t uiHandleBits;
    uint32_t uiPad;
    BSHandleRefObject* pObject;
};

extern BSHandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];


template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arPointer)
    {
        const uint32_t uiBits = arHandle.handle.uiHandle;
        if (uiBits) {
            const uint32_t uiIndex = uiBits & 0x1fffff;
            BSHandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arPointer = rEntry.pObject ? reinterpret_cast<T*>(reinterpret_cast<char*>(rEntry.pObject) - 0x20) : 0;
            if ((rEntry.uiHandleBits & 0x4000000) == 0 || (rEntry.uiHandleBits & 0x3e00000) != (uiBits & 0x3e00000)
                || (static_cast<uint32_t>(arPointer.m_pObject->handleRefObject.uiRefCount) >> 11) != uiIndex)
                arPointer = 0;
        } else {
            arPointer = 0;
        }
        return arPointer.m_pObject != 0;
    }
};


void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);

struct BSAutoReadLock {
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { BSReadWriteLock_LockForRead(pLock); }
    ~BSAutoReadLock()
    {
        if (pLock)
            BSReadWriteLock_UnlockRead(pLock);
    }

    BSReadWriteLock* pLock;
};

struct BGSCrimeGoldEvent {
    TESObjectREFR* pVictim;
    TESObjectREFR* pCriminal;
    TESForm* pFaction;
    uint32_t uiGoldAmount;
    uint32_t uiCrimeType;
};

void BGSCrimeGoldEvent_ctor(BGSCrimeGoldEvent* event, TESObjectREFR* victim, TESObjectREFR* criminal, TESForm* faction, uint32_t goldAmount, uint32_t crimeType);

BGSStoryEventManager* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
uint32_t BGSStoryEventManager_AddEvent(BGSStoryEventManager* manager, uint32_t eventIndex, const void* eventData);

uint32_t Calendar_GetDaysPassed(const Calendar* calendar);

struct PlayerCharacter {
    uint8_t playerData[0xcf8];
    Crime* pCurrentCrime;
    uint8_t stateData[0xdff - 0xd00];
    uint8_t crimeFlags;
};

extern PlayerCharacter* pPlayer_2;
extern Calendar* BSTSingletonSDMBase_pinstanceS_Calendar;
extern float AITimer_fTimer;
extern const float real_3f800000;
extern float fKillWitnessesTimerSetting_uValue_str;
extern uint32_t iAINumberDaysToStayAngryforCrime_uValue_str;
extern uint32_t BGSCrimeGoldEvent_uiIndex;

class TESBoundObject;
class Crime {
public:
    bool ShouldCrimeBeRemoved();

    uint32_t iRefCount;
    uint32_t ecrime;
    BSPointerHandle<TESObjectREFR> hCrimetarget;
    BSPointerHandle<Actor> hCriminal;
    bool breported;
    TESBoundObject* pObjectStolen;
    uint32_t iNumberstolen;
    BSPointerHandle<Actor>* pActorsknowofCrimeData;
    uint32_t uiActorsknowofCrimeCapacity;
    uint32_t uiActorsknowofCrimeAllocatorPad;
    uint32_t uiActorsknowofCrimeSize;
    TESForm* pOwnership;
    uint32_t iCrimeNumber;
    bool bguardrespond;
    uint32_t iCrimeStamp;
    float fCrimeTimeStamp;
    uint32_t iCrimeGoldAdded;
    TESForm* pCrimeFaction;
    bool bCanNotRemove;
    uint16_t iNumberComments;
    uint32_t iValue;
    float fWeight;
    bool bProcessed;
    uint32_t iCrimeDay;
    BSReadWriteLock Lock;
};

bool Crime::ShouldCrimeBeRemoved()
{
    bool bRemove = false;
    const float fElapsed = AITimer_fTimer - fCrimeTimeStamp;
    if (fElapsed > real_3f800000) {
        PlayerCharacter* pPlayer = pPlayer_2;
        if (this == pPlayer->pCurrentCrime && (pPlayer->crimeFlags & 4)) {
            bCanNotRemove = true;
        } else if (bCanNotRemove || fElapsed >= fKillWitnessesTimerSetting_uValue_str) {
            if (!bCanNotRemove) {
                bCanNotRemove = true;
                NiPointer<Actor> spcriminal;
                BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hCriminal, spcriminal);
                NiPointer<TESObjectREFR> sptarget;
                BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hCrimetarget, sptarget);
                BGSCrimeGoldEvent CrimeGoldActorEvent;
                BGSCrimeGoldEvent_ctor(&CrimeGoldActorEvent, sptarget, spcriminal, pCrimeFaction, iCrimeGoldAdded, ecrime);
                BGSStoryEventManager_AddEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), BGSCrimeGoldEvent_uiIndex, &CrimeGoldActorEvent);
            } else {
                const uint32_t uiCrimeDay = iCrimeDay;
                const uint32_t uiDaysToExpire = iAINumberDaysToStayAngryforCrime_uValue_str;
                if (uiCrimeDay + uiDaysToExpire <= Calendar_GetDaysPassed(BSTSingletonSDMBase_pinstanceS_Calendar))
                    bRemove = true;
            }
        } else if (uiActorsknowofCrimeSize < 1) {
            bRemove = true;
        } else {
            bool bNoneReacting = true;
            BSAutoReadLock locker(&Lock);
            for (uint32_t i = 0; i < uiActorsknowofCrimeSize && bNoneReacting; ++i) {
                NiPointer<Actor> spact;
                BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(pActorsknowofCrimeData[i], spact);
                if (!spact || !spact->vtable->IsInCombatOrAlarmState(spact, true)
                    || (spact->pCurrentProcess && AIProcess_GetCrimeReaction(spact->pCurrentProcess) == this))
                    bNoneReacting = false;
            }
            if (bNoneReacting)
                bRemove = true;
        }
    }
    return bRemove;
}
}   // namespace ns_Crime_ShouldCrimeBeRemoved

// @f4 0x140f50a70  game/ai/custompackages/AlarmPackage.cpp:351
namespace ns_Crime_SaveGame {
class TESBoundObject : public TESForm {};
class BGSSaveGameBuffer;
extern void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer *self, unsigned auiMinSize);
extern void BGSSaveGameBuffer_SaveDataEndian(BGSSaveGameBuffer *self, const void *apData,
                          unsigned auiSize, unsigned auiElementSize,
                          unsigned aiUnusuedMetaDataArg);
extern void AITimeStamp_SaveGame(const AITimeStamp *self,
                          BGSSaveGameBuffer *apSaveGameBuffer);
extern bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void *aHandle, void *spSmartPointerOut);
extern bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(void *aHandle, void *spSmartPointerOut);
extern void BGSSaveGameBuffer_SaveFormID_TESForm(BGSSaveGameBuffer *self, const TESForm *apForm,
                          unsigned aiUnusuedMetaDataArg);
extern void BGSSaveGameBuffer_SaveVariableSizedValue(BGSSaveGameBuffer *self, unsigned aiVariableValue);
template <class T> struct HeldForm {
  T *form;
  explicit HeldForm(T *value) : form(value) {}
  ~HeldForm() {
    if (form)
      form->DecRefCount();
  }
};
class BGSSaveGameBuffer {
public:
  virtual ~BGSSaveGameBuffer();
  char *Buffer;
  unsigned iBufferSize, iBufferPosition;
  template <class T>
  void Save(const T *source, unsigned bytes, unsigned flags = 0) {
    if (bytes != sizeof(T)) {
      BGSSaveGameBuffer_SaveDataEndian(this, source, bytes, sizeof(T), flags);
      return;
    }
    T value = *source;
    unsigned end = iBufferPosition + sizeof(T);
    if (end > iBufferSize)
      BGSSaveGameBuffer_ExpandBuffer(this, end);
    *reinterpret_cast<T *>(Buffer + iBufferPosition) = value;
    iBufferPosition = end;
  }
  template <class T>
  void SaveHandle(unsigned handle, bool (*resolve)(void *, void *)) {
    T *held = 0;
    resolve(&handle, &held);
    HeldForm<T> owned(held);
    BGSSaveGameBuffer_SaveFormID_TESForm(this, owned.form, 0);
  }
};
struct WitnessArray : BSTArrayHeapAllocator, BSTArrayBase {};
class Crime {
public:
  unsigned iRefCount, ecrime, hCrimetarget, hCriminal;
  bool breported;
  TESBoundObject *pObjectStolen;
  unsigned iNumberstolen;
  WitnessArray pActorsknowofCrime;
  TESForm *pOwnership;
  unsigned iCrimeNumber;
  bool bguardrespond;
  unsigned iCrimeStamp;
  AITimeStamp fCrimeTimeStamp;
  unsigned iCrimeGoldAdded;
  TESFaction *pCrimeFaction;
  bool bCanNotRemove;
  unsigned short iNumberComments;
  unsigned iValue;
  float fWeight;
  bool bProcessed;
  unsigned iCrimeDay;
  void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer);
};

// src: PC_PDB_2019 0x140f50a70
void Crime::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) {
  apSaveGameBuffer->Save(&iRefCount, sizeof(iRefCount));
  BGSSaveGameBuffer_SaveDataEndian(apSaveGameBuffer, &ecrime, sizeof(ecrime), sizeof(ecrime), 0);
  apSaveGameBuffer->Save(&breported, sizeof(breported));
  apSaveGameBuffer->Save(&iNumberstolen, sizeof(iNumberstolen));
  apSaveGameBuffer->Save(&iCrimeNumber, sizeof(iCrimeNumber));
  apSaveGameBuffer->Save(&bguardrespond, sizeof(bguardrespond));
  apSaveGameBuffer->Save(&iCrimeStamp, sizeof(iCrimeStamp));
  AITimeStamp_SaveGame(&fCrimeTimeStamp, apSaveGameBuffer);
  apSaveGameBuffer->SaveHandle<TESObjectREFR>(hCrimetarget, BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive);
  apSaveGameBuffer->SaveHandle<Actor>(hCriminal, BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange);
  BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, pObjectStolen, 0);
  BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, pOwnership, 0);
  WitnessArray *witnesses = &pActorsknowofCrime;
  unsigned count = witnesses ? pActorsknowofCrime.size : 0;
  BGSSaveGameBuffer_SaveVariableSizedValue(apSaveGameBuffer, count);
  for (unsigned i = 0; i < count; ++i)
    apSaveGameBuffer->SaveHandle<Actor>(
        static_cast<unsigned *>(witnesses->data)[static_cast<int>(i)],
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange);
  apSaveGameBuffer->Save(&iCrimeGoldAdded, sizeof(iCrimeGoldAdded));
  BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, pCrimeFaction, 0);
  apSaveGameBuffer->Save(&bCanNotRemove, sizeof(bCanNotRemove));
  apSaveGameBuffer->Save(&iNumberComments, sizeof(iNumberComments));
  apSaveGameBuffer->Save(&bProcessed, sizeof(bProcessed));
  apSaveGameBuffer->Save(&iCrimeDay, sizeof(iCrimeDay));
}
}   // namespace ns_Crime_SaveGame
