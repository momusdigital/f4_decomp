// Functions of game/ai/combat/CombatBehaviorMisc in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIREFOBJECTDECREF_SPECIAL_MEMBERS
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <math.h>
#include "NiPoint3.h"
#include <float.h>
#include "Actor.h"
#include "AITimer.h"
#include "BSTArray_inst.h"
#include "BSPathingLocation.h"
#include "MemoryManager.h"
#include "BSIntrusiveRefCounted.h"
#include "NiPointer.h"
#include "shared/BSTHashMapTraits.h"
#include "shared/BSTScatterTableTraits.h"
#include "shared/CombatBehaviorAction.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "shared/CombatState.h"
#include "shared/CombatInventory.h"
#include "shared/CombatBehaviorEventSink.h"
#include "BSFixedString.h"
#include "shared/BGSSaveGameBuffer.h"
#include "types/BSPathingNode.h"
#include "types/CombatAreaChangedEvent.h"

// @f4 0x14116d280  game/ai/combat/CombatBehaviorMisc.cpp:143
namespace ns_CombatBehaviorFaceAngle_Update {
class HandleManager;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();  // name guess

    unsigned int uiRefCount;  // +08
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement((long*)&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&uiRefCount) & 0x3FF) == 0)
            DeleteSelf();
    }
};

class TESFileArray;
struct TESFileContainer { const TESFileArray* pSourceFiles; };  // member name inferred

// Only the members this function needs. No virtual function of TESForm is called here.
class TESForm
{
public:
    virtual ~TESForm();

    TESFileContainer SourceFiles;     // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short sInGameFormFlags; // +18
    unsigned char cFormType;          // +1A
};

class TESObjectCELL;

class NiPoint3
{
public:
    float x;  // +00
    float y;  // +04
    float z;  // +08

    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}

};

__declspec(align(16)) class NiPoint3A : public NiPoint3
{
public:
    NiPoint3A(float fX, float fY, float fZ) : NiPoint3(fX, fY, fZ) {}

};

struct OBJ_REFR
{
    NiPoint3A angle;     // +00 name guess
    NiPoint3A location;  // +10 name guess
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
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
    TESObjectCELL* pParentCell;  // +B8
    OBJ_REFR data;               // +C0
};

class Actor : public TESObjectREFR
{
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;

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

    BSUntypedPointerHandle() : iHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& ahHandle) : iHandle(ahHandle.iHandle) {}

    unsigned int iHandle;  // guess
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    unsigned int iBits;          // +00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps one out-of-line copy of it.
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        unsigned int iHandle = ahHandle.iHandle;
        if (iHandle)
        {
            unsigned int uiIndex = iHandle & Handle::INDEX_MASK;
            unsigned int uiAge = iHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.iBits & Handle::IN_USE_BIT) || (rEntry.iBits & Handle::AGE_MASK) != uiAge
                || (arspObject->uiRefCount >> 11) != uiIndex)
                arspObject = 0;
        }
        else
        {
            arspObject = 0;
        }
        return arspObject != 0;
    }
};

extern const BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;  // a null actor handle

// A cached pointer, or the handle to look it up by when there is no cached pointer.
// The class names are from the symbols; the member names are guesses.
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy() : pPointer(0) {}
    CombatHandlePtrProxy(T* apPointer, BSPointerHandle<T> ahHandle) : pPointer(apPointer), hHandle(apPointer ? BSUntypedPointerHandle_21_5_hNull : ahHandle) {}

    T* pPointer;                 // +00
    BSPointerHandle<T> hHandle;  // +08
};

// Holds the object of a CombatHandlePtrProxy alive while it is used (layout from Add<CombatHandlePtr> at
// 0x1410332f0; the member names are guesses).
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hHandle.iHandle)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hHandle, spPointer);
            pPointer = spPointer;
        }
        else
        {
            pPointer = arProxy.pPointer;
        }
    }

    NiPointer<T> spPointer;  // +00
    T* pPointer;             // +08
};

class CombatBehaviorController;
class CombatGroup;

class CombatBlackboard;
class TESCombatStyle;

class CombatController
{
public:
    enum COMBAT_STANCE : int {};

    uint64_t uiUnknown00;  // CombatEventSource base, meaning unknown
    uint64_t uiUnknown08;  // CombatEventSource base, meaning unknown
    uint64_t uiUnknown10;  // CombatEventSource base, meaning unknown
    uint64_t uiUnknown18;  // CombatEventSource base, meaning unknown
    uint64_t uiUnknown20;  // CombatEventSource base, meaning unknown
    uint64_t uiUnknown28;  // CombatEventSource base, meaning unknown
    uint64_t uiUnknown30;  // CombatEventSource base, meaning unknown
    uint64_t uiUnknown38;  // CombatEventSource base, meaning unknown
    CombatGroup* pCombatGroup;                     // +0x40
    CombatState* pCombatState;                     // +0x48
    CombatInventory* pCombatInventory;             // +0x50
    CombatBlackboard* pCombatBlackboard;           // +0x58
    CombatBehaviorController* pBehaviorController; // +0x60
    BSPointerHandle<Actor> hAttacker;              // +0x68
    BSPointerHandle<Actor> hTarget;                // +0x6C
    BSPointerHandle<Actor> hLastTarget;            // +0x70
    COMBAT_STANCE eCurrentStance;                  // +0x74
    COMBAT_STANCE eDesiredStance;                  // +0x78
    TESCombatStyle* pCurrentCombatStyle;           // +0x80
    uint64_t uiUnknown88;  // not used here
    uint64_t uiUnknown90;  // not used here
    uint64_t uiUnknown98;  // not used here
    uint64_t uiUnknownA0;  // not used here
    uint64_t uiUnknownA8;  // not used here
    uint64_t uiUnknownB0;  // not used here
    uint64_t uiUnknownB8;  // not used here
    uint64_t uiUnknownC0;  // not used here
    uint64_t uiUnknownC8;  // not used here
    uint64_t uiUnknownD0;  // not used here
    uint64_t uiUnknownD8;  // not used here
    uint64_t uiUnknownE0;  // not used here
    uint64_t uiUnknownE8;  // not used here
    uint64_t uiUnknownF0;  // not used here
    uint64_t uiUnknownF8;  // not used here
    uint64_t uiUnknown100;  // not used here
    uint64_t uiUnknown108;  // not used here
    uint64_t uiUnknown110;  // not used here
    uint64_t uiUnknown118;  // not used here
    uint64_t uiUnknown120;  // not used here
    uint64_t uiUnknown128;  // not used here
    uint64_t uiUnknown130;  // not used here
    uint64_t uiUnknown138;  // not used here
    uint64_t uiUnknown140;  // not used here
    uint64_t uiUnknown148;  // not used here
    uint64_t uiUnknown150;  // not used here
    uint64_t uiUnknown158;  // not used here
    uint64_t uiUnknown160;  // not used here
    uint64_t uiUnknown168;  // not used here
    uint64_t uiUnknown170;  // not used here
    NiPointer<Actor> spCachedAttacker;  // +0x178

