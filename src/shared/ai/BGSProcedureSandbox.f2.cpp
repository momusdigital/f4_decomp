// Functions of shared/ai/BGSProcedureSandbox in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <math.h>
#include <cmath>
#include "BSTArray.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <float.h>
#include "shared/HandleManager.h"
#include "BSHandleRefObject.h"
#include "Actor.h"
#include "types/PackageTarget.h"
#include "types/Calendar.h"
#include "shared/IProcedureTreeExecState.h"
#include "types/IPackageDataAIWorldLocationHandle.h"
#include "types/TESObjectCELL.h"
#include "types/BGSWorldLocation.h"
#include "ActorPackage.h"

// @f4 0x1406f3d40  shared/ai/BGSProcedureSandbox.cpp:2690
namespace ns_BGSProcedureSandbox_Process {
// src: PC_PDB_2019 0x1406f3d40

void* PackageDataArray_GetAt_1406c09e0(void* apArray, unsigned int auiIndex, void* apData);

struct PackageParam {
	void* vtbl;
	uint8_t flags;
	uint8_t pad09[7];
	union { float fValue; void* pValue; };
};



class TESQuest;
struct BGSProcessParams {
	Actor* pActor;
	TESQuest* p08;
	void* pData;
	ActorPackage* pPackage;
	void* GetData() const { return pData; }
	Actor* GetActor() const { return pActor; }
};

class IAIWorldLocation {
public:
	virtual void v00(); virtual void Clone(); virtual void RecycleChildren(); virtual void IsInSameSpaceAs();
	virtual void GetRefDistanceSqFrom(); virtual void IsRefAt(); virtual void GetOrientation(); virtual void GetLocationCoord();
	virtual void GetParentCell(); virtual void GetWorldSpace(); virtual void GetOuterBoundRadius(); virtual void GetRadius();
	virtual void IsMobile(); virtual void GetPathingShouldOrientAtEnd(); virtual void GetPreferSoftPathing(); virtual void GetPathingOrientAtEndTolerance();
	virtual void GetWorldLocation(); virtual void IsSpherical(); virtual void GetAsRef();
	virtual bool IsValid();
};

class BGSProcessContext;

class BGSProcedureSandboxExecState {
public:
	uint8_t pad00[0x40];
	IAIWorldLocation* pTarget;
	void* pObject;
	uint8_t pad50[0x14];
	uint32_t uiFlags;
	uint8_t pad68[0xb0 - 0x68];
	float fMinWander;
	float fMaxWander;
	uint8_t padb8[0xd0 - 0xb8];
	float fEnergy;
	float fRadius;
	uint8_t padd8[0xe7 - 0xd8];
	bool bE7;
	uint8_t pade8[2];
	bool bEA;
	bool bEB;
	void Process(BGSProcessContext& arContext);
};

class BGSProcessContext { public:
	BGSProcessParams& rParams;
	BGSProcedureSandboxExecState& rExecState;
	bool bNodeDone;
	bool bNodeSucceeded;
	bool bSuccessCompletesPackage;
};

extern const float fAIWanderDefaultMinDist_uValue_str;
extern const float fSandboxCylinderTop_uValue_str;
extern const float fSandboxCylinderBottom_uValue_str;


class BGSProcedureSandbox {
public:
	virtual void v00(); virtual void Copy(); virtual void Compare(); virtual void Save();
	virtual void Load(); virtual void InitItem(); virtual void Validate(); virtual void ValidateExecState();
	virtual void CreateExecState();
	virtual void Base_Process(BGSProcessContext& arContext) const;
	virtual void InitActorLocation(); virtual void InitActorAnimPose();
	virtual void Process(BGSProcessContext& arContext) const;

	void* ParamArray;

