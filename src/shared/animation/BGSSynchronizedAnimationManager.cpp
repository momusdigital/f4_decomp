// Functions of shared/animation/BGSSynchronizedAnimationManager in the original source (src: PDB 1.10.155).
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiTransform.h"
#include "BSReadWriteLock.h"
#include <new>
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include <atomic>
#include <stdint.h>
#include "BSUntypedPointerHandle_21_5.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "BSTEventSink.h"
#include "BSTAlignedHeapArrayAllocatorBase.h"
#include "TESObjectREFR.h"
#include "NiRefObject.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <stdlib.h>
#include "MemoryManager.h"
#include <string.h>
#include <emmintrin.h>
#include <type_traits>
#include "shared/BSFixedStringIBSTCreatorIProcedureEntry.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/EntryManager.h"
#include "shared/Form.h"
#include "shared/HashMap.h"
#include "shared/ManagedObject.h"
#include "shared/PolymorphicObject.h"
#include "shared/PoolEntry.h"
#include "shared/PoolOwner.h"
#include "shared/RefObject.h"
#include "shared/RegistryHost.h"
#include "shared/RegistryKey.h"
#include "shared/ScatterEntry.h"
#include "shared/ScatterTable.h"
#include "shared/ScatterTableEntry.h"
#include "shared/SubgraphIdentifier.h"
#include "shared/TableEntry.h"
#include "shared/FixedString.h"
#include "shared/StringHandle.h"
#include "shared/HashEntry.h"
#include "shared/FixedStr.h"
#include "BSTEventSource.h"
#include "AIProcess.h"
#include "BSPointerHandle.h"
#include "shared/HandleManager.h"
#include "shared/CFilter.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTSingletonSDM.h"
#include "NiPoint4.h"
#include "NiMatrix3.h"
#include "types/SynchronizedAnimationSingleton.h"
#include "types/ScrapHeap.h"
#include "types/BSTransformDeltaEvent.h"
#include "types/CharacterData.h"
#include "shared/HashTable.h"
#include "types/NiNode.h"
#include "types/BGSSynchronizedAnimationManager.h"
#include "enums/ATTACK_STATE_ENUM.h"
#include "enums/BSContainer.h"
#include "enums/BSEventNotifyControl.h"

// @f4 0x14080bea0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSSynchronizedAnimationManager_lambda_3917b636_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BSModelDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool BGSSynchronizedAnimationManager_lambda_3917b636_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_BGSSynchronizedAnimationManager_lambda_3917b636_operator_call

// @f4 0x14080bef0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSSynchronizedAnimationManager_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSSynchronizedAnimationManager_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSSynchronizedAnimationManager_lambda_4b841932_operator_call

// @f4 0x14080dc60  shared/animation/BGSSynchronizedAnimationManager.cpp:1211
namespace ns_BGSSynchronizedAnimationInstance_Revert {
class Actor;

class TESFileArray;
class TESForm {
public:
  virtual ~TESForm();
  TESFileArray* sourceFiles;
  unsigned int formFlags;
  unsigned int formID;
  unsigned short inGameFormFlags;
  unsigned char formType;
};
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis() throw();
  void IncRefCount() throw() { _InterlockedIncrement(&uiRefCount); }
  void DecRefCount() throw() {
    if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
      DeleteThis();
  }
  volatile long uiRefCount;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {
public:
  char actorData[0x300 - 0x30];
  AIProcess *currentProcess;
};

template <class T> class NiPointer {
public:
  NiPointer() throw() : m_pObject(0) {}
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) throw() {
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
  T *operator->() const throw() { return m_pObject; }
  operator T *() const throw() { return m_pObject; }
  T *m_pObject;
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned int iBits;
};
template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle,
                              NiPointer<T> &spSmartPointerOut) throw();
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}


extern void AIProcess_ResetDeferredKillStatus(AIProcess *self) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(void *self) throw();

struct CharacterData {
  char pad[0x108];
  BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;
  char pad10c[0x142 - 0x10c];
  bool bInScene;
  char pad143[0x150 - 0x143];
};

template <class T> struct SceneArray : BSTArrayHeapAllocator, BSTArrayBase {
  T *entries() const { return static_cast<T *>(data); }
  T *begin() const {
    if (!size)
      return 0;
    return entries();
  }
  T *end() const {
    if (!size)
      return 0;
    return entries() + size;
  }
};

struct HandleSmallArray {
  unsigned capacity;
  unsigned pad4;
  void *data;
  unsigned size;
  void Clear() throw() {
    void *items = (capacity & 0x80000000u) ? &data : data;
    if (items) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
  }
};

class BGSSynchronizedAnimationInstance {
public:
  void Revert();
  void RevertActorForSyncAnim(Actor &arActor) throw();

  void *vtable;
  void *refCount;
  SceneArray<CharacterData> CurSceneCharactersA;
  HandleSmallArray AllSceneCharactersA;
  char pad[0xa0 - 0x40];
  unsigned uiCurrentNumCharactersInScene;
};

// src: PC_PDB_2019 0x14080dc60
void BGSSynchronizedAnimationInstance::Revert() {
  CharacterData *current = CurSceneCharactersA.begin();
  CharacterData *end = CurSceneCharactersA.end();
  for (; current != end; ++current) {
    if (current->bInScene) {
      NiPointer<TESObjectREFR> spRef;
      BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(current->hRef, spRef);
      if (spRef) {
        Actor *pActor = spRef->formType == 0x41 ? static_cast<Actor *>(spRef.m_pObject) : 0;
        if (pActor) {
          if (pActor->currentProcess)
            AIProcess_ResetDeferredKillStatus(pActor->currentProcess);
          RevertActorForSyncAnim(*pActor);
        }
      }
    }
  }
  if (uiCurrentNumCharactersInScene) {
    unsigned long long n = uiCurrentNumCharactersInScene;
    do {
      if (uiCurrentNumCharactersInScene)
        --uiCurrentNumCharactersInScene;
      --n;
    } while (n);
  }
  AllSceneCharactersA.Clear();
}
}   // namespace ns_BGSSynchronizedAnimationInstance_Revert

// @f4 0x14080f970  shared/animation/BGSSynchronizedAnimationManager.cpp:645
namespace ns_BGSSynchronizedAnimationInstance_RevertActorForSyncAnim {
class TESObjectREFR;
template <unsigned Bits, unsigned Age> class BSUntypedPointerHandle {
  public:
    unsigned uiHandle;
};
template <class T, class H> class BSPointerHandle {
  public:
    H handle;
    BSPointerHandle(const BSPointerHandle &rhs) : handle(rhs.handle) {}
    bool operator==(const BSPointerHandle &rhs) const { return handle.uiHandle == rhs.handle.uiHandle; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectRefHandle;
template <class T> struct WritePolicy {
    static void Lock(T &lock) { lock.LockForWrite(); }
    static void Unlock(T &lock) { lock.UnlockWrite(); }
};
struct SourceArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear() throw() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};
struct __declspec(align(16)) CharacterData {
    float transforms[4][16];
    BSFixedString sEventName;
    ObjectRefHandle hRefr;
    SourceArray DeltaTransformSourceA;
    BSFixedString AnimationName;
    float LastFrameZTranslation, LastFrameZDelta;
    unsigned uiStoredCollisionGroup, CharacterStateType;
    bool bMarkComputed, bLead, bAddedToScene, bRemovedEarly, bFlaggedForEarlyRemoval, bForcedTo3rdPerson;
};
struct SceneArray {
    CharacterData *data;
    unsigned capacity, allocatorState, size;
};
class Actor;
class BGSSynchronizedAnimationInstance {
  public:
    char ownership[16];
    SceneArray CurSceneCharactersA;
    char AllSceneCharactersA[24];
    BSReadWriteLock CharacterALock;
    void RevertActorForSyncAnim(Actor &) throw();
};
struct ChangeRegistrationForTransformDelta {
    BGSSynchronizedAnimationInstance *instance;
    Actor *actor;
    bool add;
};
namespace AnimationSystemUtils {
template <class F> struct VisithkbGraphFunctor {
    F &functor;
};
} // namespace AnimationSystemUtils
class BSAnimationGraphManager {
  public:
    virtual ~BSAnimationGraphManager() throw();
    long refCount;
    template <class F> void ForEachAnimationGraph(F &) throw();
};
struct ManagerPtr {
    BSAnimationGraphManager *ptr;
    ManagerPtr() throw() : ptr(0) {}
    ~ManagerPtr() throw() {
        BSAnimationGraphManager *manager = ptr;
        if (manager && _InterlockedDecrement(&manager->refCount) == 0)
            delete manager;
    }
};
class IAnimationGraphManagerHolder {
  public:
    virtual void vf00();
    virtual void NotifyAnimationGraphImpl();
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl();
    virtual bool GetAnimationGraphManagerImpl(ManagerPtr &) const throw();
    bool GetAnimationGraphManager(ManagerPtr &out) const throw() { return GetAnimationGraphManagerImpl(out); }
};
class hknpBSWorld;
class bhkNPCollisionObject {
  public:
    struct VTable {
        void *baseMethods[48];
        void (*SetCollisionFilterInfo)(bhkNPCollisionObject *, unsigned) throw();
    };
    VTable *vtable;
    void SetFilter(unsigned filter) throw() { vtable->SetCollisionFilterInfo(this, filter); }
    CFilter GetCollisionFilterInfo() const throw();
};
class bhkCharacterController : public bhkNPCollisionObject {
  public:
    char controllerState[0x300 - sizeof(bhkNPCollisionObject)];
    unsigned iFlags, eWantState;
    bool HasFlag(unsigned bit) const { return (static_cast<unsigned char>(iFlags >> bit) & 1) != 0; }
    char movementState[0x334 - 0x308];
    float fPitchAngle, fRollAngle;
};
class TESRace {
  public:
    char raceForm[0x1a0];
    unsigned flags;
    bool HasFlag(unsigned bit) const { return (static_cast<unsigned char>(flags >> bit) & 1) != 0; }
};
class TESObjectREFR {
  public:
    struct VTable {
        void *baseMethods[90];
        bool (*IsPlayerRef)(TESObjectREFR *) throw();
    };
    VTable *vtable;
    char referenceBases[0x48 - 8];
    IAnimationGraphManagerHolder animHolder;
    bool IsPlayerRef() throw() { return vtable->IsPlayerRef(this); }
    ObjectRefHandle GetHandle() throw();
};
class Actor : public TESObjectREFR {
  public:
    char referenceState[0x134 - sizeof(TESObjectREFR)];
    unsigned actorFlags;
    char actorState[0x300 - 0x138];
    AIProcess *currentProcess;
    char raceState[0x418 - 0x308];
    TESRace *race;
    void SetRagdollInstant(bool) throw();
    bhkCharacterController *GetCharController() const throw();
};
class PlayerCamera {
  public:
    void StopTempForced3rdPerson() throw();
};
extern Actor *TESObjectREFR_pPlayerRefr;
extern Actor *pPlayer_2;
extern PlayerCamera *BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;
extern void Actor_EndDeferredKill(Actor *, bool) throw();
extern hknpBSWorld *bhkNPCollisionObject_GetWorld(const bhkNPCollisionObject *) throw();
extern void hknpBSWorld_markForWrite(const hknpBSWorld *) throw();
extern void hknpBSWorld_unmarkForWrite(const hknpBSWorld *) throw();
extern void hknpBSWorld_unmarkForRead(const hknpBSWorld *) throw();
struct WorldLock {
    enum Mode { Read, Write, None };
    hknpBSWorld *world;
    Mode mode;
    WorldLock(hknpBSWorld *p) throw() : world(p), mode(Write) {
        if (!bhkAutoWorldMark_UseEmptyMarks) {
            if (world)
                hknpBSWorld_markForWrite(world);
        } else {
            world = 0;
            mode = None;
        }
    }
    ~WorldLock() throw() {
        if (world) {
            if (mode == Read)
                hknpBSWorld_unmarkForRead(world);
            else
                hknpBSWorld_unmarkForWrite(world);
        }
    }
};

// src: PC_PDB_2019 0x14080f970
void BGSSynchronizedAnimationInstance::RevertActorForSyncAnim(Actor &arActor) throw() {
    BSAutoLock<BSReadWriteLock, WritePolicy> guard(CharacterALock);
    CharacterData *character = 0;
    for (unsigned i = 0; i < CurSceneCharactersA.size; ++i) {
        character = &CurSceneCharactersA.data[i];
        if (arActor.GetHandle() == character->hRefr)
            break;
    }
    arActor.SetRagdollInstant(false);
    if (character && character->bAddedToScene) {
        character->bAddedToScene = false;
        Actor_EndDeferredKill(&arActor, false);
        ChangeRegistrationForTransformDelta unregisterMoveFunctor = {this, &arActor, false};
        AnimationSystemUtils::VisithkbGraphFunctor<ChangeRegistrationForTransformDelta> hkbgraphVisitor = {
            unregisterMoveFunctor};
        {
            ManagerPtr manager;
            if (arActor.animHolder.GetAnimationGraphManager(manager))
                manager.ptr->ForEachAnimationGraph(hkbgraphVisitor);
        }
        character->DeltaTransformSourceA.Clear();
        if (bhkCharacterController *controller = arActor.GetCharController()) {
            WorldLock lock(bhkNPCollisionObject_GetWorld(controller));
            CFilter cfilter = controller->GetCollisionFilterInfo();
            cfilter.uiFilter = (cfilter.uiFilter & 0xffff) | (character->uiStoredCollisionGroup << 16);
            controller->SetFilter(cfilter.uiFilter);
            controller->eWantState = arActor.IsPlayerRef() ? 6 : 0;
            if (TESRace *race = arActor.race) {
                if (race->HasFlag(3))
                    controller->iFlags |= 1u << 25;
                else
                    controller->iFlags &= ~(1u << 25);
                if (race->HasFlag(4))
                    controller->iFlags |= 1u << 26;
                else
                    controller->iFlags &= ~(1u << 26);
            }
            if (!controller->HasFlag(25))
                controller->fPitchAngle = 0;
            if (!controller->HasFlag(26))
                controller->fRollAngle = 0;
        }
        if (&arActor == TESObjectREFR_pPlayerRefr) {
            if (character->bForcedTo3rdPerson)
                BSTSingletonSDMBase_pinstanceS_PlayerCamera->StopTempForced3rdPerson();
            AIProcess *process = pPlayer_2->currentProcess;
            if (process && (process->QCodeWeaponCulled() & 2))
                process->SetProcessingForceEquip(true);
        }
        arActor.actorFlags &= ~(1u << 21);
    }
}
}   // namespace ns_BGSSynchronizedAnimationInstance_RevertActorForSyncAnim

// @f4 0x14080fc60  shared/animation/BGSSynchronizedAnimationManager.cpp:632
namespace ns_BGSSynchronizedAnimationInstance_PrepareActorForSyncAnim {
class IAnimationGraphManagerHolder {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t GetAnimationGraphManagerImpl(uint64_t) = 0;
};
class BSAnimationGraphManager {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};
uint64_t BSAnimationGraphManager_ForEachAnimationGraph_BGSSynchronizedAnimationManager(uint64_t, uint64_t);

void BGSSynchronizedAnimationInstance_PrepareActorForSyncAnim(uint64_t self, uint64_t arActor)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
        uint8_t value3;
    };
    LocalHelperState1 moveRegisterFunctor;
    uint64_t localState2;
    uint64_t hkbgraphVisitor;
    *reinterpret_cast<uint32_t*>(arActor + 0x43c) = (*reinterpret_cast<const uint32_t*>(arActor + 0x43c) | 0x800000);
    moveRegisterFunctor.value1 = self;
    moveRegisterFunctor.value2 = arActor;
    hkbgraphVisitor = reinterpret_cast<uintptr_t>(&moveRegisterFunctor);
    moveRegisterFunctor.value3 = 1;
    localState2 = 0;
    const uint64_t callResult651 = reinterpret_cast<IAnimationGraphManagerHolder*>(arActor + 0x48)->GetAnimationGraphManagerImpl(reinterpret_cast<uintptr_t>(&localState2));
    if (!(static_cast<uint8_t>(callResult651) == 0)) {
        const uint64_t value721 = localState2;
        BSAnimationGraphManager_ForEachAnimationGraph_BGSSynchronizedAnimationManager(value721, reinterpret_cast<uintptr_t>(&hkbgraphVisitor));
    }
    const uint64_t value871 = localState2;
    if (!(value871 == 0)) {
        const uint32_t atomicValue971 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value871 + 0x8)->fetch_sub(1) - 1);
        if (!(atomicValue971 != 0)) {
            const uint64_t value1031 = *reinterpret_cast<const uint64_t*>(value871);
            reinterpret_cast<BSAnimationGraphManager*>(value871)->Invoke(1);
        }
    }
    *reinterpret_cast<uint32_t*>(arActor + 0x134) = (*reinterpret_cast<const uint32_t*>(arActor + 0x134) | 0x200000);
}
}   // namespace ns_BGSSynchronizedAnimationInstance_PrepareActorForSyncAnim

// @f4 0x14080fe60  shared/animation/BGSSynchronizedAnimationManager.cpp:879
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
namespace ns_BGSSynchronizedAnimationInstance_SwitchPlayerPerspective {
// src: PC_PDB_2019 0x14080fe60 (function name, parameter and local names)
// src: PDB 1.10.155 (class, struct, member, method and parameter names, layouts)
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PDB 1.10.155 (member, the default and copy constructors, the dereference, the conversion and the comparison
// with a pointer, Acquire); the smallest stand-in this function needs, with no destructor member declared
template <class TObject>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject) { m_pObject = Acquire(arPtr.m_pObject); }
    operator TObject*() const { return m_pObject; }
    TObject* operator->() const { return m_pObject; }
    TObject* getPtr() const { return m_pObject; }
    bool operator==(TObject* apObject) const { return m_pObject == apObject; }
    bool operator!=(TObject* apObject) const { return m_pObject != apObject; }

protected:
    TObject* Acquire(TObject* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    TObject* m_pObject;
};

// src: PDB 1.10.155 (base, the copy constructor)
template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}
    BSPointerHandle() : Handle() {}

    BSPointerHandle& operator=(const BSPointerHandle& arOther)
    {
        this->iBits = arOther.iBits;
        return *this;
    }

    bool operator==(const BSPointerHandle& arOther) const { return this->iBits == arOther.iBits; }
    bool operator!=(const BSPointerHandle& arOther) const { return this->iBits != arOther.iBits; }
};


// src: PDB 1.10.155 (the interface: GetSmartPointer and its parameters, the handle-reference overload)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer);
};

// src: PDB 1.10.155 (the class template over NiPointer<TESObjectREFR>, the constructor from the handle)
template <class Manager>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arHandle)
    {
        Manager::GetSmartPointer(arHandle, *this);
    }
};

// TESObjectREFR::pPlayerRefr (src: PDB 1.10.155), a static member the shared map does not name
extern TESObjectREFR* TESObjectREFR_pPlayerRefr;

// src: PDB 1.10.155 (member, QID)
class TESCameraState
{
public:
    unsigned int QID() { return uiID; }

    uint8_t unknown000[0x20];
    unsigned int uiID;
    uint8_t unknown024[0x4];
};

// src: PDB 1.10.155 (member, GetPtr, the dereference and the conversion)
template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* GetPtr() const { return pPtr; }

private:
    T* pPtr;
};

struct BSTSmartPointerIntrusiveRefCount;

// src: PDB 1.10.155 (members, the size 0x38)
class TESCamera
{
public:
    virtual ~TESCamera();

    uint8_t unknown008[0x18];
    NiPointer<NiNode> spCameraRoot;
    BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount> spCurrentState;
    uint8_t unknown030[0x8];
};

// src: PDB 1.10.155 (base, members, QCameraEquals, Force1stPerson and StartTempForced3rdPerson)
class PlayerCamera : public TESCamera
{
public:
    void Force1stPerson();
    void StartTempForced3rdPerson();
    // Q14: the state test written as a ternary in an inline helper; the bytes need that form
    bool QThirdPersonState() const { return spCurrentState.GetPtr() ? spCurrentState.GetPtr()->QID() >= 8 : false; }

    uint8_t unknown038[0xa8];
    BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount> CameraStatesA[13];

private:
    bool QCameraEquals(unsigned int auiState) const;

    friend class BGSSynchronizedAnimationInstance;
};

// The player camera's instance: the pinstanceS of BSTSingletonSDMBase<BSTSDMTraits<PlayerCamera,
// BSTSingletonSDMOpStaticBuffer<PlayerCamera> > >::QInstancePtr (src: PDB 1.10.155), not named in the shared map
extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;

// src: PDB 1.10.155 (struct template, members, the iterator)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apItem) : pCurrent(apItem) {}
    BSTArrayIterator() : pCurrent(0) {}

    T& operator*() const { return *pCurrent; }
    T* operator->() const { return pCurrent; }
    BSTArrayIterator& operator++() { ++pCurrent; return *this; }
    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    bool operator==(const BSTArrayIterator& arOther) const { return pCurrent == arOther.pCurrent; }

    T* pCurrent;
};

struct CharacterData;

// src: PDB 1.10.155 (the nested allocator and its base); the nested class is defined out of class, as the lint
// otherwise compares its bare name with another shared header's
template <unsigned int ByteAlignment>
struct BSTAlignedHeapArrayAllocator
{
    class Allocator;
};

template <unsigned int ByteAlignment>
class BSTAlignedHeapArrayAllocator<ByteAlignment>::Allocator : public BSTAlignedHeapArrayAllocatorBase
{
public:
    void* QBuffer() { return pBuffer; }
    const void* QBuffer() const { return pBuffer; }
};

// src: PDB 1.10.155 (class template over the kit's BSTArrayBase: begin, end, the size and the buffer); a private
// stand-in until include/ has the instantiation
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + size); }
};

// src: PDB 1.10.155 (struct, members, size 0x150)
struct CharacterData
{
    uint8_t unknown000[0x100];
    BSFixedString sEventName;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRefr;
    uint8_t unknown10C[0x34];
    bool bMarkComputed;
    bool bLead;
    bool bAddedToScene;
    bool bRemovedEarly;
    bool bFlaggedForEarlyRemoval;
    bool bForcedTo3rdPerson;
    uint8_t unknown146[0xa];
};


// src: PDB 1.10.155 (class, bases, members, size 0xc0, SwitchPlayerPerspective)
class BGSSynchronizedAnimationInstance : public BSIntrusiveRefCounted, public BSTEventSink<BSTransformDeltaEvent>
{
public:
    void SwitchPlayerPerspective(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahPlayerRef);

    BSTArray<CharacterData, BSTAlignedHeapArrayAllocator<16>::Allocator> CurSceneCharactersA;
    uint8_t unknown028[0x6c];
    float fTotalSyncTime;
    uint8_t unknown098[0x28];
};

// src: PC_PDB_2019 0x14080fe60
void BGSSynchronizedAnimationInstance::SwitchPlayerPerspective(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahPlayerRef)
{
    if (BSTSingletonSDMBase_pinstanceS_PlayerCamera->QCameraEquals(3))
        return;
    TESObjectREFR* pPlayerRef = BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> >(ahPlayerRef); // $S6
    if (!pPlayerRef)
        return;
    if (pPlayerRef == TESObjectREFR_pPlayerRefr)
    {
        if (BSTSingletonSDMBase_pinstanceS_PlayerCamera->QThirdPersonState())
        {
            BSTSingletonSDMBase_pinstanceS_PlayerCamera->Force1stPerson();
        }
        else
        {
            BSTSingletonSDMBase_pinstanceS_PlayerCamera->StartTempForced3rdPerson();
            BSTArrayIterator<CharacterData> kIter = CurSceneCharactersA.begin();
            BSTArrayIterator<CharacterData>& rIter = kIter; // Q14: a reference to the loop iterator, kept for the bytes (the PDB lists no such local)
            for (BSTArrayIterator<CharacterData> kEnd = CurSceneCharactersA.end(); rIter != kEnd; ++rIter)
            {
                if (rIter->hRefr == ahPlayerRef)
                {
                    rIter->bForcedTo3rdPerson = true;
                    break;
                }
            }
        }
        fTotalSyncTime = -0.2f;
    }
    pPlayerRef->DecRefCount();
}
}   // namespace ns_BGSSynchronizedAnimationInstance_SwitchPlayerPerspective
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")

// @f4 0x14080ff70  shared/animation/BGSSynchronizedAnimationManager.cpp:2279
namespace ns_BGSSynchronizedAnimationInstance_FlagActorForEarlyExit {
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t m_uiHandle;
};

// A handle to a reference of a given class.
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    template <class U>
    bool operator==(const BSPointerHandle<U, Handle>& akOther) const { return this->m_uiHandle == akOther.m_uiHandle; }
};

class TESObjectREFR {
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
};

class Actor : public TESObjectREFR {
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T* begin()
    {
        T* pResult = 0;
        if (size) {
            pResult = static_cast<T*>(data);
        }
        return pResult;
    }
    T* end()
    {
        T* pResult = 0;
        if (size) {
            pResult = static_cast<T*>(data) + size;
        }
        return pResult;
    }
};

// A set of actors playing one synchronized animation.
class BGSSynchronizedAnimationInstance {
public:
    // One actor taking part.
    struct ActorSyncInfo {
        char unk000[0x108];
        BSPointerHandle<Actor> hActor;
        char unk10C[0x38];
        bool bEarlyExit;
        char unk145[0xB];
    };

    void FlagActorForEarlyExit(Actor& arActor);

    uint64_t unk00;
    uint64_t unk08;
    BSTArray<ActorSyncInfo> m_Actors;
};

// src: PC_PDB_2019 0x14080ff70
void BGSSynchronizedAnimationInstance::FlagActorForEarlyExit(Actor& arActor)
{
    ActorSyncInfo* pIter = m_Actors.begin();
    ActorSyncInfo* pEnd = m_Actors.end();
    for (; pIter != pEnd; ++pIter) {
        if (arActor.GetHandle() == pIter->hActor) {
            pIter->bEarlyExit = true;
            break;
        }
    }
}
}   // namespace ns_BGSSynchronizedAnimationInstance_FlagActorForEarlyExit

// @f4 0x140810000  shared/animation/BGSSynchronizedAnimationManager.cpp:2292
namespace ns_BGSSynchronizedAnimationInstance_IsActorFlaggedforEarlyExit {
// addr: 0x140810000
// src: reasoned from disassembly, names from PC_PDB_2019 0x140810000
// BGSSynchronizedAnimationInstance::IsActorFlaggedforEarlyExit(arActor)

class LocalTESObjectREFR;

struct ActorHandle {
    uint32_t handle;
};

ActorHandle* TESObjectREFR_GetHandle(LocalTESObjectREFR* ref, ActorHandle* out);

// One synchronized actor record.
struct SyncActor {
    char pad0[0x108];
    ActorHandle actorHandle;
    char pad10c[0x144 - 0x10c];
    bool earlyExit;
    char pad145[0x150 - 0x145];
};

struct BGSSynchronizedAnimationInstance {
    char pad0[0x10];
    SyncActor* CurSceneCharactersA_pBuffer;
    uint32_t CurSceneCharactersA_iAllocSize;
    char pad1c[4];
    uint32_t CurSceneCharactersA_iSize;
    bool IsActorFlaggedforEarlyExit(LocalTESObjectREFR* arActor);
};

// Finds the record of arActor and returns its early-exit flag; false if absent.
bool BGSSynchronizedAnimationInstance::IsActorFlaggedforEarlyExit(LocalTESObjectREFR* arActor)
{
    SyncActor* last = 0;
    SyncActor* it = 0;
    uint32_t count = CurSceneCharactersA_iSize;
    if (count) {
        it = CurSceneCharactersA_pBuffer;
        last = it + count;
    }
    bool result = false;
    for (; it != last; ++it) {
        ActorHandle handle;
        if (TESObjectREFR_GetHandle(arActor, &handle)->handle == it->actorHandle.handle) {
            result = it->earlyExit;
            break;
        }
    }
    return result;
}
}   // namespace ns_BGSSynchronizedAnimationInstance_IsActorFlaggedforEarlyExit

// @f4 0x140810200  shared/animation/BGSSynchronizedAnimationManager.cpp:942
namespace ns_BGSSynchronizedAnimationInstance_characterFailedSceneImpl {
struct BSReadWriteLock
{
    void BSReadWriteLock_LockForRead() throw();     // LockForWrite
    void BSReadWriteLock_UnlockRead() throw();     // UnlockWrite

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock
{
    explicit BSAutoWriteLock(BSReadWriteLock* lock) throw() : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoWriteLock() throw()
    {
        if (lock)
            lock->BSReadWriteLock_UnlockRead();
    }

    BSReadWriteLock* lock;
};

struct Entry
{
    char pad00[0x108];
    uint32_t key;                     // 0x108
    char pad10c[0x150 - 0x10c];
};

struct State
{
    char pad00[0x40];
    uint32_t flag;                    // 0x40
};

void Actor_SetAttackState(void* a, uint32_t b, int c) throw();
void VATS_QuitVATSPlayback(void* a, int b, int c, int d) throw();

extern uint32_t hPlayer_2;
extern State* BSTSingletonSDMBase_pinstanceS_VATS;
extern uint32_t BGSEquipIndex_DEFAULT;
extern void* pPlayer_2;

struct BGSSynchronizedAnimationInstance
{
    char pad00[0x10];
    Entry* CurSceneCharactersA_pBuffer;         // 0x10
    char pad18[8];
    uint32_t CurSceneCharactersA_iSize;                   // 0x20
    char pad24[0x40 - 0x24];
    BSReadWriteLock CharacterALock;   // 0x40

    Entry* begin() const { return CurSceneCharactersA_iSize == 0 ? 0 : CurSceneCharactersA_pBuffer; }
    Entry* end() const { return CurSceneCharactersA_iSize == 0 ? 0 : CurSceneCharactersA_pBuffer + CurSceneCharactersA_iSize; }
    void BGSSynchronizedAnimationInstance_characterFailedSceneImpl();
};

void BGSSynchronizedAnimationInstance::BGSSynchronizedAnimationInstance_characterFailedSceneImpl()
{
    BSAutoWriteLock guard(&CharacterALock);
    Entry* it = begin();
    Entry* last = end();
    for (; it != last; ++it)
    {
        if (it->key == hPlayer_2 && BSTSingletonSDMBase_pinstanceS_VATS->flag != 0)
        {
            Actor_SetAttackState(pPlayer_2, BGSEquipIndex_DEFAULT, ATTACK_STATE_NONE);
            VATS_QuitVATSPlayback(BSTSingletonSDMBase_pinstanceS_VATS, 0, 0, 0);
            break;
        }
    }
}
}   // namespace ns_BGSSynchronizedAnimationInstance_characterFailedSceneImpl

// @f4 0x140810ef0  shared/animation/BGSSynchronizedAnimationManager.cpp:2170
namespace ns_BGSSynchronizedAnimationManager_InspectAction {
// src: PC_PDB_2019 0x140810ef0
class BSFixedString {
public:
    BSFixedString() throw();
    BSFixedString& operator=(const BSFixedString& o) throw();
    ~BSFixedString() throw();
    unsigned int QLength() const throw();
    const char* pData;
};
struct VATS_x { char pad[0x40]; int f40; };
extern VATS_x* BSTSingletonSDMBase_pinstanceS_VATS;           // src: reasoned
extern TESObjectREFR* TESObjectREFR_pPlayerRefr;    // src: reasoned
bool GetMatchingSyncEvent(const TESObjectREFR* a, const BSFixedString& b, const TESObjectREFR* c, BSFixedString& out) throw();
class ActionInput_x {
public:
    void* pad0;
    TESObjectREFR* akSource;
    TESObjectREFR* akTarget;
    char pad1[0x28 - 0x18];
    BSFixedString name28;
    BSFixedString name30;
};
class BGSActionData : public ActionInput_x {
public:
    bool BGSSynchronizedAnimationManager_InspectAction();
};
bool BGSSynchronizedAnimationManager_InspectAction(void* self, BGSActionData* arData)
{
    bool ok = true;
    TESObjectREFR* t = arData->akTarget;
    if (t) {
        TESObjectREFR* ref = t->cFormType == 0x41 ? t : 0;
        if (ref) {
            if (!arData->name30.QLength()) {
                if (arData->name28.QLength()) {
                    if ((BSTSingletonSDMBase_pinstanceS_VATS && BSTSingletonSDMBase_pinstanceS_VATS->f40 == 0) || arData->akTarget != TESObjectREFR_pPlayerRefr) {
                        BSFixedString eventFoundName;
                        if (GetMatchingSyncEvent(arData->akSource, arData->name28, arData->akTarget, eventFoundName)) {
                            if (!eventFoundName.QLength())
                                ok = false;
                        }
                        arData->name30 = eventFoundName;
                    }
                }
            }
        }
    }
    return ok;
}
}   // namespace ns_BGSSynchronizedAnimationManager_InspectAction

// @f4 0x1408113d0  shared/animation/BGSSynchronizedAnimationManager.cpp:2131
namespace ns_BGSSynchronizedAnimationManager_PostEvaluateAction {
// src: RTTI
class BSHandleRefObject : public NiRefObject
{
public:
    bool HasReferences() const
    {
        const unsigned int refCountMask = 0x3ff;
        return (GetRefCount() & refCountMask) != 0;
    }
};

// src: modding community
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PC_PDB_2019, handle types in the CreateHandle signature
template <unsigned int IndexBits, unsigned int AgeShift>
class BSUntypedPointerHandle
{
public:
    unsigned int iHandle;
};


typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

extern unsigned int BSUntypedPointerHandle_21_5_hNull;


template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static ObjectRefHandle CreateHandle(T* reference);

    static ObjectRefHandle GetHandle(T* reference)
    {
        ObjectRefHandle handle;
        if (reference && !reference->HasReferences())
        {
            handle.iHandle = BSUntypedPointerHandle_21_5_hNull;
        }
        else
        {
            ObjectRefHandle created = CreateHandle(reference);
            handle.iHandle = created.iHandle;
        }
        return handle;
    }
};

// src: PC_PDB_2019 0x14080ce90 and 0x14080fe60
class BGSSynchronizedAnimationInstance
{
public:
    // Q14: These entry points receive an indirect handle copy. Keep the search copy across calls.
    bool BGSSynchronizedAnimationInstance_ContainsCharacterRefr(const ObjectRefHandle& character, bool includeTarget);
    void SwitchPlayerPerspective(const ObjectRefHandle& character);
};

// src: PC_PDB_2019, CurrentSynchAnimA element type
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* operator->() const { return pointer; }

private:
    T* pointer;
};