    CombatHandlePtrProxy<Actor> GetAttacker() const { return CombatHandlePtrProxy<Actor>(spCachedAttacker, hAttacker); }
};

class CombatBehaviorController
{
public:
    uint64_t uiUnknown00;  // not used here
    uint64_t uiUnknown08;  // not used here
    uint64_t uiUnknown10;  // not used here
    uint64_t uiUnknown18;  // not used here
    uint64_t uiUnknown20;  // not used here
    uint64_t uiUnknown28;  // not used here
    uint64_t uiUnknown30;  // not used here
    uint64_t uiUnknown38;  // not used here
    uint64_t uiUnknown40;  // not used here
    uint64_t uiUnknown48;  // not used here
    uint64_t uiUnknown50;  // not used here
    uint64_t uiUnknown58;  // not used here
    uint64_t uiUnknown60;  // not used here
    CombatController* pCombatController;  // +0x68
};

class CombatBehaviorThread
{
public:
    uint64_t uiUnknown00;  // not used here
    uint64_t uiUnknown08;  // not used here
    uint64_t uiUnknown10;  // not used here
    uint64_t uiUnknown18;  // not used here
    uint64_t uiUnknown20;  // not used here
    uint64_t uiUnknown28;  // not used here
    uint64_t uiUnknown30;  // not used here
    uint64_t uiUnknown38;  // not used here
    uint64_t uiUnknown40;  // not used here
    uint64_t uiUnknown48;  // not used here
    uint64_t uiUnknown50;  // not used here
    uint64_t uiUnknown58;  // not used here
    uint64_t uiUnknown60;  // not used here
    uint64_t uiUnknown68;  // not used here
    uint64_t uiUnknown70;  // not used here
    uint64_t uiUnknown78;  // not used here
    uint64_t uiUnknown80;  // not used here
    uint64_t uiUnknown88;  // not used here
    uint64_t uiUnknown90;  // not used here
    uint64_t uiUnknown98;  // not used here
    uint64_t uiUnknownA0;  // not used here
    uint64_t uiUnknownA8;  // not used here
    uint64_t uiUnknownB0;  // not used here
    uint64_t uiUnknownB8;  // not used here
    uint64_t uiUnknownC0;  // not used here
    uint64_t uiUnknownC8;  // not used here
    uint64_t uiUnknownD0;  // not used here
    uint64_t uiUnknownD8;  // not used here
    uint64_t uiUnknownE0;  // not used here
    uint64_t uiUnknownE8;  // not used here
    uint64_t uiUnknownF0;  // not used here
    uint64_t uiUnknownF8;  // not used here
    uint64_t uiUnknown100;  // not used here
    uint64_t uiUnknown108;  // not used here
    uint64_t uiUnknown110;  // not used here
    uint64_t uiUnknown118;  // not used here
    uint64_t uiUnknown120;  // not used here
    uint64_t uiUnknown128;  // not used here
    uint64_t uiUnknown130;  // not used here
    uint64_t uiUnknown138;  // not used here
    uint64_t uiUnknown140;  // not used here
    uint64_t uiUnknown148;  // not used here
    uint64_t uiUnknown150;  // not used here
    CombatBehaviorController* pController;  // +0x158
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;  // the thread's current behavior tree data

class CombatAimController
{
public:
    void SetAim(const NiPoint3& arAimLocation);
};

class CombatBehaviorFaceAngle : public CombatBehaviorAction
{
public:
    void Update();

    NiPointer<CombatAimController> spAimController;  // +00
    float fAngle;                                    // +08
};

// src: PC_PDB_2019 0x14116d280
void CombatBehaviorFaceAngle::Update()
{
    NiPoint3 kOffset(sinf(fAngle), cosf(fAngle), 0.0f);
    kOffset.x *= 256.0f;
    kOffset.y *= 256.0f;
    CombatHandlePtr<Actor> spattacker(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetAttacker());
    const NiPoint3A& rLocation = spattacker.pPointer->data.location;
    NiPoint3A kAimLocation(rLocation.x + kOffset.x, rLocation.y + kOffset.y, rLocation.z + kOffset.z);
    spAimController->SetAim(kAimLocation);
}
}   // namespace ns_CombatBehaviorFaceAngle_Update

