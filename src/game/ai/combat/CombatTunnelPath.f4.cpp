// Functions of game/ai/combat/CombatTunnelPath in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "MagicTarget.h"
#include "ActorValueOwner.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include <float.h>
#include "TESForm.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "Actor.h"
#include "AITimer.h"
#include "BSIntrusiveRefCounted.h"
#include "BSPathingLocation.h"
#include "BSTArray_inst.h"
#include "Setting.h"
#include <new>
#include "shared/CombatBlackboardKey.h"
#include "shared/NiTFlags.h"
#include "NiPointer.h"
#include "BSHandleRefObject.h"
#include "shared/ActorHandle.h"
#include "AIProcess.h"
#include "ActorState.h"
#include "shared/BGSSaveGameBuffer.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "shared/BSPathingSolution.h"
#include "BSPointerHandle.h"
#include "shared/HandleManager.h"
#include "shared/BSPathingSearchParameters.h"
#include "shared/BSPathingActorAttributes.h"
#include "types/CombatEventSource.h"
#include "types/CombatController.h"
#include "types/CombatObjectBase.h"
#include "types/ActorMover.h"
#include "types/BGSKeyword.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/BSMovementDataChangedEvent.h"
#include "types/BSTransformDeltaEvent.h"
#include "types/BSSubGraphActivationUpdate.h"
#include "types/BGSLocation.h"
#include "types/CombatGroup.h"
#include "types/CombatInventory.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/BSPathingGoal.h"
#include "types/BSPathingRestrictions.h"
#include "types/BSVirtualPathingNode.h"
#include "types/BSPathingStart.h"

// @f4 0x1409b97a0  game/ai/combat/CombatTunnelPath.cpp:66
namespace ns_CombatTunnelPathController_dtor {
class CombatTargetSelector : public NiRefObject {};
class CombatPath;




class Actor {
public:
    char formData[0x20];
    BSHandleRefObject handleRef;
    char refrData[0x328 - 0x30];
    CombatController* pCombatController;
};

extern bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(ActorHandle& aHandle, Actor*& spSmartPointerOut);

class BSPathingSolution {
public:
    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            BSPathingSolution_dtor(this);
            MemoryManager::Instance().Deallocate(this, false);
        }
    }
    static void BSPathingSolution_dtor(BSPathingSolution* self);
    volatile long refCount;
};
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class P> class BSTSmartPointer {
public:
    ~BSTSmartPointer() { if (pObject) pObject->DecRefCount(); }
    T* pObject;
};



class CombatPathController : public CombatObjectBase {
public:
    NiPointer<NiRefObject> spPath;
};

class CombatTunnelPathController;
struct CombatPtr {
    const void* pPointer;
    unsigned int uiOffset;
    CombatPtr(CombatTunnelPathController* apController);
};
extern void CombatPtr_ctor(CombatPtr* self, CombatTunnelPathController* apController);
inline CombatPtr::CombatPtr(CombatTunnelPathController* apController) { CombatPtr_ctor(this, apController); }

extern unsigned int CombatEventT_CombatPathTeleportEvent_uiEventID;
extern unsigned int CombatEventT_CombatPathStartedEvent_uiEventID;
extern void CombatEventSource_Unregister(CombatController* self, unsigned int auiEventID, const CombatPtr& arObjectPtr);

class CombatTunnelPathController : public CombatPathController {
public:
    virtual ~CombatTunnelPathController();
protected:
    void ExitTunnel(Actor* apActor, CombatPath* apPath);
public:

    ActorHandle hActor;
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spPath;
    NiPointer<CombatTargetSelector> spTargetSelector;
    AITimer TunnelTimer;
    AITimer UpdateTimer;
    int Flags;
};

// src: PC_PDB_2019 0x1409b97a0
CombatTunnelPathController::~CombatTunnelPathController()
{
    // Q14: the 16-byte slot only keeps the out-param in a frame slot (an 8-byte local takes a parameter home here)
    struct { Actor* pActor; Actor* pSpare; } slot;
    slot.pActor = 0;
    Actor*& spactor = slot.pActor;
    ActorHandle hHandle = hActor;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(hHandle, spactor);
    Actor* pActor = spactor;
    if (pActor) {
        if ((Flags & 1) && pActor->pCombatController) {
            CombatPtr ptrDestroyed(this);
            CombatEventSource_Unregister(pActor->pCombatController, CombatEventT_CombatPathTeleportEvent_uiEventID, ptrDestroyed);
            CombatPtr ptrDeleted(this);
            CombatEventSource_Unregister(pActor->pCombatController, CombatEventT_CombatPathStartedEvent_uiEventID, ptrDeleted);
        }
        if (!(-FLT_MAX >= TunnelTimer.fTargetTime))
            ExitTunnel(pActor, 0);
        pActor->handleRef.DecRefCount();
    }
}
}   // namespace ns_CombatTunnelPathController_dtor

// @f4 0x1409b9910  game/ai/combat/CombatTunnelPath.cpp:86
namespace ns_CombatTunnelPathController_Init {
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

    BSUntypedPointerHandle(const BSUntypedPointerHandle& rhs) : uiHandle(rhs.uiHandle) {}
    ~BSUntypedPointerHandle() { uiHandle = 0; }

