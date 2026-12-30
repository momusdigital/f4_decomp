// Functions of game/ai/Interactions in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "MagicTarget.h"
#include "ActorValueOwner.h"
#include "NiMatrix3.h"
#include "NiTransform.h"
#include "TESForm.h"
#include <intrin.h>
#include "BSTArray.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include "shared/SyncQueueObj.h"
#include "NiRefObject.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "TESObjectREFR.h"
#include "shared/HandleManager.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "shared/CFilter.h"
#include "NiAVObject.h"
#include "Actor.h"
#include "types/BGSActionData.h"
#include "types/TESActionData.h"
#include "types/BSAnimationGraphEvent.h"

// @f4 0x140e93ae0  game/ai/Interactions.cpp:80
namespace ns_MountInteraction_BeginInteractionImpl {
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << INDEX_BITS) - 1,
        AGE_MASK = ((1u << AGE_BITS) - 1) << INDEX_BITS,
        IN_USE_BIT = 1u << (INDEX_BITS + AGE_BITS)
    };

    uint32_t uiHandle;   // name is a guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};








// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type (0x140023740 for Actor).
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->m_uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.uiHandle = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apPtr) : pPtr(apPtr)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->uiRefCount);
    }
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && _InterlockedDecrement(&pObject->uiRefCount) == 0)
            delete pObject;
    }

    T* pPtr;
};

class SyncQueueObj
{
public:
    enum SYNC_STATUS
    {
        SYNC_STATUS_0 = 0,   // names unknown
        SYNC_STATUS_1 = 1,
        SYNC_STATUS_2 = 2
    };

    virtual ~SyncQueueObj();

    volatile long uiRefCount;   // +0x08
};



enum INTERACTION_EXIT
{
    INTERACTION_EXIT_2 = 2   // name unknown
};

class RefrInteraction : public SyncQueueObj
{
public:
    static bool EndInteraction(const BSTSmartPointer<RefrInteraction>& aspInteraction, INTERACTION_EXIT aeExit);
    bool GetTargetAsActor(NiPointer<Actor>& arspActor) const;

protected:
    bool GetTargetHas3D() const;

public:
    BSPointerHandle<Actor> hActor;   // +0x10, name is a guess
};

class ProcessLists
{
public:
    void AddToSyncQueue(const BSTSmartPointer<SyncQueueObj>& aspObj);
};

extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;   // ProcessLists::pinstanceS

class MountInteraction : public RefrInteraction
{
protected:
    virtual SyncQueueObj::SYNC_STATUS BeginInteractionImpl(TESActionData& arActionData, bool abInstant);

private:
    void BeginMountState();
};

// src: PC_PDB_2019 0x140e93ae0
SyncQueueObj::SYNC_STATUS MountInteraction::BeginInteractionImpl(TESActionData& arActionData, bool abInstant)
{
    SyncQueueObj::SYNC_STATUS eStatus = SYNC_STATUS_2;
    NiPointer<Actor> spactor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hActor, spactor);
    NiPointer<Actor> spmount;
    if (spactor && GetTargetAsActor(spmount))
    {
        if (abInstant || arActionData.DoIt())
        {
            BeginMountState();
            if (!GetTargetHas3D())
            {
                BSTSingletonSDMBase_pinstanceS_ProcessLists->AddToSyncQueue(BSTSmartPointer<SyncQueueObj>(this));
                eStatus = SYNC_STATUS_1;
            }
            else
            {
                eStatus = SYNC_STATUS_0;
            }
            if (abInstant)
            {
                spactor->SetMountDismount(false);
                spmount->SetMountDismount(false);
            }
        }
        else
        {
            EndInteraction(BSTSmartPointer<RefrInteraction>(this), INTERACTION_EXIT_2);
        }
    }
    return eStatus;
}
}   // namespace ns_MountInteraction_BeginInteractionImpl

// @f4 0x140e93c70  game/ai/Interactions.cpp:118
namespace ns_MountInteraction_EndInteractionImpl {
// src: PC_PDB_2019 0x140e93c70



struct BSTSmartPointerIntrusiveRefCount {};

class BSIntrusiveRefCounted {
public:
    virtual ~BSIntrusiveRefCounted();
    long uiRefCount;
};

template <class T, class RefManager>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer() {
        T* pTemp = pObject;
        if (pTemp && !_InterlockedDecrement(&pTemp->uiRefCount)) delete pTemp;
    }
    T* operator->() const { return pObject; }

    T* pObject;
};

class BSAnimationGraphChannel : public BSIntrusiveRefCounted {};
class MovementControllerNPC;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    __forceinline void clear() {
        T* pData = (T*)this->data;
        if (pData) {
            uint32_t uiSize = size;
            for (uint32_t i = 0; i < uiSize; ++i) pData[i].~T();
            size = 0;
        }
    }
};

typedef BSTArray<BSTSmartPointer<BSAnimationGraphChannel, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> ChannelArray;

class BSAnimationGraphManager : public BSIntrusiveRefCounted {
public:
    bool RemoveDependentManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& arspManager,
                                const ChannelArray& arChannels);
};

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual void NotifyAnimationGraphImpl();
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl();
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& arspManager) const;
};

class Actor;

enum SIT_SLEEP_STATE { SIT_SLEEP_STATE_NORMAL = 0 };

