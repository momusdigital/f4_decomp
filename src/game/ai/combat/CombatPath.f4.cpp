// Functions of game/ai/combat/CombatPath in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "MagicTarget.h"
#include "ActorValueOwner.h"
#include "BSPathingLocation.h"
#include <new>
#include <intrin.h>
#include "NiRefObject.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "Setting.h"
#include "MemoryManager.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSPointerHandle.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "Actor.h"
#include <float.h>
#include "AITimer.h"
#include "NiPointer.h"
#include "BSIntrusiveRefCounted.h"
#include "BSReadWriteLock.h"
#include "BSTSingletonSDM.h"
#include "shared/AlwaysMatchFunctor.h"
#include "shared/BGSSaveLoadBuffer.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/CombatEvent.h"
#include "shared/NiTFlags.h"
#include "shared/HandleManager.h"
#include "shared/CombatPathDestinationLocation.h"
#include "shared/BSAutoLockWriteLockPolicy.h"
#include "AIProcess.h"
#include "ActorState.h"
#include "shared/BGSSaveGameBuffer.h"
#include "BSTArray_inst.h"
#include "BSFixedString.h"
#include "shared/BSPathingSolution.h"
#include "shared/BSPathingActorAttributes.h"
#include "shared/ReferenceHandle.h"
#include "types/BSActorPathingMessage.h"
#include "types/BSNavmeshInfo.h"
#include "types/BSPathingCell.h"
#include "types/CombatObjectBase.h"
#include "types/ActorMover.h"
#include "types/BGSKeyword.h"
#include "types/BGSLocation.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/BSPathingNode.h"
#include "NiPoint3A.h"
#include "types/BSPathingDoor.h"
#include "types/ActorLockData.h"
#include "types/PathingRequestFlyLand.h"
#include "types/BSPathingRequest.h"
#include "types/BGSWorldLocation.h"
#include "OBJ_REFR.h"
#include "types/BSPathingRestrictions.h"

// @f4 0x1411d8ee0  game/ai/combat/CombatPath.cpp:128
namespace ns_CombatPath_dtor {
namespace BSCRC32 {
void GenerateCRC(unsigned int& arCRC, uint64_t auiVal, unsigned int auiStart);
}





class CombatObject : public CombatObjectBase {
};

class CombatPathController : public CombatObject {
};


class CombatPath;

struct QueuedPathEntry;

class QueuedPathTableKernel {
public:
    bool BSTScatterTableKernel_ConditionalRemoveAt_CombatPath(QueuedPathEntry* apEntries, unsigned int auiHash, const CombatPath* const& arKey, AlwaysMatchFunctor& arFunctor);

    bool Remove(const CombatPath* const& arKey, uint64_t aRawKey) {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aRawKey, 0);
        AlwaysMatchFunctor functor;
        return BSTScatterTableKernel_ConditionalRemoveAt_CombatPath(pEntries, uiHash, arKey, functor);
    }

    void* field00;
    void* field08;
    void* field10;
    void* field18;
    QueuedPathEntry* pEntries;
};

class CombatPathManager {
public:
    void RemoveQueuedPath(const CombatPath* apPath) {
        const CombatPath* pKey = apPath;
        BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> lock(PathLock);
        QueuedPaths.Remove(pKey, reinterpret_cast<uint64_t>(apPath));
    }

    void* field00;
    void* field08;
    QueuedPathTableKernel QueuedPaths;
    BSReadWriteLock PathLock;
};

extern "C" CombatPathManager* BSTSingletonSDMBase_pinstanceS_CombatPathManager;

class CombatPath : public CombatObject {
public:
    virtual ~CombatPath();

    uint32_t hActor;
    int32_t eState;
    int32_t eLastState;
    int32_t eSpeed;
    AITimer RetryTimer;
    AITimer WaitTimer;
    NiPointer<CombatPathController> spPathController;
    int32_t Flags;
};

// src: PC_PDB_2019 0x1411d8ee0
CombatPath::~CombatPath()
{
    BSTSingletonSDMBase_pinstanceS_CombatPathManager->RemoveQueuedPath(this);
}
}   // namespace ns_CombatPath_dtor

// @f4 0x1411d9a10  game/ai/combat/CombatPath.cpp:284
namespace ns_CombatPath_SetPath {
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
template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};
class TESBoundObject;
class MovementControllerNPC;
class TESPackage;
struct __declspec(align(16)) NiPoint3A : public NiPoint3
{
};
class BSIntrusiveRefCounted
{
public:
    long uiRefCount;
};

// The reference policy of BSTSmartPointer for BSIntrusiveRefCounted objects.
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apObject)
    {
        _InterlockedIncrement(&apObject->uiRefCount);
    }
    static void Release(T* apObject)
    {
        if (apObject && _InterlockedDecrement(&apObject->uiRefCount) == 0)
            delete apObject;
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apPtr) : pPtr(apPtr)
    {
        if (pPtr)
            RefManager<T>::Acquire(pPtr);
    }
    ~BSTSmartPointer() { RefManager<T>::Release(pPtr); }
    const BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        T* pNew = arOther.pPtr;
        T* pOld = pPtr;
        if (pNew != pOld)
        {
            if (pNew)
                RefManager<T>::Acquire(pNew);
            pPtr = pNew;
            RefManager<T>::Release(pOld);
        }
        return *this;
    }
    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTEventSource
{
public:
    BSTArray<BSTEventSink<Event>*> Sinks;               // +00 guess
    BSTArray<BSTEventSink<Event>*> PendingRegisters;    // +18 guess
    BSTArray<BSTEventSink<Event>*> PendingUnregisters;  // +30 guess
    BSSpinLock Lock;                                    // +48 guess
    bool bNotifying;                                    // +50 guess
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

class BSMovementDataChangedEvent;
class BSTransformDeltaEvent;
class BSSubGraphActivationUpdate;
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

class CombatEventSource
{
protected:
    template <class Event>
    bool NotifyInternal(Event& arEvent);
public:
    template <class Event>
    void Notify(const Event& arEvent) { NotifyInternal(arEvent); }  // name inferred (public wrapper)
};

class CombatController : public CombatEventSource
{
};

extern char MemoryManager_Instance_cbuffer[];        // MemoryManager singleton storage
extern unsigned int MemoryManager_Instance_uiinitFence;  // its init fence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void Deallocate(void* pMemory, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

inline void operator delete(void* pMemory)
{
    MemoryManager::GetSingleton().Deallocate(pMemory, false);
}

// Only the parts this function needs.
class BSPathingSolution : public BSIntrusiveRefCounted
{
public:
    ~BSPathingSolution();
};

class BSActorPathingMessageQueue : public BSIntrusiveRefCounted
{
public:
    ~BSActorPathingMessageQueue();
};
class BSPathingStreamWrite;
class BSPathingStreamRead;
class CombatNavmeshSearch;
class CombatPathBuilder;

class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();
    virtual void UnknownVirtual08();  // placeholder, not used here
    virtual void CopyTo(BSPathingRequest* apRequest) const;
    virtual void Write(BSPathingStreamWrite& arStream) const;
    virtual void Read(BSPathingStreamRead& arStream);
    virtual void UnknownVirtual28();  // placeholder, not used here
    virtual void UnknownVirtual30();  // placeholder, not used here
    virtual bool UpdateRequest();
};

class CombatPathingRequest : public BSPathingRequest
{
public:
    virtual void UnknownVirtual40();  // placeholder, not used here
    virtual void UnknownVirtual48();  // placeholder, not used here
    virtual void UnknownVirtual50();  // placeholder, not used here
    virtual void UnknownVirtual58(const BSTSmartPointer<BSPathingSolution>& arspPath);  // takes the solved path
    virtual void FinishedSearch(CombatNavmeshSearch* apSearch);
    virtual void FinishedBuilding(CombatPathBuilder* apBuilder);
};

class CombatObject : public NiRefObject
{
};


template <class T>
class CombatFlagsT
{
public:
    // Tests one flag by its bit number (name is a guess).
    bool IsSet(int aiBit) const { return (((unsigned int)Flags >> aiBit) & 1) != 0; }

    T Flags;
};

class CombatPathController;
class BSPathingLocation;

class CombatPath : public CombatObject
{
public:
    enum STATE
    {
        STATE_PATH_SET = 8  // name is a guess
    };
    enum SPEED
    {
    };

    virtual void UnknownVirtual10();  // placeholder, not used here
    virtual void SaveGame(BGSSaveGameBuffer* apBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer* apBuffer);
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual void UnknownVirtual40();  // placeholder, not used here
    virtual bool GetPathDestination(BSPathingLocation& aLocation) const;
    virtual bool GetPathDistance(float& afDistance) const;
    virtual bool CheckFinalPathSegment() const;
    virtual bool CalculatePathLocation(float afDistance, NiPoint3& aLocation) const;
    virtual void UnknownVirtual68();  // placeholder, not used here
    virtual void UnknownVirtual70();  // placeholder, not used here
    virtual void SetAccelerationDecelerationMult(float afAcceleration, float afDeceleration);
    virtual void UnknownVirtual80();  // placeholder, not used here
    virtual CombatPathingRequest* UnknownVirtual88();  // returns the path's pathing request

    void SetPath(const BSTSmartPointer<BSPathingSolution>& arspPath);

    BSPointerHandle<Actor> hActor;               // +10
    STATE eState;                                // +14
    STATE eLastState;                            // +18
    SPEED eSpeed;                                // +1C
    AITimer RetryTimer;                          // +20
    AITimer WaitTimer;                           // +28
    NiPointer<CombatPathController> spPathController;  // +30
    CombatFlagsT<int> Flags;                     // +38
};

class CombatPathStateChangeEvent
{
public:
    CombatPathStateChangeEvent(Actor* apActor, CombatPath* apPath, CombatPath::STATE aeOldState, CombatPath::STATE aeNewState)
        : pActor(apActor), pPath(apPath), eOldState(aeOldState), eNewState(aeNewState)
    {
    }

    Actor* pActor;                 // names inferred
    CombatPath* pPath;
    CombatPath::STATE eOldState;
    CombatPath::STATE eNewState;
};

class CombatPathManager
{
public:
    struct QueuedPathData
    {
        BSTSmartPointer<BSActorPathingMessageQueue> spMessageQueue;  // names inferred
        BSTSmartPointer<BSPathingRequest> spRequest;
        BSTSmartPointer<BSPathingSolution> spPath;
    };

    // Inline in the header; the game keeps one out-of-line copy of it.
    bool SetPath(const CombatPath* apPath, const BSTSmartPointer<BSPathingRequest>& arspRequest,
                 const BSTSmartPointer<BSPathingSolution>& arspPath)
    {
        QueuedPathData Data;
        Data.spRequest = arspRequest;
        Data.spPath = arspPath;
        SetPathData(apPath, Data);
        return true;
    }

protected:
    void SetPathData(const CombatPath* apPath, const QueuedPathData& arData);
};

extern CombatPathManager* BSTSingletonSDMBase_pinstanceS_CombatPathManager;  // CombatPathManager::pinstanceS (not bound in the symbol map)

// src: PC_PDB_2019 0x1411d9a10
void CombatPath::SetPath(const BSTSmartPointer<BSPathingSolution>& arspPath)
{
    CombatPathingRequest* pRequest = UnknownVirtual88();
    BSTSmartPointer<CombatPathingRequest> spRequest(pRequest);
    pRequest->UnknownVirtual58(arspPath);
    pRequest->FinishedBuilding(0);
    BSTSingletonSDMBase_pinstanceS_CombatPathManager->SetPath(this, pRequest, arspPath);

    STATE eOldState = eState;
    if (eOldState != STATE_PATH_SET)
    {
        eState = STATE_PATH_SET;
        CombatHandlePtr<Actor> spActor(hActor);
        if (spActor && spActor->pCombatController && !Flags.IsSet(4))
        {
            spActor->pCombatController->Notify(CombatPathStateChangeEvent(spActor, this, eOldState, eState));
        }
    }
}
}   // namespace ns_CombatPath_SetPath

// @f4 0x1411d9e00  game/ai/combat/CombatPath.cpp:592
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatPath_GetPathDistance_float {
#define NIPOINT3_SPECIAL_MEMBERS

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned iBits;
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &other) : iBits(other.iBits) {}
};
template <class T, class Storage = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public Storage {};


template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
  unsigned GetSize() const { return size; }
};
class BSPathingSolution;
extern void BSPathingSolution_dtor(BSPathingSolution *);
class BSPathingSolution {
public:
  long refCount;
  char virtualPathingNodeStorage[0x88 - sizeof(long)];
  int iFirstLoadedVirtualNodeIndex;
  int iLastLoadedVirtualNodeIndex;
  BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes;
  float GetLastParameter() const {
    unsigned index = CurrentPathingNodes.GetSize() - 1;
    return float(index);
  }
  float ComputeTotalPathLength() const;
  float ComputeDistanceBetweenParameters(float, float) const;
  static __forceinline void Destroy(BSPathingSolution *solution) {
    BSPathingSolution_dtor(solution);
    MemoryManager::Instance().Deallocate(solution, false);
  }
};
class MovementControllerNPC;
class BSActorPathingMessageQueue;
extern void *BSActorPathingMessageQueue_scalar_deleting_dtor(BSActorPathingMessageQueue *, unsigned);
class BSActorPathingMessageQueue {
public:
  long refCount;
  static void Destroy(BSActorPathingMessageQueue *queue) { BSActorPathingMessageQueue_scalar_deleting_dtor(queue, 1); }
};
class BSPathingRequest {
public:
  virtual void *DestroyInPlace(unsigned freeStorage);
  long refCount;
  static void Destroy(BSPathingRequest *request) { request->DestroyInPlace(1); }
};
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
  T *pPtr;
  BSTSmartPointer(T *object = 0) : pPtr(object) {
    if (object)
      _InterlockedIncrement(&object->refCount);
  }
  BSTSmartPointer(const BSTSmartPointer &other) : pPtr(other.pPtr) {
    if (pPtr)
      _InterlockedIncrement(&pPtr->refCount);
  }
  ~BSTSmartPointer() {
    T *old = pPtr;
    if (old && !_InterlockedDecrement(&old->refCount))
      T::Destroy(old);
  }
  T *operator->() const { return pPtr; }
  const BSTSmartPointer &operator=(const BSTSmartPointer &rhs) {
    T *old = pPtr;
    T *object = rhs.pPtr;
    if (object != old) {
      if (object)
        _InterlockedIncrement(&object->refCount);
      pPtr = object;
      if (old && _InterlockedDecrement(&old->refCount) == 0)
        T::Destroy(old);
    }
    return *this;
  }
};

class BSHandleRefObject : public NiRefObject {
public:
  void DecRef() {
    long count = _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
    if (!(count & 0x3ff))
      DeleteThis();
  }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0xc0 - 0x30];
  OBJ_REFR data;
};
class Actor : public TESObjectREFR {
public:
  const BSTSmartPointer<MovementControllerNPC> &QMovementControllerNPC() const;
};
template <class T> class NiPointer {
public:
  T *pObject;
  NiPointer &operator=(T *obj) {
    T *old = pObject;
    if (old != obj) {
      if (obj)
        obj->IncRefCount();
      pObject = obj;
      if (old)
        old->DecRef();
    }
    return *this;
  }
  NiPointer() : pObject(0) {}
  void reset() {
    if (pObject) {
      NiPointer<T> previous;
      previous.pObject = pObject;
      pObject = 0;
    }
  }
  ~NiPointer() {
    if (pObject)
      pObject->DecRef();
  }
};
struct HandleEntry {
  uint32_t iHandleEntryBits;
  NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                              NiPointer<T> &spSmartPointerOut);
};

// @f4-second-body 0x140023740
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.pObject->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut.reset();
  }
  return spSmartPointerOut.pObject != 0;
}
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorHandles;

class CombatActorPtr {
public:
  NiPointer<Actor> spHeld;
  Actor *pActor;
  explicit CombatActorPtr(BSPointerHandle<Actor> hActor) {
    ActorHandles::GetSmartPointer(hActor, spHeld);
    pActor = spHeld.pObject;
  }
  Actor *Get() const { return pActor; }
};
class IMovementQueryPathingState {
public:
  virtual ~IMovementQueryPathingState();
  virtual bool GetCurrentRequest(BSTSmartPointer<BSPathingRequest> &) const;
  virtual bool GetCurrentPath(BSTSmartPointer<BSPathingSolution> &) const;
  virtual void DidRequestComplete();
  virtual void DidRequestFail();
  virtual void Slot5();
  virtual void IsRequestBuilding();
  virtual void GetCurrentPathingState();
  virtual int IsRequestProcessing(const BSTSmartPointer<BSPathingRequest> &) const;
};
class MovementControllerNPC {
public:
  virtual ~MovementControllerNPC();
  virtual void Initialize();
  virtual void Update();
  virtual void *QueryInterface(const void *);
};

extern char IMovementQueryPathingState_TypeString;
struct BSReadLockGuard {
  BSReadWriteLock *pLock;
  explicit BSReadLockGuard(BSReadWriteLock &lock) : pLock(&lock) { lock.LockForRead(); }
  ~BSReadLockGuard() {
    if (pLock)
      pLock->UnlockRead();
  }
};
namespace BSCRC32 {
void GenerateCRC(unsigned &, uint64_t, unsigned);
}
class CombatPath;
class CombatPathManager {
public:
  struct QueuedPathData {
    BSTSmartPointer<BSActorPathingMessageQueue> spMessageQueue;
    BSTSmartPointer<BSPathingRequest> spRequest;
    BSTSmartPointer<BSPathingSolution> spSolution;
  };
  struct Entry {
    const CombatPath *key;
    QueuedPathData value;
    Entry *next;
  };
  struct PathTable {
    uint64_t allocator;
    unsigned metadata, capacity;
    unsigned freeCount, lastFree;
    Entry *sentinel;
    uint64_t allocatorState;
    Entry *entries;
    bool GetAt(const CombatPath *const &apPath, QueuedPathData &pathData) const {
      Entry *entry = Find(apPath);
      bool found = entry != 0;
      if (found) {
        pathData = entry->value;
      }
      return found;
    }
    __forceinline Entry *Find(const CombatPath *path) const {
      unsigned hash;
      BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(path), 0);
      Entry *found = 0;
      if (entries) {
        Entry *entry = entries + (size_t(capacity - 1) & hash);
        if (entry && entry->next) {
          do {
            if (entry->key == path) {
              found = entry;
              break;
            }
            entry = entry->next;
          } while (entry && entry != sentinel);
        }
      }
      return found;
    }
  };
  uint64_t singletonStorage;
  PathTable PathMap;
  BSReadWriteLock Lock;
  bool GetPath(const CombatPath *, BSTSmartPointer<BSPathingRequest> &,
               BSTSmartPointer<BSPathingSolution> &);
};

// @f4-second-body 0x1411ded10
inline bool CombatPathManager::GetPath(const CombatPath *apPath,
                                       BSTSmartPointer<BSPathingRequest> &arspRequest,
                                       BSTSmartPointer<BSPathingSolution> &arspPath) {
  bool result = false;
  QueuedPathData pathData;
  bool found;
  {
    BSReadLockGuard guard(Lock);
    found = PathMap.GetAt(apPath, pathData);
  }
  if (found) {
    arspRequest = pathData.spRequest;
    arspPath = pathData.spSolution;
    result = arspPath.pPtr != 0;
  }
  return result;
}