    uint32_t uiHandle;   // name is a guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};
class HandleManager;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    long DecRefCount()
    {
        long lRefCount = _InterlockedDecrement(&m_uiRefCount);
        if (lRefCount == 0)
            DeleteThis();
        return lRefCount;
    }

    long m_uiRefCount;   // +0x08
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

class TESFile;
class CombatController;
class TESBoundObject;
class MovementControllerNPC;
class TESPackage;
struct __declspec(align(16)) NiPoint3A : public NiPoint3
{
};
template <class T>
class BSTSmartPointer
{
public:
    T* pPtr;  // guess
};


class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};



class BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class TESObjectCELL;
class LOADED_REF_DATA;
class BGSInventoryList;
class ExtraDataList;

struct OBJ_REFR
{
    NiPoint3A Angle;                    // +00 guess
    NiPoint3A Location;                 // +10 guess
    TESBoundObject* pObjectReference;   // +20 guess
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
    TESObjectCELL* pParentCell;                  // +B8
    OBJ_REFR data;                               // +C0
    LOADED_REF_DATA* pLoadedData;                // +F0
    BGSInventoryList* pInventoryList;            // +F8
    BSTSmartPointer<ExtraDataList> spExtraList;  // +100
    unsigned short usRefScale;                   // +108
    unsigned char eModelState;                   // +10A
    bool bPredestroyed;                          // +10B
};



class IPostAnimationChannelUpdateFunctor
{
public:
    virtual ~IPostAnimationChannelUpdateFunctor();
};

class bhkCharacterMoveFinishEvent;
class bhkNonSupportContactEvent;
class bhkCharacterStateChangeEvent;
class MovementMessageUpdateRequestImmediate;
namespace PerkValueEvents { class PerkValueChangedEvent; class PerkEntryUpdatedEvent; }
class ActorCPMEvent;

class Actor : public TESObjectREFR,
              public MagicTarget,
              public ActorState,
              public BSTEventSink<BSMovementDataChangedEvent>,
              public BSTEventSink<BSTransformDeltaEvent>,
              public BSTEventSink<BSSubGraphActivationUpdate>,
              public BSTEventSink<bhkCharacterMoveFinishEvent>,
              public BSTEventSink<bhkNonSupportContactEvent>,
              public BSTEventSink<bhkCharacterStateChangeEvent>,
              public IPostAnimationChannelUpdateFunctor,
              public BSTEventSource<MovementMessageUpdateRequestImmediate>,
              public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>,
              public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>,
              public BSTEventSource<ActorCPMEvent>
{
public:
    NiTFlags<unsigned int, Actor> m_uFlags;  // +2D0
    float fUpdateTargetTimer;                // +2D4
    NiPoint3 EditorLocCoord;                 // +2D8
    NiPoint3 EditorLocRot;                   // +2E4
    TESForm* pEditorLocForm;                 // +2F0
    BGSLocation* pEditorLocation;            // +2F8
    AIProcess* pCurrentProcess;
    ActorMover* pActorMover;
    BGSKeyword* pSpeakingAnimArchType;
    BSTSmartPointer<MovementControllerNPC> spMovementController;
    TESPackage* pInitialPackage;
    CombatController* pCombatController;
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
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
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

// Combat handles can cache a raw pointer or own a reference resolved from a handle.
template<class T> class CombatHandlePtr {
public:
    explicit CombatHandlePtr(BSPointerHandle<T> handle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, spObject);
        pObject = spObject;
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
private:
    NiPointer<T> spObject;  // inferred member names
    T* pObject;
};


class CombatState;

extern float AITimer_fTimer;  // current time (guess)

class AITimer {
public:
    AITimer() {}
    float fStartTime;  // inferred
    float fDuration;   // inferred
    bool IsExpired() const { return AITimer_fTimer - fStartTime >= fDuration; }
};

class CombatBlackboard {
public:
    template <class T> T GetValue(const CombatBlackboardKey<T>& aKey) const;
};

class CombatController : public CombatEventSource {
public:
    CombatGroup* pCombatGroup;
    CombatState* pCombatState;
    CombatInventory* pCombatInventory;
    CombatBlackboard* pCombatBlackboard;
};

class CombatTargetSelector : public NiRefObject {};
class BSPathingSolution;
class CombatObject : public NiRefObject {};
class CombatPathController : public CombatObject {
public:
    NiPointer<CombatPathController> spNext;  // inferred
};
template<class T> class CombatFlagsT {
public:
    T flags;  // inferred
};

// The pathing request a combat path owns (CombatPathT keeps it at +0x40). Only the flags word at +0x144 is used here.
class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();

    uint64_t uiUnknown08;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
    uint64_t uiUnknown18;  // meaning unknown
    uint64_t uiUnknown20;  // meaning unknown
    uint64_t uiUnknown28;  // meaning unknown
    uint64_t uiUnknown30;  // meaning unknown
    uint64_t uiUnknown38;  // meaning unknown
    uint64_t uiUnknown40;  // meaning unknown
    uint64_t uiUnknown48;  // meaning unknown
    uint64_t uiUnknown50;  // meaning unknown
    uint64_t uiUnknown58;  // meaning unknown
    uint64_t uiUnknown60;  // meaning unknown
    uint64_t uiUnknown68;  // meaning unknown
    uint64_t uiUnknown70;  // meaning unknown
    uint64_t uiUnknown78;  // meaning unknown
    uint64_t uiUnknown80;  // meaning unknown
    uint64_t uiUnknown88;  // meaning unknown
    uint64_t uiUnknown90;  // meaning unknown
    uint64_t uiUnknown98;  // meaning unknown
    uint64_t uiUnknownA0;  // meaning unknown
    uint64_t uiUnknownA8;  // meaning unknown
    uint64_t uiUnknownB0;  // meaning unknown
    uint64_t uiUnknownB8;  // meaning unknown
    uint64_t uiUnknownC0;  // meaning unknown
    uint64_t uiUnknownC8;  // meaning unknown
    uint64_t uiUnknownD0;  // meaning unknown
    uint64_t uiUnknownD8;  // meaning unknown
    uint64_t uiUnknownE0;  // meaning unknown
    uint64_t uiUnknownE8;  // meaning unknown
    uint64_t uiUnknownF0;  // meaning unknown
    uint64_t uiUnknownF8;  // meaning unknown
    uint64_t uiUnknown100;  // meaning unknown
    uint64_t uiUnknown108;  // meaning unknown
    uint64_t uiUnknown110;  // meaning unknown
    uint64_t uiUnknown118;  // meaning unknown
    uint64_t uiUnknown120;  // meaning unknown
    uint64_t uiUnknown128;  // meaning unknown
    uint64_t uiUnknown130;  // meaning unknown
    uint64_t uiUnknown138;  // meaning unknown
    uint32_t uiUnknown140;  // meaning unknown
    uint32_t uiFlags;       // +0x144 (name is a guess)
};