class AIProcess {
public:
    void SetSitSleepState(Actor* apActor, SIT_SLEEP_STATE aeState);
};

class MovementControllerNPC {
public:
    void SetAIDriven();
};

class Actor {
public:
    const BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount>& QMovementControllerNPC() const;
    float GetLooking() const;
    void SetLooking(float afLooking);

    char pad00[0x20];
    BSHandleRefObject handleRefObject;          // 0x20
    char pad30[0x18];
    IAnimationGraphManagerHolder animGraphHolder;   // 0x48
    char pad50[0x2B0];
    AIProcess* currentProcess;                  // 0x300

    void DecRefCount() { handleRefObject.DecRefCount(); }
};

template <int FREE_LIST_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle {
public:
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {};


template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

class BGSActionData {
public:
    virtual ~BGSActionData();
    virtual void GetActorState();
    virtual void GetActionQueue();
    virtual void GetAnimationSequencer();
    virtual BGSActionData* Clone() const;
    virtual bool Process();
};

class TESActionData : public BGSActionData {};

class RefrInteraction {
public:
    virtual ~RefrInteraction();
    virtual void QueuedSync();
    virtual void GetTargetActorHandle();
    virtual void QInteractMethod();
    virtual void CanInteractionTeleport();
    virtual void InitHavok();
    virtual void GetFurnMarkerIndex();
    virtual void AssignInteractionImpl();
    virtual void CanBeginInteractionImpl();
    virtual void SyncImpl();
    virtual void EndInteraction(bool abSuccess, bool abNotify);
    virtual void SaveGameImpl();
    virtual void LoadGameImpl();
    virtual void FinishLoadGameImpl();
    virtual void BeginInteractionFinalizeImpl();
    virtual void ClearActors();

    bool GetTargetAsActor(NiPointer<Actor>& arspActor) const;

    char pad08[0x8];
    BSPointerHandle<Actor> hActor;              // 0x10
    char pad14[0xC];
};

class MountInteraction : public RefrInteraction {
protected:
    virtual bool EndInteractionImpl(TESActionData& arActionData, bool abInstant);

    ChannelArray CopyOnMountChannelA;           // 0x20
};

bool MountInteraction::EndInteractionImpl(TESActionData& arActionData, bool abInstant) {
    bool bResult = false;
    NiPointer<Actor> spactor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hActor, spactor);
    NiPointer<Actor> spmount;
    if (spactor && GetTargetAsActor(spmount)) {
        BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> spmountGraphManager;
        BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> spmyGraphManager;
        if (spmount->animGraphHolder.GetAnimationGraphManagerImpl(spmountGraphManager) &&
            spactor->animGraphHolder.GetAnimationGraphManagerImpl(spmyGraphManager)) {
            spmountGraphManager->RemoveDependentManager(spmyGraphManager, CopyOnMountChannelA);
            CopyOnMountChannelA.clear();
        }
        bResult = arActionData.Process();
        spmount->QMovementControllerNPC()->SetAIDriven();
        spactor->SetLooking(spmount->GetLooking());
        if (abInstant || !bResult) {
            if (spactor->currentProcess) spactor->currentProcess->SetSitSleepState(spactor, SIT_SLEEP_STATE_NORMAL);
            ClearActors();
        }
    }
    bool bSuccess = true;
    EndInteraction(bSuccess, bSuccess);
    return bResult;
}
}   // namespace ns_MountInteraction_EndInteractionImpl

// @f4 0x140e93fa0  game/ai/Interactions.cpp:192
namespace ns_MountInteraction_DesyncImpl {
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    volatile long uiRefCount;
    void DecRefCount() throw() {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

template <class T> class NiPointer {
public:
    NiPointer() : pObject(0) {}
    ~NiPointer() throw() {
        if (pObject)
            pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject) {
        T* pOld = pObject;
        if (pOld != apObject) {
            if (apObject)
                _InterlockedIncrement(&apObject->uiRefCount);
            pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
    T* pObject;
};

class BSIntrusiveRefCounted {
public:
    long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer() throw() {
        T* p = pObject;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0)
            delete p;
    }
    T* operator->() const { return pObject; }
    T* pObject;
};

class BSAnimationGraphChannel : public BSIntrusiveRefCounted {
public:
    virtual ~BSAnimationGraphChannel();
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() throw() { return static_cast<T*>(this->data); }
    __forceinline void DestructItems(uint32_t start, uint32_t count) throw() {
        T* first = GetData() + start;
        for (uint32_t i = 0; i < count; ++i)
            first[i].~T();
    }
    __forceinline void clear() throw() {
        if (GetData()) {
            DestructItems(0, size);
            size = 0;
        }
    }
};

typedef BSTArray<BSTSmartPointer<BSAnimationGraphChannel, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> ChannelArray;

class BSAnimationGraphManager {
public:
    virtual ~BSAnimationGraphManager();
    long uiRefCount;
    bool RemoveDependentManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& aspGraphManager, const ChannelArray& arAdditionalChannelsToUnlink) throw();
};

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraphImpl(const void* arEventName);
    virtual void EventSuccessfullyProcessed();
    virtual bool ModifyInitialAnimationStateImpl(bool);
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& arspGraphManager) const;
    bool GetAnimationGraphManager(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& arspGraphManager) const throw() {
        return GetAnimationGraphManagerImpl(arspGraphManager);
    }
};