	bool GetBool(unsigned int i, BGSProcessContext& c) const {
		PackageParam* p = (PackageParam*)PackageDataArray_GetAt_1406c09e0((void*)&ParamArray, i, c.rParams.GetData());
		return p ? (bool)((p->flags >> 1) & 1) : false;
	}
	bool GetBool(unsigned int i, BGSProcessContext& c, bool d) const {
		PackageParam* p = (PackageParam*)PackageDataArray_GetAt_1406c09e0((void*)&ParamArray, i, c.rParams.GetData());
		if (p) d = (p->flags >> 1) & 1;
		return d;
	}
	float GetFloat(unsigned int i, BGSProcessContext& c, float d) const {
		PackageParam* p = (PackageParam*)PackageDataArray_GetAt_1406c09e0((void*)&ParamArray, i, c.rParams.GetData());
		if (p) d = p->fValue;
		return d;
	}
	void* GetPtr(unsigned int i, BGSProcessContext& c) const {
		PackageParam* p = (PackageParam*)PackageDataArray_GetAt_1406c09e0((void*)&ParamArray, i, c.rParams.GetData());
		if (p) p = (PackageParam*)p->pValue;
		return p;
	}
};

static inline void SetFlag(uint32_t& f, uint32_t m, bool b) {
	if (b) f |= m; else f &= ~m;
}

void BGSProcedureSandbox::Process(BGSProcessContext& arContext) const
{
	BGSProcedureSandboxExecState& rState = arContext.rExecState;
	if (GetBool(3, arContext))
		arContext.rParams.pPackage->iModifiedInterruptFlag |= 2;
	if (rState.pTarget && rState.pTarget->IsValid()) {
		if (GetBool(1, arContext)) rState.uiFlags |= 1; else rState.uiFlags &= ~1;
		if (GetBool(2, arContext)) rState.uiFlags |= 2; else rState.uiFlags &= ~2;
		if (GetBool(4, arContext)) rState.uiFlags |= 8; else rState.uiFlags &= ~8;
		if (GetBool(5, arContext)) rState.uiFlags |= 0x10; else rState.uiFlags &= ~0x10;
		if (GetBool(9, arContext, (bool)((rState.uiFlags >> 4) & 1))) rState.uiFlags |= 0x40; else rState.uiFlags &= ~0x40;
		if (GetBool(6, arContext)) rState.uiFlags |= 0x20; else rState.uiFlags &= ~0x20;
		rState.bE7 = GetBool(7, arContext);
		rState.fEnergy = GetFloat(8, arContext, (float)arContext.rParams.GetActor()->GetActorBaseEnergyLevel());
		rState.fRadius = GetFloat(10, arContext, fAIWanderDefaultMinDist_uValue_str);
		rState.bEB = GetBool(11, arContext);
		rState.bEA = GetBool(12, arContext);
		rState.pObject = GetPtr(13, arContext);
		rState.fMinWander = std::abs(GetFloat(14, arContext, fSandboxCylinderTop_uValue_str));
		rState.fMaxWander = -std::abs(GetFloat(15, arContext, fSandboxCylinderBottom_uValue_str));
		rState.Process(arContext);
	} else {
		Base_Process(arContext);
		if (rState.pTarget && rState.pTarget->IsValid())
			rState.Process(arContext);
	}
}
}   // namespace ns_BGSProcedureSandbox_Process

// @f4 0x1406f79b0  shared/ai/BGSProcedureSandbox.cpp:681
namespace ns_BGSProcedureSandboxExecState_ShouldPickNewProcedure {
class Actor;

class TESObjectREFR;

template <class T> class NiPointer {
public:
  NiPointer() throw() : m_pObject(nullptr) {}
  ~NiPointer() throw() {
    if (m_pObject) {
      m_pObject->DecRefCount();
    }
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject) {
        apObject->IncRefCount();
      }
      m_pObject = apObject;
      if (pOld) {
        pOld->DecRefCount();
      }
    }
    return *this;
  }
  void reset() {
    if (m_pObject) {
      NiPointer previous;
      previous.m_pObject = m_pObject;
      m_pObject = nullptr;
    }
  }
  T *operator->() const { return m_pObject; }
  operator T *() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) throw()
      : iBits(aRhs.iBits) {}
  unsigned int iBits;
};

template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle() {}
  template <class U>
  BSPointerHandle(const BSPointerHandle<U, Handle> &rhs) : Handle(rhs) {}
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;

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
                  NiPointer<T> &spSmartPointerOut) throw();
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut) throw();
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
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
      spSmartPointerOut = nullptr;
    }
  } else {
    spSmartPointerOut.reset();
  }
  return spSmartPointerOut.m_pObject != nullptr;
}

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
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
      spSmartPointerOut = nullptr;
    }
  } else {
    spSmartPointerOut.reset();
  }
  return spSmartPointerOut.m_pObject != nullptr;
}

typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ReferenceHandle;
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    ReferenceManager;
class MarkerUserPointer : public NiPointer<TESObjectREFR> {
public:
  explicit MarkerUserPointer(const ReferenceHandle handle) {
    ReferenceManager::GetSmartPointer(handle, *this);
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  ActorHandle GetMarkerUser(unsigned, bool) const;
};
class ActorState {
public:
  virtual void unresolved_vfunc_0();
  virtual void DoGetNumericID();
  virtual void DoGetPathingLocation();
  virtual void DoGetLocation();
  virtual void DoGetEulerAngles();
  virtual void DoGetMovementSpeed();
  virtual void DoGetAnimationSpeed();
  virtual void DoGetCurrentSpeed();
  virtual void DoGetRotationSpeed();
  virtual void DoGetMovementRotation();
  virtual void DoGetCurrentMaxSpeeds();
  virtual void DoGetMovementRadius();
  virtual void DoGetMovementWidth();
  virtual void DoGetMovementLength();
  virtual void DoGetMovementHeight();
  virtual void DoGetMovementPitch();
  virtual void DoGetLookingHeight();
  virtual void DoGetPathingRadius();
  virtual void DoMakeDefaultMovementParameters();
  virtual void DoGetDefaultMovementParameters();
  virtual void DoGetFlightAngleGain();
  virtual void DoGetCharacterState();
  virtual void DoGetUseVelocityObstacles();
  virtual void DoGetCollisionFilter();
  virtual void DoCanRotate();
  virtual void DoUpdatePathingRequest();
  virtual void DoGetFaceTargetSource();
  virtual void DoGetFaceTargetAllowRoll();
  virtual void DoShouldDecelerateToStop();
  virtual void DoGetMaxAngles();
  virtual void DoGetLookingLocation();
  virtual void DoGetSprinting();
  virtual void DoIsHovering();
  virtual void SetWeaponMagicDrawn();
  virtual void SetWeaponState();
  virtual void DoSetSitSleepState();
  virtual unsigned GetSitSleepState() const;
};
class Actor : public TESObjectREFR {
public:
  char referenceAndMagicTarget[0x128 - sizeof(TESObjectREFR)];
  ActorState state;
  void StopInteractingQuick(bool, bool, bool);
};
extern Calendar *BSTSingletonSDMBase_pinstanceS_Calendar;
extern float Calendar_GetHour(const Calendar *);
extern bool Actor_IsPathing(const Actor *);
extern bool Actor_GetCurrentPathfindingGoal_NiPoint3(Actor *, NiPoint3 &);
extern float TESObjectREFR_GetDistanceSqFromPoint(const TESObjectREFR *, const NiPoint3 &);
extern ActorHandle hPlayer_2;
extern unsigned BSUntypedPointerHandle_21_5_hNull;
extern float fSandboxGoalTooCloseToPlayer_uValue_str;
extern const float real_41c00000;
extern int BGSProcedureSandboxExecState_ProceduresForActivities[];
struct AITimeStamp {
  float fTimeStamp;
  AITimeStamp() : fTimeStamp(-FLT_MAX) {}
};
template <class T> struct SandboxArray : BSTArrayHeapAllocator, BSTArrayBase {};
class BGSProcedureSandboxExecState {
public:
  void *vftable;
  unsigned eState;
  SandboxArray<struct SandBoxTarget> PotentialTargets;
  SandboxArray<struct SandboxFurnitureInfo> PotentialFurnitures;
  const class IAIWorldLocation *pLocation;
  const class PackageTarget *pAllowedTargets;
  class BSPathingRequest *spPathRequest;
  class BSActorPathingMessageQueue *spPathToFurnitureQueue;
  int iNumPendingPathRequests;
  unsigned uiBitFlag;
  int eProcedure;
  IProcedureTreeExecState* pProcedureExecState;
  char TargetWrapper[32];
  float fProcedureDuration, fLastTimeChanged;
  AITimeStamp NextTimeToChangeLocations, NextTimeToScanWorld,
      AtLocationLongEnough;
  int iIdleMarkers;
  float HeightUp, HeightDown;
  ReferenceHandle hCurrentTargetObject;
  unsigned char cCurrentTargetMarker;
  ReferenceHandle hPrevTargetObject;
  unsigned iActivityStartDay;
  float fActivityStartHour, fActivityDuration, fEnergy, fMinWanderDist;
  int eActivity;
  unsigned char ucProcedureWeight[7];
  bool bStarted, bShouldPickNewProcedure, bChair, bBed, bWanderPreferred,
      bMightHaveNextLocation, bReservationWasStolen;
  bool hasFurnitureForActivity() const {
    switch (eActivity) {
    case 0:
      return bBed;
    case 1:
    case 2:
    case 3:
      return bChair;
    default:
      return false;
    }
  }