class CombatPath : public CombatObject {
public:
    virtual void UnknownVirtual10();
    virtual void SaveGame(BGSSaveGameBuffer* apBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer* apBuffer);
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual void UnknownVirtual40();
    virtual bool GetPathDestination(BSPathingLocation& aLocation) const;
    virtual bool GetPathDistance(float& afDistance) const;
    virtual bool CheckFinalPathSegment() const;
    virtual bool CalculatePathLocation(float afDistance, NiPoint3& aLocation) const;
    virtual void UnknownVirtual68();
    virtual void UnknownVirtual70();
    virtual void SetAccelerationDecelerationMult(float afAcceleration, float afDeceleration);
    virtual void UnknownVirtual80();
    virtual CombatPathingRequest* UnknownVirtual88();   // returns the path's pathing request
};

extern CombatBlackboardKey<AITimer> CombatTunnelPathRestrictTimerKey;

class CombatTunnelPathController : public CombatPathController {
public:
    virtual void Init(CombatPath* apPath);
    BSPointerHandle<Actor> hActor;
    BSTSmartPointer<BSPathingSolution> spPath;
    NiPointer<CombatTargetSelector> spTargetSelector;
    AITimer TunnelTimer;
    AITimer UpdateTimer;
    CombatFlagsT<int> Flags;
};

// src: PC_PDB_2019 0x1409b9910
void CombatTunnelPathController::Init(CombatPath* apPath)
{
    CombatHandlePtr<Actor> spactor(hActor);
    CombatPathingRequest* pRequest = apPath->UnknownVirtual88();
    pRequest->uiFlags |= 0xA0000;
    uint32_t uiMode;
    if (spactor && spactor->pCombatController && !spactor->pCombatController->pCombatBlackboard->GetValue(CombatTunnelPathRestrictTimerKey).IsExpired())
        uiMode = 2;
    else
        uiMode = 1;
    pRequest->uiFlags &= 0x3FFFFFFF;
    pRequest->uiFlags |= uiMode << 30;
}
}   // namespace ns_CombatTunnelPathController_Init

// @f4 0x1409b99e0  game/ai/combat/CombatTunnelPath.cpp:98
namespace ns_CombatTunnelPathController_Start {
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

    BSUntypedPointerHandle(const BSUntypedPointerHandle& rhs) : uiHandle(rhs.uiHandle) {}
    ~BSUntypedPointerHandle() { uiHandle = 0; }

    uint32_t uiHandle;   // name is a guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};
class HandleManager;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    long DecRefCount()
    {
        long lRefCount = _InterlockedDecrement(&m_uiRefCount);
        if (lRefCount == 0)
            DeleteThis();
        return lRefCount;
    }

    long m_uiRefCount;   // +0x08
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

class TESFile;
class CombatController;
class TESBoundObject;
class MovementControllerNPC;
class TESPackage;
struct __declspec(align(16)) NiPoint3A : public NiPoint3
{
};
template <class T>
class BSTSmartPointer
{
public:
    T* pPtr;  // guess
};


class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};



class BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class TESObjectCELL;
class LOADED_REF_DATA;
class BGSInventoryList;
class ExtraDataList;