extern CombatPathManager *BSTSingletonSDMBase_pinstanceS_CombatPathManager;
class CombatObject : public NiRefObject {};
class CombatPath : public CombatObject {
public:
  virtual unsigned GetObjectType() const;
  virtual void SaveGame(BGSSaveGameBuffer *) const;
  virtual void LoadGame(BGSLoadGameBuffer *);
  virtual void Update();
  virtual void Queue();
  virtual void Start();
  virtual void vf8();
  virtual bool GetPathDestination(BSPathingLocation &) const;
  virtual bool GetPathDistance(float &) const;
  virtual bool CheckFinalPathSegment() const;
  virtual bool CalculatePathLocation(float, NiPoint3 &) const;
  virtual void vf13();
  virtual void vf14();
  virtual void SetAccelerationDecelerationMult(float, float);
  virtual void GetPathRequest();
  virtual BSPathingRequest *GetPathingRequest() const;
  virtual BSPathingRequest *GetRequest() const;
  BSPointerHandle<Actor> hActor;
  enum STATE { kQueuedPath = 8 };
  STATE eState;
};
class IMovementQueryPathFollowing {
public:
  virtual ~IMovementQueryPathFollowing();
  virtual void QLastGoalReached();
  virtual void QLastPathInterrupted();
  virtual void QCurrentPathParameter();
  virtual void IsPathing();
  virtual void IsMoving();
  virtual void GetCurrentRequest();
  virtual void GetCurrentPath();
  virtual void GetCurrentGoalAndRadius();
  virtual bool GetPathDistance(float &) const;
};
extern char IMovementQueryPathFollowing_TypeString;
extern NiPoint3 NiPoint3_ZERO;
extern SettingT<GameSettingCollection> fCombatPathingGetPathDistanceThreshold;
extern void BSPathingSolution_FindClosestPointOnPath(BSPathingSolution *, const NiPoint3 &, float, float &, NiPoint3 &);
class CombatUtilities {
public:
  static float CalculateDistanceSquared(const TESObjectREFR *, const NiPoint3 &);
};

// src: PC_PDB_2019 0x1411d9e00
bool CombatPath::GetPathDistance(float &arfPathDistance) const {
  bool success = false;
  if (eState == kQueuedPath) {
    BSTSmartPointer<BSPathingSolution> sppath(0);
    bool found;
    {
      BSTSmartPointer<BSPathingRequest> sprequest(0);
      found = BSTSingletonSDMBase_pinstanceS_CombatPathManager->GetPath(this, sprequest, sppath);
    }
    if (found && sppath->CurrentPathingNodes.size) {
      arfPathDistance = sppath->ComputeTotalPathLength();
      success = true;
    }
  } else {
    CombatActorPtr spactor(hActor);
    BSTSmartPointer<BSPathingRequest> sprequest(GetRequest());
    if (spactor.Get()) {
      IMovementQueryPathingState *state = static_cast<IMovementQueryPathingState *>(
          spactor.Get()->QMovementControllerNPC()->QueryInterface(&IMovementQueryPathingState_TypeString));
      if (state && state->IsRequestProcessing(sprequest) == 2) {
        BSTSmartPointer<BSPathingSolution> sppath(0);
        IMovementQueryPathFollowing *manager = static_cast<IMovementQueryPathFollowing *>(
            spactor.Get()->QMovementControllerNPC()->QueryInterface(&IMovementQueryPathFollowing_TypeString));
        if (manager && manager->GetPathDistance(arfPathDistance)) {
          success = true;
        } else if (state->GetCurrentPath(sppath)) {
          NiPoint3 closestPoint(NiPoint3_ZERO.x, NiPoint3_ZERO.y, NiPoint3_ZERO.z);
          float fclosestPathParameter = 0.0f;
          BSPathingSolution_FindClosestPointOnPath(sppath.pPtr, spactor.Get()->data.Location, 0.0f, fclosestPathParameter,
                        closestPoint);
          float threshold = fCombatPathingGetPathDistanceThreshold.uValue.f;
          float distanceSquared =
              CombatUtilities::CalculateDistanceSquared(spactor.Get(), closestPoint);
          if (!(distanceSquared >= threshold * threshold)) {
            arfPathDistance = sppath->ComputeDistanceBetweenParameters(fclosestPathParameter,
                                                                       sppath->GetLastParameter());
            success = true;
          }
        }
      }
    }
  }
  return success;
}
}   // namespace ns_CombatPath_GetPathDistance_float
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1411da100  game/ai/combat/CombatPath.cpp:693
namespace ns_CombatPath_CheckFinalPathSegment {

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    uint32_t QHandleIndex() const { return (uint32_t)m_uiRefCount >> 11; }

    long m_uiRefCount;          // 08
};


// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

class MovementControllerNPC;
struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer<MovementControllerNPC,BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager>
class BSTSmartPointer
{
public:
    T* operator->() const { return pObject; }

    T* pObject;                 // 00
};

// src: RTTI (Actor: its TESObjectREFR base is at 0)
class Actor : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 0x140dadbf0
    const BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount>& QMovementControllerNPC() const;
};


class BSPointerHandleManagerEntry
{
public:
    uint32_t m_handle;
    BSHandleRefObject* m_pObject;
};
extern BSPointerHandleManagerEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023740
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer)
    {
        uint32_t uiHandle = arHandle.m_handle.m_handle;
        if (uiHandle) {
            uint32_t uiIndex = uiHandle & 0x1fffff;
            uint32_t uiAge = uiHandle & 0x3e00000;
            BSPointerHandleManagerEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arSmartPointer = static_cast<T*>(entry.m_pObject);
            if (!(entry.m_handle & 0x4000000) || (entry.m_handle & 0x3e00000) != uiAge ||
                arSmartPointer->QHandleIndex() != uiIndex) {
                arHandle.m_handle.m_handle = 0;
                arSmartPointer = 0;
            }
        } else {
            arSmartPointer = 0;
        }
        return arSmartPointer != 0;
    }
};
template class BSPointerHandleManagerInterface<Actor, HandleManager>;

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>: the looked-up object at 00, a plain pointer to it at 08)
template <class T>
class CombatHandlePtrProxy
{
public:
    // src: reasoned name (looks the object up by a copy of its handle; the pointer comes back holding one reference)
    explicit CombatHandlePtrProxy(BSPointerHandle<T> ahHandle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahHandle, spObject);
    }
    operator T*() const { return spObject; }

    NiPointer<T> spObject;              // 00
    T* pObject;                         // 08
};

// src: reasoned layout (a counted object: deleting destructor in slot 0, the count at 08)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    long uiRefCount;            // 08
};

// src: reasoned name (a counting pointer to a counted object; deleted when the last reference goes)
template <class T>
class CountedPtr
{
public:
    explicit CountedPtr(T* apObject) : pObject(apObject)
    {
        if (apObject)
            _InterlockedIncrement(&apObject->uiRefCount);
    }
    ~CountedPtr()
    {
        T* p = pObject;
        if (p) {
            if (_InterlockedDecrement(&p->uiRefCount) == 0)
                delete p;
        }
    }

    T* pObject;

private:
    CountedPtr(const CountedPtr&);
    CountedPtr& operator=(const CountedPtr&);
};

// src: reasoned name (the identifier of a movement interface)
struct MovementInterfaceID
{
    uint32_t uiID;
};

// src: reasoned name (the path manager interface id of the movement controller)
extern MovementInterfaceID IMovementQueryPathingState_TypeString;
// src: reasoned name (the path following interface id of the movement controller)
extern MovementInterfaceID IMovementQueryPathFollowing_TypeString;

// src: reasoned layout (the path manager interface; numbered stand-ins in front of the request check)
class IMovementQueryPathingState
{
public:
    virtual void Unk00();
    virtual void GetCurrentRequest();
    virtual void GetCurrentPath();
    virtual void DidRequestComplete();
    virtual void DidRequestFail();
    virtual void IsRequestProcessing();
    virtual void IsRequestBuilding();
    virtual void GetCurrentPathingState();
    virtual int GetPathRequestState(const CountedPtr<BSPathingRequest>& aspRequest) const;   // 40
};

// src: reasoned layout (the path following interface; numbered stand-ins in front of the segment count)
class IMovementQueryPathFollowing
{
public:
    virtual void Unk00();
    virtual void QLastGoalReached();
    virtual void QLastPathInterrupted();
    virtual void QCurrentPathParameter();
    virtual void IsPathing();
    virtual void IsMoving();
    virtual void GetCurrentRequest();
    virtual void GetCurrentPath();
    virtual void GetCurrentGoalAndRadius();
    virtual void GetDistanceToCurrentGoal();
    virtual void HasCurrentGoalAngle();
    virtual void CalculateAnticipatedLocation();
    virtual void CalculateAnticipatedLocationAndDirection();
    virtual void CalculateMaximumSpeedToFollowPath();
    virtual void Unk0e();
    virtual void Unk0f();
    virtual void FindClosestPointOnPath();
    virtual void GetDistanceToParameter();
    virtual void GetDistanceToStoppingPoint();
    virtual void GetStoppingPoint();
    virtual void GetNextAction();
    virtual int GetRemainingSegmentCount() const;   // a8
};

// src: RTTI (MovementControllerNPC; numbered stand-ins in front of the interface query)
class MovementControllerNPC
{
public:
    virtual void Unk00();
    virtual void RegisterInterface();
    virtual void Unk02();
    virtual void* QueryInterface(const MovementInterfaceID& arID);    // 18
};

// src: PC_PDB_2019 (CombatObject; the object base of the combat AI, 0x10 bytes)
class CombatObject
{
public:
    virtual ~CombatObject();

    uint32_t uiRefCount;        // 08
};

// src: PC_PDB_2019 (CombatPath; 0x40 bytes)
// src: reasoned layout (numbered stand-ins for the virtual functions; the members from 14 on are not used here)
class CombatPath : public CombatObject
{
public:
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual void Unk08();
    virtual void Unk09();
    virtual void GetPathDistance();
    virtual bool CheckFinalPathSegment() const;         // 58
    virtual void CalculatePathLocation();
    virtual void Unk0d();
    virtual void Unk0e();
    virtual void SetAccelerationDecelerationMult();
    virtual void Unk10();
    virtual void GetRequest();
    virtual BSPathingRequest* GetPathRequest() const;  // 90

    BSPointerHandle<Actor> hActor;  // 10
    uint32_t eState;                // 14
    uint32_t eLastState;            // 18
    uint32_t eSpeed;                // 1c
    uint64_t unk20;                 // 20
    uint64_t unk28;                 // 28
    uint64_t spPathController_m_pObject;                 // 30
    uint64_t unk38;                 // 38
};

// src: PC_PDB_2019 0x1411da100
bool CombatPath::CheckFinalPathSegment() const
{
    bool result = false;
    CombatHandlePtrProxy<Actor> spactor(hActor);
    CountedPtr<BSPathingRequest> sprequest(GetPathRequest());
    Actor* pActor = spactor;
    if (pActor) {
        IMovementQueryPathingState* pManager =
            static_cast<IMovementQueryPathingState*>(pActor->QMovementControllerNPC()->QueryInterface(IMovementQueryPathingState_TypeString));
        if (pManager && pManager->GetPathRequestState(sprequest) == 2) {
            IMovementQueryPathFollowing* pFollowing =
                static_cast<IMovementQueryPathFollowing*>(pActor->QMovementControllerNPC()->QueryInterface(IMovementQueryPathFollowing_TypeString));
            if (pFollowing)
                result = pFollowing->GetRemainingSegmentCount() <= 1;
            else
                result = false;
        }
    }
    return result;
}
}   // namespace ns_CombatPath_CheckFinalPathSegment

// @f4 0x1411da220  game/ai/combat/CombatPath.cpp:641
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma push_macro("invalidPathParameter")
namespace ns_CombatPath_CalculatePathLocation {
extern const float real_7f7fffff;
#define invalidPathParameter real_7f7fffff
#define NIPOINT3_SPECIAL_MEMBERS

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned iBits;
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &other) : iBits(other.iBits) {}
};
template <class T, class Storage = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public Storage {};


class BSPathingSolution;
extern void BSPathingSolution_dtor(BSPathingSolution *);
class BSPathingSolution {
public:
  long refCount;
  char virtualPathingNodeStorage[0x88 - sizeof(long)];
  int iFirstLoadedVirtualNodeIndex;
  int iLastLoadedVirtualNodeIndex;
  BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes;
  void ComputeApproxLocationForDistance(float, float, float&, NiPoint3&) const;
  static __forceinline void Destroy(BSPathingSolution *solution) {
    BSPathingSolution_dtor(solution);
    MemoryManager::Instance().Deallocate(solution, false);
  }
};
class MovementControllerNPC;
class BSActorPathingMessageQueue;
extern void *BSActorPathingMessageQueue_scalar_deleting_dtor(BSActorPathingMessageQueue *, unsigned);
class BSActorPathingMessageQueue {
public:
  long refCount;
  static void Destroy(BSActorPathingMessageQueue *queue) { BSActorPathingMessageQueue_scalar_deleting_dtor(queue, 1); }
};
class BSPathingRequest {
public:
  virtual void *DestroyInPlace(unsigned freeStorage);
  long refCount;
  static void Destroy(BSPathingRequest *request) { request->DestroyInPlace(1); }
};
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
  T *pPtr;
  BSTSmartPointer(T *object = 0) : pPtr(object) {
    if (object)
      _InterlockedIncrement(&object->refCount);
  }
  BSTSmartPointer(const BSTSmartPointer &other) : pPtr(other.pPtr) {
    if (pPtr)
      _InterlockedIncrement(&pPtr->refCount);
  }
  ~BSTSmartPointer() {
    T *old = pPtr;
    if (old && !_InterlockedDecrement(&old->refCount))
      T::Destroy(old);
  }
  T *operator->() const { return pPtr; }
  const BSTSmartPointer &operator=(const BSTSmartPointer &rhs) {
    T *old = pPtr;
    T *object = rhs.pPtr;
    if (object != old) {
      if (object)
        _InterlockedIncrement(&object->refCount);
      pPtr = object;
      if (old && _InterlockedDecrement(&old->refCount) == 0)
        T::Destroy(old);
    }
    return *this;
  }
};

class BSHandleRefObject : public NiRefObject {
public:
  void DecRef() {
    long count = _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
    if (!(count & 0x3ff))
      DeleteThis();
  }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0xc0 - 0x30];
  OBJ_REFR data;
};
class Actor : public TESObjectREFR {
public:
  const BSTSmartPointer<MovementControllerNPC> &QMovementControllerNPC() const;
};
template <class T> class NiPointer {
public:
  T *pObject;
  NiPointer &operator=(T *obj) {
    T *old = pObject;
    if (old != obj) {
      if (obj)
        obj->IncRefCount();
      pObject = obj;
      if (old)
        old->DecRef();
    }
    return *this;
  }
  NiPointer() : pObject(0) {}
  void reset() {
    if (pObject) {
      NiPointer<T> previous;
      previous.pObject = pObject;
      pObject = 0;
    }
  }
  ~NiPointer() {
    if (pObject)
      pObject->DecRef();
  }
};
struct HandleEntry {
  uint32_t iHandleEntryBits;
  NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                              NiPointer<T> &spSmartPointerOut);
};

// @f4-second-body 0x140023740
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.pObject->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut.reset();
  }
  return spSmartPointerOut.pObject != 0;
}
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorHandles;

class CombatActorPtr {
public:
  NiPointer<Actor> spHeld;
  Actor *pActor;
  explicit CombatActorPtr(BSPointerHandle<Actor> hActor) {
    ActorHandles::GetSmartPointer(hActor, spHeld);
    pActor = spHeld.pObject;
  }
  Actor *Get() const { return pActor; }
};
class IMovementQueryPathingState {
public:
  virtual ~IMovementQueryPathingState();
  virtual bool GetCurrentRequest(BSTSmartPointer<BSPathingRequest> &) const;
  virtual bool GetCurrentPath(BSTSmartPointer<BSPathingSolution> &) const;
  virtual void DidRequestComplete();
  virtual void DidRequestFail();
  virtual void Slot5();
  virtual void IsRequestBuilding();
  virtual void GetCurrentPathingState();
  virtual int IsRequestProcessing(const BSTSmartPointer<BSPathingRequest> &) const;
};
class MovementControllerNPC {
public:
  virtual ~MovementControllerNPC();
  virtual void Initialize();
  virtual void Update();
  virtual void *QueryInterface(const void *);
};

extern char IMovementQueryPathingState_TypeString;
struct BSReadLockGuard {
  BSReadWriteLock *pLock;
  explicit BSReadLockGuard(BSReadWriteLock &lock) : pLock(&lock) { lock.LockForRead(); }
  ~BSReadLockGuard() {
    if (pLock)
      pLock->UnlockRead();
  }
};
namespace BSCRC32 {
void GenerateCRC(unsigned &, uint64_t, unsigned);
}
class CombatPath;
class CombatPathManager {
public:
  struct QueuedPathData {
    BSTSmartPointer<BSActorPathingMessageQueue> spMessageQueue;
    BSTSmartPointer<BSPathingRequest> spRequest;
    BSTSmartPointer<BSPathingSolution> spSolution;
  };
  struct Entry {
    const CombatPath *key;
    QueuedPathData value;
    Entry *next;
  };
  struct PathTable {
    uint64_t allocator;
    unsigned metadata, capacity;
    unsigned freeCount, lastFree;
    Entry *sentinel;
    uint64_t allocatorState;
    Entry *entries;
    bool GetAt(const CombatPath *const &apPath, QueuedPathData &pathData) const {
      Entry *entry = Find(apPath);
      bool found = entry != 0;
      if (found) {
        pathData = entry->value;
      }
      return found;
    }
    __forceinline Entry *Find(const CombatPath *path) const {
      unsigned hash;
      BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(path), 0);
      Entry *found = 0;
      if (entries) {
        Entry *entry = entries + (size_t(capacity - 1) & hash);
        if (entry && entry->next) {
          do {
            if (entry->key == path) {
              found = entry;
              break;
            }
            entry = entry->next;
          } while (entry && entry != sentinel);
        }
      }
      return found;
    }
  };
  uint64_t singletonStorage;
  PathTable PathMap;
  BSReadWriteLock Lock;
  bool GetPath(const CombatPath *, BSTSmartPointer<BSPathingRequest> &,
               BSTSmartPointer<BSPathingSolution> &);
};

// @f4-second-body 0x1411ded10
inline bool CombatPathManager::GetPath(const CombatPath *apPath,
                                       BSTSmartPointer<BSPathingRequest> &arspRequest,
                                       BSTSmartPointer<BSPathingSolution> &arspPath) {
  bool result = false;
  QueuedPathData pathData;
  bool found;
  {
    BSReadLockGuard guard(Lock);
    found = PathMap.GetAt(apPath, pathData);
  }
  if (found) {
    arspRequest = pathData.spRequest;
    arspPath = pathData.spSolution;
    result = arspPath.pPtr != 0;
  }
  return result;
}

extern CombatPathManager *BSTSingletonSDMBase_pinstanceS_CombatPathManager;
class CombatObject : public NiRefObject {};
class CombatPath : public CombatObject {
public:
  virtual unsigned GetObjectType() const;
  virtual void SaveGame(BGSSaveGameBuffer *) const;
  virtual void LoadGame(BGSLoadGameBuffer *);
  virtual void Update();
  virtual void Queue();
  virtual void Start();
  virtual void vf8();
  virtual bool GetPathDestination(BSPathingLocation &) const;
  virtual bool GetPathDistance(float &) const;
  virtual bool CheckFinalPathSegment() const;
  virtual bool CalculatePathLocation(float, NiPoint3 &) const;
  virtual void vf13();
  virtual void vf14();
  virtual void SetAccelerationDecelerationMult(float, float);
  virtual void GetPathRequest();
  virtual BSPathingRequest *GetPathingRequest() const;
  virtual BSPathingRequest *GetRequest() const;
  BSPointerHandle<Actor> hActor;
  enum STATE { kQueuedPath = 8 };
  STATE eState;
};
class IMovementQueryPathFollowing {
public:
  virtual ~IMovementQueryPathFollowing();
  virtual void QLastGoalReached();
  virtual void QLastPathInterrupted();
  virtual float GetCurrentPathParameter() const;

};
extern char IMovementQueryPathFollowing_TypeString;
extern NiPoint3 NiPoint3_ZERO;
extern SettingT<GameSettingCollection> fCombatPathingGetPathDistanceThreshold;
extern void BSPathingSolution_FindClosestPointOnPath(BSPathingSolution *, const NiPoint3 &, float, float &, NiPoint3 &);
class CombatUtilities {
public:
  static float CalculateDistanceSquared(const TESObjectREFR *, const NiPoint3 &);
};