// src: RTTI for ActionInput, reasoned name for the acting reference
class ActionInput
{
public:
    virtual ~ActionInput();

    TESObjectREFR* source;
};

// src: PC_PDB_2019, first base of BGSActionData
class BGSActionData : public ActionInput
{
};

// src: PC_PDB_2019, iterator type and array bases
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator() {}
    explicit BSTArrayIterator(T* item) : item(item) {}
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }
    void operator++() { ++item; }
    T& operator*() const { return *item; }

    T* item;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin()
    {
        return iterator(size == 0 ? 0 : static_cast<T*>(data));
    }

    iterator end()
    {
        return iterator(size == 0 ? 0 : static_cast<T*>(data) + size);
    }
};

// src: PC_PDB_2019, manager bases
class AnimationDataSetupEvent;
class AnimationDataCleanupEvent;


// src: PC_PDB_2019, manager layout
class BGSSynchronizedAnimationManager :
    public BSTEventSink<AnimationDataSetupEvent>,
    public BSTEventSink<AnimationDataCleanupEvent>,
    public BSTSingletonSDM<BGSSynchronizedAnimationManager, BSTSingletonSDMOpStaticBuffer>
{
public:
    void PostEvaluateAction(BGSActionData& arData, bool aTargetEventSucceeded);

private:
    typedef BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance, BSTSmartPointerIntrusiveRefCount>,
        BSTArrayHeapAllocator> AnimationArray;
    AnimationArray CurrentSynchAnimA;
};

// src: PC_PDB_2019 0x1408113d0
void BGSSynchronizedAnimationManager::PostEvaluateAction(BGSActionData& arData, bool aTargetEventSucceeded)
{
    if (!aTargetEventSucceeded)
    {
        ObjectRefHandle href =
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(arData.source);
        AnimationArray::iterator animation = CurrentSynchAnimA.begin(), end = CurrentSynchAnimA.end();
        if (animation != end)
        {
            ObjectRefHandle character(href);
            do
            {
                if ((*animation)->BGSSynchronizedAnimationInstance_ContainsCharacterRefr(character, false))
                {
                    // Q14: Refresh the argument copy for SwitchPlayerPerspective.
                    (*animation)->SwitchPlayerPerspective(character = href);
                    break;
                }
                ++animation;
            } while (animation != end);
        }
    }
}
}   // namespace ns_BGSSynchronizedAnimationManager_PostEvaluateAction

// @f4 0x140811870  shared/animation/BGSSynchronizedAnimationManager.cpp:2242
namespace ns_BGSSynchronizedAnimationManager_IsReferenceInSynchronizedScene {
struct BSReadWriteLock {
    void BSReadWriteLock_LockForRead();
    void BSReadWriteLock_UnlockRead();
};

struct TableLockGuard {
    TableLockGuard(BSReadWriteLock* l) : lock(l) { lock->BSReadWriteLock_LockForRead(); }
    void Release()
    {
        if (lock)
            lock->BSReadWriteLock_UnlockRead();
    }
    BSReadWriteLock* lock;
};

struct Child {
};

struct Key {
    Key(uint32_t v) : value(v) {}
    uint32_t value;
};

bool BGSSynchronizedAnimationInstance_ContainsCharacterRefr(Child* child, const Key& key, bool flag);

template <class T>
struct PtrArray : BSTArrayHeapAllocator, BSTArrayBase
{
    struct iterator
    {
        T** ptr;
        iterator(T** p) : ptr(p) {}
        T* operator*() const { return *ptr; }
        iterator& operator++() { ++ptr; return *this; }
        bool operator!=(const iterator& other) const { return ptr != other.ptr; }
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T**>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T**>(data) + size); }
};

class BGSSynchronizedAnimationManager {
public:
    bool BGSSynchronizedAnimationManager_IsReferenceInSynchronizedScene(const uint32_t* wanted);

    uint8_t unk00[0x18];
    PtrArray<Child> children;
    BSReadWriteLock SynchAnimALock;
};

bool BGSSynchronizedAnimationManager::BGSSynchronizedAnimationManager_IsReferenceInSynchronizedScene(const uint32_t* ahRef)
{
    TableLockGuard guard(&SynchAnimALock);
    bool found = false;
    PtrArray<Child>::iterator it = children.begin();
    PtrArray<Child>::iterator last = children.end();
    for (; it != last; ++it) {
        Key key(*ahRef);
        found = BGSSynchronizedAnimationInstance_ContainsCharacterRefr(*it, key, false);
        if (found)
            break;
    }
    guard.Release();
    return found;
}
}   // namespace ns_BGSSynchronizedAnimationManager_IsReferenceInSynchronizedScene

// @f4 0x140811b00  shared/animation/BGSSynchronizedAnimationManager.cpp:2340
namespace ns_BGSSynchronizedAnimationManager_AreReferencesInSameScene {
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_dtor(BSTArrayBase* base);

struct IDScrapArray
{
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    uint32_t* GetData() const { return static_cast<uint32_t*>(allocator.data); }
};

struct BGSSynchronizedAnimationManager
{
    void BGSSynchronizedAnimationManager_FindSceneCharacters(const uint32_t& key, IDScrapArray& results);
    bool BGSSynchronizedAnimationManager_AreReferencesInSameScene(const uint32_t& key, const uint32_t& value);
};

bool BGSSynchronizedAnimationManager::BGSSynchronizedAnimationManager_AreReferencesInSameScene(const uint32_t& key, const uint32_t& ahRef2)
{
    IDScrapArray charactersA;
    charactersA.allocator.heap = 0;
    charactersA.allocator.data = 0;
    charactersA.allocator.capacity = 0;
    BSTArrayBase_ctor(&charactersA.base);
    uint32_t id = key;
    BGSSynchronizedAnimationManager_FindSceneCharacters(id, charactersA);
    uint32_t index = 0xFFFFFFFF;
    uint32_t count = charactersA.base.size;
    for (uint32_t i = 0; i < count && index == 0xFFFFFFFF; ++i)
    {
        if (charactersA.GetData()[i] == ahRef2)
            index = i;
    }
    bool found = index != 0xFFFFFFFF;
    if (charactersA.allocator.data)
    {
        charactersA.allocator.Deallocate();
        charactersA.base.size = 0;
    }
    BSTArrayBase_dtor(&charactersA.base);
    return found;
}
}   // namespace ns_BGSSynchronizedAnimationManager_AreReferencesInSameScene

// @f4 0x140812330  shared/animation/BGSSynchronizedAnimationManager.cpp:2521
namespace ns_BGSSynchronizedAnimationManager_Revert {

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock) throw();
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock) throw();

struct BSReadLocker {
    BSReadLocker(BSReadWriteLock* lock) : lock(lock)
    {
        BSReadWriteLock_LockForRead(lock);
    }
    ~BSReadLocker()
    {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
    BSReadWriteLock* lock;
};

class BGSSynchronizedAnimationInstance {
public:
    void Revert() throw();
};

template <class T>
struct BSTArrayIterator {
    T* pCurr;
};

template <class T, class Allocator>
class LocalBSTArray : public Allocator, public BSTArrayBase
{
public:
    T* begin() { T* r = 0; if (size) r = (T*)data; return r; }
    T* end() { T* r = 0; if (size) r = (T*)data + size; return r; }
};

class BGSSynchronizedAnimationManager {
public:
    void Revert();
    void ProcessesScenes() throw();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    LocalBSTArray<BGSSynchronizedAnimationInstance*, BSTArrayHeapAllocator> CurrentSynchAnimA;
    BSReadWriteLock SynchAnimALock;
    int AtomicSyncLock;
    uint32_t InternalsLock_OwningThread;
    uint64_t InternalsLock;
};

// src: PC_PDB_2019 0x140812330
void BGSSynchronizedAnimationManager::Revert()
{
    {
        BSReadLocker locker(&SynchAnimALock);
        BSTArrayIterator<BGSSynchronizedAnimationInstance*> it = { CurrentSynchAnimA.begin() };
        BGSSynchronizedAnimationInstance** last = CurrentSynchAnimA.end();
        for (; it.pCurr != last; ++it.pCurr)
            (*it.pCurr)->Revert();
    }
    ProcessesScenes();
}
}   // namespace ns_BGSSynchronizedAnimationManager_Revert

// @f4 0x1408123b0  shared/animation/BGSSynchronizedAnimationManager.cpp:2644
namespace ns_BGSSynchronizedAnimationManager_SceneEventData_ctor_NiTransform {
void BSFixedString_ctor_2(BSFixedString* result, const BSFixedString& source);


namespace BGSSynchronizedAnimationManager
{
struct SceneEventData
{
    SceneEventData(const NiTransform& arOffset, unsigned int auiLinkCRC, const BSFixedString& arBehaviorGraphName);

    NiTransform Offset;
    unsigned int uiLinkCRC;
    BSFixedString BehaviorGraphName;
};

// src: PC_PDB_2019 0x1408123b0
SceneEventData::SceneEventData(const NiTransform& arOffset, unsigned int auiLinkCRC, const BSFixedString& arBehaviorGraphName)
{
    __m128 value = _mm_load_ps((const float*)&arOffset.m_Rotate.m_pEntry[0]);
    _mm_store_ps((float*)&Offset.m_Rotate.m_pEntry[0], value);
    value = _mm_load_ps((const float*)&arOffset.m_Rotate.m_pEntry[1]);
    _mm_store_ps((float*)&Offset.m_Rotate.m_pEntry[1], value);
    value = _mm_load_ps((const float*)&arOffset.m_Rotate.m_pEntry[2]);
    _mm_store_ps((float*)&Offset.m_Rotate.m_pEntry[2], value);
    Offset.m_fScale = 1.0f;
    value = _mm_load_ps((const float*)&arOffset.m_Translate);
    _mm_store_ps((float*)&Offset.m_Translate, value);
    uiLinkCRC = auiLinkCRC;
    BSFixedString_ctor_2(&BehaviorGraphName, arBehaviorGraphName);
}
}
}   // namespace ns_BGSSynchronizedAnimationManager_SceneEventData_ctor_NiTransform

// @f4 0x140812400  shared/animation/BGSSynchronizedAnimationManager.cpp:2647
namespace ns_BGSSynchronizedAnimationManager_SceneEventData_ctor {
class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const BSFixedString&);
    ~BSFixedString();

private:
    const char* data;
};

class NiMatrix3
{
public:
    NiMatrix3(const NiMatrix3& other)
    {
        _mm_store_ps(rows[0].m128_f32, _mm_load_ps(other.rows[0].m128_f32));
        _mm_store_ps(rows[1].m128_f32, _mm_load_ps(other.rows[1].m128_f32));
        _mm_store_ps(rows[2].m128_f32, _mm_load_ps(other.rows[2].m128_f32));
    }

    __m128 rows[3];
};

class NiTransform
{
public:
    NiTransform(const NiTransform& other) : rotation(other.rotation), scale(1.0f)
    {
        // Translation and scale share the last SIMD lane group.
        _mm_store_ps(&translation.x, _mm_load_ps(&other.translation.x));
    }

    NiMatrix3 rotation;
    NiPoint3 translation;
    float scale;
};

extern const NiTransform NiTransform_IDENTITY; // NiTransform::IDENTITY.

class BGSSynchronizedAnimationManager
{
public:
    struct SceneEventData
    {
        SceneEventData();

        NiTransform transform;
        unsigned int eventFlags;
        BSFixedString eventName;
    };
};

// src: PDB 1.10.155
BGSSynchronizedAnimationManager::SceneEventData::SceneEventData()
    : transform(NiTransform_IDENTITY), eventFlags(0), eventName()
{}
}   // namespace ns_BGSSynchronizedAnimationManager_SceneEventData_ctor

// @f4 0x140812790  shared/animation/BGSSynchronizedAnimationManager.cpp:2579
namespace ns_BGSSynchronizedAnimationManager_ClearAllSyncAnimData {
struct Slot {
    void* key;
    void* value;
    Slot* next;
};

void BSTScatterTableKernel_NoOpFunctor_SubgraphIdentifier_SyncData(Slot* slot, void** value);
void BSTScatterTableKernel_NoOpFunctor_uint_SyncData(Slot* slot, void** value);

extern uint32_t SyncAnimData_uiSize;
extern uint32_t SyncAnimData_uiFree;
extern uint32_t SyncAnimData_uiLastFree;
extern Slot* SyncAnimData_pTable;
struct Table {
    uint32_t unk00;
    uint32_t count;
    uint32_t limit;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    Slot* slots;
};

extern Table SyncDataA_at_8;

void BGSSynchronizedAnimationManager_ClearAllSyncAnimData()
{
    Slot* slot = SyncAnimData_pTable;
    if (slot != nullptr)
    {
        uint32_t remaining = SyncAnimData_uiSize;
        while (remaining--)
        {
            if (slot->next != nullptr)
            {
                BSTScatterTableKernel_NoOpFunctor_SubgraphIdentifier_SyncData(slot, &slot->value);
                slot->next = nullptr;
            }
            ++slot;
        }
    }
    else
    {
        SyncAnimData_uiSize = 0;
    }
    SyncAnimData_uiFree = SyncAnimData_uiSize;
    SyncAnimData_uiLastFree = SyncAnimData_uiSize;

    slot = SyncDataA_at_8.slots;
    if (slot != nullptr)
    {
        uint32_t remaining = SyncDataA_at_8.count;
        while (remaining--)
        {
            if (slot->next != nullptr)
            {
                BSTScatterTableKernel_NoOpFunctor_uint_SyncData(slot, &slot->value);
                slot->next = nullptr;
            }
            ++slot;
        }
    }
    else
    {
        SyncDataA_at_8.count = 0;
        SyncDataA_at_8.limit = 0;
    }
    SyncDataA_at_8.limit = SyncDataA_at_8.count;
    SyncDataA_at_8.unk0c = SyncDataA_at_8.count;
}
}   // namespace ns_BGSSynchronizedAnimationManager_ClearAllSyncAnimData

// @f4 0x1408128a0  shared/animation/BGSSynchronizedAnimationManager.cpp:2587
namespace ns_BGSSynchronizedAnimationManager_ProcessEvent_AnimationDataSetupEvent {
struct AnimationKey {
    const char* name;
    uint32_t hash;
};

struct AnimationMap;

struct AnimationRegistry {
    char base[0x100];
    char animationMap[8];
};


extern AnimationRegistry* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
extern void BSResource_ID_ctor_char_BSResourceID(AnimationKey*, const char*);
extern void BSResource_EntryDBBase_DirectoryForEachStream_lambda_7be37b06(void*, uint32_t, AnimationKey**);

int BGSSynchronizedAnimationManager_ProcessEvent_AnimationDataSetupEvent(BGSSynchronizedAnimationManager* manager)
{
    AnimationKey baseDir;
    BSResource_ID_ctor_char_BSResourceID(&baseDir, "Meshes\\AnimTextData\\SyncAnimData\\");

    AnimationKey ignoreFile;
    BSResource_ID_ctor_char_BSResourceID(&ignoreFile, "DirList.txt");

    manager->AtomicSyncLock = 0;
    AnimationKey* entry = &ignoreFile;
    BSResource_EntryDBBase_DirectoryForEachStream_lambda_7be37b06(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->animationMap, baseDir.hash, &entry);
    return Continue;
}
}   // namespace ns_BGSSynchronizedAnimationManager_ProcessEvent_AnimationDataSetupEvent

// @f4 0x140812910  shared/animation/BGSSynchronizedAnimationManager.cpp:2631
namespace ns_BGSSynchronizedAnimationManager_ProcessEvent_AnimationDataCleanupEvent {
// BGSSynchronizedAnimationManager_ProcessEvent_AnimationDataCleanupEvent: 20 bytes.
// Adjustor forwarder on BGSSynchronizedAnimationManager (src: RTTI): the
// incoming pointer addresses a subobject 8 bytes into the object, so it is
// stepped back to the object start before the call. Always returns 0.

struct BGSSynchronizedAnimationManager;

void BGSSynchronizedAnimationManager_ClearAllSyncAnimData(BGSSynchronizedAnimationManager* object);

int BGSSynchronizedAnimationManager_ProcessEvent_AnimationDataCleanupEvent(BGSSynchronizedAnimationManager* object)
{
    BGSSynchronizedAnimationManager_ClearAllSyncAnimData(reinterpret_cast<BGSSynchronizedAnimationManager*>(reinterpret_cast<char*>(object) - 8));
    return Continue;
}
}   // namespace ns_BGSSynchronizedAnimationManager_ProcessEvent_AnimationDataCleanupEvent

// @f4 0x1408129a0  shared/animation/BGSSynchronizedAnimationManager.cpp:2658

struct LazyStatic;
struct LazyResult;

// src: reasoned name. Any object with a virtual destructor in vtable slot 0.
struct VirtualDestructible {
    virtual ~VirtualDestructible();
};

extern LazyResult* BSTSingletonSDMBase_pinstanceS_SynchronizedAnimationSingleton;  // the cached result
extern void* ISynchronizedAnimationSingleton_pInstance;        // a pointer cleared with it

// src: reasoned name (one instance of a lazy-static teardown, the partner of the initializer that fills
// BSTSingletonSDMBase_pinstanceS_SynchronizedAnimationSingleton). Clears the companion pointer, then destroys the cached result (without freeing it) and forgets it.
void SynchronizedAnimationSingleton::KillSDM()
{
    LazyResult* result = BSTSingletonSDMBase_pinstanceS_SynchronizedAnimationSingleton;
    ISynchronizedAnimationSingleton_pInstance = 0;
    if (result) {
        reinterpret_cast<VirtualDestructible*>(result)->~VirtualDestructible();
        BSTSingletonSDMBase_pinstanceS_SynchronizedAnimationSingleton = 0;
    }
}


// @f4 0x1408129e0  shared/animation/BGSSynchronizedAnimationManager.cpp:2667
// Does nothing (an empty override or callback).
void SynchronizedAnimationSingleton_SynchronizedAnimationCallbackImpl()
{
}

// @f4 0x1408129f0  game/ai/AIProcess.h:1380
// Handle wrapping one pointer.
struct PointerHandle
{
    void* pointer;

    PointerHandle* BGSSynchronizedAnimationManager_lambda_501a4118_ctor(void* value);
};

// Constructor: stores the wrapped pointer.
PointerHandle* PointerHandle::BGSSynchronizedAnimationManager_lambda_501a4118_ctor(void* value)
{
    pointer = value;
    return this;
}

// @f4 0x140812a00  game/ai/AIProcess.h:1380
namespace ns_BGSSynchronizedAnimationManager_lambda_501a4118_operator_call {
class VisitedItem;

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t BGSSynchronizedAnimationManager_lambda_501a4118_operator_call(VisitedItem* const& item)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(item);
    return BSContainer::Continue;
}
}   // namespace ns_BGSSynchronizedAnimationManager_lambda_501a4118_operator_call

// @f4 0x140812a30  game/ai/AIProcess.h:1395
namespace ns_BGSSynchronizedAnimationManager_lambda_f6b294cd_operator_call {
class VisitedItem;

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t BGSSynchronizedAnimationManager_lambda_f6b294cd_operator_call(VisitedItem* const& item)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(item);
    return BSContainer::Continue;
}
}   // namespace ns_BGSSynchronizedAnimationManager_lambda_f6b294cd_operator_call

// @f4 0x140812c40  shared/animation/BGSSynchronizedAnimationManager.cpp:189
namespace ns_BGSSynchronizedAnimationManager_lambda_8caff1fb_operator_call {
class VisitedItem;

void BSTObjectArena_Add_BGSSynchronizedAnimationManager(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t BGSSynchronizedAnimationManager_lambda_8caff1fb_operator_call(VisitedItem* const& item)
{
    BSTObjectArena_Add_BGSSynchronizedAnimationManager(item);
    return BSContainer::Continue;
}
}   // namespace ns_BGSSynchronizedAnimationManager_lambda_8caff1fb_operator_call

// @f4 0x140812c70  shared/animation/BGSSynchronizedAnimationManager.cpp:196
namespace ns_BGSSynchronizedAnimationManager_lambda_47fb4189_operator_call {
// src: reasoned name
struct Member {
    char unknown000[1];
};

struct Owner {
    char unknown000[0x40];
    Member member;
};

struct Item {
    char unknown000[0x10];
    char data[1];
};

void BSTScatterTableBase_SetAtImpl_BGSSynchronizedAnimationManager_2(Member* member, Item* item, char* data);

// Hands each item and its data to the owner's member; always continues.
int BGSSynchronizedAnimationManager_lambda_47fb4189_operator_call(Owner* const* owner, Item* arEventAndScene)
{
    BSTScatterTableBase_SetAtImpl_BGSSynchronizedAnimationManager_2(&(*owner)->member, arEventAndScene, arEventAndScene->data);
    return BSContainer::Continue;
}
}   // namespace ns_BGSSynchronizedAnimationManager_lambda_47fb4189_operator_call

// @f4 0x140813450  shared/animation/BGSSynchronizedAnimationManager.cpp:441
namespace ns_ReadSyncAnimData {
class BSResourceNiBinaryStream {
public:
    virtual ~BSResourceNiBinaryStream();
    virtual operator bool() const;
    unsigned int GetLine(char* buffer, unsigned int capacity, int delimiter);
};

namespace BSStringUtilities {
char* Rstrip(char* string);
}

class SyncData;
SyncData* ReadSyncAnimDataForSubgraph(BSResourceNiBinaryStream& stream, unsigned int version,
                                     bool hasSubgraphs);

// src: PC_PDB_2019 0x140813450
SyncData* ReadSyncAnimData(BSResourceNiBinaryStream& arSyncAnimDataFile)
{
    SyncData* result = nullptr;
    if (arSyncAnimDataFile) {
        char readData[1024];
        arSyncAnimDataFile.GetLine(readData, sizeof(readData), '\n');
        BSStringUtilities::Rstrip(readData);
        const unsigned short version = static_cast<unsigned short>(atoi(readData + 1));
        unsigned int subgraphCount = 1;
        if (version > 1) {
            arSyncAnimDataFile.GetLine(readData, sizeof(readData), '\n');
            BSStringUtilities::Rstrip(readData);
            subgraphCount = static_cast<unsigned int>(_strtoui64(readData, nullptr, 10));
        }

        for (unsigned int i = 0; i != subgraphCount; ++i)
            result = ReadSyncAnimDataForSubgraph(arSyncAnimDataFile, version, version > 1);
    }
    return result;
}
}   // namespace ns_ReadSyncAnimData

// @f4 0x140813bf0  shared/animation/BGSSynchronizedAnimationManager.cpp:551
namespace ns_GetSynchronizedEventData {
// GetSynchronizedEventData (0x140813bf0): looks up the scene event data a synchronized animation graph gives an event.

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey, 0);
        return uiHash;
    }
};

template <>
struct BSTScatterTableDefaultHashPolicy<SubgraphIdentifier>
{
    unsigned int operator()(const SubgraphIdentifier& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, akKey.ulIdentifier, 0);
        return uiHash;
    }
};

inline bool operator==(const SubgraphIdentifier& arLhs, const SubgraphIdentifier& arRhs) { return arLhs.ulIdentifier == arRhs.ulIdentifier; }

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    template <class> friend class BSTScatterTableKernel;

    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

private:
    void Rehash();

protected:
    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor
    {
    };

    entry_type* GetNewEntry(entry_type* apEntries);

    template <class F>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor);

    // Hands the removed value to the caller.
    struct AlwaysMatchExtractValueFunctor
    {
        explicit AlwaysMatchExtractValueFunctor(value_type* apValue) : pValue(apValue) {}

        value_type* pValue;
    };

    template <class F>
    bool ConditionalRemoveAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, F& arFunctor);

    __forceinline void RemoveAtData(const key_type& akKey, unsigned __int64 aulData, value_type& arValue)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aulData, 0);
        AlwaysMatchExtractValueFunctor kFunctor(&arValue);
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
    }

    __forceinline void RemoveAtHash(const key_type& akKey, unsigned int auiHash, value_type& arValue)
    {
        AlwaysMatchExtractValueFunctor kFunctor(&arValue);
        ConditionalRemoveAt(this->pEntries, auiHash, akKey, kFunctor);
    }

    __forceinline value_type RemoveAndGet(const key_type& akKey)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        value_type kValue;
        AlwaysMatchExtractValueFunctor kFunctor(&kValue);
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
        return kValue;
    }

    __forceinline void RemoveAt(const key_type& akKey, value_type& arValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        AlwaysMatchExtractValueFunctor kFunctor(&arValue);
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
    }

    __forceinline void SetAt(const key_type& akKey, const value_type& akValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        NoOpPreviousValueFunctor kFunctor;
        while (!SetAt(this->pEntries, uiHash, akKey, akValue, kFunctor))
            this->Rehash();
    }
};

// Stores the value under the key; false when the table must grow first.
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor)
{
    if (!apEntries)
        return false;
    entry_type* pBucket = &apEntries[auiHash & (this->uiCapacity - 1)];
    if (!pBucket->pNext)
    {
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
        pBucket->pNext = this->pSentinel;
        --this->uiFree;
        return true;
    }
    entry_type* pEntry = pBucket;
    do
    {
        if (pEntry->kKey == akKey)
        {
            pEntry->kValue = akValue;
            return true;
        }
        pEntry = pEntry->pNext;
    } while (pEntry != this->pSentinel);

    entry_type* pFree = GetNewEntry(apEntries);
    if (!pFree)
        return false;
    entry_type* pHome = &apEntries[typename Traits::hash_policy()(pBucket->kKey) & (this->uiCapacity - 1)];
    if (pBucket == pHome)
    {
        pFree->kKey = akKey;
        pFree->kValue = akValue;
        pFree->pNext = pBucket->pNext;
        pBucket->pNext = pFree;
    }
    else
    {
        entry_type* pPrev = pHome;
        while (pPrev->pNext != pBucket)
            pPrev = pPrev->pNext;
        memcpy_s(pFree, sizeof(entry_type), pBucket, sizeof(entry_type));
        pPrev->pNext = pFree;
        pBucket->pNext = this->pSentinel;
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
    }
    return true;
}

template <class Key, class Value>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                      BSTScatterTableDefaultHashPolicy<Key>,
                                                                      BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                      8> >
{
};


namespace BGSSynchronizedAnimationManager
{
    struct SceneEventData
    {
        NiTransform Offset;                 // 00
        unsigned int uiLinkCRC;             // 40
        BSFixedString BehaviorGraphName;    // 48
    };
}

// The scene event data of one synchronized graph, by event name.
class SceneEventDataMap
{
public:
    bool BSTScatterTableBase_GetAtImpl_BGSSynchronizedAnimationManager(const BSFixedString& akKey, BGSSynchronizedAnimationManager::SceneEventData& arValue) const;   // GetAtImpl
};

// What a synchronized graph knows about its scene.
struct SynchronizedGraphData
{
    char cPad00[0x40];
    SceneEventDataMap kSceneEvents;     // 40
};

// the synchronized graphs, by subgraph
extern BSTHashMap<SubgraphIdentifier, SynchronizedGraphData*> SyncAnimData;

// src: PC_PDB_2019 0x140813bf0
bool GetSynchronizedEventData(const SubgraphIdentifier& arGraphIdentifier, const BSFixedString& arEventName, BGSSynchronizedAnimationManager::SceneEventData& arSceneData)
{
    const SubgraphIdentifier* const& rpId = &arGraphIdentifier;
    SynchronizedGraphData* pData;
    return SyncAnimData.GetValue(*rpId, pData) && pData && pData->kSceneEvents.BSTScatterTableBase_GetAtImpl_BGSSynchronizedAnimationManager(arEventName, arSceneData);
}
}   // namespace ns_GetSynchronizedEventData

// @f4 0x140813cc0  shared/animation/BGSSynchronizedAnimationManager.cpp:560
namespace ns_IsSyncEvent {
struct Entry
{
	void* key;
	void* value;
	Entry* next;
};

struct ScatterTable
{
	char pad00[0xc];
	unsigned int capacity;
	char pad10[0x8];
	Entry* sentinel;
	char pad20[0x8];
	Entry* entries;
};

extern ScatterTable SyncAnimData;
void BSCRC32_GenerateCRC_uint64(unsigned int*, void*, unsigned int);
bool SyncData_ContainsEvent(void*, void*);

struct Iter
{
	Entry* entry;
	bool operator!=(const Iter& aOther) const { return entry != aOther.entry; }
	Entry* operator->() const { return entry; }
};

inline Iter End()
{
	Iter it = { 0 };
	return it;
}

inline Iter Find(ScatterTable& aTable, void* const& arKey)
{
	unsigned int hash;
	BSCRC32_GenerateCRC_uint64(&hash, arKey, 0);
	Entry* result = 0;
	if (aTable.entries)
	{
		Entry* e = &aTable.entries[hash & (aTable.capacity - 1)];
		if (e && e->next)
		{
			do
			{
				if (e->key == arKey)
				{
					result = e;
					break;
				}
				e = e->next;
			} while (e && e != aTable.sentinel);
		}
	}
	Iter it = { result };
	return it;
}

inline bool Get(ScatterTable& aTable, void* const& arKey, void*& arOut)
{
	Iter it = Find(aTable, arKey);
	const bool found = it != End();
	if (found)
		arOut = it->value;
	return found;
}

bool IsSyncEvent(void** arGraphIdentifier, void* arEventName)
{
	void* v;
	return Get(SyncAnimData, *arGraphIdentifier, v) && SyncData_ContainsEvent(v, arEventName);
}
}   // namespace ns_IsSyncEvent