struct OBJ_REFR
{
    NiPoint3A Angle;                    // +00 guess
    NiPoint3A Location;                 // +10 guess
    TESBoundObject* pObjectReference;   // +20 guess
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
    TESObjectCELL* pParentCell;                  // +B8
    OBJ_REFR data;                               // +C0
    LOADED_REF_DATA* pLoadedData;                // +F0
    BGSInventoryList* pInventoryList;            // +F8
    BSTSmartPointer<ExtraDataList> spExtraList;  // +100
    unsigned short usRefScale;                   // +108
    unsigned char eModelState;                   // +10A
    bool bPredestroyed;                          // +10B
};



class IPostAnimationChannelUpdateFunctor
{
public:
    virtual ~IPostAnimationChannelUpdateFunctor();
};

class bhkCharacterMoveFinishEvent;
class bhkNonSupportContactEvent;
class bhkCharacterStateChangeEvent;
class MovementMessageUpdateRequestImmediate;
namespace PerkValueEvents { class PerkValueChangedEvent; class PerkEntryUpdatedEvent; }
class ActorCPMEvent;

class Actor : public TESObjectREFR,
              public MagicTarget,
              public ActorState,
              public BSTEventSink<BSMovementDataChangedEvent>,
              public BSTEventSink<BSTransformDeltaEvent>,
              public BSTEventSink<BSSubGraphActivationUpdate>,
              public BSTEventSink<bhkCharacterMoveFinishEvent>,
              public BSTEventSink<bhkNonSupportContactEvent>,
              public BSTEventSink<bhkCharacterStateChangeEvent>,
              public IPostAnimationChannelUpdateFunctor,
              public BSTEventSource<MovementMessageUpdateRequestImmediate>,
              public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>,
              public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>,
              public BSTEventSource<ActorCPMEvent>
{
public:
    NiTFlags<unsigned int, Actor> m_uFlags;  // +2D0
    float fUpdateTargetTimer;                // +2D4
    NiPoint3 EditorLocCoord;                 // +2D8
    NiPoint3 EditorLocRot;                   // +2E4
    TESForm* pEditorLocForm;                 // +2F0
    BGSLocation* pEditorLocation;            // +2F8
    AIProcess* pCurrentProcess;
    ActorMover* pActorMover;
    BGSKeyword* pSpeakingAnimArchType;
    BSTSmartPointer<MovementControllerNPC> spMovementController;
    TESPackage* pInitialPackage;
    CombatController* pCombatController;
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
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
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

// Combat handles can cache a raw pointer or own a reference resolved from a handle.
template<class T> class CombatHandlePtr {
public:
    explicit CombatHandlePtr(BSPointerHandle<T> handle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, spObject);
        pObject = spObject;
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
private:
    NiPointer<T> spObject;  // inferred member names
    T* pObject;
};

class CombatPtr {
public:
    void* pObject;  // inferred
    uint32_t uiUnknown08;  // meaning unknown
};

class CombatTunnelPathController;
CombatPtr* CombatPtr_ctor(CombatPtr*, CombatTunnelPathController*);

class CombatDelegateBase {
public:
    typedef void (*Callback)();
    template<class Event>
    CombatDelegateBase(CombatTunnelPathController* object, void (*callback)(const CombatPtr&, const Event&))
    {
        CombatPtr_ctor(&Object, object);
        pCallback = reinterpret_cast<Callback>(callback);
    }

    CombatPtr Object;  // inferred
    Callback pCallback;  // inferred
};

class CombatPathTeleportEvent;
void CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatPathTeleportEvent(const CombatPtr&, const CombatPathTeleportEvent&);
class CombatPathStartedEvent;
void CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatTunnelPathController(const CombatPtr&, const CombatPathStartedEvent&);
extern unsigned int CombatEventT_CombatPathTeleportEvent_uiEventID;  // CombatPathTeleportEvent
extern unsigned int CombatEventT_CombatPathStartedEvent_uiEventID;  // CombatPathStartedEvent

class CombatEventSource {
protected:
    void Register(unsigned int, const CombatDelegateBase&);
    friend class CombatTunnelPathController;
};
class CombatController : public CombatEventSource {};

class CombatPath;
class CombatTargetSelector : public NiRefObject {};
class CombatObject : public NiRefObject {};
class CombatPathController : public CombatObject {
public:
    NiPointer<CombatPathController> spNext;  // inferred from AddPathController
};

template<class T> class CombatFlagsT {
public:
    T flags;  // inferred
};

class CombatTunnelPathController : public CombatPathController {
public:
    virtual void Start(CombatPath*);
    BSPointerHandle<Actor> hActor;
    BSTSmartPointer<BSPathingSolution> spPath;
    NiPointer<CombatTargetSelector> spTargetSelector;
    AITimer TunnelTimer;
    AITimer UpdateTimer;
    CombatFlagsT<int> Flags;
};

// src: PC_PDB_2019 0x1409b99e0
void CombatTunnelPathController::Start(CombatPath*)
{
    CombatHandlePtr<Actor> spactor(hActor);
    if (spactor && spactor->pCombatController) {
        spactor->pCombatController->Register(CombatEventT_CombatPathTeleportEvent_uiEventID, CombatDelegateBase(this, CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatPathTeleportEvent));
        spactor->pCombatController->Register(CombatEventT_CombatPathStartedEvent_uiEventID, CombatDelegateBase(this, CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatTunnelPathController));
        Flags.flags |= 1;
    }
}
}   // namespace ns_CombatTunnelPathController_Start