// src: PC_PDB_2019 0x1411da220
bool CombatPath::CalculatePathLocation(float afDistance, NiPoint3& arPathLocation) const {
  bool success = false;
  if (eState == kQueuedPath) {
    BSTSmartPointer<BSPathingSolution> sppath(0);
    bool found;
    {
      BSTSmartPointer<BSPathingRequest> request(0);
      found = BSTSingletonSDMBase_pinstanceS_CombatPathManager->GetPath(this, request, sppath);
    }
    if (found && sppath->CurrentPathingNodes.size) {
      float parameter;
      sppath->ComputeApproxLocationForDistance(0.0f, afDistance, parameter, arPathLocation);
      success = true;
    }
  } else {
    CombatActorPtr spactor(hActor);
    BSTSmartPointer<BSPathingRequest> sprequest(GetRequest());
    BSTSmartPointer<BSPathingSolution> sppath;
    if (spactor.Get()) {
      IMovementQueryPathingState* state = static_cast<IMovementQueryPathingState*>(
        spactor.Get()->QMovementControllerNPC()->QueryInterface(&IMovementQueryPathingState_TypeString));
      if (state && state->IsRequestProcessing(sprequest) == 2 && state->GetCurrentPath(sppath)) {
        do {
          float fcurrentPathParameter = invalidPathParameter;
          IMovementQueryPathFollowing* manager = static_cast<IMovementQueryPathFollowing*>(
            spactor.Get()->QMovementControllerNPC()->QueryInterface(&IMovementQueryPathFollowing_TypeString));
          if (manager) {
            fcurrentPathParameter = manager->GetCurrentPathParameter();
          } else {
            NiPoint3 closestPoint(NiPoint3_ZERO.x, NiPoint3_ZERO.y, NiPoint3_ZERO.z);
            BSPathingSolution_FindClosestPointOnPath(sppath.pPtr, spactor.Get()->data.Location, 0.0f, fcurrentPathParameter, closestPoint);
            float threshold = fCombatPathingGetPathDistanceThreshold.uValue.f;
            if (CombatUtilities::CalculateDistanceSquared(spactor.Get(), closestPoint) >= threshold * threshold)
              break;
          }
          if (!(fcurrentPathParameter >= invalidPathParameter)) {
            sppath->ComputeApproxLocationForDistance(fcurrentPathParameter, afDistance, fcurrentPathParameter, arPathLocation);
            success = true;
          }
        } while (false);
      }
    }
  }
  return success;
}
}   // namespace ns_CombatPath_CalculatePathLocation
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma pop_macro("invalidPathParameter")

// @f4 0x1411da9d0  game/ai/combat/CombatPath.cpp:513
namespace ns_CombatPath_SetAccelerationDecelerationMult {
// src: PC_PDB_2019 0x1411da9d0
// CombatPath::SetAccelerationDecelerationMult

class CombatPathController;
class IPathController;
class CombatObject;
class CombatPath;

// The smart pointer the handle manager fills
template <class T>
class NiPointer
{
public:
    NiPointer() : _ptr(nullptr) {}
    NiPointer(T* apObject) : _ptr(apObject)
    {
        if (_ptr)
            _ptr->IncRefCount();
    }
    NiPointer(const NiPointer& a_other) : _ptr(a_other._ptr)
    {
        if (_ptr)
            _ptr->IncRefCount();
    }
    // Takes ownership of an object and keeps it alive
    void Attach(T* apObject)
    {
        _ptr = apObject;
        if (apObject)
            apObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (_ptr)
            _ptr->DecRefCount();
    }

    T* _ptr;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& a_handle, NiPointer<T>& a_ptr);
};

// Base of the path controllers: reference count at 0x8 and a delete that takes a flag
class PathController
{
public:
    virtual void Delete(unsigned int aiDelete);   // slot 0
    virtual float GetMaxSpeed();   // slot 1
    virtual float GetMaxAcceleration();   // slot 2
    virtual float GetMaxDeceleration();   // slot 3
    virtual float GetMaxRotationSpeedMult();   // slot 4
    virtual void GetVelocity(NiPoint3& arVelocity);   // slot 5
    virtual unsigned int GetParametersCRC();   // slot 6

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) == 0)
            Delete(1);
    }

    unsigned int m_uiRefCount;   // 0x8
    unsigned int unused00c;   // 0xc
    NiPoint3 Velocity;   // 0x10
    float fMaxSpeed;   // 0x1c
    float fAcceleration;   // 0x20
    float fDeceleration;   // 0x24
    float fMaxRotationSpeedMult;   // 0x28
};

class IPathController : public PathController {};

class CombatPathController : public PathController
{
public:
    unsigned char unused030[0xd0];
    NiPointer<IPathController> spPathController;   // 0x100
};

struct CombatPathVTable
{
    void* unused000[17];
    CombatPathController* (*GetPathController)(CombatPath* apThis);   // slot 17
};


class CombatPath
{
public:
    virtual void SetAccelerationDecelerationMult(float afAccelerationMult, float afDecelerationMult);

    unsigned char unused008[8];
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;   // 0x10
    int eState;   // 0x14
    int eLastState;   // 0x18
    int eSpeed;   // 0x1c
    AITimer RetryTimer;   // 0x20
    AITimer WaitTimer;   // 0x28
    NiPointer<CombatPathController> spPathController;   // 0x30
    int Flags;   // 0x38
};

namespace BSCRC32
{
    enum ForceCaseMode { kForceNoCase, kForceUpper, kForceLower };

    unsigned int GenerateCRC(unsigned int& auiCrc, const char* __restrict apchData, ForceCaseMode aeForceCaseMode, unsigned int auiLength);
}

extern unsigned int MovementParameters_GetClassType_icrc;   // CRC of the movement parameters

float Actor_GetNormalizedAcceleration(const Actor* apThis);   // Actor::GetNormalizedAcceleration
float Actor_GetNormalizedDeceleration(const Actor* apThis);   // Actor::GetNormalizedDeceleration

// The actor the path belongs to, resolved from the handle
struct ActorSlot
{
    NiPointer<Actor> sp;
    unsigned int unused008[2];
};

inline void CopyPoint(NiPoint3& a_dst, const NiPoint3& a_src) { a_dst.x = a_src.x; a_dst.y = a_src.y; a_dst.z = a_src.z; }
void CombatPath::SetAccelerationDecelerationMult(float afAccelerationMult, float afDecelerationMult)
{
    CombatPathController* pController = (*reinterpret_cast<const CombatPathVTable* const*>(this))->GetPathController(this);
    NiPointer<CombatPathController> spPathController;
    spPathController.Attach(pController);
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > handle = hActor;
    ActorSlot spactor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, spactor.sp);

    if (spPathController._ptr)
    {
        if (spactor.sp._ptr)
        {
            NiPointer<IPathController> spController(spPathController._ptr->spPathController);
            Actor* pActor = spactor.sp._ptr;

            if (spController._ptr)
            {
                unsigned int uiParametersCRC = MovementParameters_GetClassType_icrc;
                if (uiParametersCRC == 0)
                {
                    BSCRC32::GenerateCRC(MovementParameters_GetClassType_icrc, "MovementParameters", BSCRC32::kForceNoCase, 0);
                    uiParametersCRC = MovementParameters_GetClassType_icrc;
                }

                if (spController._ptr->GetParametersCRC() == uiParametersCRC)
                {
                    float fAcceleration;
                    if (afAccelerationMult >= 0.0f)
                        fAcceleration = Actor_GetNormalizedAcceleration(pActor) * afAccelerationMult;
                    else
                        fAcceleration = spController._ptr->GetMaxAcceleration();

                    float fDeceleration;
                    if (afDecelerationMult >= 0.0f)
                        fDeceleration = Actor_GetNormalizedDeceleration(pActor) * afDecelerationMult;
                    else
                        fDeceleration = spController._ptr->GetMaxDeceleration();

                    NiPoint3 Velocity;
                    spController._ptr->GetVelocity(Velocity);
                    float maxRotationSpeedMult = spController._ptr->GetMaxRotationSpeedMult();
                    float maxSpeed = spController._ptr->GetMaxSpeed();
                    spController._ptr->fAcceleration = fAcceleration;
                    spController._ptr->fMaxSpeed = maxSpeed;
                    spController._ptr->fDeceleration = fDeceleration;
                    CopyPoint(spController._ptr->Velocity, Velocity);
                    spController._ptr->fMaxRotationSpeedMult = maxRotationSpeedMult;
                }
            }
        }
    }
}
}   // namespace ns_CombatPath_SetAccelerationDecelerationMult

// @f4 0x1411dad90  game/ai/combat/CombatPath.cpp:1013
namespace ns_CombatPath_SaveGame {
// src: PC_PDB_2019 0x1411dad90 (function name, parameter name)
// src: PDB 1.10.155 (class, member, method, parameter and enumeration names, slots, bases, layouts, the save
// helpers' layering)

class TESObjectREFR;
class Actor;

// src: PDB 1.10.155 (IncRefCount, DecRefCount, QHandleEntryIndex): the low ten bits of the count word are the
// references, which the game's own copy of DecRefCount (0x14000aa20) tests, the bits from 11 up the object's handle entry
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    unsigned int QHandleEntryIndex() const { return m_uiRefCount >> 11; }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3FF) == 0)
            DeleteThis();
    }
};

// src: PDB 1.10.155 (member, the constructor, the destructor, operator= and its parameter, the conversion and
// operator->)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    // takes a reference to the new object before it lets go of the old one
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (member, IsBitwiseNull, SetBitwiseNull, QIndex, QAge): the index in the low bits, the age above it
template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    bool IsBitwiseNull() const { return iBits == 0; }
    void SetBitwiseNull() { iBits = 0; }
    unsigned int QIndex() const { return iBits & ((1 << IndexBits) - 1); }
    unsigned int QAge() const { return iBits & (((1 << AgeBits) - 1) << IndexBits); }

    unsigned int iBits;
};


// src: PDB 1.10.155 (Entry with its members, IsValid, IsInUse, QAge)
template <class Handle>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        // in use (bit 26) and of the handle's age
        bool IsValid(unsigned int auiAge) const { return IsInUse() && QAge() == auiAge; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3E00000; }

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5>>::HandleEntries (src: PDB 1.10.155), the handle table: one
// instance of a class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

class HandleManager;

// src: PDB 1.10.155 (GetSmartPointer and its parameters)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // the object a handle names, counted; a handle whose entry is free, of another age or of another object is
    // cleared
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<T>& spSmartPointerOut)
    {
        if (!aHandle.IsBitwiseNull())
        {
            unsigned int uiIndex = aHandle.QIndex();
            unsigned int uiAge = aHandle.QAge();
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
            if (!rEntry.IsValid(uiAge) || spSmartPointerOut->QHandleEntryIndex() != uiIndex)
            {
                aHandle.SetBitwiseNull();
                spSmartPointerOut = 0;
            }
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

// src: PDB 1.10.155 (base, the constructor from a handle and its parameter): the object the handle names, or none
template <class Interface>
class BSPointerHandleSmartPointer;

template <class T, class Manager>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, Manager> > : public NiPointer<T>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(ahHandle, *this);
    }
};

// src: PDB 1.10.155 (the virtual destructor; the size, 0x20)
class TESForm
{
public:
    virtual ~TESForm();

private:
    uint8_t unknown008[0x18];
};

// src: PDB 1.10.155 (bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PDB 1.10.155 (base)
class Actor : public TESObjectREFR
{
};

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, SaveFormID and the SaveFormID
// template for a handle with its local spForm, with their parameters); the handle overload resolves the handle and
// saves the form it names, as the game's own copies of them do (SaveFormID<Actor, BSUntypedPointerHandle<21,5> >
// 0x14001e1d0)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveFormID(const TESForm* apForm, unsigned int aiUnusuedMetaDataArg);

    template <class T, class Untyped>
    void SaveFormID(BSPointerHandle<T, Untyped> ahHandle, unsigned int aiUnusuedMetaDataArg)
    {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, HandleManager> > spForm(ahHandle);
        SaveFormID(spForm, aiUnusuedMetaDataArg);
    }

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PDB 1.10.155 (base)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};

class BGSLoadGameBuffer;
class CombatObject;
class CombatObjectSaveLoadManager;

// src: PDB 1.10.155 (the virtual destructor, DeleteThis, GetObjectType, SaveGame and LoadGame in slots 0 to 4; the
// size, 0x10)
class CombatObjectBase
{
public:
    virtual ~CombatObjectBase();
    virtual void DeleteThis();
    virtual unsigned int GetObjectType() const = 0;
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const = 0;
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer) = 0;

private:
    uint8_t unknown008[0x8];
};

template <class Object, class SaveLoadManager, class SaveBuffer, class LoadBuffer>
class CombatObjectT;

// src: PDB 1.10.155 (base, SaveGame, Save and its parameters)
template <>
class CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>
    : public CombatObjectBase
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    static void Save(BGSSaveGameBuffer* apSaveGameBuffer, CombatObject* apCombatObject);
};

// src: PDB 1.10.155 (base)
class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>
{
};

// src: PDB 1.10.155 (base)
class CombatPathController : public CombatObject
{
};

// src: PDB 1.10.155 (SaveGame; the size, 0x8)
class AITimer
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

private:
    uint8_t unknown000[0x8];
};

// src: PDB 1.10.155 (member, SaveGame)
template <class T>
class CombatFlagsT
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    T Flags;
};

// src: PDB 1.10.155 (base, members, the enumerations' names, SaveGame; the size, 0x40)
class CombatPath : public CombatObject
{
public:
    enum STATE
    {
    };
    enum SPEED
    {
    };

    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

private:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    STATE eState;
    STATE eLastState;
    SPEED eSpeed;
    AITimer RetryTimer;
    AITimer WaitTimer;
    NiPointer<CombatPathController> spPathController;
    CombatFlagsT<int> Flags;
};

// Saves the combat object, then the actor the handle names (none when the handle is stale), the path's state, last
// state and speed, its wait and retry timers, its flags and its path controller. The enumerations go through
// SaveDataEndian with their own size, as the game's code calls it. The metadata argument is unused by these writes and
// the game's code shows no value for it: written 0.
void CombatPath::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    CombatObject::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveFormID(hActor, 0);
    apSaveGameBuffer->SaveDataEndian(&eState, sizeof(eState), sizeof(eState), 0);
    apSaveGameBuffer->SaveDataEndian(&eLastState, sizeof(eLastState), sizeof(eLastState), 0);
    apSaveGameBuffer->SaveDataEndian(&eSpeed, sizeof(eSpeed), sizeof(eSpeed), 0);
    WaitTimer.SaveGame(apSaveGameBuffer);
    RetryTimer.SaveGame(apSaveGameBuffer);
    Flags.SaveGame(apSaveGameBuffer);
    CombatObject::Save(apSaveGameBuffer, spPathController);
}
}   // namespace ns_CombatPath_SaveGame

// @f4 0x1411db660  game/ai/combat/CombatPath.cpp:837
namespace ns_CombatPath_BuildRequest {
// src: PC_PDB_2019 0x1411db660

class Actor;
class CombatPath;
class CombatPathingRequest;
class BSPathingRequest;
class BSPathingLockData;
class PathingLockData;
class BSTArrayHeapAllocator;
class IMovementParameters;
class CombatController;
class CombatPathController;
class TESRace;
class HandleManager;
template <class T, class Allocator> class BSTArray;
template <class T> struct BSTSmartPointerIntrusiveRefCount;


// src: PDB 1.10.155 (base class, copy construction)
template <class T, class Untyped>
class BSPointerHandle : public Untyped
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arHandle) { this->iBits = arHandle.iBits; }
    ~BSPointerHandle() {}
    BSPointerHandle& operator=(const BSPointerHandle& arHandle)
    {
        this->iBits = arHandle.iBits;
        return *this;
    }
};

// src: PDB 1.10.155 (member m_pObject, the destructor and operator->)
// One slot of the handle table: the handle bits (age, in-use flag) and the object.
struct BSHandleEntry
{
    unsigned int iBits;
    BSHandleRefObject* pObject;
};
// the handle table of the handle manager
extern "C" BSHandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: PDB 1.10.155 (the two GetSmartPointer overloads)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Resolve the handle and verify that the reference still belongs to this slot.
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle, NiPointer<T>& aspPointer)
    {
        const unsigned int uiBits = ahHandle.iBits;
        if (uiBits != 0)
        {
            const unsigned int uiIndex = uiBits & 0x1FFFFF;
            const unsigned int uiAge = uiBits & 0x3E00000;
            BSHandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspPointer = rEntry.pObject ? static_cast<T*>(rEntry.pObject) : nullptr;
            if (!(rEntry.iBits & 0x4000000) || (rEntry.iBits & 0x3E00000) != uiAge
                || (aspPointer->m_uiRefCount >> 11) != uiIndex)
            {
                ahHandle.iBits = 0;
                aspPointer = nullptr;
            }
        }
        else
        {
            aspPointer = nullptr;
        }
        return aspPointer != nullptr;
    }
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle, NiPointer<T>& aspSmartPointerOut);
};

// src: PDB 1.10.155 (the handle smart pointer: the object the handle names, or none)
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > ahHandle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahHandle, spObject);
        pObject = spObject;
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    NiPointer<T> spObject;
    T* pObject;
};

// src: PDB 1.10.155 (the counted reference policy: acquire counts up and returns the pointer)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apObject)
    {
        if (apObject)
            _InterlockedIncrement(reinterpret_cast<long*>(&apObject->uiRefCount));
        return apObject;
    }
};

// src: PDB 1.10.155 (the counted smart pointer: the constructor counts up, the destructor counts down)
template <class T, template <class> class RefCountManager>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apObject) : pPtr(RefCountManager<T>::Acquire(apObject))
    {
    }
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        RefCountManager<T>::Acquire(arOther.pPtr);
    }
    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U, RefCountManager>& arOther) : pPtr(arOther.pPtr)
    {
        RefCountManager<T>::Acquire(arOther.pPtr);
    }
    T* operator->() const { return pPtr; }
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && _InterlockedDecrement(reinterpret_cast<long*>(&pObject->uiRefCount)) == 0)
            delete pObject;
    }

    T* pPtr;
};

// src: PDB 1.10.155 (members at their offsets; the constructor, destructor and assignment)
class BSPathingLocation
{
public:
    ~BSPathingLocation();
    BSPathingLocation& operator=(const BSPathingLocation& arLocation);

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* pNavMeshes;
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

// src: PDB 1.10.155 (the start of a request: a location and the initial heading)
class BSPathingStart
{
public:
    BSPathingLocation Location;
    float fInitialPathHeading;
    uint32_t unk034;
};

// src: PDB 1.10.155 (the goal of a request, its location behind the leading fields)
class BSPathingGoal
{
public:
    uint32_t unk000, unk004, uiRetryCount, unk00c;
    BSPathingLocation Location;
    uint32_t fZDelta;
    float fGoalRadius;
    uint32_t unk048, unk04c;
};


class BSPathingSearchParameters
{
public:
    uint32_t unk000, unk004;
    uint16_t uiRetryCount;
    unsigned short uiFlags;
    uint32_t unk00c;
};

// src: PDB 1.10.155 (the actor attributes of a request)
class BSPathingActorAttributes
{
public:
    float fActorRadius;
    float fActorHeight;
    float fActorFloatHeight;
    uint32_t unk00c, unk010, unk014;
    unsigned int uiFlags;
    unsigned char uiTraversalFlags;
    uint8_t unk01d;
    uint16_t unk01e;
};

class MovementActorAvoidanceParameters
{
public:
    uint32_t unk000, unk004, uiRetryCount, unk00c, unk010, unk014;
    uint32_t unk018, unk01c;
};

class MeanderSettingsData
{
public:
    uint32_t unk000, unk004, uiRetryCount, unk00c, unk010, unk014;
};

// src: PDB 1.10.155 (NotifyInternal and the public forwarding Notify)
class CombatEventSource
{
public:
    template <class T>
    bool Notify(T& arEvent) { return NotifyInternal(arEvent); }

protected:
    template <class T>
    bool NotifyInternal(T& arEvent);
};

// src: PDB 1.10.155 (members at their offsets, the virtual destructor at slot 0)
class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();
    virtual unsigned int GetType() const;
    virtual void CopyTo(BSPathingRequest* apRequest) const;
    virtual void Write(unsigned int& arStream) const;
    virtual void Read(unsigned int& arStream);
    virtual void CheckValid() const;
    virtual void PrintDebugText(unsigned int& arText) const;
    virtual bool UpdateRequest();