class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();
    TESFileArray* sourceFiles;
    uint32_t flags;
    uint32_t formID;
    char formState[8];
};

class BSTEventSinkStub { public: virtual ~BSTEventSinkStub(); };
class IMovementProcessMessageInterface { public: virtual ~IMovementProcessMessageInterface(); };
class IPostAnimationChannelUpdateFunctor { public: virtual ~IPostAnimationChannelUpdateFunctor(); };

class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSinkStub,
                      public IMovementProcessMessageInterface, public IPostAnimationChannelUpdateFunctor,
                      public IAnimationGraphManagerHolder {
};

class Actor : public TESObjectREFR {
};

namespace TESObjectREFRSync {
    void Remove(TESObjectREFR* apRef) throw();
}

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    uint32_t uiHandle;
};
template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public Handle {};

struct HandleEntry {
    uint32_t iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut) throw();
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut) throw()
{
    const unsigned int iBits = aHandle.uiHandle;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (static_cast<unsigned int>(spSmartPointerOut.pObject->uiRefCount) >> 11) != iIndex) {
            aHandle.uiHandle = 0;
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut.pObject != 0;
}

class SyncQueueObj {
public:
    virtual ~SyncQueueObj();
    volatile long uiRefCount;
protected:
    virtual bool DesyncImpl(bool abEventSent, bool abDeleting);
};

class RefrInteraction : public SyncQueueObj {
public:
    BSPointerHandle<Actor> hActor;
    BSPointerHandle<TESObjectREFR> hTarget;
    bool bSynced;
};

class MountInteraction : public RefrInteraction {
protected:
    virtual bool DesyncImpl(bool abEventSent, bool abDeleting);
    ChannelArray CopyOnMountChannelA;
};

// src: PC_PDB_2019 0x140e93fa0
bool MountInteraction::DesyncImpl(bool abEventSent, bool abDeleting)
{
    bool bResult = false;
    NiPointer<Actor> sprider;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hActor, sprider);
    if (sprider) {
        TESObjectREFRSync::Remove(sprider);
        if (abDeleting)
            bSynced = false;
        bResult = true;
    }
    if (!abEventSent) {
        NiPointer<TESObjectREFR> spmount;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hTarget, spmount);
        BSTSmartPointer<BSAnimationGraphManager> spmountGraphManager;
        BSTSmartPointer<BSAnimationGraphManager> spmyGraphManager;
        if (sprider && spmount && spmount->GetAnimationGraphManager(spmountGraphManager)
            && sprider->GetAnimationGraphManager(spmyGraphManager)) {
            spmountGraphManager->RemoveDependentManager(spmyGraphManager, CopyOnMountChannelA);
            CopyOnMountChannelA.clear();
        }
    }
    return bResult;
}
}   // namespace ns_MountInteraction_DesyncImpl

// @f4 0x140e941d0  game/ai/Interactions.cpp:240
namespace ns_MountInteraction_QueuedSync {
class Actor;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : private Handle {};





enum SIT_SLEEP_STATE {
    kSitting = 3,
    kSleeping = 7
};

class ActorState {
protected:
    virtual ~ActorState();

private:
    virtual void ReservedSlot01();
    virtual void ReservedSlot02();
    virtual void ReservedSlot03();
    virtual void ReservedSlot04();
    virtual void ReservedSlot05();
    virtual void ReservedSlot06();
    virtual void ReservedSlot07();
    virtual void ReservedSlot08();
    virtual void ReservedSlot09();
    virtual void ReservedSlot10();
    virtual void ReservedSlot11();
    virtual void ReservedSlot12();
    virtual void ReservedSlot13();
    virtual void ReservedSlot14();
    virtual void ReservedSlot15();
    virtual void ReservedSlot16();
    virtual void ReservedSlot17();
    virtual void ReservedSlot18();
    virtual void ReservedSlot19();
    virtual void ReservedSlot20();
    virtual void ReservedSlot21();
    virtual void ReservedSlot22();
    virtual void ReservedSlot23();
    virtual void ReservedSlot24();
    virtual void ReservedSlot25();
    virtual void ReservedSlot26();
    virtual void ReservedSlot27();
    virtual void ReservedSlot28();
    virtual void ReservedSlot29();
    virtual void ReservedSlot30();
    virtual void ReservedSlot31();
    virtual void ReservedSlot32();
    virtual void ReservedSlot33();
    virtual void ReservedSlot34();
    virtual void ReservedSlot35();
    virtual SIT_SLEEP_STATE DoGetSitSleepState() const = 0;

public:
    SIT_SLEEP_STATE GetSitSleepState() const { return DoGetSitSleepState(); }
};

extern "C" int Actor_GetProcessLevel(const Actor* actor);

class Actor : public TESObjectREFR, public MagicTarget, public ActorState {
public:
    int GetProcessLevel() const { return Actor_GetProcessLevel(this); }

protected:
    SIT_SLEEP_STATE DoGetSitSleepState() const override;
};

template <class T>
class NiPointer {
public:
    NiPointer() : object(nullptr) {}

    void Release()
    {
        if (object)
            object->DecRefCount();
    }

    void ReleaseKnownReference()
    {
        object->DecRefCount();
    }