// @f4 0x1409b9ac0  game/ai/combat/CombatTunnelPath.cpp:112
namespace ns_CombatTunnelPathController_Update {
extern const unsigned BSUntypedPointerHandle_21_5_hNull;
class TESObjectREFR : public TESForm, public BSHandleRefObject {};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  explicit NiPointer(T *object) : m_pObject(object) {
    if (object)
      object->IncRefCount();
  }
  NiPointer(const NiPointer &rhs) : m_pObject(rhs.m_pObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    if (m_pObject != apObject) {
      T *pOld = m_pObject;
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(BSUntypedPointerHandle_21_5_hNull) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned int iBits;
};

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry
    BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut);
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut);
};
// @f4-second-body 0x140023740
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
class Actor;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
extern float AITimer_fTimer;
extern float fCombatPathingTunnelControllerUpdateTime_uValue_str;
class AITimer {
public:
  float fStartTime, fTargetTime;
  bool Running() const {
    if (fTargetTime <= -FLT_MAX)
      return false;
    return true;
  }
  bool IsForced() const {
    return fTargetTime > -FLT_MAX && !(fTargetTime >= 0.0f);
  }
  bool Expired() const { return AITimer_fTimer - fStartTime >= fTargetTime; }
  void Start(float seconds) {
    fStartTime = AITimer_fTimer;
    fTargetTime = seconds;
  }
  void Clear() {
    fTargetTime = -FLT_MAX;
    fStartTime = -FLT_MAX;
  }
};
class CombatBlackboard {
public:
  template <class T> T GetValue(const CombatBlackboardKey<T> &) const;
};
extern CombatBlackboardKey<AITimer> CombatTunnelPathRestrictTimerKey;
class CombatController {
public:
  char controllerState[0x58];
  CombatBlackboard *pCombatBlackboard;
};
class bhkCharacterController {
public:
  char supportState[0x41c];
  unsigned eSupportMaterial, eSupportLayer;
  unsigned QSupportMaterial() const { return eSupportMaterial; }
  unsigned QSupportLayer() const { return eSupportLayer; }
};
class TES {
public:
  unsigned GetLandMaterialType(const NiPoint3 &);
};
extern TES *tes_2;
class BGSMaterialType : public TESForm {
public:
  char materialState[0x5c];
  unsigned uiFlags;
  static BGSMaterialType *GetMaterialFromID(unsigned);
  bool QCanTunnel() const { return ((uiFlags >> 2) & 1) != 0; }
};
class Actor : public TESObjectREFR {
public:
  char referenceState[0xa0];
  NiPoint3 Location;
  char actorState[0x24c];
  CombatController *pCombatController;
  bool IsMovementAnimationDriven() const;
  bhkCharacterController *GetCharController() const;
};
class CombatPathingRequest {
public:
  char requestState[0x144];
  int Flags;
  unsigned char GetSearchType() const { return (Flags >> 30) & 3; }
  void SetSearchType(unsigned mode) {
    Flags = (Flags & 0x3fffffff) | (mode << 30);
  }
};
class CombatPath {
public:
  virtual ~CombatPath();
  virtual void DeleteThis();
  virtual void GetObjectType();
  virtual void SaveGame();
  virtual void LoadGame();
  virtual void Update();
  virtual void Queue();
  virtual void Start();
  virtual void slot8();
  virtual void slot9();
  virtual void GetPathDistance();
  virtual void CheckFinalPathSegment();
  virtual void CalculatePathLocation();
  virtual void slot13();
  virtual void slot14();
  virtual void SetAccelerationDecelerationMult();
  virtual void GetPathRequest();
  virtual CombatPathingRequest *GetPathingRequest();
  char pathState[12];
  unsigned eState;
  void Restart();
};
class CombatPathController : public NiRefObject {
public:
  CombatPath *spPath;
};
class CombatTargetSelector;
class CombatTunnelPathController : public CombatPathController {
public:
  virtual void Update(CombatPath *apPath);
  ActorHandle hActor;
  CombatPathController* spPath;
  CombatTargetSelector* spTargetSelector;
  AITimer TunnelTimer, UpdateTimer;
  int Flags;

protected:
  void ExitTunnel(Actor *, CombatPath *);
  void EnterTunnel(Actor *, CombatPath *);
};