    void SetOrigin(const BSPathingLocation& arLocation)
    {
        unsigned char uiClientData = Start.Location.uiClientData;
        Start.Location = arLocation;
        Start.Location.uiClientData = uiClientData;
    }
    void SetInitialPathHeading(float afHeading)
    {
        Start.fInitialPathHeading = afHeading;
        Start.Location.uiClientData &= ~2;
        Start.Location.uiClientData |= 1;
    }
    void SetTraversalFlags(unsigned char aucFlags) { ActorAttributes.uiTraversalFlags = aucFlags; }
    // src: PC_PDB_2019 0x142529d70
    BSPathingActorAttributes& QActorAttributes() { return ActorAttributes; }
    void SetActorAvoidanceParametersAllActors();
    void SetActorLockData(const BSTSmartPointer<BSPathingLockData, BSTSmartPointerIntrusiveRefCount>& aspLockData);

    BSPathingStart Start;
    BSPathingGoal Goal;
    BSPathingRestrictions Restrictions;
    BSPathingSearchParameters SearchParameters;
    BSPathingActorAttributes ActorAttributes;
    MovementActorAvoidanceParameters ActorAvoidanceParameters;
    BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount> spDefaultParameters;
    MeanderSettingsData MeanderSettings;
    uint32_t unk120, unk124, unk128, unk12c, unk130, unk134;
    bool bShouldMotionCorrectStartIdle;
    bool bRequiresPathStartIdle;
    bool bDisablePathEndIdle;
    uint8_t unk13b;
    uint32_t unk13c;
};

// src: PDB 1.10.155 (member Flags)
template <class T>
class CombatFlagsT
{
public:
    T Flags;
};

// src: PDB 1.10.155 (the request a combat path builds)
class CombatPathingRequest : public BSPathingRequest
{
public:
    void SetActor(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor) { hActor = ahActor; }

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    CombatFlagsT<int> Flags;
    float fTargetHeight;
    float fSearchRadius;
    float fSearchDistance;
    uint32_t unk158, unk15c;
    uint32_t unk160, unk164;
};

// src: PDB 1.10.155 (the virtual destructor, GetType and the traverse and read/write slots)
class BSPathingLockData : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingLockData();
    virtual unsigned int GetType() const = 0;
    virtual bool CanTraverse(const BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>& arDoor) const = 0;
    virtual bool CanTraverse(const BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>& arDoor, float& afDistance) const = 0;
    virtual bool CanTraverse(const BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>& arDoor, float& afDistance, bool& abTrav) const = 0;
    virtual void Write(unsigned int& arLockData) const = 0;
    virtual void Read(unsigned int& arLockData) = 0;
};


// src: PDB 1.10.155 (members at their offsets, the constructor from a handle)
class PathingLockData : public BSPathingLockData
{
public:
    static void* operator new(size_t auiSize)
    {
        return MemoryManager::Instance().Allocate(auiSize, 0, false);
    }
    PathingLockData(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor, bool abRespectMinUse);
    virtual unsigned int GetType() const;
    virtual bool CanTraverse(const BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>& arDoor) const;
    virtual bool CanTraverse(const BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>& arDoor, float& afDistance) const;
    virtual bool CanTraverse(const BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>& arDoor, float& afDistance, bool& abTrav) const;
    virtual void Write(unsigned int& arLockData) const;
    virtual void Read(unsigned int& arLockData);
    virtual BSPathingLockData* Copy() const;

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    uint32_t unk014;
    ActorLockData LockData;
    bool bRespectMinUse;
    uint8_t unk041;
    uint16_t unk042;
    uint32_t unk044;
};

// src: PDB 1.10.155 (the virtual destructor)

// src: PDB 1.10.155 (the race flags word, its bit 20)
class TESRace
{
public:
    uint32_t unk000, unk004, uiRetryCount, unk00c, unk010, unk014;
    uint32_t unk018, unk01c, unk020, unk024, unk028, unk02c;
    uint32_t unk030, unk034, unk038, unk03c, fZDelta, unk044;
    uint32_t unk048, unk04c, unk050, unk054, unk058, unk05c;
    uint32_t unk060, unk064, unk068, unk06c, unk070, unk074;
    uint32_t unk078, unk07c, unk080, unk084, unk088, unk08c;
    uint32_t unk090, unk094, unk098, unk09c, unk0a0, unk0a4;
    uint32_t unk0a8, unk0ac, unk0b0, unk0b4, unk0b8, unk0bc;
    uint32_t unk0c0, unk0c4, unk0c8, unk0cc, unk0d0, unk0d4;
    uint32_t unk0d8, unk0dc, unk0e0, unk0e4, unk0e8, unk0ec;
    uint32_t unk0f0, unk0f4, unk0f8, unk0fc, unk100, unk104;
    uint32_t unk108, unk10c, unk110, unk114, unk118, unk11c;
    uint32_t unk120, unk124, unk128, unk12c, unk130, unk134;
    uint32_t unk138, unk13c, unk140, unk144, unk148, unk14c;
    uint32_t unk150, unk154, unk158, unk15c, unk160, unk164;
    uint32_t unk168, unk16c, unk170, unk174, unk178, unk17c;
    uint32_t unk180, unk184, unk188, unk18c, unk190, unk194;
    uint32_t unk198, unk19c;
    unsigned int Data_iFlags;
};

// src: PDB 1.10.155 (GetCurrentSpeed at slot 7, GetMovementHeading out of line)
struct IMovementState
{
    virtual ~IMovementState();
    virtual unsigned int DoGetNumericID() const;
    virtual void DoGetPathingLocation(BSPathingLocation& arLocation) const;
    virtual void DoGetLocation(NiPoint3& arLocation) const;
    virtual void DoGetEulerAngles(NiPoint3& arAngles) const;
    virtual float DoGetMovementSpeed() const;
    virtual float DoGetAnimationSpeed() const;
    virtual float DoGetCurrentSpeed() const;

    float GetCurrentSpeed() const { return DoGetCurrentSpeed(); }
    float GetMovementHeading() const;
};

// src: PDB 1.10.155 (the actor methods used here and the fields at their offsets)
class Actor : public TESForm, public BSHandleRefObject
{
public:
    unsigned char GetTraversalFlags() const;
    bool FightsInWater() const;
    float GetRadius() const;
    float GetPathingRadius() const;
    float GetFlightRadius() const;
    float GetHeight() const;
    float GetFloatHeight() const;

    uint32_t unk030, unk034, unk038, unk03c, fZDelta, unk044;
    uint32_t unk048, unk04c, unk050, unk054, unk058, unk05c;
    uint32_t unk060, unk064, unk068, unk06c, unk070, unk074;
    uint32_t unk078, unk07c, unk080, unk084, unk088, unk08c;
    uint32_t unk090, unk094, unk098, unk09c, unk0a0, unk0a4;
    uint32_t unk0a8, unk0ac, unk0b0, unk0b4, unk0b8, unk0bc;
    uint32_t unk0c0, unk0c4, unk0c8, unk0cc, unk0d0, unk0d4;
    uint32_t unk0d8, unk0dc, unk0e0, unk0e4, unk0e8, unk0ec;
    uint32_t unk0f0, unk0f4, unk0f8, unk0fc, unk100, unk104;
    uint32_t unk108, unk10c, unk110, unk114, unk118, unk11c;
    uint32_t unk120, unk124;
    IMovementState MovementState;
    unsigned int nMoveMode : 14;
    unsigned int nFlyState : 3;
    unsigned int unknownFlyStateBits : 15;
    uint32_t unk134, unk138, unk13c, unk140, unk144, unk148;
    uint32_t unk14c, unk150, unk154, unk158, unk15c, unk160;
    uint32_t unk164, unk168, unk16c, unk170, unk174, unk178;
    uint32_t unk17c, unk180, unk184, unk188, unk18c, unk190;
    uint32_t unk194, unk198, unk19c, unk1a0, unk1a4, unk1a8;
    uint32_t unk1ac, unk1b0, unk1b4, unk1b8, unk1bc, unk1c0;
    uint32_t unk1c4, unk1c8, unk1cc, unk1d0, unk1d4, unk1d8;
    uint32_t unk1dc, unk1e0, unk1e4, unk1e8, unk1ec, unk1f0;
    uint32_t unk1f4, unk1f8, unk1fc, unk200, unk204, unk208;
    uint32_t unk20c, unk210, unk214, unk218, unk21c, unk220;
    uint32_t unk224, unk228, unk22c, unk230, unk234, unk238;
    uint32_t unk23c, unk240, unk244, unk248, unk24c, unk250;
    uint32_t unk254, unk258, unk25c, unk260, unk264, unk268;
    uint32_t unk26c, unk270, unk274, unk278, unk27c, unk280;
    uint32_t unk284, unk288, unk28c, unk290, unk294, unk298;
    uint32_t unk29c, unk2a0, unk2a4, unk2a8, unk2ac, unk2b0;
    uint32_t unk2b4, unk2b8, unk2bc, unk2c0, unk2c4, unk2c8;
    uint32_t unk2cc, unk2d0, unk2d4, unk2d8, unk2dc, unk2e0;
    uint32_t unk2e4, unk2e8, unk2ec, unk2f0, unk2f4, unk2f8;
    uint32_t unk2fc, unk300, unk304, unk308, unk30c, unk310;
    uint32_t unk314, unk318, unk31c, unk320, unk324;
    CombatController* pCombatController;
    uint32_t unk330, unk334, unk338, unk33c, unk340, unk344;
    uint32_t unk348, unk34c, unk350, unk354, unk358, unk35c;
    uint32_t unk360, unk364, unk368, unk36c, unk370, unk374;
    uint32_t unk378, unk37c, unk380, unk384, unk388, unk38c;
    uint32_t unk390, unk394, unk398, unk39c, unk3a0, unk3a4;
    uint32_t unk3a8, unk3ac, unk3b0, unk3b4, unk3b8, unk3bc;
    uint32_t unk3c0, unk3c4, unk3c8, unk3cc, unk3d0, unk3d4;
    uint32_t unk3d8, unk3dc, unk3e0, unk3e4, unk3e8, unk3ec;
    uint32_t unk3f0, unk3f4, unk3f8, unk3fc, unk400, unk404;
    uint32_t unk408, unk40c, unk410, unk414;
    TESRace* pRace;
};

// src: PDB 1.10.155 (the combat controller's path setup)
class CombatController : public CombatEventSource
{
public:
    bool SetupPath(CombatPath* apPath) const;
    bool SetupPathingRequest(CombatPathingRequest* apRequest) const;
};

// src: PDB 1.10.155 (base CombatObject, NotifyInternal's event)
class CombatPathStateChangeEvent
{
public:
    Actor* pAttacker;
    CombatPath* pPath;
    unsigned int uiOldState;
    unsigned int uiNewState;
};

// src: PDB 1.10.155 (slots 0 to 4, the size)
class CombatObject
{
public:
    virtual ~CombatObject();
    virtual void DeleteThis();
    virtual unsigned int GetObjectType() const = 0;
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const = 0;
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer) = 0;

private:
    uint32_t uiRetryCount, unk00c;
};

// src: PDB 1.10.155 (slots 5 to 9 and the next pointer)
class CombatPathController : public CombatObject
{
public:
    virtual void Init();
    virtual void Start();
    virtual void Update();
    virtual void Finish(CombatPath* apPath);
    virtual void Fail(CombatPath* apPath);

    CombatPathController* pNext;
};

// src: PDB 1.10.155 (base, members, the enumerations, the primary vtable)
class CombatPath : public CombatObject
{
public:
    enum STATE
    {
    };
    enum SPEED
    {
    };

    bool QFlag(int aiFlag) const { return (((unsigned int)Flags.Flags >> aiFlag) & 1) != 0; }

protected:
    void SetState(STATE aeState);
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual bool GetPathDestination(BSPathingLocation& arDestination) const;
    virtual void* GetPathDestination(unsigned int aiIndex) = 0;
    virtual bool GetPathDistance(float& afDistance) const;
    virtual bool CheckFinalPathSegment() const;
    virtual bool CalculatePathLocation(float afDistance, NiPoint3& arLocation) const;
    virtual void SetSpeed(SPEED aeSpeed);
    virtual void SetSpeed(float afSpeed);
    virtual void SetAccelerationDecelerationMult(float afAccelerationMult, float afDecelerationMult);
    virtual void* GetPathRequest(unsigned int aiIndex) = 0;
    virtual CombatPathingRequest* GetRequest() const = 0;
    virtual BSPathingRequest* GetPathingRequest() const = 0;
    virtual unsigned int GetPathType() const = 0;
    virtual unsigned int GetRequestType() const = 0;
    virtual void BuildRequest(CombatFlagsT<__int64> aParameters);
    virtual void UpdateDestination() = 0;
    virtual void SetupDestination() = 0;
    virtual void SetupRequest() = 0;
    virtual bool StartRequest() = 0;
    virtual bool QueueRequest() = 0;
    virtual bool BuildPath() = 0;
    virtual CombatPathingRequest* CreateRequest() = 0;
    virtual CombatPathingRequest* CloneRequest() = 0;

private:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    STATE eState;
    STATE eLastState;
    SPEED eSpeed;
    AITimer RetryTimer;
    AITimer WaitTimer;
    NiPointer<CombatPathController> spPathController;
    CombatFlagsT<int> Flags;
};

// src: PDB 1.10.155 (MakePathingLocation for an actor)
class Pathing
{
public:
    BSPathingLocation MakePathingLocation(const Actor* apActor);
};

extern Pathing* BSTSingletonSDMBase_pinstanceS_Pathing; // the Pathing singleton instance (src: PDB 1.10.155)
extern float real_7f7fffff;
extern float fCombatPathingDefaultTargetHeight_uValue_str;
extern float fCombatPathingInitialHeadingSpeedThreshold_uValue_str;

// src: PC_PDB_2019 0x1411dc520
// Entering a state resets the retry timer (2) or tells the path controllers (5, 6), then the
// actor's combat controller is sent the state change event.
void CombatPath::SetState(STATE aeState)
{
    STATE eOldState = eState;
    if (eOldState != aeState)
    {
        eState = aeState;
        switch (aeState)
        {
        case 2:
            RetryTimer.fStartTime = -FLT_MAX;
            break;
        case 5:
            for (CombatPathController* pController = spPathController; pController;)
            {
                CombatPathController* pNextController = pController->pNext;
                pController->Finish(this);
                pController = pNextController;
            }
            break;
        case 6:
            for (CombatPathController* pController = spPathController; pController;)
            {
                CombatPathController* pNextController = pController->pNext;
                pController->Fail(this);
                pController = pNextController;
            }
            break;
        }
        CombatHandlePtr<Actor> spActor(hActor);
        if (spActor)
        {
            CombatController* pCombatController = spActor->pCombatController;
            if (pCombatController && !QFlag(4))
            {
                CombatPathStateChangeEvent event;
                event.pAttacker = spActor;
                event.pPath = this;
                event.uiOldState = eOldState;
                event.uiNewState = eState;
                pCombatController->Notify<const CombatPathStateChangeEvent>(event);
            }
        }
    }
}

void CombatPath::BuildRequest(CombatFlagsT<__int64> aParameters)
{
    CombatHandlePtr<Actor> spactor(hActor);
    if (spactor)
    {
        BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest(CreateRequest());
        spRequest->SetTraversalFlags(spactor->GetTraversalFlags());
        spRequest->Flags.Flags |= static_cast<int>(aParameters.Flags) & 0xFFFF0000;
        spRequest->SetOrigin(BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(spactor));
        // The actor attributes are set up through the request's accessor (QActorAttributes returns a reference).
        BSPathingActorAttributes& rAttributes = spRequest->QActorAttributes();
        rAttributes.fActorRadius = (spactor->nFlyState != 0 && spactor->nFlyState != 5) ? spactor->GetFlightRadius() : spactor->GetPathingRadius();
        rAttributes.fActorHeight = spactor->GetHeight();
        rAttributes.fActorFloatHeight = spactor->GetFloatHeight();
        rAttributes.uiFlags = (rAttributes.uiFlags & ~4u) | ((((unsigned char)~(unsigned char)(spactor->pRace->Data_iFlags >> 20) & 1) | 2) << 2);
        if (spactor->FightsInWater())
            rAttributes.uiTraversalFlags |= 2;
        else
            rAttributes.uiTraversalFlags &= ~2;
        rAttributes.uiTraversalFlags |= 0x20;
        spRequest->SearchParameters.uiFlags &= 0xFFFE;
        spRequest->SetActorAvoidanceParametersAllActors();
        rAttributes.uiFlags &= ~0x400u;
        spRequest->Goal.Location.uiClientData &= ~2;
        spRequest->Goal.Location.uiClientData |= 1;
        spRequest->SearchParameters.uiFlags |= 0x40;
        float fRadius = spactor->GetRadius();
        spRequest->Goal.fGoalRadius = fRadius > 0.0f ? fRadius : real_7f7fffff;
        spRequest->fTargetHeight = fCombatPathingDefaultTargetHeight_uValue_str;
        spRequest->SetActor(hActor);
        if (spactor->MovementState.GetCurrentSpeed() > fCombatPathingInitialHeadingSpeedThreshold_uValue_str)
        {
            spRequest->Start.fInitialPathHeading = spactor->MovementState.GetMovementHeading();
            spRequest->Start.Location.uiClientData &= ~2;
            spRequest->Start.Location.uiClientData |= 1;
        }
        if ((rAttributes.uiFlags & 0xC) != 8)
        {
            BSTSmartPointer<PathingLockData, BSTSmartPointerIntrusiveRefCount> spLockData(new PathingLockData(hActor, true));
            spRequest->SetActorLockData(spLockData);
        }
        SetSpeed((SPEED)(aParameters.Flags & 7));
        SetupDestination();
        SetupRequest();
        if (spactor->pCombatController)
        {
            if (!spactor->pCombatController->SetupPath(this) || !spactor->pCombatController->SetupPathingRequest(spRequest.pPtr))
                SetState((STATE)6);
        }
    }
}
}   // namespace ns_CombatPath_BuildRequest

// @f4 0x1411dbc50  game/ai/combat/CombatPath.cpp:902
namespace ns_CombatPath_UpdateCurrentRequest {
// CombatPath::UpdateCurrentRequest
// src: PDB 1.10.155 (class, struct, member, method, parameter, local and enumeration names, bases, layouts,
// virtual slots and template arguments of the stand-in types; untouched ranges are gaps named by their offset)

class CombatObjectSaveLoadManager;
class CombatPath;
class CombatPathController;
class CombatPathingRequest;
class HandleManager;
class BSPathingRequest;
class NiPoint3;
class CombatController;

// src: PDB 1.10.155 (members, the constructors, the destructor, the assignment from a pointer, the conversion,
// the dereference and getPtr)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    template <class U>
    NiPointer(const NiPointer<U>& arPointer) : m_pObject(arPointer.m_pObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject) m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOldObject = m_pObject;
            if (apObject) apObject->IncRefCount();
            m_pObject = apObject;
            if (pOldObject) pOldObject->DecRefCount();
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }
    T* getPtr() const { return m_pObject; }

    T* m_pObject;
};


// src: PDB 1.10.155 (base over the shared NiRefObject, IncRefCount, DecRefCount and QHandleEntryIndex): the low
// ten bits of the count are the references, the bits from eleven up the object's handle entry; a private
// stand-in because the shared header declares no QHandleEntryIndex
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
    unsigned int QHandleEntryIndex() const { return m_uiRefCount >> 11; }
};

// src: PDB 1.10.155 (the class template: its member, IsBitwiseNull, SetBitwiseNull, QIndex and QAge); the
// bodies as the game's own copies of the 21 / 5 instance have them
template <int iIndexBits, int iAgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iBits(0) {}

    bool IsBitwiseNull() const { return iBits == 0; }
    void SetBitwiseNull() { iBits = 0; }
    unsigned int QIndex() const { return iBits & ((1 << iIndexBits) - 1); }
    unsigned int QAge() const { return iBits & (((1 << iAgeBits) - 1) << iIndexBits); }

    unsigned int iBits;
};