    T* get() const { return object; }

private:
    T* object;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static __declspec(noalias) bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

class SyncQueueObj {
public:
    enum SYNC_STATUS { kSyncFailed = 2 };

    virtual ~SyncQueueObj();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&refCount)); }
    unsigned long DecRefCount() { return _InterlockedDecrement(reinterpret_cast<long*>(&refCount)); }

protected:
    virtual SYNC_STATUS QueuedSync() = 0;

private:
    unsigned long refCount;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* pointer)
    {
        if (pointer)
            pointer->IncRefCount();
    }

    template <class T>
    static void Release(T* pointer)
    {
        if (pointer && pointer->DecRefCount() == 0)
            delete pointer;
    }
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    explicit BSTSmartPointer(T* pointer) : object(pointer) { RefCount::Acquire(object); }
    ~BSTSmartPointer() { RefCount::Release(object); }

private:
    T* object;
};

enum INTERACTION_EXIT { kExitInstant = 2 };

class RefrInteraction : public SyncQueueObj {
public:
    bool GetTargetAsActor(NiPointer<Actor>& target) const;
    static bool EndInteraction(const BSTSmartPointer<RefrInteraction>& interaction, INTERACTION_EXIT reason);

protected:
    BSPointerHandle<Actor> GetActorHandle() const { return actorHandle; }

private:
    BSPointerHandle<Actor> actorHandle;
    BSPointerHandle<TESObjectREFR> targetHandle;
    bool synced;
};

class MountInteraction : public RefrInteraction {
protected:
    SYNC_STATUS QueuedSync() override;

private:
    __declspec(noalias) SYNC_STATUS SyncWithMount(const NiPointer<Actor>& spactor, const NiPointer<Actor>& spmount);
};

// src: PC_PDB_2019 0x140e941d0
SyncQueueObj::SYNC_STATUS MountInteraction::QueuedSync()
{
    SYNC_STATUS result = kSyncFailed;
    NiPointer<Actor> spactor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(GetActorHandle(), spactor);
    NiPointer<Actor> spmount;

    if (Actor* actor = spactor.get()) {
        if (actor->GetProcessLevel() <= 1 && GetTargetAsActor(spmount)) {
            if (actor->GetSitSleepState() == kSitting || actor->GetSitSleepState() == kSleeping) {
                result = SyncWithMount(spactor, spmount);
            } else {
                EndInteraction(BSTSmartPointer<RefrInteraction>(this), kExitInstant);
            }
        }
        spmount.Release();
        // Drop the reference acquired by the successful handle lookup.
        spactor.ReleaseKnownReference();
    }

    return result;
}
}   // namespace ns_MountInteraction_QueuedSync

// @f4 0x140e94310  game/ai/Interactions.cpp:402
namespace ns_MountInteraction_FinishLoadGameImpl {
// Only the members this function needs. Base lists and offsets are from the PC_PDB_2019 layouts
// (TESObjectREFR, CFilter); member names marked "guess" are reasoned.

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    uint32_t uiHandle;   // name is a guess
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();   // name is a guess
    long uiRefCount;
};

// The low 10 bits of the count are references, the rest are handle data.
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
            DeleteSelf();
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    NiPointer& operator=(const NiPointer& arPointer)
    {
        if (m_pObject != arPointer.m_pObject)
        {
            T* pOld = m_pObject;
            if (arPointer.m_pObject)
                arPointer.m_pObject->IncRefCount();
            m_pObject = arPointer.m_pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
private:
    T* m_pObject;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apPtr) : pPtr(apPtr)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->uiRefCount);
    }
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && _InterlockedDecrement(&pObject->uiRefCount) == 0)
            delete pObject;
    }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

class NiAVObject;
class TESFile;
class TESObjectCELL;
class TESBoundObject;
class LOADED_REF_DATA;
class BGSInventoryList;

struct __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

struct TESFileContainer { TESFile** pFiles; };