// @f4 0x14116da00  game/ai/combat/CombatBehaviorMisc.cpp:314
#pragma push_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma push_macro("NIREFOBJECTDECREF_SPECIAL_MEMBERS")
namespace ns_CombatBehaviorCheckUnreachableTarget_Update {
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define NIREFOBJECTDECREF_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

class CombatBehaviorController;
class CombatGroup;

template <class T, template<class> class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
  T *pPtr;
  BSTSmartPointer() : pPtr(0) {}
  ~BSTSmartPointer() {
    T *p = pPtr;
    if (p && p->DecRef() == 0)
      p->DeleteThis();
  }
  T *operator->() const { return pPtr; }
  operator T *() const { return pPtr; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
struct HandleEntry {
  unsigned int iHandleEntryBits;
  NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Both static handle lookups take the handle and output reference directly.
// @f4-second-body 0x140023740
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(
    ActorHandle &aHandle, NiPointer<Actor> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    BSHandleRefObject *object = rEntry.spPointer;
    spSmartPointerOut = static_cast<Actor *>(object);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (static_cast<unsigned int>(spSmartPointerOut->m_uiRefCount) >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut != 0;
}
// @f4-second-body 0x140023870
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(
    const ActorHandle &aHandle, NiPointer<Actor> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    BSHandleRefObject *object = rEntry.spPointer;
    spSmartPointerOut = static_cast<Actor *>(object);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (static_cast<unsigned int>(spSmartPointerOut->m_uiRefCount) >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut != 0;
}
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
extern ActorHandle hPlayer_2;
// Q14: explicit copy ctor preserves frame size (our stand-in types for CombatHandlePtrProxy/CombatHandlePtr: ActorKey, ActorSource, ActorRef).
struct ActorKey : ActorHandle {
  ActorKey(const ActorKey &source) { iBits = source.iBits; }
  ActorKey(const ActorHandle &source) { iBits = source.iBits; }
};
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, ActorKey h) : direct(ptr) {
    handle.iBits = (ptr ? BSUntypedPointerHandle_21_5_hNull : h).iBits;
  }
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  explicit ActorRef(const ActorHandle &handle) {
    ActorHandle aHandle = handle;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(aHandle, held);
    actor = held;
  }
  operator Actor *() const { return actor; }
  Actor &operator*() const { return *actor; }
  explicit ActorRef(const ActorSource &source) {
    if (source.handle.iBits) {
      BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(source.handle, held);
      actor = held;
    } else {
      actor = source.direct;
    }
  }
};
class TESForm;
class BGSWorldLocation {
public:
  NiPoint3 Point;
  TESForm* pSpace;
  BGSWorldLocation() {}
  BGSWorldLocation(const BSPathingLocation &arLocation);
};
extern float Actor_GetHeight(const Actor *self);
extern float Actor_GetRadius(const Actor *self);
// The member takes the caller's result buffer after the object pointer.
extern BGSWorldLocation *TESObjectREFR_GetWorldLocation(const TESObjectREFR *self, BGSWorldLocation *result);
// Q14: movement interface view; slot 16 returns a float while the shared header declares it void (our names: MovementMethods, ActorEyeView).
struct MovementMethods {
  void *other[16];
  float (*GetEyeOffset)(ActorState *);
};
struct ActorEyeView : TESObjectREFR, MagicTarget {
  ActorState movement;
};
static inline float GetEyeOffset(Actor &actor) {
  ActorState &state = reinterpret_cast<ActorEyeView &>(actor).movement;
  return (*reinterpret_cast<MovementMethods **>(&state))->GetEyeOffset(&state);
}

// The path end is a local copy with its own cleanup.
extern void BSPathingLocation_ctor_2(BSPathingLocation *self, const BSPathingLocation &source);
extern void BSPathingLocation_dtor(BSPathingLocation *self);
extern bool BSPathingLocation_ResolveNavMeshLocation(BSPathingLocation *self);
struct ScopedLocation : BSPathingLocation {
  explicit ScopedLocation(const BSPathingLocation &source) { BSPathingLocation_ctor_2(this, source); }
  ~ScopedLocation() { BSPathingLocation_dtor(this); }
};


class BSPathingRequest : public BSIntrusiveRefCounted {
public:
  virtual ~BSPathingRequest();
  char requestData[0x48 - 0xc];
  struct {
    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;
    BSPathingLocation Location;
    float fZDelta;
    float fGoalRadius;
    float fNormalizedSpeedAtGoal;
  } Goal;
  char restrictionsAndSearch[0xc0 - 0x98];
  struct {
    float fRadius;
    float fHeight;
    float fFloatHeight;
    class BSPathingLockData *spLockData;
    unsigned int uiData;
    unsigned char ucTraversalFlags;
  } ActorAttributes;
  void DeleteThis() { delete this; }
};
class BSPathingSolution;
extern void BSPathingSolution_dtor(BSPathingSolution *self);
class BSPathingSolution : public BSIntrusiveRefCounted {
public:
  char solutionData[0x90 - 4];
  BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes;
  const BSPathingLocation *GetLastLocation() const {
    if (CurrentPathingNodes.size == 0)
      return 0;
    return &static_cast<BSPathingNode *>(CurrentPathingNodes.data)[CurrentPathingNodes.size - 1].Location;
  }
  void DeleteThis() {
    BSPathingSolution_dtor(this);
    MemoryManager::Instance().Deallocate(this, false);
  }
};
class CombatPath : public NiRefObject {
public:
  virtual void GetObjectType();
  virtual void SaveGame();
  virtual void LoadGame();
  virtual void Update();
  virtual void Start();
  virtual void Reserved7();
  virtual void Reserved8();
  virtual void Reserved9();
  virtual void GetPathDistance();
  virtual void CheckFinalPathSegment();
  virtual void CalculatePathLocation();
  virtual void Reserved13();
  virtual void Reserved14();
  virtual void SetAccelerationDecelerationMult();
  virtual void GetPathRequest();
  virtual BSPathingRequest *GetPathingRequest();
  int ePathType;
  int eResult;
  int eState;
};
class CombatPathManager {
public:
  bool GetPath(const CombatPath *apPath, BSTSmartPointer<BSPathingRequest> &arspRequest,
               BSTSmartPointer<BSPathingSolution> &arspPath);
};
extern CombatPathManager *BSTSingletonSDMBase_pinstanceS_CombatPathManager;
// Q14: converting constructor reproduces the game's path-flag temporary store before CreatePath (our name: CombatPathFlag).
struct CombatPathFlag {
  __int64 iFlags;
  explicit CombatPathFlag(__int64 bits) : iFlags(bits) {}
};
template <class T> class CombatFlagsT {
public:
  T Flags;
  template <class F> CombatFlagsT(const F &flags) : Flags(flags.iFlags) {}
};
class CombatPathUtilities {
public:
  static CombatPath *CreatePath(Actor *apActor, Actor *apTarget, float afRadius, CombatFlagsT<__int64> aParameters);
};
class CombatUtilities {
public:
  static float CalculatePathingDistanceSquared(const NiPoint3 &arLocation1, const NiPoint3 &arLocation2,
                                               float afLocationHeight1, float afLocationHeight2);
  static bool CalculateMovementLOS(Actor &arActor, const TESObjectREFR &arTargetRef, const NiPoint3 &arStartLocation,
                                   const NiPoint3 &arEndLocation, NiPoint3 *apHitLocation, TESObjectREFR **apRefHit,
                                   float *apDistanceFraction);
  static float CalculateDistanceSquared(const TESObjectREFR *apRef1, const TESObjectREFR *apRef2);
};
class CombatGroup {
public:
  bool IsTarget(Actor *apActor) const;
};
template<class T> static __forceinline void RemoveAt(BSTArray<T, BSTArrayHeapAllocator> &items, unsigned int index) {
  if (items.size == 1) {
    if (items.data)
      items.size = 0;
  } else {
    items.MoveItems(items.data, index, index + 1, items.size - index - 1, sizeof(T));
    --items.size;
  }
}
struct CombatUnreachableTarget {
  ActorHandle hTarget;
  char locationData[0x1c];
  float fDistance;
  float fPad;
};
class CombatState {
public:
  BSTArray<CombatUnreachableTarget, BSTArrayHeapAllocator> UnreachableTargets;
  float GetUnreachableTargetDistance(Actor *apTarget) const;
  void ModifyUnreachableTargetDistance(Actor *apTarget, const BGSWorldLocation &arTargetWorldLoc, float afDistance,
                                       bool abMax);
};
class CombatBlackboard;
class CombatController {
public:
  char controllerState[0x40];
  CombatGroup *pCombatGroup;
  CombatState *pCombatState;
  CombatInventory *pCombatInventory;
  CombatBlackboard* pCombatBlackboard;
  CombatBehaviorController *pBehaviorController;
  ActorHandle hAttacker, hTarget;
  char cacheState[0x178 - 0x70];
  Actor *spCachedAttacker, *spCachedTarget;
};
extern bool CombatController_CheckMovement_BGSWorldLocation(const CombatController *self, const BGSWorldLocation &arWorldLoc, float afRadius);
class CombatBehaviorController {
public:
  char behaviorState[0x68];
  CombatController *pCombatController;
};
class CombatBehaviorThread {
public:
  char frameState[0x158];
  CombatBehaviorController *pController;
  void Ascend();
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;
inline CombatController *CurrentController() { return CombatBehaviorController_pCurrentThread->pController->pCombatController; }
extern float AITimer_fTimer;
static inline void SetTimer(AITimer &timer, float duration) {
  timer.fStartTime = AITimer_fTimer;
  timer.fTargetTime = duration;
}
namespace BSCRC32 {
void GenerateCRC(unsigned int &aiCRC, unsigned int auiData, unsigned int aInitialValue);
}
struct UnreachableTargetEntry {
  ActorHandle Key;
  AITimeStamp Value;
  UnreachableTargetEntry *pNext;
};
// The map passes its kernel subobject, entry storage and callback by address.
extern bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_CombatBehaviorMisc(void *self, void *apTable, unsigned int auiHashValue, const void *aKey,
                          const AITimeStamp &aValue, void *arPreviousValueHandler);
// Rehash receives the same kernel address as insertion.
extern void BSTScatterTableBase_Rehash_Actor_AITimeStamp(void *self);
class UnreachableTargetTable {
public:
  char pad[8];
  unsigned int uiPad;
  unsigned int uiSize;
  unsigned int uiFree;
  unsigned int uiGood;
  UnreachableTargetEntry *pSentinel;
  char allocatorPad[8];
  UnreachableTargetEntry *pEntries;
  void *Kernel() { return &uiPad; }
  __forceinline void SetAt(const ActorHandle &aKey, const AITimeStamp &aValue) {
    unsigned int uiHash;
    BSCRC32::GenerateCRC(uiHash, aKey.iBits, 0);
    unsigned int uiHashValue = uiHash;
    NoOpPreviousValueFunctor functor;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_CombatBehaviorMisc(Kernel(), pEntries, uiHashValue, &aKey, aValue, &functor))
      BSTScatterTableBase_Rehash_Actor_AITimeStamp(Kernel());
  }
  __forceinline const UnreachableTargetEntry *Find(const ActorHandle &aKey) const {
    const ActorHandle key = aKey;
    unsigned int uiHash;
    BSCRC32::GenerateCRC(uiHash, key.iBits, 0);
    const UnreachableTargetEntry *pFound = 0;
    if (pEntries) {
      const UnreachableTargetEntry *pEntry = &pEntries[uiHash & (uiSize - 1)];
      if (pEntry && pEntry->pNext) {
        do {
          if (pEntry->Key.iBits == key.iBits) {
            pFound = pEntry;
            break;
          }
          pEntry = pEntry->pNext;
        } while (pEntry && pEntry != pSentinel);
      }
    }
    return pFound;
  }
  __forceinline bool GetAt(const ActorHandle &aKey, AITimeStamp &arValue) const {
    const UnreachableTargetEntry *pEntry = Find(aKey);
    if (pEntry) {
      arValue = pEntry->Value;
      return true;
    }
    return false;
  }
};
extern float fCombatUnreachableTargetCheckTime_uValue_str;
extern float fCombatUnreachableTargetCurrentScoreMult_uValue_str;
extern float fCombatUnreachableTargetPlayerScoreMult_uValue_str;
class CombatUnreachableTargetAddedEvent;
class CombatBehaviorCheckUnreachableTarget
    : public CombatBehaviorAction,
      public CombatBehaviorEventSink<CombatBehaviorCheckUnreachableTarget, const CombatUnreachableTargetAddedEvent>,
      public CombatBehaviorEventSink<CombatBehaviorCheckUnreachableTarget, const CombatAreaChangedEvent> {
public:
  UnreachableTargetTable UnreachableTargetMap;
  NiPointer<CombatPath> spPath;
  AITimer WaitTimer;
  ActorHandle hCurrentTarget;
  void Update();
};
// src: PC_PDB_2019 0x14116da00
void CombatBehaviorCheckUnreachableTarget::Update() {
  if (spPath) {
    spPath->Update();
    if (spPath->eState != 1 && spPath->eState != 7)
      return;
    if (spPath->eResult == 1 || spPath->eResult == 3 || spPath->eResult == 7 || spPath->eResult == 9)
      return;
    ActorRef spunreachableTarget(hCurrentTarget);
    if (spunreachableTarget) {
      CombatState *pcombatState = CurrentController()->pCombatState;
      float fdistance = pcombatState->GetUnreachableTargetDistance(spunreachableTarget);
      BSTSmartPointer<BSPathingRequest> sprequest;
      BSTSmartPointer<BSPathingSolution> spsolution;
      if (spPath->eResult == 8 && BSTSingletonSDMBase_pinstanceS_CombatPathManager->GetPath(spPath, sprequest, spsolution) &&
          spsolution->CurrentPathingNodes.size != 0) {
        CombatController *pcontroller = CurrentController();
        ActorRef spattacker(ActorSource(pcontroller->spCachedAttacker, pcontroller->hAttacker));
        ScopedLocation pathEndLocation(*spsolution->GetLastLocation());
        if (!(sprequest->ActorAttributes.ucTraversalFlags & 8) || BSPathingLocation_ResolveNavMeshLocation(&pathEndLocation)) {
          if (CombatUtilities::CalculatePathingDistanceSquared(pathEndLocation.Location,
                                                               sprequest->Goal.Location.Location,
                                                               Actor_GetHeight(spattacker.actor),
                                                               Actor_GetHeight(spunreachableTarget)) <
              fdistance * fdistance) {
            float fdeltaX = sprequest->Goal.Location.Location.x - pathEndLocation.Location.x;
            float fdeltaY = sprequest->Goal.Location.Location.y - pathEndLocation.Location.y;
            float fdistanceSquared = fdeltaX * fdeltaX + fdeltaY * fdeltaY;
            float fradius = Actor_GetRadius(spunreachableTarget);
            fradius += Actor_GetRadius(spattacker.actor);
            float fradiusSquared = fradius * fradius;
            if (fdistanceSquared < fradiusSquared ||
                CombatUtilities::CalculateMovementLOS(
                    *spattacker.actor, *spunreachableTarget,
                    pathEndLocation.Location + NiPoint3(0.0f, 0.0f, GetEyeOffset(*spattacker.actor)),
                    sprequest->Goal.Location.Location + NiPoint3(0.0f, 0.0f, GetEyeOffset(*spunreachableTarget)),
                    0, 0, 0)) {
              fdistance = fdistanceSquared > fradiusSquared ? sqrtf(fdistanceSquared) : 0.0f;
            }
          }
        }
      }
      BGSWorldLocation worldLocation(spPath->GetPathingRequest()->Goal.Location);
      CurrentController()->pCombatState->ModifyUnreachableTargetDistance(spunreachableTarget, worldLocation,
                                                                         fdistance, false);
    }
    AITimeStamp now = { AITimer_fTimer };
    UnreachableTargetMap.SetAt(hCurrentTarget, now);
    spPath = 0;
    SetTimer(WaitTimer, CurrentController()->pCombatState->UnreachableTargets.size != 0 ? fCombatUnreachableTargetCheckTime_uValue_str : 0.0f);
  } else {
    if (!(AITimer_fTimer - WaitTimer.fStartTime >= WaitTimer.fTargetTime))
      return;
    float fbestScore = 0.0f;
    unsigned int uiBestIndex = static_cast<unsigned int>(-1);
    CombatController *pcontroller = CurrentController();
    ActorRef spattacker(ActorSource(pcontroller->spCachedAttacker, pcontroller->hAttacker));
    pcontroller = CurrentController();
    BSTArray<CombatUnreachableTarget, BSTArrayHeapAllocator> &rtargets = pcontroller->pCombatState->UnreachableTargets;
    CombatGroup *pgroup = pcontroller->pCombatGroup;
    for (unsigned int i = 0; i < rtargets.size; ++i) {
      CombatUnreachableTarget &rentry = static_cast<CombatUnreachableTarget *>(rtargets.data)[i];
      ActorRef sptarget(rentry.hTarget);
      if (sptarget.actor && pgroup->IsTarget(sptarget.actor)) {
        BGSWorldLocation targetLocation;
        if (CombatController_CheckMovement_BGSWorldLocation(pcontroller, *TESObjectREFR_GetWorldLocation(sptarget.actor, &targetLocation), 0.0f)) {
          AITimeStamp flastUpdateTimeStamp;
          flastUpdateTimeStamp.fTimeStamp = -FLT_MAX;
          UnreachableTargetMap.GetAt(rentry.hTarget, flastUpdateTimeStamp);
          float felapsed = AITimer_fTimer - flastUpdateTimeStamp.fTimeStamp;
          float fscore = felapsed * felapsed * 4096.0f /
                         sqrtf(CombatUtilities::CalculateDistanceSquared(spattacker.actor, sptarget.actor));
          fscore *= rentry.hTarget == pcontroller->hTarget ? fCombatUnreachableTargetCurrentScoreMult_uValue_str : 1.0f;
          fscore *= rentry.hTarget == hPlayer_2 ? fCombatUnreachableTargetPlayerScoreMult_uValue_str : 1.0f;
          if (fscore > fbestScore) {
            fbestScore = fscore;
            uiBestIndex = i;
          }
        }
      } else {
        RemoveAt(rtargets, i);
        --i;
      }
    }
    if (uiBestIndex != static_cast<unsigned int>(-1)) {
      CombatUnreachableTarget &rtarget = static_cast<CombatUnreachableTarget *>(rtargets.data)[uiBestIndex];
      // Q14: named ActorHandle copy before assignment/CreatePath schedules the array base load and keeps rtarget.hTarget in eax.
      ActorHandle htarget = rtarget.hTarget;
      hCurrentTarget = htarget;
      float fradius = rtarget.fDistance;
      spPath = CombatPathUtilities::CreatePath(spattacker.actor, ActorRef(htarget), fradius, CombatPathFlag(0x415));
      spPath->Start();
      WaitTimer.fStartTime = -FLT_MAX;
      WaitTimer.fTargetTime = -FLT_MAX;
    } else if (rtargets.size > 0) {
      SetTimer(WaitTimer, fCombatUnreachableTargetCheckTime_uValue_str);
    } else {
      CombatBehaviorController_pCurrentThread->Ascend();
    }
  }
}
}   // namespace ns_CombatBehaviorCheckUnreachableTarget_Update
#pragma pop_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma pop_macro("NIREFOBJECTDECREF_SPECIAL_MEMBERS")

// @f4 0x14116e810  game/ai/combat/CombatBehaviorMisc.cpp:552
namespace ns_CombatBehaviorMoveToLocation_ctor {
class HandleManager;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();  // name is a guess

    void IncRefCount() { _InterlockedIncrement((long*)&uiRefCount); }
    long DecRefCount()
    {
        long lCount = _InterlockedDecrement((long*)&uiRefCount);
        if (lCount == 0)
            DeleteSelf();
        return lCount;
    }

    unsigned int uiRefCount;  // +08
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement((long*)&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&uiRefCount) & 0x3FF) == 0)
            DeleteSelf();
    }
};