// src: PDB 1.10.155 (the class template, its nested class Entry: the members, IsValid, QAge and IsInUse); the
// bodies as the game's own copies of the 21 / 5 instance have them
template <class TUntyped>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }

        unsigned int iHandleEntryBits;          // 00
        NiPointer<BSHandleRefObject> spPointer; // 08
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries (src: PDB 1.10.155), the handle table: one
// instance of a class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: PDB 1.10.155 (the interface: GetSmartPointer and its parameters); GetSmartPointer as the engine's header
// defines it, with the body of the game's own copy of this instance (0x140023740): the handle's entry gives the
// object, kept only while the entry is in use, of the handle's age, and still names that entry; a stale handle
// is cleared
template <class T, class TManager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<T>& spSmartPointerOut)
    {
        if (!aHandle.IsBitwiseNull())
        {
            const unsigned int uiEntryIndex = aHandle.QIndex();
            const unsigned int uiEntryAge = aHandle.QAge();
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            spSmartPointerOut = static_cast<T*>(rEntry.spPointer.getPtr());
            if (!rEntry.IsValid(uiEntryAge) || spSmartPointerOut->QHandleEntryIndex() != uiEntryIndex)
            {
                aHandle.SetBitwiseNull();
                spSmartPointerOut = 0;
            }
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<T>& spSmartPointerOut);
};

// src: PDB 1.10.155 (members, the constructor from a handle and its parameter, the conversion and the
// dereference, QObject)
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr() : spObject(), pObject(0) {}
    CombatHandlePtr(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > ahObject)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahObject, spObject);
        pObject = spObject.getPtr();
    }

    operator T*() const { return pObject; }
    T& operator*() const { return *pObject; }
    T* operator->() const { return pObject; }
    T* QObject() const { return pObject; }

    bool operator==(T* apObject) const { return pObject == apObject; }
    bool operator!=(T* apObject) const { return pObject != apObject; }

    NiPointer<T> spObject;
    T* pObject;
};

// src: PDB 1.10.155 (member, the constructor and its parameter, the conversion to the flag word, Check and its
// parameter)
template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT(T aFlags) : Flags(aFlags) {}
    operator T() const { return Flags; }

    bool Check(T aFlags) const { return (Flags & aFlags) != 0; }

    T Flags;
};

// src: PDB 1.10.155 (base, the destructor, the constructors, the copy assignment, virtual slot 2, the size, 0x10)
class CombatObjectBase : public NiRefObject
{
public:
    CombatObjectBase(const CombatObjectBase&);
    CombatObjectBase();
    CombatObjectBase& operator=(const CombatObjectBase&);

    virtual ~CombatObjectBase();
    virtual unsigned int GetObjectType() const = 0;
};

// src: PDB 1.10.155 (the class template, from its instance CombatObjectT<CombatObject,
// CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> (the parameter names are ours), base,
// virtual slots 3 to 4 (overload groups in descending slot order), the size, 0x10)
template <class T0, class T1, class T2, class T3>
class CombatObjectT : public CombatObjectBase
{
public:
    virtual void SaveGame(T2*) const = 0;
    virtual void LoadGame(T3*) = 0;
};

// src: PDB 1.10.155 (base, the size, 0x10)
class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>
{
};

// src: PDB 1.10.155 (bases; the size, 0x110)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
private:
    uint8_t unknown030[0xe0];
};

// src: PDB 1.10.155 (base, the virtual destructor, members; the size, 0x8)
struct IMovementInterface
{
    virtual ~IMovementInterface();
};

// src: PDB 1.10.155 (base, the virtual destructor and its slots, DoUpdatePathingRequest, UpdatePathingRequest
// and its parameter, DenormalizeSpeed and its parameter; the size, 0x8)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apObject) { apObject->IncRef(); }
    static void Release(T* apObject)
    {
        if (apObject->DecRef() == 0)
            delete apObject;
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apObject) : pPtr(apObject)
    {
        if (pPtr) RefManager<T>::Acquire(pPtr);
    }
    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U, RefManager>& arPointer) : pPtr(arPointer.pPtr)
    {
        if (pPtr) RefManager<T>::Acquire(pPtr);
    }
    ~BSTSmartPointer()
    {
        T* p = pPtr;
        if (p && p->DecRef() == 0)
            delete p;
    }
    T* operator->() const { return pPtr; }
    T* pPtr;
};

template <class T>
struct BSTSmartPointerPolicyUnused;

struct IMovementState : public IMovementInterface
{
    virtual ~IMovementState();
    virtual unsigned int DoGetNumericID() const = 0;
    virtual void DoGetPathingLocation(BSPathingLocation&) const = 0;
    virtual void DoGetLocation(NiPoint3&) const = 0;
    virtual void DoGetEulerAngles(NiPoint3&) const = 0;
    virtual float DoGetMovementSpeed() const = 0;
    virtual float DoGetAnimationSpeed() const = 0;
    virtual float DoGetCurrentSpeed() const = 0;
    virtual void DoGetRotationSpeed(NiPoint3&) const = 0;
    virtual void DoGetMovementRotation(NiPoint3&) const = 0;
    virtual bool DoGetCurrentMaxSpeeds(unsigned int&) const = 0;
    virtual float DoGetMovementRadius() const = 0;
    virtual float DoGetMovementWidth() const = 0;
    virtual float DoGetMovementLength() const = 0;
    virtual float DoGetMovementHeight() const = 0;
    virtual float DoGetMovementPitch() const = 0;
    virtual float DoGetLookingHeight() const = 0;
    virtual float DoGetPathingRadius() const = 0;
    virtual bool DoMakeDefaultMovementParameters(unsigned int&) const = 0;
    virtual unsigned int DoGetDefaultMovementParameters() const = 0;
    virtual float DoGetFlightAngleGain() const = 0;
    virtual unsigned int DoGetCharacterState() const = 0;
    virtual bool DoGetUseVelocityObstacles() const = 0;
    virtual unsigned int DoGetCollisionFilter() const = 0;
    virtual bool DoCanRotate() const = 0;
    virtual bool DoUpdatePathingRequest(const BSTSmartPointer<BSPathingRequest>&) const = 0;
    bool UpdatePathingRequest(const BSTSmartPointer<BSPathingRequest>& arRequest) const { return DoUpdatePathingRequest(arRequest); }
    virtual void DoGetFaceTargetSource(NiPoint3&, NiPoint3&) const = 0;
    virtual bool DoGetFaceTargetAllowRoll() const = 0;
    virtual bool DoShouldDecelerateToStop(const float, float&) const = 0;
    virtual void DoGetMaxAngles(NiPoint3&) const = 0;
    virtual void DoGetLookingLocation(NiPoint3&) const = 0;
    virtual bool DoGetSprinting() const = 0;
    virtual bool DoIsHovering() const = 0;
};

// src: PDB 1.10.155 (base, the virtual destructor in slot 0, DoGetSprinting in slot 31, members; the size, 0x10)
class ActorState : public IMovementState
{
public:
    virtual ~ActorState();
    virtual bool DoGetSprinting() const;
public:
    unsigned int nMoveMode : 14;
    unsigned int nFlyState : 3;
    unsigned int nLifeState : 4;
    unsigned int nKnockState : 4;
    unsigned int nMeleeAttackState : 3;
    unsigned int bTalkingToPlayer : 1;
    unsigned int bForceRun : 1;
    unsigned int bForceSneak : 1;
    unsigned int bHeadTracking : 1;
    unsigned int bReanimating : 1;
    unsigned int nWeaponState : 3;
    unsigned int bWantBlocking : 1;
    unsigned int bFlightBlocked : 1;
    unsigned int nRecoil : 2;
    unsigned int bAllowFlying : 1;
    unsigned int bStaggered : 1;
    unsigned int bInWrongProcessLevel : 1;
    unsigned int nStance : 3;
    unsigned int nGunState : 4;
    unsigned int nInteractingState : 2;
    unsigned int bHeadTrackRotation : 1;
    unsigned int bInSyncAnim : 1;
};

// src: PDB 1.10.155 (base; the size, 0x128)
class ActorMid : public TESObjectREFR
{
private:
    uint8_t unknown110[0x18];
};

// src: PDB 1.10.155 (bases; the size, 0x490)
class Actor : public ActorMid, public ActorState
{
public:
    uint8_t unknown138[0x1f0];
    CombatController* pCombatController;  // 328
    uint8_t unknown330[0x160];
};

// src: PDB 1.10.155 (base, the virtual destructor, members; the size, 0x140)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();
    virtual unsigned int GetType() const;
    virtual void CopyTo(BSPathingRequest*) const;
    virtual void Write(unsigned int) const;
    virtual void Read(unsigned int);
    virtual void CheckValid() const;
    virtual void PrintDebugText(unsigned int) const;
    virtual bool UpdateRequest();

    void IncRef() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        BSPathingRequest* p = this;
        if (!p->DecRef())
            delete p;
    }

    unsigned int uiRefCount;  // 08
    unsigned char unknown00c[0x134];
};

// src: PDB 1.10.155 (base, members, the virtual destructor, UpdateRequest in slot 7, the size, 0x168)
class CombatPathingRequest : public BSPathingRequest
{
public:
    virtual bool UpdateRequest();

    unsigned char unknown140[0x28];
};

// src: PDB 1.10.155 (base, virtual slots 5 to 10 (overload groups in descending slot order), the overrides
// declared, the size, 0x18, member)
class CombatPathController : public CombatObject
{
public:
    virtual void Init(CombatPath*);
    virtual void Start(CombatPath*);
    virtual void Update(CombatPath*) = 0;
    virtual void Finish(CombatPath*);
    virtual void Fail(CombatPath*);
    virtual void Shutdown(CombatPath*);
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    NiPointer<CombatPathController> spNextController;  // 10
};

// src: PDB 1.10.155 (the class template, from its instance CombatEventT<CombatPathStateChangeEvent> (the
// parameter names are ours), base, static member, the size, 0x1)
template <class TEvent>
class CombatEventT : public CombatEvent
{
public:
    static unsigned int uiEventID;
};

// src: PDB 1.10.155 (base, the constructor and its parameters, members at their offsets, the size, 0x18)
class CombatPathStateChangeEvent : public CombatEventT<CombatPathStateChangeEvent>
{
public:
    CombatPathStateChangeEvent(Actor* pAttacker, CombatPath* pPath, unsigned int uiOldState, unsigned int uiNewState)
        : pAttacker(pAttacker), pPath(pPath), uiOldState(uiOldState), uiNewState(uiNewState)
    {
    }

    Actor* pAttacker;          // 00
    CombatPath* pPath;         // 08
    unsigned int uiOldState;   // 10
    unsigned int uiNewState;   // 14
};

// src: PDB 1.10.155 (members, the destructor, the constructor, Register and Unregister, the template Notify and
// NotifyInternal and their parameters; the size, 0x40)
class CombatEventSource
{
public:
    CombatEventSource();
    ~CombatEventSource();

    template <class TEvent>
    bool Notify(const TEvent& arEvent)
    {
        return NotifyInternal<const TEvent>(arEvent);
    }

protected:
    template <class TEvent>
    bool NotifyInternal(const TEvent& arEvent);

    unsigned char unknown000[0x40];
};

// src: PDB 1.10.155 (base, the member at its offset, the size, 0x190)
class CombatController : public CombatEventSource
{
};

// src: PDB 1.10.155 (base, members, the enumerations' names, the size, 0x40)
class CombatPath : public CombatObject
{
public:
    enum STATE
    {
        NONE = 0,
        BUILDING = 1,
        FOLLOWING = 2,
        RETRYING = 3,
        PAUSED = 4,
        COMPLETED = 5,
        FAILED = 6,
        QUEUED = 7,
        BUILT = 8,
        REQUEUING = 9,
        STATE_COUNT = 10
    };
    enum SPEED
    {
        SPEED_NONE = 0,
        SPEED_WALK = 1,
        SPEED_FAST_WALK = 2,
        SPEED_JOG = 3,
        SPEED_SLOW_RUN = 4,
        SPEED_RUN = 5,
        SPEED_FAST_RUN = 6,
        SPEED_SPRINT = 7,
        SPEED_COUNT = 8
    };
    enum DIRECTION
    {
        FORWARD = 0,
        BACKWARD = 1,
        LEFT = 2,
        RIGHT = 3,
        DIRECTION_COUNT = 4
    };

    virtual ~CombatPath();
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual bool GetPathDestination(BSPathingLocation& arDestination) const;
    virtual void* GetPathDestination(unsigned int) = 0;
    virtual bool GetPathDistance(float& arfPathDistance) const;
    virtual bool CheckFinalPathSegment() const;
    virtual bool CalculatePathLocation(float afDistance, NiPoint3& arPathLocation) const;
    virtual void SetSpeed(CombatPath::SPEED aeSpeed);
    virtual void SetSpeed(float afSpeed);
    virtual void SetAccelerationDecelerationMult(float afAccelerationMult, float afDecelerationMult);
    virtual void* GetPathRequest(unsigned int) = 0;
    virtual CombatPathingRequest* GetRequest() const = 0;
    virtual BSPathingRequest* GetPathingRequest() const = 0;
    virtual unsigned int GetPathType() const = 0;
    virtual unsigned int GetRequestType() const = 0;
protected:
    virtual void BuildRequest(CombatFlagsT<__int64> aParameters);
public:
    virtual void UpdateDestination() = 0;
    virtual void SetupDestination() = 0;
    virtual void SetupRequest() = 0;
    virtual bool StartRequest() = 0;
    virtual bool QueueRequest() = 0;
    virtual bool BuildPath() = 0;
    virtual CombatPathingRequest* CreateRequest() = 0;
    virtual CombatPathingRequest* CloneRequest() = 0;
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    void Repath();
    float CalculateSpeed(CombatPath::SPEED aeSpeed) const;
    bool QFlag(int aFlag) const { return Flags.Check(aFlag); }
    void Fail();
    void StopMoving(float afDecelerationMult);
    bool StartRetryWaitTimer();
    void SetState(CombatPath::STATE aeState);
    STATE QState() const { return eState; }

protected:
    void GetSpeedName(char* apSpeedName, unsigned int auiLength) const;
    void UpdateRequest();
    bool UpdateCurrentRequest();
    bool CanRetryPath() const;
    void RetryPath();

public:
    static const float DEFAULT_RADIUS;
    static const float SMALL_RADIUS;

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;  // 10
    CombatPath::STATE eState;                                      // 14
    CombatPath::STATE eLastState;                                  // 18
    CombatPath::SPEED eSpeed;                                      // 1c
    AITimer RetryTimer;                                            // 20
    AITimer WaitTimer;                                             // 28
    NiPointer<CombatPathController> spPathController;              // 30
    CombatFlagsT<int> Flags;                                       // 38
};

// src: PC_PDB_2019 0x1411dbc50

bool CombatPath::UpdateCurrentRequest()
{
    CombatHandlePtr<Actor> spactor(hActor);
    CombatPathingRequest* pRequest = GetRequest();
    BSTSmartPointer<CombatPathingRequest> spRequest(pRequest);
    if (!spactor.QObject() || !spactor->UpdatePathingRequest(pRequest))
    {
        STATE eOldState = eState;
        if (eOldState != FAILED)
        {
            eState = FAILED;
            CombatPathController* pController = spPathController;
            while (pController)
            {
                CombatPathController* pNextController = pController->spNextController;
                pController->Fail(this);
                pController = pNextController;
            }
            CombatHandlePtr<Actor> spfailactor(hActor);
            Actor* pActor = spfailactor.QObject();
            if (pActor)
            {
                CombatController* pCombatController = pActor->pCombatController;
                if (pCombatController && !QFlag(0x10))
                {
                    CombatPathStateChangeEvent stateChange(pActor, this, eOldState, eState);
                    pCombatController->Notify(stateChange);
                }
            }
        }
    }
    return eState != FAILED;
}
}   // namespace ns_CombatPath_UpdateCurrentRequest

// @f4 0x1411dc340  game/ai/combat/CombatPath.cpp:262
namespace ns_CombatPath_StartQueuedPath {
extern char MemoryManager_Instance_cbuffer[];          // cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void Deallocate(void* pMemory, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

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
    NiPointer() : m_pObject(0) {}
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
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
private:
    T* m_pObject;
};

struct BSIntrusiveRefCounted
{
    long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && _InterlockedDecrement(&pObject->uiRefCount) == 0)
            delete pObject;
    }
    T* operator->() const { return pPtr; }
    T* pPtr;
};

class BSPathingSolution : public BSIntrusiveRefCounted
{
public:
    ~BSPathingSolution();
    static void operator delete(void* apMemory)
    {
        MemoryManager::GetSingleton().Deallocate(apMemory, false);
    }
};

class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();
};

class IMovementInterface
{
public:
    virtual ~IMovementInterface();
};

extern BSFixedString IMovementSetGoal_TypeString;   // "IMovementSetGoal"

class IMovementSetGoal : public IMovementInterface
{
public:
    virtual bool SetGoal(const BSTSmartPointer<BSPathingRequest>& arspRequest);
    virtual void SetRequestRestrictions(const BSTSmartPointer<BSPathingRequest>& arspRequest);
    virtual void SetPath(const BSTSmartPointer<BSPathingSolution>& arspPath,
                         const BSTSmartPointer<BSPathingRequest>& arspRequest);
};

class MovementControllerAI
{
public:
    virtual ~MovementControllerAI();
    virtual void UnknownVirtual08();
    virtual IMovementInterface* GetInterface(const BSFixedString& arName);
    virtual const IMovementInterface* GetInterface(const BSFixedString& arName) const;
};

class MovementControllerNPC : public MovementControllerAI {};

class TESFile;
struct TESFileContainer { TESFile** pFiles; };
class TESForm
{
public:
    virtual ~TESForm();
    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR
{
public:
    const BSTSmartPointer<MovementControllerNPC>& QMovementControllerNPC() const;
};

class HandleManager;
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
};

template <class T>
class CombatHandlePtr
{
public:
    explicit CombatHandlePtr(BSPointerHandle<T> ahHandle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahHandle, spObject);
        pObject = spObject;
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    NiPointer<T> spObject;  // +00
    T* pObject;             // +08
};


template <class T>
class CombatFlagsT
{
public:
    T iFlags;   // name is a guess
};

class CombatPathController;
class CombatObject : public NiRefObject {};

class CombatPath : public CombatObject
{
public:
    enum STATE {};
    enum SPEED {};

protected:
    void StartPath();
    bool StartQueuedPath();

public:
    BSPointerHandle<Actor> hActor;
    STATE eState;
    STATE eLastState;
    SPEED eSpeed;
    AITimer RetryTimer;
    AITimer WaitTimer;
    NiPointer<CombatPathController> spPathController;
    CombatFlagsT<int> Flags;
};

class CombatPathManager
{
public:
    bool GetPath(const CombatPath* apPath, BSTSmartPointer<BSPathingRequest>& arspRequest,
                 BSTSmartPointer<BSPathingSolution>& arspPath);
};

extern CombatPathManager* BSTSingletonSDMBase_pinstanceS_CombatPathManager;   // CombatPathManager pinstanceS

// src: PC_PDB_2019 0x1411dc340
bool CombatPath::StartQueuedPath()
{
    bool bResult = false;
    BSTSmartPointer<BSPathingRequest> sprequest;
    BSTSmartPointer<BSPathingSolution> sppath;
    CombatHandlePtr<Actor> spactor(hActor);
    if (spactor)
    {
        IMovementSetGoal* pSetGoal = static_cast<IMovementSetGoal*>(
            spactor->QMovementControllerNPC()->GetInterface(IMovementSetGoal_TypeString));
        if (pSetGoal && BSTSingletonSDMBase_pinstanceS_CombatPathManager->GetPath(this, sprequest, sppath))
        {
            pSetGoal->SetPath(sppath, sprequest);
            StartPath();
            bResult = eState != 6;
        }
    }
    return bResult;
}
}   // namespace ns_CombatPath_StartQueuedPath

// @f4 0x1411dc6f0  game/ai/combat/CombatPath.cpp:1098
namespace ns_CombatPathRequestWeightedMultiGoal_SaveGame {
class BGSSaveGameBuffer {
public:
    void SaveVariableSizedValue(unsigned int value);