// Unused virtual slots are placeholders that keep the vtable offsets.
class TESForm
{
public:
    virtual ~TESForm();
    virtual void UnknownVirtual8(); virtual void UnknownVirtual10(); virtual void UnknownVirtual18();
    virtual void UnknownVirtual20(); virtual void UnknownVirtual28(); virtual void UnknownVirtual30();
    virtual void UnknownVirtual38(); virtual void UnknownVirtual40(); virtual void UnknownVirtual48();
    virtual void UnknownVirtual50(); virtual void UnknownVirtual58(); virtual void UnknownVirtual60();
    virtual void UnknownVirtual68(); virtual void UnknownVirtual70(); virtual void UnknownVirtual78();
    virtual void UnknownVirtual80(); virtual void UnknownVirtual88(); virtual void UnknownVirtual90();
    virtual void UnknownVirtual98(); virtual void UnknownVirtualA0(); virtual void UnknownVirtualA8();
    virtual void UnknownVirtualB0(); virtual void UnknownVirtualB8(); virtual void UnknownVirtualC0();
    virtual void UnknownVirtualC8(); virtual void UnknownVirtualD0(); virtual void UnknownVirtualD8();
    virtual void UnknownVirtualE0(); virtual void UnknownVirtualE8(); virtual void UnknownVirtualF0();
    virtual void UnknownVirtualF8(); virtual void UnknownVirtual100(); virtual void UnknownVirtual108();
    virtual void UnknownVirtual110(); virtual void UnknownVirtual118(); virtual void UnknownVirtual120();
    virtual void UnknownVirtual128(); virtual void UnknownVirtual130(); virtual void UnknownVirtual138();
    virtual void UnknownVirtual140(); virtual void UnknownVirtual148(); virtual void UnknownVirtual150();
    virtual void UnknownVirtual158(); virtual void UnknownVirtual160(); virtual void UnknownVirtual168();
    virtual void UnknownVirtual170(); virtual void UnknownVirtual178(); virtual void UnknownVirtual180();
    virtual void UnknownVirtual188(); virtual void UnknownVirtual190(); virtual void UnknownVirtual198();
    virtual void UnknownVirtual1A0(); virtual void UnknownVirtual1A8(); virtual void UnknownVirtual1B0();
    virtual void UnknownVirtual1B8(); virtual void UnknownVirtual1C0(); virtual void UnknownVirtual1C8();
    virtual void UnknownVirtual1D0(); virtual void UnknownVirtual1D8(); virtual void UnknownVirtual1E0();
    virtual void UnknownVirtual1E8(); virtual void UnknownVirtual1F0(); virtual void UnknownVirtual1F8();
    virtual void UnknownVirtual200(); virtual void UnknownVirtual208(); virtual void UnknownVirtual210();
    virtual void UnknownVirtual218(); virtual void UnknownVirtual220(); virtual void UnknownVirtual228();
    virtual void UnknownVirtual230(); virtual void UnknownVirtual238(); virtual void UnknownVirtual240();
    virtual void UnknownVirtual248();

    TESFileContainer SourceFiles;     // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short sInGameFormFlags;  // +18
    unsigned char cFormType;          // +1A
};



class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};



class BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }

struct OBJ_REFR
{
    NiPoint3A Angle;                    // +00 guess
    NiPoint3A Location;                 // +10 guess
    TESBoundObject* pObjectReference;   // +20 guess
};

class RefrInteraction;

class ExtraDataList
{
public:
    void SetInteraction(const BSTSmartPointer<RefrInteraction>& arspInteraction);
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    virtual void UnknownVirtual250(); virtual void UnknownVirtual258(); virtual void UnknownVirtual260();
    virtual void UnknownVirtual268(); virtual void UnknownVirtual270(); virtual void UnknownVirtual278();
    virtual void UnknownVirtual280(); virtual void UnknownVirtual288(); virtual void UnknownVirtual290();
    virtual void UnknownVirtual298(); virtual void UnknownVirtual2A0(); virtual void UnknownVirtual2A8();
    virtual void UnknownVirtual2B0(); virtual void UnknownVirtual2B8(); virtual void UnknownVirtual2C0();
    virtual void UnknownVirtual2C8(); virtual void UnknownVirtual2D0(); virtual void UnknownVirtual2D8();
    virtual void UnknownVirtual2E0(); virtual void UnknownVirtual2E8(); virtual void UnknownVirtual2F0();
    virtual void UnknownVirtual2F8(); virtual void UnknownVirtual300(); virtual void UnknownVirtual308();
    virtual void UnknownVirtual310(); virtual void UnknownVirtual318(); virtual void UnknownVirtual320();
    virtual void UnknownVirtual328(); virtual void UnknownVirtual330(); virtual void UnknownVirtual338();
    virtual void UnknownVirtual340(); virtual void UnknownVirtual348(); virtual void UnknownVirtual350();
    virtual void UnknownVirtual358(); virtual void UnknownVirtual360(); virtual void UnknownVirtual368();
    virtual void UnknownVirtual370(); virtual void UnknownVirtual378(); virtual void UnknownVirtual380();
    virtual void UnknownVirtual388(); virtual void UnknownVirtual390(); virtual void UnknownVirtual398();
    virtual void UnknownVirtual3A0(); virtual void UnknownVirtual3A8(); virtual void UnknownVirtual3B0();
    virtual void UnknownVirtual3B8(); virtual void UnknownVirtual3C0(); virtual void UnknownVirtual3C8();
    virtual void UnknownVirtual3D0(); virtual void UnknownVirtual3D8(); virtual void UnknownVirtual3E0();
    virtual void UnknownVirtual3E8(); virtual void UnknownVirtual3F0(); virtual void UnknownVirtual3F8();
    virtual void UnknownVirtual400(); virtual void UnknownVirtual408(); virtual void UnknownVirtual410();
    virtual void UnknownVirtual418(); virtual void UnknownVirtual420(); virtual void UnknownVirtual428();
    virtual void UnknownVirtual430(); virtual void UnknownVirtual438(); virtual void UnknownVirtual440();
    virtual void UnknownVirtual448(); virtual void UnknownVirtual450();
    // MSVC places the later-declared overload first, so Get3D(bool) lands at 0x458.
    virtual NiAVObject* Get3D() const;
    virtual NiAVObject* Get3D(bool abFirstPerson) const;   // parameter name is a guess

    TESObjectCELL* pParentCell;                  // +B8
    OBJ_REFR data;                               // +C0
    LOADED_REF_DATA* pLoadedData;                // +F0
    BGSInventoryList* pInventoryList;            // +F8
    BSTSmartPointer<ExtraDataList> spExtraList;  // +100
};

enum ENUM_FORM_ID
{
    FORM_TYPE_ACHR = 0x41   // enumerator name is a guess
};


