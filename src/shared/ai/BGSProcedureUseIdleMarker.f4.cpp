// Functions of shared/ai/BGSProcedureUseIdleMarker in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <float.h>
#include "TESForm.h"
#include "NiPoint3.h"
#include "Setting.h"
#include <intrin.h>
#include "BSScrapArray.h"
#include "shared/IProcedureTreeExecState.h"
#include "shared/BGSTypedItem.h"
#include "BSTEventSink.h"
#include "shared/HandleManager.h"
#include "BSHandleRefObject.h"
#include "AIProcess.h"
#include "types/BGSKeyword.h"
#include "types/TESPickNewIdleEvent.h"

// @f4 0x140709830  shared/ai/BGSProcedureUseIdleMarker.cpp:600
namespace ns_BGSProcedureUseIdleMarkerExecState_ctor {
extern unsigned int BSUntypedPointerHandle_21_5_hNull;
void TESObjectREFR_Events_RegisterForPickNewIdleEvent(BSTEventSink<TESPickNewIdleEvent>*);
struct RefHandle {
    unsigned int value;
    RefHandle() : value(BSUntypedPointerHandle_21_5_hNull) {}
    RefHandle(unsigned int handle) : value(handle) {}
};
struct PathRequestPointer {
    void* pointer;
    PathRequestPointer() : pointer(0) {}
};
struct AITimeStamp {
    float time;
    AITimeStamp() : time(-FLT_MAX) {}
};
class TESIdleForm;
class BGSProcedureUseIdleMarkerExecState : public BGSTypedItem<BGSProcedureUseIdleMarkerExecState, IProcedureTreeExecState>, public BSTEventSink<TESPickNewIdleEvent> {
public:
    bool bNewPackage;
    RefHandle hActorRef, hTarget;
    TESIdleForm* pCurrentIdle;
    int iPackageIdleNumber;
    PathRequestPointer spPathRequest;
    AITimeStamp AllowIdleTimer;
    int PathingFailedCounter;
    bool bSkipMovement;
    BGSProcedureUseIdleMarkerExecState();
};
// src: PC_PDB_2019 0x140709830
BGSProcedureUseIdleMarkerExecState::BGSProcedureUseIdleMarkerExecState()
    : bNewPackage(true), hActorRef(0), pCurrentIdle(0), iPackageIdleNumber(-1), PathingFailedCounter(0), bSkipMovement(false) {
    TESObjectREFR_Events_RegisterForPickNewIdleEvent(this);
}
}   // namespace ns_BGSProcedureUseIdleMarkerExecState_ctor

// @f4 0x14070a580  shared/ai/BGSProcedureUseIdleMarker.cpp:321
namespace ns_BGSProcedureUseIdleMarkerExecState_UpdateMovingToTarget {
class AIProcess;
class BGSLocation;
class TESIdleForm;
class TESObjectCELL;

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


// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: PC_PDB_2019 0x14040f6f0
    float GetDistanceSqFromReference(const TESObjectREFR* apRef, bool abIgnoreBounds, bool abIgnorePortals,
        bool abUseCenter) const;

    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    void* keywordFormBase;                  // 50  IKeywordFormBase
    void* actorValueOwner;                  // 58  ActorValueOwner
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t pSinksA_pBuffer;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t pPendingRegistersA_pBuffer;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t pPendingUnregistersA_pBuffer;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: modding-community layout (the parent cell, then a 16-byte rotation and a 16-byte position)
    TESObjectCELL* parentCell;              // b8
    NiPoint3 angle;                         // c0
    float unkcc;                            // cc
    NiPoint3 location;                      // d0
    float unkdc;                            // dc
    // src: PC_PDB_2019 (TESObjectREFR is 0x110 bytes: the first base sub-object of Actor after it starts at 110)
    uint64_t data_pObjectReference;                         // e0
    uint64_t unke8;                         // e8
    uint64_t pLoadedData;                         // f0
    uint64_t pInventoryList;                         // f8
    uint64_t spExtraList_pPtr;                        // 100
    uint64_t unk108;                        // 108
};