// Only the members this function needs. No virtual function of TESForm is called here.
struct TESFileContainer
{
    class TESFileArray* pFiles; // inferred from TESForm source-file access
};

class TESForm
{
public:
    virtual ~TESForm();

    TESFileContainer SourceFiles;               // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short sInGameFormFlags; // +18
    unsigned char cFormType;          // +1A
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {};

template <class T>
class NiPointer
{
public:
    T* m_pObject;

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

    BSUntypedPointerHandle() : iHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& ahHandle) : iHandle(ahHandle.iHandle) {}

    unsigned int iHandle;  // guess
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    unsigned int iBits;          // +00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps one out-of-line copy of it.
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        unsigned int iHandle = ahHandle.iHandle;
        if (iHandle)
        {
            unsigned int uiIndex = iHandle & Handle::INDEX_MASK;
            unsigned int uiAge = iHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.iBits & Handle::IN_USE_BIT) || (rEntry.iBits & Handle::AGE_MASK) != uiAge
                || (arspObject->uiRefCount >> 11) != uiIndex)
                arspObject = 0;
        }
        else
        {
            arspObject = 0;
        }
        return arspObject != 0;
    }
};

extern const BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;  // a null actor handle

// A cached pointer, or the handle to look it up by when there is no cached pointer.
// The class names are from the symbols; the member names are guesses.
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(T* apPointer, BSPointerHandle<T> ahHandle) : pPointer(apPointer), hHandle(apPointer ? BSUntypedPointerHandle_21_5_hNull : ahHandle) {}

    operator T*() const;  // game copy: 0x14088bb10

    T* pPointer;                 // +00
    BSPointerHandle<T> hHandle;  // +08
};