template <class T> class CombatHandlePtr {
public:
  NiPointer<T> spObject;
  T *pObject;
  CombatHandlePtr(ActorHandle handle) {
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(
        handle, spObject);
    pObject = spObject.m_pObject;
  }
  operator T *() const { return pObject; }
  T *operator->() const { return pObject; }
};
// src: PC_PDB_2019 0x1409b9ac0
void CombatTunnelPathController::Update(CombatPath *apPath) {
  if (TunnelTimer.Running()) {
    if (TunnelTimer.Expired()) {
      CombatHandlePtr<Actor> spactor(hActor);
      if (spactor && apPath->eState != 1) {
        ExitTunnel(spactor, apPath);
        apPath->Restart();
      }
    }
  } else if (UpdateTimer.Running() && UpdateTimer.Expired()) {
    CombatHandlePtr<Actor> spactor(hActor);
    if (spactor) {
      bool resetTimer = UpdateTimer.IsForced();
      if (!resetTimer && !spactor->IsMovementAnimationDriven()) {
        const bhkCharacterController *controller = spactor->GetCharController();
        unsigned material =
            controller && controller->QSupportMaterial()
                ? controller->QSupportMaterial()
                : (controller && controller->QSupportLayer() == 17
                       ? tes_2->GetLandMaterialType(spactor->Location)
                       : 0);
        BGSMaterialType *type =
            material ? BGSMaterialType::GetMaterialFromID(material) : 0;
        resetTimer = type && type->QCanTunnel();
      }
      if (resetTimer)
        UpdateTimer.Clear();
      if (!UpdateTimer.Running())
        EnterTunnel(spactor, apPath);
      else
        UpdateTimer.Start(fCombatPathingTunnelControllerUpdateTime_uValue_str);
    }
  }
  CombatPathingRequest *request = apPath->GetPathingRequest();
  if (request->GetSearchType() == 2) {
    CombatHandlePtr<Actor> spactor(hActor);
    unsigned mode;
    if (spactor && spactor->pCombatController &&
        !spactor->pCombatController->pCombatBlackboard->GetValue(CombatTunnelPathRestrictTimerKey)
             .Expired())
      mode = 2;
    else
      mode = 1;
    request->SetSearchType(mode);
  }
}
}   // namespace ns_CombatTunnelPathController_Update

// @f4 0x1409ba070  game/ai/combat/CombatTunnelPath.cpp:355
namespace ns_CombatTunnelPathController_LoadGame {
struct BGSLoadGameBuffer
{
    virtual void unk00() = 0;
    virtual uint8_t GetVersion() = 0;
};

struct PathingSolutionRef
{
    void* object;
};

struct CombatObject
{
    virtual void unk00() = 0;
    virtual void DeleteThis() = 0;
    long refCount;
};

struct NiRefObject
{
    virtual void unk00() {}
    virtual void DeleteThis() {}
    long m_uiRefCount;
};

struct CombatDelegate;

struct EventSource
{
    void CombatEventSource_Register(uint32_t event, const CombatDelegate* delegate);
};

struct LocalActor
{
    uint8_t unk00[0x20];
    NiRefObject pathRef;
    uint8_t unk30[0x2f8];
    EventSource* pCombatController;
};

struct CombatDelegate
{
    void* unk00;
    void* handleBits;
    void (*pFunction)();
};

struct PathingStreamLoadGame;

typedef void (*PathingStreamEntry)(PathingStreamLoadGame*, PathingSolutionRef*);

void PathingStreamLoadGame_dtor(PathingStreamLoadGame* stream);

struct PathingStreamLoadGame
{
    PathingStreamEntry* vftable;
    BGSLoadGameBuffer* apLoadGameBuffer;

    ~PathingStreamLoadGame()
    {
        PathingStreamLoadGame_dtor(this);
    }
};

struct CombatFlagsObj
{
    uint32_t flags;
};

__declspec(noalias) void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(uint32_t* handle, LocalActor** actor);

struct ActorPtr
{
    LocalActor* p;
    LocalActor* cached;

    ActorPtr(uint32_t handle)
    {
        p = 0;
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&handle, &p);
    }

    ~ActorPtr() throw() {}
};

struct CombatTunnelPathController
{
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint8_t unk00[0x10];
    uint32_t hActor;
    uint32_t unk1c;
    PathingSolutionRef spPath;
    CombatObject* spTargetSelector;
    uint64_t tunnelTimer;
    uint64_t updateTimer;
    CombatFlagsObj Flags;
};

extern uint32_t CombatEventT_CombatPathTeleportEvent_uiEventID;
extern uint32_t CombatEventT_CombatPathStartedEvent_uiEventID;

void CombatPathController_LoadGame(CombatTunnelPathController* controller, BGSLoadGameBuffer* buffer);
void BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(BGSLoadGameBuffer* buffer, uint32_t* handle);
void AITimer_LoadGame(uint64_t* timer, BGSLoadGameBuffer* buffer);
void CombatFlagsT_int_LoadGame(CombatFlagsObj* flags, BGSLoadGameBuffer* buffer);
void PathingStreamLoadGame_ctor(PathingStreamLoadGame* stream, BGSLoadGameBuffer* buffer);
void PathingStreamLoadGame_dtor(PathingStreamLoadGame* stream);
CombatObject* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(BGSLoadGameBuffer* buffer);
void CombatPtr_ctor(CombatDelegate* delegate, void* controller);
void CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatPathTeleportEvent();
void CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatTunnelPathController();