// src: PC_PDB_2019 (Actor: its TESObjectREFR base is at 0, the members start at 2d0)
class Actor : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 (base sub-objects: MagicTarget at 110, ActorState at 128, six event sinks from 138,
    // IPostAnimationChannelUpdateFunctor at 168 and four event sources of 0x58 bytes each from 170)
    void* magicTarget;                      // 110  MagicTarget (its virtual table pointer)
    uint64_t pPostUpdateDispelList;                        // 118
    uint64_t unk120;                        // 120
    void* actorState;                       // 128  ActorState (its virtual table pointer)
    uint64_t unk130;                        // 130
    void* movementDataChangedEventSink;     // 138  BSTEventSink<BSMovementDataChangedEvent>
    void* transformDeltaEventSink;          // 140  BSTEventSink<BSTransformDeltaEvent>
    void* subGraphActivationUpdateSink;     // 148  BSTEventSink<BSSubGraphActivationUpdate>
    void* characterMoveFinishEventSink;     // 150  BSTEventSink<bhkCharacterMoveFinishEvent>
    void* nonSupportContactEventSink;       // 158  BSTEventSink<bhkNonSupportContactEvent>
    void* characterStateChangeEventSink;    // 160  BSTEventSink<bhkCharacterStateChangeEvent>
    void* postAnimationChannelUpdateFunctor;   // 168  IPostAnimationChannelUpdateFunctor
    // BSTEventSource<MovementMessageUpdateRequestImmediate>, 170 to 1c8
    uint64_t unk170;                        // 170
    uint64_t unk178;                        // 178
    uint64_t unk180;                        // 180
    uint64_t unk188;                        // 188
    uint64_t unk190;                        // 190
    uint64_t unk198;                        // 198
    uint64_t unk1a0;                        // 1a0
    uint64_t pPendingUnregistersA_pBuffer;                        // 1a8
    uint64_t unk1b0;                        // 1b0
    uint64_t unk1b8;                        // 1b8
    uint64_t unk1c0;                        // 1c0
    // BSTEventSource<PerkValueEvents::PerkValueChangedEvent>, 1c8 to 220
    uint64_t unk1c8;                        // 1c8
    uint64_t unk1d0;                        // 1d0
    uint64_t unk1d8;                        // 1d8
    uint64_t unk1e0;                        // 1e0
    uint64_t unk1e8;                        // 1e8
    uint64_t unk1f0;                        // 1f0
    uint64_t unk1f8;                        // 1f8
    uint64_t unk200;                        // 200
    uint64_t unk208;                        // 208
    uint64_t unk210;                        // 210
    uint64_t unk218;                        // 218
    // BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>, 220 to 278
    uint64_t unk220;                        // 220
    uint64_t unk228;                        // 228
    uint64_t unk230;                        // 230
    uint64_t unk238;                        // 238
    uint64_t unk240;                        // 240
    uint64_t unk248;                        // 248
    uint64_t unk250;                        // 250
    uint64_t unk258;                        // 258
    uint64_t unk260;                        // 260
    uint64_t unk268;                        // 268
    uint64_t unk270;                        // 270
    // BSTEventSource<ActorCPMEvent>, 278 to 2d0
    uint64_t unk278;                        // 278
    uint64_t pSinksA_pBuffer;                        // 280
    uint64_t unk288;                        // 288
    uint64_t unk290;                        // 290
    uint64_t pPendingRegistersA_pBuffer;                        // 298
    uint64_t unk2a0;                        // 2a0
    uint64_t unk2a8;                        // 2a8
    uint64_t unk2b0;                        // 2b0
    uint64_t unk2b8;                        // 2b8
    uint64_t unk2c0;                        // 2c0
    uint64_t unk2c8;                        // 2c8
    // src: PC_PDB_2019 (the members)
    uint32_t m_uFlags;                      // 2d0  NiTFlags<unsigned int,Actor>
    float fUpdateTargetTimer;               // 2d4
    NiPoint3 EditorLocCoord;                // 2d8
    NiPoint3 EditorLocRot;                  // 2e4
    TESForm* pEditorLocForm;                // 2f0
    BGSLocation* pEditorLocation;           // 2f8
    AIProcess* pCurrentProcess;             // 300
};