// Holds the object of a CombatHandlePtrProxy alive while it is used (layout from Add<CombatHandlePtr> at
// 0x1410332f0; the member names are guesses).
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hHandle.iHandle)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hHandle, spPointer);
            pPointer = spPointer;
        }
        else
        {
            pPointer = arProxy.pPointer;
        }
    }

    NiPointer<T> spPointer;  // +00
    T* pPointer;             // +08
};

template <class T>
inline CombatHandlePtrProxy<T>::operator T*() const
{
    return CombatHandlePtr<T>(*this).pPointer;
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

// The heap block of a BSTArray that keeps up to N bytes of elements inside the array object.
// Layout: capacity at +0, its top bit set while the elements use the local buffer at +8.
template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t uiCapacity;
    union Data {
        void* pHeapBuffer;
        char cLocalBuffer[N];
    } kData;
};

template <class T, int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> > {};
template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    Key key;
    Value value;
};

template <class Key, class Value>
struct BSTScatterTableEntry : BSTScatterTableDefaultKVStorage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

// Scatter table field names are guesses from their use here; offsets are the real ones.
template <class Key, class Value>
struct BSTScatterTableKernel : BSTScatterTableTraits<Key, Value>, BSTScatterTableDefaultHashPolicy<Key>
{
    typedef BSTScatterTableEntry<Key, Value> Entry;
    unsigned uiSize;
    unsigned uiFree;
    unsigned uiLastFree;
    Entry* pTerminator;
};