class Actor : public TESObjectREFR
{
public:
    CFilter GetCollisionFilter() const;
};

enum COL_LAYER
{
    COL_LAYER_33 = 0x21   // enumerator name unknown
};

namespace bhkUtilFunctions
{
    void SetLayerAndGroup(NiAVObject* apObject, COL_LAYER aeLayer, unsigned int auiGroup);
}

class HandleManager;

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type (0x140023740 for Actor).
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.uiHandle = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }

    // Const form (0x14000ac90 for TESObjectREFR): leaves the handle as it is on failure.
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->uiRefCount) >> 11) != uiIndex)
                aspObject = 0;
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

class RefrInteraction : public SyncQueueObj
{
public:
    // Defined in this unit (out-of-line copy 0x140f1c960); its body is visible to the caller.
    bool GetTargetAsActor(NiPointer<Actor>& arspActor) const
    {
        NiPointer<TESObjectREFR> sptarget;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hTarget, sptarget);
        arspActor = NiPointer<Actor>(sptarget
            ? (sptarget->cFormType == FORM_TYPE_ACHR ? static_cast<Actor*>(static_cast<TESObjectREFR*>(sptarget)) : 0)
            : 0);
        return arspActor != 0;
    }

    BSPointerHandle<Actor> hActor;           // +10, name is a guess
    BSPointerHandle<TESObjectREFR> hTarget;  // +14, name is a guess
};

class MountInteraction : public RefrInteraction
{
protected:
    virtual void FinishLoadGameImpl();
};

// src: PC_PDB_2019 0x140e94310
void MountInteraction::FinishLoadGameImpl()
{
    NiPointer<Actor> spactor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hActor, spactor);
    if (!spactor)
        return;

    unsigned int uiGroup = 0;
    NiPointer<Actor> spmount;
    if (GetTargetAsActor(spmount))
    {
        uiGroup = spmount->GetCollisionFilter().uiFilter >> 16;
        spmount->spExtraList->SetInteraction(BSTSmartPointer<RefrInteraction>(this));
    }

    NiAVObject* p3D = spactor->Get3D(false);
    if (p3D && uiGroup)
        bhkUtilFunctions::SetLayerAndGroup(p3D, COL_LAYER_33, uiGroup);
}
}   // namespace ns_MountInteraction_FinishLoadGameImpl

// @f4 0x140e94430  game/ai/Interactions.cpp:260
namespace ns_MountInteraction_SyncWithMount {
// src: PC_PDB_2019 0x140e94430

void* AllocateDefaultAlignedBytes(uint64_t auiSize);

class BSFixedString {
public:
    BSFixedString(const BSFixedString& arString);
    ~BSFixedString();
    void* pData;
};

class ExtraDataList;
class BSAnimationGraphManager;
class RefrInteraction;

enum COL_LAYER { COL_LAYER_33 = 33 };

struct BSTSmartPointerIntrusiveRefCount {
    template <class T> static void Acquire(T* p) { _InterlockedIncrement((long*)&p->uiRefCount); }
    template <class T> static void Release(T* p) { if (_InterlockedDecrement((long*)&p->uiRefCount) == 0) delete p; }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* p) : pPtr(p) { if (p) RefManager::Acquire(p); }
    ~BSTSmartPointer() { T* p = pPtr; if (p) RefManager::Release(p); }
    T* operator->() const { return pPtr; }
    T* pPtr;
};


class CFilter {
public:
    CFilter() : usLayer(0), usGroup(0) {}
    unsigned short usLayer;
    unsigned short usGroup;
};

class BSIntrusiveRefCounted {
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}
    unsigned int uiRefCount;
};

class BSAnimationGraphChannel : public BSIntrusiveRefCounted {
public:
    void* operator new(size_t s) { return AllocateDefaultAlignedBytes(s); }
    void operator delete(void*);
    __forceinline BSAnimationGraphChannel(const BSFixedString& aName) : sName(aName) {}
    virtual ~BSAnimationGraphChannel();
    virtual void PollChannelUpdateImpl(bool) = 0;
    virtual void ResetImpl() = 0;

    BSFixedString sName;
};

class ActorCopyGraphVariableChannel;
class Actor;

template <class Ref> struct RefHolder { RefHolder(Ref* p) : pRef(p) {} Ref* pRef; };
template <class Ref, class T, class Policy>
class BSTAnimationGraphDataChannel : public BSAnimationGraphChannel {
public:
    __forceinline BSTAnimationGraphDataChannel(Ref* apRef, const BSFixedString& aName) : BSAnimationGraphChannel(aName), pRef(apRef) { Value = 0; }
    virtual void PollChannelUpdateImpl(bool);
    virtual void ResetImpl();
    T Value;
    Ref* pRef;
};

extern BSFixedString FixedStrings_strHorseSaddleNode;
extern BSFixedString FixedStrings_strSyncLocomotionState;
extern BSFixedString FixedStrings_strHorseSpeedSampled;
extern NiTransform NiTransform_IDENTITY;

template <class T, class Allocator>
class BSTArray {
public:
    template <class U> unsigned int Add(U aItem);
    void* data;
    unsigned int capacity;
    unsigned int size;
    unsigned int pad;
};