// src: PC_PDB_2019 (AIProcess)
class AIProcess
{
public:
    // src: PC_PDB_2019 0x140e3bae0
    // src: reasoned name (the parameters after the distance: a walk and a run distance, squared, and two options)
    int CalculateMoveMode(Actor* apActor, float afDistanceSq, float afWalkDistanceSq, float afRunDistanceSq,
        bool abOptionA, bool abOptionB);
    // src: PC_PDB_2019 0x140e3bc40
    void SetActorsAnimation(Actor* apActor, int aiMoveMode, bool abRun);
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: reasoned name (owns the reference a handle lookup returned and drops it when it goes out of scope)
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

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ab60
    // Looks the object up by handle; a stale handle is cleared. The pointer comes back holding one reference.
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

// src: reasoned name (looks a reference up by its handle; the pointer comes back holding one reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: PC_PDB_2019 (BGSProcessParams; only its first member, the actor that runs the procedure, is needed here)
class BGSProcessParams
{
public:
    Actor* rProcessingActor;        // 00
};

// src: PC_PDB_2019 (BGSProcessContext; 0x18 bytes)
class BGSProcessContext
{
public:
    BGSProcessParams& rParams;              // 00
    IProcedureTreeExecState& rExecState;    // 08
    bool bNodeDone;                         // 10
    bool bNodeSucceeded;                    // 11
    bool bSuccessCompletesPackage;          // 12
};

// src: PC_PDB_2019 (BGSProcedureUseIdleMarkerExecState: its IProcedureTreeExecState base at 0 and its
// BSTEventSink<TESPickNewIdleEvent> base at 08; the members up to the target handle and the idle)
class BGSProcedureUseIdleMarkerExecState : public IProcedureTreeExecState
{
public:
    void* pickNewIdleEventSink;                     // 08  BSTEventSink<TESPickNewIdleEvent>
    bool bNewPackage;                               // 10
    BSPointerHandle<TESObjectREFR> hActorRef;       // 14
    BSPointerHandle<TESObjectREFR> hTarget;         // 18
    TESIdleForm* pCurrentIdle;                      // 20
    int iPackageIdleNumber;                         // 28

protected:
    void UpdateMovingToTarget(BGSProcessContext& arContext);
};

// src: PC_PDB_2019 0x14371aaa0 (how close the actor has to come to the idle marker)
extern SettingT<GameSettingCollection> fAIMarkerDestinationRadius;

// src: PC_PDB_2019 0x14070a580
// Moves the actor on towards the marker it is walking to: further than 128 units away it runs, with the move mode
// the process picks for the distance; nearer it walks.
void BGSProcedureUseIdleMarkerExecState::UpdateMovingToTarget(BGSProcessContext& arContext)
{
    // Look the marker up by its handle.
    NiPointer<TESObjectREFR> spfound(LookupRefByHandle(hTarget));

    // Q14: the process is read from the parameters before the actor, and the owning holder is made after both. The
    // plain forms (the actor first; one holder filled at the top, either handed straight to GetSmartPointer or made
    // from the lookup; the holder made inside the branch where the marker was found) keep the context, the process
    // or the run flag in other registers.
    AIProcess* pProcess = arContext.rParams.rProcessingActor->pCurrentProcess;
    Actor* pActor = arContext.rParams.rProcessingActor;
    BSScopedHandleRef<TESObjectREFR> sptarget(spfound);
    if (sptarget) {
        float fRadius = fAIMarkerDestinationRadius.uValue.f;
        // How far the actor is from the marker, squared.
        float fDistSq = pActor->GetDistanceSqFromReference(sptarget, false, false, true);
        // Near: walk (move mode 0x41). Far: run, in the move mode the process picks for the distance.
        int iMoveMode = 0x41;
        bool bRun = fDistSq > 16384.0f;
        if (bRun) {
            float fRadiusSq = fRadius * fRadius;
            iMoveMode = pProcess->CalculateMoveMode(pActor, fDistSq, fRadiusSq, fRadiusSq * 4.0f, false, false);
        }
        pProcess->SetActorsAnimation(pActor, iMoveMode, bRun);
    }
}
}   // namespace ns_BGSProcedureUseIdleMarkerExecState_UpdateMovingToTarget

// @f4 0x14070a680  shared/ai/BGSProcedureUseIdleMarker.cpp:352
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSProcedureUseIdleMarkerExecState_UpdateAtTarget {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class Actor;
class TESObjectREFR;

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject() throw();
  virtual void DeleteThis() throw();
  long refCount;
  void IncRefCount() { _InterlockedIncrement(&refCount); }
  void DecRefCount() throw() {
    if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
      DeleteThis();
  }
};
template <unsigned Bits, unsigned Age> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Base> class BSPointerHandle : public Base {
public:
  BSPointerHandle() throw() { this->value = 0; }
  BSPointerHandle(const BSPointerHandle &other) throw() {
    this->value = other.value;
  }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;

class TESBoundObject : public TESForm {};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceData[0xc0 - 0x30];
  NiPoint3 angle;
  float scale;
  NiPoint3 location;
  float positionPad;
  TESBoundObject *pObjectReference;
};

template <class T> class NiPointer {
public:
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = ptr;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      ptr = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  T *ptr;
};

extern const ObjectHandle BSUntypedPointerHandle_21_5_hNull;
struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> HandleType;
  static bool GetSmartPointer(HandleType &aHandle,
                              NiPointer<T> &spSmartPointerOut);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    HandleType &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned value = aHandle.value;
  if (value) {
    const unsigned iIndex = value & 0x1fffff;
    const unsigned iAge = value & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.ptr->refCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
      aHandle.value = BSUntypedPointerHandle_21_5_hNull.value;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.ptr != 0;
}