template <class Key, class Value>
struct BSTScatterTableBase : BSTScatterTableKernel<Key, Value>
{
    BSTScatterTableHeapAllocator<Entry> allocator;
    Entry* pTable;
};

template <class Key, class Value>
class BSTHashMap : public BSTHashMapTraits<Key, Value>, public BSTScatterTableBase<Key, Value>
{
};

class CombatDelegateBase;
class CombatBehaviorTree;
class CombatEventSource
{
    BSTHashMap<unsigned, BSTSmallArray<CombatDelegateBase, 2>*> delegates; // name inferred
    BSSpinLock lock;
    uint64_t uiUnknown38; // meaning unknown
};

enum COMBAT_STANCE : int;

class CombatController : public CombatEventSource
{
public:
    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedAttacker, hAttacker);
    }

    class CombatGroup* pCombatGroup;
    class CombatState* pCombatState;
    class CombatInventory* pCombatInventory;
    class CombatBlackboard* pCombatBlackboard;
    class CombatBehaviorController* pBehaviorController;
    BSPointerHandle<Actor> hAttacker;
    BSPointerHandle<Actor> hTarget;
    BSPointerHandle<Actor> hLastTarget;
    COMBAT_STANCE eCurrentStance;
    COMBAT_STANCE eDesiredStance;
    class TESCombatStyle* pCurrentCombatStyle;
    AITimer UpdateTimer;
    float fLowMovementDelta;
    BSTArray<class CombatAimController*> AimControllerArray;
    class CombatAimController* pActiveAimController;
    class CombatAimController* pCurrentAimController;
    BSTArray<class CombatViewController*> ViewControllerArray;
    class CombatViewController* pActiveViewController;
    BSTArray<NiPointer<class CombatArea>> CombatAreaArray;
    class CombatArea* pActiveCombatArea;
    BSTArray<class CombatTargetSelector*> TargetSelectorArray;
    NiPointer<class CombatTargetSelector> spDefaultTargetSelector;
    class CombatTargetSelector* pActiveTargetSelector;
    BSTArray<NiPointer<class CombatObject>> CombatObjectArray;
    BSTHashMap<BSFixedString, const CombatBehaviorTree*> BehaviorTreeMap;
    unsigned int uiCacheCount;
    NiPointer<Actor> spCachedAttacker;
};

class CombatBehaviorThread;
class CombatBehaviorController
{
public:
    BSTHashMap<BSFixedString, class CombatBehaviorResource*> ResourceMap;
    BSTArray<CombatBehaviorThread*> ThreadArray;
    BSTArray<CombatBehaviorThread*> CurrentThreadStack;
    CombatBehaviorThread* pDefaultThread;
    CombatController* pCombatController;
};

class CombatBehaviorStack
{
public:
    char* pBuffer;  // name inferred
    unsigned uiCapacity;  // name inferred from buffer growth
    unsigned uiUsed;  // name inferred from stack allocation
};

template <class T, class U>
struct BSTTuple
{
    T first;
    U second;
};

template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT(T aFlags) : Flags(aFlags) {}

    T Flags;  // src: PC_PDB_2019 (CombatFlagsT<__int64>)
};

class CombatBehaviorThread
{
public:
    struct ObjectPtr
    {
        CombatBehaviorThread* pThread;  // name inferred
        size_t uiStackPosition;         // name inferred
    };
    enum STATUS : int;
    enum STATE : int;
    CombatBehaviorStack Stack;
    BSTSmallArray<BSTTuple<const class CombatBehaviorTreeNode*, unsigned>, 16> StackFrameArray;
    unsigned uiStackPosition;
    ObjectPtr ContextPtr;
    const CombatBehaviorTreeNode* pCurrentNode;
    const CombatBehaviorTreeNode* pPreviousNode;
    STATUS eStatus;
    STATE eState;
    CombatFlagsT<int> Flags;
    unsigned uiThreadID;
    CombatBehaviorController* pController;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class BGSLoadGameBuffer;

// Pathing request types (layouts from the PC_PDB_2019 types in other packs; only the members up to the goal).
class BSNavmeshInfo;
class BSPathingCell;
class BSPathingLocation
{
public:
    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const BSTArray<const BSNavmeshInfo*>* pNavMeshes;
    BSPathingCell* spCell;  // BSTSmartPointer<BSPathingCell>
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

class BSPathingStart
{
public:
    BSPathingLocation Location;
    uint64_t uiUnknown30;  // meaning unknown
};

class BSPathingGoal
{
public:
    NiPoint3 PointToFace;
    float fAngle;
    BSPathingLocation Location;
    uint64_t uiUnknown40;  // meaning unknown
    uint64_t uiUnknown48;  // meaning unknown
};


// Only the members up to the goal are declared; nothing after it is used here.
class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();

    BSPathingStart Start;  // +0x10
    BSPathingGoal Goal;    // +0x48
};

class CombatPathingRequest : public BSPathingRequest
{
};

class CombatObjectBase : public NiRefObject
{
public:
    virtual unsigned int UnknownVirtual10() const = 0;  // placeholder: not used here
};

class CombatObject : public CombatObjectBase
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* apBuffer) const = 0;
    virtual void LoadGame(BGSLoadGameBuffer* apBuffer) = 0;
};