class BSAnimationGraphManager {
public:
    virtual ~BSAnimationGraphManager();
    bool AddDependentManager(const BSTSmartPointer<BSAnimationGraphManager>& arspManager, const BSTArray<BSTSmartPointer<BSAnimationGraphChannel>, class BSTArrayHeapAllocator>& arChannels);
    unsigned int uiRefCount;
};

class ExtraDataList {
public:
    void SetInteraction(const BSTSmartPointer<RefrInteraction>& arspInteraction);
};

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual void NotifyAnimationGraphImpl();
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl();
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager>& arspManager) const;
    bool GetAnimationGraphManager(BSTSmartPointer<BSAnimationGraphManager>& arspManager) const { return GetAnimationGraphManagerImpl(arspManager); }
};

class TESObjectREFRBase {
public:
    virtual ~TESObjectREFRBase();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void V005();
    virtual void V006();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void V032();
    virtual void V033();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void V04c();
    virtual void V04d();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void V070();
    virtual void V071();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void V08b();
    virtual NiAVObject* Get3D() const;
    char pad08[0x40];
};

class TESObjectREFR : public TESObjectREFRBase, public IAnimationGraphManagerHolder {
public:
    char pad50[0xb0];
    ExtraDataList* pExtraList;
};

class Actor : public TESObjectREFR {
public:
    CFilter GetCollisionFilter() const;
};

namespace bhkUtilFunctions {
    void SetLayerAndGroup(NiAVObject* apObject, COL_LAYER aeLayer, unsigned int auiGroup);
}

class BSUtilities {
public:
    static NiAVObject* GetObjectByName(NiAVObject* apRoot, const BSFixedString& arName, bool abTestScenegraph, bool abTestSkin);
};

namespace TESObjectREFRSync {
    bool Add(TESObjectREFR* apRef, TESObjectREFR* apTarget, NiAVObject* apNode, const NiTransform& arOffset, bool abSync);
}

class SyncQueueObj {
public:
    enum SYNC_STATUS { SYNC_DONE = 0, SYNC_NOT_READY = 1, SYNC_FAILED = 2 };
};

class RefrInteraction {
public:
    virtual ~RefrInteraction();
    unsigned int uiRefCount;
    char pad0c[0xc];
    bool bSynced;
};

class MountInteraction : public RefrInteraction {
    SyncQueueObj::SYNC_STATUS SyncWithMount(const NiPointer<Actor>& arspActor, const NiPointer<Actor>& arspMount);
    SyncQueueObj::SYNC_STATUS CopyGraphs(const NiPointer<Actor>& arspActor, const NiPointer<Actor>& arspMount);
    BSTArray<BSTSmartPointer<BSAnimationGraphChannel>, BSTArrayHeapAllocator> CopyOnMountChannelA;
};

SyncQueueObj::SYNC_STATUS MountInteraction::SyncWithMount(const NiPointer<Actor>& arspActor, const NiPointer<Actor>& arspMount)
{
    SyncQueueObj::SYNC_STATUS eStatus = SyncQueueObj::SYNC_FAILED;
    if (arspActor && arspMount) {
        NiAVObject* pMount3D = arspMount->Get3D();
        NiAVObject* pActor3D = arspActor->Get3D();
        if (!pMount3D || !pActor3D) {
            eStatus = SyncQueueObj::SYNC_NOT_READY;
        } else {
            unsigned int uiGroup = arspMount->GetCollisionFilter().usGroup;
            arspMount->pExtraList->SetInteraction(BSTSmartPointer<RefrInteraction>(this));
            if (uiGroup)
                bhkUtilFunctions::SetLayerAndGroup(pActor3D, COL_LAYER_33, uiGroup);
            NiAVObject* pSaddle = BSUtilities::GetObjectByName(pMount3D, FixedStrings_strHorseSaddleNode, true, true);
            if (pSaddle && TESObjectREFRSync::Add(arspActor, arspMount, pSaddle, NiTransform_IDENTITY, false))
                eStatus = CopyGraphs(arspActor, arspMount);
        }
    }
    return eStatus;
}

__forceinline SyncQueueObj::SYNC_STATUS MountInteraction::CopyGraphs(const NiPointer<Actor>& arspActor, const NiPointer<Actor>& arspMount)
{
    BSTSmartPointer<BSAnimationGraphManager> spmountGraphManager;
    BSTSmartPointer<BSAnimationGraphManager> spmyGraphManager;
    if (arspMount->GetAnimationGraphManager(spmountGraphManager) && arspActor->GetAnimationGraphManager(spmyGraphManager)) {
        BSTArray<BSTSmartPointer<BSAnimationGraphChannel>, BSTArrayHeapAllocator>& rChannels = CopyOnMountChannelA;
        rChannels.Add(new BSTAnimationGraphDataChannel<Actor, int, ActorCopyGraphVariableChannel>(arspMount, FixedStrings_strSyncLocomotionState));
        rChannels.Add(new BSTAnimationGraphDataChannel<Actor, float, ActorCopyGraphVariableChannel>(arspMount, FixedStrings_strHorseSpeedSampled));
        spmountGraphManager->AddDependentManager(spmyGraphManager, rChannels);
    }
    bSynced = true;
    return SyncQueueObj::SYNC_DONE;
}
}   // namespace ns_MountInteraction_SyncWithMount