struct BSTSmartPointerIntrusiveRefCount;
class BSIntrusiveRefCounted {
public:
  virtual void DeleteThis(unsigned int auiFlags) throw();
  long refCount;
};
class BSPathingSolution : public BSIntrusiveRefCounted {};
class PathingRequest : public BSPathingSolution {};

template <class T, class Policy> class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer() throw() : ptr(0) {}
  ~BSTSmartPointer() throw() {
    T *p = ptr;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
      p->DeleteThis(1);
  }
  void Reset() throw() {
    T *old = ptr;
    if (old) {
      ptr = 0;
      if (_InterlockedDecrement(&old->refCount) == 0)
        old->DeleteThis(1);
    }
  }
};


class Actor : public TESObjectREFR {
public:
  bool GetFlag(unsigned bit) const { return (m_uFlags >> bit) & 1; }
  char actorData[0x2d0 - 0xe8];
  unsigned m_uFlags;
  char pad2d4[0x300 - 0x2d4];
  AIProcess *pCurrentProcess;
};

extern bool Actor_GetCurrentPathingRequest(
    const Actor *self,
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>
        &aspRetPathingSolution) throw();
extern bool Actor_IsPathingComplete(const Actor *self) throw();

class BGSProcessContext {
public:
  struct Data {
    Actor *pActor;
  } *pData;
  void SetNodeSucceeded() throw();
};

class AITimeStamp {
public:
  float fTime;
};
class TESIdleForm;

class BGSProcedureUseIdleMarkerExecState {
public:
  void *vtbl;
  void *sinkVtbl;
  bool bNewPackage;
  ObjectHandle hActorRef;
  ObjectHandle hTarget;
  TESIdleForm *pCurrentIdle;
  int iPackageIdleNumber;
  BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount>
      spPathRequest;
  AITimeStamp AllowIdleTimer;
  int PathingFailedCounter;
  bool bSkipMovement;

protected:
  void UpdateAtTarget(BGSProcessContext &arContext) throw();
};

class BGSIdleCollection {
public:
  void *methods;
  unsigned char cIdleFlags, cIdleCount;
  enum PICK_TYPE { Random, Sequential };
  PICK_TYPE GetPickType();
};
class BGSIdleMarker : public TESBoundObject {
public:
  char modelData[0xb8 - sizeof(TESBoundObject)];
  BGSIdleCollection idles;
  char idleData[0xd8 - 0xb8 - sizeof(BGSIdleCollection)];
  BGSKeyword *pAnimArchetype, *pAnimFlavor;
};
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  explicit BSScrapArray(unsigned reserve) {
    size = 0;
    InitialReserve(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this),
                   reserve, sizeof(T));
  }
  ~BSScrapArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
  T &operator[](unsigned i) { return static_cast<T *>(data)[i]; }
};
extern unsigned BGSIdleCollection_GetIdlesForActor(BGSIdleCollection *, Actor *, TESObjectREFR *,
                              BSScrapArray<TESIdleForm *> *);
extern float TESObjectREFR_GetDistanceSqFromReference(const TESObjectREFR *, const TESObjectREFR *, bool,
                           bool, bool);
extern bool AIProcess_GetPickNewIdle(const AIProcess *);
extern bool Actor_IsWaitingOnPath(const Actor *);
extern float BSAngleWrapAndAbs(float);
extern bool Actor_RequestRotate(Actor *, float, float);
extern void *BSTSmartPointer_operator_assign_PathingRequest_BSTSmartPointerIntrusiveRefCount_BGSProcedureEscort_2(void *, PathingRequest *);
extern TESIdleForm *AIProcess_GetCurrentProcessIdle(const AIProcess *);
extern bool AIProcess_StopCurrentIdle(AIProcess *, Actor &, bool, bool);
extern unsigned BSRandom_UnsignedInt_uint(unsigned);
extern bool AIProcess_SetupSpecialIdle(AIProcess *, Actor &, int, TESIdleForm *, bool,
                          TESObjectREFR *);
extern void AIProcess_SetIdleTarget(AIProcess *, ObjectHandle);
extern bool ActorUtils_ChangeAnimArchetype(Actor &, const BGSKeyword *);
extern bool ActorUtils_ChangeAnimFlavor(Actor &, const BGSKeyword *);
extern float DEG_TO_RAD_BGSProcedureUseIdleMarker, AITimer_fTimer;
extern SettingT<GameSettingCollection> fAIMarkerDestinationRadius,
    fIdleMarkerAngleTolerance;