    void SaveData(float value) {
        const unsigned int newSize = size + sizeof(value);
        if (newSize > capacity)
            ExpandBuffer(newSize);
        *reinterpret_cast<float*>(data + size) = value;
        size = newSize;
    }

protected:
    void ExpandBuffer(unsigned int capacity);

private:
    void* streamState;
    unsigned char* data;
    unsigned int capacity;
    unsigned int size;
};

struct BSIntrusiveRefCounted {
    mutable volatile long refCount;
};

class BSPathingRequest : public BSIntrusiveRefCounted {
public:
    virtual ~BSPathingRequest();
};

class CombatPathingRequestMultiGoal : public BSPathingRequest {};
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    explicit BSTSmartPointer(T* ptr) : ptr(ptr) {
        if (ptr)
            _InterlockedIncrement(&ptr->refCount);
    }
    ~BSTSmartPointer() {
        T* object = ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }
    T* get() const { return ptr; }

private:
    T* ptr;
};

class IMovementPlayIdleResult;

class BSPathingStreamWrite {
public:
    virtual bool WriteFixedString(const BSFixedString&);
    virtual bool WriteFloat(float);
    virtual bool WriteUnsigned64(uint64_t);
    virtual bool WriteSigned64(int64_t);
    virtual bool WriteUnsigned32(unsigned int);
    virtual bool WriteSigned32(int);
    virtual bool WriteUnsigned16(unsigned short);
    virtual bool WriteSigned16(short);
    virtual bool WriteUnsigned8(unsigned char);
    virtual bool WriteSigned8(char);
    virtual bool WriteBool(bool);
    virtual bool WriteFormID(unsigned int);
    virtual bool WritePathingRequest(const BSTSmartPointer<BSPathingRequest>& request);
    virtual bool WritePathingSolution(const BSTSmartPointer<BSPathingSolution>&);
    virtual bool WriteMovementPlayIdleResult(const BSTSmartPointer<IMovementPlayIdleResult>&);
    virtual ~BSPathingStreamWrite();
};

class PathingStreamSaveGame : public BSPathingStreamWrite {
public:
    explicit PathingStreamSaveGame(BGSSaveGameBuffer*);
    virtual ~PathingStreamSaveGame();

private:
    BGSSaveGameBuffer* buffer;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned int i) const { return static_cast<const T*>(data)[i]; }
};

template <class Request>
class CombatPathRequest {
protected:
    BSTSmartPointer<Request> spRequest;
};

class CombatPathRequestMultiGoal : public CombatPathRequest<CombatPathingRequestMultiGoal> {};

class CombatPathRequestWeightedMultiGoal : public CombatPathRequestMultiGoal {
public:
    void SaveGame(BGSSaveGameBuffer* buffer) const;

private:
    BSTArray<float> CostArray;
};

// src: PC_PDB_2019 0x1411dc6f0
void CombatPathRequestWeightedMultiGoal::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const {
    {
        PathingStreamSaveGame stream(apSaveGameBuffer);
        BSPathingStreamWrite& writer = stream;
        writer.WritePathingRequest(BSTSmartPointer<BSPathingRequest>(spRequest.get()));
    }
    const BSTArray<float>* costs = &CostArray;
    const unsigned int count = costs ? CostArray.size : 0;
    apSaveGameBuffer->SaveVariableSizedValue(count);
    for (unsigned int index = 0; index < count; ++index)
        apSaveGameBuffer->SaveData((*costs)[index]);
}
}   // namespace ns_CombatPathRequestWeightedMultiGoal_SaveGame

// @f4 0x1411dc860  game/ai/combat/CombatPath.cpp:1117
namespace ns_CombatPathRequestStraightPath_Start {
extern char MemoryManager_Instance_cbuffer[];          // cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void Deallocate(void* pMemory, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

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
    NiPointer() : m_pObject(0) {}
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
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
private:
    T* m_pObject;
};

struct BSIntrusiveRefCounted
{
    long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apObject) : pPtr(apObject)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->uiRefCount);
    }
    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U, RefManager>& aOther) : pPtr(aOther.pPtr)
    {
        if (aOther.pPtr)
            _InterlockedIncrement(&aOther.pPtr->uiRefCount);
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


class BSPathingStart : public BSPathingLocation
{
public:
    uint64_t uiUnknown30;   // meaning unknown
};

class BSPathingGoal
{
public:
    uint64_t uiUnknown00, uiUnknown08;   // meaning unknown
    BSPathingLocation Location;          // +0x10, name is a guess
    uint64_t uiUnknown40, uiUnknown48;   // meaning unknown
};

// Only the sizes of these request members matter here (from the request layout).
class BSPathingRestrictions
{
public:
    uint64_t uiUnknown00, uiUnknown08, uiUnknown10;   // meaning unknown
};

class BSPathingSearchParameters
{
public:
    uint64_t uiUnknown00, uiUnknown08;   // meaning unknown
};


class MovementActorAvoidanceParameters
{
public:
    uint64_t uiUnknown00, uiUnknown08, uiUnknown10, uiUnknown18;   // meaning unknown
};

class MeanderSettingsData
{
public:
    uint64_t uiUnknown00, uiUnknown08, uiUnknown10;   // meaning unknown
};

class IMovementParameters
{
public:
    long uiRefCount;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

class BSPathingSolution : public BSIntrusiveRefCounted
{
public:
    ~BSPathingSolution();
    static void operator delete(void* apMemory)
    {
        MemoryManager::GetSingleton().Deallocate(apMemory, false);
    }
};

class CombatPathBuilder;

template <class T>
class CombatFlagsT
{
public:
    bool IsFlagSet(int aiBit) const { return ((iFlags >> aiBit) & 1) != 0; }
    uint32_t iFlags;   // name is a guess
};

class Actor;

class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual40();
    virtual void UnknownVirtual48();
    virtual void UnknownVirtual50();
    virtual void UnknownVirtual58(const BSTSmartPointer<BSPathingSolution>& aspSolution);
    virtual void UnknownVirtual60();
    virtual void FinishedBuilding(CombatPathBuilder* apBuilder);

    BSPathingStart Start;
    BSPathingGoal Goal;
    BSPathingRestrictions Restrictions;
    BSPathingSearchParameters SearchParameters;
    BSPathingActorAttributes ActorAttributes;
    MovementActorAvoidanceParameters ActorAvoidanceParameters;
    BSTSmartPointer<IMovementParameters> spDefaultParameters;
    MeanderSettingsData MeanderSettings;
    BSTArray<BSPathingStart> OptionalStartArray;
    bool bShouldMotionCorrectStartIdle;
    bool bRequiresPathStartIdle;
    bool bDisablePathEndIdle;
};
static_assert(sizeof(BSPathingRequest) == 0x140, "pdb size");

class CombatPathingRequest : public BSPathingRequest
{
public:
    BSPointerHandle<Actor> hActor;
    CombatFlagsT<int> Flags;
};

class CombatPathUtilities
{
public:
    static BSPathingSolution* BuildStraightPath(const BSPathingLocation& arStart, const BSPathingLocation& arGoal);
};

class IMovementInterface
{
public:
    virtual ~IMovementInterface();
};

extern BSFixedString IMovementSetGoal_TypeString;   // "IMovementSetGoal"

class IMovementSetGoal : public IMovementInterface
{
public:
    virtual bool SetGoal(const BSTSmartPointer<BSPathingRequest>& arspRequest);
    virtual void SetRequestRestrictions(const BSTSmartPointer<BSPathingRequest>& arspRequest);
    virtual void SetPath(const BSTSmartPointer<BSPathingSolution>& arspPath,
                         const BSTSmartPointer<BSPathingRequest>& arspRequest);
    virtual void ClearGoal();
};

class MovementControllerAI
{
public:
    virtual ~MovementControllerAI();
    virtual void UnknownVirtual08();
    virtual IMovementInterface* GetInterface(const BSFixedString& arName);
    virtual const IMovementInterface* GetInterface(const BSFixedString& arName) const;
};

class MovementControllerNPC : public MovementControllerAI {};

class TESFile;
struct TESFileContainer { TESFile** pFiles; };
class TESForm
{
public:
    virtual ~TESForm();
    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR
{
public:
    const BSTSmartPointer<MovementControllerNPC>& QMovementControllerNPC() const;
};

class HandleManager;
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
};

template <class T>
class CombatHandlePtr
{
public:
    explicit CombatHandlePtr(BSPointerHandle<T> ahHandle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahHandle, spObject);
        pObject = spObject;
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    NiPointer<T> spObject;  // +00
    T* pObject;             // +08
};

class CombatObject : public NiRefObject {};

class CombatPath : public CombatObject
{
public:
    BSPointerHandle<Actor> hActor;
};

class CombatPathingRequestStandard;

template <class T>
class CombatPathRequest
{
public:
    bool Start(CombatPath* apPath);
    BSTSmartPointer<CombatPathingRequest> spRequest;
};

class CombatPathRequestStraightPath : public CombatPathRequest<CombatPathingRequestStandard>
{
public:
    bool Start(CombatPath* apPath);
};

// src: PC_PDB_2019 0x1411dc860
bool CombatPathRequestStraightPath::Start(CombatPath* apPath)
{
    bool bResult = false;
    if (spRequest->Flags.IsFlagSet(1) && spRequest->Flags.IsFlagSet(0))
    {
        return CombatPathRequest<CombatPathingRequestStandard>::Start(apPath);
    }
    else
    {
        BSTSmartPointer<BSPathingSolution> sppath(
            CombatPathUtilities::BuildStraightPath(spRequest->Start, spRequest->Goal.Location));
        spRequest->UnknownVirtual58(sppath);
        spRequest->FinishedBuilding(0);

        CombatHandlePtr<Actor> spactor(apPath->hActor);
        if (spactor)
        {
            IMovementSetGoal* pSetGoal = static_cast<IMovementSetGoal*>(
                spactor->QMovementControllerNPC()->GetInterface(IMovementSetGoal_TypeString));
            if (pSetGoal)
            {
                pSetGoal->SetPath(sppath, spRequest);
                bResult = true;
            }
        }
    }
    return bResult;
}
}   // namespace ns_CombatPathRequestStraightPath_Start

// @f4 0x1411dcc70  game/ai/combat/CombatPath.cpp:1193
namespace ns_CombatPathRequestOrbit_SaveGame {
// src: PC_PDB_2019 0x1411dcc70
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();
    char* pBuffer;              // +0x08
    unsigned int uiBufferSize;  // +0x10
    unsigned int uiPosition;    // +0x14

    template <class T> void WriteDataImpl(T aValue)
    {
        unsigned int uiNewPosition = uiPosition + sizeof(T);
        if (uiNewPosition > uiBufferSize)
            ExpandBuffer(uiNewPosition);
        *(T*)(pBuffer + uiPosition) = aValue;
        uiPosition = uiNewPosition;
    }
protected:
    void ExpandBuffer(unsigned int auiNewSize);
};

class PathingRequest
{
public:
    virtual ~PathingRequest();
    volatile long iRefCount;
};

template <class T> class BSTSmartPointer
{
public:
    template <class U> BSTSmartPointer(const BSTSmartPointer<U>& rhs) : pPtr(rhs.pPtr)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->iRefCount);
    }
    BSTSmartPointer(const BSTSmartPointer& rhs) : pPtr(rhs.pPtr)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->iRefCount);
    }
    ~BSTSmartPointer()
    {
        T* p = pPtr;
        if (p && _InterlockedDecrement(&p->iRefCount) == 0)
            delete p;
    }
    T* pPtr;
};

class PathingStreamSaveGame
{
public:
    PathingStreamSaveGame(BGSSaveGameBuffer* apBuffer);
    virtual ~PathingStreamSaveGame();
    BGSSaveGameBuffer* pBuffer;
};

struct PathingStreamVT
{
    void* slots[12];
    void (*WriteRequest)(PathingStreamSaveGame* self, const BSTSmartPointer<PathingRequest>& arspRequest); // +0x60
};

class PathingRequestFlyOrbit : public PathingRequest {};

class CombatPathRequestOrbit
{
public:
    BSTSmartPointer<PathingRequestFlyOrbit> spRequest; // +0x00
    float fOrbitRadius;                        // +0x08
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;
};

void CombatPathRequestOrbit::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    {
        PathingStreamSaveGame kStream(apSaveGameBuffer);
        (*(PathingStreamVT**)&kStream)->WriteRequest(&kStream, spRequest);
    }
    apSaveGameBuffer->WriteDataImpl(fOrbitRadius);
}
}   // namespace ns_CombatPathRequestOrbit_SaveGame

// @f4 0x1411dcea0  game/ai/combat/CombatPath.cpp:1245
namespace ns_CombatPathRequestLanding_SaveGame {
class BGSSaveGameBuffer;
extern void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer *, unsigned);
class BGSSaveGameBuffer {
public:
  virtual ~BGSSaveGameBuffer();
  char *data;
  unsigned capacity, position;
  void SaveDataEndian(const void *source, unsigned bytes, unsigned elementSize,
                     unsigned flags);
  template <class T>
  void SaveData(const T *source, unsigned bytes, unsigned flags = 0) {
    if (bytes == sizeof(T)) {
      T value = *source;
      unsigned end = position + sizeof(T);
      if (end > capacity)
        BGSSaveGameBuffer_ExpandBuffer(this, end);
      *reinterpret_cast<T *>(data + position) = value;
      position = end;
    } else {
      SaveDataEndian(source, bytes, sizeof(T), flags);
    }
  }
};

extern void BGSSaveGameBuffer_SaveFormID_TESForm(BGSSaveGameBuffer *, TESForm *, unsigned);
struct NiRefObject {
  virtual ~NiRefObject();
  virtual void DeleteThis();
  long m_uiRefCount;
  void release() {
    if (!(_InterlockedDecrement(&m_uiRefCount) & 0x3ff))
      DeleteThis();
  }
};
struct ObjectReference : TESForm {
  NiRefObject handle;
};
struct ResolvedReference {
  ObjectReference *value;
  ResolvedReference(ObjectReference *p) : value(p) {}
  void release() {
    ObjectReference *old = value;
    if (old)
      old->handle.release();
  }
};
extern bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ReferenceHandle &, ObjectReference *&);

class PathingRequest {
public:
  virtual ~PathingRequest();
  long refCount;
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer(const NiPointer &other) : ptr(other.ptr) {
    if (ptr)
      _InterlockedIncrement(&ptr->refCount);
  }
  ~NiPointer() {
    T *object = ptr;
    if (object && !_InterlockedDecrement(&object->refCount))
      delete object;
  }
};

struct PathingStreamSaveGame {
  struct Methods {
    void *baseMethods[12];
    void (*writeRequest)(PathingStreamSaveGame *, const NiPointer<PathingRequest> &);
  } *methods;
  BGSSaveGameBuffer *buffer;
};
extern void PathingStreamSaveGame_ctor(PathingStreamSaveGame *, BGSSaveGameBuffer *);
extern void PathingStreamSaveGame_dtor(PathingStreamSaveGame *);

enum LANDING_TYPE {};
template <class T> class CombatPathRequestAdapter {
public:
  NiPointer<PathingRequest> spRequest;
};
class CombatPathRequestLanding
    : public CombatPathRequestAdapter<PathingRequestFlyLand> {
public:
  void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const;
  ReferenceHandle hLandingRef;
  float fHeading;
  LANDING_TYPE eLandingType;
  float fSearchRadius;
};
// src: PC_PDB_2019 0x1411dcea0
void CombatPathRequestLanding::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const {
  PathingStreamSaveGame stream;
  PathingStreamSaveGame_ctor(&stream, apSaveGameBuffer);
  {
    NiPointer<PathingRequest> request(spRequest);
    stream.methods->writeRequest(&stream, request);
  }
  PathingStreamSaveGame_dtor(&stream);
  {
    ReferenceHandle handle = hLandingRef;
    ObjectReference *ref = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(handle, ref);
    ResolvedReference resolved(ref);
    BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, resolved.value, 0);
    resolved.release();
  }
  apSaveGameBuffer->SaveData(&fHeading, sizeof(fHeading));
  apSaveGameBuffer->SaveDataEndian(&eLandingType, 4, 4, 0);
  apSaveGameBuffer->SaveData(&fSearchRadius, sizeof(fSearchRadius));
}
}   // namespace ns_CombatPathRequestLanding_SaveGame

// @f4 0x1411dd380  game/ai/combat/CombatPath.cpp:1337
namespace ns_CombatPathRequestFlyingAttack_SaveGame {

class TESForm
{
};

class TESObjectREFR : public TESForm
{
public:
    uint8_t unk00[0x20];
    BSHandleRefObject handleRef; // 0x20
};

template <class T>
struct NiPointerHolder
{
    T* ptr;

    void Release()
    {
        if (ptr)
        {
            ptr->handleRef.DecRefCount();
        }
    }
};

class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();
    void SaveFormID(const TESForm* form, uint32_t flags);
};

struct BSPathingRequest
{
    virtual ~BSPathingRequest();
    long refCount;
};

template <class T>
struct BSTSmartPointer
{
    T* ptr;

    BSTSmartPointer(T* p) : ptr(p)
    {
        if (ptr)
        {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~BSTSmartPointer()
    {
        T* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0)
        {
            delete p;
        }
    }
};

class BSPathingStreamWrite
{
public:
    virtual ~BSPathingStreamWrite();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void DoWriteNumericID();
    virtual void WriteRequest(const BSTSmartPointer<BSPathingRequest>& req); // +0x60
};

class PathingStreamSaveGame : public BSPathingStreamWrite
{
public:
    PathingStreamSaveGame(BGSSaveGameBuffer* apSaveGameBuffer);
    virtual ~PathingStreamSaveGame();

    BGSSaveGameBuffer* buffer;
};

inline void SaveRequest(BSPathingStreamWrite& stream, BSPathingRequest* req)
{
    stream.WriteRequest(BSTSmartPointer<BSPathingRequest>(req));
}

bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(uint32_t& handle, TESObjectREFR*& outRef);

class CombatPathRequestFlyingAttack
{
public:
    BSPathingRequest* spRequest; // 0x00
    uint32_t hTarget;            // 0x08

    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;
};

// src: PC_PDB_2019 0x1411dd380
void CombatPathRequestFlyingAttack::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    {
        PathingStreamSaveGame stream(apSaveGameBuffer);
        SaveRequest(stream, spRequest);
    }
    uint32_t handle = hTarget;
    TESObjectREFR* spref = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(handle, spref);
    NiPointerHolder<TESObjectREFR> target = { spref };
    apSaveGameBuffer->SaveFormID(target.ptr, 0);
    target.Release();
}
}   // namespace ns_CombatPathRequestFlyingAttack_SaveGame

// @f4 0x1411dd8d0  game/ai/combat/CombatPath.cpp:1454
namespace ns_CombatPathDestinationRef_SetupRequest {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};




// src: PC_PDB_2019 (BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};

// src: PC_PDB_2019 (TESObjectREFR: its form ID at 0x14, form type at 0x1a, BSHandleRefObject at 0x20)
class TESObjectREFR
{
public:
    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    char cFormData00[0x14];
    unsigned int uiFormID;                // 0x14
    char cFormData18[0x1a - 0x18];
    unsigned char cFormType;              // 0x1a
    char cFormData1B[0x20 - 0x1b];
    BSHandleRefObject kHandleRefObject;   // 0x20
};

// src: PC_PDB_2019 (Actor)
class Actor : public TESObjectREFR
{
};

// An actor held through its handle: the looked-up smart pointer and the plain pointer.
class ActorPtr
{
public:
    explicit ActorPtr(BSPointerHandle<Actor> ahActor)
    {
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(ahActor, spActor);
        pActor = spActor;
    }
    operator Actor*() const { return pActor; }
    Actor* operator->() const { return pActor; }

    NiPointer<Actor> spActor;
    Actor* pActor;
};


// src: PC_PDB_2019 (CombatPath, 64 bytes: hActor 0x10, eState 0x14; slot 17 gives its pathing request)
class CombatPath
{
public:
    enum STATE
    {
        STATE_NONE = 0
    };