// src: PC_PDB_2019 0x1409ba070
void CombatTunnelPathController::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    BGSLoadGameBuffer* stream = apLoadGameBuffer;

    CombatPathController_LoadGame(this, stream);
    BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(stream, &hActor);
    AITimer_LoadGame(&tunnelTimer, stream);
    AITimer_LoadGame(&updateTimer, stream);

    if (stream->GetVersion() >= 0x1a)
        CombatFlagsT_int_LoadGame(&Flags, stream);
    else
        Flags.flags |= 1;

    PathingStreamLoadGame pathStream;
    PathingStreamLoadGame_ctor(&pathStream, stream);
    pathStream.vftable[14](&pathStream, &spPath);

    CombatObject* loaded = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(stream);
    CombatObject* previous = spTargetSelector;
    if (previous != loaded)
    {
        if (loaded)
            _InterlockedIncrement(&loaded->refCount);
        spTargetSelector = loaded;
        if (previous && _InterlockedDecrement(&previous->refCount) == 0)
            previous->DeleteThis();
    }

    ActorPtr spactor(hActor);

    if (Flags.flags & 1)
    {
        if (spactor.p && spactor.p->pCombatController)
        {
            CombatDelegate first;
            CombatPtr_ctor(&first, this);
            first.pFunction = &CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatPathTeleportEvent;
            spactor.p->pCombatController->CombatEventSource_Register(CombatEventT_CombatPathTeleportEvent_uiEventID, &first);

            CombatDelegate second;
            CombatPtr_ctor(&second, this);
            second.pFunction = &CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatTunnelPathController;
            spactor.p->pCombatController->CombatEventSource_Register(CombatEventT_CombatPathStartedEvent_uiEventID, &second);
        }
    }

    if (spactor.p)
    {
        NiRefObject* obj = &spactor.p->pathRef;
        if ((_InterlockedDecrement(&obj->m_uiRefCount) & 0x3ff) == 0)
            obj->DeleteThis();
    }
}
}   // namespace ns_CombatTunnelPathController_LoadGame

// @f4 0x1409ba250  game/ai/combat/CombatTunnelPath.cpp:214
namespace ns_CombatTunnelPathController_EnterTunnel {
namespace ActionInput
{
    struct Data
    {
        Data(bool abData) : iUnknown00(abData) {}
        int iUnknown00;  // meaning unknown
    };
}

class CombatAnimation
{
public:
    enum ANIM {};
    static bool Execute(Actor* apActor, ANIM aeAnim, ActionInput::Data aData);
};

namespace BSRandom
{
    float Float(float afMin, float afMax);
}

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

template<class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOldObject = m_pObject;
        if (pOldObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOldObject)
                pOldObject->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

class HandleManager;
struct HandleEntry
{
    uint32_t uiUnknown00;  // meaning unknown
    BSHandleRefObject* pUnknown08;  // meaning unknown
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // @f4-second-body 0x140023740
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle, NiPointer<T>& aspObject)
    {
        const uint32_t uiIndexMask = 0x1fffff;
        const uint32_t uiAgeMask = 0x3e00000;
        const uint32_t uiInUseBit = 0x4000000;
        uint32_t uiHandle = ahHandle.iBits;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & uiIndexMask;
            uint32_t uiAge = uiHandle & uiAgeMask;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pUnknown08);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiUnknown00 & uiInUseBit) || (rEntry.uiUnknown00 & uiAgeMask) != uiAge
                || (aspObject.m_pObject->NiRefObject::GetRefCount() >> 11) != uiIndex)
            {
                ahHandle.iBits = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject.m_pObject != 0;
    }
};

template<class T>
class CombatHandlePtr
{
public:
    explicit CombatHandlePtr(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > aHandle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(aHandle, spUnknown00);
        pUnknown08 = spUnknown00.m_pObject;
    }

    NiPointer<T> spUnknown00;  // meaning unknown
    T* pUnknown08;  // meaning unknown
};

class MovementMessage;
class BSPathingNode
{
public:
    BSPathingLocation Unknown00;  // meaning unknown
    MovementMessage* pUnknown30;  // meaning unknown
    NiPoint3 Unknown38;  // meaning unknown
};

template<> class BSTSmallArray<BSVirtualPathingNode, 2>
    : public BSTSmallArrayHeapAllocator<112>, public BSTArrayBase {};

class BSPathingSolution : public BSIntrusiveRefCounted
{
public:
    BSTSmallArray<BSVirtualPathingNode, 2> VirtualPathingNodes;
    int iFirstLoadedVirtualNodeIndex;
    int iLastLoadedVirtualNodeIndex;
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes;
};

template<class T, template<class> class Policy>
class BSTSmartPointer
{
public:
    T* pPtr;
};



class BSPathingAvoidNodeArray;



template<> class BSTSmallArray<unsigned int, 1>
    : public BSTSmallArrayHeapAllocator<4>, public BSTArrayBase {};

struct MovementActorAvoidanceParameters
{
    BSTSmallArray<unsigned int, 1> Unknown00;  // meaning unknown
    uint32_t uiUnknown18;  // meaning unknown
};

struct MeanderSettingsData
{
    uint32_t uiUnknown00;  // meaning unknown
    float fUnknown04;  // meaning unknown
    float fUnknown08;  // meaning unknown
    float fUnknown0C;  // meaning unknown
    float fUnknown10;  // meaning unknown
};

class IMovementParameters;