// @f4 0x140813fd0  shared/animation/BGSSynchronizedAnimationManager.cpp:2154
namespace ns_BGSSynchronizedAnimationManager_lambda_78923bfc_operator_call {
struct BGSSynchronizedAnimationInstance
{
    char pad00[8];
    volatile long refCount;     // 0x08
    char pad0c[0x94];
    int uiCurrentNumCharactersInScene;                  // 0xa0
};

extern BSTArrayHeapAllocator DeferredSceneRemovalA;
extern BSTArrayBase DeferredSceneRemovalA_iSize;

void BGSSynchronizedAnimationInstance_MoveActorsPostPhysics(BGSSynchronizedAnimationInstance* object);

int BGSSynchronizedAnimationManager_lambda_78923bfc_operator_call(void* unused, BGSSynchronizedAnimationInstance** arIt, bool* abRemove)
{
    *abRemove = (*arIt)->uiCurrentNumCharactersInScene == 0;
    if (!*abRemove)
    {
        BGSSynchronizedAnimationInstance_MoveActorsPostPhysics(*arIt);
        return BSContainer::Continue;
    }
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&DeferredSceneRemovalA);
    uint32_t capacity = DeferredSceneRemovalA.capacity;
    uint32_t index = DeferredSceneRemovalA_iSize.AddUninitialized(functor, capacity, 8);
    if (index != 0xffffffff)
    {
        BGSSynchronizedAnimationInstance** entry = (BGSSynchronizedAnimationInstance**)DeferredSceneRemovalA.data + index;
        if (entry)
        {
            *entry = *arIt;
            if (*arIt)
                _InterlockedIncrement(&(*arIt)->refCount);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSSynchronizedAnimationManager_lambda_78923bfc_operator_call

// @f4 0x1408140c0  shared/animation/BGSSynchronizedAnimationManager.cpp:2442
namespace ns_BGSSynchronizedAnimationManager_lambda_418f8121_operator_call {
// A reference-counted object that keeps a pending count at +0xa0.
struct BGSSynchronizedAnimationInstance {
    void* vtable;
    long uiRefCount;
    char pad0C[0xa0 - 0x0c];
    uint32_t uiCurrentNumCharactersInScene;
};

// A counted pointer to such an object; copying it takes a reference.
struct ObjectPointer {
    ObjectPointer(const ObjectPointer& other) : object(other.object)
    {
        if (other.object)
            _InterlockedIncrement(&other.object->uiRefCount);
    }

    BGSSynchronizedAnimationInstance* object;
};

struct ObjectArray : BSTArrayHeapAllocator, BSTArrayBase {
};

extern ObjectArray DeferredSceneRemovalA;

bool BGSSynchronizedAnimationInstance_ContainsCharacterRefr(BGSSynchronizedAnimationInstance* object, const uint32_t& key, int flags);
void BGSSynchronizedAnimationInstance_RevertActorForSyncAnim(BGSSynchronizedAnimationInstance* object, void* other);
bool BGSSynchronizedAnimationInstance_IsActorFlaggedforEarlyExit(BGSSynchronizedAnimationInstance* object, void* other);

// The state a visitor carries: a key to look up and a second object to link.
struct ObjectVisitor {
    const uint32_t* key;
    void** other;

    int BGSSynchronizedAnimationManager_lambda_418f8121_operator_call(ObjectPointer& pointer, bool& added);
};

// Visits one object: if it accepts the key, lowers its pending count, links the second object to it and,
// unless it already holds that object, appends it to the global list and reports it as added.
int ObjectVisitor::BGSSynchronizedAnimationManager_lambda_418f8121_operator_call(ObjectPointer& pointer, bool& abRemove)
{
    abRemove = false;
    if (pointer.object) {
        uint32_t lookupKey = *key;
        if (BGSSynchronizedAnimationInstance_ContainsCharacterRefr(pointer.object, lookupKey, 0)) {
            if (pointer.object->uiCurrentNumCharactersInScene)
                --pointer.object->uiCurrentNumCharactersInScene;
            if (*other)
                BGSSynchronizedAnimationInstance_RevertActorForSyncAnim(pointer.object, *other);
            if (!*other || !BGSSynchronizedAnimationInstance_IsActorFlaggedforEarlyExit(pointer.object, *other)) {
                BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&DeferredSceneRemovalA);
                uint32_t index = DeferredSceneRemovalA.AddUninitialized(functor, DeferredSceneRemovalA.capacity, sizeof(ObjectPointer));
                if (index != 0xFFFFFFFF)
                    new (static_cast<ObjectPointer*>(DeferredSceneRemovalA.data) + index) ObjectPointer(pointer);
                abRemove = true;
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSSynchronizedAnimationManager_lambda_418f8121_operator_call

// @f4 0x1408141f0  shared/animation/BGSSynchronizedAnimationManager.cpp:2549
namespace ns_BGSSynchronizedAnimationManager_lambda_f37ef498_operator_call {
struct Object;
struct Type1_8;
struct Arg1;
struct Type3_0;
struct Type4_0;

struct Object
{
	Type3_0* p0;
	Type1_8* p8;
};

struct Type1_8
{
	int u0;
};

struct Member10_Arg1
{
	char data[0x40];
};

struct Arg1
{
	char pad00[0x10];
	Member10_Arg1 k10;
	unsigned int u50;
};

struct Type3_0
{
	Type4_0* p0;
};

struct Type4_0
{
	unsigned int a0[1];
};

void BSCRC32_GenerateCRC(Type4_0*, void*, unsigned int, unsigned int);

unsigned int BGSSynchronizedAnimationManager_lambda_f37ef498_operator_call(Object* apThis, Arg1* arEventAndSceneData)
{
	apThis->p0->p0->a0[apThis->p8->u0] = arEventAndSceneData->u50;
	++apThis->p8->u0;
	Type4_0* v0 = &apThis->p0->p0[apThis->p8->u0];
	apThis->p8->u0 = (unsigned int)apThis->p8->u0 + 1;
	BSCRC32_GenerateCRC(v0, &arEventAndSceneData->k10, 0x40, 0);
	return BSContainer::Continue;
}
}   // namespace ns_BGSSynchronizedAnimationManager_lambda_f37ef498_operator_call

// @f4 0x140814260  shared/animation/BGSSynchronizedAnimationManager.cpp:2597
namespace ns_BGSSynchronizedAnimationManager_lambda_7be37b06_operator_call {
struct IdPair
{
    uint32_t low;  // +0x0
    uint32_t high; // +0x4
};

struct Holder
{
    IdPair* id; // +0x0
};

struct StreamVTable
{
    void (*reserved0)(void*);
    void (*reserved1)(void*);
    void (*release)(void*);
};

struct StreamObject
{
    StreamVTable* vtable; // +0x0
    uint32_t reserved;    // +0x8
    volatile long flags;  // +0xc
};

struct SyncOwner
{
    StreamObject* data; // +0x0
};

void ReadSyncAnimData(void*);
void BSResourceNiBinaryStream_ctor_BSTSmartPointer(void*, void*, uint8_t, uint8_t);
void BSResourceNiBinaryStream_dtor(void*);

int BGSSynchronizedAnimationManager_lambda_7be37b06_operator_call(Holder* holder, IdPair* arFileID, SyncOwner* arspStream)
{
    struct { __int64 q[6]; } lframe;
    uint8_t resolvedSyncFile = 1;

    IdPair* otherId = holder->id;
    uint32_t lowB = arFileID->low;
    uint32_t highB = arFileID->high;
    uint32_t highA = otherId->high;
    uint64_t shiftedB = (uint64_t)highB << 32;
    SyncOwner* savedOwner = arspStream;
    uint64_t idB = shiftedB | lowB;
    uint32_t lowA = otherId->low;
    uint64_t shiftedA = (uint64_t)highA << 32;
    uint64_t idA = shiftedA | lowA;
    if (idB != idA)
    {
        BSResourceNiBinaryStream_ctor_BSTSmartPointer(&lframe, savedOwner, resolvedSyncFile, resolvedSyncFile);
        ReadSyncAnimData(&lframe);
        StreamObject* syncData = savedOwner->data;
        long oldFlags;
        long newFlags;
        do
        {
            oldFlags = syncData->flags;
            newFlags = oldFlags & (long)0xfffffff1;
        } while (_InterlockedCompareExchange(&syncData->flags, newFlags, oldFlags) != oldFlags);
        syncData->vtable->release(syncData);
        BSResourceNiBinaryStream_dtor(&lframe);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSSynchronizedAnimationManager_lambda_7be37b06_operator_call

// @f4 0x140814300  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSSynchronizedAnimationManager_lambda_45a9deeb_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool BGSSynchronizedAnimationManager_lambda_45a9deeb_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_BGSSynchronizedAnimationManager_lambda_45a9deeb_operator_call

// @f4 0x140814380  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSSynchronizedAnimationManager_lambda_0bb2ccd4_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool BGSSynchronizedAnimationManager_lambda_0bb2ccd4_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_BGSSynchronizedAnimationManager_lambda_0bb2ccd4_operator_call

// @f4 0x140814410  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSSynchronizedAnimationManager_lambda_5ed2a777_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSSynchronizedAnimationManager_lambda_5ed2a777_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSSynchronizedAnimationManager_lambda_5ed2a777_operator_call

// @f4 0x140814430  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSSynchronizedAnimationManager_lambda_5ed2a777_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSSynchronizedAnimationManager_lambda_5ed2a777_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSSynchronizedAnimationManager_lambda_5ed2a777_helper_func_cdecl

// @f4 0x140814480  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSSynchronizedAnimationManager_lambda_85f37cfc_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool BGSSynchronizedAnimationManager_lambda_85f37cfc_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_BGSSynchronizedAnimationManager_lambda_85f37cfc_operator_call

// @f4 0x1408144d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSSynchronizedAnimationManager_lambda_85f37cfc_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSSynchronizedAnimationManager_lambda_85f37cfc_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSSynchronizedAnimationManager_lambda_85f37cfc_helper_func_cdecl

// @f4 0x1408145b0  game/ai/AIProcess.h:1441
namespace ns_BGSSynchronizedAnimationManager_lambda_977fa0c9_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int BGSSynchronizedAnimationManager_lambda_977fa0c9_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_BGSSynchronizedAnimationManager_lambda_977fa0c9_operator_call

// @f4 0x1408145f0  game/ai/AIProcess.h:1453
namespace ns_BGSSynchronizedAnimationManager_lambda_8736ed3c_operator_call {
class VisitedItem;

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item its holder points at to the handler and
// asks for the next.
uint32_t BGSSynchronizedAnimationManager_lambda_8736ed3c_operator_call(VisitedItem* const* const& holder)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*holder);
    return BSContainer::Continue;
}
}   // namespace ns_BGSSynchronizedAnimationManager_lambda_8736ed3c_operator_call

// @f4 0x140814630  game/ai/AIProcess.h:1441
namespace ns_BGSSynchronizedAnimationManager_lambda_17f6302a_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int BGSSynchronizedAnimationManager_lambda_17f6302a_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_BGSSynchronizedAnimationManager_lambda_17f6302a_operator_call

// @f4 0x140814660  bscore/bstarrayalg.h:351
// A small array of 32-bit values: two kept inline (flag bit 31 of the first word), more on the heap.
struct SmallValueArray
{
	unsigned int m_capacityAndFlags;
	unsigned int m_pad04;
	union
	{
		unsigned int* m_heap;
		unsigned int m_inline[2];
	};
	unsigned int m_size;

	unsigned int Find(const unsigned int& a_value)
	{
		unsigned int size = m_size;
		unsigned int index = 0xFFFFFFFF;
		for (unsigned int i = 0; i < size && index == 0xFFFFFFFF; ++i)
		{
			unsigned int* items = (m_capacityAndFlags & 0x80000000) ? m_inline : m_heap;
			if (items[i] == a_value)
				index = i;
		}
		return index;
	}

	unsigned int BSTArray_Add_BSPointerHandle_8(const unsigned int& a_value);
	unsigned int AddUnique_TESObjectREFR_8(const unsigned int& a_value);
};

// Returns the index of the value, appending it first when the array does not hold it yet.
unsigned int SmallValueArray::AddUnique_TESObjectREFR_8(const unsigned int& a_value)
{
	unsigned int index = Find(a_value);
	if (index == 0xFFFFFFFF)
		index = BSTArray_Add_BSPointerHandle_8(a_value);
	return index;
}

// @f4 0x1408146d0  bscore/BSCRC32.h:107
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_SubgraphIdentifier_BGSSynchronizedAnimationManager: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_SubgraphIdentifier_BGSSynchronizedAnimationManager(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *value, seed);
    return hash;
}

// @f4 0x1408146f0  bscore/BSCRC32.h:96
namespace ns_BSCRC32_CRC_SubgraphIdentifier_BSIntToType {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_uint64(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSCRC32_CRC_SubgraphIdentifier_BSIntToType(Key** aData, int aInitialValue, Context* context)
{
    Handle uiCRC;
    BSCRC32_GenerateCRC_uint64(&uiCRC, *aData, aInitialValue);
    return uiCRC.value;
}
}   // namespace ns_BSCRC32_CRC_SubgraphIdentifier_BSIntToType

// @f4 0x140814750  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_418f8121 {
// src: RTTI. The instance is destroyed when its last intrusive reference is released.
class BGSSynchronizedAnimationInstance {
public:
    virtual ~BGSSynchronizedAnimationInstance();

    volatile long refCount;
};

// src: PC_PDB_2019 0x14081ae10
struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Release(T* object)
    {
        if (object && _InterlockedDecrement(&object->refCount) == 0) {
            delete object;
        }
    }
};

// src: PC_PDB_2019 0x14081ae10
template <class T, class RefCountPolicy>
class BSTSmartPointer {
public:
    ~BSTSmartPointer() { RefCountPolicy::Release(object); }

private:
    T* object;
};

// src: PC_PDB_2019 0x14081af00
template <class T>
class BSTArrayIterator {
public:
    template <class Array>
    BSTArrayIterator(Array& array, uint32_t index)
    {
        if (array.size == 0) {
            element = nullptr;
        } else {
            element = static_cast<T*>(array.data) + index;
        }
    }
    ~BSTArrayIterator() {}

    T& operator*() const { return *element; }
    bool operator!=(const BSTArrayIterator& other) const { return element != other.element; }
    BSTArrayIterator& operator++()
    {
        ++element;
        return *this;
    }

private:
    T* element;
};

namespace BSContainer {
// src: PC_PDB_2019 and the predicate's continuation test.
enum ForEachResult { kStop, kContinue };
}

// src: PC_PDB_2019 0x140814750
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void Remove(uint32_t index, uint32_t count);

    template <class Functor>
    void ConditionalRemove(const Functor& aFunctor, bool abRemoveFast);

private:
    typedef BSTArrayIterator<T> Iterator;

    T* Elements() { return static_cast<T*>(this->data); }
};

typedef BSTSmartPointer<BGSSynchronizedAnimationInstance, BSTSmartPointerIntrusiveRefCount> AnimationInstancePtr;
class RemoveAnimationPredicate;  // src: PC_PDB_2019 0x1408140c0

BSContainer::ForEachResult BGSSynchronizedAnimationManager_lambda_418f8121_operator_call(const RemoveAnimationPredicate& predicate,
                                        const AnimationInstancePtr& instance, bool& shouldDelete);

// src: PC_PDB_2019 0x140814750
template <>
template <>
void BSTArray<AnimationInstancePtr, BSTArrayHeapAllocator>::ConditionalRemove(
    const RemoveAnimationPredicate& aFunctor, bool abRemoveFast)
{
    Iterator&& curr = Iterator(*this, 0);
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (curr != Iterator(*this, size) && result == BSContainer::kContinue) {
        bool bshouldDelete = false;
        result = BGSSynchronizedAnimationManager_lambda_418f8121_operator_call(aFunctor, *curr, bshouldDelete);
        if (bshouldDelete) {
            if (abRemoveFast) {
                AnimationInstancePtr* elements = Elements();
                const uint32_t index = static_cast<uint32_t>(&*curr - elements);
                const uint32_t remaining = size - index - 1;
                const uint32_t moveCount = remaining < 1 ? remaining : 1;
                elements[index].~AnimationInstancePtr();
                MoveItems(Elements(), index, size - moveCount, moveCount, sizeof(AnimationInstancePtr));
                --size;
                const Iterator& next = Iterator(*this, index);
                curr = next;
            } else {
                const uint32_t index = static_cast<uint32_t>(&*curr - Elements());
                Remove(index, 1);
                const Iterator& next = Iterator(*this, index);
                curr = next;
            }
        } else {
            ++curr;
        }
    }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_418f8121

// @f4 0x140814e10  bsresource/BSResourceEntryDB.h:1029
namespace ns_BSResource_EntryDBBase_DirectoryForEachStream_lambda_7be37b06 {
struct FileID
{
    FileID* BSResource_FileID_ctor_uint(uint32_t first, uint32_t second);

    uint32_t low;
    uint32_t high;
};

struct EntryID
{
    EntryID()
    {
        fileId.low = 0;
        fileId.high = 0;
        type = 0;
    }
    explicit EntryID(uint32_t entryType)
    {
        fileId.BSResource_FileID_ctor_uint(0, 0);
        type = entryType;
    }

    FileID fileId;
    uint32_t type;
};

struct Stream
{
    virtual ~Stream();
    virtual void DoOpen();
    virtual void DoClose();

    uint32_t uiTotalSize;
    long uiFlags;

    void ClearFlag()
    {
        for (;;)
        {
            long oldValue = uiFlags;
            long newValue = oldValue & 0xFFFFFFF1;
            if (_InterlockedCompareExchange(&uiFlags, newValue, oldValue) == oldValue)
                break;
        }
        DoClose();
    }

    void DecRef()
    {
        long current = uiFlags;
        long expected;
        long nextValue;
        do
        {
            expected = current;
            nextValue = expected - 0x1000;
            current = _InterlockedCompareExchange(&uiFlags, nextValue, expected);
        } while (current != expected);
        if ((nextValue & 0xFFFFF000) == 0)
            delete this;
    }
};

struct BinaryStream
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

struct Database
{
    void BSResource_SDirectory2_Goto(const EntryID* id);
    bool BSResource_SDirectory2_Next_BSTSmartPointer(EntryID* id, Stream** stream);
    void BSResource_SDirectory2_HandlePolicy_ReleaseReader();
};

void BSResource_SDirectory2_GetReader(Database** database);
void BSResourceNiBinaryStream_ctor_BSTSmartPointer(BinaryStream* stream, Stream** source, bool flag1, bool flag2);
void* ReadSyncAnimData(BinaryStream* stream);
void BSResourceNiBinaryStream_dtor(BinaryStream* stream);

struct Query;

uint32_t BSResource_EntryDBBase_DirectoryForEachStream_lambda_7be37b06(Query* query, uint32_t auiDirectoryID, FileID** arFunctor)
{
    EntryID id;
    Stream* spstream = 0;
    Database* hr;
    BSResource_SDirectory2_GetReader(&hr);

    uint32_t result = 1;
    EntryID start(auiDirectoryID);
    hr->BSResource_SDirectory2_Goto(&start);

    while (hr->BSResource_SDirectory2_Next_BSTSmartPointer(&id, &spstream) && id.type == auiDirectoryID)
    {
        uint64_t currentId = ((uint64_t)id.fileId.high << 32) | id.fileId.low;
        uint64_t targetId = ((uint64_t)(*arFunctor)->high << 32) | (*arFunctor)->low;
        if (currentId != targetId)
        {
            BinaryStream fileStream;
            BSResourceNiBinaryStream_ctor_BSTSmartPointer(&fileStream, &spstream, true, true);
            ReadSyncAnimData(&fileStream);
            spstream->ClearFlag();
            BSResourceNiBinaryStream_dtor(&fileStream);
        }
        result = 0;
    }
    hr->BSResource_SDirectory2_HandlePolicy_ReleaseReader();
    if (spstream)
        spstream->DecRef();
    return result;
}
}   // namespace ns_BSResource_EntryDBBase_DirectoryForEachStream_lambda_7be37b06

// @f4 0x140814f70  bscore/bstarrayalg.h:197
namespace ns_Find_BSTransformDeltaEvent_ArrayEqualFunctor {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t Find_BSTransformDeltaEvent_ArrayEqualFunctor(const PointerArray* arArray, void* const& arValue, uint32_t aiStartIndex)
{
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTransformDeltaEvent_ArrayEqualFunctor

// @f4 0x140814fc0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_BSTransformDeltaEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t Find_BSTEventSink_BSTransformDeltaEvent(const PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BSTransformDeltaEvent

// @f4 0x140815010  bscore/bstarrayalg.h:226
namespace ns_Find_CharacterData {
// 0x150-byte record with its id at +0x108.  src: reasoned layout
struct Record {
    uint8_t unk000[0x108];
    uint32_t id;
    uint8_t unk10C[0x44];
};
// Segmented array: blocks of 32 elements, the next block's address stored right after the last slot.
// src: reasoned layout (block walk, cursors at +0x28/+0x30)
struct Block {
    Record items[32];
    Block* next;
};

struct SegmentIterator {
    Record* current;
    Block* block;

    SegmentIterator(Record* position, Block* owner) : current(position), block(owner) {}
    SegmentIterator(const SegmentIterator& other) : current(other.current), block(other.block) {}
};

struct SegmentedArray {
    void* unk00;
    Block* readBlock;
    void* unk10;
    Block* lastBlock;
    void* unk20;
    Record* writeCursor;
    Record* readCursor;

    inline Record* Normalize(Record* position) const
    {
        Block* block = lastBlock;
        if (block && position >= block->items + 32) {
            if (block->next)
                position = (Record*)block->next;
        }
        return position;
    }

    inline SegmentIterator Begin() const
    {
        return readCursor == writeCursor ? SegmentIterator(Normalize(writeCursor), 0)
                                         : SegmentIterator(readBlock ? readCursor : 0, readBlock);
    }
};

// src: reasoned name (index of the element matching *value in read order, -1 when absent)
int SegmentedRecordArray_IndexOfId(SegmentedArray* arObjectArena, const uint32_t* arValue)
{
    int index = 0;
    SegmentIterator it = arObjectArena->Begin();
    Record* end = arObjectArena->Normalize(arObjectArena->writeCursor);
    Record* current = it.current;
    Block* block = it.block;
    while (current != end) {
        if (current->id == *arValue)
            return index;
        ++current;
        ++index;
        if (current >= block->items + 32) {
            block = block->next;
            if (block)
                current = (Record*)block;
        }
    }
    return -1;
}
}   // namespace ns_Find_CharacterData

// @f4 0x1408150e0  bscore/bstarrayalg.h:197
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindDwordKeyAt0Stride4InlineOrHeapFromIndex(const uint32_t* fields, const uint32_t* key, uint32_t start) {
    uint32_t result = UINT32_MAX;
    for (uint32_t i = start; i < fields[4] && result == UINT32_MAX; ++i) {
        const uint32_t* data = (fields[0] & 0x80000000u) ? (fields + 2) : *reinterpret_cast<const uint32_t* const*>(fields + 2);
        if (data[static_cast<size_t>(i) * 1 + 0] == *key) {
            result = i;
        }
    }
    return result;
}

// @f4 0x140815140  bscore/bstarrayalg.h:220
namespace ns_Find_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSTSmallArrayHeapAllocator_8 {
struct SearchArray
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    union
    {
        uint32_t* heapEntries;
        uint32_t localEntries[2];
    };
    uint32_t count;
};

int Find_BSPointerHandle_8(SearchArray* arArray, const uint32_t& arValue)
{
    uint32_t count = arArray->count;
    int found = -1;
    for (uint32_t i = 0; i < count && found == -1; ++i)
    {
        uint32_t* entries;
        if (arArray->flags & 0x80000000u)
            entries = arArray->localEntries;
        else
            entries = arArray->heapEntries;
        if (entries[i] == arValue)
            found = (int)i;
    }
    return found;
}
}   // namespace ns_Find_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSTSmallArrayHeapAllocator_8

// @f4 0x1408151a0  bscore/BSTObjectArena.h:401
namespace ns_BSTObjectArena_ForEach_BSTObjectArenaHeapAlignAlloc {
// addr: 0x1408151a0
// src: PC_PDB_2019 0x1408151a0
// src: reasoned layout from the arena and scatter table usage

namespace BSContainer {
enum ForEachResult {
    kContinue = 0,
    kStop = 1
};
}

class BSFixedString {
public:
    const char* data;
};

namespace BGSSynchronizedAnimationManager {
struct SceneEventData {
    char _data[0x50];
};
}

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    char _pad08[8];
    T2 second;
};

struct BSTObjectArenaHeapAlignAlloc16 {
};

struct SceneEventFunctor;

template <class T, class Alloc, unsigned int N>
class BSTObjectArena : public Alloc {
public:
    struct Page {
        char data[0xC00];
        Page* next;
    };

    Page* pHead;        // 00
    Page** ppTail;      // 08
    Page* pCurr;        // 10
    Page* pAvail;       // 18
    char* pCurrAddPos;  // 20
    char* pCurrHeadPos; // 28
    unsigned int Size;  // 30
    unsigned int _pad34;

    BSContainer::ForEachResult BSTObjectArena_ForEach_BSTObjectArenaHeapAlignAlloc(SceneEventFunctor& aFunctor) const;
};

bool BSTScatterTableKernel_SetAt_BGSSynchronizedAnimationManager(void* aTable, void* aEntry, unsigned int aHash, BSFixedString const& aKey, BGSSynchronizedAnimationManager::SceneEventData& aValue, void* aPrev);
void BSTScatterTableBase_Rehash_BGSSynchronizedAnimationManager(void* aTable);

namespace BSCRC32 {
void GenerateCRC(unsigned int& aResult, unsigned __int64 aValue, unsigned int aSeed);
}

static inline unsigned int SceneEventHash(BSFixedString const& aKey)
{
    unsigned int hash;
    BSCRC32::GenerateCRC(hash, (unsigned __int64)aKey.data, 0);
    return hash;
}

template <class Key>
struct BSTScatterTableDefaultHashPolicy {
};


template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits {
};

template <class Traits>
class BSTScatterTableKernel {
public:
    char _pad00[0x20];
    BSTScatterTableEntry<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData&, BSTScatterTableDefaultKVStorage>* pEntries; // 20

    struct NoOpPreviousValueFunctor {
    };

    template <class Prev>
    bool SetAt(BSTScatterTableEntry<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData&, BSTScatterTableDefaultKVStorage>* aEntry, unsigned int aHash, BSFixedString const& aKey, BGSSynchronizedAnimationManager::SceneEventData& aValue, Prev& aPrev)
    {
        return BSTScatterTableKernel_SetAt_BGSSynchronizedAnimationManager(this, aEntry, aHash, aKey, aValue, &aPrev);
    }
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
    void Rehash()
    {
        BSTScatterTableBase_Rehash_BGSSynchronizedAnimationManager(this);
    }
public:
    void Insert(BSFixedString const& aKey, BGSSynchronizedAnimationManager::SceneEventData& aValue)
    {
        unsigned int hash = SceneEventHash(aKey);
        typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor noOp;
        while (!this->template SetAt<typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor>(this->pEntries, hash, aKey, aValue, noOp)) {
            Rehash();
        }
    }
};

typedef BSTScatterTableTraits<
    BSFixedString,
    BGSSynchronizedAnimationManager::SceneEventData&,
    BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<BSFixedString>,
    BSTScatterTableHeapAllocator<
        BSTScatterTableEntry<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData&, BSTScatterTableDefaultKVStorage>
    >,
    8
> SceneEventTraits;

typedef BSTScatterTableBase<SceneEventTraits> SceneEventTableBase;
typedef BSTScatterTableKernel<SceneEventTraits> SceneEventTableKernel;

typedef BSTObjectArena<
    BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData>,
    BSTObjectArenaHeapAlignAlloc16,
    32
> SceneEventArena;

struct SceneEventFunctor {
    void* pOwner;
    bool operator()(BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData>& aTuple) const
    {
        ((SceneEventTableBase*)((char*)pOwner + 0x40))->Insert(aTuple.first, aTuple.second);
        return true;
    }
};

BSContainer::ForEachResult SceneEventArena::BSTObjectArena_ForEach_BSTObjectArenaHeapAlignAlloc(SceneEventFunctor& aFunctor) const
{
    SceneEventArena::Page* page = pHead;
    unsigned int count = Size;
    char* pos = pCurrHeadPos;
    char* pageEnd = page->data + 0xC00;

    while (count != 0) {
        --count;
        BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData>& tuple = *(BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData>*)pos;
        if (!aFunctor(tuple)) {
            return (BSContainer::ForEachResult)0;
        }

        pos += 0x60;
        if (pos >= pageEnd) {
            page = page->next;
            if (page) {
                pos = (char*)page;
                pageEnd = page->data + 0xC00;
            }
        }
    }

    return (BSContainer::ForEachResult)1;
}
}   // namespace ns_BSTObjectArena_ForEach_BSTObjectArenaHeapAlignAlloc

// @f4 0x1408152b0  bscore/BSTObjectArena.h:401
namespace ns_BSTObjectArena_ForEach_lambda_8caff1fb {
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

class BSFixedString {
public:
    BSFixedString();
    BSFixedString(BSFixedString const& src) throw();
    void* m_pData;
};

struct __declspec(align(16)) NiPoint4 {
    union {
        __m128 m_kValue;
        float m_afValues[4];
    };
};

struct __declspec(align(16)) NiTransform {
    NiPoint4 m_kRow0;
    NiPoint4 m_kRow1;
    NiPoint4 m_kRow2;
    NiPoint4 m_kRow3;

    NiTransform() throw() { m_kRow3.m_afValues[3] = 1.0f; }
    NiTransform(NiTransform const& src) throw()
    {
        _mm_store_ps(m_kRow0.m_afValues, _mm_load_ps(src.m_kRow0.m_afValues));
        _mm_store_ps(m_kRow1.m_afValues, _mm_load_ps(src.m_kRow1.m_afValues));
        _mm_store_ps(m_kRow2.m_afValues, _mm_load_ps(src.m_kRow2.m_afValues));
        m_kRow3.m_afValues[3] = 1.0f;
        _mm_store_ps(m_kRow3.m_afValues, _mm_load_ps(src.m_kRow3.m_afValues));
    }
};

class BGSSynchronizedAnimationManager {
public:
    struct __declspec(align(16)) SceneEventData {
        NiTransform m_kTransform;
        uint32_t m_uiUnk40;
        BSFixedString m_kName;
    };
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

template <int N>
struct BSTObjectArenaScrapAlignAlloc {
    void* m_pAlloc;
};

template <int N>
struct BSTObjectArenaHeapAlignAlloc {
    void* m_pAlloc;
};

struct CopySceneEventsFunctor;

template <class T, class Alloc, int N>
class BSTObjectArena : public Alloc {
public:
    struct Page {
        T m_kItems[N];
        Page* m_pNext;
    };

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    uint32_t Size;

private:
    void* Reserve();

    friend struct CopySceneEventsFunctor;
};

typedef BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData> SceneEvent;
typedef BSTObjectArena<SceneEvent, BSTObjectArenaScrapAlignAlloc<16>, 32> SceneEventArena;
typedef BSTObjectArena<SceneEvent, BSTObjectArenaHeapAlignAlloc<16>, 32> SceneEventHeapArena;

struct CopySceneEventsFunctor {
    SceneEventHeapArena* m_pArena;

    BSContainer::ForEachResult operator()(SceneEvent const& item) const
    {
        SceneEvent* p = static_cast<SceneEvent*>(m_pArena->Reserve());
        if (p) {
            new (p) SceneEvent(item);
        }
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x1408152b0
BSContainer::ForEachResult BSTObjectArena_ForEach_lambda_8caff1fb(SceneEventArena const* self, CopySceneEventsFunctor const& aFunctor)
{
    SceneEventArena::Page* page = self->pHead;
    uint32_t count = self->Size;
    SceneEvent* item = reinterpret_cast<SceneEvent*>(self->pCurrHeadPos);
    SceneEvent* end = page->m_kItems + 32;

    if (!count) {
        return BSContainer::kContinue;
    }

    while (count--) {
        if (aFunctor(*item) == BSContainer::kStop) {
            return BSContainer::kStop;
        }
        ++item;
        if (item >= end) {
            page = page->m_pNext;
            if (!page) {
                continue;
            }
            item = reinterpret_cast<SceneEvent*>(page);
            end = (page->m_kItems + 32);
        }
    }

    return BSContainer::kContinue;
}
}   // namespace ns_BSTObjectArena_ForEach_lambda_8caff1fb

// @f4 0x140815380  bscore/BSTObjectArena.h:401
namespace ns_BSTObjectArena_ForEach_lambda_f37ef498 {
void BSCRC32_GenerateCRC(uint32_t& auiCRC, const void* apData, uint32_t auiSize, uint32_t auiSeed);

namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

struct SceneEventData {
    uint64_t unk00;
    uint64_t data[8];
    uint32_t hashOrId;
    uint32_t unk4C;
    uint64_t unk50;
};

struct SceneEventEntry {
    uint64_t key;
    uint64_t pad08;
    uint64_t data[8];
    uint32_t hashOrId;
    uint32_t pad54;
    uint64_t pad58;
};

struct SceneEventFunctor {
    uint32_t*& outHashes;
    int32_t& outIndex;

    BSContainer::ForEachResult operator()(const SceneEventEntry& entry) const {
        outHashes[outIndex++] = entry.hashOrId;
        BSCRC32_GenerateCRC(outHashes[outIndex++], entry.data, 0x40, 0);
        return BSContainer::kContinue;
    }
};

struct SceneEventArena {
    struct Page {
        SceneEventEntry items[32];
        Page* pNext;
    };

    uint64_t allocatorBase;
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    uint32_t Size;

    BSContainer::ForEachResult BSTObjectArena_ForEach_lambda_f37ef498(const SceneEventFunctor& aFunctor) const;
};

// src: PC_PDB_2019 0x140815380
BSContainer::ForEachResult SceneEventArena::BSTObjectArena_ForEach_lambda_f37ef498(const SceneEventFunctor& aFunctor) const {
    Page* pPage = pHead;
    const SceneEventEntry* pEntry = reinterpret_cast<const SceneEventEntry*>(pCurrHeadPos);
    const SceneEventEntry* pPageEnd = pPage->items + 32;
    uint32_t remaining = Size;

    while (remaining != 0) {
        --remaining;
        if (aFunctor(*pEntry) == BSContainer::kStop) {
            return BSContainer::kStop;
        }
        ++pEntry;
        if (pEntry >= pPageEnd) {
            pPage = pPage->pNext;
            if (pPage) {
                pEntry = pPage->items;
                pPageEnd = pPage->items + 32;
            }
        }
    }
    return BSContainer::kContinue;
}
}   // namespace ns_BSTObjectArena_ForEach_lambda_f37ef498

// @f4 0x140815450  bsanimation/BSAnimationGraphManager.h:157
namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_BGSSynchronizedAnimationManager {
// Under memory context 0x73 and the owner's lock: walks the owner's small
// array and hands each element whose object has the wanted exact type to the
// visitor, stopping once the visitor asks to stop.

extern __declspec(thread) uint32_t etMemContextS;
extern void* BShkbAnimationGraph_GraphTypeName;

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void** BShkbAnimationGraph_GetGraphTypeImpl(void* element);
int ChangeRegistrationForTransformDelta_operator_call(void* visitor, void* element);

struct ContextSave_BSAnimationGraphManager_ForEachAnimationGraph_BGSSynchronizedAnimationManager
{
    explicit ContextSave_BSAnimationGraphManager_ForEachAnimationGraph_BGSSynchronizedAnimationManager(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

struct LockGuard_BSAnimationGraphManager_ForEachAnimationGraph_BGSSynchronizedAnimationManager
{
    explicit LockGuard_BSAnimationGraphManager_ForEachAnimationGraph_BGSSynchronizedAnimationManager(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(lock, 0); }
    void Release()
    {
        if (lock)
        {
            lock->Unlock();
        }
    }
    BSSpinLock* lock;
};

struct BSAnimationGraphManager
{
    char pad00[0x40];
    uint32_t arrayFlags;   // 40: high bit set = elements stored inline
    void* spGraphA_ExtendedBuffer_Core_Buffer;       // 48: inline storage or heap pointer
    uint32_t spGraphA_iSize;    // 50
    char pad54[0xc8 - 0x54];
    BSSpinLock lock;       // c8
};

void BSAnimationGraphManager_ForEachAnimationGraph_BGSSynchronizedAnimationManager(BSAnimationGraphManager* owner, void** arFunctor)
{
    ContextSave_BSAnimationGraphManager_ForEachAnimationGraph_BGSSynchronizedAnimationManager save(0x73);
    LockGuard_BSAnimationGraphManager_ForEachAnimationGraph_BGSSynchronizedAnimationManager guard(&owner->lock);
    int result = 1;
    for (uint32_t i = 0; i < owner->spGraphA_iSize; ++i)
    {
        if (result != 1)
            break;
        void** data = (owner->arrayFlags & 0x80000000) ? (void**)&owner->spGraphA_ExtendedBuffer_Core_Buffer : (void**)owner->spGraphA_ExtendedBuffer_Core_Buffer;
        void** slot = &data[i];
        result = 1;
        if (*slot && *BShkbAnimationGraph_GetGraphTypeImpl(*slot) == BShkbAnimationGraph_GraphTypeName)
            result = ChangeRegistrationForTransformDelta_operator_call(*arFunctor, *slot);
    }
    guard.Release();
    save.Restore();
}
}   // namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_BGSSynchronizedAnimationManager

// @f4 0x140815570  shared/animation/IAnimationGraphManagerHolder.h:98
namespace ns_IAnimationGraphManagerHolder_ForEachAnimationGraph_AnimationSystemUtils {
// IAnimationGraphManagerHolder_ForEachAnimationGraph_AnimationSystemUtils: asks the object for a reference-counted result (its virtual function 4 fills a pointer); when it
// gives one, hands it with a_arg to BSAnimationGraphManager_ForEachAnimationGraph_BGSSynchronizedAnimationManager, then drops the reference (deleting the result at zero).
// src: reasoned (the shape of a smart pointer local; name unknown)

class BSAnimationGraphManager {
public:
    virtual ~BSAnimationGraphManager();

    volatile long refCount;  // 08
};

void BSAnimationGraphManager_ForEachAnimationGraph_BGSSynchronizedAnimationManager(BSAnimationGraphManager* a_result, void* a_arg);

class IAnimationGraphManagerHolder {
public:
    virtual void Unk00();
    virtual void NotifyAnimationGraphImpl();
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl();
    virtual bool GetAnimationGraphManagerImpl(BSAnimationGraphManager** a_result);  // 20

    void IAnimationGraphManagerHolder_ForEachAnimationGraph_AnimationSystemUtils(void* a_arg);
};

void IAnimationGraphManagerHolder::IAnimationGraphManagerHolder_ForEachAnimationGraph_AnimationSystemUtils(void* arFunctor)
{
    BSAnimationGraphManager* spmanager = 0;
    if (GetAnimationGraphManagerImpl(&spmanager)) {
        BSAnimationGraphManager_ForEachAnimationGraph_BGSSynchronizedAnimationManager(spmanager, arFunctor);
    }
    BSAnimationGraphManager* held = spmanager;
    if (held && _InterlockedDecrement(&held->refCount) == 0) {
        delete held;
    }
}
}   // namespace ns_IAnimationGraphManagerHolder_ForEachAnimationGraph_AnimationSystemUtils

// @f4 0x1408155c0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BGSSynchronizedAnimationManager {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_BGSSynchronizedAnimationManager(TableHeader* table, TableEntry* apTable, uint32_t auiHashValue, const uint32_t* aKey, void** aValue)
{
	TableEntry* found = NULL;
	if (apTable)
	{
		TableEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *aKey)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*aValue = found->value;
	return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSSynchronizedAnimationManager

// @f4 0x140815630  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_SubgraphIdentifier_SyncData_BGSSynchronizedAnimationManager {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_SubgraphIdentifier_SyncData_BGSSynchronizedAnimationManager(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_SubgraphIdentifier_SyncData_BGSSynchronizedAnimationManager(Node* apTable, uint32_t auiHashValue, const uint64_t* aKey, uint64_t* aValue) {
    Node* found = 0;
    if (apTable) {
        Node* nd = &apTable[(capacity - 1) & auiHashValue];
        if (nd && nd->next) {
            do {
                if (nd->key == *aKey) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *aValue = found->val;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_SubgraphIdentifier_SyncData_BGSSynchronizedAnimationManager

// @f4 0x1408156a0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_SubgraphIdentifier_SyncData_NoOpPreviousValueFunctor {

struct HashTableHeader
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool BSTScatterTableKernel_GetAt_SubgraphIdentifier_SyncData_NoOpPreviousValueFunctor(HashTableHeader* table, HashEntry* apTable, unsigned int auiHashValue, const unsigned long long* aKey)
{
    HashEntry* found = 0;
    if (apTable) {
        HashEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_SubgraphIdentifier_SyncData_NoOpPreviousValueFunctor

// @f4 0x140815710  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BGSSynchronizedAnimationManager_2 {
struct HashNode {
    uint64_t key;
    uint64_t unk08;
    HashNode* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t bucketMask;
    uint64_t m_next;
    HashNode* end;
    uint64_t unk18;
    HashNode* buckets;
};

void BGSSynchronizedAnimationManager_SceneEventData_operator_assign(void* out, uint64_t value);

bool BSTScatterTableKernel_GetAt_BGSSynchronizedAnimationManager_2(HashTable* table, HashNode* apTable, uint32_t auiHashValue, uint64_t* aKey, void* aValue)
{
    HashNode* found = nullptr;
    if (apTable != nullptr)
    {
        uint64_t index = (uint64_t)(table->bucketMask - 1) & auiHashValue;
        HashNode* node = &apTable[index];
        if (node != nullptr && node->next != nullptr)
        {
            do
            {
                if (node->key == *aKey)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != nullptr && node != table->end);
        }
    }

    bool any = found != nullptr;
    if (any)
        BGSSynchronizedAnimationManager_SceneEventData_operator_assign(aValue, found->unk08);
    return any;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSSynchronizedAnimationManager_2

// @f4 0x140815780  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BSTransformDeltaEvent_ArrayEqualFunctor {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_BSTransformDeltaEvent_ArrayEqualFunctor(const PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSTransformDeltaEvent_ArrayEqualFunctor

// @f4 0x1408157e0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_BSTransformDeltaEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_BSTEventSink_BSTransformDeltaEvent(const PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSTEventSink_BSTransformDeltaEvent

// @f4 0x140815840  bscore/bstarrayalg.h:305
struct KeyArrayStorage
{
    const int32_t* entries;
    uint32_t capacity;
};

struct KeyCollection
{
    const void* vtable;
    KeyArrayStorage storage;
    uint32_t count;
};

bool IsInArray_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_ArrayEqualFunctor_BSScrapArrayAllocator(const KeyCollection* collection, const int32_t& key)
{
    const uint32_t count = collection->count;
    int32_t foundIndex = -1;
    uint32_t index = 0;
    if (count)
    {
        size_t offset = 0;
        do
        {
            if (foundIndex != -1)
                break;
            const uint8_t* entries = reinterpret_cast<const uint8_t*>(collection->storage.entries);
            if (*reinterpret_cast<const int32_t*>(entries + offset) == key)
                foundIndex = static_cast<int32_t>(index);
            ++index;
            offset += sizeof(key);
        } while (index < count);
    }

    return foundIndex != -1;
}

// @f4 0x1408158a0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSScrapArrayAllocator {
struct SearchArray
{
    uint8_t unknown000[0x8];
    uint32_t* entries;
    uint8_t unknown010[0x8];
    uint32_t count;
};

struct SearchValue
{
    uint32_t value;
};

bool IsInArray_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSScrapArrayAllocator(SearchArray* arArray, SearchValue* arValue)
{
    uint32_t count = arArray->count;
    int found = -1;
    for (uint32_t i = 0; i < count && found == -1; ++i)
    {
        if (arArray->entries[i] == arValue->value)
            found = (int)i;
    }
    return found != -1;
}
}   // namespace ns_IsInArray_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSScrapArrayAllocator

// @f4 0x140815900  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_uint_SyncData {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_uint_SyncData(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                aFunctor(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (abFreeMemory) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_uint_SyncData

// @f4 0x1408159c0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_SubgraphIdentifier_SyncData {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_SubgraphIdentifier_SyncData(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                aFunctor(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (abFreeMemory) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_SubgraphIdentifier_SyncData

// @f4 0x140815a80  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BGSSynchronizedAnimationManager {

struct HashEntry
{
    FixedString key;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t growth;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    HashEntry* sentinel;
    void* allocator;
    HashEntry* entries;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSFixedString_dtor(FixedString* key);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

typedef void (*EntryCleanup)(const FixedString& key, void* value);

void BSTScatterTableBase_KillTable_BGSSynchronizedAnimationManager(HashTable* table, EntryCleanup aFunctor, bool abFreeMemory)
{
    HashEntry* entry = table->entries;
    if (entry)
    {
        uint32_t remaining = table->capacity;
        while (remaining != 0)
        {
            --remaining;
            if (entry->next)
            {
                aFunctor(entry->key, entry->value);
                entry->next = 0;
                BSFixedString_dtor(&entry->key);
            }
            ++entry;
        }
        if (abFreeMemory)
        {
            HashEntry* allocation = table->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, allocation, false);
            table->capacity = 0;
            table->entries = 0;
        }
    }
    else
    {
        table->capacity = 0;
    }
    table->freeCount = table->capacity;
    table->nextFree = table->capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BGSSynchronizedAnimationManager

// @f4 0x140815b40  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_SyncData_BSContainer {
struct BucketEntry;
struct SyncData;

void BSTScatterTableBase_dtor_BGSSynchronizedAnimationManager(HashTable*);
void BSTObjectArena_Clear_BSFixedString(SyncData*, uint8_t);
void MemoryManager_Deallocate(void* global, void* block, int mode);
void MemoryManager_UpdateInitState(void* global, void* flag);

extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

struct BucketTable {
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    BucketEntry* entries;
};

struct BucketEntry {
    uint64_t unk00;
    SyncData* object;
    int64_t unk10;
};

struct SyncData {
    uint64_t EventToSceneDataM_pHead;
    uint64_t EventToSceneDataM_ppTail;
    uint64_t EventToSceneDataM_pCurr;
    uint64_t EventToSceneDataM_pAvail;
    uint64_t EventToSceneDataM_pCurrAddPos;
    uint64_t EventToSceneDataM_pCurrHeadPos;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
};

int BSTScatterTableBase_KillTable_SyncData_BSContainer(BucketTable* self, void* aFunctor, bool abFreeMemory)
{
    BucketEntry* entry = self->entries;
    if (entry != nullptr)
    {
        uint32_t remaining = self->count;
        while (remaining--)
        {
            if (entry->unk10 != 0)
            {
                SyncData* object = entry->object;
                if (object != nullptr)
                {
                    BSTScatterTableBase_dtor_BGSSynchronizedAnimationManager((HashTable*)&object->unk40);
                    BSTObjectArena_Clear_BSFixedString(object, 1);
                    if (MemoryManager_Instance_uiinitFence != 2)
                    {
                        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    }
                    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
                }
                entry->unk10 = 0;
            }
            ++entry;
        }
        if (abFreeMemory)
        {
            BucketEntry* released = self->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, released, 0);
            self->count = 0;
            self->entries = nullptr;
        }
    }
    else
    {
        self->count = 0;
    }
    self->unk08 = self->count;
    self->unk0c = self->count;
    return self->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_SyncData_BSContainer

// @f4 0x140815c50  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_SyncData_NoOpPreviousValueFunctor {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_uint_SyncData(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_SyncData_NoOpPreviousValueFunctor(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const uintptr_t* aValue)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, aKey, aValue);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, aKey);
            if (found) {
                found->value = *aValue;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_uint_SyncData(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, aKey, aValue);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, aKey, aValue);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_SyncData_NoOpPreviousValueFunctor

// @f4 0x140815dc0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_SubgraphIdentifier_SyncData_NoOpPreviousValueFunctor {
struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_SubgraphIdentifier_SyncData(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_SubgraphIdentifier_SyncData_NoOpPreviousValueFunctor(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_SubgraphIdentifier_SyncData_NoOpPreviousValueFunctor(
    ScatterTableEntry* entries,
    uint32_t           auiHashValue,
    const uint64_t*    aKey,
    const uint64_t*    aValue) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_SubgraphIdentifier_SyncData(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_SubgraphIdentifier_SyncData_NoOpPreviousValueFunctor

// @f4 0x140815f30  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BGSSynchronizedAnimationManager {
typedef void* PtrT;
extern "C" {
void BSFixedString_ctor_2(FixedStr* dst, const FixedStr* src);
void BGSSynchronizedAnimationManager_SceneEventData_operator_assign(void* dst, const void* src);
}
struct ScatterEntry;
struct ScatterTable;

extern "C" {
void BSTScatterTableKernel_ConstructEntry_BGSSynchronizedAnimationManager(ScatterEntry* dst, ScatterEntry* next, const FixedStr* key, const PtrT* value);
}
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BGSSynchronizedAnimationManager(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, const void* key, uint32_t seed);

struct ScatterEntry {
    FixedStr key;
    PtrT value;
    ScatterEntry* next;

    __forceinline ScatterEntry(ScatterEntry* nextEntry, const FixedStr& newKey, const PtrT& newValue) {
        BSFixedString_ctor_2(&key, &newKey); value = (void*)&newValue; next = nextEntry;
    }
};

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool SetAt(ScatterEntry* entries, uint32_t hash, const FixedStr* key, const PtrT* value);
};

// src: PC_PDB_2019 0x140815f30
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, const FixedStr* aKey, const PtrT* aValue) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(sentinel, *aKey, *aValue);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key.pData == aKey->pData) {
                    BGSSynchronizedAnimationManager_SceneEventData_operator_assign(cur->value, aValue);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSSynchronizedAnimationManager(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key.pData, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_BGSSynchronizedAnimationManager(freeEntry, entry->next, aKey, aValue);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_BGSSynchronizedAnimationManager(entry, sentinel, aKey, aValue);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSSynchronizedAnimationManager

// @f4 0x1408160a0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_uint_SyncData_BSTScatterTableKernel {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_SyncData_NoOpPreviousValueFunctor(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_uint_SyncData(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_uint_SyncData_BSTScatterTableKernel(Object* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_SyncData_NoOpPreviousValueFunctor(object, object->field_20, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_uint_SyncData(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_SyncData_BSTScatterTableKernel

// @f4 0x140816130  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_SubgraphIdentifier_SyncData_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_SubgraphIdentifier_SyncData(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_SubgraphIdentifier_SyncData_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_SubgraphIdentifier_SyncData_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_SubgraphIdentifier_SyncData_NoOpPreviousValueFunctor(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_SubgraphIdentifier_SyncData(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_SubgraphIdentifier_SyncData_BSTScatterTableKernel

// @f4 0x1408161c0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BGSSynchronizedAnimationManager {
void BSTScatterTableBase_Rehash_BGSSynchronizedAnimationManager(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BGSSynchronizedAnimationManager(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BGSSynchronizedAnimationManager(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSSynchronizedAnimationManager(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_BGSSynchronizedAnimationManager(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSSynchronizedAnimationManager

// @f4 0x140816250  bsanimation/BSAnimationGraphManager.h:183
namespace ns_BSAnimationGraphManager_VisitActiveGraph_GetAnimTimeFunctor {
// The interlocked intrinsics take a pointer to a volatile long.
typedef volatile long InterlockedLong;

extern __declspec(thread) uint32_t etMemContextS;

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spinCount) throw();
void** BShkbAnimationGraph_GetGraphTypeImpl(void* entry) throw();
void GetAnimTimeFunctor_operator_call(void* target, void* entry) throw();

extern void* BShkbAnimationGraph_GraphTypeName;

struct BSAutoLock {
    BSAutoLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            if (count - 1 == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((InterlockedLong*)&lock->lockCount, 0, count);
            } else {
                _InterlockedDecrement((InterlockedLong*)&lock->lockCount);
            }
        }
    }
    BSSpinLock* lock;
};

// Sets the thread's current context id for the lifetime of the scope.
struct ScopedThreadContext {
    ScopedThreadContext(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedThreadContext() { etMemContextS = saved; }
    uint32_t saved;
};

// A one-slot small array of entry pointers (inline storage while the top capacity bit is set).
struct EntrySmallArray {
    uint32_t capacity;
    union {
        void** heapData;
        void* localData[1];
    };
    BSTArrayBase count;

    void** GetData() { return (capacity & 0x80000000) ? localData : heapData; }
};

struct EntryQueue {
    char pad00[0x40];
    EntrySmallArray entries;
    char pad58[0xc8 - 0x58];
    BSSpinLock lock;
    char padD0[0x8];
    uint32_t currentIndex;
};

// src: reasoned name (passes the current queue entry to the target when it is of the expected type)
void ProcessCurrentEntry(EntryQueue* queue, void** arFunctorC)
{
    ScopedThreadContext context(0x73);
    BSAutoLock guard(&queue->lock);
    uint32_t index = queue->currentIndex;
    if (index < queue->entries.count.size) {
        void** slot = &queue->entries.GetData()[index];
        if (*slot && *BShkbAnimationGraph_GetGraphTypeImpl(*slot) == BShkbAnimationGraph_GraphTypeName)
            GetAnimTimeFunctor_operator_call(*arFunctorC, *slot);
    }
}
}   // namespace ns_BSAnimationGraphManager_VisitActiveGraph_GetAnimTimeFunctor

// @f4 0x140816370  bscore/BSTArray.inl:102
namespace ns_BSTArray_BSTEventSource_BSTransformDeltaEvent_BSTArrayHeapAllocator_ctor_BGSSynchronizedAnimationManager {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayHeapAllocator::BSTArrayHeapAllocator, BSTArrayBase::BSTArrayBase and BSTArrayBase::InitialReserve.
// src: f4decomp_symbols.json
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw();
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown_Functor& functor, uint32_t count, uint32_t itemSize);

template <class Event>
class BSTEventSource;

class BSTransformDeltaEvent;

// A BSTArray<BSTEventSource<BSTransformDeltaEvent>*> on the heap allocator.  src: PC_PDB_2019 0x140816370
class Unknown {
public:
    // The copy constructor.  src: PC_PDB_2019 0x140816370
    Unknown* BSTArray_BSTEventSource_BSTransformDeltaEvent_BSTArrayHeapAllocator_ctor_BGSSynchronizedAnimationManager(const Unknown& aCopy);

    BSTEventSource<BSTransformDeltaEvent>* const* begin() const
    {
        BSTEventSource<BSTransformDeltaEvent>* const* first = nullptr;
        if (base.size) {
            first = static_cast<BSTEventSource<BSTransformDeltaEvent>* const*>(allocator.data);
        }
        return first;
    }
    BSTEventSource<BSTransformDeltaEvent>* const* end() const
    {
        BSTEventSource<BSTransformDeltaEvent>* const* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<BSTEventSource<BSTransformDeltaEvent>* const*>(allocator.data) + base.size;
        }
        return last;
    }

    void InitialReserve(uint32_t count)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        BSTArrayBase_InitialReserve(&base, functor, count, sizeof(BSTEventSource<BSTransformDeltaEvent>*));
    }

    void Add(BSTEventSource<BSTransformDeltaEvent>* const& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(BSTEventSource<BSTransformDeltaEvent>*));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<BSTEventSource<BSTransformDeltaEvent>**>(allocator.data) + index) BSTEventSource<BSTransformDeltaEvent>*(item);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Unknown* Unknown::BSTArray_BSTEventSource_BSTransformDeltaEvent_BSTArrayHeapAllocator_ctor_BGSSynchronizedAnimationManager(const Unknown& aCopy)
{
    BSTArrayHeapAllocator_ctor(&allocator);
    BSTArrayBase_ctor(&base);
    InitialReserve(aCopy.base.size);
    BSTEventSource<BSTransformDeltaEvent>* const* item = aCopy.begin();
    BSTEventSource<BSTransformDeltaEvent>* const* last = aCopy.end();
    for (; item != last; ++item) {
        Add(*item);
    }
    return this;
}
}   // namespace ns_BSTArray_BSTEventSource_BSTransformDeltaEvent_BSTArrayHeapAllocator_ctor_BGSSynchronizedAnimationManager

// @f4 0x140816460  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSource_BSTransformDeltaEvent_BSTArrayHeapAllocator_ctor_BGSSynchronizedAnimationManager_2 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSource_BSTransformDeltaEvent_BSTArrayHeapAllocator_ctor_BGSSynchronizedAnimationManager_2(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSource_BSTransformDeltaEvent_BSTArrayHeapAllocator_ctor_BGSSynchronizedAnimationManager_2

// @f4 0x140816480  bscore/BSTArray.inl:56
namespace ns_BSTArray_CharacterData_BSTAlignedHeapArrayAllocator_16_Allocator_ctor {
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern const void* const BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable[];
extern void BSTAlignedHeapArrayAllocatorBase_ctor(void*);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeAlignedArrayFor150ByteEntries(uint8_t* fields, uint32_t aiReserveSize) {
    BSTAlignedHeapArrayAllocatorBase_ctor(fields);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    BSTArrayBase_ctor(entries);
    const void* callback[] = {BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable, fields};
    BSTArrayBase_InitialReserve(entries, callback, aiReserveSize, 0x150);
    return fields;
}
}   // namespace ns_BSTArray_CharacterData_BSTAlignedHeapArrayAllocator_16_Allocator_ctor

// @f4 0x1408164e0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_TESObjectREFR_8 {
void BSTArrayBase_ctor(void*);

void* BSTArray_ctor_TESObjectREFR_8(void* apArg1)
{
    *(int*)apArg1 = 0x80000000;
    BSTArrayBase_ctor((char*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace ns_BSTArray_ctor_TESObjectREFR_8

// @f4 0x140816510  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BGSSynchronizedAnimationInstance {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BGSSynchronizedAnimationInstance(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BGSSynchronizedAnimationInstance

// @f4 0x1408166d0  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_ctor_SubgraphIdentifier_BGSSynchronizedAnimationManager {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_SubgraphIdentifier_BGSSynchronizedAnimationManager(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_ctor_SubgraphIdentifier_BGSSynchronizedAnimationManager

// @f4 0x140816730  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_ctor_BGSSynchronizedAnimationManager_SceneEventData {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_BGSSynchronizedAnimationManager_SceneEventData(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_ctor_BGSSynchronizedAnimationManager_SceneEventData

// @f4 0x140816770  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_CharacterData_BSTObjectArenaScrapAlignAlloc_16_32_ctor {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_CharacterData_BSTObjectArenaScrapAlignAlloc_16_32_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_CharacterData_BSTObjectArenaScrapAlignAlloc_16_32_ctor

// @f4 0x1408168c0  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_ctor_BGSSynchronizedAnimationManager {
// src: reasoned name. A BSFixedString followed by a pointer-sized value.
struct NamedValuePair {
    void* name;   // 00  BSFixedString handle
    void* value;  // 08
};

void BSFixedString_ctor_2(NamedValuePair* string, const char* text);  // BSFixedString's constructor from text

// src: reasoned name (one instance of a pair constructor, written out as a free function). Makes the name from
// the text, stores the value and returns the pair.
NamedValuePair* BSTScatterTableDefaultKVStorage_ctor_BGSSynchronizedAnimationManager(NamedValuePair* pair, const char* aKey, void* aValue)
{
    BSFixedString_ctor_2(pair, aKey);
    pair->value = aValue;
    return pair;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_BGSSynchronizedAnimationManager

// @f4 0x140816930  bscore/BSTScatterTable.h:70
namespace ns_BSTScatterTableEntry_ctor_BGSSynchronizedAnimationManager {
// src: reasoned name. A name and two pointer-sized values.
struct NamedPair930 {
    void* name;    // 00
    void* first;   // 08
    void* second;  // 10
};

void BSFixedString_ctor_2(void* name, const void* source);  // builds the name

// src: reasoned name (a constructor, written out). Builds the name from the source and keeps the two values;
// returns the object.
NamedPair930* BSTScatterTableEntry_ctor_BGSSynchronizedAnimationManager(NamedPair930* object, void* apNext, const void* aKey, void* aValue)
{
    BSFixedString_ctor_2(&object->name, aKey);
    object->first = aValue;
    object->second = apNext;
    return object;
}
}   // namespace ns_BSTScatterTableEntry_ctor_BGSSynchronizedAnimationManager

// @f4 0x140816ae0  bscore/BSTSmallArray.inl:129
namespace ns_BSTSmallArray_ctor_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_2 {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_ctor_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_2(void* apArg1)
{
    *(int*)apArg1 = 0x80000000;
    BSTArrayBase_ctor((char*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace ns_BSTSmallArray_ctor_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_2

// @f4 0x140816b40  bscore/bsttuple.h:35
namespace ns_BSTTuple_ctor_BGSSynchronizedAnimationManager {
class BSFixedString {
public:
    BSFixedString(const BSFixedString&);
    void* data;
};

// Four aligned rows. The last component is forced to 1, then the source row overwrites it.
// src: reasoned from the movaps copy and the 1.0f store.
struct __declspec(align(16)) Rows {
    __m128 row0;
    __m128 row1;
    __m128 row2;
    __m128 row3;
    Rows(const Rows& other);
};

Rows::Rows(const Rows& other) {
    _mm_store_ps(&row0.m128_f32[0], _mm_load_ps(&other.row0.m128_f32[0]));
    _mm_store_ps(&row1.m128_f32[0], _mm_load_ps(&other.row1.m128_f32[0]));
    _mm_store_ps(&row2.m128_f32[0], _mm_load_ps(&other.row2.m128_f32[0]));
    row3.m128_f32[3] = 1.0f;
    _mm_store_ps(&row3.m128_f32[0], _mm_load_ps(&other.row3.m128_f32[0]));
}

// Copies a keyed transform and its name. src: reasoned from the movaps copy and the string constructor.
struct __declspec(align(16)) KeyedTransform {
    uint64_t key;
    Rows rows;
    float extra;
    BSFixedString name;
    KeyedTransform(const KeyedTransform& other);
};

KeyedTransform::KeyedTransform(const KeyedTransform& amOtherPair)
    : key(amOtherPair.key), rows(amOtherPair.rows), extra(amOtherPair.extra), name(amOtherPair.name) {}
}   // namespace ns_BSTTuple_ctor_BGSSynchronizedAnimationManager

// @f4 0x140816ba0  bscore/bsttuple.h:30
namespace ns_BSTTuple_ctor_BGSSynchronizedAnimationManager_2 {
class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const BSFixedString&);
    ~BSFixedString();

private:
    const char* data;
};

class NiMatrix3
{
public:
    NiMatrix3(const NiMatrix3& other)
    {
        _mm_store_ps(rows[0].m128_f32, _mm_load_ps(other.rows[0].m128_f32));
        _mm_store_ps(rows[1].m128_f32, _mm_load_ps(other.rows[1].m128_f32));
        _mm_store_ps(rows[2].m128_f32, _mm_load_ps(other.rows[2].m128_f32));
    }

    __m128 rows[3];
};

class NiTransform
{
public:
    NiTransform(const NiTransform& other) : rotation(other.rotation), scale(1.0f)
    {
        // Translation and scale share the last SIMD lane group.
        _mm_store_ps(&translation.x, _mm_load_ps(&other.translation.x));
    }

    NiMatrix3 rotation;
    NiPoint3 translation;
    float scale;
};

class BGSSynchronizedAnimationManager
{
public:
    struct SceneEventData
    {
        SceneEventData(const SceneEventData& other)
            : transform(other.transform), eventFlags(other.eventFlags), eventName(other.eventName)
        {}

        NiTransform transform;
        unsigned int eventFlags;
        BSFixedString eventName;
    };
};


template <class First, class Second>
struct BSTTuple
{
    BSTTuple(const First&, const Second&);

    First first;
    Second second;
};

// src: PDB 1.10.155
template <>
BSTTuple<SubgraphIdentifier, BGSSynchronizedAnimationManager::SceneEventData>::BSTTuple(
    const SubgraphIdentifier& key, const BGSSynchronizedAnimationManager::SceneEventData& value)
    : first(key), second(value)
{}
}   // namespace ns_BSTTuple_ctor_BGSSynchronizedAnimationManager_2

// @f4 0x140816c00  bscore/bsttuple.h:35
namespace ns_BSTTuple_ctor_BGSSynchronizedAnimationManager_3 {

struct Transform {
    uint64_t unk00;
    uint64_t unk08;
    __m128 row0;
    __m128 row1;
    __m128 row2;
    __m128 row3;
    uint32_t unk50;
    uint32_t unk54;
    BSFixedString name;
};

void BSFixedString_ctor_3(Transform* destination, const Transform* source);
extern "C" void BSFixedString_ctor_2(BSFixedString* destination, const BSFixedString* source);

Transform* BSTTuple_ctor_BGSSynchronizedAnimationManager(Transform* destination, const Transform* amOtherPair)
{
    BSFixedString_ctor_3(destination, amOtherPair);
    _mm_store_ps(destination->row0.m128_f32, _mm_load_ps(amOtherPair->row0.m128_f32));
    _mm_store_ps(destination->row1.m128_f32, _mm_load_ps(amOtherPair->row1.m128_f32));
    _mm_store_ps(destination->row2.m128_f32, _mm_load_ps(amOtherPair->row2.m128_f32));
    destination->row3.m128_f32[3] = 1.0f;
    _mm_store_ps(destination->row3.m128_f32, _mm_load_ps(amOtherPair->row3.m128_f32));
    destination->unk50 = amOtherPair->unk50;
    BSFixedString_ctor_2(&destination->name, &amOtherPair->name);
    return destination;
}
}   // namespace ns_BSTTuple_ctor_BGSSynchronizedAnimationManager_3

// @f4 0x140816c60  bscore/bsttuple.h:31
namespace ns_BSTTuple_ctor_BGSSynchronizedAnimationManager_4 {

struct Transform {
    uint64_t unk00;
    uint64_t unk08;
    __m128 row0;
    __m128 row1;
    __m128 row2;
    __m128 row3;
    uint32_t unk50;
    uint32_t unk54;
    BSFixedString name;
};

void BSFixedString_ctor_2(Transform* destination, const Transform* source);
extern "C" void BSFixedString_ctor_2(BSFixedString* destination, const BSFixedString* source);

Transform* BSTTuple_ctor_BGSSynchronizedAnimationManager(Transform* destination, const Transform* arOtherPair)
{
    BSFixedString_ctor_2(destination, arOtherPair);
    _mm_store_ps(destination->row0.m128_f32, _mm_load_ps(arOtherPair->row0.m128_f32));
    _mm_store_ps(destination->row1.m128_f32, _mm_load_ps(arOtherPair->row1.m128_f32));
    _mm_store_ps(destination->row2.m128_f32, _mm_load_ps(arOtherPair->row2.m128_f32));
    destination->row3.m128_f32[3] = 1.0f;
    _mm_store_ps(destination->row3.m128_f32, _mm_load_ps(arOtherPair->row3.m128_f32));
    destination->unk50 = arOtherPair->unk50;
    BSFixedString_ctor_2(&destination->name, &arOtherPair->name);
    return destination;
}
}   // namespace ns_BSTTuple_ctor_BGSSynchronizedAnimationManager_4

// @f4 0x140816cc0  bscore/bsttuple.h:30
namespace ns_BSTTuple_ctor_BGSSynchronizedAnimationManager_5 {
extern "C" void BSFixedString_ctor_2(void* dst, void* src);

struct Cls {
    uint8_t unk00[0x10];
    uint8_t m10[0x10];
    uint8_t m20[0x10];
    uint8_t m30[0x10];
    uint8_t m40[0x10];
    float f50;
    uint8_t unk54[4];
    uint8_t m58[0x48];
};

extern "C" Cls* BSTTuple_ctor_BGSSynchronizedAnimationManager_2(Cls* self, void* arFirst, uint8_t* arSecond)
{
    BSFixedString_ctor_2(self, arFirst);
    __m128 x0 = _mm_load_ps(reinterpret_cast<const float*>(arSecond));
    _mm_store_ps(reinterpret_cast<float*>(self->m10), x0);
    __m128 x1 = _mm_load_ps(reinterpret_cast<const float*>(arSecond + 0x10));
    _mm_store_ps(reinterpret_cast<float*>(self->m20), x1);
    __m128 x2 = _mm_load_ps(reinterpret_cast<const float*>(arSecond + 0x20));
    _mm_store_ps(reinterpret_cast<float*>(self->m30), x2);
    *reinterpret_cast<uint32_t*>(self->unk00 + 0x4c) = 0x3f800000U;
    __m128 x3 = _mm_load_ps(reinterpret_cast<const float*>(arSecond + 0x30));
    _mm_store_ps(reinterpret_cast<float*>(self->m40), x3);
    self->f50 = *reinterpret_cast<float*>(arSecond + 0x40);
    BSFixedString_ctor_2(self->m58, arSecond + 0x48);
    return self;
}
}   // namespace ns_BSTTuple_ctor_BGSSynchronizedAnimationManager_5

// @f4 0x140816d50
namespace ns_CharacterData_ctor_BGSSynchronizedAnimationManager_2 {
// src: PC_PDB_2019 0x140816d50
// CharacterData::CharacterData(CharacterData const&) - Shared/Animation/BGSSynchronizedAnimationManager.cpp

class BSFixedString {
public:
    BSFixedString(const BSFixedString& rhs);
    const char* m_data;
};


template <class T, class Allocator>
class BSTArray {
public:
    BSTArray(const BSTArray& rhs);
    void* m_data;
    uint32_t m_capacity;
    uint32_t m_padA;
    uint32_t m_size;
    uint32_t m_padB;
};

struct NiTransform {
    __m128 m_row0;
    __m128 m_row1;
    __m128 m_row2;
    float m_x;
    float m_y;
    float m_z;
    float m_fScale;

    NiTransform(const NiTransform& o) {
        _mm_store_ps(reinterpret_cast<float*>(&m_row0), _mm_load_ps(reinterpret_cast<const float*>(&o.m_row0)));
        _mm_store_ps(reinterpret_cast<float*>(&m_row1), _mm_load_ps(reinterpret_cast<const float*>(&o.m_row1)));
        _mm_store_ps(reinterpret_cast<float*>(&m_row2), _mm_load_ps(reinterpret_cast<const float*>(&o.m_row2)));
        m_fScale = 1.0f;
        _mm_store_ps(&m_x, _mm_load_ps(&o.m_x));
    }
    NiTransform() {}
};

struct CharacterData {
    NiTransform InitialMarkMS;
    NiTransform CurrentOffsetMS;
    NiTransform CurrentTransWS;
    NiTransform UpdateDelta;
    BSFixedString sEventName;
    uint32_t hRefr;
    uint32_t m_pad0;
    BSTArray<BSTEventSource<BSTransformDeltaEvent>*, BSTArrayHeapAllocator> DeltaTransformSourceA;
    BSFixedString AnimationName;
    float LastFrameZTranslation;
    float LastFrameZDelta;
    uint32_t uiStoredCollisionGroup;
    int CharacterStateType;
    bool bMarkComputed;
    bool bLead;
    bool bAddedToScene;
    bool bRemovedEarly;
    bool bFlaggedForEarlyRemoval;
    bool bForcedTo3rdPerson;

    CharacterData(const CharacterData& that);
};

CharacterData::CharacterData(const CharacterData& that)
  : InitialMarkMS(that.InitialMarkMS),
    CurrentOffsetMS(that.CurrentOffsetMS),
    CurrentTransWS(that.CurrentTransWS),
    UpdateDelta(that.UpdateDelta),
    sEventName(that.sEventName),
    hRefr(that.hRefr),
    DeltaTransformSourceA(that.DeltaTransformSourceA),
    AnimationName(that.AnimationName),
    LastFrameZTranslation(that.LastFrameZTranslation),
    LastFrameZDelta(that.LastFrameZDelta),
    uiStoredCollisionGroup(that.uiStoredCollisionGroup),
    CharacterStateType(that.CharacterStateType),
    bMarkComputed(that.bMarkComputed),
    bLead(that.bLead),
    bAddedToScene(that.bAddedToScene),
    bRemovedEarly(that.bRemovedEarly),
    bFlaggedForEarlyRemoval(that.bFlaggedForEarlyRemoval),
    bForcedTo3rdPerson(that.bForcedTo3rdPerson)
{
}
}   // namespace ns_CharacterData_ctor_BGSSynchronizedAnimationManager_2

// @f4 0x1408170b0
namespace ns_BGSSynchronizedAnimationManager_SceneEventData_ctor_2 {
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& other) throw();
    const char* pData;
};

struct SceneEventData
{
    __m128 a;                               // 0x00
    __m128 b;                               // 0x10
    __m128 c;                               // 0x20
    __m128 d;                               // 0x30
    uint32_t e;                             // 0x40
    BSFixedString name;       // 0x48
};

SceneEventData* BSFixedString_ctor_2(BSFixedString* self, const BSFixedString* src);

SceneEventData* BGSSynchronizedAnimationManager_SceneEventData_ctor(SceneEventData* self, const SceneEventData* o)
{
    _mm_store_ps((float*)&self->a, _mm_load_ps((float*)&o->a));
    _mm_store_ps((float*)&self->b, _mm_load_ps((float*)&o->b));
    _mm_store_ps((float*)&self->c, _mm_load_ps((float*)&o->c));
    ((float*)&self->d)[3] = 1.0f;
    _mm_store_ps((float*)&self->d, _mm_load_ps((float*)&o->d));
    self->e = o->e; BSFixedString_ctor_2(&self->name,&o->name); return self;
}
}   // namespace ns_BGSSynchronizedAnimationManager_SceneEventData_ctor_2

// @f4 0x140817100  shared/animation/BGSSynchronizedAnimationManager.cpp:187
namespace ns_SyncData_ctor {

class BGSSynchronizedAnimationManager
{
public:
    struct SceneEventData;
};

template <class T1, class T2>
struct BSTTuple;

template <unsigned int ALIGN>
struct BSTObjectArenaHeapAlignAlloc
{
};

template <unsigned int ALIGN>
struct BSTObjectArenaScrapAlignAlloc
{
    void* pAllocator;
};

template <class T, class Alloc, unsigned int PAGE>
class BSTObjectArena : public Alloc
{
public:
    struct Page;

    BSTObjectArena() : pHead(0), ppTail(&pHead), pCurr(0), pAvail(0), pCurrAddPos(0), pCurrHeadPos(0), Size(0) {}

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

struct Sentinel;
extern Sentinel BSTScatterTableKernel_deadbeef_BGSSynchronizedAnimationManager;   // deadbeef (scatter-table end-of-list sentinel)

// BSTHashMap<BSFixedString,SceneEventData&,BSTDefaultScatterTable>
#pragma pack(push, 4)
struct HashMap
{
    HashMap() : uiSize(0), uiFreeCount(0), uiFreeOffset(0), pSentinel(&BSTScatterTableKernel_deadbeef_BGSSynchronizedAnimationManager), pTable(0) {}

    char pad00[0x0c];
    unsigned int uiSize;                // 0x0c
    unsigned int uiFreeCount;           // 0x10
    unsigned int uiFreeOffset;          // 0x14
    Sentinel* pSentinel;      // 0x18
    char pad20[8];
    void* pTable;                       // 0x28
};
#pragma pack(pop)

typedef BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData> SceneTuple;
typedef BSTObjectArena<SceneTuple, BSTObjectArenaScrapAlignAlloc<16>, 32> ScrapArena;
typedef BSTObjectArena<SceneTuple, BSTObjectArenaHeapAlignAlloc<16>, 32> HeapArena;

class SyncData;

// stand-ins for the two [this] lambdas passed to BSTObjectArena::ForEach (callees bound by address)
struct AddEntryFn { SyncData* pThis; };
struct BuildLookupFn { SyncData* pThis; };

void BSTObjectArena_ForEach_lambda_8caff1fb(const ScrapArena* arena, AddEntryFn* fn);
void BSTObjectArena_ForEach_BSTObjectArenaHeapAlignAlloc(HeapArena* arena, BuildLookupFn* fn);

class SyncData
{
public:
    SyncData(const ScrapArena& arEventToSceneDataM);

    HeapArena EventToSceneDataM;          // 0x00
    HashMap EventToSceneDataLookup;       // 0x38
    unsigned int EventToSceneCRC;                   // 0x68
};

// src: PC_PDB_2019 0x140817100
SyncData::SyncData(const ScrapArena& arEventToSceneDataM)
{
    {
        AddEntryFn addEntry = { this };
        BSTObjectArena_ForEach_lambda_8caff1fb(&arEventToSceneDataM, &addEntry);
    }
    {
        BuildLookupFn buildLookup = { this };
        BSTObjectArena_ForEach_BSTObjectArenaHeapAlignAlloc(&EventToSceneDataM, &buildLookup);
    }
}
}   // namespace ns_SyncData_ctor

// @f4 0x1408171b0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSource_BSTransformDeltaEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSourceBSTransformDeltaEvent;  // BSTEventSource<BSTransformDeltaEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSource<BSTransformDeltaEvent>*, BSTArrayHeapAllocator>
struct BSTEventSourceBSTransformDeltaEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSource_BSTransformDeltaEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSourceBSTransformDeltaEventPtrArray::BSTArray_BSTEventSource_BSTransformDeltaEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSource_BSTransformDeltaEvent_BSTArrayHeapAllocator_dtor

// @f4 0x1408171f0  bscore/BSTArray.inl:155
namespace ns_BSTArray_CharacterData_BSTAlignedHeapArrayAllocator_16_Allocator_dtor {
void BSTArray_CharacterData_BSTAlignedHeapArrayAllocator_16_Allocator_Clear(void*, unsigned char);
void BSTArrayBase_dtor(unsigned char*);
void BSTAlignedHeapArrayAllocatorBase_dtor(void*);

void BSTArray_CharacterData_BSTAlignedHeapArrayAllocator_16_Allocator_dtor(void* apArg1)
{
    BSTArray_CharacterData_BSTAlignedHeapArrayAllocator_16_Allocator_Clear(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    BSTAlignedHeapArrayAllocatorBase_dtor(apArg1);
}
}   // namespace ns_BSTArray_CharacterData_BSTAlignedHeapArrayAllocator_16_Allocator_dtor

// @f4 0x140817220  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_TESObjectREFR_8 {
// An array that keeps a few items inline: the top bit of the first word says which storage is live.  src: modding community (BSTSmallArray)
struct SmallArray {
    uint32_t capacity;
    uint32_t unknown004;
    union {
        void* heap;
        char local[8];
    } storage;
    BSTArrayBase base;

    void BSTArray_dtor_TESObjectREFR_8();
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallArray* array);
// The count's destructor.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);

// Frees the storage if there is any, empties the array and destroys the count.
void SmallArray::BSTArray_dtor_TESObjectREFR_8()
{
    void* data = (capacity & 0x80000000) ? storage.local : storage.heap;
    if (data) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTArray_dtor_TESObjectREFR_8

// @f4 0x140817260  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BGSSynchronizedAnimationInstance {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// An object kept alive by an intrusive reference count.
struct BGSSynchronizedAnimationInstance {
    virtual ~BGSSynchronizedAnimationInstance();

    long uiRefCount;  // 08
};

// A BSTArray of reference-counted pointers.
struct RefCountedItemArray {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
};

void BSTArray_dtor_BGSSynchronizedAnimationInstance(RefCountedItemArray* array)
{
    BGSSynchronizedAnimationInstance** items = static_cast<BGSSynchronizedAnimationInstance**>(array->allocator.data);
    if (items) {
        uint32_t count = array->base.size;
        if (count) {
            for (uint64_t i = count; i != 0; --i) {
                BGSSynchronizedAnimationInstance* item = *items;
                if (item && _InterlockedDecrement(&item->uiRefCount) == 0) {
                    delete item;
                }
                ++items;
            }
        }
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}
}   // namespace ns_BSTArray_dtor_BGSSynchronizedAnimationInstance

// @f4 0x1408173d0  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_dtor_SubgraphIdentifier_BGSSynchronizedAnimationManager_SceneEventData {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void ScrapHeap_Deallocate(void* alloc, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct FixedStr { void* s; ~FixedStr() { BSFixedString_dtor(this); } };
struct Item { uint8_t pad00[0x58]; FixedStr str; };
struct Page { Item items[32]; Page* next; };
struct ChunkQueue {
    void* alloc; Page* head; Page** tailNext; Page* tail;
    Page* freeList; Item* headPtr; Item* curItem; uint32_t count;
    void PopFrontPage(Page* cur, Page* next) {
        if (cur == tail) { headPtr = NULL; curItem = NULL; tailNext = &head; tail = NULL; }
        else { curItem = next->items; }
        ScrapHeap_Deallocate(alloc, cur); head = next;
    }
    ~ChunkQueue();
};

// Destroys remaining items and releases active and free-list pages to the pool allocator.
// src: reasoned name
ChunkQueue::~ChunkQueue() {
    while (count != 0) { curItem->~Item(); Page* cur = head; ++curItem; if (curItem >= &cur->items[32]) PopFrontPage(cur, cur->next); --count; }
    while (head != NULL) { PopFrontPage(head, head->next); }
    tail = NULL; headPtr = NULL; curItem = NULL; tailNext = &head;
    while (freeList != NULL) { Page* next = freeList->next; ScrapHeap_Deallocate(alloc, freeList); freeList = next; }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTObjectArena_dtor_SubgraphIdentifier_BGSSynchronizedAnimationManager_SceneEventData

// @f4 0x140817630  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_CharacterData_BSTObjectArenaScrapAlignAlloc_16_32_dtor {
void BSTObjectArena_CharacterData_BSTObjectArenaScrapAlignAlloc_16_32_Clear(void*, unsigned char);
void BSTObjectArenaScrapAllocBase_dtor(void*);

void BSTObjectArena_CharacterData_BSTObjectArenaScrapAlignAlloc_16_32_dtor(void* apArg1)
{
    BSTObjectArena_CharacterData_BSTObjectArenaScrapAlignAlloc_16_32_Clear(apArg1, 1);
    BSTObjectArenaScrapAllocBase_dtor(apArg1);
}
}   // namespace ns_BSTObjectArena_CharacterData_BSTObjectArenaScrapAlignAlloc_16_32_dtor

// @f4 0x140817690  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_uint_SyncData {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_uint_SyncData(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_uint_SyncData(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_uint_SyncData(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_uint_SyncData

// @f4 0x140817750  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_SubgraphIdentifier_SyncData {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_SubgraphIdentifier_SyncData(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_SubgraphIdentifier_SyncData(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_SubgraphIdentifier_SyncData(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_SubgraphIdentifier_SyncData

// @f4 0x140817810  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BGSSynchronizedAnimationManager {
// One chained hash-table slot.
struct HashEntry
{
    void* key;        // 00
    void* value;      // 08
    HashEntry* next;  // 10
};

// The table: bucket array at 0x20.
struct HashTable
{
    int unk00;
    uint32_t count;    // 04
    uint32_t limit;    // 08
    uint32_t unk0C;    // 0C
    void* end;         // 10
    int m_version;
    HashEntry* buckets;  // 20
};

extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void BSTScatterTableKernel_NoOpFunctor_BGSSynchronizedAnimationManager(HashEntry* entry, void* value);
void BSFixedString_dtor(HashEntry* entry);
void MemoryManager_UpdateInitState(void* global, void* flag);
void MemoryManager_Deallocate(void* global, void* block, int mode);

// Releases every node of the table and frees its bucket array.
void BSTScatterTableBase_dtor_BGSSynchronizedAnimationManager(HashTable* table)
{
    HashEntry* entry = table->buckets;
    if (entry != 0)
    {
        uint32_t remaining = table->count;
        while (remaining != 0)
        {
            --remaining;
            if (entry->next != 0)
            {
                BSTScatterTableKernel_NoOpFunctor_BGSSynchronizedAnimationManager(entry, entry->value);
                entry->next = 0;
                BSFixedString_dtor(entry);
            }
            ++entry;
        }
        entry = table->buckets;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, entry, 0);
        table->count = 0;
        table->limit = 0;
        table->buckets = 0;
        table->unk0C = 0;
    }
    else
    {
        table->count = 0;
        table->limit = 0;
        table->unk0C = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BGSSynchronizedAnimationManager

// @f4 0x1408179f0
namespace ns_BSTSmallArray_dtor_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_2 {
// An array that keeps a few items inline: the top bit of the first word says which storage is live.  src: modding community (BSTSmallArray)
struct SmallArray {
    uint32_t capacity;
    uint32_t unknown004;
    union {
        void* heap;
        char local[8];
    } storage;
    BSTArrayBase base;

    void BSTSmallArray_dtor_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_2();
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallArray* array);
// The count's destructor.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);

// Frees the storage if there is any, empties the array and destroys the count.
void SmallArray::BSTSmallArray_dtor_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_2()
{
    void* data = (capacity & 0x80000000) ? storage.local : storage.heap;
    if (data) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTSmallArray_dtor_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_2

// @f4 0x140817a60
namespace ns_BSTTuple_dtor_BSFixedString {
// src: reasoned name. The object being torn down, seen as the members its destructor visits.
struct MemberChain {
    char unk0[0x58];  // 0
    char part58[8];    // 58
};

void BSFixedString_dtor(void* part);  // destroys one member
void BSFixedString_dtor(MemberChain* object);  // the rest of the teardown (base part)

// src: reasoned name (a destructor body, written out as a free function). Destroys the members in reverse order
// of declaration, then runs the base part's teardown.
void BSTTuple_dtor_BSFixedString(MemberChain* object)
{
    BSFixedString_dtor(object->part58);
    BSFixedString_dtor(object);
}
}   // namespace ns_BSTTuple_dtor_BSFixedString

// @f4 0x140817a80
namespace ns_CharacterData_dtor {


struct HeapArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct CharacterData
{
    uint64_t unk00[32];
    BSFixedString sEventName;
    uint64_t unk108;
    HeapArray DeltaTransformSourceA;
    BSFixedString AnimationName;
};
void BSFixedString_dtor(HashEntry*);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

static inline void ClearArray(HeapArray* array)
{
    if (array->allocator.data)
    {
        array->allocator.Deallocate();
        array->base.size = 0;
    }
}

void CharacterData_dtor(CharacterData* self)
{
    BSFixedString_dtor((HashEntry*)&self->AnimationName);
    ClearArray(&self->DeltaTransformSourceA);
    BSTArrayBase_dtor(&self->DeltaTransformSourceA.base);
    BSTArrayHeapAllocator_dtor(&self->DeltaTransformSourceA.allocator);
    BSFixedString_dtor((HashEntry*)&self->sEventName);
}
}   // namespace ns_CharacterData_dtor

// @f4 0x140817b20
namespace ns_SyncData_dtor {
// src: reasoned name. The fields this function touches.
struct SyncData {
    char unk0[0x40];
    void* part;  // 40
};

void BSTScatterTableBase_dtor_BGSSynchronizedAnimationManager(void* part);  // works on the part
void BSTObjectArena_Clear_BSFixedString(SyncData* record, bool flag);  // the follow-up

// src: reasoned name. Works on the part at +0x40, then runs 0x140819340 with true.
void SyncData_dtor(SyncData* record)
{
    BSTScatterTableBase_dtor_BGSSynchronizedAnimationManager(&record->part);
    BSTObjectArena_Clear_BSFixedString(record, true);
}
}   // namespace ns_SyncData_dtor

// @f4 0x140817b60  bssystem/BSTSmartPointer.h:175
// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* BSTSmartPointer_operator_assign_BGSSynchronizedAnimationInstance(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::BSTSmartPointer_operator_assign_BGSSynchronizedAnimationInstance(RefObject* other)
{
    RefObject* old = object;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}

// @f4 0x140817bd0
namespace ns_BGSSynchronizedAnimationManager_SceneEventData_operator_assign {
struct NameString {
    void BSFixedString_operator_assign(const NameString& other);

    const char* data;
};

struct Channel {
    void AssignReversed(const Channel& other) {
        uint32_t newType = other.type;
        float newZ = other.z;
        float newY = other.y;
        float newX = other.x;
        type = newType;
        x = newX;
        y = newY;
        z = newZ;
    }

    void Assign(const Channel& other) {
        uint32_t newType = other.type;
        float newX = other.x;
        float newY = other.y;
        float newZ = other.z;
        type = newType;
        x = newX;
        y = newY;
        z = newZ;
    }

    uint32_t type;
    float x;
    float y;
    float z;
};

struct EffectSetting {
    EffectSetting& BGSSynchronizedAnimationManager_SceneEventData_operator_assign(const EffectSetting& other);

    Channel channels[3];
    uint32_t values[5];
    uint32_t unk44;
    NameString name;
};

// Copies the setting.
EffectSetting& EffectSetting::BGSSynchronizedAnimationManager_SceneEventData_operator_assign(const EffectSetting& other) {
    channels[0].AssignReversed(other.channels[0]);
    channels[1].Assign(other.channels[1]);
    channels[2].Assign(other.channels[2]);
    for (int i = 0; i < 5; ++i) {
        values[i] = other.values[i];
    }
    name.BSFixedString_operator_assign(other.name);
    return *this;
}
}   // namespace ns_BGSSynchronizedAnimationManager_SceneEventData_operator_assign

// @f4 0x140817f70  bscore/bsthashmaputils.h:36
namespace ns_BSContainer_HashMapDeleter_unsigned_int_SyncData_operator_call {
extern "C" void BSTScatterTableBase_dtor_BGSSynchronizedAnimationManager(void* self);
extern "C" void BSTObjectArena_Clear_BSFixedString(void* self, bool flag);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

extern "C" int BSContainer_HashMapDeleter_unsigned_int_SyncData_operator_call(void* self, void* a2, void* apItem)
{
    if (apItem != nullptr) {
        BSTScatterTableBase_dtor_BGSSynchronizedAnimationManager(reinterpret_cast<uint8_t*>(apItem) + 0x40);
        BSTObjectArena_Clear_BSFixedString(apItem, true);
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apItem, false);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSContainer_HashMapDeleter_unsigned_int_SyncData_operator_call

// @f4 0x140817fd0  shared/animation/animationsystemutils_visitor.h:28
namespace ns_AnimationSystemUtils_VisithkbGraphFunctor_operator_call_ChangeRegistrationForTransformDelta {
struct Info
{
    void* type;                 // 0x00
};

extern void* BShkbAnimationGraph_GraphTypeName;

Info* BShkbAnimationGraph_GetGraphTypeImpl(void* object);
int ChangeRegistrationForTransformDelta_operator_call(void* context, void* object);

// Visitor step: objects whose info has type BShkbAnimationGraph_GraphTypeName are handled by ChangeRegistrationForTransformDelta_operator_call; the walk continues otherwise.
int AnimationSystemUtils_VisithkbGraphFunctor_operator_call_ChangeRegistrationForTransformDelta(void** context, void** aspGraph)
{
    int result = 1;
    if (*aspGraph) {
        Info* info = BShkbAnimationGraph_GetGraphTypeImpl(*aspGraph);
        if (info->type == BShkbAnimationGraph_GraphTypeName)
            result = ChangeRegistrationForTransformDelta_operator_call(*context, *aspGraph);
    }
    return result;
}
}   // namespace ns_AnimationSystemUtils_VisithkbGraphFunctor_operator_call_ChangeRegistrationForTransformDelta

// @f4 0x140818030  shared/animation/animationsystemutils_visitor.h:38
namespace ns_AnimationSystemUtils_VisithkbGraphFunctor_operator_call_GetAnimTimeFunctor {
struct UnkTyped
{
    void* type;  // 00
};

struct UnkOwner
{
    void* handler;  // 00
};

extern void* BShkbAnimationGraph_GraphTypeName;

UnkTyped* BShkbAnimationGraph_GetGraphTypeImpl(void* object);
int GetAnimTimeFunctor_operator_call(void* handler, void* object, UnkTyped* typed);
int AnimationSystemUtils_VisithkbGraphFunctor_operator_call_GetAnimTimeFunctor(UnkOwner* owner, void** aspGraph)
{
    int result = 1;
    if (*aspGraph)
    {
        UnkTyped* typed = BShkbAnimationGraph_GetGraphTypeImpl(*aspGraph);
        if (typed->type == BShkbAnimationGraph_GraphTypeName)
        {
            result = GetAnimTimeFunctor_operator_call(owner->handler, *aspGraph, typed);
        }
    }
    return result;
}
}   // namespace ns_AnimationSystemUtils_VisithkbGraphFunctor_operator_call_GetAnimTimeFunctor

// @f4 0x140818090  shared/animation/BGSSynchronizedAnimationManager.cpp:610
namespace ns_ChangeRegistrationForTransformDelta_operator_call {
// Link endpoint embedded in the objects being connected.
struct LinkEndpoint
{
    uint8_t endpointData[0x10];

    void BSTEventSource_BSTransformDeltaEvent_UnregisterSink(LinkEndpoint* first);
    void BSTEventSource_BSTransformDeltaEvent_RegisterSink(LinkEndpoint* second);
};

// Data in front of the endpoint of a source object.
struct SourceHeader
{
    uint8_t headerData[0x140];
};

// Source object; its endpoint sits at 0x140.
struct Actor : SourceHeader, LinkEndpoint
{
};

// Data in front of the endpoint of a target object.
struct TargetHeader
{
    uint8_t headerData[0x170];
};

// Target object; its endpoint sits at 0x170.
struct TargetObject : TargetHeader, LinkEndpoint
{
};

void BGSSynchronizedAnimationInstance_SetTransformDeltaSource(LinkEndpoint* endpoint, Actor* source, LinkEndpoint* target);

// Connection between an endpoint and a source, in either direction.
struct LinkRequest
{
    LinkEndpoint* endpoint;
    Actor* source;  // 0x08
    bool reversed;         // 0x10

    int ChangeRegistrationForTransformDelta_operator_call(TargetObject* target);
};

// Links the target's endpoint to the request's endpoint and source in the requested order; always returns 1.
int LinkRequest::ChangeRegistrationForTransformDelta_operator_call(TargetObject* arhkbGraph)
{
    if (reversed)
    {
        arhkbGraph->BSTEventSource_BSTransformDeltaEvent_UnregisterSink(source);
        arhkbGraph->BSTEventSource_BSTransformDeltaEvent_RegisterSink(endpoint);
        BGSSynchronizedAnimationInstance_SetTransformDeltaSource(endpoint, source, arhkbGraph);
    }
    else
    {
        arhkbGraph->BSTEventSource_BSTransformDeltaEvent_UnregisterSink(endpoint);
        arhkbGraph->BSTEventSource_BSTransformDeltaEvent_RegisterSink(source);
    }
    return BSContainer::Continue;
}
}   // namespace ns_ChangeRegistrationForTransformDelta_operator_call

// @f4 0x140818150  shared/animation/BGSSynchronizedAnimationManager.cpp:1356
namespace ns_GetAnimTimeFunctor_operator_call {
struct Localm68;
struct Arg1;
struct Localm98;
struct Object;

struct Localm68
{
	char pad00[0x60];
};

struct Member1c8_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x1c8];
	Member1c8_Arg1 k1c8;
};

struct Localm98
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned int u10;
	char pad14[0x4];
	unsigned __int64 u18;
	void* p20;
	unsigned __int64 u28;
};

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

extern void* ClipTimeVisitor_vftable[];
void hkbContext_ctor_hkbCharacter(void*, void*, unsigned int, unsigned int);
void BShkbAnimationGraph_VisitGraph(Arg1*, void*);
void BSAnimGraphVisit_BShkbVisitor_dtor(void*);
void hkbContext_dtor(void*);

unsigned int GetAnimTimeFunctor_operator_call(Object* apThis, Arg1* arGraph)
{
	Localm98 visitor;
	Localm68 context;
	hkbContext_ctor_hkbCharacter(&context, &arGraph->k1c8, 0, 0);
	visitor.pVtable = ClipTimeVisitor_vftable;
	visitor.u18 = apThis->u0;
	visitor.u8 = 0;
	visitor.p20 = &context;
	unsigned __int64 v0 = apThis->u8;
	visitor.u10 = 1;
	visitor.u28 = v0;
	BShkbAnimationGraph_VisitGraph(arGraph, &visitor);
	BSAnimGraphVisit_BShkbVisitor_dtor(&visitor);
	hkbContext_dtor(&context);
	return BSContainer::Stop;
}
}   // namespace ns_GetAnimTimeFunctor_operator_call

// @f4 0x140818200
namespace ns_BSTEventSink_BSTransformDeltaEvent_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSTEventSink_BSTransformDeltaEvent_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTEventSink_BSTransformDeltaEvent_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSTEventSink_BSTransformDeltaEvent_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_BSTEventSink_BSTransformDeltaEvent_scalar_deleting_dtor

// @f4 0x140818250
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_SyncData_BSTScatterTableDefaultKVStorage {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

// Heap object whose destructor clears the reference at 0x10.
struct ClearedReference
{
    uint8_t pad00[0x10];
    void* target;  // 0x10

    ~ClearedReference() { target = 0; }

    ClearedReference* BSTScatterTableEntry_scalar_deleting_dtor_SyncData_BSTScatterTableDefaultKVStorage(uint32_t flags);
};

// Deleting destructor: destroys the object and frees it when asked to.
ClearedReference* ClearedReference::BSTScatterTableEntry_scalar_deleting_dtor_SyncData_BSTScatterTableDefaultKVStorage(uint32_t flags)
{
    this->~ClearedReference();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_SyncData_BSTScatterTableDefaultKVStorage

// @f4 0x1408182a0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_SubgraphIdentifier_SyncData {
// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

struct Object {
    void* vftable;  // 00
    char pad08[8];
    void* link;     // 10

    Object* BSTScatterTableEntry_scalar_deleting_dtor_SubgraphIdentifier_SyncData(uint32_t flags);
};

// Scalar deleting destructor: clear the link, then free the object when asked.
Object* Object::BSTScatterTableEntry_scalar_deleting_dtor_SubgraphIdentifier_SyncData(uint32_t flags)
{
    link = NULL;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_SubgraphIdentifier_SyncData

// @f4 0x1408182f0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSSynchronizedAnimationManager {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_BGSSynchronizedAnimationManager(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedString_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSSynchronizedAnimationManager

// @f4 0x140818350
namespace ns_BSTSmartPointer_scalar_deleting_dtor_BGSSynchronizedAnimationInstance {
// src: modding community (BSIntrusiveRefCounted: a reference count at +8 of an object deleted through its virtual
// destructor when the count reaches zero)
class BGSSynchronizedAnimationInstance {
public:
    virtual ~BGSSynchronizedAnimationInstance();

    long uiRefCount;  // 08
};

// src: modding community (BSTSmartPointer with the intrusive reference count: one counted reference)
struct IntrusiveCountedPointer {
    BGSSynchronizedAnimationInstance* object;
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: reasoned name (the scalar deleting destructor of a heap-allocated holder of one intrusively counted
// reference, written out). Drops the reference, deleting the object when it was the last, and returns the holder's
// memory to the engine heap when bit 0 of flags is set.
IntrusiveCountedPointer* BSTSmartPointer_scalar_deleting_dtor_BGSSynchronizedAnimationInstance(IntrusiveCountedPointer* holder, uint32_t flags)
{
    BGSSynchronizedAnimationInstance* object = holder->object;
    if (object && _InterlockedDecrement(&object->uiRefCount) == 0) {
        delete object;
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(holder, false);
    }
    return holder;
}
}   // namespace ns_BSTSmartPointer_scalar_deleting_dtor_BGSSynchronizedAnimationInstance

// @f4 0x1408183c0
namespace ns_BSTTuple_scalar_deleting_dtor_SubgraphIdentifier_BGSSynchronizedAnimationManager {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: reasoned name. An object seen only as the parts its destructor destroys.
struct DeletedObject {
    char unk000[0x58];
    char part058[8];  // 58
};

void BSFixedString_dtor(void* part);  // destroys a member

// src: reasoned name (a scalar deleting destructor, written out). Destroys the member at +0x58,
// then returns the memory to the engine heap when bit 0 of flags is set.
void* BSTTuple_scalar_deleting_dtor_SubgraphIdentifier_BGSSynchronizedAnimationManager(DeletedObject* object, unsigned int flags)
{
    BSFixedString_dtor(object->part058);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTTuple_scalar_deleting_dtor_SubgraphIdentifier_BGSSynchronizedAnimationManager

// @f4 0x140818420
namespace ns_BSTTuple_scalar_deleting_dtor_BGSSynchronizedAnimationManager_SceneEventData {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

void BSFixedString_dtor(void* string);  // BSFixedString's destructor (releases the handle)

// src: reasoned name. A heap object holding BSFixedStrings at +0 and +0x58.
struct TwoStringHolder58 {
    void* first;          // 00 (a BSFixedString)
    char unk08[0x50];
    void* second;         // 58 (a BSFixedString)
};

// src: reasoned name (the scalar deleting destructor of such an object, written out). Releases the strings
// (second first) and returns the memory to the engine heap when bit 0 of flags is set.
TwoStringHolder58* BSTTuple_scalar_deleting_dtor_BGSSynchronizedAnimationManager_SceneEventData(TwoStringHolder58* holder, uint32_t flags)
{
    BSFixedString_dtor(&holder->second);
    BSFixedString_dtor(&holder->first);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(holder, false);
    }
    return holder;
}
}   // namespace ns_BSTTuple_scalar_deleting_dtor_BGSSynchronizedAnimationManager_SceneEventData

// @f4 0x140818490
namespace ns_BGSSynchronizedAnimationInstance_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSSynchronizedAnimationInstance_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSSynchronizedAnimationInstance_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BGSSynchronizedAnimationInstance_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BGSSynchronizedAnimationInstance_scalar_deleting_dtor

// @f4 0x1408184f0
namespace ns_BGSSynchronizedAnimationManager_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSSynchronizedAnimationManager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSSynchronizedAnimationManager_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BGSSynchronizedAnimationManager_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BGSSynchronizedAnimationManager_scalar_deleting_dtor

// @f4 0x140818550
namespace ns_CharacterData_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void CharacterData_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* CharacterData_scalar_deleting_dtor(void* object, uint32_t flags)
{
    CharacterData_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_CharacterData_scalar_deleting_dtor

// @f4 0x1408185b0
namespace ns_ClipTimeVisitor_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSAnimGraphVisit_BShkbVisitor_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* ClipTimeVisitor_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BSAnimGraphVisit_BShkbVisitor_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_ClipTimeVisitor_scalar_deleting_dtor

// @f4 0x140818610
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char ISynchronizedAnimationSingleton_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* ISynchronizedAnimationSingleton_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &ISynchronizedAnimationSingleton_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}

// @f4 0x140818660
namespace ns_SyncData_scalar_deleting_dtor {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t      MemoryManager_Instance_uiinitFence; // 2 once the heap is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned); // frees a block

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

struct Member
{
    void BSTScatterTableBase_dtor_BGSSynchronizedAnimationManager(); // destructor

    uint8_t unk00[8];
};

struct SyncData
{
    SyncData* SyncData_scalar_deleting_dtor(uint32_t flags);
    void              BSTObjectArena_Clear_BSFixedString(bool full); // base class destructor

    uint8_t          unk00[0x40];
    Member member; // 0x40
};

// Deleting destructor: destroys the member and the base, and frees the object when bit 0 is set.
SyncData* SyncData::SyncData_scalar_deleting_dtor(uint32_t flags)
{
    member.BSTScatterTableBase_dtor_BGSSynchronizedAnimationManager();
    BSTObjectArena_Clear_BSFixedString(true);
    if (flags & 1)
    {
        MemoryManager_Deallocate(&MemoryManager::GetSingleton(), this, false);
    }
    return this;
}
}   // namespace ns_SyncData_scalar_deleting_dtor

// @f4 0x1408186d0
namespace ns_SynchronizedAnimationSingleton_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager*, unsigned int*);

class SynchronizedAnimationSingleton;
extern SynchronizedAnimationSingleton* BSTSingletonSDMBase_pinstanceS_SynchronizedAnimationSingleton;

// src: RTTI
class ISynchronizedAnimationSingleton {
public:
    virtual ~ISynchronizedAnimationSingleton() {}
};

class SynchronizedAnimationSingleton : public ISynchronizedAnimationSingleton {
public:
    ~SynchronizedAnimationSingleton() { BSTSingletonSDMBase_pinstanceS_SynchronizedAnimationSingleton = NULL; }
    void* SynchronizedAnimationSingleton_scalar_deleting_dtor(unsigned int flags);

    static void operator delete(void* memory)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(memory, false);
    }
};

void* SynchronizedAnimationSingleton::SynchronizedAnimationSingleton_scalar_deleting_dtor(unsigned int flags)
{
    this->SynchronizedAnimationSingleton::~SynchronizedAnimationSingleton();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_SynchronizedAnimationSingleton_scalar_deleting_dtor

// @f4 0x140818740  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_BSTransformDeltaEvent_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_BSTransformDeltaEvent_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_BSTransformDeltaEvent_BSTArrayHeapAllocator_Add

// @f4 0x1408187a0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSource_BSTransformDeltaEvent_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSource_BSTransformDeltaEvent_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSource_BSTransformDeltaEvent_BSTArrayHeapAllocator_Add

// @f4 0x140818800  bscore/BSTArray.inl:584
namespace ns_BSTArray_CharacterData_BSTAlignedHeapArrayAllocator_16_Allocator_Add {
// src: RTTI (BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor): an array allocator for 16-byte aligned heap
// blocks, with its functor.
template <uint32_t Alignment>
class BSTAlignedHeapArrayAllocator {
public:
    struct AllocatorFunctor : BSTArrayBase::IAllocatorFunctor {
        AllocatorFunctor(BSTAlignedHeapArrayAllocator* allocator) : allocator(allocator) {}
        bool Allocate(uint32_t count, uint32_t itemSize);
        bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
        void Deallocate();

        BSTAlignedHeapArrayAllocator* allocator;
    };

    void* data;         // 00
    uint32_t capacity;  // 08
};

// A BSTArray seen as its allocator and base parts.
struct AlignedHeapArrayParts {
    BSTAlignedHeapArrayAllocator<16> allocator;  // 00
    BSTArrayBase base;  // 10
};


void BSTArray_ConstructItems_CharacterData(AlignedHeapArrayParts* array, uint32_t index, uint32_t count, const CharacterData& value);  // constructs items

// src: reasoned name (BSTArray<T, A>::push_back, one instance of the template). Makes room for one 0x150-byte item
// through the allocator functor and copies the value in; returns its index, or -1.
uint32_t BSTArray_CharacterData_BSTAlignedHeapArrayAllocator_16_Allocator_Add(AlignedHeapArrayParts* array, const CharacterData& aValue)
{
    BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor allocator(&array->allocator);
    uint32_t index = array->base.AddUninitialized(allocator, array->allocator.capacity, 0x150);
    if (index != 0xffffffff) {
        BSTArray_ConstructItems_CharacterData(array, index, 1, aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_CharacterData_BSTAlignedHeapArrayAllocator_16_Allocator_Add

// @f4 0x140818870  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_BSPointerHandle_8 {
extern void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable[];
struct SmallArray { uint32_t capacity; uint32_t padding; union { uint32_t* heap; uint32_t inlineData[2]; }; uint32_t count; };
struct Allocator { void* vtable; SmallArray* array; };
uint32_t BSTArrayBase_AddUninitialized(uint32_t*, Allocator*, uint32_t, uint32_t);
uint32_t BSTArray_Add_BSPointerHandle_8(SmallArray* array, const uint32_t* aValue) {
 Allocator allocator = { BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable, array };
 uint32_t index = BSTArrayBase_AddUninitialized(&array->count, &allocator, array->capacity & 0x7fffffff, 4);
 if (index != uint32_t(-1)) { uint32_t* data = (array->capacity & 0x80000000) ? array->inlineData : array->heap; uint32_t* slot = data + index; if (slot) *slot = *aValue; }
 return index;
}
}   // namespace ns_BSTArray_Add_BSPointerHandle_8

// @f4 0x1408188f0  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_BSTSmartPointer_BGSSynchronizedAnimationInstance_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator {
// The heap block of a scrap array (memory from the thread's scrap heap).  src: RTTI (class key from
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>)
class BSScrapArrayAllocator {
public:
    ScrapHeap* allocator;
    void* data;
    uint32_t capacity;

    uint32_t GetCapacity() const { return capacity; }
};

// An object with an intrusive reference count at +8.
struct BGSSynchronizedAnimationInstance {
    void* m_unk00;
    volatile long m_refCount;
};

// A smart pointer to such an object: copying it takes a reference.
struct EntryPointer8 {
    BGSSynchronizedAnimationInstance* m_object;

    EntryPointer8(const EntryPointer8& a_rhs) :
        m_object(a_rhs.m_object)
    {
        if (a_rhs.m_object)
            _InterlockedIncrement(&a_rhs.m_object->m_refCount);
    }
};

// A scrap array of smart pointers.
struct EntryPointerScrapArray : BSScrapArrayAllocator {
    BSTArrayBase base;

    uint32_t BSTArray_Add_BSTSmartPointer_BGSSynchronizedAnimationInstance_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator(const EntryPointer8& a_item);
};

// Appends a copy of a_item; returns its index, or 0xFFFFFFFF when the array could not grow.
uint32_t EntryPointerScrapArray::BSTArray_Add_BSTSmartPointer_BGSSynchronizedAnimationInstance_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator(const EntryPointer8& aValue)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t index = base.AddUninitialized(functor, GetCapacity(), sizeof(EntryPointer8));
    if (index != 0xFFFFFFFF)
        new (&static_cast<EntryPointer8*>(data)[index]) EntryPointer8(aValue);
    return index;
}
}   // namespace ns_BSTArray_Add_BSTSmartPointer_BGSSynchronizedAnimationInstance_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator

// @f4 0x140818960  bscore/BSTArray.inl:584
struct Counted {
    uint64_t field_00;
    uint32_t refCount;
};

struct CountedArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t BSTArray_Add_BGSSynchronizedAnimationManager(CountedArray* array, Counted** value) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        Counted** slot = &static_cast<Counted**>(array->allocator.data)[index];
        if (slot) {
            *slot = *value;
            if (*value) {
                _InterlockedIncrement(reinterpret_cast<long*>(&(*value)->refCount));
            }
        }
    }
    return index;
}

// @f4 0x140818ac0  bscore/BSTObjectArena.h:176
namespace ns_BSTObjectArena_Add_BGSSynchronizedAnimationManager_2 {
extern "C" void* BSTObjectArena_Reserve_BSTObjectArenaHeapAlignAlloc(void* self);
extern "C" void BSFixedString_ctor_2(void* a, void* b);

struct Cls {
    uint8_t unk00[0x10];
    uint8_t unk10[0x30];
    uint8_t unk40[0x0c];
    float f4c;
    uint8_t unk50[0x08];
    uint8_t unk58[0x08];
};

extern "C" uint32_t BSTObjectArena_Add_BGSSynchronizedAnimationManager(Cls* self, Cls* arElem)
{
    Cls* obj = static_cast<Cls*>(BSTObjectArena_Reserve_BSTObjectArenaHeapAlignAlloc(self));
    if (obj != nullptr) {
        BSFixedString_ctor_2(obj, arElem);
        __m128 xmm0 = _mm_load_ps(reinterpret_cast<const float*>(arElem->unk10));
        _mm_store_ps(reinterpret_cast<float*>(obj->unk10), xmm0);
        xmm0 = _mm_load_ps(reinterpret_cast<const float*>(arElem->unk10 + 0x10));
        _mm_store_ps(reinterpret_cast<float*>(obj->unk10 + 0x10), xmm0);
        xmm0 = _mm_load_ps(reinterpret_cast<const float*>(arElem->unk10 + 0x20));
        _mm_store_ps(reinterpret_cast<float*>(obj->unk10 + 0x20), xmm0);
        obj->f4c = 1.0f;
        xmm0 = _mm_load_ps(reinterpret_cast<const float*>(arElem->unk40));
        _mm_store_ps(reinterpret_cast<float*>(obj->unk40), xmm0);
        *reinterpret_cast<uint32_t*>(obj->unk50) = *reinterpret_cast<const uint32_t*>(arElem->unk50);
        BSFixedString_ctor_2(obj->unk58, arElem->unk58);
    }
    return *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x30) - 1;
}
}   // namespace ns_BSTObjectArena_Add_BGSSynchronizedAnimationManager_2

// @f4 0x140818bc0  bscore/BSTObjectArena.h:176
namespace ns_BSTObjectArena_CharacterData_BSTObjectArenaScrapAlignAlloc_16_32_Add {
// src: reasoned name. A container whose item count is at +0x38.
struct PushContainerBC0 {
    char unk00[0x38];
    uint32_t count;  // 38
};

void* BSTObjectArena_CharacterData_BSTObjectArenaScrapAlignAlloc_16_32_Reserve(PushContainerBC0* container);  // makes room for one more item
void CharacterData_ctor(void* item, const void* value);  // constructs the item from the value

// src: reasoned name (one instance of a push template). Appends a copy of the value and returns the new item's
// index.
uint32_t BSTObjectArena_CharacterData_BSTObjectArenaScrapAlignAlloc_16_32_Add(PushContainerBC0* container, const void* arElem)
{
    void* slot = BSTObjectArena_CharacterData_BSTObjectArenaScrapAlignAlloc_16_32_Reserve(container);
    if (slot) {
        CharacterData_ctor(slot, arElem);
    }
    return container->count - 1;
}
}   // namespace ns_BSTObjectArena_CharacterData_BSTObjectArenaScrapAlignAlloc_16_32_Add

// @f4 0x140818c00  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTEventSink_BSTransformDeltaEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_BSTEventSink_BSTransformDeltaEvent(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTEventSink_BSTransformDeltaEvent

// @f4 0x140818c40  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTEventSource {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_BSTEventSource(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTEventSource

// @f4 0x140818c80  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_CharacterData {
// src: RTTI (BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor): an array allocator for 16-byte aligned heap
// blocks, with its functor.
template <uint32_t Alignment>
class BSTAlignedHeapArrayAllocator {
public:
    struct AllocatorFunctor : BSTArrayBase::IAllocatorFunctor {
        AllocatorFunctor(BSTAlignedHeapArrayAllocator* allocator) : allocator(allocator) {}
        bool Allocate(uint32_t count, uint32_t itemSize);
        bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
        void Deallocate();

        BSTAlignedHeapArrayAllocator* allocator;
    };

    void* data;         // 00
    uint32_t capacity;  // 08
};

// A BSTArray on 16-byte aligned heap blocks, seen as its allocator and base parts.
struct AlignedHeapArrayParts {
    BSTAlignedHeapArrayAllocator<16> allocator;  // 00
    BSTArrayBase base;                           // 10
};

// src: reasoned name (BSTArray<T, BSTAlignedHeapArrayAllocator<16>>::AddUninitialized, one instance of the
// template). Makes room for one more 0x150-byte item and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_CharacterData(AlignedHeapArrayParts* array)
{
    uint32_t capacity = array->allocator.capacity;
    BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor allocator(&array->allocator);
    return array->base.AddUninitialized(allocator, capacity, 0x150);
}
}   // namespace ns_BSTArray_AddUninitialized_CharacterData

// @f4 0x140818cc0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_TESObjectREFR_8 {
// The small-block allocator of a 32-bit-handle array. Its first word holds the capacity
// with the top bit set when the sole element is stored inline instead of on the heap.
// include/ does not model this allocator type yet.  src: RTTI
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlags;
    uint32_t pad0C;
    union {
        uint32_t* heapData;
        uint32_t inlineData;
    };
};

// The array object: its allocator first, then the shared element-count base.
struct HandleArray {
    BSTSmallArrayHeapAllocator<8> allocator;
    BSTArrayBase base;
};

// Adds one uninitialized 32-bit handle to the array and returns its index.
uint32_t BSTArray_AddUninitialized_TESObjectREFR(HandleArray* self)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8>> functor(&self->allocator);
    return self->base.AddUninitialized(functor, self->allocator.capacityAndFlags & 0x7FFFFFFF, sizeof(uint32_t));
}
}   // namespace ns_BSTArray_AddUninitialized_TESObjectREFR_8

// @f4 0x140818d00  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BGSSynchronizedAnimationManager {
// A BSTArray of pointer-sized items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapPointerArray : public BSScrapArrayAllocator, public BSTArrayBase {
};

// src: reasoned name (BSScrapArray<T*>::AddUninitialized, one instance of the template). Makes room for one more
// item through the scrap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_BGSSynchronizedAnimationManager(ScrapPointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_AddUninitialized_BGSSynchronizedAnimationManager

// @f4 0x140818d40  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BGSSynchronizedAnimationManager_2 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_BGSSynchronizedAnimationManager_2(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_AddUninitialized_BGSSynchronizedAnimationManager_2

// @f4 0x140818d80  bscore/BSTObjectArena.h:601
namespace ns_BSTObjectArenaHeapAlignAlloc_16_Allocate {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTObjectArenaHeapAlignAlloc_16_Allocate(void*, uint32_t aSize)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, aSize, 16, true);
}
}   // namespace ns_BSTObjectArenaHeapAlignAlloc_16_Allocate

// @f4 0x140818dd0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_SyncData_BSTScatterTableDefaultKVStorage {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_SyncData_BSTScatterTableDefaultKVStorage(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_SyncData_BSTScatterTableDefaultKVStorage

// @f4 0x140818e20  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_SubgraphIdentifier_SyncData {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_SubgraphIdentifier_SyncData(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_SubgraphIdentifier_SyncData

// @f4 0x140818e70  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSSynchronizedAnimationManager {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BGSSynchronizedAnimationManager(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSSynchronizedAnimationManager

// @f4 0x140818ec0  bscore/BSTObjectArena.h:554
struct StreamChunk
{
    uint8_t payload[0xc00];
    uint8_t* nextPayload;
};

struct StreamIterator
{
    uint8_t* position;
    StreamChunk* chunk;

    StreamIterator(uint8_t* position, StreamChunk* chunk) : position(position), chunk(chunk) {}
    StreamIterator(const StreamIterator& other) : position(other.position), chunk(other.chunk) {}
};

struct ChunkStream
{
    size_t length;
    StreamChunk* firstChunk;
    StreamChunk* lastChunk;
    StreamChunk* writeChunk;
    size_t capacity;
    uint8_t* readPosition;
    uint8_t* writePosition;

    StreamIterator BSTObjectArena_Begin_SubgraphIdentifier() const;
};

inline uint8_t* NextReadablePosition(uint8_t* position, StreamChunk* chunk)
{
    if (chunk && position >= chunk->payload + sizeof(chunk->payload))
    {
        uint8_t* next = chunk->nextPayload;
        if (next)
            position = next;
    }
    return position;
}

StreamIterator ChunkStream::BSTObjectArena_Begin_SubgraphIdentifier() const
{
    uint8_t* end = writePosition;
    uint8_t* position = readPosition;
    return end == position
        ? StreamIterator(NextReadablePosition(position, writeChunk), 0)
        : StreamIterator(firstChunk ? end : 0, firstChunk);
}

// @f4 0x140818f30  bscore/BSTObjectArena.h:554
namespace ns_BSTObjectArena_Begin_BSTObjectArenaHeapAlignAlloc {
// A position in the queue: the current item and the queue that owns it (null for the end).
struct QueueIterator {
    QueueIterator(char* item, void* owner) : item(item), owner(owner) {}
    char* item;
    void* owner;
};

// A block queue: items live in 0xc00-byte blocks; the link to the next block follows each block.
struct BlockQueue {
    void* owner;      // 00
    char pad08[8];
    char* block;      // 10
    char pad18[8];
    char* readPos;    // 20
    char* writePos;   // 28

    // The read position, moved to the next block when it is at the end of the current one.
    char* ReadItem() const
    {
        char* item = readPos;
        if (block != NULL)
        {
            char* const* link = reinterpret_cast<char* const*>(block + 0xc00);
            if (item >= reinterpret_cast<const char*>(link) && *link != NULL)
            {
                item = *link;
            }
        }
        return item;
    }

    QueueIterator BSTObjectArena_Begin_BSTObjectArenaHeapAlignAlloc() const;
};

// begin(): the first unread item, or the end iterator when the queue is empty.
QueueIterator BlockQueue::BSTObjectArena_Begin_BSTObjectArenaHeapAlignAlloc() const
{
    return writePos == readPos ? QueueIterator(ReadItem(), NULL)
                               : QueueIterator(owner ? writePos : NULL, owner);
}
}   // namespace ns_BSTObjectArena_Begin_BSTObjectArenaHeapAlignAlloc

// @f4 0x140818fa0  bscore/BSTObjectArena.h:554
namespace ns_BSTObjectArena_CharacterData_BSTObjectArenaScrapAlignAlloc_16_32_Begin {
// src: reasoned name. A block of a chunked queue: 0x2a00 bytes of items, then the link to the next block.
struct QueueBlock2A00 {
    char items[0x2a00];    // 000
    QueueBlock2A00* next;  // 2a00
};

// src: reasoned name. A position in a chunked queue: the item pointer and the block it lies in (null for "at the
// read position").
struct QueuePosition2A00 {
    QueuePosition2A00(char* item, QueueBlock2A00* block) : item(item), block(block) {}

    char* item;            // 00
    QueueBlock2A00* block;  // 08
};

// src: reasoned name. A chunked queue of 0x2a00-byte blocks.
struct ChunkedQueue2A00 {
    void* unk00;           // 00
    QueueBlock2A00* first;  // 08
    void* unk10;           // 10
    QueueBlock2A00* last;   // 18
    void* unk20;           // 20
    char* readPosition;    // 28
    char* writePosition;   // 30
};

class ChunkedQueue2A00Reader : public ChunkedQueue2A00 {
public:
    QueuePosition2A00 BSTObjectArena_CharacterData_BSTObjectArenaScrapAlignAlloc_16_32_Begin();

    // The read position, moved on to the next block when it sits at the end of the last one.
    char* ReadStart() const
    {
        char* item = readPosition;
        if (last) {
            char* end = last->items + sizeof(last->items);
            if (item >= end && last->next) {
                item = reinterpret_cast<char*>(last->next);
            }
        }
        return item;
    }
};

// src: reasoned name (one instance of a chunked-queue template; the class exists only to make it a member). The
// position to start reading from: when nothing is queued it is the read position, moved on to the next block when
// it sits at the end of the last one; otherwise the write position in the first block.
QueuePosition2A00 ChunkedQueue2A00Reader::BSTObjectArena_CharacterData_BSTObjectArenaScrapAlignAlloc_16_32_Begin()
{
    return writePosition == readPosition ? QueuePosition2A00(ReadStart(), 0)
                                         : QueuePosition2A00(first ? writePosition : 0, first);
}
}   // namespace ns_BSTObjectArena_CharacterData_BSTObjectArenaScrapAlignAlloc_16_32_Begin

// @f4 0x140819010  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSTEventSource {
struct BSTEventSourceBSTransformDeltaEvent;  // BSTEventSource<BSTransformDeltaEvent>

// BSTArray<BSTEventSource<BSTransformDeltaEvent>*, BSTArrayHeapAllocator>
struct BSTEventSourceBSTransformDeltaEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSourceBSTransformDeltaEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTEventSource

// @f4 0x140819040  bscore/BSTArray.inl:1188
namespace ns_BSTArray_CharacterData_BSTAlignedHeapArrayAllocator_16_Allocator_Clear {

// One synchronized-animation character record. // src: PDB 1.10.155
struct CharacterData
{
    char reserved0[0x100];           // +0x000
    FixedString name;                // +0x100
    char reserved1[8];               // +0x108
    BSTArrayHeapAllocator allocator; // +0x110
    BSTArrayBase base;               // +0x120
    char reserved2[4];               // +0x124
    FixedString sceneName;           // +0x128
    char reserved3[0x20];            // +0x130
};

// BSTArray<CharacterData, BSTAlignedHeapArrayAllocator<16>::Allocator> // src: PDB 1.10.155
struct CharacterArray
{
    CharacterData* pBuffer;        // +0x00
    unsigned __int64 reserved;     // +0x08
    unsigned int iSize;            // +0x10
};

extern "C" {
void BSTArrayBase_dtor(void* base);          // BSTArrayBase::~BSTArrayBase
void BSTArrayHeapAllocator_Deallocate(void* allocator);     // BSTArrayHeapAllocator::Deallocate
void BSTArrayHeapAllocator_dtor(void* allocator);     // BSTArrayHeapAllocator::~BSTArrayHeapAllocator
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* array);         // BSTAlignedHeapArrayAllocatorBase::Deallocate
void BSFixedString_dtor(void* str);           // FixedString::~FixedString
}

// BSTArray<CharacterData, BSTAlignedHeapArrayAllocator<16>::Allocator>::Clear // src: PDB 1.10.155
void BSTArray_CharacterData_BSTAlignedHeapArrayAllocator_16_Allocator_Clear(CharacterArray* this_, bool abFreeMemory)
{
    CharacterData* element = this_->pBuffer;
    if (element != nullptr)
    {
        unsigned int count = this_->iSize;
        if (count != 0)
        {
            unsigned __int64 remaining = count;
            CharacterData* cursor = element;
        loop_top:
            BSFixedString_dtor(&cursor->sceneName);
            if (cursor->allocator.data != nullptr)
            {
                BSTArrayHeapAllocator_Deallocate(&cursor->allocator);
                cursor->base.size = 0;
            }
            BSTArrayBase_dtor(&cursor->base);
            BSTArrayHeapAllocator_dtor(&cursor->allocator);
            BSFixedString_dtor(&cursor->name);
            ++cursor;
            if (--remaining)
                goto loop_top;
        }
        if (abFreeMemory)
            BSTAlignedHeapArrayAllocatorBase_Deallocate(this_);
        this_->iSize = 0;
    }
}
}   // namespace ns_BSTArray_CharacterData_BSTAlignedHeapArrayAllocator_16_Allocator_Clear

// @f4 0x1408190f0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_TESObjectREFR_8 {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x8 bytes inline (count after the inline space).
struct SmallArray8 : public BSTSmallArrayHeapAllocator<0x8>, public BSTArrayBase {
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(void* allocator);  // frees the heap block of a small array

// src: reasoned name (BSTSmallArray<T>::clear, one instance of the template, written out as a free function; the
// items need no destructor). Empties the array, freeing the heap block when asked to.
void BSTArray_Clear_BSPointerHandle_8(SmallArray8* array, bool abFreeMemory)
{
    void* data = (array->capacityAndFlag & 0x80000000) ? array->inlineData : array->heapData;
    if (data) {
        if (abFreeMemory) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(array);
        }
        array->size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_TESObjectREFR_8

// @f4 0x140819130  bscore/BSTArray.inl:1188
struct RefCountedObject {
    virtual void DeleteThis(uint32_t flags);
    uint32_t refCount;
};

struct RefCountedArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_Clear_BGSSynchronizedAnimationInstance(RefCountedArray* array, bool freeMemory)
{
    if (array->allocator.data) {
        uint32_t count = array->base.size;
        if (count != 0) {
            size_t remaining = count;
            RefCountedObject** entry = static_cast<RefCountedObject**>(array->allocator.data);
            do {
                RefCountedObject* object = *entry;
                if (object && _InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0) {
                    object->DeleteThis(1);
                }
                ++entry;
            } while (--remaining != 0);
        }
        if (freeMemory) {
            array->allocator.Deallocate();
        }
        array->base.size = 0;
    }
}

// @f4 0x1408191f0  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_Clear_SubgraphIdentifier_BGSSynchronizedAnimationManager {
// Pool block deallocator and the string destructor, by placeholder address.
extern "C" {
void ScrapHeap_Deallocate(void* alloc, void* page);
void BSFixedString_dtor(void* str);
}

struct FixedStr {
    void* str;

    ~FixedStr() { BSFixedString_dtor(this); }
};

struct Item {
    uint8_t pad00[0x58];
    FixedStr str;
};

// One queue page: a full run of items, chained at +0xC00.
struct Page {
    Item items[32];
    Page* next;
};

// Chunked FIFO queue over pool-allocated pages.
struct ChunkQueue {
    void* alloc;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            ScrapHeap_Deallocate(alloc, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Destructs every queued item, then unlinks every remaining page and, when
// freePages is set, returns the whole free list to the pool.
// src: reasoned name
void ChunkQueue::Clear(bool abFreeMemory)
{
    while (count != 0) {
        curItem->str.~FixedStr();
        Page* cur = head;
        ++curItem;
        if (curItem >= cur->items + 32) {
            Page* next = cur->next;
            if (cur == tail) {
                headPtr = NULL;
                curItem = NULL;
                tailNext = &head;
                tail = NULL;
            } else {
                curItem = next->items;
            }
            if (abFreeMemory) {
                ScrapHeap_Deallocate(alloc, cur);
            } else {
                cur->next = freeList;
                freeList = head;
            }
            head = next;
        }
        --count;
    }

    while (head != NULL) {
        PopFrontPage(head, head->next, abFreeMemory);
    }

    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;

    if (abFreeMemory) {
        while (freeList != NULL) {
            Page* next = freeList->next;
            ScrapHeap_Deallocate(alloc, freeList);
            freeList = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_Clear_SubgraphIdentifier_BGSSynchronizedAnimationManager

// @f4 0x140819340  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_Clear_BSTObjectArenaHeapAlignAlloc {
// src: reasoned name. Empties a block-chunked queue of 0x60-byte entries (two BSFixedStrings each): destroys the
// queued entries front to back, pops every block, resets the bookkeeping and, when asked, also frees the spare
// blocks kept for reuse.

class BSFixedString
{
public:
    ~BSFixedString() throw();

    void* data;
};

extern int MemoryManager_Instance_uiinitFence;               // MemoryManager singleton init state
extern MemoryManager MemoryManager_Instance_cbuffer;     // MemoryManager singleton
void MemoryManager_UpdateInitState(MemoryManager* singleton, int* state);

struct QueuedEntry
{
    BSFixedString name;          // 00
    char unk08[0x58 - 0x08];
    BSFixedString extra;         // 58
};

struct QueueBlock
{
    ~QueueBlock() {}

    QueuedEntry* End() { return (QueuedEntry*)(storage + sizeof(storage)); }

    char storage[32 * sizeof(QueuedEntry)];   // 000: raw room for 32 entries, constructed in place
    QueueBlock* next;                         // c00

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(block, true);
    }
};

struct BlockQueue
{
    void Clear(bool freeSpareBlocks);

    QueueBlock* frontBlock;      // 00
    BlockQueue* self;            // 08
    void* unk10;                 // 10
    QueueBlock* spareBlocks;     // 18
    void* unk20;                 // 20
    QueuedEntry* front;          // 28
    uint32_t count;              // 30
};

void BSTObjectArena_RemoveHeadPage_BSTObjectArenaHeapAlignAlloc(BlockQueue* queue, bool freeBlock);

void BlockQueue::Clear(bool abFreeMemory)
{
    while (count) {
        front->~QueuedEntry();
        ++front;
        if (front >= frontBlock->End())
            BSTObjectArena_RemoveHeadPage_BSTObjectArenaHeapAlignAlloc(this, abFreeMemory);
        --count;
    }
    while (frontBlock)
        BSTObjectArena_RemoveHeadPage_BSTObjectArenaHeapAlignAlloc(this, abFreeMemory);
    self = this;
    unk10 = 0;
    unk20 = 0;
    front = 0;
    if (abFreeMemory) {
        while (spareBlocks) {
            QueueBlock* block = spareBlocks;
            QueueBlock* next = spareBlocks->next;
            delete block;
            spareBlocks = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_Clear_BSTObjectArenaHeapAlignAlloc

// @f4 0x140819590  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_CharacterData_BSTObjectArenaScrapAlignAlloc_16_32_Clear {

void BSFixedString_dtor(BSFixedString* string);
void BSTArrayBase_dtor(BSTArrayBase* array);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// src: reasoned name for the array members destroyed with CharacterData.
struct CharacterAnimationArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void Destroy()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }
};

// src: PC_PDB_2019
struct __declspec(align(16)) CharacterData {
    std::aligned_storage<0x100, 16>::type animationData;
    BSFixedString characterName;
    std::aligned_storage<8, 8>::type characterState;
    CharacterAnimationArray animations;
    BSFixedString eventName;
    std::aligned_storage<0x18, 8>::type playbackData;

    ~CharacterData()
    {
        BSFixedString_dtor(&eventName);
        animations.Destroy();
        BSFixedString_dtor(&characterName);
    }
};

// src: PC_PDB_2019
template <int Alignment>
struct BSTObjectArenaScrapAlignAlloc {
    ScrapHeap* pHeap;

    void Deallocate(void* page) { pHeap->Deallocate(page); }
};

// src: PC_PDB_2019
template <class T, class Allocator, int PageSize>
class BSTObjectArena : private Allocator {
public:
    void Clear(bool abFreeMemory);

private:
    struct Page {
        T objects[PageSize];
        Page* pNext;
    };

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;

    void RemoveHeadPage(bool abFreeMemory, Page* page, Page*& nextLink)
    {
        Page* next = nextLink;
        if (page == pCurr) {
            pCurrAddPos = nullptr;
            pCurrHeadPos = nullptr;
            ppTail = &pHead;
            pCurr = nullptr;
        } else {
            pCurrHeadPos = reinterpret_cast<char*>(next);
        }

        if (abFreeMemory) {
            this->Deallocate(page);
        } else {
            nextLink = pAvail;
            pAvail = pHead;
        }
        pHead = next;
    }
};

// src: PC_PDB_2019 0x140819590
template <>
void BSTObjectArena<CharacterData, BSTObjectArenaScrapAlignAlloc<16>, 32>::Clear(bool abFreeMemory)
{
    while (Size) {
        reinterpret_cast<CharacterData*>(pCurrHeadPos)->~CharacterData();
        Page* page = pHead;
        Page*& nextLink = page->pNext;
        pCurrHeadPos += sizeof(CharacterData);
        if (pCurrHeadPos >= reinterpret_cast<char*>(&nextLink)) {
            RemoveHeadPage(abFreeMemory, page, nextLink);
        }
        --Size;
    }

    while (pHead) {
        Page* page = pHead;
        Page* next = pHead->pNext;
        if (pHead == pCurr) {
            pCurrAddPos = nullptr;
            pCurrHeadPos = nullptr;
            ppTail = &pHead;
            pCurr = nullptr;
        } else {
            pCurrHeadPos = reinterpret_cast<char*>(next);
        }

        if (abFreeMemory) {
            this->Deallocate(pHead);
        } else {
            pHead->pNext = pAvail;
            pAvail = pHead;
        }
        pHead = next;
    }

    pCurr = nullptr;
    pCurrAddPos = nullptr;
    pCurrHeadPos = nullptr;
    ppTail = &pHead;

    if (abFreeMemory) {
        while (pAvail) {
            Page* next = pAvail->pNext;
            this->Deallocate(pAvail);
            pAvail = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_CharacterData_BSTObjectArenaScrapAlignAlloc_16_32_Clear

// @f4 0x140819740  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_SubgraphIdentifier_BGSSynchronizedAnimationManager {
// One page of the arena: 32 tuples of 96 bytes, then the link that chains pages together.  // src: CommonLibF4
struct SceneEventPage {
	char buffer[0xC00];        // 32 * sizeof(BSTTuple<SubgraphIdentifier, SceneEventData>)
	SceneEventPage* pNext;     // src: PDB 1.10.155
};

// BSTObjectArena<BSTTuple<SubgraphIdentifier, BGSSynchronizedAnimationManager::SceneEventData>,
//                BSTObjectArenaScrapAlignAlloc<16>, 32>  // src: PDB 1.10.155
struct SceneEventTupleArena {
	void ClearFront(bool abFreeMemory);  // src: PDB 1.10.155

	char pad_00[0x08];         // BSTObjectArenaScrapAlignAlloc<16>: scrap heap pointer  // src: CommonLibF4
	SceneEventPage* pHead;     // 08 // src: PDB 1.10.155
	char pad_10[0x20];         // next-link tail, page tail, free list, end-of-lifetime pointer
	char* pCurrHeadPos;        // 30 // src: PDB 1.10.155
	int Size;                  // 38 // src: PDB 1.10.155
};

// BSTObjectArena<...>::RemoveHeadPage  // src: PDB 1.10.155
void BSTObjectArena_RemoveHeadPage_SubgraphIdentifier_BGSSynchronizedAnimationManager_SceneEventData(SceneEventTupleArena* pArena, bool abFreeMemory);

// BSFixedString::~BSFixedString  // src: PDB 1.10.155
void BSFixedString_dtor(char* pString);

// Frees the front element of the arena: runs the tuple's BSFixedString destructor, steps over the
// 96-byte tuple and returns the page once its last element is consumed.
void SceneEventTupleArena::ClearFront(bool abFreeMemory)
{
	BSFixedString_dtor(pCurrHeadPos + 88);
	SceneEventPage* pHead = this->pHead;
	this->pCurrHeadPos += 96;
	if (this->pCurrHeadPos >= (char*)&pHead->pNext)
		BSTObjectArena_RemoveHeadPage_SubgraphIdentifier_BGSSynchronizedAnimationManager_SceneEventData(this, abFreeMemory);
	--Size;
}
}   // namespace ns_BSTObjectArena_ClearFront_SubgraphIdentifier_BGSSynchronizedAnimationManager

// @f4 0x140819790  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_BSTObjectArenaHeapAlignAlloc {
// src: modding community (BSFixedString: one pooled string handle).
struct PooledStringHandle {
    void* handle;  // 00
};

void BSFixedString_dtor(PooledStringHandle* string);  // BSFixedString's destructor

// src: reasoned name. One 0x60-byte entry of the stack: two names at +0x58 and +0x0.
struct NamedStackEntry60 {
    PooledStringHandle name00;  // 00
    char unk08[0x50];
    PooledStringHandle name58;  // 58
};

// src: reasoned name. A stack of entries kept in 0xc00-byte blocks: the block at +0x0, the top at +0x28 and
// the count at +0x30.
struct NamedEntryStack60 {
    char* block;  // 00
    char unk08[0x20];
    NamedStackEntry60* top;  // 28
    uint32_t count;  // 30
};

void BSTObjectArena_RemoveHeadPage_BSTObjectArenaHeapAlignAlloc(NamedEntryStack60* stack, bool flag);  // moves to the next block

// src: reasoned name (one instance of a pop template). Destroys the top entry's names, steps past it (moving to the
// next block at the end of this one) and counts one entry less.
void BSTObjectArena_ClearFront_BSTObjectArenaHeapAlignAlloc(NamedEntryStack60* stack, bool abFreeMemory)
{
    NamedStackEntry60* entry = stack->top;
    BSFixedString_dtor(&entry->name58);
    BSFixedString_dtor(&entry->name00);
    stack->top = reinterpret_cast<NamedStackEntry60*>(reinterpret_cast<char*>(stack->top) + 0x60);
    if (reinterpret_cast<char*>(stack->top) >= stack->block + 0xc00) {
        BSTObjectArena_RemoveHeadPage_BSTObjectArenaHeapAlignAlloc(stack, abFreeMemory);
    }
    --stack->count;
}
}   // namespace ns_BSTObjectArena_ClearFront_BSTObjectArenaHeapAlignAlloc

// @f4 0x1408197f0  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_BGSSynchronizedAnimationManager_SceneEventData {
void BSFixedString_dtor(StringHandle** string); // releases a string handle

// One queued entry, 0x60 bytes.
struct QueueEntry
{
    StringHandle* first;  // 0x00
    uint64_t      unk08[10];
    StringHandle* second; // 0x58
};

// A block of 32 entries.
struct QueueBlock
{
    QueueEntry entries[32];
};

struct BlockQueue
{
    void BSTObjectArena_ClearFront_BGSSynchronizedAnimationManager_SceneEventData(bool release);

    uint64_t    unk00;
    QueueBlock* frontBlock; // 0x08
    uint64_t    unk10[4];
    QueueEntry* front;      // 0x30
    uint32_t    count;      // 0x38
};

void BSTObjectArena_RemoveHeadPage_BSTTuple_BSFixedString_BGSSynchronizedAnimationManager(BlockQueue* queue, bool release); // moves on to the next block

// Destroys the front entry and removes it from the queue.
void BlockQueue::BSTObjectArena_ClearFront_BGSSynchronizedAnimationManager_SceneEventData(bool abFreeMemory)
{
    QueueEntry* entry = front;
    BSFixedString_dtor(&entry->second);
    BSFixedString_dtor(&entry->first);
    ++front;
    if (front >= frontBlock->entries + 32)
        BSTObjectArena_RemoveHeadPage_BSTTuple_BSFixedString_BGSSynchronizedAnimationManager(this, abFreeMemory);
    --count;
}
}   // namespace ns_BSTObjectArena_ClearFront_BGSSynchronizedAnimationManager_SceneEventData

// @f4 0x140819850  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_CharacterData {
extern "C" void CharacterData_dtor(void* self);
extern "C" void BSTObjectArena_RemoveHeadPage_CharacterData(void* self, uint8_t flag);

struct BSTObjectArena_ClearFront_CharacterData_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t unk38;
    uint32_t unk3c;
};

extern "C" void BSTObjectArena_ClearFront_CharacterData(BSTObjectArena_ClearFront_CharacterData_Struct* self, uint8_t abFreeMemory)
{
    CharacterData_dtor((void*)self->unk30);
    uint64_t limit = self->unk08 + 0x2a00;
    self->unk30 += 0x150;
    if (self->unk30 >= limit) {
        BSTObjectArena_RemoveHeadPage_CharacterData(self, abFreeMemory);
    }
    --self->unk38;
}
}   // namespace ns_BSTObjectArena_ClearFront_CharacterData

// @f4 0x140819900  bscore/BSTScatterTable.h:209
namespace ns_BSTScatterTableKernel_ConstructEntry_BGSSynchronizedAnimationManager {
void BSFixedString_ctor_2(void* string, const char* text);  // BSFixedString's constructor from text

// src: reasoned name. A name and two values.
struct NamedPair {
    void* name;    // 00
    void* second;  // 08
    void* first;   // 10
};

// src: reasoned name (a constructor in place, written out). Builds the entry, if there is memory for it.
void BSTScatterTableKernel_ConstructEntry_BGSSynchronizedAnimationManager(NamedPair* apEntry, void* apNext, const char* aKey, void* aValue)
{
    if (apEntry) {
        BSFixedString_ctor_2(&apEntry->name, aKey);
        apEntry->first = apNext;
        apEntry->second = aValue;
    }
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_BGSSynchronizedAnimationManager

// @f4 0x140819940  shared/animation/BGSSynchronizedAnimationManager.cpp:213
namespace ns_SyncData_ContainsEvent {
// src: PC_PDB_2019 (class key; an empty aligned heap allocator)
template <unsigned int ALIGN>
struct BSTObjectArenaHeapAlignAlloc
{
};

// src: PC_PDB_2019 (class key)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

// src: PC_PDB_2019 (class key, 0x58 bytes; its members are not read here)
namespace BGSSynchronizedAnimationManager
{
    struct SceneEventData
    {
        uint64_t uiData[11];
    };
}

// src: PC_PDB_2019 (class key; a paged arena with a (current, page) iterator)
template <class T, class Alloc, unsigned int N>
class BSTObjectArena : public Alloc
{
public:
    struct Page
    {
        T aItems[N];
        Page* pNext;
    };

    class const_iterator
    {
    public:
        const_iterator(const T* apCurrent, const Page* apPage) : pCurrent(apCurrent), pPage(apPage) {}
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const_iterator& operator++()
        {
            const T* pPageEnd = pPage->aItems + N;
            ++pCurrent;
            if (pCurrent >= pPageEnd) {
                pPage = pPage->pNext;
                if (pPage)
                    pCurrent = pPage->aItems;
            }
            return *this;
        }
        const T& operator*() const { return *pCurrent; }
        const T* operator->() const { return pCurrent; }
        const T* pCurrent;
        const Page* pPage;
    };

    // Moves a position that has run off the end of its page to the start of the next page.
    static const T* Normalize(const T* apCurrent, const Page* apPage)
    {
        if (apPage && apCurrent >= apPage->aItems + N) {
            apPage = apPage->pNext;   // Q14: the page argument is advanced in place
            if (apPage)
                apCurrent = apPage->aItems;
        }
        return apCurrent;
    }

    const_iterator end() const
    {
        return const_iterator(Normalize(reinterpret_cast<const T*>(pCurrAddPos), pCurr), 0);
    }

    const_iterator begin() const
    {
        return pCurrHeadPos == pCurrAddPos ? end() : const_iterator(pHead ? reinterpret_cast<const T*>(pCurrHeadPos) : 0, pHead);
    }

    Page* pHead;          // +00
    Page** ppTail;        // +08
    Page* pCurr;          // +10
    Page* pAvail;         // +18
    char* pCurrAddPos;    // +20
    char* pCurrHeadPos;   // +28
    unsigned int Size;    // +30
};

// src: PC_PDB_2019 (layout; the lookup map at +0x38 is not used here)
class SyncData
{
public:
    bool ContainsEvent(const BSFixedString& arEventName) const;

    BSTObjectArena<BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData>, BSTObjectArenaHeapAlignAlloc<16>, 32> EventToSceneDataM;   // 00
    uint64_t EventToSceneDataLookup[6];     // 38
    unsigned int EventToSceneCRC;           // 68
};

// src: PC_PDB_2019 0x140819940
bool SyncData::ContainsEvent(const BSFixedString& arEventName) const
{
    typedef BSTObjectArena<BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData>, BSTObjectArenaHeapAlignAlloc<16>, 32> Arena;
    bool bFound = false;
    Arena::const_iterator kIter = EventToSceneDataM.begin();
    while (kIter != EventToSceneDataM.end() && !bFound)
    {
        bFound = (*kIter).first.pData == arEventName.pData;
        ++kIter;
    }
    return bFound;
}
}   // namespace ns_SyncData_ContainsEvent

// @f4 0x140819a10  bscore/BSTObjectArena.h:602
namespace ns_BSTObjectArenaHeapAlignAlloc_16_Deallocate {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_Deallocate(void*, void*, bool);
void MemoryManager_UpdateInitState(void*, void*);

void BSTObjectArenaHeapAlignAlloc_16_Deallocate(void*, void* apBlock)
{
    if (apBlock != 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apBlock, true);
    }
}
}   // namespace ns_BSTObjectArenaHeapAlignAlloc_16_Deallocate

// @f4 0x140819a60  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_uint_SyncData {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_uint_SyncData(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_uint_SyncData

// @f4 0x140819aa0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_SubgraphIdentifier_SyncData {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_SubgraphIdentifier_SyncData(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_SubgraphIdentifier_SyncData

// @f4 0x140819ae0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSSynchronizedAnimationManager {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSSynchronizedAnimationManager(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSSynchronizedAnimationManager

// @f4 0x140819c20  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_BGSSynchronizedAnimationInstance {
class NiRefObject
{
public:
    virtual ~NiRefObject();

    volatile long refCount;  // 08

    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }
};

struct RefObjectPtrArray
{
    NiRefObject** data;  // 00
};

void BSTArray_DestructItems_BGSSynchronizedAnimationInstance(RefObjectPtrArray* a_array, uint32_t aiStartIndex, uint32_t aiCount)
{
    NiRefObject** iter = a_array->data + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i) {
        NiRefObject* object = iter[i];
        if (object) {
            object->DecRefCount();
        }
    }
}
}   // namespace ns_BSTArray_DestructItems_BGSSynchronizedAnimationInstance

// @f4 0x140819d60  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BGSSynchronizedAnimationManager_3 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BGSSynchronizedAnimationManager_3(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BGSSynchronizedAnimationManager_3(TableEntry* apTable, uint32_t aHashValue, const uint32_t& aKey) const {
    TableEntry* res = 0;
    if (apTable) {
        TableEntry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = aKey;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSSynchronizedAnimationManager_3

// @f4 0x140819dc0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_SubgraphIdentifier_SyncData_BGSSynchronizedAnimationManager_2 {

// Hash table with chained buckets ending at a sentinel.
struct ScatterTable {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterEntry* sentinel;

    ScatterEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_SubgraphIdentifier_SyncData_BGSSynchronizedAnimationManager_2(ScatterEntry* entries, uint32_t hash, const uint64_t& key);
};

// Finds the entry for the key in the bucket chain the hash selects.
ScatterEntry* ScatterTable::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_SubgraphIdentifier_SyncData_BGSSynchronizedAnimationManager_2(ScatterEntry* apTable, uint32_t aHashValue, const uint64_t& aKey)
{
    ScatterEntry* found = 0;
    if (apTable) {
        size_t index = aHashValue;
        ScatterEntry* entry = &apTable[index & (capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_SubgraphIdentifier_SyncData_BGSSynchronizedAnimationManager_2

// @f4 0x140819e20  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BGSSynchronizedAnimationManager_4 {
struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BGSSynchronizedAnimationManager_4(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BGSSynchronizedAnimationManager_4(TableEntry* apTable, uint32_t aHashValue, const uint64_t& aKey) const {
    TableEntry* res = 0;
    if (apTable) {
        TableEntry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = aKey;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSSynchronizedAnimationManager_4

// @f4 0x140819e80  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_uint_SyncData {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);  // the CRC32 of a four-byte key

// src: modding community (BSTScatterTable entry: key, value, next link).
struct ScatterEntryU32 {
    uint32_t key;            // 00
    uint32_t pad04;          // 04
    void* value;             // 08
    ScatterEntryU32* next;   // 10  null for an empty slot
};

// src: modding community (BSTScatterTable / BSTHashMap with four-byte keys and pointer values).
struct ScatterTableU32 {
    uint32_t unk00;              // 00
    uint32_t capacity;           // 04  a power of two
    uint32_t free;               // 08
    uint32_t unk0C;              // 0C
    ScatterEntryU32* sentinel;   // 10  ends every chain
    void* unk18;                 // 18
    ScatterEntryU32* entries;    // 20
};

// src: modding community (BSTScatterTable::find with the value copied out, one instance of the template). Looks
// the key up; when it is there, copies its value out and returns true.
bool BSTScatterTableBase_GetAtImpl_uint_SyncData(ScatterTableU32* table, const uint32_t* aKey, void** aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    ScatterEntryU32* found = 0;
    if (table->entries) {
        ScatterEntryU32* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    bool ok = found != 0;
    if (ok) {
        *aValue = found->value;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_uint_SyncData

// @f4 0x140819f10  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_SubgraphIdentifier_SyncData {
void BSCRC32_GenerateCRC_uint64(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool BSTScatterTableBase_GetAtImpl_SubgraphIdentifier_SyncData(HashTable *table, const void **aKey, uint64_t *aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *aValue = found->value;

    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_SubgraphIdentifier_SyncData

// @f4 0x140819fb0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BGSSynchronizedAnimationManager {
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t key, uint32_t seed);
extern "C" void BGSSynchronizedAnimationManager_SceneEventData_operator_assign(void* out, void* value);

// A node of the chained hash table.  src: reasoned name
struct Node
{
    uint64_t m_uKey;    // 0x00
    void* m_pValue;     // 0x08
    Node* m_pNext;      // 0x10
};

// The chained hash table.  src: reasoned name
struct Map
{
    uint32_t m_uField00;  // 0x00
    uint32_t m_uCount;    // 0x04
    uint8_t m_auGap08[8];
    Node* m_pEnd;         // 0x10
    uint8_t m_auGap18[8];
    Node* m_pBuckets;     // 0x20
};

// src: reasoned name — finds the key and copies its value to the output.
bool BSTScatterTableBase_GetAtImpl_BGSSynchronizedAnimationManager(Map* self, uint64_t* aKey, void* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);

    Node* node = NULL;
    Node* bucket = self->m_pBuckets ? &self->m_pBuckets[hash & (self->m_uCount - 1)] : NULL;
    if (bucket && bucket->m_pNext)
    {
        uint64_t key = *aKey;
        do
        {
            if (bucket->m_uKey == key)
            {
                node = bucket;
                break;
            }
            bucket = bucket->m_pNext;
            if (!bucket)
                break;
        } while (bucket != self->m_pEnd);
    }

    bool found = node != NULL;
    if (found)
        BGSSynchronizedAnimationManager_SceneEventData_operator_assign(aValue, node->m_pValue);
    return found;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BGSSynchronizedAnimationManager

// @f4 0x14081a0a0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_uint_SyncData {
struct Entry
{
    char value[0x10];
    Entry* next;          // 0x10: null = slot free
};

// BSTScatterTable bookkeeping.
struct ScatterTable
{
    Entry* BSTScatterTableKernel_GetNewEntry_uint_SyncData(Entry* entries);

    uint32_t pad00;
    uint32_t capacity;              // 0x04
    uint32_t freeCount;             // 0x08
    uint32_t freeIndex;             // 0x0C
};

// Finds a free slot, walking down from the last free index; null when none are free.
Entry* ScatterTable::BSTScatterTableKernel_GetNewEntry_uint_SyncData(Entry* apTable)
{
    Entry* result = 0;
    if (freeCount)
    {
        uint32_t mask = capacity - 1;
        do
        {
            freeIndex = (freeIndex - 1) & mask;
            Entry* entry = &apTable[freeIndex];
            if (!entry->next)
                result = entry;
        } while (!result);
        --freeCount;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_uint_SyncData

// @f4 0x14081a100  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_SubgraphIdentifier_SyncData {
// The same machine code as BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedString,IBSTCreator<IProcedure>*,256,BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>>,256>>::GetNewEntry(BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>*) (0x140011ca0); the declarations below are named after that copy's types.

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<IProcedure>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorIProcedureEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorIProcedureEntry* BSTScatterTableKernel_GetNewEntry_SubgraphIdentifier_SyncData(BSFixedStringIBSTCreatorIProcedureEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIProcedureEntry* BSFixedStringIBSTCreatorIProcedureEntryKernel::BSTScatterTableKernel_GetNewEntry_SubgraphIdentifier_SyncData(BSFixedStringIBSTCreatorIProcedureEntry* apTable)
{
    BSFixedStringIBSTCreatorIProcedureEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_SubgraphIdentifier_SyncData

// @f4 0x14081a160  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSSynchronizedAnimationManager {
// The same machine code as BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedString,IBSTCreator<IProcedure>*,256,BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>>,256>>::GetNewEntry(BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>*) (0x140011ca0); the declarations below are named after that copy's types.

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<IProcedure>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorIProcedureEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorIProcedureEntry* BSTScatterTableKernel_GetNewEntry_BGSSynchronizedAnimationManager(BSFixedStringIBSTCreatorIProcedureEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIProcedureEntry* BSFixedStringIBSTCreatorIProcedureEntryKernel::BSTScatterTableKernel_GetNewEntry_BGSSynchronizedAnimationManager(BSFixedStringIBSTCreatorIProcedureEntry* apTable)
{
    BSFixedStringIBSTCreatorIProcedureEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSSynchronizedAnimationManager

// @f4 0x14081a2c0  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_SubgraphIdentifier_Hash {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_uint64(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSTScatterTableDefaultHashPolicy_SubgraphIdentifier_Hash(Context* context, Key** aKey)
{
    Handle handle;
    BSCRC32_GenerateCRC_uint64(&handle, *aKey, 0);
    return handle.value;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_SubgraphIdentifier_Hash

// @f4 0x14081a3d0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_BSTEventSource {
// A BSTArray on the engine heap, seen as its allocator and base parts.
struct HeapArrayParts {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSTArray<T>::reserve, one instance of the template). Makes room for count items of 0x8 bytes
// through a temporary heap-allocator functor.
void BSTArray_InitialReserve_BSTEventSource(HeapArrayParts* array, uint32_t aiReserveSize)
{
    BSTArrayBase_InitialReserve(&array->base, BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&array->allocator), aiReserveSize, 0x8);
}
}   // namespace ns_BSTArray_InitialReserve_BSTEventSource

// @f4 0x14081a410  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_CharacterData {
// src: RTTI (BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor): an array allocator for 16-byte aligned heap
// blocks, with its functor.
template <uint32_t Alignment>
class BSTAlignedHeapArrayAllocator {
public:
    struct AllocatorFunctor : BSTArrayBase::IAllocatorFunctor {
        AllocatorFunctor(BSTAlignedHeapArrayAllocator* allocator) : allocator(allocator) {}
        bool Allocate(uint32_t count, uint32_t itemSize);
        bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
        void Deallocate();

        BSTAlignedHeapArrayAllocator* allocator;
    };

    void* data;         // 00
    uint32_t capacity;  // 08
};

// A BSTArray on 16-byte aligned heap blocks, seen as its allocator and base parts.
struct AlignedHeapArrayParts {
    BSTAlignedHeapArrayAllocator<16> allocator;  // 00
    BSTArrayBase base;                           // 10
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSTArray<T, BSTAlignedHeapArrayAllocator<16>>::reserve, one instance of the template). Makes
// room for count items of 0x150 bytes through a temporary allocator functor.
void BSTArray_InitialReserve_CharacterData(AlignedHeapArrayParts* array, uint32_t aiReserveSize)
{
    BSTArrayBase_InitialReserve(&array->base, BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor(&array->allocator), aiReserveSize, 0x150);
}
}   // namespace ns_BSTArray_InitialReserve_CharacterData

// @f4 0x14081a4c0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_SynchronizedAnimationSingleton {

extern SynchronizedAnimationSingleton* BSTSingletonSDMBase_pinstanceS_SynchronizedAnimationSingleton;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<SynchronizedAnimationSingleton,BSTSingletonSDMOpStaticBuffer>
struct SynchronizedAnimationSingletonSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void SynchronizedAnimationSingletonSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_SynchronizedAnimationSingleton) {
        BSTSingletonSDMBase_pinstanceS_SynchronizedAnimationSingleton->~SynchronizedAnimationSingleton();
        BSTSingletonSDMBase_pinstanceS_SynchronizedAnimationSingleton = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_SynchronizedAnimationSingleton

// @f4 0x14081a4f0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_SynchronizedAnimationSingleton {

extern SynchronizedAnimationSingleton* BSTSingletonSDMBase_pinstanceS_SynchronizedAnimationSingleton;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<SynchronizedAnimationSingleton,BSTSingletonSDMOpStaticBuffer<SynchronizedAnimationSingleton>>>
struct SynchronizedAnimationSingletonSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void SynchronizedAnimationSingletonSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_SynchronizedAnimationSingleton) {
        BSTSingletonSDMBase_pinstanceS_SynchronizedAnimationSingleton->~SynchronizedAnimationSingleton();
        BSTSingletonSDMBase_pinstanceS_SynchronizedAnimationSingleton = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_SynchronizedAnimationSingleton

// @f4 0x14081a530  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTransformDeltaEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void BSTArray_MoveItems_BSTransformDeltaEvent(PointerArray* array, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    array->MoveItems(array->data, aiDestIndex, aiSrcIndex, aiCount, sizeof(void*));
}
}   // namespace ns_BSTArray_MoveItems_BSTransformDeltaEvent

// @f4 0x14081a560  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BGSSynchronizedAnimationInstance {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void BSTArray_MoveItems_BGSSynchronizedAnimationInstance(PointerArray* array, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    array->MoveItems(array->data, aiDestIndex, aiSrcIndex, aiCount, sizeof(void*));
}
}   // namespace ns_BSTArray_MoveItems_BGSSynchronizedAnimationInstance

// @f4 0x14081a590  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_uint_SyncData {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_uint_SyncData()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_uint_SyncData

// @f4 0x14081a5a0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_SubgraphIdentifier_SyncData {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_SubgraphIdentifier_SyncData()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_SubgraphIdentifier_SyncData

// @f4 0x14081a5b0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSSynchronizedAnimationManager {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BGSSynchronizedAnimationManager()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSSynchronizedAnimationManager

// @f4 0x14081a5c0  bscore/BSTObjectArena.h:66
namespace ns_BSTObjectArena_PageEnd_SubgraphIdentifier {
// src: reasoned name. An owner with an embedded member at +0xc00.
struct MemberOwnerc00 {
    char unk00[0xc00];
    char member[1];  // c00
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* BSTObjectArena_PageEnd_SubgraphIdentifier(MemberOwnerc00* apPage)
{
    return apPage->member;
}
}   // namespace ns_BSTObjectArena_PageEnd_SubgraphIdentifier

// @f4 0x14081a5d0  bscore/BSTObjectArena.h:66
namespace ns_BSTObjectArena_PageEnd_BSTObjectArenaHeapAlignAlloc {
// src: reasoned name. An owner with an embedded member at +0xc00.
struct MemberOwnerc00 {
    char unk00[0xc00];
    char member[1];  // c00
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* BSTObjectArena_PageEnd_BSTObjectArenaHeapAlignAlloc(MemberOwnerc00* apPage)
{
    return apPage->member;
}
}   // namespace ns_BSTObjectArena_PageEnd_BSTObjectArenaHeapAlignAlloc

// @f4 0x14081a5e0  bscore/BSTObjectArena.h:66
namespace ns_BSTObjectArena_PageEnd_BSFixedString_BGSSynchronizedAnimationManager {
// src: reasoned name. An owner with an embedded member at +0xc00.
struct MemberOwnerc00 {
    char unk00[0xc00];
    char member[1];  // c00
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* BSTObjectArena_PageEnd_BSFixedString_BGSSynchronizedAnimationManager(MemberOwnerc00* apPage)
{
    return apPage->member;
}
}   // namespace ns_BSTObjectArena_PageEnd_BSFixedString_BGSSynchronizedAnimationManager

// @f4 0x14081a5f0  bscore/BSTObjectArena.h:66
namespace ns_BSTObjectArena_CharacterData_BSTObjectArenaScrapAlignAlloc_16_32_PageEnd {
// src: reasoned name. An owner with an embedded member at +0x2a00.
struct MemberOwner2a00 {
    char unk00[0x2a00];
    char member[1];  // 2a00
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* BSTObjectArena_CharacterData_BSTObjectArenaScrapAlignAlloc_16_32_PageEnd(MemberOwner2a00* apPage)
{
    return apPage->member;
}
}   // namespace ns_BSTObjectArena_CharacterData_BSTObjectArenaScrapAlignAlloc_16_32_PageEnd

// @f4 0x14081a600  bscore/BSTObjectArena.h:68
namespace ns_BSTObjectArena_PageEndT_SubgraphIdentifier {
// src: reasoned name. An owner with an embedded member at +0xc00.
struct MemberOwnerc00 {
    char unk00[0xc00];
    char member[1];  // c00
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* BSTObjectArena_PageEndT_SubgraphIdentifier(MemberOwnerc00* apPage)
{
    return apPage->member;
}
}   // namespace ns_BSTObjectArena_PageEndT_SubgraphIdentifier

// @f4 0x14081a610  bscore/BSTObjectArena.h:68
namespace ns_BSTObjectArena_PageEndT_BSTObjectArenaHeapAlignAlloc {
// src: reasoned name. An owner with an embedded member at +0xc00.
struct MemberOwnerc00 {
    char unk00[0xc00];
    char member[1];  // c00
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* BSTObjectArena_PageEndT_BSTObjectArenaHeapAlignAlloc(MemberOwnerc00* apPage)
{
    return apPage->member;
}
}   // namespace ns_BSTObjectArena_PageEndT_BSTObjectArenaHeapAlignAlloc

// @f4 0x14081a620  bscore/BSTObjectArena.h:68
namespace ns_BSTObjectArena_PageEndT_BSFixedString_BGSSynchronizedAnimationManager {
// src: reasoned name. An owner with an embedded member at +0xc00.
struct MemberOwnerc00 {
    char unk00[0xc00];
    char member[1];  // c00
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* BSTObjectArena_PageEndT_BSFixedString_BGSSynchronizedAnimationManager(MemberOwnerc00* apPage)
{
    return apPage->member;
}
}   // namespace ns_BSTObjectArena_PageEndT_BSFixedString_BGSSynchronizedAnimationManager

// @f4 0x14081a630  bscore/BSTObjectArena.h:68
namespace ns_BSTObjectArena_PageEndT_CharacterData {
// src: reasoned name. An owner with an embedded member at +0x2a00.
struct MemberOwner2a00 {
    char unk00[0x2a00];
    char member[1];  // 2a00
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* BSTObjectArena_PageEndT_CharacterData(MemberOwner2a00* apPage)
{
    return apPage->member;
}
}   // namespace ns_BSTObjectArena_PageEndT_CharacterData

// @f4 0x14081a640  bsanimation/AnimationClipDataSingleton.h:347
// src: reasoned name. An owner with an embedded member at +0x28.
struct MemberOwner28 {
    char unk00[0x28];
    char member[1];  // 28
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* BoundAnimationData_QAnimationFilepath(MemberOwner28* owner)
{
    return owner->member;
}

// @f4 0x14081a650  bscore/bsthashmap.h:216
namespace ns_BSTHashMapBase_QContainsKey_SyncData {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_QContainsKeyImpl_SyncData(void*);

void BSTHashMapBase_QContainsKey_SyncData(Object* apArg1)
{
    BSTScatterTableBase_QContainsKeyImpl_SyncData(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_QContainsKey_SyncData

// @f4 0x14081a660  bscore/BSTScatterTable.h:360
namespace ns_BSTScatterTableKernel_QContainsKey_SyncData {

struct HashTableHeader
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool BSTScatterTableKernel_QContainsKey_SyncData(HashTableHeader* table, HashEntry* apTable, unsigned int auiHashValue, const unsigned long long* aKey)
{
    HashEntry* found = 0;
    if (apTable) {
        HashEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace ns_BSTScatterTableKernel_QContainsKey_SyncData

// @f4 0x14081a6d0  bscore/BSTScatterTable.h:1138
namespace ns_BSTScatterTableBase_QContainsKeyImpl_SyncData {
// Folds an eight-byte value into a CRC-32 hash, writing the result.
void BSCRC32_GenerateCRC_uint64(unsigned int* a_result, unsigned __int64 a_value, unsigned int a_seed);

// One entry of the scatter table: the key, its value and the next entry of the chain (none marks a free slot).
struct ScatterEntry
{
	unsigned __int64 m_key;           // 00
	unsigned __int64 m_value;         // 08
	ScatterEntry* m_next;   // 10
};

// A scatter (open hash) table keyed by an eight-byte value: the capacity at +4 (a power of two), the chain end marker
// at +0x10 and the entries at +0x20.
struct ScatterTable
{
	unsigned int m_unk00;                  // 00
	unsigned int m_capacity;               // 04
	unsigned int m_free;                   // 08
	unsigned int m_good;                   // 0C
	ScatterEntry* m_sentinel;    // 10
	void* m_unk18;                         // 18
	ScatterEntry* m_entries;     // 20

	bool BSTScatterTableBase_QContainsKeyImpl_SyncData(const unsigned __int64& a_key) const;
};

// Whether the table holds the key.
bool ScatterTable::BSTScatterTableBase_QContainsKeyImpl_SyncData(const unsigned __int64& aKey) const
{
	unsigned int hash;
	BSCRC32_GenerateCRC_uint64(&hash, aKey, 0);
	ScatterEntry* found = 0;
	if (m_entries)
	{
		ScatterEntry* entry = &m_entries[hash & (m_capacity - 1)];
		if (entry && entry->m_next)
		{
			do
			{
				if (entry->m_key == aKey)
				{
					found = entry;
					break;
				}
				entry = entry->m_next;
				if (!entry)
					break;
			} while (entry != m_sentinel);
		}
	}
	return found ? true : false;
}
}   // namespace ns_BSTScatterTableBase_QContainsKeyImpl_SyncData

// @f4 0x14081a910  bscore/bstevent.h:131
namespace ns_BSTEventSource_BSTransformDeltaEvent_RegisterSink {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_BSTransformDeltaEvent_RegisterSink(RegistrationLists* lists, void* pSink)
{
	if (!pSink)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(pSink);
	else
		lists->inactive.AddUnique(pSink);
	uint32_t index = lists->pending.Find(pSink);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace ns_BSTEventSource_BSTransformDeltaEvent_RegisterSink

// @f4 0x14081aac0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_uint_SyncData {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_BSTScatterTableBase_Rehash_uint_SyncData
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    Entry_BSTScatterTableBase_Rehash_uint_SyncData* next;
};

struct Table_BSTScatterTableBase_Rehash_uint_SyncData
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_uint_SyncData* entries;
};

void BSTScatterTableKernel_SetAt_SyncData_BSTScatterTableHeapAllocator(Table_BSTScatterTableBase_Rehash_uint_SyncData* table, Entry_BSTScatterTableBase_Rehash_uint_SyncData* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_uint_SyncData* source);

void BSTScatterTableBase_Rehash_uint_SyncData(Table_BSTScatterTableBase_Rehash_uint_SyncData* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_BSTScatterTableBase_Rehash_uint_SyncData* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_uint_SyncData* entries = (Entry_BSTScatterTableBase_Rehash_uint_SyncData*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_uint_SyncData), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_BSTScatterTableBase_Rehash_uint_SyncData* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_2(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_SyncData_BSTScatterTableHeapAllocator(table, table->entries, hash, e);
            }
            ++e;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_uint_SyncData

// @f4 0x14081abd0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_SubgraphIdentifier_SyncData {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_SubgraphIdentifier_SyncData_BSTScatterTableHeapAllocator(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_SubgraphIdentifier_SyncData();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_SubgraphIdentifier_SyncData() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_SubgraphIdentifier_SyncData_BSTScatterTableHeapAllocator(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_SubgraphIdentifier_SyncData

// @f4 0x14081ace0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BGSSynchronizedAnimationManager {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_BGSSynchronizedAnimationManager_2(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_BGSSynchronizedAnimationManager();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_BGSSynchronizedAnimationManager() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_BGSSynchronizedAnimationManager_2(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSSynchronizedAnimationManager

// @f4 0x14081ae10  bscore/BSTArray.inl:1040
namespace ns_BSTArray_Remove_BGSSynchronizedAnimationInstance {
struct BGSSynchronizedAnimationInstance {
    virtual void* Destroy(uint32_t flags) = 0;
    uint32_t uiRefCount;
};

struct RefArray {
    BGSSynchronizedAnimationInstance** data;
    uint32_t capacity;
    uint32_t pad_0c;
    BSTArrayBase base;
};

static inline void Release(BGSSynchronizedAnimationInstance* object)
{
    if (object && _InterlockedDecrement(reinterpret_cast<long*>(&object->uiRefCount)) == 0)
        object->Destroy(1);
}

// Removes a run of reference-counted elements from an array, releasing them.
void BSTArray_Remove_BGSSynchronizedAnimationInstance(RefArray* array, uint32_t aiIndex, uint32_t aiHowMany)
{
    if (aiHowMany == array->base.size) {
        BGSSynchronizedAnimationInstance** item = array->data;
        if (item) {
            if (array->base.size != 0) {
                for (uint64_t remaining = array->base.size; remaining != 0; ++item, --remaining)
                    Release(*item);
            }
            array->base.size = 0;
        }
    } else {
        BGSSynchronizedAnimationInstance** item = array->data + aiIndex;
        if (aiHowMany != 0) {
            for (uint64_t remaining = aiHowMany; remaining != 0; ++item, --remaining)
                Release(*item);
        }
        array->base.MoveItems(array->data, aiIndex, aiIndex + aiHowMany, array->base.size - aiIndex - aiHowMany, 8);
        array->base.size -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_Remove_BGSSynchronizedAnimationInstance

// @f4 0x14081af00  bscore/BSTArray.inl:1076
namespace ns_BSTArray_RemoveAt_BGSSynchronizedAnimationInstance {
class BGSSynchronizedAnimationInstance;

struct BSTSmartPointerIntrusiveRefCount;

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T, class RefCount>
class BSTSmartPointer
{
public:
    T* object;
};

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // src: PC_PDB_2019
    void Remove(uint32_t index, uint32_t count);

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x14081af00
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> aWhere)
{
    uint32_t index = IndexOf(aWhere);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<BSTSmartPointer<BGSSynchronizedAnimationInstance, BSTSmartPointerIntrusiveRefCount> > BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<BSTSmartPointer<BGSSynchronizedAnimationInstance, BSTSmartPointerIntrusiveRefCount> >);
}   // namespace ns_BSTArray_RemoveAt_BGSSynchronizedAnimationInstance

// @f4 0x14081af70  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_BSTransformDeltaEvent {
void BSTArray_RemoveFast_BSTransformDeltaEvent(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_BSTransformDeltaEvent

// @f4 0x14081afd0  bscore/BSTArray.inl:1121
namespace ns_BSTArray_RemoveFast_BSTSmartPointer_BGSSynchronizedAnimationInstance_BSTSmartPointerIntrusiveRefCount_BSTArrayIterator {
// One entry of the synchronized-animation array: an intrusive smart pointer.  // src: PDB 1.10.155
struct SyncAnimationRef
{
    void* pPtr;
};

// Points at the element to remove.  // src: PDB 1.10.155
template <class T>
struct BSTArrayIterator
{
    T* pCurrent;
};

// The byte distance from the buffer, narrowed when passed to the element helpers.  // src: PDB 1.10.155
struct ArrayIndex
{
    __int64 value;
    ArrayIndex(__int64 v) : value(v) {}
    operator uint32_t() const { return (uint32_t)value; }
};

// The array keeps the allocator block then the element count.  // src: PDB 1.10.155
struct SyncAnimArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

// Removes a run of elements beginning at the given index.  // src: PDB 1.10.155
void BSTArray_RemoveFast_BSTSmartPointer_BGSSynchronizedAnimationInstance(void* self, uint32_t index, uint32_t count);

// Remove the element at aWhere and return an iterator for the next element.  // src: PC_PDB_2019 0x14081afd0
BSTArrayIterator<SyncAnimationRef>* BSTArray_RemoveFast_BGSSynchronizedAnimationInstance_BSTArrayIterator(SyncAnimArray* arr,
                                                  BSTArrayIterator<SyncAnimationRef>* result,
                                                  const BSTArrayIterator<SyncAnimationRef>& aWhere)
{
    SyncAnimationRef* items = (SyncAnimationRef*)arr->data;
    ArrayIndex index = ((__int64)aWhere.pCurrent - (__int64)items) >> 3;

    BSTArray_RemoveFast_BSTSmartPointer_BGSSynchronizedAnimationInstance(arr, (uint32_t)index, 1);

    if (arr->size == 0)
        result->pCurrent = nullptr;
    else
        result->pCurrent = (SyncAnimationRef*)arr->data + (uint32_t)index;
    return result;
}
}   // namespace ns_BSTArray_RemoveFast_BSTSmartPointer_BGSSynchronizedAnimationInstance_BSTSmartPointerIntrusiveRefCount_BSTArrayIterator

// @f4 0x14081b040  bscore/BSTArray.inl:1146
struct Ref {
    void* vtbl;
    volatile long refCount;
    void Delete(int d) {
        typedef void (__fastcall *Fn)(void*, int);
        (*(Fn**)this)[0](this, d);
    }
};

struct Ptr {
    Ref* p;
    ~Ptr() {
        Ref* r = p;
        if (r && _InterlockedDecrement(&r->refCount) == 0) {
            r->Delete(1);
        }
    }
};

struct Arr {
    Ptr* data;
    uint32_t pad08;
    uint32_t cap;
    uint32_t size;

    // src: reasoned name
    void __fastcall RemoveRange(uint32_t idx, uint32_t count);
};

void __fastcall Arr::RemoveRange(uint32_t idx, uint32_t count) {
    uint32_t tail = size - idx - count;
    uint32_t moveCnt = count;
    if (tail < count) {
        moveCnt = tail;
    }
    Ptr* p = &data[idx];
    if (count) {
        uint64_t i = count;
        do {
            p->~Ptr();
            ++p;
            --i;
        } while (i);
    }
    ((BSTArrayBase*)&size)->MoveItems(data, idx, size - moveCnt, moveCnt, 8);
    size -= count;
}

// @f4 0x14081b100  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_SubgraphIdentifier_BGSSynchronizedAnimationManager_SceneEventData {

// The page allocator of an object arena: aligned pages from the scrap heap.  src: modding community (Buffout 4 PDB)
template <uint32_t ALIGN>
class BSTObjectArenaScrapAlignAlloc {
public:
    void Deallocate(void* block) { heap->Deallocate(block); }

    ScrapHeap* heap;  // src: reasoned (the pointer the free call is made on)
};

// A stand-in for BSTTuple<SubgraphIdentifier,BGSSynchronizedAnimationManager::SceneEventData> (96 bytes, read from the page size).  src: reasoned
struct BSTTupleSubgraphIdentifierBGSSynchronizedAnimationManager_SceneEventDataItem {
    uint8_t bytes[0x60];
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: modding community (Buffout 4 PDB)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    void RemoveHeadPage(bool freePage);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Removes the first page; frees it, or keeps it for reuse.  src: modding community (Buffout 4 PDB)
template <>
void BSTObjectArena<BSTTupleSubgraphIdentifierBGSSynchronizedAnimationManager_SceneEventDataItem, BSTObjectArenaScrapAlignAlloc<16>, 32>::RemoveHeadPage(bool abFreeMemory)
{
    Page* page = head;
    Page* next = page->next;
    if (page == last) {
        tail = &head;
        back = 0;
        front = 0;
        last = 0;
    } else {
        front = next->items;
    }
    if (abFreeMemory) {
        Deallocate(page);
        head = next;
    } else {
        page->next = freePages;
        freePages = head;
        head = next;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_SubgraphIdentifier_BGSSynchronizedAnimationManager_SceneEventData

// @f4 0x14081b180  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_BSTObjectArenaHeapAlignAlloc {
// addr: 0x14081b180

class MemoryManager
{
protected:
    static void MemoryManager_UpdateInitState(char* apInstance, unsigned int* apState);
public:
    void MemoryManager_Deallocate(void* apMemory, bool abAligned);
    static void FreeAligned(void* apMemory)
    {
        if (apMemory)
        {
            extern unsigned int MemoryManager_Instance_uiinitFence;
            extern MemoryManager MemoryManager_Instance_cbuffer;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState((char*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Instance_cbuffer.MemoryManager_Deallocate(apMemory, true);
        }
    }
};

struct SceneEventPage
{
    char data[0xc00];
    SceneEventPage* pNext;
};

class SceneEventArena
{
public:
    void BSTObjectArena_RemoveHeadPage_BSTObjectArenaHeapAlignAlloc(bool abFreeMemory);

    SceneEventPage* pHead;
    SceneEventPage** ppTail;
    SceneEventPage* pCurr;
    SceneEventPage* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

// src: Fallout object arena page removal (PC_PDB_2019 0x14081b180)
void SceneEventArena::BSTObjectArena_RemoveHeadPage_BSTObjectArenaHeapAlignAlloc(bool abFreeMemory)
{
    SceneEventPage* head = pHead;
    SceneEventPage* next = pHead->pNext;
    if (head == pCurr)
    {
        ppTail = &pHead;
        pCurrAddPos = 0;
        pCurrHeadPos = 0;
        pCurr = 0;
    }
    else
    {
        pCurrHeadPos = (char*)next;
    }
    if (abFreeMemory)
    {
        MemoryManager::FreeAligned(head);
    }
    else
    {
        head->pNext = pAvail;
        pAvail = pHead;
    }
    pHead = next;
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BSTObjectArenaHeapAlignAlloc

// @f4 0x14081b230  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_BSTTuple_BSFixedString_BGSSynchronizedAnimationManager {

// The page allocator of an object arena: aligned pages from the scrap heap.  src: modding community (Buffout 4 PDB)
template <uint32_t ALIGN>
class BSTObjectArenaScrapAlignAlloc {
public:
    void Deallocate(void* block) { heap->Deallocate(block); }

    ScrapHeap* heap;  // src: reasoned (the pointer the free call is made on)
};

// A stand-in for BSTTuple<BSFixedString,BGSSynchronizedAnimationManager::SceneEventData> (96 bytes, read from the page size).  src: reasoned
struct BSTTupleBSFixedStringBGSSynchronizedAnimationManager_SceneEventDataItem {
    uint8_t bytes[0x60];
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: modding community (Buffout 4 PDB)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    void RemoveHeadPage(bool freePage);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Removes the first page; frees it, or keeps it for reuse.  src: modding community (Buffout 4 PDB)
template <>
void BSTObjectArena<BSTTupleBSFixedStringBGSSynchronizedAnimationManager_SceneEventDataItem, BSTObjectArenaScrapAlignAlloc<16>, 32>::RemoveHeadPage(bool abFreeMemory)
{
    Page* page = head;
    Page* next = page->next;
    if (page == last) {
        tail = &head;
        back = 0;
        front = 0;
        last = 0;
    } else {
        front = next->items;
    }
    if (abFreeMemory) {
        Deallocate(page);
        head = next;
    } else {
        page->next = freePages;
        freePages = head;
        head = next;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BSTTuple_BSFixedString_BGSSynchronizedAnimationManager

// @f4 0x14081b2b0  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_CharacterData {

// The page allocator of an object arena: aligned pages from the scrap heap.  src: modding community (Buffout 4 PDB)
template <uint32_t ALIGN>
class BSTObjectArenaScrapAlignAlloc {
public:
    void Deallocate(void* block) { heap->Deallocate(block); }

    ScrapHeap* heap;  // src: reasoned (the pointer the free call is made on)
};


// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: modding community (Buffout 4 PDB)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    void RemoveHeadPage(bool freePage);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Removes the first page; frees it, or keeps it for reuse.  src: modding community (Buffout 4 PDB)
template <>
void BSTObjectArena<CharacterData, BSTObjectArenaScrapAlignAlloc<16>, 32>::RemoveHeadPage(bool abFreeMemory)
{
    Page* page = head;
    Page* next = page->next;
    if (page == last) {
        tail = &head;
        back = 0;
        front = 0;
        last = 0;
    } else {
        front = next->items;
    }
    if (abFreeMemory) {
        Deallocate(page);
        head = next;
    } else {
        page->next = freePages;
        freePages = head;
        head = next;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_CharacterData

// @f4 0x14081b330  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_SubgraphIdentifier_BGSSynchronizedAnimationManager {
// src: reasoned name. The heap the pool takes its blocks from; 0x141b13f70 is its Allocate(size, alignment).
class ScrapHeap {
public:
    void* ScrapHeap_Allocate(size_t size, uint32_t alignment);
};

// src: reasoned name. One pool block: 32 items of 0x60 bytes, then the link to the next block.
struct PoolBlock60 {
    char items[0xc00];  // 000
    PoolBlock60* next;  // c00
};

// src: reasoned name. A pool of 0x60-byte items carved out of linked blocks.
struct ItemPool60 {
    ScrapHeap* heap;            // 00
    void* unk08;               // 08
    PoolBlock60** tail;        // 10  link field of the last block
    PoolBlock60* current;      // 18  block items are taken from
    PoolBlock60* freeBlocks;   // 20  blocks to reuse
    char* cursor;              // 28  next free item in the current block
    PoolBlock60* first;        // 30
    uint32_t count;            // 38
};

// src: reasoned name. Returns room for one more item, starting a new block (reused or from the heap) when the
// current one is full.
void* BSTObjectArena_Reserve_SubgraphIdentifier_BGSSynchronizedAnimationManager(ItemPool60* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 0xc00) {
        PoolBlock60* block = pool->freeBlocks;
        if (block) {
            pool->freeBlocks = block->next;
        } else {
            block = static_cast<PoolBlock60*>(pool->heap->ScrapHeap_Allocate(sizeof(PoolBlock60), 0x10));
        }
        if (block) {
            block->next = 0;
            *pool->tail = block;
            pool->tail = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    char* item = pool->cursor;
    ++pool->count;
    pool->cursor = item + 0x60;
    return item;
}
}   // namespace ns_BSTObjectArena_Reserve_SubgraphIdentifier_BGSSynchronizedAnimationManager

// @f4 0x14081b3c0  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_BSTObjectArenaHeapAlignAlloc {
struct MemoryManager;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// src: reasoned name (the global memory manager and its init state)
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

// src: reasoned name
struct Item {
    char unknown000[0x60];
};

// 32 items plus a link to the next block.  src: reasoned name
struct Block {
    Item items[32];
    Block* next;
};

// src: reasoned name
struct ItemPool {
    void* unknown000;
    Block** tail;
    Block* current;
    Block* free;
    Item* next;
    Block* first;
    uint32_t count;
};

// Hands out the next item, taking a new block when the current one is full.  src: reasoned name
Item* BSTObjectArena_Reserve_BSTObjectArenaHeapAlignAlloc(ItemPool* pool)
{
    if (!pool->current || pool->next == (Item*)&pool->current->next) {
        Block* block = pool->free;
        if (block) {
            pool->free = block->next;
        } else {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            block = (Block*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(Block), 0x10, true);
        }
        if (block) {
            block->next = 0;
            *pool->tail = block;
            pool->tail = &block->next;
        }
        pool->current = block;
        pool->next = (Item*)block;
        if (!pool->first)
            pool->first = block;
    }
    Item* item = pool->next;
    ++pool->count;
    pool->next = item + 1;
    return item;
}
}   // namespace ns_BSTObjectArena_Reserve_BSTObjectArenaHeapAlignAlloc

// @f4 0x14081b480  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_BGSSynchronizedAnimationManager_SceneEventData {
// src: reasoned name. The heap the pool takes its blocks from; 0x141b13f70 is its Allocate(size, alignment).
class ScrapHeap {
public:
    void* ScrapHeap_Allocate(size_t size, uint32_t alignment);
};

// src: reasoned name. One pool block: 32 items of 0x60 bytes, then the link to the next block.
struct PoolBlock60 {
    char items[0xc00];  // 000
    PoolBlock60* next;  // c00
};

// src: reasoned name. A pool of 0x60-byte items carved out of linked blocks.
struct ItemPool60 {
    ScrapHeap* heap;            // 00
    void* unk08;               // 08
    PoolBlock60** tail;        // 10  link field of the last block
    PoolBlock60* current;      // 18  block items are taken from
    PoolBlock60* freeBlocks;   // 20  blocks to reuse
    char* cursor;              // 28  next free item in the current block
    PoolBlock60* first;        // 30
    uint32_t count;            // 38
};

// src: reasoned name. Returns room for one more item, starting a new block (reused or from the heap) when the
// current one is full.
void* BSTObjectArena_Reserve_BGSSynchronizedAnimationManager_SceneEventData(ItemPool60* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 0xc00) {
        PoolBlock60* block = pool->freeBlocks;
        if (block) {
            pool->freeBlocks = block->next;
        } else {
            block = static_cast<PoolBlock60*>(pool->heap->ScrapHeap_Allocate(sizeof(PoolBlock60), 0x10));
        }
        if (block) {
            block->next = 0;
            *pool->tail = block;
            pool->tail = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    char* item = pool->cursor;
    ++pool->count;
    pool->cursor = item + 0x60;
    return item;
}
}   // namespace ns_BSTObjectArena_Reserve_BGSSynchronizedAnimationManager_SceneEventData

// @f4 0x14081b510  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_CharacterData_BSTObjectArenaScrapAlignAlloc_16_32_Reserve {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    Object6* m10; // +0x10
    Object2* m18; // +0x18
    Object3* m20; // +0x20
    Object7* m28; // +0x28
    void* m30; // +0x30
    int m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x2a00];
    unsigned char m2a00; // +0x2a00
};

struct Object3
{
    uint8_t pad0[0x2a00];
    void* m2a00; // +0x2a00
};

struct Object4
{
    uint8_t pad0[0x2a00];
    unsigned char m2a00; // +0x2a00
};

struct Object5
{
    void* m0; // +0x0
};

struct Object6
{
    void* m0; // +0x0
};

struct Object7
{
    uint8_t pad0[0x150];
    unsigned char m150; // +0x150
};

void* ScrapHeap_Allocate(void*, int, int);

void* BSTObjectArena_CharacterData_BSTObjectArenaScrapAlignAlloc_16_32_Reserve(Object* apArg1)
{
    void* value;
    void* result;
    Object5* sub;
    void* value6;
    Object7* value8;
    if (apArg1->m18 != 0)
    {
        if (apArg1->m28 != (void*)&apArg1->m18->m2a00)
        {
            goto L_7b;
        }
    }
    Object4* value3;
    void* value4;
    if (apArg1->m20 != 0)
    {
        value = apArg1->m20;
        apArg1->m20 = (Object3*)apArg1->m20->m2a00;
        value3 = (Object4*)value;
        value4 = apArg1->m20->m2a00;
    }
    else
    {
        result = ScrapHeap_Allocate(apArg1->m0, 0x2a08, 0x10);
        value3 = (Object4*)result;
        value4 = result;
    }
    if (value3 != 0)
    {
        sub = (Object5*)&value3->m2a00;
        sub->m0 = 0;
        value6 = apArg1->m10;
        apArg1->m10->m0 = value3;
        apArg1->m10 = (Object6*)sub;
    }
    apArg1->m18 = (Object2*)value3;
    apArg1->m28 = (Object7*)value3;
    if (apArg1->m30 == 0)
    {
        apArg1->m30 = value3;
    }
    L_7b: ;
    value8 = apArg1->m28;
    ++apArg1->m38;
    apArg1->m28 = (Object7*)&value8->m150;
    return value8;
}
}   // namespace ns_BSTObjectArena_CharacterData_BSTObjectArenaScrapAlignAlloc_16_32_Reserve

// @f4 0x14081b5b0  bscore/BSTArray.inl:451
namespace ns_BSTArray_SetAllocSize_BGSSynchronizedAnimationInstance {
// A BSTArray on the engine heap (allocator first, then the count).
struct HeapArrayForResize : public BSTArrayHeapAllocator, public BSTArrayBase {
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity,
                   uint32_t count, uint32_t itemSize);  // sets the capacity for count items

// src: reasoned name (one instance of a BSTArray template). Passes the current capacity and the wanted count of
// 0x8-byte items to 0x141b10f40 with a heap-allocator functor.
void BSTArray_SetAllocSize_BGSSynchronizedAnimationInstance(HeapArrayForResize* array, uint32_t aiAllocSize)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    BSTArrayBase_SetAllocSize(&(*array), allocator, capacity, aiAllocSize, 0x8);
}
}   // namespace ns_BSTArray_SetAllocSize_BGSSynchronizedAnimationInstance

// @f4 0x14081b620  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_SyncData_BSTScatterTableHeapAllocator {

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_uint_SyncData(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_SyncData_BSTScatterTableHeapAllocator(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_uint_SyncData(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_SyncData_BSTScatterTableHeapAllocator

// @f4 0x14081b770  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_SubgraphIdentifier_SyncData_BSTScatterTableHeapAllocator {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
class BSTScatterTable {
public:
    // src: modding community
    struct Entry {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertNoGrow instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_SubgraphIdentifier_SyncData_BSTScatterTableHeapAllocator(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* BSTScatterTableKernel_GetNewEntry_SubgraphIdentifier_SyncData(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::BSTScatterTableKernel_SetAt_SubgraphIdentifier_SyncData_BSTScatterTableHeapAllocator(Entry* entries, uint32_t auiHashValue, const Entry* apEntry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[auiHashValue & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), apEntry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = BSTScatterTableKernel_GetNewEntry_SubgraphIdentifier_SyncData(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC_uint64(&existingHash, bucket->key, 0);
            Entry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(Entry), apEntry, sizeof(Entry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(Entry), bucket, sizeof(Entry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(Entry), apEntry, sizeof(Entry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_SubgraphIdentifier_SyncData_BSTScatterTableHeapAllocator

// @f4 0x14081b8c0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BGSSynchronizedAnimationManager_2 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
class BSTScatterTable {
public:
    // src: modding community
    struct Entry {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertNoGrow instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_BGSSynchronizedAnimationManager_2(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* BSTScatterTableKernel_GetNewEntry_BGSSynchronizedAnimationManager(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::BSTScatterTableKernel_SetAt_BGSSynchronizedAnimationManager_2(Entry* entries, uint32_t auiHashValue, const Entry* apEntry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[auiHashValue & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), apEntry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = BSTScatterTableKernel_GetNewEntry_BGSSynchronizedAnimationManager(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC_uint64(&existingHash, bucket->key, 0);
            Entry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(Entry), apEntry, sizeof(Entry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(Entry), bucket, sizeof(Entry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(Entry), apEntry, sizeof(Entry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSSynchronizedAnimationManager_2

// @f4 0x14081ba10  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_uint_SyncData_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_SyncData_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_uint_SyncData(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_uint_SyncData_BSTScatterTableHeapAllocator(HashMap* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_SyncData_NoOpPreviousValueFunctor(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_uint_SyncData(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_SyncData_BSTScatterTableHeapAllocator

// @f4 0x14081baa0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_SubgraphIdentifier_SyncData_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_SubgraphIdentifier_SyncData_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_SubgraphIdentifier_SyncData(HashMap* map);

void BSTScatterTableBase_SetAtImpl_SubgraphIdentifier_SyncData_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_SubgraphIdentifier_SyncData_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_SubgraphIdentifier_SyncData(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_SubgraphIdentifier_SyncData_BSTScatterTableHeapAllocator

// @f4 0x14081bb30  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BGSSynchronizedAnimationManager_2 {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSSynchronizedAnimationManager(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BGSSynchronizedAnimationManager(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BGSSynchronizedAnimationManager_2(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSSynchronizedAnimationManager(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_BGSSynchronizedAnimationManager(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSSynchronizedAnimationManager_2

// @f4 0x14081bd00  bscore/bstevent.h:166
namespace ns_BSTEventSource_BSTransformDeltaEvent_UnregisterSink {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_BSTransformDeltaEvent(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_BSTransformDeltaEvent_UnregisterSink(ObjectLists* lists, ListedObject* pSink)
{
    if (!pSink) {
        return;
    }
    BSSpinLock_Lock(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == pSink) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = pSink;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == pSink) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            BSTArray_RemoveFast_BSTransformDeltaEvent(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == pSink) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_BSTransformDeltaEvent_UnregisterSink

// @f4 0x14081c080  bscore/BSTObjectArena.h:555
namespace ns_BSTObjectArena_CharacterData_BSTObjectArenaScrapAlignAlloc_16_32_begin {
// src: reasoned name. A block of a chunked queue: 0x2a00 bytes of items, then the link to the next block.
struct QueueBlock2A00 {
    char items[0x2a00];    // 000
    QueueBlock2A00* next;  // 2a00
};

// src: reasoned name. A position in a chunked queue: the item pointer and the block it lies in (null for "at the
// read position").
struct QueuePosition2A00 {
    QueuePosition2A00(char* item, QueueBlock2A00* block) : item(item), block(block) {}

    char* item;            // 00
    QueueBlock2A00* block;  // 08
};

// src: reasoned name. A chunked queue of 0x2a00-byte blocks.
struct ChunkedQueue2A00 {
    void* unk00;           // 00
    QueueBlock2A00* first;  // 08
    void* unk10;           // 10
    QueueBlock2A00* last;   // 18
    void* unk20;           // 20
    char* readPosition;    // 28
    char* writePosition;   // 30
};

class ChunkedQueue2A00Reader : public ChunkedQueue2A00 {
public:
    QueuePosition2A00 BSTObjectArena_CharacterData_BSTObjectArenaScrapAlignAlloc_16_32_begin();

    // The read position, moved on to the next block when it sits at the end of the last one.
    char* ReadStart() const
    {
        char* item = readPosition;
        if (last) {
            char* end = last->items + sizeof(last->items);
            if (item >= end && last->next) {
                item = reinterpret_cast<char*>(last->next);
            }
        }
        return item;
    }
};

// src: reasoned name (one instance of a chunked-queue template; the class exists only to make it a member). The
// position to start reading from: when nothing is queued it is the read position, moved on to the next block when
// it sits at the end of the last one; otherwise the write position in the first block.
QueuePosition2A00 ChunkedQueue2A00Reader::BSTObjectArena_CharacterData_BSTObjectArenaScrapAlignAlloc_16_32_begin()
{
    return writePosition == readPosition ? QueuePosition2A00(ReadStart(), 0)
                                         : QueuePosition2A00(first ? writePosition : 0, first);
}
}   // namespace ns_BSTObjectArena_CharacterData_BSTObjectArenaScrapAlignAlloc_16_32_begin

// @f4 0x142a6c580  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSynchronizedAnimationManager {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSynchronizedAnimationManager();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSynchronizedAnimationManager() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSynchronizedAnimationManager);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSynchronizedAnimationManager

// @f4 0x142a6c5b0  bsmain/bspointerhandlemanager.h:614
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSSynchronizedAnimationManager(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a6c5c0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSynchronizedAnimationManager {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSynchronizedAnimationManager;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSynchronizedAnimationManager(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSynchronizedAnimationManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSynchronizedAnimationManager

// @f4 0x142a6c5d0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSSynchronizedAnimationManager {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSSynchronizedAnimationManager;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSSynchronizedAnimationManager(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSSynchronizedAnimationManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSSynchronizedAnimationManager

// @f4 0x142a6c5e0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSynchronizedAnimationManager {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSynchronizedAnimationManager;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSynchronizedAnimationManager(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSynchronizedAnimationManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSynchronizedAnimationManager

// @f4 0x142a6c5f0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSSynchronizedAnimationManager {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSSynchronizedAnimationManager;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSSynchronizedAnimationManager(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSSynchronizedAnimationManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSSynchronizedAnimationManager

// @f4 0x142a6c600  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSSynchronizedAnimationManager {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSSynchronizedAnimationManager;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSSynchronizedAnimationManager(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSSynchronizedAnimationManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSSynchronizedAnimationManager

// @f4 0x142a6c610  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSynchronizedAnimationManager {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSynchronizedAnimationManager;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSynchronizedAnimationManager(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSynchronizedAnimationManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSynchronizedAnimationManager

// @f4 0x142a6c620  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSSynchronizedAnimationManager {
extern float DEG_1_BGSSynchronizedAnimationManager;
extern float DEG_15_BGSSynchronizedAnimationManager;

// Derives one global setting from another at startup.
void init_DEG_15_BGSSynchronizedAnimationManager()
{
    DEG_15_BGSSynchronizedAnimationManager = DEG_1_BGSSynchronizedAnimationManager * 15.0f;
}
}   // namespace ns_init_DEG_15_BGSSynchronizedAnimationManager

// @f4 0x142a6c640  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSSynchronizedAnimationManager {
extern float DEG_TO_RAD_BGSSynchronizedAnimationManager;
extern float DEG_1_BGSSynchronizedAnimationManager;

void init_DEG_1_BGSSynchronizedAnimationManager()
{
    DEG_1_BGSSynchronizedAnimationManager = DEG_TO_RAD_BGSSynchronizedAnimationManager;
}
}   // namespace ns_init_DEG_1_BGSSynchronizedAnimationManager

// @f4 0x142a6c660  shared/animation/BGSSynchronizedAnimationManager.cpp:573
namespace ns_init_DeferredSceneRemovalA {
// dynamic initializer for 'DeferredSceneRemovalA'  // src: PDB 1.10.155

extern unsigned char DeferredSceneRemovalA[];
extern unsigned char DeferredSceneRemovalA_iSize[];

void BSTArrayBase_ctor(__int64);    // BSTArrayBase::BSTArrayBase
void BSTArrayHeapAllocator_ctor(__int64);    // BSTArrayHeapAllocator::BSTArrayHeapAllocator
__int64 atexit_atonexit(__int64); // register an atexit callback
void atexit_DeferredSceneRemovalA();           // dynamic atexit destructor for 'DeferredSceneRemovalA'

__int64 init_DeferredSceneRemovalA()
{
    BSTArrayHeapAllocator_ctor((__int64)DeferredSceneRemovalA);
    BSTArrayBase_ctor((__int64)DeferredSceneRemovalA_iSize);
    return atexit_atonexit((__int64)atexit_DeferredSceneRemovalA);
}
}   // namespace ns_init_DeferredSceneRemovalA

// @f4 0x142a6c690  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSSynchronizedAnimationManager[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSSynchronizedAnimationManager()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSSynchronizedAnimationManager, 0);
}

// @f4 0x142a6c6a0  shared/animation/BGSSynchronizedAnimationManager.cpp:272
namespace ns_init_SyncAnimData {
extern uint8_t atexit_SyncAnimData;
void* atexit_atonexit(void*);

void* init_SyncAnimData(void) {
    return atexit_atonexit(&atexit_SyncAnimData);
}
}   // namespace ns_init_SyncAnimData

// @f4 0x142a6c6b0  shared/animation/BGSSynchronizedAnimationManager.cpp:273
namespace ns_init_SyncDataA {
extern uint8_t atexit_SyncDataA;
void* atexit_atonexit(void*);

void* init_SyncDataA(void) {
    return atexit_atonexit(&atexit_SyncDataA);
}
}   // namespace ns_init_SyncDataA

// @f4 0x142a6c720  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSSynchronizedAnimationManager {
extern float fHk2BSScaleSC_BGSSynchronizedAnimationManager;
extern float fBS2HkScaleSC_BGSSynchronizedAnimationManager;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSSynchronizedAnimationManager()
{
    fBS2HkScaleSC_BGSSynchronizedAnimationManager = 1.0f / fHk2BSScaleSC_BGSSynchronizedAnimationManager;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSSynchronizedAnimationManager

// @f4 0x142a6c740  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSSynchronizedAnimationManager {
extern float DEG_15_BGSSynchronizedAnimationManager;
extern float fMaxAngleToConsiderForwardC_BGSSynchronizedAnimationManager;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSSynchronizedAnimationManager()
{
    fMaxAngleToConsiderForwardC_BGSSynchronizedAnimationManager = DEG_15_BGSSynchronizedAnimationManager;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSSynchronizedAnimationManager

// @f4 0x142a6c760  bsanimation/AnimationSpeedInformation.h:148
extern float DEG_15_BGSSynchronizedAnimationManager;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSSynchronizedAnimationManager;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSSynchronizedAnimationManager()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSSynchronizedAnimationManager = DEG_15_BGSSynchronizedAnimationManager;
}

// @f4 0x142a6c7f0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSSynchronizedAnimationManager {
extern float DEG_1_BGSSynchronizedAnimationManager;
extern float fSmallAngleS_BGSSynchronizedAnimationManager;

void init_Movement_Constants_fSmallAngleS_BGSSynchronizedAnimationManager()
{
    fSmallAngleS_BGSSynchronizedAnimationManager = DEG_1_BGSSynchronizedAnimationManager;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSSynchronizedAnimationManager

// @f4 0x142a6c810  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSSynchronizedAnimationManager {
extern float DEG_1_BGSSynchronizedAnimationManager;
extern float fSmallAngleSpeedS_BGSSynchronizedAnimationManager;

void init_Movement_Constants_fSmallAngleSpeedS_BGSSynchronizedAnimationManager()
{
    fSmallAngleSpeedS_BGSSynchronizedAnimationManager = DEG_1_BGSSynchronizedAnimationManager;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSSynchronizedAnimationManager

// @f4 0x142a6c830  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSSynchronizedAnimationManager {
extern float fBS2HkScaleSC_BGSSynchronizedAnimationManager;
extern float vBS2HkScaleSC_BGSSynchronizedAnimationManager;
extern float vBS2HkScaleSC_m128_f32_1_BGSSynchronizedAnimationManager;
extern float vBS2HkScaleSC_m128_f32_2_BGSSynchronizedAnimationManager;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_BGSSynchronizedAnimationManager()
{
    vBS2HkScaleSC_BGSSynchronizedAnimationManager = fBS2HkScaleSC_BGSSynchronizedAnimationManager;
    vBS2HkScaleSC_m128_f32_1_BGSSynchronizedAnimationManager = fBS2HkScaleSC_BGSSynchronizedAnimationManager;
    vBS2HkScaleSC_m128_f32_2_BGSSynchronizedAnimationManager = fBS2HkScaleSC_BGSSynchronizedAnimationManager;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSSynchronizedAnimationManager

// @f4 0x142a6c860  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSSynchronizedAnimationManager {
extern float fHk2BSScaleSC_BGSSynchronizedAnimationManager;
extern float vHk2BSScaleSC_BGSSynchronizedAnimationManager;
extern float vHk2BSScaleSC_m128_f32_1_BGSSynchronizedAnimationManager;
extern float vHk2BSScaleSC_m128_f32_2_BGSSynchronizedAnimationManager;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_BGSSynchronizedAnimationManager()
{
    vHk2BSScaleSC_BGSSynchronizedAnimationManager = fHk2BSScaleSC_BGSSynchronizedAnimationManager;
    vHk2BSScaleSC_m128_f32_1_BGSSynchronizedAnimationManager = fHk2BSScaleSC_BGSSynchronizedAnimationManager;
    vHk2BSScaleSC_m128_f32_2_BGSSynchronizedAnimationManager = fHk2BSScaleSC_BGSSynchronizedAnimationManager;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSSynchronizedAnimationManager

// @f4 0x142bc2860
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSynchronizedAnimationManager {
// Stand-in for a ref-counted object: the count's low 10 bits are the references, slot 1 frees it.
struct NiRefObject
{
	virtual void Unk00();
	virtual void DeleteThis();
	long m_uiRefCount;
};

// One 16-byte slot of a large static table; only the object pointer is used here.
struct RefSlot
{
	NiRefObject* obj;
	void* unk08;
};

// One past the last slot of the table (0x200000 slots).
extern RefSlot BSTSingletonSDMBase_pinstanceS_Pathing;

// Exit-time destructor for the table: releases every slot from the last to the first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSynchronizedAnimationManager()
{
	int i = 0x1fffff;
	RefSlot* slot = &BSTSingletonSDMBase_pinstanceS_Pathing;
	do
	{
		--slot;
		NiRefObject* obj = slot->obj;
		if (obj && (_InterlockedDecrement(&obj->m_uiRefCount) & 0x3ff) == 0)
			obj->DeleteThis();
	} while (--i >= 0);
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSynchronizedAnimationManager

// @f4 0x142bc28c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSynchronizedAnimationManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSynchronizedAnimationManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSynchronizedAnimationManager

// @f4 0x142bc28d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSSynchronizedAnimationManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSSynchronizedAnimationManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSSynchronizedAnimationManager

// @f4 0x142bc28e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSynchronizedAnimationManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSynchronizedAnimationManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSynchronizedAnimationManager

// @f4 0x142bc28f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSSynchronizedAnimationManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSSynchronizedAnimationManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSSynchronizedAnimationManager

// @f4 0x142bc2900
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSSynchronizedAnimationManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSSynchronizedAnimationManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSSynchronizedAnimationManager

// @f4 0x142bc2910
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSynchronizedAnimationManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSynchronizedAnimationManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSynchronizedAnimationManager

// @f4 0x142bc2920
namespace ns_atexit_DeferredSceneRemovalA {
extern "C" {
extern BSTArrayHeapAllocator DeferredSceneRemovalA;
extern uint32_t DeferredSceneRemovalA_iSize;
void BSTArrayBase_dtor(void* ptr);
void BSTArrayHeapAllocator_dtor(void* ptr);
}

// A reference-counted element held by the global array. The virtual release
// routine is the first entry of its vtable; the count sits just after it.
struct BGSSynchronizedAnimationInstance {
    virtual void Release(uint32_t arg) = 0;
    volatile long refCount;
};

void atexit_DeferredSceneRemovalA() {
    if (DeferredSceneRemovalA.data) {
        uint32_t count = DeferredSceneRemovalA_iSize;
        if (count) {
            BGSSynchronizedAnimationInstance** elements = static_cast<BGSSynchronizedAnimationInstance**>(DeferredSceneRemovalA.data);
            for (uint32_t i = 0; i < count; ++i) {
                BGSSynchronizedAnimationInstance* element = elements[i];
                if (element) {
                    if (_InterlockedDecrement(&element->refCount) == 0) {
                        element->Release(1);
                    }
                }
            }
        }
        DeferredSceneRemovalA.Deallocate();
        DeferredSceneRemovalA_iSize = 0;
    }
    BSTArrayBase_dtor(&DeferredSceneRemovalA_iSize);
    BSTArrayHeapAllocator_dtor(&DeferredSceneRemovalA);
}
}   // namespace ns_atexit_DeferredSceneRemovalA

// @f4 0x142bc29a0
namespace ns_atexit_SyncAnimData {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char SyncAnimData_at_8;
void BSTScatterTableBase_dtor_SubgraphIdentifier_SyncData(void *object);

void atexit_SyncAnimData() { BSTScatterTableBase_dtor_SubgraphIdentifier_SyncData(&SyncAnimData_at_8); }
}   // namespace ns_atexit_SyncAnimData

// @f4 0x142bc29b0
namespace ns_atexit_SyncDataA {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char SyncDataA_at_8;
void BSTScatterTableBase_dtor_uint_SyncData(void *object);

void atexit_SyncDataA() { BSTScatterTableBase_dtor_uint_SyncData(&SyncDataA_at_8); }
}   // namespace ns_atexit_SyncDataA