    virtual ~CombatPath();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual void Unknown40();
    virtual void Unknown48();
    virtual void GetPathDistance();
    virtual void CheckFinalPathSegment();
    virtual void CalculatePathLocation();
    virtual void Unknown68();
    virtual void Unknown70();
    virtual void SetAccelerationDecelerationMult();
    virtual void GetPathRequest();
    virtual BSPathingRequest* GetPathingRequest();   // slot 17

    char cData08[0x10 - 0x08];
    BSPointerHandle<Actor> hActor;   // 0x10
    STATE eState;                    // 0x14
};


// The polymorphic part of a path destination (slot 0 updates a location from an actor and a reference; name assumed).
class CombatPathDestination
{
public:
    virtual void UpdateLocation(Actor* apActor, TESObjectREFR* apRef, BGSWorldLocation& arLocation);   // slot 0
};

// src: PC_PDB_2019 (CombatPathDestinationLocation: the location it leads to, then its own data)
class CombatPathDestinationLocation
{
public:
    void SetupRequest(CombatPath* apPath) const;

    BGSWorldLocation Location;   // 0x00
    char cData18[0x20 - 0x18];
};

// src: PC_PDB_2019 (CombatPathDestinationRef, 56 bytes: CombatPathDestinationLocation base at 0x08, hRef 0x28,
// UpdateRefTimer 0x2c)
class CombatPathDestinationRef : public CombatPathDestination, public CombatPathDestinationLocation
{
public:
    void SetupRequest(CombatPath* apPath);

    BSPointerHandle<TESObjectREFR> hRef;       // 0x28
    char cUpdateRefTimer[0x38 - 0x2c];         // 0x2c
};

// Sets the path request up for the reference: updates the location from it and, when it is an actor, lets the path
// pass close to it.
// src: PC_PDB_2019 0x1411dd8d0
void CombatPathDestinationRef::SetupRequest(CombatPath* apPath)
{
    BSPathingRequest* pRequest = apPath->GetPathingRequest();
    if (apPath->eState == CombatPath::STATE_NONE)
    {
        ActorPtr spactor(apPath->hActor);
        NiPointer<TESObjectREFR> spref;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hRef, spref);
        if (spactor && spref)
        {
            UpdateLocation(spactor, spref, Location);
            TESObjectREFR* pRef = spref;
            Actor* pRefActor = pRef->cFormType == 0x41 ? static_cast<Actor*>(pRef) : 0;
            if (pRefActor)
                pRequest->SetActorAvoidanceParametersIgnoreOneActor(pRef->uiFormID);
        }
    }
    CombatPathDestinationLocation::SetupRequest(apPath);
}
}   // namespace ns_CombatPathDestinationRef_SetupRequest

// @f4 0x1411dda00  game/ai/combat/CombatPath.cpp:1480
namespace ns_CombatPathDestinationRef_Update {

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);   // src: PC_PDB_2019 0x14000ab60
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope;
// it is only made from a pointer that was found, so it drops the reference without a null test)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: reasoned name (looks a reference up by its handle; the pointer comes back holding one reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// The current AI time in seconds.
extern float AITimer_fTimer;

// src: PC_PDB_2019 (AITimer)
class AITimer
{
public:
    float fStart;               // 00
    float fTarget;              // 04
};


// src: PC_PDB_2019 (CombatObject, the base of CombatPath)
// src: reasoned name (its members are not needed here)
class CombatObject
{
public:
    virtual ~CombatObject();

    uint64_t unk08;             // 08
};

// src: PC_PDB_2019 (CombatPath; 0x40 bytes)
class CombatPath : public CombatObject
{
public:
    // src: reasoned name (the states of a path; only their values are used here)
    enum STATE
    {
        STATE_0,
        STATE_1,
        STATE_2,
        STATE_3,
        STATE_4,
        STATE_5,
        STATE_6,
        STATE_7,
        STATE_8,
        STATE_9
    };

    BSPointerHandle<Actor> hActor;          // 10
    STATE eState;                           // 14
    STATE eLastState;                       // 18
};

// src: PC_PDB_2019 (CombatPathDestination)
class CombatPathDestination
{
public:
    // src: reasoned name (the values: nothing changed, the destination is gone, the destination moved)
    enum UPDATE_RESULT
    {
        UPDATE_NONE = 0,
        UPDATE_INVALID = 1,
        UPDATE_CHANGED = 2
    };
};


// src: PC_PDB_2019 (CombatPathDestinationRef; 0x38 bytes, its CombatPathDestinationLocation base at 08)
class CombatPathDestinationRef : public CombatPathDestinationLocation
{
public:
    virtual ~CombatPathDestinationRef();
    // src: reasoned name (virtual slot 1: moves the destination to the reference; true when it changed)
    virtual bool UpdateDestination(CombatPath* apPath, TESObjectREFR* apRef);

    CombatPathDestination::UPDATE_RESULT Update(CombatPath* apPath);

    BSPointerHandle<TESObjectREFR> hRef;    // 28
    AITimer UpdateRefTimer;                 // 2c
};

// src: PC_PDB_2019 0x1411dda00
// Follows the destination reference while the path is in a state that allows it: a reference that is gone makes
// the destination invalid, and when the update timer has run out the destination is moved to the reference.
CombatPathDestination::UPDATE_RESULT CombatPathDestinationRef::Update(CombatPath* apPath)
{
    CombatPathDestination::UPDATE_RESULT eResult = CombatPathDestination::UPDATE_NONE;
    CombatPath::STATE eState = apPath->eState;
    // Only in states 2, 3 and 9 of the path.
    if (eState == CombatPath::STATE_2 || eState == CombatPath::STATE_3 || eState == CombatPath::STATE_9) {
        // Coming from state 1 or 7, only when the path is now in state 1, 3, 7 or 9.
        CombatPath::STATE eLastState = apPath->eLastState;
        if ((eLastState != CombatPath::STATE_1 && eLastState != CombatPath::STATE_7)
            || eState == CombatPath::STATE_1 || eState == CombatPath::STATE_3
            || eState == CombatPath::STATE_7 || eState == CombatPath::STATE_9) {
            // Look the reference up by its handle.
            // Q14: the lookup goes through an inline helper and the owning holder is made in the branch where the
            // reference was found; one owning holder handed straight to the lookup saves rbx on entry and gives
            // this, the path and the result other registers.
            NiPointer<TESObjectREFR> spfound(LookupRefByHandle(hRef));
            if (!spfound) {
                // The reference is gone.
                // Q14: the result is assigned and returned at the end; returning it here saves rbx on entry and
                // swaps the registers of this and the result.
                eResult = CombatPathDestination::UPDATE_INVALID;
            } else {
                BSScopedHandleRef<TESObjectREFR> spref(spfound);
                // When the update timer has run out, move the destination to the reference.
                if (AITimer_fTimer - UpdateRefTimer.fStart >= UpdateRefTimer.fTarget) {
                    if (UpdateDestination(apPath, spref))
                        eResult = CombatPathDestination::UPDATE_CHANGED;
                }
            }
        }
    }
    return eResult;
}
}   // namespace ns_CombatPathDestinationRef_Update

// @f4 0x1411ddc90  game/ai/combat/CombatPath.cpp:1514
namespace ns_CombatPathDestinationRef_UpdateRef {
class HandleManager;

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

    uint32_t uiHandle;   // name is a guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();   // name is a guess

    long uiRefCount;   // +0x08
};

// The low 10 bits of the count are references, the rest are handle data.
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3FF) == 0)
            DeleteSelf();
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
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

class TESForm
{
public:
    virtual ~TESForm();

    uint64_t uiUnknown8;    // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

class Actor : public TESObjectREFR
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
};

// Resolves a handle once; holds a reference and keeps the raw pointer for use.
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(BSPointerHandle<T> ahHandle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahHandle, spPointer);
        pPointer = spPointer;
    }
    operator T*() const { return pPointer; }
    T& operator*() const { return *pPointer; }

    NiPointer<T> spPointer;  // member names are guesses
    T* pPointer;
};

class NiPoint3
{
public:
    NiPoint3(const NiPoint3& arPoint) : x(arPoint.x), y(arPoint.y), z(arPoint.z) {}
    NiPoint3& operator=(const NiPoint3& arPoint)
    {
        x = arPoint.x;
        y = arPoint.y;
        z = arPoint.z;
        return *this;
    }

    float x, y, z;
};

extern const NiPoint3 NiPoint3_ZERO;   // NiPoint3::ZERO (guess)
extern float AITimer_fTimer;            // current time (guess)

class BGSWorldLocation
{
public:
    BGSWorldLocation() : Point(NiPoint3_ZERO), pSpace(0) {}

    float GetDistanceSquared(const BGSWorldLocation& arOther) const;

    NiPoint3 Point;
    TESForm* pSpace;
};

class AITimer
{
public:
    void Start(float afDuration)
    {
        fStartTime = AITimer_fTimer;
        fDuration = afDuration;
    }

    float fStartTime;   // name is a guess
    float fDuration;    // name is a guess
};

class CombatObject
{
public:
    uint64_t uiUnknown0;   // meaning unknown
    uint64_t uiUnknown8;   // meaning unknown
};

class CombatPath : public CombatObject
{
public:
    BSPointerHandle<Actor> hActor;   // +0x10
};

class CombatAIFormulas
{
public:
    static float CalcPathRefLocationUpdateTime(Actor* apActor, TESObjectREFR* apRef);
};

extern SettingT<GameSettingCollection> fCombatPathingRefLocationUpdateDistance;

class CombatPathDestinationLocation
{
public:
    BGSWorldLocation Location;   // name is a guess
    uint64_t uiUnknown18;        // meaning unknown
};

class CombatPathDestinationRef : public CombatPathDestinationLocation
{
protected:
    virtual void CalculateRefLocation(const Actor& arActor, TESObjectREFR& arRef, BGSWorldLocation& arLocation);
    virtual bool UpdateRef(CombatPath* apPath, TESObjectREFR& arRef);

public:
    BSPointerHandle<TESObjectREFR> hRef;   // +0x28
    AITimer UpdateRefTimer;                // +0x2C
};

// src: PC_PDB_2019 0x1411ddc90
bool CombatPathDestinationRef::UpdateRef(CombatPath* apPath, TESObjectREFR& arRef)
{
    bool bUpdated = false;
    CombatHandlePtr<Actor> spactor(apPath->hActor);
    if (spactor)
    {
        BGSWorldLocation targetWorldLoc;
        CalculateRefLocation(*spactor, arRef, targetWorldLoc);
        float fDistance = fCombatPathingRefLocationUpdateDistance.uValue.f;
        if (targetWorldLoc.GetDistanceSquared(Location) > fDistance * fDistance)
        {
            Location = targetWorldLoc;
            bUpdated = true;
        }
        UpdateRefTimer.Start(CombatAIFormulas::CalcPathRefLocationUpdateTime(spactor, &arRef));
    }
    return bUpdated;
}
}   // namespace ns_CombatPathDestinationRef_UpdateRef

// @f4 0x1411ddfb0  game/ai/combat/CombatPath.cpp:1596
namespace ns_CombatPathDestinationRefs_Update {

class NiPoint3
{
public:
    NiPoint3(const NiPoint3& arPt) : x(arPt.x), y(arPt.y), z(arPt.z) {}
    NiPoint3& operator=(const NiPoint3& arPt) { x = arPt.x; y = arPt.y; z = arPt.z; return *this; }
    float x, y, z;
};
class TESWorldSpace;
class BGSWorldLocation
{
public:
    NiPoint3 kLocation;
    TESWorldSpace* pWorldSpace;
};

class TESObjectREFR
{
public:
    BGSWorldLocation GetWorldLocation() const;
    char pad00[0x20];
    BSHandleRefObject kHandleRefObject; // +0x20
};

template <class T> class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { if (m_pObject) m_pObject->kHandleRefObject.DecRefCount(); }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

template <int A, int B> class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& arRhs) { uiHandle = arRhs.uiHandle; return *this; }
    unsigned int uiHandle;
};
template <class T, class H = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public H {};
template <class T, class M> class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

class CombatPath;
namespace CombatPathDestination { enum UPDATE_RESULT { kResult0 = 0 }; }

struct CombatPathDestinationRefEntry
{
    BSPointerHandle<TESObjectREFR> hRef;
    unsigned int uiData;
};

struct CombatPathData
{
    char pad000[0x198];
    unsigned int uiDestinationIndex; // +0x198
};

class CombatPath
{
public:
    virtual ~CombatPath();
    virtual void DeleteThis(); virtual void GetObjectType(); virtual void SaveGame(); virtual void LoadGame(); virtual void Update(); virtual void Queue(); virtual void Start();
    virtual void v40(); virtual void v48(); virtual void GetPathDistance(); virtual void CheckFinalPathSegment(); virtual void CalculatePathLocation(); virtual void v68(); virtual void v70(); virtual void SetAccelerationDecelerationMult();
    virtual void GetPathRequest();
    virtual CombatPathData* GetData(); // slot 17 (+0x88)
    char pad08[0x0c];
    unsigned int eState; // +0x14
};

class CombatPathDestinationRef
{
public:
    CombatPathDestination::UPDATE_RESULT Update(CombatPath* apPath);
    void* pVTable;
    BGSWorldLocation kLocation;            // +0x08
    unsigned int uiData;                   // +0x20
    unsigned int pad24;
    BSPointerHandle<TESObjectREFR> hRef;   // +0x28
};

class CombatPathDestinationRefs : public CombatPathDestinationRef
{
public:
    CombatPathDestination::UPDATE_RESULT Update(CombatPath* apPath);
    char pad30[0x08];
    CombatPathDestinationRefEntry* pRefs; // +0x38
};

CombatPathDestination::UPDATE_RESULT CombatPathDestinationRefs::Update(CombatPath* apPath)
{
    if (apPath->eState - 1 <= 3)
    {
        if (hRef.uiHandle == 0)
        {
            CombatPathData* pData = apPath->GetData();
            if (pData->uiDestinationIndex != 0xffffffff)
            {
                NiPointer<TESObjectREFR> spref;
                hRef = pRefs[pData->uiDestinationIndex].hRef;
                uiData = pRefs[pData->uiDestinationIndex].uiData;
                BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hRef, spref);
                kLocation = spref ? spref->GetWorldLocation() : kLocation;
            }
        }
    }
    return CombatPathDestinationRef::Update(apPath);
}
}   // namespace ns_CombatPathDestinationRefs_Update

// @f4 0x1411de0d0  game/ai/combat/CombatPath.cpp:1620
namespace ns_CombatPathDestinationRefs_SaveGame {
// src: reasoned name, an identifier and its serialized floating-point value.
struct ValueEntry {
    uint32_t identifier;
    float value;
};

// src: reasoned name, serialization state preceding the value array.
struct RecordState {
    void* type;
    void* owner;
    void* context;
    void* binding;
    void* properties;
    void* parent;
    uint64_t flags;
};

struct BGSSaveGameBuffer;

// src: reasoned name, record containing identifier/value pairs.
struct CombatPathDestinationRefs {
    void CombatPathDestinationRefs_SaveGame(BGSSaveGameBuffer* output);
    RecordState state;
    BSTArrayHeapAllocator values;
    BSTArrayBase valueCount;
};

// src: reasoned name, reference-counted ownership interface.
struct NiRefObject {
    virtual void Reserved();
    virtual void Release();
    long m_uiRefCount;
};

// src: reasoned name, resolved identifier object with shared ownership.
struct ResolvedValue {
    uint64_t identity;
    void* owner;
    void* context;
    void* metadata;
    NiRefObject reference;
};

struct BGSSaveGameBuffer;
extern void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer* output, uint32_t size);

// src: reasoned name, scoped ownership of a resolved value.
struct ValueOwner {
    explicit ValueOwner(ResolvedValue* value) : value(value) {}
    ~ValueOwner()
    {
        if (value) {
            NiRefObject* reference = &value->reference;
            if (((_InterlockedExchangeAdd(&reference->m_uiRefCount, -1) - 1) & 0x3ff) == 0)
                reference->Release();
        }
    }
    ResolvedValue* value;
};

// src: reasoned name, growable serialization buffer.
struct BGSSaveGameBuffer {
    void* type;
    unsigned char* data;
    uint32_t iBufferSize;
    uint32_t size;

    // src: reasoned name, appends a floating-point value.
    void WriteFloat(float value)
    {
        uint32_t newSize = size + sizeof(value);
        if (newSize > iBufferSize)
            BGSSaveGameBuffer_ExpandBuffer(this, newSize);
        *reinterpret_cast<float*>(data + size) = value;
        size = newSize;
    }
};

extern void CombatPathDestinationRef_SaveGame(CombatPathDestinationRefs* record, BGSSaveGameBuffer* output);
extern void BGSSaveGameBuffer_SaveVariableSizedValue(BGSSaveGameBuffer* output, uint32_t count);
extern void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(uint32_t* identifier, ResolvedValue** result);
extern void BGSSaveGameBuffer_SaveFormID_TESForm(BGSSaveGameBuffer* output, ResolvedValue* value, uint32_t flags);
extern void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer* output, uint32_t size);

// src: reasoned name, writes the record's resolved values and weights.
void CombatPathDestinationRefs::CombatPathDestinationRefs_SaveGame(BGSSaveGameBuffer* apSaveGameBuffer)
{
    CombatPathDestinationRefs* record = this;
    CombatPathDestinationRef_SaveGame(record, apSaveGameBuffer);
    BSTArrayHeapAllocator* values = &record->values;
    uint32_t count = values ? record->valueCount.size : 0;
    BGSSaveGameBuffer_SaveVariableSizedValue(apSaveGameBuffer, count);
    for (uint32_t index = 0; index < count; ++index) {
        ValueEntry* entries = static_cast<ValueEntry*>(values->data);
        uint32_t identifier = entries[index].identifier;
        ResolvedValue* resolved = 0;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&identifier, &resolved);
        {
            ValueOwner owned(resolved);
            BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, owned.value, 0);
        }
        apSaveGameBuffer->WriteFloat(entries[index].value);
    }
}
}   // namespace ns_CombatPathDestinationRefs_SaveGame

// @f4 0x1411ded10  game/ai/combat/CombatPath.cpp:1880
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_CombatPathManager_GetPath_BSPathingRequest {
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSCRC32
{
void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019 (BSAutoReadLock: LockForRead in the constructor, null-tested UnlockRead at the end)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

private:
    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 (BSIntrusiveRefCounted)
class BSIntrusiveRefCounted
{
public:
    long uiRefCount;   // 0x00
};

// src: PC_PDB_2019 (BSPathingRequest : BSIntrusiveRefCounted, polymorphic; only the count and the destructor are used here)
class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();
};

// src: PC_PDB_2019 (BSPathingSolution : BSIntrusiveRefCounted, 0xb0 bytes; only the count is used here)
class BSPathingSolution : public BSIntrusiveRefCounted
{
public:
    ~BSPathingSolution();
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
};

// src: map (BSTSmallArrayHeapAllocatorCore: the size word, high bit set while the local buffer is in use)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();   // 0x141b11be0

    unsigned int uiAllocSize;   // 0x00
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: the core, then the heap pointer or the local buffer)
template <int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* QBuffer() { return (uiAllocSize & 0x80000000) ? Buffer.cLocal : Buffer.pHeap; }

    union
    {
        void* pHeap;
        char cLocal[N];
    } Buffer;   // 0x08
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray() { Clear(); }
    void Clear(bool abFreeMemory = true)
    {
        if (Allocator::QBuffer())
        {
            DestructItems(0, size);
            if (abFreeMemory)
                Allocator::Deallocate();
            size = 0;
        }
    }

private:
    void DestructItems(unsigned int auiStart, unsigned int auiCount);
};


// The actor's pathing message queue: the count, then the messages (the layout its kept destructor 0x14000da30 shows).
class BSActorPathingMessageQueue : public BSIntrusiveRefCounted
{
public:
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    BSTArray<BSActorPathingMessage, BSTSmallArrayHeapAllocator<24> > MessagesA;   // 0x08 (src: reasoned name)
};

struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer<T, RefManager>: one pointer)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && _InterlockedDecrement(&pObject->uiRefCount) == 0)
            delete pObject;
    }
    const BSTSmartPointer& operator=(const BSTSmartPointer& arRHS)   // kept copy 0x14000d7d0 (BSPathingSolution)
    {
        if (arRHS.pPtr != pPtr)
        {
            T* pOld = pPtr;
            T* pNew = arRHS.pPtr;
            if (pNew)
                _InterlockedIncrement(&pNew->uiRefCount);
            pPtr = pNew;
            if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0)
                delete pOld;
        }
        return *this;
    }
    operator T*() const { return pPtr; }

    T* pPtr;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::EntryType Entry;

    unsigned int uiPad00;       // 0x00
    unsigned int uiCapacity;    // 0x04
    unsigned int uiFree;        // 0x08
    unsigned int uiGood;        // 0x0c
    Entry* pSentinel;           // 0x10
    void* pAllocatorPad;        // 0x18
    Entry* pEntries;            // 0x20
};

template <class Key, class Value>
struct BSTDefaultScatterTable
{
};

template <class Key, class Value, template <class, class> class Table>
struct BSTHashMapTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
};

// src: PC_PDB_2019 (BSTHashMapBase<Traits>: 8 bytes, then the scatter table)
template <class Traits>
class BSTHashMapBase
{
public:
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    typedef BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > Table;
    typedef typename Table::Entry Entry;

    // the verified one-exit lookup (as in the matched 0x14133c7c0)
    bool GetAt(const Key& akKey, Value& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)akKey, 0);
        Entry* pFound = 0;
        if (kTable.pEntries)
        {
            Entry* pEntry = &kTable.pEntries[uiHash & (kTable.uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->key == akKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != kTable.pSentinel);
            }
        }
        const bool bFound = pFound != 0;
        if (bFound)
            arValue = pFound->value;
        return bFound;
    }

    void* pPad00;
    Table kTable;   // 0x08
};

template <class Key, class Value, template <class, class> class Table>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<Key, Value, Table> >
{
};

class CombatPath;

// src: PC_PDB_2019 (CombatPathManager, 0x40 bytes: the singleton base, PathMap at 0x08, Lock at 0x38)
class CombatPathManager : public BSTSingletonSDM<CombatPathManager, BSTSingletonSDMOpStaticBuffer>
{
public:
    // src: PC_PDB_2019 (CombatPathManager::QueuedPathData)
    struct QueuedPathData
    {
        BSTSmartPointer<BSActorPathingMessageQueue> spQueue;
        BSTSmartPointer<BSPathingRequest> spRequest;
        BSTSmartPointer<BSPathingSolution> spPath;
    };

    bool GetPath(const CombatPath* apPath, BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest,
        BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& arspPath);

    BSTHashMap<const CombatPath*, QueuedPathData, BSTDefaultScatterTable> PathMap;   // 0x08
    BSReadWriteLock Lock;                                                           // 0x38
};

// src: PC_PDB_2019 0x1411ded10
bool CombatPathManager::GetPath(const CombatPath* apPath, BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest,
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& arspPath)
{
    bool bResult = false;
    QueuedPathData pathData;
    bool bFound;
    {
        BSAutoReadLock kLock(&Lock);
        bFound = PathMap.GetAt(apPath, pathData);
    }
    if (bFound)
    {
        arspRequest = pathData.spRequest;
        arspPath = pathData.spPath;
        bResult = arspPath != 0;
    }
    return bResult;
}
}   // namespace ns_CombatPathManager_GetPath_BSPathingRequest
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1411df190  game/ai/combat/CombatPath.cpp:1935
namespace ns_CombatPathManager_RemovePath {
// src: PC_PDB_2019 (BSReadWriteLock)
class BSReadWriteLock
{
public:
    __declspec(noalias) void LockForWrite() throw();
    void UnlockWrite();

    unsigned int uiWriterThread;
    long iLock;
};

// Holds a write lock for its scope.  src: PC_PDB_2019 (BSAutoWriteLock)
class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            pLock->UnlockWrite();
    }

    BSReadWriteLock* pLock;
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

class CombatPath;

// src: PC_PDB_2019 (BSTScatterTableDefaultHashPolicy: a key hashes to its CRC)
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(Key aKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(aKey), 0);
        return uiHash;
    }
};

// src: PC_PDB_2019 (BSTScatterTable kernel of CombatPathManager's queued paths: entries at 0x20 from the kernel)
struct QueuedPathTable
{
    struct AlwaysMatchFunctor
    {
    };

    bool BSTScatterTableKernel_ConditionalRemoveAt_CombatPath(void* apEntries, unsigned int auiHash, const CombatPath* const& arKey, AlwaysMatchFunctor& arFunctor);   // BSTScatterTableKernel<...>::ConditionalRemoveAt<AlwaysMatchFunctor>

    // Removes the key's entry.
    bool Remove(const CombatPath* const& arKey)
    {
        AlwaysMatchFunctor kMatch;
        return BSTScatterTableKernel_ConditionalRemoveAt_CombatPath(pEntries, BSTScatterTableDefaultHashPolicy<const CombatPath*>()(arKey), arKey, kMatch);
    }

    char cData00[0x20];
    void* pEntries;   // 0x20
};

// src: PC_PDB_2019 (CombatPathManager: the queued paths at 0x10, its lock at 0x38)
class CombatPathManager
{
public:
    void RemovePath(const CombatPath* apPath);

    char cData00[0x10];
    QueuedPathTable kQueuedPaths;   // 0x10
    BSReadWriteLock kLock;          // 0x38
};

// Removes the path from the queue.
// src: PC_PDB_2019 0x1411df190
void CombatPathManager::RemovePath(const CombatPath* apPath)
{
    BSAutoWriteLock kAutoLock(&kLock);
    kQueuedPaths.Remove(apPath);
}
}   // namespace ns_CombatPathManager_RemovePath

// @f4 0x1411df560  game/ai/combat/CombatPath.cpp:1975
namespace ns_CombatAnimatedPath_GetPathDestination_BSPathingLocation {

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};


// src: PC_PDB_2019 (NiPointer<Actor>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023740
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>: the looked-up object at 00, a plain pointer to it at 08)
template <class T>
class CombatHandlePtrProxy
{
public:
    // src: reasoned name (looks the object up by a copy of its handle; the pointer comes back holding one reference)
    // Q14: only the looked-up pointer is filled in; also setting pObject compiles to one store more (the plain
    // pointer is written to the stack and never read).
    explicit CombatHandlePtrProxy(BSPointerHandle<T> ahHandle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahHandle, spObject);
    }

    NiPointer<T> spObject;              // 00
    T* pObject;                         // 08
};

// src: PC_PDB_2019 (BSPathingLocation, 0x30 bytes)
class BSPathingLocation
{
public:
    // src: PC_PDB_2019 0x142488da0
    BSPathingLocation();
    // src: PC_PDB_2019 0x142489110
    BSPathingLocation(const NiPoint3& akLocation, const BSPathingLocation& akOther);
    // src: PC_PDB_2019 0x1424891c0
    ~BSPathingLocation();
    // src: PC_PDB_2019 0x1424891f0
    BSPathingLocation& operator=(const BSPathingLocation& akOther);

    NiPoint3 Location;              // 00
    const BSNavmeshInfo* pNavMesh;           // 10
    const void* pNavMeshes;         // 18
    BSPathingCell* spCell;                   // 20
    unsigned short usTriangle;      // 28
    unsigned char uiFlags;          // 2a
    unsigned char uiClientData;     // 2b
};

// src: PC_PDB_2019 (Pathing)
class Pathing
{
public:
    // src: PC_PDB_2019 0x140768570
    BSPathingLocation MakePathingLocation(const Actor* apActor);
};

// src: PC_PDB_2019 (Pathing::pinstanceS)
extern Pathing* BSTSingletonSDMBase_pinstanceS_Pathing;

// src: PC_PDB_2019 (CombatObject; the object base of the combat AI, 0x10 bytes)
class CombatObject
{
public:
    virtual ~CombatObject();

    uint32_t uiRefCount;        // 08
};

// src: PC_PDB_2019 (CombatPath; 0x40 bytes)
// src: reasoned layout (the state words after the handle; the members from 20 on are not used here)
class CombatPath : public CombatObject
{
public:
    BSPointerHandle<Actor> hActor;  // 10
    uint32_t eState;                // 14
    uint32_t eLastState;            // 18
    uint32_t eSpeed;                // 1c
    uint64_t unk20;                 // 20
    uint64_t unk28;                 // 28
    uint64_t spPathController_m_pObject;                 // 30
    uint64_t unk38;                 // 38
};

// src: PC_PDB_2019 (CombatAnimatedPath, 0x50 bytes)
class CombatAnimatedPath : public CombatPath
{
public:
    virtual bool GetPathDestination(BSPathingLocation& arDestination) const;

    NiPoint3 Destination;           // 40
};

// src: PC_PDB_2019 0x1411df560
bool CombatAnimatedPath::GetPathDestination(BSPathingLocation& arDestination) const
{
    // Look up the actor that follows the path.
    CombatHandlePtrProxy<Actor> actor(hActor);
    // Q14: the looked-up reference is handed to a separate owning holder; with one 8-byte holder alone the pointer
    // is kept in a parameter home slot instead of the frame (the stack layout differs).
    BSScopedHandleRef<Actor> spactor(actor.spObject);
    // Q14: the actor is read into a plain pointer once; testing and passing spactor itself compiles with the
    // pointer and the temporaries' bookkeeping in swapped saved registers (five bytes longer).
    Actor* pActor = spactor;
    // The destination is the path's end point resolved against the actor's pathing location; without an actor
    // it is an empty location.
    arDestination = pActor ? BSPathingLocation(Destination, BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(pActor))
                           : BSPathingLocation();
    // The destination is valid only when the actor was found.
    return pActor != 0;
}
}   // namespace ns_CombatAnimatedPath_GetPathDestination_BSPathingLocation

// @f4 0x1411dfdf0  bscore/BSTArray.inl:653
namespace ns_BSTArray_Add_CombatPathingLocationWeightedGoal {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};


// A position on the navmesh.  src: PC_PDB_2019 (BSPathingLocation, 48 bytes), f4decomp_symbols.json (constructors)
class BSPathingLocation {
public:
    BSPathingLocation(const BSPathingLocation& aRhs);
    ~BSPathingLocation();

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const void* pNavMeshes;
    BSPathingCell* spCell;
    uint16_t usTriangle;
    uint8_t uiFlags;
};

// A location to path to, with a radius.  src: PC_PDB_2019 (CombatPathingLocationGoal, 56 bytes)
class CombatPathingLocationGoal {
public:
    CombatPathingLocationGoal(const BSPathingLocation& aLocation, float afRadius) : Location(aLocation), fRadius(afRadius) {}

    BSPathingLocation Location;
    float fRadius;
};

// A goal with a cost.  src: PC_PDB_2019 (CombatPathingLocationWeightedGoal, 64 bytes)
class CombatPathingLocationWeightedGoal : public CombatPathingLocationGoal {
public:
    CombatPathingLocationWeightedGoal(const BSPathingLocation& aLocation, float afRadius, float afCost)
        : CombatPathingLocationGoal(aLocation, afRadius), fCost(afCost)
    {
    }

    float fCost;
};

// A BSTArray<CombatPathingLocationWeightedGoal>.  src: PC_PDB_2019 0x1411dfdf0
class Unknown_Array {
public:
    // Constructs a goal at the end; returns its index, -1 when the array cannot grow.
    // src: PC_PDB_2019 0x1411dfdf0 (Add)
    uint32_t BSTArray_Add_CombatPathingLocationWeightedGoal(BSPathingLocation aP0, float aP1, float aP2);

    static void Construct(CombatPathingLocationWeightedGoal* apItem, BSPathingLocation aP0, float aP1, float aP2)
    {
        new (apItem) CombatPathingLocationWeightedGoal(aP0, aP1, aP2);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t Unknown_Array::BSTArray_Add_CombatPathingLocationWeightedGoal(BSPathingLocation aP0, float aP1, float aP2)
{
    Unknown_Functor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.allocator = &allocator;
    uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(CombatPathingLocationWeightedGoal));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != 0xffffffff) {
        Construct(static_cast<CombatPathingLocationWeightedGoal*>(allocator.data) + index, aP0, aP1, aP2);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_CombatPathingLocationWeightedGoal

// @f4 0x1411e0240  game/ai/combat/CombatEvent.inl:140
// Takes the spin lock, spinning with the given pause count.
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);
// Computes the hash of a 32-bit key.
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
// Forwards the request to the stored object.
bool IsInArray_CombatDelegateBase(void* object, void* argument);

extern uint32_t CombatEventT_CombatPathStateChangeEvent_uiEventID;

// Holds a spin lock for the lifetime of a scope.
struct ScopedSpinLock {
    ScopedSpinLock(BSSpinLock* lock) : lock(lock)
    {
        BSSpinLock_Lock(lock, 0);
    }
    ~ScopedSpinLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }

    BSSpinLock* lock;
};

// One bucket of the hash table: key, value and the next entry of the chain.
struct HashEntry {
    uint32_t key;
    void* value;
    HashEntry* next;
};

// A hash table keyed by a 32-bit value, guarded by a spin lock.
struct LockedHashTable {
    uint64_t header;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    HashEntry* endOfChain;
    uint64_t unk20;
    HashEntry* entries;
    BSSpinLock lock;

    bool GetAt(uint32_t key, void*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, key, 0);
        HashEntry* result = 0;
        if (entries) {
            HashEntry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != endOfChain);
            }
        }
        bool found = result != 0;
        if (found) {
            value = result->value;
        }
        return found;
    }
};

bool CombatEventSource_IsRegistered_CombatPathStateChangeEvent(LockedHashTable* table, void* argument)
{
    ScopedSpinLock guard(&table->lock);
    uint32_t key = CombatEventT_CombatPathStateChangeEvent_uiEventID;
    bool result = false;
    void* value;
    if (table->GetAt(key, value)) {
        result = IsInArray_CombatDelegateBase(value, argument);
    }
    return result;
}

// @f4 0x1411e1d30  game/ai/combat/CombatPath.inl:185
namespace ns_CombatPathRequest_CombatPathingRequestAdapter_LoadGame {

struct CombatPathingRequest;

struct RefCountedVtable
{
    void* (*destroy)(CombatPathingRequest* object, uint32_t flags);
};

struct CombatPathingRequest
{
    const RefCountedVtable* vtable;
    uint32_t uiRefCount;
    uint32_t field_0c;
};

struct RefPtr
{
    CombatPathingRequest* object;

    RefPtr() : object(0) {}
    RefPtr(const RefPtr& other) : object(other.object)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->uiRefCount));
        }
    }
    RefPtr& operator=(const RefPtr& other)
    {
        RefPtr copy(other);
        CombatPathingRequest* previous = object;
        if (previous != copy.object) {
            object = copy.object;
            copy.object = previous;
        }
        return *this;
    }
    ~RefPtr() { Release(object); }

    static void Release(CombatPathingRequest* target)
    {
        if (target && _InterlockedDecrement(reinterpret_cast<long*>(&target->uiRefCount)) == 0) {
            target->vtable->destroy(target, 1);
        }
    }
};

struct Source;

struct SourceVtable
{
    void* reserved[13];
    void (*fetch)(Source* source, RefPtr* result);
};

struct Source
{
    const SourceVtable* vtable;
    uint8_t field_08[8];
};

extern void PathingStreamLoadGame_ctor(Source* source);
extern void PathingStreamLoadGame_dtor(Source* source);

struct SourceScope
{
    Source source;
    SourceScope() { PathingStreamLoadGame_ctor(&source); }
    ~SourceScope() { PathingStreamLoadGame_dtor(&source); }
};

// Fetches a reference-counted object from a temporary source and stores it in a smart pointer.
void CombatPathRequest_CombatPathingRequestAdapter_LoadGame(RefPtr* destination)
{
    SourceScope stream;
    RefPtr fetched;
    stream.source.vtable->fetch(&stream.source, &fetched);
    *destination = fetched;
}

}   // namespace ns_CombatPathRequest_CombatPathingRequestAdapter_LoadGame

// @f4 0x1411e1dd0  game/ai/combat/CombatPath.inl:185
namespace ns_CombatPathRequest_CombatPathingRequestMultiGoal_LoadGame {

struct CombatPathingRequest;

struct RefCountedVtable
{
    void* (*destroy)(CombatPathingRequest* object, uint32_t flags);
};

struct CombatPathingRequest
{
    const RefCountedVtable* vtable;
    uint32_t uiRefCount;
    uint32_t field_0c;
};

struct RefPtr
{
    CombatPathingRequest* object;

    RefPtr() : object(0) {}
    RefPtr(const RefPtr& other) : object(other.object)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->uiRefCount));
        }
    }
    RefPtr& operator=(const RefPtr& other)
    {
        RefPtr copy(other);
        CombatPathingRequest* previous = object;
        if (previous != copy.object) {
            object = copy.object;
            copy.object = previous;
        }
        return *this;
    }
    ~RefPtr() { Release(object); }

    static void Release(CombatPathingRequest* target)
    {
        if (target && _InterlockedDecrement(reinterpret_cast<long*>(&target->uiRefCount)) == 0) {
            target->vtable->destroy(target, 1);
        }
    }
};

struct Source;

struct SourceVtable
{
    void* reserved[13];
    void (*fetch)(Source* source, RefPtr* result);
};

struct Source
{
    const SourceVtable* vtable;
    uint8_t field_08[8];
};

extern void PathingStreamLoadGame_ctor(Source* source);
extern void PathingStreamLoadGame_dtor(Source* source);

struct SourceScope
{
    Source source;
    SourceScope() { PathingStreamLoadGame_ctor(&source); }
    ~SourceScope() { PathingStreamLoadGame_dtor(&source); }
};

// Fetches a reference-counted object from a temporary source and stores it in a smart pointer.
void CombatPathRequest_CombatPathingRequestMultiGoal_LoadGame(RefPtr* destination)
{
    SourceScope stream;
    RefPtr fetched;
    stream.source.vtable->fetch(&stream.source, &fetched);
    *destination = fetched;
}

}   // namespace ns_CombatPathRequest_CombatPathingRequestMultiGoal_LoadGame

// @f4 0x1411e2660  game/ai/combat/CombatPath.inl:95
namespace ns_CombatPathRequest_CombatPathingRequestStandard_Start {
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

    BSUntypedPointerHandle() : uiHandle(0) {}
    uint32_t uiHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long m_uiRefCount;
};


template <class T>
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
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
private:
    T* m_pObject;
};

struct BSIntrusiveRefCounted
{
    long uiRefCount;
};

class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();
};
class CombatPathingRequest : public BSPathingRequest {};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U, Policy>& aOther) : pPtr(aOther.pPtr)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->uiRefCount);
    }
    ~BSTSmartPointer()
    {
        Release(pPtr);
    }
    static void Release(T* apObject)
    {
        if (apObject && _InterlockedDecrement(&apObject->uiRefCount) == 0)
            delete apObject;
    }
    T* pPtr;
};

class TESFile;
struct TESFileContainer { TESFile** pFiles; };
class TESForm
{
public:
    virtual ~TESForm();
    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR
{
public:
    bool SetPathfindingGoal(const BSTSmartPointer<BSPathingRequest>& aRequest);
};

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


template<class T>
class CombatHandlePtr
{
public:
    explicit CombatHandlePtr(BSPointerHandle<T> handle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, spObject);
        pObject = spObject;
    }
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }
private:
    // Member names inferred from the handle lookup and retained reference.
    NiPointer<T> spObject;
    T* pObject;
};
class CombatObject : public NiRefObject {};

class CombatPath : public CombatObject
{
public:
    BSPointerHandle<Actor> hActor;
};

class CombatPathingRequestStandard;

template <class T>
class CombatPathRequest
{
public:
    bool Start(CombatPath* apPath);
    BSTSmartPointer<CombatPathingRequest> spRequest;
};

// src: PC_PDB_2019 0x1411e2660
template <>
bool CombatPathRequest<CombatPathingRequestStandard>::Start(CombatPath* apPath)
{
    bool bSuccess = true;
    CombatHandlePtr<Actor> spactor(apPath->hActor);
    if (!spactor || !spactor->SetPathfindingGoal(spRequest))
        bSuccess = false;
    return bSuccess;
}
}   // namespace ns_CombatPathRequest_CombatPathingRequestStandard_Start