  bool flag(unsigned n) const { return ((uiBitFlag >> n) & 1) != 0; }
  bool MatchesActivity(int desired) const {
    if (eProcedure != desired && (eProcedure != 2 || desired != 3))
      return false;
    return true;
  }

protected:
  bool IsActivityFinished(bool *);
  bool IsActivityActive() const;
  bool ShouldPickNewProcedure(Actor *apActor) throw();
};
// src: PC_PDB_2019 0x1406f79b0
bool BGSProcedureSandboxExecState::ShouldPickNewProcedure(
    Actor *apActor) throw() {
  bool lostFurniture = false;
  if (bBed && !flag(1)) {
    bBed = false;
    lostFurniture = true;
  }
  if (bChair && !flag(4) && !flag(0)) {
    bChair = false;
    lostFurniture = true;
  }
  if (!bReservationWasStolen) {
    NiPointer<TESObjectREFR> sptarget;
    ReferenceManager::GetSmartPointer(hCurrentTargetObject, sptarget);
    if (sptarget) {
      MarkerUserPointer spmarkerUser(
          sptarget->GetMarkerUser(cCurrentTargetMarker, false));
      if (spmarkerUser && spmarkerUser.m_pObject != apActor) {
        bReservationWasStolen = true;
        Actor *actor = spmarkerUser->cFormType == 65
                           ? static_cast<Actor *>(spmarkerUser.m_pObject)
                           : 0;
        if (actor) {
          unsigned state = actor->state.GetSitSleepState();
          if (state == 3 || state == 7)
            apActor->StopInteractingQuick(true, true, true);
        }
      }
    }
  }
  if (Actor_IsPathing(apActor)) {
    NiPoint3 goalPt;
    if (Actor_GetCurrentPathfindingGoal_NiPoint3(apActor, goalPt)) {
      float distance = fSandboxGoalTooCloseToPlayer_uValue_str;
      NiPointer<Actor> spPlayer;
      ActorManager::GetSmartPointer(hPlayer_2, spPlayer);
      if (spPlayer && TESObjectREFR_GetDistanceSqFromPoint(spPlayer, goalPt) < distance * distance)
        bReservationWasStolen = true;
    }
  }
  if (lostFurniture || bReservationWasStolen) {
    hPrevTargetObject.iBits = BSUntypedPointerHandle_21_5_hNull;
    hCurrentTargetObject.iBits = BSUntypedPointerHandle_21_5_hNull;
    cCurrentTargetMarker = 255;
    NextTimeToScanWorld = AITimeStamp();
    return true;
  }
  if (bShouldPickNewProcedure || eProcedure == -1 || fProcedureDuration <= 0 ||
      !bStarted || IsActivityFinished(0))
    return true;
  if (IsActivityActive() && hasFurnitureForActivity())
    return !MatchesActivity(BGSProcedureSandboxExecState_ProceduresForActivities[eActivity]);
  bool result = false;
  float elapsed = Calendar_GetHour(BSTSingletonSDMBase_pinstanceS_Calendar) - fLastTimeChanged;
  if (elapsed < 0)
    elapsed += real_41c00000;
  if (elapsed > fProcedureDuration)
    result = true;
  return result;
}
}   // namespace ns_BGSProcedureSandboxExecState_ShouldPickNewProcedure

// @f4 0x1406f3470  shared/ai/BGSProcedureSandbox.cpp:2564
namespace ns_BGSProcedureSandbox_InitExecState {
// src: PC_PDB_2019 0x1406f3470

class Actor
{
public:
    int32_t Actor_GetActorBaseEnergyLevel();
};

class BGSPackage;

// One package data value: bools keep their value in bit 1 of the flags byte, numbers and forms at +0x10.
struct PackageDataValue
{
    bool GetBool() const
    {
        return (flags >> 1) & 1;
    }

    void* vtable;
    uint8_t flags;
    uint8_t padding09[7];
    union
    {
        float number;
        void* object;
    };
};

class TESQuest;
struct BGSProcessParams
{
    Actor* actor;
    TESQuest* target;
    BGSPackage* package;
};

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() { this->handle = 0; }
};

class ExtraDataList;

// The 0x20 handle-reference base of a reference: a vtable (DeleteThis at slot 1) and the handle/reference count.
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
        {
            DeleteThis();
        }
    }

    volatile long refCount;
};

struct PatrolRefData
{
    float idleTime;
};