// @f4 0x140e949a0  game/ai/Interactions.cpp:357
namespace ns_MountInteraction_EndMountState {
// Only the members this function needs. Base lists and offsets are from the PC_PDB_2019 layouts
// (TESObjectREFR, Actor, NiAVObject, MountInteraction); member names marked "guess" are reasoned.

struct __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    uint32_t uiHandle;   // guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;   // +08
};


template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* const& apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};



class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};



class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class TESObjectCELL;
class TESBoundObject;

struct OBJ_REFR
{
    NiPoint3A Angle;                    // +00 guess
    NiPoint3A Location;                 // +10 guess
    TESBoundObject* pObjectReference;   // +20 guess
};

class LOADED_REF_DATA;
class BGSInventoryList;
class ExtraDataList;
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    void SetLocationOnReference(const NiPoint3& akPos);

    TESObjectCELL* pParentCell;   // +B8
    OBJ_REFR data;                // +C0
    LOADED_REF_DATA* pLoadedData;            // +F0 (LOADED_REF_DATA*)
    BGSInventoryList* pInventoryList;         // +F8 (BGSInventoryList*)
    ExtraDataList* spExtraList;            // +100 (BSTSmartPointer<ExtraDataList>)
    unsigned short usRefScale;    // +108
    unsigned char eModelState;    // +10A
    bool bPredestroyed;           // +10B
};


class ActorState
{
public:
    virtual ~ActorState();

    unsigned int uiFlags01;  // +08 guess
    unsigned int uiFlags02;  // +0C guess
};

class bhkCharacterController;

class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    bhkCharacterController* GetCharController() const;
    void SetMountDismount(bool abMountDismount);
    void ForceUpdateCachedMovementType();
};



class NiNode;

class NiTimeController;
class NiAVObject
{
public:
    virtual ~NiAVObject();

    void* pName;                // +08 guess (NiObjectNET)
    void* pControllers;         // +10 guess (NiObjectNET)
    NiTimeController* pExtra;               // +18 guess (NiObjectNET)
    uint64_t uiUnknown20;       // meaning unknown (NiObjectNET)
    NiNode* m_pkParent;         // +28
    NiTransform m_kLocal;       // +30
    NiTransform m_kWorld;       // +70
};

namespace BGSBodyPartDefs
{
    enum LIMB_ENUM
    {
        LIMB_19 = 19   // name unknown
    };
}

namespace ActorUtils
{
    NiAVObject* GetBodyPart3D(const Actor& arActor, const BGSBodyPartDefs::LIMB_ENUM& areLimb, bool abArg3, bool abArg4);
}


// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type (0x140023740 for Actor).
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->m_uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.uiHandle = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

class TaskQueueInterface
{
public:
    void QueueActorMoveCharController(Actor* __restrict apActor, bool abArg);
};

class PlayerCamera
{
public:
    void StopMountMode();
};

extern NiPoint3 NiPoint3_ZERO;              // guess: NiPoint3::ZERO
extern TaskQueueInterface* TaskQueueInterface_pInstance;   // TaskQueueInterface singleton
extern Actor* TESObjectREFR_pPlayerRefr;                // guess: the player character
extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;         // PlayerCamera::pinstanceS

class RefrInteraction : public SyncQueueObj
{
public:
    bool GetTargetAsActor(NiPointer<Actor>& arspActor) const;
    static void ClearAllInteractions(TESObjectREFR& arRef);

    BSPointerHandle<Actor> hActor;   // +10, guess
};

class MountInteraction : public RefrInteraction
{
private:
    void EndMountState();
};

// src: PC_PDB_2019 0x140e949a0
void MountInteraction::EndMountState()
{
    NiPointer<Actor> spactor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hActor, spactor);
    if (!spactor)
        return;

    if (spactor->GetCharController())
    {
        BGSBodyPartDefs::LIMB_ENUM eLimb = BGSBodyPartDefs::LIMB_19;
        NiAVObject* p3D = ActorUtils::GetBodyPart3D(*spactor, eLimb, false, false);
        const NiPoint3& kPartPos = p3D ? p3D->m_kWorld.m_Translate : NiPoint3_ZERO;
        NiPoint3 pos(spactor->data.Location);
        pos.x = kPartPos.x;
        pos.y = kPartPos.y;
        spactor->SetLocationOnReference(pos);
        TaskQueueInterface_pInstance->QueueActorMoveCharController(spactor, false);
    }

    NiPointer<Actor> spmount;
    if (GetTargetAsActor(spmount))
    {
        spactor->SetMountDismount(false);
        spmount->SetMountDismount(false);
    }
    RefrInteraction::ClearAllInteractions(*spactor);
    spactor->ForceUpdateCachedMovementType();
    if (spactor == TESObjectREFR_pPlayerRefr)
        BSTSingletonSDMBase_pinstanceS_PlayerCamera->StopMountMode();
    spactor->uiFlags02 &= ~0x10;
}
}   // namespace ns_MountInteraction_EndMountState

// @f4 0x142be01c0
// src: PC_PDB_2019 0x142aa9930: fHorseControlsDampenTimeMultiplierS. One definition, two functions: its dynamic initializer 0x142aa9930 and its atexit
// destructor 0x142be01c0.
SettingT<INISettingCollection> fHorseControlsDampenTimeMultiplierS("fHorseControlsDampenTimeMultiplier:Controls", 10.0f);