class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();

    BSPathingStart Start;
    BSPathingGoal Goal;
    BSPathingRestrictions Restrictions;
    BSPathingSearchParameters SearchParameters;
    BSPathingActorAttributes ActorAttributes;
    MovementActorAvoidanceParameters ActorAvoidanceParameters;
    BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount> spDefaultParameters;
    MeanderSettingsData MeanderSettings;
    BSTArray<BSPathingStart, BSTArrayHeapAllocator> OptionalStartArray;
    bool bShouldMotionCorrectStartIdle;
    bool bRequiresPathStartIdle;
    bool bDisablePathEndIdle;
};

template<class T>
class CombatFlagsT
{
public:
    T Flags;
};

class CombatPathingRequest : public BSPathingRequest
{
public:
    ActorHandle hActor;
    CombatFlagsT<int> Flags;
};

class CombatObject : public NiRefObject {};
class CombatPathController : public CombatObject
{
    NiPointer<CombatPathController> spUnknown10;  // meaning unknown
};

class CombatPath : public CombatObject
{
public:
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual40();
    virtual void UnknownVirtual48();
    virtual void UnknownVirtual50();
    virtual void UnknownVirtual58();
    virtual void UnknownVirtual60();
    virtual void UnknownVirtual68();
    virtual void UnknownVirtual70();
    virtual void UnknownVirtual78();
    virtual void UnknownVirtual80();
    virtual CombatPathingRequest* UnknownVirtual88() const;
    void Fail();
};

class CombatTargetSelector : public NiRefObject
{
public:
    enum PRIORITY {};
};

class CombatTargetSelectorPreferred : public CombatTargetSelector
{
public:
    CombatTargetSelectorPreferred(CombatController* apController, Actor* apTarget, PRIORITY aePriority);
};

extern SettingT<GameSettingCollection> fCombatPathingTunnelSpeed;
extern SettingT<GameSettingCollection> fCombatPathingTunnelTimeMin;
extern SettingT<GameSettingCollection> fCombatPathingTunnelTimeMax;
extern SettingT<GameSettingCollection> fCombatPathingTunnelMaximumTime;
extern float AITimer_fTimer;

float TESObjectREFR_GetDistanceFromPoint(const TESObjectREFR* apReference, const NiPoint3& arPoint);
void Actor_ForceDetect(Actor* apActor, Actor* apTarget, bool abImmediate, float afTime);

class CombatTunnelPathController : public CombatPathController
{
    ActorHandle hActor;
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spPath;
    NiPointer<CombatTargetSelector> spTargetSelector;
    AITimer TunnelTimer;

protected:
    void EnterTunnel(Actor* apActor, CombatPath* apPath);
};

// src: PC_PDB_2019 0x1409ba250
void CombatTunnelPathController::EnterTunnel(Actor* apActor, CombatPath* apPath)
{
    if (CombatAnimation::Execute(apActor, static_cast<CombatAnimation::ANIM>(0x24), true))
    {
        const BSPathingSolution* pPath = spPath.pPtr;
        unsigned int uiNode = -1;
        for (int iNode = pPath ? static_cast<int>(pPath->CurrentPathingNodes.size) - 1 : -1;
             iNode >= 0 && uiNode == -1; --iNode)
        {
            if (static_cast<const BSPathingNode*>(pPath->CurrentPathingNodes.data)[iNode].Unknown00.uiClientData & 8)
                uiNode = iNode;
        }

        float fSpeed;
        float fDistance;
        if (uiNode < static_cast<unsigned int>(-1))
        {
            const BSPathingNode* pNodes = static_cast<const BSPathingNode*>(pPath->CurrentPathingNodes.data);
            fDistance = TESObjectREFR_GetDistanceFromPoint(apActor, pNodes[uiNode].Unknown00.Location);
            fSpeed = fCombatPathingTunnelSpeed.uValue.f;
        }
        else
        {
            fSpeed = fCombatPathingTunnelSpeed.uValue.f;
            fDistance = fSpeed;
        }
        const float fMaximumTime = fCombatPathingTunnelMaximumTime.uValue.f;
        const float fMin = fCombatPathingTunnelTimeMin.uValue.f;
        const float fMax = fCombatPathingTunnelTimeMax.uValue.f;
        const float fVariation = BSRandom::Float(fMin, fMax);
        float fTime = fVariation + fDistance / fSpeed;
        if (fTime >= fMaximumTime)
            fTime = fMaximumTime;

        AITimer& rTimer = TunnelTimer;
        rTimer.fStartTime = AITimer_fTimer;
        rTimer.fTargetTime = fTime;
        apPath->UnknownVirtual88()->Flags.Flags |= 0xc0000000;

        CombatHandlePtr<Actor> sptarget(apActor->hCurrentCombatTarget);
        Actor* pTarget = sptarget.pUnknown08;
        if (pTarget && apActor->pCombatController)
        {
            Actor_ForceDetect(apActor, pTarget, false, fTime);
            void* pMemory = MemoryManager::Instance().Allocate(0x38, 0, false);
            spTargetSelector = pMemory
                ? new (pMemory) CombatTargetSelectorPreferred(apActor->pCombatController, pTarget,
                                                             static_cast<CombatTargetSelector::PRIORITY>(3))
                : 0;
        }
    }
    else
        apPath->Fail();
}
}   // namespace ns_CombatTunnelPathController_EnterTunnel