class ExtraDataList
{
public:
    class TESObjectREFR* ExtraDataList_GetLinkedRef(class BGSKeyword* keyword, bool allowCleared) const;
    PatrolRefData* ExtraDataList_GetPatrolRefData() const;
};

class TESObjectREFR
{
public:
    static TESObjectREFR* FromHandleRef(NiRefObject* object)
    {
        return reinterpret_cast<TESObjectREFR*>(reinterpret_cast<uint8_t*>(object) - 0x20);
    }

    uint8_t unknown00[0x20];
    NiRefObject handleRef;
    uint8_t unknown30[0x100 - 0x30];
    ExtraDataList* extraList;
};

// An owning reference pointer; the reference count lives in the handle-reference base.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    NiPointer& operator=(T* object)
    {
        if (m_pObject != object)
        {
            if (object)
            {
                _InterlockedIncrement(&object->handleRef.refCount);
            }
            T* previous = m_pObject;
            m_pObject = object;
            if (previous)
            {
                previous->handleRef.DecRefHandle();
            }
        }
        return *this;
    }

    T* m_pObject;
};

// One slot of the global handle table: the age and in-use bits, and the object's handle-reference base.
struct HandleEntry
{
    uint32_t bits;
    NiRefObject* object;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];


template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer)
{
    const uint32_t value = handle.handle;
    if (value == 0)
    {
        pointer = 0;
        return false;
    }

    const uint32_t index = value & 0x1fffff;
    const HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
    pointer = entry.object ? T::FromHandleRef(entry.object) : 0;
    if ((entry.bits & 0x4000000) != 0 && (entry.bits & 0x3e00000) == (value & 0x3e00000) &&
        (static_cast<uint32_t>(pointer.m_pObject->handleRef.refCount) >> 11) == index)
    {
        return true;
    }
    pointer = 0;
    return false;
}

inline NiPointer<TESObjectREFR> GetReferencePointer(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> pointer;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, pointer);
    return pointer;
}

class TESWorldSpace;

// The location a procedure works around (slot order from the game's location vtables).
class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation();
    virtual IAIWorldLocation* Clone() const = 0;
    virtual void RecycleChildren() const = 0;
    virtual bool IsRefInSameSpace(TESObjectREFR* ref) const = 0;
    virtual float GetRefDistanceSqFrom(TESObjectREFR* ref) const = 0;
    virtual bool IsRefAt(TESObjectREFR* ref) const = 0;
    virtual float GetRadius() const = 0;
    virtual const NiPoint3* GetCenter() const = 0;
    virtual TESObjectCELL* GetParentCell() const = 0;
    virtual TESWorldSpace* GetWorldSpace() const = 0;
    virtual float GetOuterBoundRadius() const = 0;
    virtual float GetInnerRadius() const = 0;
    virtual bool IsMobile() const = 0;
    virtual bool GetPathingShouldOrientAtEnd() const = 0;
    virtual bool GetUseCenter() const = 0;
    virtual float GetHeading() const = 0;
    virtual bool GetWorldLocation(BGSWorldLocation& location) const = 0;
    virtual bool CanBeReached() const = 0;
    virtual BSPointerHandle<TESObjectREFR> GetReference() const = 0;
    virtual bool IsValid() const = 0;
};


struct PatrolIdleTime
{
    float seconds;
};

struct SandboxExecState
{
    void* vtable;
    uint8_t unknown08[0x38];
    const IAIWorldLocation* location;
    void* useFurniture;
    uint8_t unknown50[0x14];
    uint32_t flags;
    uint8_t unknown68[0x38];
    PatrolIdleTime patrolIdle;
    uint8_t unknownA4[0xc];
    float minWanderRadius;
    float maxWanderRadius;
    uint8_t unknownB8[0x18];
    float energy;
    float searchRadius;
    uint8_t unknownD8[0xf];
    bool preferPreferredPath;
    bool hasPatrolIdle;
    uint8_t unknownE9;
    bool noIdleChatter;
    bool joinScenes;

    void SetFlag(uint32_t flag, bool value)
    {
        if (value)
        {
            flags |= flag;
        }
        else
        {
            flags &= ~flag;
        }
    }
    bool GetFlag(uint32_t flag) const
    {
        return (flags & flag) != 0;
    }
};

class BGSProcessContext
{
public:
    void BGSProcessContext_SetNodeFailed();
    BGSPackage* GetPackage() const
    {
        return rParams.package;
    }

    BGSProcessParams& rParams;
    SandboxExecState& rExecState;
};