class CombatPath : public CombatObject
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* apBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer* apBuffer);
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual void UnknownVirtual40();  // placeholder: not used here
    virtual bool GetPathDestination(BSPathingLocation& arLocation) const;
    virtual bool GetPathDistance(float& afDistance) const;
    virtual bool CheckFinalPathSegment() const;
    virtual bool CalculatePathLocation(float afDistance, NiPoint3& arLocation) const;
    virtual void UnknownVirtual68();  // placeholder: not used here
    virtual void UnknownVirtual70();  // placeholder: not used here
    virtual void SetAccelerationDecelerationMult(float afAcceleration, float afDeceleration);
    virtual void UnknownVirtual80();  // placeholder: not used here
    // Returns the pathing request of the path (name is a guess; the derived paths return their request's pointer).
    virtual CombatPathingRequest* GetPathingRequest() = 0;
};

class CombatPathUtilities
{
public:
    static CombatPath* CreatePath(Actor* apActor, const NiPoint3& arLocation, float afRadius, CombatFlagsT<__int64> aParameters);
};

class CombatBehaviorFollowPath
{
public:
    CombatBehaviorFollowPath() {}
    CombatBehaviorFollowPath(const NiPointer<CombatPath>& aspPath);

    NiPointer<CombatPath> spPath;  // name is a guess
};

class CombatBehaviorMoveToLocation : public CombatBehaviorFollowPath
{
public:
    CombatBehaviorMoveToLocation(const NiPoint3& arLocation, float afRadius);
};

// src: PC_PDB_2019 0x14116e810
CombatBehaviorMoveToLocation::CombatBehaviorMoveToLocation(const NiPoint3& arLocation, float afRadius)
{
    spPath = CombatPathUtilities::CreatePath(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetAttacker(), arLocation,
                                             fabs(afRadius), 5);
    CombatPathingRequest* pRequest = spPath->GetPathingRequest();
    pRequest->Goal.Location.uiClientData &= ~3;
    pRequest->Goal.Location.uiClientData |= afRadius >= 0.0f ? 1 : 2;
}
}   // namespace ns_CombatBehaviorMoveToLocation_ctor

// @f4 0x14116e970  game/ai/combat/CombatBehaviorMisc.cpp:565
namespace ns_CombatBehaviorMoveToReference_ctor_TESObjectREFR {
class HandleManager;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();  // name is a guess

    void IncRefCount() { _InterlockedIncrement((long*)&uiRefCount); }
    long DecRefCount()
    {
        long lCount = _InterlockedDecrement((long*)&uiRefCount);
        if (lCount == 0)
            DeleteSelf();
        return lCount;
    }

    unsigned int uiRefCount;  // +08
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement((long*)&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&uiRefCount) & 0x3FF) == 0)
            DeleteSelf();
    }
};

// Only the members this function needs. No virtual function of TESForm is called here.
struct TESFileContainer
{
    class TESFileArray* pFiles; // inferred from TESForm source-file access
};

class TESForm
{
public:
    virtual ~TESForm();

    TESFileContainer SourceFiles;               // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short sInGameFormFlags; // +18
    unsigned char cFormType;          // +1A
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {};

template <class T>
class NiPointer
{
public:
    T* m_pObject;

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

    BSUntypedPointerHandle() : iHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& ahHandle) : iHandle(ahHandle.iHandle) {}

    unsigned int iHandle;  // guess
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    unsigned int iBits;          // +00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps one out-of-line copy of it.
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        unsigned int iHandle = ahHandle.iHandle;
        if (iHandle)
        {
            unsigned int uiIndex = iHandle & Handle::INDEX_MASK;
            unsigned int uiAge = iHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.iBits & Handle::IN_USE_BIT) || (rEntry.iBits & Handle::AGE_MASK) != uiAge
                || (arspObject->uiRefCount >> 11) != uiIndex)
                arspObject = 0;
        }
        else
        {
            arspObject = 0;
        }
        return arspObject != 0;
    }
};

extern const BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;  // a null actor handle

// A cached pointer, or the handle to look it up by when there is no cached pointer.
// The class names are from the symbols; the member names are guesses.
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(T* apPointer, BSPointerHandle<T> ahHandle) : pPointer(apPointer), hHandle(apPointer ? BSUntypedPointerHandle_21_5_hNull : ahHandle) {}

    operator T*() const;  // game copy: 0x14088bb10

    T* pPointer;                 // +00
    BSPointerHandle<T> hHandle;  // +08
};

// Holds the object of a CombatHandlePtrProxy alive while it is used (layout from Add<CombatHandlePtr> at
// 0x1410332f0; the member names are guesses).
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hHandle.iHandle)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hHandle, spPointer);
            pPointer = spPointer;
        }
        else
        {
            pPointer = arProxy.pPointer;
        }
    }

    NiPointer<T> spPointer;  // +00
    T* pPointer;             // +08
};

template <class T>
inline CombatHandlePtrProxy<T>::operator T*() const
{
    return CombatHandlePtr<T>(*this).pPointer;
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

// The heap block of a BSTArray that keeps up to N bytes of elements inside the array object.
// Layout: capacity at +0, its top bit set while the elements use the local buffer at +8.
template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t uiCapacity;
    union Data {
        void* pHeapBuffer;
        char cLocalBuffer[N];
    } kData;
};

template <class T, int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> > {};
template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    Key key;
    Value value;
};

template <class Key, class Value>
struct BSTScatterTableEntry : BSTScatterTableDefaultKVStorage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

// Scatter table field names are guesses from their use here; offsets are the real ones.
template <class Key, class Value>
struct BSTScatterTableKernel : BSTScatterTableTraits<Key, Value>, BSTScatterTableDefaultHashPolicy<Key>
{
    typedef BSTScatterTableEntry<Key, Value> Entry;
    unsigned uiSize;
    unsigned uiFree;
    unsigned uiLastFree;
    Entry* pTerminator;
};

template <class Key, class Value>
struct BSTScatterTableBase : BSTScatterTableKernel<Key, Value>
{
    BSTScatterTableHeapAllocator<Entry> allocator;
    Entry* pTable;
};

template <class Key, class Value>
class BSTHashMap : public BSTHashMapTraits<Key, Value>, public BSTScatterTableBase<Key, Value>
{
};

class CombatDelegateBase;
class CombatBehaviorTree;
class CombatEventSource
{
    BSTHashMap<unsigned, BSTSmallArray<CombatDelegateBase, 2>*> delegates; // name inferred
    BSSpinLock lock;
    uint64_t uiUnknown38; // meaning unknown
};

enum COMBAT_STANCE : int;