extern const float real_ff7fffff;
// src: PC_PDB_2019 0x14070a680
void BGSProcedureUseIdleMarkerExecState::UpdateAtTarget(
    BGSProcessContext &arContext) throw() {
  NiPointer<TESObjectREFR> sptarget;
  BSPointerHandleManagerInterface<TESObjectREFR,
                                  HandleManager>::GetSmartPointer(hTarget,
                                                                  sptarget);
  Actor *actor = arContext.pData->pActor;
  AIProcess *process = actor->pCurrentProcess;
  TESObjectREFR *target = sptarget.ptr;
  if (!target)
    return;
  float radius = fAIMarkerDestinationRadius.uValue.f;
  if (!(TESObjectREFR_GetDistanceSqFromReference(actor, target, false, false, false) > radius * radius)) {
    if ((pCurrentIdle && !AIProcess_GetPickNewIdle(process)) || actor->GetFlag(31) ||
        AllowIdleTimer.fTime - AITimer_fTimer > 0.0f)
      return;
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>
        currentRequest;
    Actor_GetCurrentPathingRequest(actor, currentRequest);
    if (!currentRequest.ptr ||
        (!Actor_IsWaitingOnPath(actor) && Actor_IsPathingComplete(actor))) {
      float tolerance = DEG_TO_RAD_BGSProcedureUseIdleMarker * fIdleMarkerAngleTolerance.uValue.f;
      if (BSAngleWrapAndAbs(target->angle.z - actor->angle.z) > tolerance) {
        if (Actor_RequestRotate(actor, target->angle.z, tolerance)) {
          Actor_GetCurrentPathingRequest(actor, currentRequest);
          BSTSmartPointer_operator_assign_PathingRequest_BSTSmartPointerIntrusiveRefCount_BGSProcedureEscort_2(&spPathRequest,
                        static_cast<PathingRequest *>(currentRequest.ptr));
        }
      } else {
        if (AllowIdleTimer.fTime <= real_ff7fffff)
          AllowIdleTimer.fTime = AITimer_fTimer;
        BGSIdleMarker *marker =
            static_cast<BGSIdleMarker *>(target->pObjectReference);
        bool next = true;
        if (pCurrentIdle) {
          arContext.SetNodeSucceeded();
          if (marker && (marker->idles.cIdleFlags & 4))
            next = false;
        }
        if (AIProcess_GetCurrentProcessIdle(process)) {
          AIProcess_StopCurrentIdle(process, *actor, false, true);
        } else if (next) {
          if (marker->idles.cIdleCount > 0) {
            BSScrapArray<TESIdleForm *> idlearray(10);
            int count =
                BGSIdleCollection_GetIdlesForActor(&marker->idles, actor, target, &idlearray);
            if (count) {
              switch (marker->idles.GetPickType()) {
              case BGSIdleCollection::Random: {
                unsigned chosen = BSRandom_UnsignedInt_uint(count);
                pCurrentIdle = idlearray[chosen];
                iPackageIdleNumber = chosen;
                break;
              }
              case BGSIdleCollection::Sequential:
                if (iPackageIdleNumber != -1 && iPackageIdleNumber + 1 < count)
                  ++iPackageIdleNumber;
                else
                  iPackageIdleNumber = 0;
                pCurrentIdle = idlearray[iPackageIdleNumber];
                break;
              }
              if (pCurrentIdle && !AIProcess_SetupSpecialIdle(actor->pCurrentProcess, *actor,
                                                 53, pCurrentIdle, false, 0))
                pCurrentIdle = 0;
            }
          } else {
            AIProcess_SetIdleTarget(actor->pCurrentProcess, hTarget);
            if (marker->pAnimArchetype) {
              ActorUtils_ChangeAnimArchetype(*actor, marker->pAnimArchetype);
              arContext.SetNodeSucceeded();
            } else if (marker->pAnimFlavor) {
              ActorUtils_ChangeAnimFlavor(*actor, marker->pAnimFlavor);
              arContext.SetNodeSucceeded();
            } else if (!AIProcess_SetupSpecialIdle(actor->pCurrentProcess, *actor, 53, 0,
                                      false, 0))
              pCurrentIdle = 0;
          }
        }
      }
    }
  } else {
    AIProcess_StopCurrentIdle(process, *actor, false, true);
    AIProcess_SetIdleTarget(actor->pCurrentProcess, BSUntypedPointerHandle_21_5_hNull);
    spPathRequest.Reset();
  }
}
}   // namespace ns_BGSProcedureUseIdleMarkerExecState_UpdateAtTarget
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