class BGSSceneFillerSingleton
{
public:
    void BGSSceneFillerSingleton_RegisterSceneFiller(Actor& actor);
};

extern BGSSceneFillerSingleton* BSTSingletonSDMBase_pinstanceS_BGSSceneFillerSingleton;
extern float fAIWanderDefaultMinDist_uValue_str;
extern float fSandboxCylinderTop_uValue_str;
extern float fSandboxCylinderBottom_uValue_str;
extern float AITimer_fTimer;

struct ParameterArray
{
    const PackageDataValue* BGSProcedureBase_ParameterArray_GetParam_2(uint32_t index, BGSPackage* package) const;

    bool GetBool(uint32_t index, const BGSProcessContext& context, bool defaultValue) const
    {
        const PackageDataValue* value = BGSProcedureBase_ParameterArray_GetParam_2(index, context.GetPackage());
        return value ? value->GetBool() : defaultValue;
    }
    float GetFloat(uint32_t index, const BGSProcessContext& context, float defaultValue) const
    {
        const PackageDataValue* value = BGSProcedureBase_ParameterArray_GetParam_2(index, context.GetPackage());
        return value ? value->number : defaultValue;
    }
    void* GetObject(uint32_t index, const BGSProcessContext& context) const
    {
        const PackageDataValue* value = BGSProcedureBase_ParameterArray_GetParam_2(index, context.GetPackage());
        return value ? value->object : 0;
    }

    void* data;
};

class BGSProcedureBase
{
public:
    IPackageDataAIWorldLocationHandle* BGSProcedureBase_AllocateLocation(BGSProcessContext& context, uint32_t index, const IAIWorldLocation*& location) const;

    void* vtable;
    ParameterArray params;
};

class BGSProcedureSandbox : public BGSProcedureBase
{
public:
    void InitExecState(BGSProcessContext& arContext) const;
};

void BGSProcedureSandbox::InitExecState(BGSProcessContext& arContext) const
{
    SandboxExecState& state = arContext.rExecState;
    Actor* actor = arContext.rParams.actor;
    if (state.location && state.location->IsValid())
    {
        return;
    }

    BGSProcedureBase_AllocateLocation(arContext, 0, state.location);
    if (!state.location || !state.location->IsValid())
    {
        arContext.BGSProcessContext_SetNodeFailed();
        return;
    }

    state.SetFlag(0x1, params.GetBool(1, arContext, false));
    state.SetFlag(0x2, params.GetBool(2, arContext, false));
    state.SetFlag(0x8, params.GetBool(4, arContext, false));
    state.SetFlag(0x10, params.GetBool(5, arContext, false));
    state.SetFlag(0x40, params.GetBool(9, arContext, state.GetFlag(0x10)));
    state.SetFlag(0x20, params.GetBool(6, arContext, false));
    state.preferPreferredPath = params.GetBool(7, arContext, false);
    state.energy = params.GetFloat(8, arContext, static_cast<float>(actor->Actor_GetActorBaseEnergyLevel()));
    state.searchRadius = params.GetFloat(10, arContext, fAIWanderDefaultMinDist_uValue_str);
    state.joinScenes = params.GetBool(11, arContext, false);
    state.noIdleChatter = params.GetBool(12, arContext, false);
    state.useFurniture = params.GetObject(13, arContext);
    state.minWanderRadius = fabsf(params.GetFloat(14, arContext, fSandboxCylinderTop_uValue_str));
    state.maxWanderRadius = -fabsf(params.GetFloat(15, arContext, fSandboxCylinderBottom_uValue_str));

    if (state.joinScenes)
    {
        BSTSingletonSDMBase_pinstanceS_BGSSceneFillerSingleton->BGSSceneFillerSingleton_RegisterSceneFiller(*actor);
    }

    state.hasPatrolIdle = false;
    NiPointer<TESObjectREFR> sploc = GetReferencePointer(state.location->GetReference());
    TESObjectREFR* ref = sploc.m_pObject;
    if (ref)
    {
        if (ref->extraList->ExtraDataList_GetLinkedRef(0, true))
        {
            const PatrolRefData* patrol = ref->extraList->ExtraDataList_GetPatrolRefData();
            if (patrol)
            {
                PatrolIdleTime idle = { AITimer_fTimer + patrol->idleTime };
                state.hasPatrolIdle = true;
                state.patrolIdle = idle;
            }
        }
        ref->handleRef.DecRefHandle();
    }
}
}   // namespace ns_BGSProcedureSandbox_InitExecState