class CombatController : public CombatEventSource
{
public:
    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedAttacker, hAttacker);
    }

    class CombatGroup* pCombatGroup;
    class CombatState* pCombatState;
    class CombatInventory* pCombatInventory;
    class CombatBlackboard* pCombatBlackboard;
    class CombatBehaviorController* pBehaviorController;
    BSPointerHandle<Actor> hAttacker;
    BSPointerHandle<Actor> hTarget;
    BSPointerHandle<Actor> hLastTarget;
    COMBAT_STANCE eCurrentStance;
    COMBAT_STANCE eDesiredStance;
    class TESCombatStyle* pCurrentCombatStyle;
    AITimer UpdateTimer;
    float fLowMovementDelta;
    BSTArray<class CombatAimController*> AimControllerArray;
    class CombatAimController* pActiveAimController;
    class CombatAimController* pCurrentAimController;
    BSTArray<class CombatViewController*> ViewControllerArray;
    class CombatViewController* pActiveViewController;
    BSTArray<NiPointer<class CombatArea>> CombatAreaArray;
    class CombatArea* pActiveCombatArea;
    BSTArray<class CombatTargetSelector*> TargetSelectorArray;
    NiPointer<class CombatTargetSelector> spDefaultTargetSelector;
    class CombatTargetSelector* pActiveTargetSelector;
    BSTArray<NiPointer<class CombatObject>> CombatObjectArray;
    BSTHashMap<BSFixedString, const CombatBehaviorTree*> BehaviorTreeMap;
    unsigned int uiCacheCount;
    NiPointer<Actor> spCachedAttacker;
};

class CombatBehaviorThread;
class CombatBehaviorController
{
public:
    BSTHashMap<BSFixedString, class CombatBehaviorResource*> ResourceMap;
    BSTArray<CombatBehaviorThread*> ThreadArray;
    BSTArray<CombatBehaviorThread*> CurrentThreadStack;
    CombatBehaviorThread* pDefaultThread;
    CombatController* pCombatController;
};

class CombatBehaviorStack
{
public:
    char* pBuffer;  // name inferred
    unsigned uiCapacity;  // name inferred from buffer growth
    unsigned uiUsed;  // name inferred from stack allocation
};

template <class T, class U>
struct BSTTuple
{
    T first;
    U second;
};

template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT(T aFlags) : Flags(aFlags) {}

    T Flags;  // src: PC_PDB_2019 (CombatFlagsT<__int64>)
};

class CombatBehaviorThread
{
public:
    struct ObjectPtr
    {
        CombatBehaviorThread* pThread;  // name inferred
        size_t uiStackPosition;         // name inferred
    };
    enum STATUS : int;
    enum STATE : int;
    CombatBehaviorStack Stack;
    BSTSmallArray<BSTTuple<const class CombatBehaviorTreeNode*, unsigned>, 16> StackFrameArray;
    unsigned uiStackPosition;
    ObjectPtr ContextPtr;
    const CombatBehaviorTreeNode* pCurrentNode;
    const CombatBehaviorTreeNode* pPreviousNode;
    STATUS eStatus;
    STATE eState;
    CombatFlagsT<int> Flags;
    unsigned uiThreadID;
    CombatBehaviorController* pController;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class BGSLoadGameBuffer;

// Pathing request types (layouts from the PC_PDB_2019 types in other packs; only the members up to the goal).
class BSNavmeshInfo;
class BSPathingCell;
class BSPathingLocation
{
public:
    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const BSTArray<const BSNavmeshInfo*>* pNavMeshes;
    BSPathingCell* spCell;  // BSTSmartPointer<BSPathingCell>
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

class BSPathingStart
{
public:
    BSPathingLocation Location;
    uint64_t uiUnknown30;  // meaning unknown
};

class BSPathingGoal
{
public:
    NiPoint3 PointToFace;
    float fAngle;
    BSPathingLocation Location;
    uint64_t uiUnknown40;  // meaning unknown
    uint64_t uiUnknown48;  // meaning unknown
};


// Only the members up to the goal are declared; nothing after it is used here.
class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();

    BSPathingStart Start;  // +0x10
    BSPathingGoal Goal;    // +0x48
};

class CombatPathingRequest : public BSPathingRequest
{
};

class CombatObjectBase : public NiRefObject
{
public:
    virtual unsigned int UnknownVirtual10() const = 0;  // placeholder: not used here
};

class CombatObject : public CombatObjectBase
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* apBuffer) const = 0;
    virtual void LoadGame(BGSLoadGameBuffer* apBuffer) = 0;
};

class CombatPath : public CombatObject
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* apBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer* apBuffer);
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual void UnknownVirtual40();  // placeholder: not used here
    virtual bool GetPathDestination(BSPathingLocation& arLocation) const;
    virtual bool GetPathDistance(float& afDistance) const;
    virtual bool CheckFinalPathSegment() const;
    virtual bool CalculatePathLocation(float afDistance, NiPoint3& arLocation) const;
    virtual void UnknownVirtual68();  // placeholder: not used here
    virtual void UnknownVirtual70();  // placeholder: not used here
    virtual void SetAccelerationDecelerationMult(float afAcceleration, float afDeceleration);
    virtual void UnknownVirtual80();  // placeholder: not used here
    // Returns the pathing request of the path (name is a guess; the derived paths return their request's pointer).
    virtual CombatPathingRequest* GetPathingRequest() = 0;
};

class CombatPathUtilities
{
public:
    static CombatPath* CreatePath(Actor* apActor, TESObjectREFR* apRef, float afRadius, CombatFlagsT<__int64> aParameters);
};

class CombatBehaviorFollowPath
{
public:
    CombatBehaviorFollowPath() {}
    CombatBehaviorFollowPath(const NiPointer<CombatPath>& aspPath);

    NiPointer<CombatPath> spPath;  // name is a guess
};

class CombatBehaviorMoveToReference : public CombatBehaviorFollowPath
{
public:
    CombatBehaviorMoveToReference(TESObjectREFR* apRef, float afRadius);
};

// src: PC_PDB_2019 0x14116e970
CombatBehaviorMoveToReference::CombatBehaviorMoveToReference(TESObjectREFR* apRef, float afRadius)
{
    spPath = CombatPathUtilities::CreatePath(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetAttacker(), apRef,
                                             fabs(afRadius), 5);
    CombatPathingRequest* pRequest = spPath->GetPathingRequest();
    pRequest->Goal.Location.uiClientData &= ~3;
    pRequest->Goal.Location.uiClientData |= afRadius >= 0.0f ? 1 : 2;
}
}   // namespace ns_CombatBehaviorMoveToReference_ctor_TESObjectREFR
