// Functions of game/ai/combat/CombatAimController in the original source (src: PDB 1.10.155).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <float.h>
#include "MemoryManager.h"
#include <stdint.h>
#include <new>
#include "NiRefObject.h"
#include <string.h>
#include "NiPoint2.h"
#include "TESForm.h"
#include "BSFixedString.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "Actor.h"
#include "AITimer.h"
#include "BSTArray.h"
#include <atomic>
#include "BSSpinLock.h"
#include <DirectXMath.h>
#include "shared/Collector.h"
#include "shared/EntryManager.h"
#include "shared/Form.h"
#include "shared/HandleManager.h"
#include "shared/HandleOwner.h"
#include "shared/InstancePool.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/PoolState.h"
#include "shared/Registrant.h"
#include "shared/BGSEquipIndex.h"
#include "shared/CombatTargetPtrProxy.h"
#include "NiPointer.h"
#include "shared/CombatAimControllerBase.h"
#include "shared/HandleRefObject.h"
#include "shared/CombatObjectBase.h"
#include "BSPointerHandle.h"
#include "shared/ActorStance.h"
#include "NiAVObject.h"
#include "BSTArray_inst.h"
#include "shared/BSTDerivedCreator.h"
#include "fields/CombatProjectileAimController.h"
#include "types/TESObjectCELL.h"
#include "types/CombatState.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/Projectile.h"
#include "types/CombatObjectSaveLoadManager.h"
#include "types/CombatController.h"
#include "enums/ACTOR_LOS_LOCATION.h"
#include "enums/BSContainer.h"
#include "enums/DETECTION_PRIORITY.h"

// @f4 0x140fef050  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatAimController_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool CombatAimController_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatAimController_lambda_3917b636_operator_call

// @f4 0x140fef0a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatAimController_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatAimController_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_CombatAimController_lambda_4b841932_operator_call

// @f4 0x140fef280  game/ai/combat/CombatAimController.cpp:143
namespace ns_CombatAimController_dtor {
extern "C" void* CombatAimController_vftable;
extern "C" void* CombatAimControllerBase_vftable;
extern "C" void CombatController_RemoveAimController(void* ptr, void* self);
extern "C" void CombatObjectBase_dtor(void* self);

extern "C" void CombatAimController_dtor(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    *reinterpret_cast<void**>(p) = &CombatAimController_vftable;
    void* field = *reinterpret_cast<void**>(p + 0x10);
    if (field != nullptr) {
        CombatController_RemoveAimController(field, self);
    }
    *reinterpret_cast<void**>(p) = &CombatAimControllerBase_vftable;
    CombatObjectBase_dtor(self);
}
}   // namespace ns_CombatAimController_dtor

// @f4 0x140fef450  game/ai/combat/CombatAimController.cpp:101
namespace ns_CombatAimController_CheckAim_NiPoint3 {
class CombatAimController;

bool CombatAimController_CheckAim(const CombatAimController*)
{
    return true;
}
}   // namespace ns_CombatAimController_CheckAim_NiPoint3

// @f4 0x140fef460  game/ai/combat/CombatAimController.cpp:102
namespace ns_CombatAimController_CheckAim_NiPoint3_2 {
class CombatAimController;

bool CombatAimController_CheckAim_2(const CombatAimController*)
{
    return true;
}
}   // namespace ns_CombatAimController_CheckAim_NiPoint3_2

// @f4 0x140fef470  game/ai/combat/CombatAimController.cpp:103
namespace ns_CombatAimController_CheckAim_ActorStance_NiPoint3 {
class CombatAimController;

class CombatAimController
{

public:
	virtual void V0();
	virtual void DeleteThis();
	virtual void GetObjectType();
	virtual void SaveGame();
	virtual void LoadGame();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9(unsigned __int64);
};

void CombatAimController_CheckAim_ActorStance(CombatAimController* apThis, void*, unsigned __int64 arLocation)
{
	apThis->V9(arLocation);
}
}   // namespace ns_CombatAimController_CheckAim_ActorStance_NiPoint3

// @f4 0x140fef480  game/ai/combat/CombatAimController.cpp:104
namespace ns_CombatAimController_CheckAim_ActorStance_NiPoint3_2 {
class CombatAimController;

class CombatAimController
{

public:
	virtual void V0();
	virtual void DeleteThis();
	virtual void GetObjectType();
	virtual void SaveGame();
	virtual void LoadGame();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8(unsigned __int64, unsigned __int64);
};

void CombatAimController_CheckAim_ActorStance_2(CombatAimController* apThis, void*, unsigned __int64 arLocation, unsigned __int64 arTargetLocation)
{
	apThis->V8(arLocation, arTargetLocation);
}
}   // namespace ns_CombatAimController_CheckAim_ActorStance_NiPoint3_2

// @f4 0x140fef4a0  game/ai/combat/CombatAimController.cpp:105
namespace ns_CombatAimController_CheckAim_TESObjectREFR {
class CombatAimController;
struct Arg3;

class CombatAimController
{

public:
	virtual void V0();
	virtual void DeleteThis();
	virtual void GetObjectType();
	virtual void SaveGame();
	virtual void LoadGame();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8(unsigned __int64, void*);
};

struct Memberd0_Arg3
{
	char data[0x8];
};

struct Arg3
{
	char pad00[0xd0];
	Memberd0_Arg3 kd0;
};

void CombatAimController_CheckAim_TESObjectREFR(CombatAimController* apThis, void*, unsigned __int64 arLocation, Arg3* arTarget)
{
	apThis->V8(arLocation, &arTarget->kd0);
}
}   // namespace ns_CombatAimController_CheckAim_TESObjectREFR

// @f4 0x140fef4c0  game/ai/combat/CombatAimController.cpp:106
namespace ns_CombatAimController_CheckExactAim {
class CombatAimController;

class CombatAimController
{

public:
	virtual void V0();
	virtual void DeleteThis();
	virtual void GetObjectType();
	virtual void SaveGame();
	virtual void LoadGame();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8(unsigned __int64, unsigned __int64);
};

void CombatAimController_CheckExactAim(CombatAimController* apThis, void*, unsigned __int64 arLocation, void*, unsigned __int64 arAimLocation)
{
	apThis->V8(arLocation, arAimLocation);
}
}   // namespace ns_CombatAimController_CheckExactAim

// @f4 0x140fef4e0  game/ai/combat/CombatAimController.cpp:150
namespace ns_CombatAimController_SetAim {
extern float AITimer_fTimer;

struct CombatAimController {
    void CombatAimController_SetAim(const NiPoint3& position);

    uint8_t unk00[0x18];
    NiPoint3 position;
    uint8_t unk24[0x10];
    volatile uint32_t flags;
    float UpdateTimer_fStartTime;
    float UpdateTimer_fTargetTime;
};

// Sets a new target position and restarts the timer.
void CombatAimController::CombatAimController_SetAim(const NiPoint3& arAimLocation) {
    position = arAimLocation;
    float now = AITimer_fTimer;
    UpdateTimer_fTargetTime = 0.0f;
    UpdateTimer_fStartTime = now;
    flags |= 1;
}
}   // namespace ns_CombatAimController_SetAim

// @f4 0x140fef510  game/ai/combat/CombatAimController.cpp:159
// Clears the low bit of the flag word at +0x34.

class FlagWordHolder
{
public:
    void CombatAimController_ClearAim();

    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1c;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2c;
    unsigned int unk30;
    unsigned int flags;
};

void FlagWordHolder::CombatAimController_ClearAim()
{
    flags &= 0xfffffffe;
}

// @f4 0x140fef520  game/ai/combat/CombatAimController.cpp:210
namespace ns_CombatAimController_CalculatePriority {

class CombatController;
class CombatAimController : public CombatAimControllerBase
{
public:
    enum PRIORITY : int
    {
        VERY_LOW = 1
    };

    CombatController* pCombatController;
    float AimLocation[3];
    uint32_t hTarget;
    PRIORITY ePriority;
    PRIORITY eCurrentPriority;
    uint32_t uiOwnerID;
    uint32_t Flags;
    uint8_t pad3c[4];
    uint64_t UpdateTimer;

    unsigned int CalculatePriority(PRIORITY aePriority) const;
};

// src: PC_PDB_2019 0x140fef520
unsigned int CombatAimController::CalculatePriority(PRIORITY aePriority) const
{
    unsigned int flags = Flags;
    bool bonus = ((unsigned char)(flags >> 6) & 1) && !((unsigned char)(flags >> 13) & 1);
    unsigned int result;
    if (aePriority > 0)
    {
        unsigned int bit2 = (unsigned char)(flags >> 2) & 1;
        unsigned char bit8 = (unsigned char)(flags >> 8) & 1;
        unsigned int both = (flags & 0xc) == 0xc;
        result = (both << 2) + (bit8 << 1) + bit2 + (((unsigned char)bonus) << 24) + (aePriority << 16);
    }
    else
    {
        result = 0;
    }
    return result;
}
}   // namespace ns_CombatAimController_CalculatePriority

// @f4 0x140fef590  game/ai/combat/CombatAimController.cpp:107
namespace ns_CombatAimController_Update {
struct CombatAimController;

struct CombatAimController
{
	char pad00[0x38];
	float UpdateTimer_fStartTime;
	unsigned int UpdateTimer_fTargetTime;
};

extern float AITimer_fTimer;

void CombatAimController_Update(CombatAimController* apThis)
{
	float v0 = AITimer_fTimer;
	apThis->UpdateTimer_fTargetTime = 0;
	apThis->UpdateTimer_fStartTime = v0;
}
}   // namespace ns_CombatAimController_Update

// @f4 0x140fef5b0  game/ai/combat/CombatAimController.cpp:220
namespace ns_CombatAimController_HasTargetLOS {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject() throw();
  virtual void DeleteThis() throw();
  long refCount;
  void Release() throw() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0xb8 - 0x30];
  TESObjectCELL *parentCell;
  char transformState[0x10];
};
enum DETECTION_PRIORITY { DETECTION_PRIORITY_LOW = 0, DETECTION_PRIORITY_HIGH = 3 };
class Actor : public TESObjectREFR {
public:
  bool Request360LOS(Actor *apTarget, DETECTION_PRIORITY aePriority) throw();
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}
  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) throw() {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) throw() { value = bits; }
  BSPointerHandle(const BSPointerHandle &h) throw() { value = h.value; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource() throw() : direct(0), handle(0) {}
  ActorSource(Actor *ptr, ActorHandle h) throw()
      : direct(ptr), handle(ptr ? BSUntypedPointerHandle_21_5_hNull : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  explicit ActorRef(const ActorSource &source) throw() {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};
class CombatTargetPtr {
public:
  NiPointer<TESObjectREFR> held;
  TESObjectREFR *ref;
  Actor *pActor;
  CombatTargetPtr(const CombatTargetPtrProxy &) throw();
};
struct CombatController {
  char controllerData[0x48];
  CombatState *pTargetInfo;
  char moreData[0x18];
  ActorHandle hAttacker;
  unsigned hTarget;
  char targetData[0x108];
  Actor *spCachedAttacker;
};
class CombatAimController {
public:
  virtual bool CheckAim(float);
  unsigned references, controllerID;
  CombatController *pCombatController;
  NiPoint3 AimLocation;
  unsigned hTarget, ePriority, eCurrentPriority, uiOwnerID;
  unsigned Flags;
  float UpdateTimer[2];
  CombatTargetPtrProxy GetTarget() const throw();
  ActorSource GetAttacker() const throw() {
    return pCombatController
               ? ActorSource(pCombatController->spCachedAttacker,
                             pCombatController->hAttacker)
               : ActorSource();
  }
  bool HasTargetLOS() const;
};
// src: PC_PDB_2019 0x140fef5b0
bool CombatAimController::HasTargetLOS() const {
  bool los;
  if (hTarget && !(pCombatController && pCombatController->hTarget == hTarget)) {
    ActorRef spattacker(GetAttacker());
    CombatTargetPtr sptarget(GetTarget());
    if (spattacker.actor && sptarget.ref && sptarget.pActor)
      los = spattacker.actor->Request360LOS(sptarget.pActor, DETECTION_PRIORITY_HIGH);
    else
      los = true;
  } else {
    los = pCombatController->pTargetInfo->bTarget360LOS;
  }
  return los;
}
}   // namespace ns_CombatAimController_HasTargetLOS

// @f4 0x140fefc90  game/ai/combat/CombatAimController.cpp:295
namespace ns_CombatAimController_IsTargetObstructed {
struct ActorHandle;

extern "C" {
extern unsigned char BSUntypedPointerHandle_21_5_hNull[];  // null handle bits  // src: PDB 1.10.155
void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(ActorHandle* handle, void* result);  // GetSmartPointer
bool Actor_Request360LOS(Actor* self, Actor* target, int priority);  // Request360LOS
}

// 32-bit pointer handle.  // src: PDB 1.10.155
struct ActorHandle
{
    unsigned int iBits;
};

// Refcounted subobject embedded 0x20 bytes into the game's handle objects.
// src: PDB 1.10.155
struct NiRefObject
{
    virtual void destroying();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};


// Handle plus its resolved object.  // src: PDB 1.10.155
struct AttackerProxy
{
    Actor* pObject;
    ActorHandle hObject;
};

struct TargetProxyPart
{
    TESObjectREFR* pObject;
    ActorHandle hObject;
};


// Smart pointer to a combat target.  // src: PDB 1.10.155
class CombatTargetPtr
{
public:
    TESObjectREFR* spObject;
    TESObjectREFR* pObject;
    Actor* pActor;

    CombatTargetPtr(const CombatTargetPtrProxy& proxy);
};

// Attacker handle with its cached smart pointer.  // src: PDB 1.10.155
struct CombatHandlePtrActor
{
    Actor* spObject;
    Actor* pObject;
};

// Resolved attacker and the handle used to look it up.  // src: reasoned
struct AttackerState
{
    Actor* savedAttacker;
    ActorHandle handle;
};


struct CombatController
{
    char pad0[0x48];
    CombatState* pCombatState;  // src: PDB 1.10.155
    char pad1[0x68 - 0x50];
    ActorHandle hAttacker;  // src: PDB 1.10.155
    ActorHandle hTarget;    // src: PDB 1.10.155
    char pad2[0x178 - 0x70];
    Actor* spCachedAttacker;  // src: PDB 1.10.155
};

struct CombatAimController
{
    char pad0[0x10];
    CombatController* pCombatController;  // src: PDB 1.10.155
    char pad1[0x24 - 0x18];
    ActorHandle hTarget;  // src: PDB 1.10.155
    char pad2[0x40 - 0x28];

    CombatTargetPtrProxy GetTarget() const;  // src: PDB 1.10.155
    bool IsTargetObstructed() const;         // src: PC_PDB_2019 0x140fefc90
};

bool CombatAimController::IsTargetObstructed() const  // src: PC_PDB_2019 0x140fefc90
{
    CombatTargetPtr sptarget(GetTarget());

    unsigned int iBits = hTarget.iBits;
    bool bTargetObstructed;
    if (iBits == 0 ||
        (pCombatController != nullptr && pCombatController->hTarget.iBits == iBits))
    {
        bTargetObstructed = pCombatController->pCombatState->bTargetObstructed;
    }
    else
    {
        CombatHandlePtrActor spattacker;
        Actor* heldActor = nullptr;
        AttackerProxy* pProxy;
        if (pCombatController != nullptr)
        {
            ActorHandle attackerHandle = pCombatController->hAttacker;
            Actor* cached = pCombatController->spCachedAttacker;
            ActorHandle* pHandle = cached != nullptr ? (ActorHandle*)BSUntypedPointerHandle_21_5_hNull : &attackerHandle;
            AttackerProxy first;
            first.pObject = cached;
            first.hObject.iBits = pHandle->iBits;
            pProxy = &first;
        }
        else
        {
            AttackerProxy second;
            second.pObject = heldActor;
            second.hObject.iBits = 0;
            pProxy = &second;
        }

        spattacker.spObject = nullptr;
        AttackerState state;
        state.savedAttacker = pProxy->pObject;
        state.handle.iBits = pProxy->hObject.iBits;
        Actor* attacker = state.savedAttacker;
        unsigned int handleBits = state.handle.iBits;
        Actor* current = state.savedAttacker;
        if (handleBits != 0)
        {
            BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(&state.handle, &spattacker);
            heldActor = spattacker.spObject;
            current = heldActor;
            spattacker.pObject = heldActor;
        }
        else
        {
            spattacker.pObject = current;
        }

        if (current != nullptr && sptarget.pObject != nullptr && sptarget.pActor != nullptr)
            bTargetObstructed = !Actor_Request360LOS(current, sptarget.pActor, DETECTION_PRIORITY_NORMAL);
        else
            bTargetObstructed = false;

        if (heldActor != nullptr)
        {
            NiRefObject* ref = (NiRefObject*)((char*)heldActor + 0x20);
            if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0)
                ref->DeleteThis();
        }
    }

    if (sptarget.spObject != nullptr)
    {
        NiRefObject* ref = (NiRefObject*)((char*)sptarget.spObject + 0x20);
        if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0)
            ref->DeleteThis();
    }
    return bTargetObstructed;
}
}   // namespace ns_CombatAimController_IsTargetObstructed

// @f4 0x140ff01f0  game/ai/combat/CombatAimController.cpp:361
namespace ns_CombatAimController_GetTargetLastVisibleLocation {
struct NiRefObject {
  virtual ~NiRefObject();
  virtual void destroy();
  volatile long count;
  void release() {
    if (!(_InterlockedDecrement(&count) & 0x3ff))
      destroy();
  }
};
struct AITimeStamp {
  float time;
};
enum DETECTION_PRIORITY { DETECTION_PRIORITY_COMBAT = 3 };
class DetectionState {
public:
  char stateData[0x1c];
  NiPoint3 location;
  char timeData[0x18];
  AITimeStamp fLastSeenTime;
};
class TESObjectREFR {
public:
  char formData[0x20];
  NiRefObject handle;
  char refData[0xa0];
  NiPoint3 location;
};
class Actor : public TESObjectREFR {
public:
  DetectionState *RequestDetectionState(Actor *apTarget,
                                         DETECTION_PRIORITY aePriority);
};
extern bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const unsigned &, Actor *&) throw();
struct ActorHandle {
  unsigned value;
  ActorHandle(unsigned v) : value(v) {}
  ActorHandle(const ActorHandle &h) : value(h.value) {}
  operator unsigned() const { return value; }
};
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource() : direct(0), handle(0) {}
  ActorSource(const ActorSource &s) : direct(s.direct), handle(s.handle) {}
  ActorSource(Actor *a, const ActorHandle &h)
      : direct(a), handle(a ? BSUntypedPointerHandle_21_5_hNull : h) {}
};
struct ActorRef {
  Actor *held;
  Actor *actor;
  ActorRef(const ActorSource &source) : held(0) {
    if (source.handle) {
      BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(source.handle.value, held);
      actor = held;
    } else
      actor = source.direct;
  }
};
class CombatTargetPtr {
public:
  TESObjectREFR *held, *ref;
  Actor *pActor;
  CombatTargetPtr(const CombatTargetPtrProxy &);

};
struct CombatState {
  char stateData[0x3c];
  NiPoint3 lastVisibleLocation;
  AITimeStamp fLastVisibleTimeStamp;
};
struct CombatController {
  char controllerData[0x48];
  CombatState *pCombatState;
  char steeringData[0x18];
  unsigned hAttacker;
  unsigned hTarget;
  char targetData[0x108];
  Actor *spCachedAttacker;
};
class CombatAimController {
public:
  virtual bool CheckAim(float);
  unsigned references, controllerID;
  CombatController *pCombatController;
  NiPoint3 AimLocation;
  unsigned hTarget, ePriority, eCurrentPriority, uiOwnerID;
  unsigned Flags;
  float UpdateTimer[2];
  CombatTargetPtrProxy GetTarget() const;
  ActorSource GetAttacker() const {
    return pCombatController
               ? ActorSource(pCombatController->spCachedAttacker,
                             ActorHandle(pCombatController->hAttacker))
               : ActorSource();
  }
  bool GetTargetLastVisibleLocation(NiPoint3 &arLocation) const;
};
extern const float fCombatAimLastSeenLocationTimeLimit_uValue_str;
extern float AITimer_fTimer;
static inline bool IsStale(AITimeStamp stamp) {
  return AITimer_fTimer - stamp.time >= fCombatAimLastSeenLocationTimeLimit_uValue_str;
}
// src: PC_PDB_2019 0x140ff01f0
bool CombatAimController::GetTargetLastVisibleLocation(
    NiPoint3 &arLocation) const {
  bool found = false;
  if (!hTarget || (pCombatController && pCombatController->hTarget == hTarget)) {
    CombatState *state = pCombatController->pCombatState;
    if (!IsStale(state->fLastVisibleTimeStamp)) {
      arLocation = state->lastVisibleLocation;
      found = true;
    }
  } else {
    ActorRef spattacker(GetAttacker());
    Actor *held = spattacker.held;
    Actor *attacker = spattacker.actor;
    {
      CombatTargetPtr sptarget(GetTarget());
      if (attacker && sptarget.ref) {
        DetectionState *state = attacker->RequestDetectionState(
            sptarget.pActor, DETECTION_PRIORITY_COMBAT);
        if (!sptarget.pActor || (state && !IsStale(state->fLastSeenTime))) {
          arLocation = state ? state->location : sptarget.ref->location;
          found = true;
        }
      }
      if (sptarget.held) {
        sptarget.held->handle.release();
        held = spattacker.held;
      }
    }
    if (held)
      held->handle.release();
  }
  return found;
}
}   // namespace ns_CombatAimController_GetTargetLastVisibleLocation

// @f4 0x140ff0a80  game/ai/combat/CombatAimController.cpp:183
namespace ns_CombatAimController_TargetChanged {
class CombatAimController {
public:
    virtual void Slot0() = 0;
    virtual void DeleteThis() = 0;
    virtual void GetObjectType() = 0;
    virtual void SaveGame() = 0;
    virtual void LoadGame() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual void Slot9() = 0;
    virtual void Slot10() = 0;
    virtual void CheckExactAim() = 0;
    virtual void GetTargetLocation() = 0;
    virtual void OnFlagsCleared() = 0;

    uint8_t pad8[0x1c];
    int32_t hTarget;
    uint8_t pad28[0xc];
    uint32_t Flags;
public:
    void TargetChanged();
};

void CombatAimController::TargetChanged()
{
    if (hTarget != 0)
        return;

    uint32_t value = Flags;
    if ((static_cast<uint8_t>(~(value >> 1)) & 1) == 0)
        return;

    uint32_t& flagsRef = Flags;
    flagsRef = value & 0xffffffdf;
    OnFlagsCleared();
}
}   // namespace ns_CombatAimController_TargetChanged

// @f4 0x140ff0ab0  game/ai/combat/CombatAimController.cpp:194
namespace ns_CombatAimController_Register {
class ForwardTarget;

// src: reasoned layout from this function: the owner (a target at +0x10)
struct CombatAimController {
    uint8_t unk00[0x10];
    ForwardTarget* pCombatController;   // 10
    void Register();
};

void CombatController_AddAimController(ForwardTarget* target, CombatAimController* owner);   // the target's handling of the owner

// src: the function's name is not known. Passes the owner to its +0x10 target (CombatController_AddAimController) when it has one.
void CombatAimController::Register()
{
    if (pCombatController) {
        CombatController_AddAimController(pCombatController, this);
    }
}
}   // namespace ns_CombatAimController_Register

// @f4 0x140ff0ad0  game/ai/combat/CombatAimController.cpp:201
namespace ns_CombatAimController_Unregister {
class ForwardTarget;

// src: reasoned layout from this function: the owner (a target at +0x10)
struct CombatAimController {
    uint8_t unk00[0x10];
    ForwardTarget* pCombatController;   // 10
    void Unregister();
};

void CombatController_RemoveAimController(ForwardTarget* target, CombatAimController* owner);   // the target's handling of the owner

// src: the function's name is not known. Passes the owner to its +0x10 target (CombatController_RemoveAimController) when it has one.
void CombatAimController::Unregister()
{
    if (pCombatController) {
        CombatController_RemoveAimController(pCombatController, this);
    }
}
}   // namespace ns_CombatAimController_Unregister

// @f4 0x140ff0af0  game/ai/combat/CombatAimController.cpp:108
namespace ns_CombatAimController_Clone {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState) throw();

// The engine's heap, set up on first use.
inline MemoryManager* GetMemoryManager() throw()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

// How many counted objects exist.
extern long NiRefObject_ms_uiObjects;

// The base of the engine's counted objects.  src: RTTI; member names from Gamebryo
class NiRefObject {
public:
    NiRefObject() throw() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject() throw();

    void* operator new(size_t size) throw() { return GetMemoryManager()->Allocate(size, 0, false); }

    uint32_t m_uiRefCount;
};

class CombatController;
class CombatAimController;
void CombatController_AddAimController(CombatController* controller, CombatAimController* aimController) throw();

// Decides where an actor in combat aims.  src: RTTI
class CombatAimController : public NiRefObject {
public:
    CombatAimController(const CombatAimController& other) throw()
        : combatController(other.combatController),
          aimLocation(other.aimLocation),
          target(other.target),
          priority(other.priority),
          currentPriority(other.currentPriority),
          ownerID(other.ownerID),
          flags(other.flags),
          updateTimer(other.updateTimer)
    {
    }

    CombatAimController* Clone();

    CombatController* combatController;
    NiPoint3 aimLocation;
    uint32_t target;
    uint32_t priority;
    uint32_t currentPriority;
    uint32_t ownerID;
    uint32_t flags;
    uint64_t updateTimer;
};

// Makes a copy of this controller and registers it with the same combat controller.
CombatAimController* CombatAimController::Clone()
{
    CombatAimController* clone = new CombatAimController(*this);
    if (clone->combatController) {
        CombatController_AddAimController(clone->combatController, clone);
    }
    return clone;
}
}   // namespace ns_CombatAimController_Clone

// @f4 0x140ff0bd0  game/ai/combat/CombatAimController.cpp:482
namespace ns_CombatAimController_SaveGame {
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};


// src: PC_PDB_2019
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
};

// src: PC_PDB_2019 (BSHandleRefObject; vtable slots from the code)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits count them)
    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;              // 08
};

// src: PC_PDB_2019
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};


class HandleManager;

// src: PC_PDB_2019 (NiPointer<T>; released explicitly here)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: symbol map (BSPointerHandleManagerInterface<T, HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arPointer);
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// src: reasoned name (a looked-up pointer that holds one handle reference)
template <class T>
struct HandlePointer
{
    T* m_pointer;
};

// src: reasoned name (resolves a handle to a counted pointer)
template <class T>
inline HandlePointer<T> LookupHandle(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle)
{
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > handle = arHandle;
    NiPointer<T> sppointer;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, sppointer);
    HandlePointer<T> result;
    result.m_pointer = sppointer.m_pObject;
    return result;
}

// src: PC_PDB_2019
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* apForm, uint32_t auiFlags);
    void SaveDataEndian(const void* apData, uint32_t auiSize, uint32_t auiElementSize, uint32_t auiFlags);

    // writes count copies of a value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& aValue, uint32_t auiCount = 1)
    {
        for (uint32_t i = 0; i < auiCount; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&aValue, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(aValue);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T aValue)
    {
        const uint32_t uiSize = m_size + sizeof(T);
        if (uiSize > m_capacity)
            ExpandBuffer(uiSize);
        *(T*)(m_buffer + m_size) = aValue;
        m_size = uiSize;
    }

protected:
    void ExpandBuffer(uint32_t auiSize);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019
class NiPoint3
{
public:
    NiPoint3(const NiPoint3& arPoint) : x(arPoint.x), y(arPoint.y), z(arPoint.z) {}
    NiPoint3& operator=(const NiPoint3& arPoint) { x = arPoint.x; y = arPoint.y; z = arPoint.z; return *this; }

    float x, y, z;
};

// src: PC_PDB_2019 (CombatObject)
class CombatObject
{
public:
    virtual ~CombatObject();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    uint32_t uiRefCount;        // 08
};


// src: symbol map (CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>)
template <class T, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public T
{
public:
    virtual void SaveGame(SaveBuffer* apSaveGameBuffer) const;
};

// src: symbol map (CombatFlagsT<int>)
template <class T>
class CombatFlagsT
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    T iFlags;
};

// src: PC_PDB_2019
class AITimer
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    float fTimer;
};

// src: PC_PDB_2019
class CombatAimControllerBase : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>
{
};

// src: PC_PDB_2019
class CombatAimController : public CombatAimControllerBase
{
public:
    // src: PC_PDB_2019
    enum PRIORITY
    {
        PRIORITY_NONE = 0,
    };

    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    CombatController* pCombatController;    // 10
    NiPoint3 AimLocation;                   // 18
    ObjectRefHandle hTarget;                // 24
    PRIORITY ePriority;                     // 28
    PRIORITY eCurrentPriority;              // 2c
    uint32_t uiOwnerID;                     // 30
    CombatFlagsT<int> Flags;                // 34
    AITimer UpdateTimer;                    // 38
};

// src: PC_PDB_2019 0x140ff0bd0
void CombatAimController::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->Write(AimLocation);
    HandlePointer<TESObjectREFR> sptarget = LookupHandle(hTarget);
    apSaveGameBuffer->SaveFormID(sptarget.m_pointer, 0);
    if (sptarget.m_pointer)
        sptarget.m_pointer->DecRefHandle();
    apSaveGameBuffer->SaveDataEndian(&ePriority, 4, 4, 0);
    apSaveGameBuffer->SaveDataEndian(&eCurrentPriority, 4, 4, 0);
    apSaveGameBuffer->Write(uiOwnerID);
    Flags.SaveGame(apSaveGameBuffer);
    UpdateTimer.SaveGame(apSaveGameBuffer);
}
}   // namespace ns_CombatAimController_SaveGame

// @f4 0x140ff0d40  game/ai/combat/CombatAimController.cpp:498
namespace ns_CombatAimController_LoadGame {
struct SaveStream;
struct CombatAimController;

void CombatObjectT_LoadGame_CombatObject(CombatAimController* component, SaveStream* stream);
void BGSLoadGameBuffer_LoadDataEndian(SaveStream* stream, void* destination, uint32_t size, uint32_t alignment);
void BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(SaveStream* stream, void* destination);
void CombatFlagsT_int_LoadGame(void* member, SaveStream* stream);
void AITimer_LoadGame(void* member, SaveStream* stream);

class CombatController;
struct CombatAimController
{
    void* vtable;
    void* unknown08;
    CombatController* pCombatController;
    uint8_t position[12];
    uint32_t hTarget;
    uint32_t ePriority;
    uint32_t eCurrentPriority;
    uint32_t uiOwnerID;
    uint32_t Flags;
    uint32_t UpdateTimer_fStartTime;

    void CombatAimController_LoadGame(SaveStream* stream);
};

// Reads the component's saved fields from the stream.
void CombatAimController::CombatAimController_LoadGame(SaveStream* apLoadGameBuffer)
{
    CombatObjectT_LoadGame_CombatObject(this, apLoadGameBuffer);
    pCombatController = 0;
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, position, 12, 4);
    BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(apLoadGameBuffer, &hTarget);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &ePriority, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &eCurrentPriority, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &uiOwnerID, 4, 4);
    CombatFlagsT_int_LoadGame(&Flags, apLoadGameBuffer);
    AITimer_LoadGame(&UpdateTimer_fStartTime, apLoadGameBuffer);
}
}   // namespace ns_CombatAimController_LoadGame

// @f4 0x140ff0df0  game/ai/combat/CombatAimController.cpp:110
namespace ns_CombatAimController_FinishLoadGame {
class CombatAimController;

// src: RTTI (slot 16 of CombatAimController's vtable, shared with 4 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void CombatAimController_FinishLoadGame(CombatAimController* object)
{
}
}   // namespace ns_CombatAimController_FinishLoadGame

// @f4 0x140ff0e00  game/ai/combat/CombatAimController.cpp:109
namespace ns_CombatAimController_GetObjectType {
extern uint32_t CombatAimController_GetClassType_local_static_guard;
extern const char str_CombatAimController[];
extern uint32_t CombatAimController_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatAimController_GetObjectType()
{
    if ((CombatAimController_GetClassType_local_static_guard & 1) == 0) {
        CombatAimController_GetClassType_local_static_guard |= 1;
        CombatAimController_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatAimController);
    }
    return CombatAimController_GetClassType_uiclassType;
}
}   // namespace ns_CombatAimController_GetObjectType

// @f4 0x140ff0e40  game/ai/combat/CombatAimController.cpp:584
namespace ns_CombatTrackTargetAimController_ctor {
class CombatController;
// The derived class's vtable.  src: RTTI (??_7CombatTrackTargetAimController@@6B@)
extern "C" uint8_t CombatTrackTargetAimController_vftable[];

// Initialises the aim controller base.  src: reasoned name
extern "C" void CombatAimController_ctor(void* self, void* owner, int32_t mode);

// A combat aim controller that tracks a target: the value at 0x40 and the flag at 0x44.
// src: RTTI
struct CombatTrackTargetAimController {
    void* vtable;           // 0x00
    uint8_t pad008[0x38];   // 0x08
    float value;            // 0x40
    uint8_t enabled;        // 0x44
};

// Builds the tracking aim controller.  src: reasoned name
CombatTrackTargetAimController* CombatTrackTargetAimController_ctor(CombatTrackTargetAimController* self, CombatController* apCombatController,
                                              int32_t aePriority, float afMaxDistance, bool abTrackLastSeen)
{
    CombatAimController_ctor(self, apCombatController, aePriority);
    self->vtable = CombatTrackTargetAimController_vftable;
    self->value = afMaxDistance;
    self->enabled = abTrackLastSeen;
    return self;
}
}   // namespace ns_CombatTrackTargetAimController_ctor

// @f4 0x140ff11c0  game/ai/combat/CombatAimController.cpp:111
namespace ns_CombatTrackTargetAimController_Clone {
class AimControllerOwner;
class CombatTrackTargetAimController;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern volatile long NiRefObject_ms_uiObjects;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void CombatController_AddAimController(AimControllerOwner* owner, CombatTrackTargetAimController* controller);

class NiRefObject {
public:
    NiRefObject(const NiRefObject&) : referenceCount(0)
    {
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    }

    virtual ~NiRefObject();

private:
    uint32_t referenceCount;
};

class CombatAimController : public NiRefObject {
public:
    CombatAimController(const CombatAimController& other)
        : NiRefObject(other), owner(other.owner), AimLocation_x(other.AimLocation_x), AimLocation_y(other.AimLocation_y),
          AimLocation_z(other.AimLocation_z), hTarget_iBits(other.hTarget_iBits), ePriority(other.ePriority),
          eCurrentPriority(other.eCurrentPriority), uiOwnerID(other.uiOwnerID), Flags_Flags(other.Flags_Flags),
          unknown38(other.unknown38)
    {}

protected:
    AimControllerOwner* owner;

private:
    uint32_t AimLocation_x;
    uint32_t AimLocation_y;
    uint32_t AimLocation_z;
    uint32_t hTarget_iBits;
    uint32_t ePriority;
    uint32_t eCurrentPriority;
    uint32_t uiOwnerID;
    uint32_t Flags_Flags;
    const void* unknown38;
};

class CombatTrackTargetAimController : public CombatAimController {
public:
    CombatTrackTargetAimController(const CombatTrackTargetAimController& other)
        : CombatAimController(other), fMaxDistance(other.fMaxDistance), bTrackLastSeen(other.bTrackLastSeen)
    {}

    virtual CombatTrackTargetAimController* Clone();

private:
    uint32_t fMaxDistance;
    bool bTrackLastSeen;
};

// src: RTTI (owning class); reasoned name from copying the controller and registering the result.
CombatTrackTargetAimController* CombatTrackTargetAimController::Clone()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(*this), 0, false);
    CombatTrackTargetAimController* clone = storage ? ::new (storage) CombatTrackTargetAimController(*this) : nullptr;
    if (clone->owner) {
        CombatController_AddAimController(clone->owner, clone);
    }
    return clone;
}
}   // namespace ns_CombatTrackTargetAimController_Clone

// @f4 0x140ff12b0  game/ai/combat/CombatAimController.cpp:626
namespace ns_CombatTrackTargetAimController_SaveGame {
// src: reasoned layout from these functions: the save buffer (data at +8, capacity at +0x10, size at +0x14)
struct BGSSaveGameBuffer {
    void* vtable;
    char* Buffer;         // 08
    uint32_t iBufferSize;  // 10
    uint32_t iBufferPosition;      // 14
};

void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer* buffer, uint32_t size);  // grows the buffer to at least the size

// src: reasoned name: appends one value to the buffer, growing it first when needed
template <class T>
inline void AimControllerWrite(BGSSaveGameBuffer* buffer, T value)
{
    uint32_t size = buffer->iBufferPosition + sizeof(T);
    if (size > buffer->iBufferSize) {
        BGSSaveGameBuffer_ExpandBuffer(buffer, size);
    }
    *reinterpret_cast<T*>(buffer->Buffer + buffer->iBufferPosition) = value;
    buffer->iBufferPosition = size;
}

// src: RTTI (.?AVCombatTrackTargetAimController@@, a CombatAimController); fields from this function
struct CombatTrackTargetAimController {
    uint8_t unk00[0x40];
    float fMaxDistance;   // 40
    bool bTrackLastSeen;    // 44
};

void CombatAimController_SaveGame(CombatTrackTargetAimController* controller, BGSSaveGameBuffer* buffer);  // the base controller's save

// src: RTTI (slot 3 of CombatTrackTargetAimController's vtable); the function's name is not known. Saves the base
// controller, then its float at +0x40 and its flag at +0x44.
void CombatTrackTargetAimController_SaveGame(CombatTrackTargetAimController* controller, BGSSaveGameBuffer* apSaveGameBuffer)
{
    CombatAimController_SaveGame(controller, apSaveGameBuffer);
    AimControllerWrite(apSaveGameBuffer, controller->fMaxDistance);
    AimControllerWrite(apSaveGameBuffer, controller->bTrackLastSeen);
}
}   // namespace ns_CombatTrackTargetAimController_SaveGame

// @f4 0x140ff1340  game/ai/combat/CombatAimController.cpp:636
namespace ns_CombatTrackTargetAimController_LoadGame {
struct CombatTrackTargetAimController;

struct Member40_Object
{
	char data[0x4];
};

struct Member44_Object
{
	char data[0x8];
};

struct CombatTrackTargetAimController
{
	char pad00[0x40];
	Member40_Object k40;
	Member44_Object k44;
};

void CombatAimController_LoadGame();
void BGSLoadGameBuffer_LoadDataEndian(unsigned __int64, void*, unsigned int, unsigned int);

void CombatTrackTargetAimController_LoadGame(CombatTrackTargetAimController* apThis, unsigned __int64 apLoadGameBuffer)
{
	CombatAimController_LoadGame();
	BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &apThis->k40, 4, 4);
	BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &apThis->k44, 1, 1);
}
}   // namespace ns_CombatTrackTargetAimController_LoadGame

// @f4 0x140ff1390  game/ai/combat/CombatAimController.cpp:112
namespace ns_CombatTrackTargetAimController_GetObjectType {
extern uint32_t CombatTrackTargetAimController_GetClassType_local_static_guard;
extern const char str_CombatTrackTargetAimController[];
extern uint32_t CombatTrackTargetAimController_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatTrackTargetAimController_GetObjectType()
{
    if ((CombatTrackTargetAimController_GetClassType_local_static_guard & 1) == 0) {
        CombatTrackTargetAimController_GetClassType_local_static_guard |= 1;
        CombatTrackTargetAimController_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatTrackTargetAimController);
    }
    return CombatTrackTargetAimController_GetClassType_uiclassType;
}
}   // namespace ns_CombatTrackTargetAimController_GetObjectType

// @f4 0x140ff13d0  game/ai/combat/CombatAimController.cpp:669
namespace ns_CombatMeleeAimController_ctor {
class CombatController;

extern uint8_t CombatMeleeAimController_vftable[];
void CombatAimController_ctor(void* apThis, CombatController* apCombatController, uint32_t aePriority);

class CombatMeleeAimController {
public:
    uint64_t reserved0;
    uint64_t reserved1;
    uint64_t pCombatController;
    uint64_t reserved3;
    uint64_t reserved4;
    uint64_t reserved5;
    uint32_t uiOwnerID;
    uint32_t uiFlags;
    uint32_t UpdateTimer_fStartTime;
    uint32_t UpdateTimer_fTargetTime;
    float fMaxDistance;
    uint8_t bFlag;
    uint8_t pad45[0x3];
    float fMinDistance;

    CombatMeleeAimController* CombatMeleeAimController_ctor(CombatController* apCombatController, uint32_t aePriority, float afMinDistance, float afMaxDistance);
};

CombatMeleeAimController* CombatMeleeAimController::CombatMeleeAimController_ctor(CombatController* apCombatController, uint32_t aePriority, float afMinDistance, float afMaxDistance)
{
    CombatAimController_ctor(this, apCombatController, aePriority);
    bFlag = 0;
    fMinDistance = afMinDistance;
    fMaxDistance = afMaxDistance;
    ((void**)this)[0] = CombatMeleeAimController_vftable;
    uiFlags |= 0x804u;
    return this;
}
}   // namespace ns_CombatMeleeAimController_ctor

// @f4 0x140ff1640  game/ai/combat/CombatAimController.cpp:706
namespace ns_CombatMeleeAimController_CheckAim_CombatAimController {
// src: modding community (BSHandleRefObject: reference count in the low 10 bits at +8, DeleteThis is vtable slot 1)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long handleRefCount;  // 08
};

// src: modding community (TESObjectREFR: its BSHandleRefObject base at +0x20)
struct MeleeReference {
    uint8_t unk00[0x20];
    NiRefObject handleRef;  // 20
};

// src: reasoned layout from CombatTargetPtr_ctor: the target (a held reference, then two plain pointers)
struct MeleeTarget {
    MeleeReference* held;      // 00 (holds a handle reference)
    MeleeReference* actor;     // 08
    MeleeReference* other;     // 10

    // src: modding community (the held reference released by hand)
    void Release() throw()
    {
        if (held) {
            NiRefObject* ref = &held->handleRef;
            if ((_InterlockedDecrement(&ref->handleRefCount) & 0x3FF) == 0) {
                ref->DeleteThis();
            }
        }
    }
};

// src: reasoned layout from CombatAimController_GetTarget: the 0x20-byte value it fills
struct MeleeTargetData {
    uint8_t unk00[0x20];
};

// src: RTTI (.?AVCombatMeleeAimController@@, a CombatAimController); slot 8 does the work
class CombatMeleeAimController {
public:
    virtual void v00(); virtual void DeleteThis(); virtual void GetObjectType(); virtual void SaveGame();
    virtual void LoadGame(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual bool v08(void* argument, void* actorData);
};

MeleeTargetData* CombatAimController_GetTarget(CombatMeleeAimController* controller, MeleeTargetData* data) throw();  // fills the target data; returns it
void CombatTargetPtr_ctor(MeleeTarget* target, MeleeTargetData* data) throw();                                     // builds the target from it

// src: RTTI (slot 9 of CombatMeleeAimController's vtable); the function's name is not known. Builds the current
// target and, when it has an actor, returns slot 8's answer for the actor's data at +0xD0; true otherwise.
bool CombatMeleeAimController_CheckAim(CombatMeleeAimController* controller, void* arLocation)
{
    MeleeTargetData data;
    MeleeTarget sptarget;
    CombatTargetPtr_ctor(&sptarget, CombatAimController_GetTarget(controller, &data));
    bool result;
    if (sptarget.actor) {
        result = controller->v08(arLocation, reinterpret_cast<char*>(sptarget.actor) + 0xd0);
    } else {
        result = true;
    }
    sptarget.Release();
    return result;
}
}   // namespace ns_CombatMeleeAimController_CheckAim_CombatAimController

// @f4 0x140ff16d0  game/ai/combat/CombatAimController.cpp:717
#pragma push_macro("hNull")
namespace ns_CombatMeleeAimController_CheckAim_CombatAimController_2 {

// src: PDB 1.10.155
class BSHandleRefObject : public NiRefObject
{
public:
	enum
	{
		kMask_RefCount = 0x3FF
	};

	void DecRefHandle()
	{
		if ((_InterlockedDecrement((long *)&m_uiRefCount) & kMask_RefCount) == 0)
			DeleteThis();
	}
};

// src: PDB 1.10.155
class TESObjectREFR
{
public:
	unsigned char unk00[0x20];
	BSHandleRefObject refObject;	// +20
};

// src: PDB 1.10.155
class Actor : public TESObjectREFR
{
public:
	void DecRefHandle()
	{
		refObject.DecRefHandle();
	}
};

// src: PDB 1.10.155
template <unsigned int INDEX_BITS, unsigned int FLAG_BITS>
class BSUntypedPointerHandle
{
public:
	unsigned int iBits;	// +00

	BSUntypedPointerHandle() : iBits(0)
	{
	}

	BSUntypedPointerHandle(const BSUntypedPointerHandle &arOther) : iBits(arOther.iBits)	// src: F4SE
	{
	}

	BSUntypedPointerHandle &operator=(const BSUntypedPointerHandle &arOther)	// src: F4SE
	{
		iBits = arOther.iBits;
		return *this;
	}
};

// src: PDB 1.10.155
template <class T, class HANDLE = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public BSUntypedPointerHandle<21, 5>
{
};

// src: PDB 1.10.155
template <class T>
class NiPointer
{
public:
	T *m_pObject;	// +00

	NiPointer() : m_pObject(NULL) {}
};

// src: PDB 1.10.155
class CombatHandlePtrProxy
{
public:
	Actor *pObject;			// +00
	BSPointerHandle<Actor> hObject;	// +08

	CombatHandlePtrProxy() : pObject(NULL)
	{
	}
};

// src: PDB 1.10.155
class CombatHandlePtr
{
public:
	NiPointer<Actor> spObject;	// +00
	Actor *pObject;			// +08
};

// src: PDB 1.10.155
class CombatController
{
public:
	unsigned char unk00[0x68];
	BSPointerHandle<Actor> hAttacker;	// +68
	unsigned char unk6C[0x178 - 0x6C];
	NiPointer<Actor> spCachedAttacker;	// +178
};

extern unsigned char BSUntypedPointerHandle_21_5_hNull[];

// BSUntypedPointerHandle<21,5>::hNull  // src: PDB 1.10.155
#define hNull (*(const BSUntypedPointerHandle<21, 5> *)BSUntypedPointerHandle_21_5_hNull)

// src: PDB 1.10.155
class CombatAimController
{
public:
	void *vtable;				// +00
	unsigned int m_uiRefCount;		// +08
	unsigned char unk0C[0x10 - 0x0C];	// +0C
	CombatController *pCombatController;	// +10

	CombatHandlePtrProxy GetAttacker() const
	{
		CombatHandlePtrProxy result;
		result.pObject = NULL;
		result.hObject.iBits = 0;
		if (pCombatController != NULL)
		{
			BSPointerHandle<Actor> hAttacker = pCombatController->hAttacker;
			result.pObject = pCombatController->spCachedAttacker.m_pObject;
			result.hObject.iBits = (result.pObject != NULL ? hNull : hAttacker).iBits;
		}
		return result;
	}
};

// src: PDB 1.10.155
class CombatMeleeAimController : public CombatAimController
{
public:
	unsigned char unk18[0x48 - 0x18];
	float fMinDistance;	// +48

	bool CheckAim(const NiPoint3 &arLocation, const NiPoint3 &arTargetLocation);
};

// src: PDB 1.10.155
template <class T, class HANDLE>
class BSPointerHandleManagerInterface
{
public:
	static bool GetSmartPointer(const BSPointerHandle<T> &ahHandle, NiPointer<T> &aspObject);
};

// src: PDB 1.10.155
class CombatUtilities
{
public:
	static bool CheckStraightPathNavmesh(TESObjectREFR *apObject, const NiPoint3 &arLocation, NiPoint3 &arTargetLocation, float afDistance);
};

// src: PC_PDB_2019 0x140ff16d0
bool CombatMeleeAimController::CheckAim(const NiPoint3 &arLocation, const NiPoint3 &arTargetLocation)
{
	bool bResult = true;
	Actor *pSmartObject = NULL;

	CombatController *pController = pCombatController;
	CombatHandlePtrProxy hProxy = pController != NULL ? GetAttacker() : CombatHandlePtrProxy();

	CombatHandlePtr spattacker;
	if (hProxy.hObject.iBits != 0)
	{
		BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hProxy.hObject, spattacker.spObject);
		pSmartObject = spattacker.spObject.m_pObject;
		spattacker.pObject = pSmartObject;
	}
	else
	{
		spattacker.pObject = hProxy.pObject;
	}

	if (spattacker.pObject != NULL)
	{
		NiPoint3 targetLocation;
		targetLocation = arTargetLocation;
		bResult = CombatUtilities::CheckStraightPathNavmesh(spattacker.pObject, arLocation, targetLocation, -1.0f);
	}
	if (pSmartObject != NULL)
		pSmartObject->DecRefHandle();
	return bResult;
}
}   // namespace ns_CombatMeleeAimController_CheckAim_CombatAimController_2
#pragma pop_macro("hNull")

// @f4 0x140ff17f0  game/ai/combat/CombatAimController.cpp:113
namespace ns_CombatMeleeAimController_Clone {
struct CombatMeleeAimController;
struct Object2;

extern "C" void CombatController_AddAimController(void*, CombatMeleeAimController*);
extern "C" void* MemoryManager_Allocate(void*, uint64_t, uint32_t, bool);
extern "C" void MemoryManager_UpdateInitState(void*, void*);

extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" long NiRefObject_ms_uiObjects;
extern "C" unsigned char NiRefObject_vftable[];
extern "C" unsigned char CombatAimController_vftable[];
extern "C" unsigned char CombatTrackTargetAimController_vftable[];
extern "C" unsigned char CombatMeleeAimController_vftable[];

class CombatController;
struct CombatMeleeAimController
{
    void* m0;
    int m_uiRefCount;
    uint8_t padc[0x4];
    void* pCombatController;
    int AimLocation_x;
    int AimLocation_y;
    int AimLocation_z;
    int hTarget;
    int ePriority;
    int eCurrentPriority;
    int uiOwnerID;
    int Flags;
    void* UpdateTimer;
    int fMaxDistance;
    uint8_t bTrackLastSeen;
    uint8_t pad45[0x3];
    int fMinDistance;
};

struct Object2
{
    uint8_t pad0[0x10];
    void* m10;
    int m18;
    int m1c;
    int m20;
    int m24;
    int m28;
    int m2c;
    int m30;
    int m34;
    void* m38;
    int m40;
    uint8_t m44;
    uint8_t pad45[0x3];
    int m48;
};

CombatMeleeAimController* CombatMeleeAimController_Clone(Object2* apArg1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    CombatMeleeAimController* clone = (CombatMeleeAimController*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x50, 0, false);
    CombatMeleeAimController* result;

    if (clone != 0)
    {
        clone->m0 = NiRefObject_vftable;
        clone->m_uiRefCount = 0;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
        clone->m0 = CombatAimController_vftable;
        clone->pCombatController = apArg1->m10;
        clone->AimLocation_x = apArg1->m18;
        clone->AimLocation_y = apArg1->m1c;
        clone->AimLocation_z = apArg1->m20;
        clone->hTarget = apArg1->m24;
        clone->ePriority = apArg1->m28;
        clone->eCurrentPriority = apArg1->m2c;
        clone->uiOwnerID = apArg1->m30;
        clone->Flags = apArg1->m34;
        clone->UpdateTimer = apArg1->m38;
        clone->m0 = CombatTrackTargetAimController_vftable;
        clone->fMaxDistance = apArg1->m40;
        clone->bTrackLastSeen = apArg1->m44;
        clone->m0 = CombatMeleeAimController_vftable;
        clone->fMinDistance = apArg1->m48;
        result = clone;
    }
    else
    {
        result = 0;
    }

    if (result->pCombatController != 0)
        CombatController_AddAimController(result->pCombatController, result);

    return result;
}
}   // namespace ns_CombatMeleeAimController_Clone

// @f4 0x140ff18f0  game/ai/combat/CombatAimController.cpp:733
namespace ns_CombatMeleeAimController_SaveGame {
extern "C" void CombatTrackTargetAimController_SaveGame(void* self);
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t count);

struct CombatMeleeAimController {
    uint8_t unk00[0x48];
    float fMinDistance;
};

struct BGSSaveGameBuffer {
    uint8_t unk00[8];
    void* data;
    uint32_t capacity;
    uint32_t size;
};

extern "C" void CombatMeleeAimController_SaveGame(CombatMeleeAimController* self, BGSSaveGameBuffer* apSaveGameBuffer)
{
    CombatTrackTargetAimController_SaveGame(self);
    float value = self->fMinDistance;
    uint32_t newSize = apSaveGameBuffer->size + 4;
    if (newSize > apSaveGameBuffer->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, newSize);
    }
    uint32_t index = apSaveGameBuffer->size;
    *reinterpret_cast<float*>(static_cast<uint8_t*>(apSaveGameBuffer->data) + index) = value;
    apSaveGameBuffer->size = newSize;
}
}   // namespace ns_CombatMeleeAimController_SaveGame

// @f4 0x140ff1950  game/ai/combat/CombatAimController.cpp:742
namespace ns_CombatMeleeAimController_LoadGame {
struct CombatMeleeAimController;

struct Member40_Object
{
	char data[0x4];
};

struct Member44_Object
{
	char data[0x4];
};

struct Member48_Object
{
	char data[0x8];
};

struct CombatMeleeAimController
{
	char pad00[0x40];
	Member40_Object k40;
	Member44_Object k44;
	Member48_Object k48;
};

void CombatAimController_LoadGame();
void BGSLoadGameBuffer_LoadDataEndian(unsigned __int64, void*, unsigned int, unsigned int);

void CombatMeleeAimController_LoadGame(CombatMeleeAimController* apThis, unsigned __int64 apLoadGameBuffer)
{
	CombatAimController_LoadGame();
	BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &apThis->k40, 4, 4);
	BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &apThis->k44, 1, 1);
	BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &apThis->k48, 4, 4);
}
}   // namespace ns_CombatMeleeAimController_LoadGame

// @f4 0x140ff19c0  game/ai/combat/CombatAimController.cpp:114
namespace ns_CombatMeleeAimController_GetObjectType {
extern uint32_t CombatMeleeAimController_GetClassType_local_static_guard;
extern const char str_CombatMeleeAimController[];
extern uint32_t CombatMeleeAimController_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatMeleeAimController_GetObjectType()
{
    if ((CombatMeleeAimController_GetClassType_local_static_guard & 1) == 0) {
        CombatMeleeAimController_GetClassType_local_static_guard |= 1;
        CombatMeleeAimController_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatMeleeAimController);
    }
    return CombatMeleeAimController_GetClassType_uiclassType;
}
}   // namespace ns_CombatMeleeAimController_GetObjectType

// @f4 0x140ff1f90  game/ai/combat/CombatAimController.cpp:823
namespace ns_CombatProjectileAimController_SetAim {
// Three-component float vector (NiPoint3 layout).
struct NiPoint3
{
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float px, float py, float pz) : x(px), y(py), z(pz) {}

    NiPoint3& operator=(const NiPoint3& other)
    {
        memcpy(this, &other, sizeof(NiPoint3));
        return *this;
    }

    NiPoint3 operator+(const NiPoint3& other) const { return NiPoint3(x + other.x, y + other.y, z + other.z); }
};

// A countdown: how long it runs and how much of that has passed.
struct AITimer
{
    void Start(float length)
    {
        fStartTime = length;
        fTargetTime = 0;
    }

    float fStartTime;
    uint32_t fTargetTime;
};

// Moving object: target position, timer and state flags; relativeTarget offsets targets by origin.
struct CombatProjectileAimController
{
    uint8_t headerData[0x18];
    NiPoint3 AimLocation;     // 0x18
    uint8_t pad24[0x10];
    uint32_t Flags;    // 0x34

    bool IsRelative() const { return (Flags >> 6) & 1; }
    AITimer UpdateTimer;  // 0x38
    uint8_t pad40[0x58];
    NiPoint3 AimOffset;     // 0x98
    void SetAim(const NiPoint3& position);
};

extern float AITimer_fTimer;

// Stores the new target.
inline void SetTarget(CombatProjectileAimController* object, const NiPoint3& target)
{
    object->AimLocation = target;
}

// Sets the target (offset by the origin when relative), restarts the timer and marks the target pending.
void CombatProjectileAimController::SetAim(const NiPoint3& arAimLocation)
{
    NiPoint3 target = IsRelative() ? AimOffset + arAimLocation : NiPoint3(arAimLocation.x, arAimLocation.y, arAimLocation.z);
    SetTarget(this, target);
    UpdateTimer.Start(AITimer_fTimer);
    Flags |= 1;
}
}   // namespace ns_CombatProjectileAimController_SetAim

// @f4 0x140ff2030  game/ai/combat/CombatAimController.cpp:832
namespace ns_CombatProjectileAimController_CheckRange {
struct NiPoint3
{
    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3 operator-(const NiPoint3& o) const { return NiPoint3(x - o.x, y - o.y, z - o.z); }
    float SqrLength() const { return x * x + y * y + z * z; }
    float GetSquaredDistance(const NiPoint3& pt) const
    {
        float dx = x - pt.x;
        float dy = y - pt.y;
        float dz = z - pt.z;
        return dx * dx + dy * dy + dz * dz;
    }
    float x, y, z;
};


struct CombatRange
{
    bool InRangeSquared(float distSq, float radius) const
    {
        float minDist = radius + fMin;
        float maxDist = radius + fMax;
        return distSq >= minDist * minDist && distSq <= maxDist * maxDist;
    }
    float fMin;     // 0xac
    float fMax;     // 0xb0
};

struct ActorData
{
    char pad00[0x1bc];
    float fRadius;          // 0x1bc
};

struct CombatActor
{
    char pad00[0x50];
    ActorData* pData;       // 0x50
};

class CombatAimController
{
public:
    virtual ~CombatAimController();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void CheckExactAim();
    virtual void GetTargetLocation();
    virtual void UpdateAim();               // 0x68

    char pad08[8];
    CombatActor* pActor;                    // 0x10
    char pad18[0x20];
    float fTimeToUpdate;                    // 0x38
    char pad3c[4];
};

extern const float AITimer_fTimer;

class BGSProjectile;
class CombatProjectileAimController : public CombatAimController
{
public:
    bool CheckRange();

    BGSProjectile* pProjectile;                      // 0x40
    float fProjectileSpeed;                 // 0x48
    float fProjectileRadius;                // 0x4c
    float fProjectileDelay;                 // 0x50
    NiPoint3 AnticipatedLocation;           // 0x54
    NiPoint3 AnticipatedRotation;           // 0x60
    NiPoint2 AnticipatedAimAngles;          // 0x6c
    NiPoint3 AnticipatedFireLocation;       // 0x74
    NiPoint3 TargetLocation;                // 0x80
    NiPoint3 TargetLocationOffset;          // 0x8c
    NiPoint3 AimOffset;                     // 0x98
    float fImpactTime;                      // 0xa4
    float fFireTime;                        // 0xa8
    CombatRange Range;                      // 0xac
};

// src: PC_PDB_2019 0x140ff2030
bool CombatProjectileAimController::CheckRange()
{
    if (fTimeToUpdate < AITimer_fTimer)
        UpdateAim();
    float radius = pActor->pData->fRadius;
    float maxDist = radius + Range.fMax;
    float minDist = radius + Range.fMin;
    float distSq = AnticipatedLocation.GetSquaredDistance(TargetLocation);
    return distSq >= minDist * minDist && !(distSq > maxDist * maxDist);
}
}   // namespace ns_CombatProjectileAimController_CheckRange

// @f4 0x140ff20e0  game/ai/combat/CombatAimController.cpp:845
namespace ns_CombatProjectileAimController_CheckFiringArc {
// CombatProjectileAimController_CheckFiringArc: per-frame update: refreshes the object when the global time has passed its
// next-refresh time, then advances the interpolated value toward its target scaled by the
// global rate.

extern float AITimer_fTimer;
extern float DEG_1_CombatAimController;

struct NiPoint3
{
    float ActorUtils_GetActorAimHeading(const void* a_bounds);
};

struct InterpValue
{
    void CombatUtilities_CheckFiringArc(void* a_target, float a_amount, float a_step);
};

class CombatProjectileAimController
{
public:
    virtual void Unk_00();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void CheckExactAim();
    virtual void GetTargetLocation();
    virtual void Refresh();

    void CombatProjectileAimController_CheckFiringArc(float a_delta);

    unsigned char pad08[0x10];
    unsigned char target[0x20];
    float UpdateTimer_fStartTime;
    unsigned char pad3c[0x24];
    NiPoint3 range;
    unsigned char pad61[0xb];
    unsigned char bounds[0x8];
    InterpValue value;
};

void CombatProjectileAimController::CombatProjectileAimController_CheckFiringArc(float afMaxAngle)
{
    if (AITimer_fTimer > UpdateTimer_fStartTime) {
        Refresh();
    }
    float amount = range.ActorUtils_GetActorAimHeading(bounds);
    value.CombatUtilities_CheckFiringArc(target, amount, DEG_1_CombatAimController * afMaxAngle);
}
}   // namespace ns_CombatProjectileAimController_CheckFiringArc

// @f4 0x140ff2630  game/ai/combat/CombatAimController.cpp:917
namespace ns_CombatProjectileAimController_CheckAim_ActorStance_NiPoint3_CombatAimController {
extern const float real_7f7fffff;

// A 3D point.
struct Point
{
    float x;
    float y;
    float z;
};

struct CombatProjectileAimController
{
    virtual void unk00();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual void unk09();
    virtual void unk0A();
    virtual void Handle(void* a, void* b, Point* point, void* data); // slot 11

    void CombatProjectileAimController_CheckAim(void* a, void* b);

    uint8_t pad08[0x78];
    uint8_t data[8]; // 0x80
};

void CombatProjectileAimController::CombatProjectileAimController_CheckAim(void* arStance, void* arLocation)
{
    Point point;
    point.x = 0.0f;
    point.y = 0.0f;
    point.z = real_7f7fffff;
    Handle(arStance, arLocation, &point, data);
}
}   // namespace ns_CombatProjectileAimController_CheckAim_ActorStance_NiPoint3_CombatAimController

// @f4 0x140ff2670  game/ai/combat/CombatAimController.cpp:927
namespace ns_CombatProjectileAimController_CheckAim_ActorStance_NiPoint3_CombatAimController_2 {

// src: RTTI (.?AVCombatProjectileAimController@@); fields from this function
class CombatController;
class BGSProjectile;
class CombatProjectileAimController {
public:
    virtual ~CombatProjectileAimController();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void AimAt(void* a, void* b, const NiPoint3& limits, const NiPoint3& target);

    void* unk08;
    CombatController* pCombatController;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    BGSProjectile* pProjectile;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    uint32_t TargetLocation_z;
    NiPoint3 aimOffset;  // 8C
};

// src: RTTI (slot 6 of CombatProjectileAimController's vtable) and a reasoned name. Aims at the given point shifted by
// the controller's aim offset, with no limit on the vertical spread.
void AimAtOffset(CombatProjectileAimController* controller, void* arStance, void* arLocation, const NiPoint3& arTargetLocation)
{
    controller->AimAt(arStance, arLocation, NiPoint3(0.0f, 0.0f, FLT_MAX), arTargetLocation + controller->aimOffset);
}
}   // namespace ns_CombatProjectileAimController_CheckAim_ActorStance_NiPoint3_CombatAimController_2

// @f4 0x140ff2e50  game/ai/combat/CombatAimController.cpp:1041
namespace ns_CombatProjectileAimController_StartFiring {
// Tracked entry: a key part at 0x18 and state flags at 0x34.
struct CombatProjectileAimController
{
    uint8_t headerData[0x18];
    uint8_t key[0x1c];  // 0x18
    uint32_t Flags;     // 0x34

    void CombatProjectileAimController_StartFiring();
};

void CombatProjectileAimController_SetAim(CombatProjectileAimController* entry, void* key);

// Marks the entry as removed (clears bit 8, sets bit 6) and processes its key.
void CombatProjectileAimController::CombatProjectileAimController_StartFiring()
{
    Flags &= ~0x100u;
    Flags |= 0x40;
    CombatProjectileAimController_SetAim(this, key);
}
}   // namespace ns_CombatProjectileAimController_StartFiring

// @f4 0x140ff2e70  game/ai/combat/CombatAimController.cpp:1058
// Clears the flag word at +0x34.
// src: reasoned name

class FlagWordOwner
{
public:
    void Apply();

    char pad00[0x34];
    unsigned int m_flags;   // +0x34
};

void FlagWordOwner::Apply()
{
    m_flags &= 0xffffffbf;
}

// @f4 0x140ff2ff0  game/ai/combat/CombatAimController.cpp:1337
extern void ActorUtils_ApplyActorRotation(uint64_t, uint64_t);
extern uint8_t CombatProjectileAimController_CalculateFireLocationOffset(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

uint8_t CombatProjectileAimController_CalculateFireLocation_BGSEquipIndex(uint64_t apActor, uint64_t aEquipIndex, uint64_t arStance, float *arActorLocation, uint64_t arActorRotation, uint64_t arAimAngles, float *arFireLocation)
{
  uint32_t calculateFireLocationOffset;

  calculateFireLocationOffset = CombatProjectileAimController_CalculateFireLocationOffset(apActor, aEquipIndex, arStance, arAimAngles, (uint64_t)arFireLocation);
  ActorUtils_ApplyActorRotation(arActorRotation, (uint64_t)arFireLocation);
  *arFireLocation = *arActorLocation + *arFireLocation;
  arFireLocation[1] = arActorLocation[1] + arFireLocation[1];
  arFireLocation[2] = arActorLocation[2] + arFireLocation[2];
  return calculateFireLocationOffset;
}

// @f4 0x140ff3070  game/ai/combat/CombatAimController.cpp:1355
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatProjectileAimController_CalculateFireLocationOffset {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS


bool Actor_GetFireLocationOffset(const Actor *apActor, BGSEquipIndex aEquipIndex, const ActorStance &arStance,
                   const NiPoint2 &arAimAngles, NiPoint3 &arFireLocationOffset); // Actor::GetFireLocationOffset
float Actor_GetForwardLength(const Actor *apActor);                                       // Actor::GetForwardLength

class CombatUtilities
{
  public:
    static NiPoint3 &CalculateHeadingVector(float afHeading, float afPitch, NiPoint3 &arHeadingVector);
};

class CombatProjectileAimController
{
  public:
    static bool CalculateFireLocationOffset(const Actor *apActor, BGSEquipIndex aEquipIndex,
                                            const ActorStance &arStance, const NiPoint2 &arAimAngles,
                                            NiPoint3 &arFireLocationOffset);
};

// src: PC_PDB_2019 0x140ff3070
bool CombatProjectileAimController::CalculateFireLocationOffset(const Actor *apActor, BGSEquipIndex aEquipIndex,
                                                                const ActorStance &arStance,
                                                                const NiPoint2 &arAimAngles,
                                                                NiPoint3 &arFireLocationOffset)
{
    // Q14: Both paths share the final return.
    bool bResult = false;
    if (Actor_GetFireLocationOffset(apActor, aEquipIndex, arStance, arAimAngles, arFireLocationOffset))
    {
        float fForwardLength = Actor_GetForwardLength(apActor);
        if (!(fForwardLength >= arFireLocationOffset.y))
        {
            NiPoint3 fireLocationVector;
            CombatUtilities::CalculateHeadingVector(arAimAngles.x, arAimAngles.y, fireLocationVector);

            // Q14: Keep the conditional scale in the vector expression.
            arFireLocationOffset -=
                (fireLocationVector.y > 0.0f ? (arFireLocationOffset.y - fForwardLength) / fireLocationVector.y
                                             : 0.0f) *
                fireLocationVector;
        }
        bResult = true;
    }
    else
        arFireLocationOffset = NiPoint3::ZERO;
    return bResult;
}
}   // namespace ns_CombatProjectileAimController_CalculateFireLocationOffset
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140ff3180  game/ai/combat/CombatAimController.cpp:115
namespace ns_CombatProjectileAimController_Clone {
class MemoryManager;
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once
extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVCombatProjectileAimController@@, a CombatAimController); fields from this function
class CombatController;
struct CombatProjectileAimController {
    uint8_t unk00[0x10];
    CombatController* pCombatController;   // 10 (told about the new copy)
};

CombatProjectileAimController* CombatProjectileAimController_ctor_CombatAimController(void* memory, CombatProjectileAimController* other);  // the copy constructor; returns the object
void CombatController_AddAimController(void* owner, CombatProjectileAimController* controller);                           // registers the copy with its owner

// src: RTTI (slot 15 of CombatProjectileAimController's vtable); the function's name is not known. Makes a copy of
// the controller on the engine heap (0xD0 bytes) and registers it with its owner at +0x10 when it has one.
CombatProjectileAimController* CombatProjectileAimController_Clone(CombatProjectileAimController* controller)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xd0, 0, false);
    CombatProjectileAimController* copy = memory ? CombatProjectileAimController_ctor_CombatAimController(memory, controller) : 0;
    if (copy->pCombatController) {
        CombatController_AddAimController(copy->pCombatController, copy);
    }
    return copy;
}
}   // namespace ns_CombatProjectileAimController_Clone

// @f4 0x140ff3200  game/ai/combat/CombatAimController.cpp:1383
namespace ns_CombatProjectileAimController_SaveGame {
class BGSSaveGameBuffer {
public:
  virtual ~BGSSaveGameBuffer();
  void SaveString(const char *, unsigned);
  void SaveFormID(const TESForm *apForm, unsigned aiUnusuedMetaDataArg);
  void SaveDataEndian(const void *apData, unsigned auiSize, unsigned auiElementSize, unsigned aiUnusuedMetaDataArg);
  void SaveData(const NiPoint3 *point, unsigned size) {
    if (size != sizeof(NiPoint3)) {
      SaveDataEndian(point, size, sizeof(NiPoint3), 0);
      return;
    }
    const float x = point->x, y = point->y, z = point->z;
    unsigned end = uiBufferPosition + size;
    if (end > uiBufferSize) ExpandBuffer(end);
    NiPoint3 *destination = reinterpret_cast<NiPoint3 *>(pBuffer + uiBufferPosition);
    destination->x = x;
    destination->y = y;
    destination->z = z;
    uiBufferPosition = end;
  }
  template <class T> void SaveData(const T *apData, unsigned auiSize, unsigned aiUnusuedMetaDataArg = 0) {
    if (auiSize == sizeof(T)) {
      T value = *apData;
      unsigned end = uiBufferPosition + sizeof(T);
      if (end > uiBufferSize)
        ExpandBuffer(end);
      *reinterpret_cast<T *>(pBuffer + uiBufferPosition) = value;
      uiBufferPosition = end;
    } else {
      SaveDataEndian(apData, auiSize, sizeof(T), aiUnusuedMetaDataArg);
    }
  }

protected:
  void ExpandBuffer(unsigned auiMinSize);

public:
  char *pBuffer;
  unsigned uiBufferSize;
  unsigned uiBufferPosition;
};

class BGSProjectile : public TESForm {};
class CombatRange {
    float minimum, maximum;
public:
    void SaveGame(BGSSaveGameBuffer *) const;
};
class AITimeStamp {
    float time;
public:
    void SaveGame(BGSSaveGameBuffer *) const;
};
class CombatAimController {
public:
    virtual void SaveGame(BGSSaveGameBuffer *) const;
    char controllerData[0x38];
};
class CombatProjectileAimController : public CombatAimController {
public:
    virtual void SaveGame(BGSSaveGameBuffer *) const;
    BGSProjectile *pProjectile;
    float fProjectileSpeed, fProjectileRadius, fProjectileDelay;
    NiPoint3 AnticipatedLocation, AnticipatedRotation;
    NiPoint2 AnticipatedAimAngles;
    NiPoint3 AnticipatedFireLocation, TargetLocation, TargetLocationOffset, AimOffset;
    float fImpactTime, fFireTime;
    CombatRange Range;
    float fAimVariance;
    NiAVObject *spFireNode;
    AITimeStamp fBlockedTimeStamp;
    BSFixedString FireNodeName;
};
extern const char *BSFixedString_QString(const BSFixedString *);

// src: PC_PDB_2019 0x140ff3200
void CombatProjectileAimController::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const
{
    CombatAimController::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveFormID(pProjectile, 0);
    apSaveGameBuffer->SaveData(&fProjectileSpeed, sizeof(fProjectileSpeed));
    apSaveGameBuffer->SaveData(&fProjectileRadius, sizeof(fProjectileRadius));
    apSaveGameBuffer->SaveData(&fProjectileDelay, sizeof(fProjectileDelay));
    apSaveGameBuffer->SaveData(&AnticipatedLocation, sizeof(AnticipatedLocation));
    apSaveGameBuffer->SaveData(&AnticipatedRotation, sizeof(AnticipatedRotation));
    apSaveGameBuffer->SaveData(&AnticipatedAimAngles, sizeof(AnticipatedAimAngles));
    apSaveGameBuffer->SaveData(&AnticipatedFireLocation, sizeof(AnticipatedFireLocation));
    apSaveGameBuffer->SaveData(&TargetLocation, sizeof(TargetLocation));
    apSaveGameBuffer->SaveData(&TargetLocationOffset, sizeof(TargetLocationOffset));
    apSaveGameBuffer->SaveData(&AimOffset, sizeof(AimOffset));
    apSaveGameBuffer->SaveData(&fAimVariance, sizeof(fAimVariance));
    apSaveGameBuffer->SaveData(&fImpactTime, sizeof(fImpactTime));
    apSaveGameBuffer->SaveData(&fFireTime, sizeof(fFireTime));
    Range.SaveGame(apSaveGameBuffer);
    fBlockedTimeStamp.SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveString(BSFixedString_QString(&FireNodeName), 0);
}
}   // namespace ns_CombatProjectileAimController_SaveGame

// @f4 0x140ff3540  game/ai/combat/CombatAimController.cpp:1408
namespace ns_CombatProjectileAimController_LoadGame {
// src: checked FO4 field-buffer reference; target RTTI identifies BGSProjectile and TESForm. Full field order and widths independently mapped.
struct BGSLoadGameBuffer{void BGSLoadGameBuffer_LoadFormID(unsigned*);void BGSLoadGameBuffer_LoadDataEndian(void*,unsigned,unsigned);void BGSLoadGameBuffer_LoadStringA_BSFixedString(void*);};class BGSProjectile:public TESForm{};TESForm* TESForm_GetFormByNumericID(unsigned);
struct Point{float x,y,z;};struct Range{float first,last;void CombatRange_LoadGame(BGSLoadGameBuffer*);};struct Scalar{unsigned value;unsigned field4;void AITimeStamp_LoadGame(BGSLoadGameBuffer*);};
struct CombatProjectileAimController{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;BGSProjectile* projectile;unsigned field48,field4c,field50;Point field54,field60;float field6c,field70;Point field74,field80,field8c,field98;unsigned fielda4,fielda8;Range fieldac;unsigned fieldb4;void* fieldb8;Scalar fieldc0;void* fieldc8;void CombatAimController_LoadGame(BGSLoadGameBuffer*);void CombatProjectileAimController_LoadGame(BGSLoadGameBuffer*);};
void CombatProjectileAimController::CombatProjectileAimController_LoadGame(BGSLoadGameBuffer* apLoadGameBuffer){CombatAimController_LoadGame(apLoadGameBuffer);{unsigned id=0;apLoadGameBuffer->BGSLoadGameBuffer_LoadFormID(&id);projectile=dynamic_cast<BGSProjectile*>(TESForm_GetFormByNumericID(id));}
apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&field48,4,4);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&field4c,4,4);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&field50,4,4);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&field54,12,4);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&field60,12,4);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&field6c,8,4);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&field74,12,4);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&field80,12,4);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&field8c,12,4);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&field98,12,4);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&fieldb4,4,4);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&fielda4,4,4);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&fielda8,4,4);fieldac.CombatRange_LoadGame(apLoadGameBuffer);fieldc0.AITimeStamp_LoadGame(apLoadGameBuffer);apLoadGameBuffer->BGSLoadGameBuffer_LoadStringA_BSFixedString(&fieldc8);}
}   // namespace ns_CombatProjectileAimController_LoadGame

// @f4 0x140ff3700  game/ai/combat/CombatAimController.cpp:1433
namespace ns_CombatProjectileAimController_FinishLoadGame {
struct NiRefObject {
    virtual void s0();
    virtual __int64 s1();
};

struct HandleManager {
    uint8_t pad0[0x68]; // +0x0
    uint32_t count; // +0x68
    uint8_t pad1[0x10c]; // +0x6c
    void* volatile table; // +0x178
};

extern unsigned char atexit_BSFixedString_QEmptyString_empty[];
extern unsigned char str_empty[];
extern unsigned char BSUntypedPointerHandle_21_5_hNull[];
extern unsigned char BSFixedString_QEmptyString_empty[];
extern unsigned char BSFixedString_QEmptyString_local_static_guard[];
extern unsigned char FixedStrings_strProjectileNode[];
extern "C" int atexit(void (*)());
__int64 BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(__int64, __int64);
__int64 NiPointer_NiAVObject_operator_assign_BGSObjectInstanceExtra(__int64, __int64);
__int64 AIProcess_GetWeaponBone(__int64, __int64, __int64, int);
void BSFixedString_ctor_char(__int64, __int64);
void* BSUtilities_GetObjectByName(void*, void*, bool, bool);

__int64 CombatProjectileAimController_FinishLoadGame(__int64 self)
{
    struct { __int64 q[8]; } spattacker;
    unsigned int v1007;
    __int64 v1008;
    unsigned int v1009;
    __int64 v1010;
    __int64 v1011;
    __int64 v1039;
    HandleManager* v1040;
    __int64 v1041;
    unsigned int count2;
    __int64 table2;
    __int64 v1044;
    int v_lh0;
    __int64 v1045;
    __int64 v1046;
    unsigned int v1047;
    __int64 v1048;
    __int64 v1049;
    __int64 v1050;
    __int64 v1051;
    __int64 v1064;
    __int64 v1065;
    __int64 v1078;
    __int64 v1079;
    unsigned int v1080;
    __int64 v1081;
    __int64 v1082;
    __int64 v1087;
    unsigned int v1096;
    __int64 v1097;
    __int64 v1098;
    __int64 v1099;
    __int64 v1104;
    __int64 v1115;
    __int64 v1116;
    unsigned char v1128;
    __int64 v1129;
    __int64 v1130;
    unsigned int v1131;
    __int64 objectByName;
    __int64 v1145;
    __int64 v1146;
    __int64 v1160;
    unsigned int v1161;
    __int64 v1163;
    unsigned char t1;
    __int64 t31;
    unsigned int t33;
    v1007 = (unsigned int)((int)(*(int*)BSFixedString_QEmptyString_local_static_guard));
    v1008 = (__int64)((__int64)(self));
    t1 = (unsigned char)((unsigned char)(v1007) & (unsigned char)1);
    if (t1 == (unsigned char)0) {
        v1009 = (unsigned int)(v1007 | (unsigned int)1);
        v1010 = (__int64)((__int64)str_empty);
        v1011 = (__int64)((__int64)BSFixedString_QEmptyString_empty);
        *(int*)BSFixedString_QEmptyString_local_static_guard = (int)(v1009);
        BSFixedString_ctor_char((__int64)(v1011), (__int64)(v1010));
        atexit((void(*)())(uintptr_t)atexit_BSFixedString_QEmptyString_empty);
    }
    v1039 = (__int64)((__int64)(*(__int64*)BSFixedString_QEmptyString_empty));
    if ((__int64)*(__int64*)((char*)(v1008) + 200) != v1039) {
        v1040 = *(HandleManager**)((char*)(v1008) + 16);
        v1041 = (unsigned int)((unsigned int)0);
        if (v1040 != (__int64)0) {
            count2 = (unsigned int)v1040->count;
            table2 = (__int64)v1040->table;
            v1044 = (__int64)((__int64)BSUntypedPointerHandle_21_5_hNull);
            v_lh0 = (int)(count2);
            v1045 = (__int64)((__int64)&v_lh0);
            v1046 = (__int64)((table2 != (__int64)0) ? v1044 : v1045);
            *(__int64*)((char*)((__int64)&spattacker) + 16) = (__int64)(table2);
            v1047 = (unsigned int)(*(int*)((char*)(v1046)));
            *(int*)((char*)((__int64)&spattacker) + 24) = (int)(v1047);
            v1048 = (__int64)((__int64)&spattacker + (__int64)16);
        } else {
            *(__int64*)((char*)((__int64)&spattacker) + 32) = (__int64)(v1041);
            *(int*)((char*)((__int64)&spattacker) + 40) = (int)((unsigned int)(v1041));
            v1048 = (__int64)((__int64)&spattacker + (__int64)32);
        }
        v1049 = (__int64)(*(__int64*)((char*)(v1048)));
        v1039 = (unsigned int)(*(int*)((char*)(v1048) + 8));
        *(__int64*)((char*)((__int64)&spattacker)) = (__int64)(v1041);
        *(__int64*)((char*)((__int64)&spattacker) + 48) = (__int64)(v1049);
        *(int*)((char*)((__int64)&spattacker) + 56) = (int)((unsigned int)(v1039));
        if ((unsigned int)(v1039) != (unsigned int)0) {
            v1050 = (__int64)((__int64)&spattacker);
            v1051 = (__int64)((__int64)&spattacker + (__int64)56);
            v1039 = (__int64)BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2((__int64)(v1051), (__int64)(v1050));
            v1041 = (__int64)(*(__int64*)((char*)((__int64)&spattacker)));
            v1049 = (__int64)(v1041);
            *(__int64*)((char*)((__int64)&spattacker) + 8) = (__int64)(v1041);
        } else {
            *(__int64*)((char*)((__int64)&spattacker) + 8) = (__int64)(v1049);
        }
        if (v1049 != (__int64)0) {
            if ((__int64)*(__int64*)((char*)(v1049) + 768) != (__int64)0) {
                v1064 = (__int64)(*(__int64*)((char*)(v1049)));
                v1065 = (__int64)(v1049);
                v1039 = (__int64)((__int64 (*)(__int64))(*(__int64*)((char*)(v1064) + 1120)))((__int64)(v1065));
                if (v1039 != (__int64)0) {
                    v1078 = (__int64)((__int64)(*(__int64*)FixedStrings_strProjectileNode));
                    if ((__int64)*(__int64*)((char*)(v1008) + 200) == v1078) {
                        v1079 = (__int64)(*(__int64*)((char*)(v1049)));
                        v1080 = (unsigned int)(*(unsigned char*)((char*)(v1008) + 48));
                        v1081 = (__int64)(v1049);
                        v1082 = (__int64)(*(__int64*)((char*)(v1049) + 768));
                        v1087 = (__int64)((__int64 (*)(__int64))(*(__int64*)((char*)(v1079) + 1296)))((__int64)(v1081));
                        v1096 = (unsigned int)(v1080);
                        v1097 = (__int64)(v1049);
                        v1098 = (__int64)(v1087);
                        v1099 = (__int64)(v1082);
                        v1104 = (__int64)AIProcess_GetWeaponBone((__int64)(v1099), (__int64)(v1097), (__int64)(v1098), (int)((int)(v1096)));
                        if (v1104 != (__int64)0) goto LocalL;
                    }
                    v1115 = (__int64)(*(__int64*)((char*)(v1049)));
                    v1116 = (__int64)(v1049);
                    v1104 = (__int64)((__int64 (*)(__int64))(*(__int64*)((char*)(v1115) + 1120)))((__int64)(v1116));
                    LocalL:;
                    v1128 = (unsigned char)((unsigned char)1);
                    v1129 = (__int64)(v1008 + (__int64)200);
                    v1130 = (__int64)(v1104);
                    v1131 = (unsigned int)(v1128);
                    objectByName = (__int64)BSUtilities_GetObjectByName((void*)(v1130), (void*)(v1129), true, true);
                    v1145 = (__int64)(v1008 + (__int64)184);
                    v1146 = (__int64)(objectByName);
                    v1039 = (__int64)NiPointer_NiAVObject_operator_assign_BGSObjectInstanceExtra((__int64)(v1145), (__int64)(v1146));
                }
            }
        }
        if (v1041 != (__int64)0) {
            v1160 = (__int64)(v1041 + (__int64)32);
            v1161 = (unsigned int)((int)(-1));
            t31 = (__int64)((__int64)&*(int*)((char*)(v1160) + 8));
            v1039 = (__int64)(uint32_t)_InterlockedDecrement((long*)(t31));
            t33 = (unsigned int)((unsigned int)(v1039) & 1023);
            if (t33 == (unsigned int)0) {
                v1163 = (__int64)(*(__int64*)((char*)(v1160)));
                v1039 = (__int64)((NiRefObject*)(v1160))->s1();
            }
        }
    }
    return (__int64)(v1039);
}
}   // namespace ns_CombatProjectileAimController_FinishLoadGame

// @f4 0x140ff38f0  game/ai/combat/CombatAimController.cpp:116
namespace ns_CombatProjectileAimController_GetObjectType {
extern uint32_t CombatProjectileAimController_GetClassType_local_static_guard;
extern const char str_CombatProjectileAimController[];
extern uint32_t CombatProjectileAimController_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatProjectileAimController_GetObjectType()
{
    if ((CombatProjectileAimController_GetClassType_local_static_guard & 1) == 0) {
        CombatProjectileAimController_GetClassType_local_static_guard |= 1;
        CombatProjectileAimController_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatProjectileAimController);
    }
    return CombatProjectileAimController_GetClassType_uiclassType;
}
}   // namespace ns_CombatProjectileAimController_GetObjectType

// @f4 0x140ff46a0  game/ai/combat/CombatAimController.cpp:1221
namespace ns_CombatProjectileAimController_CalculateAimOffset {
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float xx, float yy, float zz) : x(xx), y(yy), z(zz) {}
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &p) const {
    return NiPoint3(x - p.x, y - p.y, z - p.z);
  }
  NiPoint3 operator*(float w) const { return NiPoint3(x * w, y * w, z * w); }
  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  float lengthSquared() const { return x * x + y * y + z * z; }
};
struct Actor;
extern NiPoint3 NiPoint3_ZERO;
extern float fCombatAimProjectileAdjacentLocationDistance_uValue_str, fCombatAimProjectileVarianceLocationMult_uValue_str;
struct AimSetting {
  const void *type;
  float value;
};
extern AimSetting *pCombatAimProjectileVarianceMultArray[];
extern unsigned BSRandom_UnsignedInt();
extern float BSRandom_Float(float, float);
extern NiPoint3 CombatUtilities_GetTargetAttackOffset(Actor *, int);
extern float Actor_GetWidth(Actor *);
struct CombatProjectileAimController {
  char controller[0x34];
  unsigned Flags;
  char targetData[0x3c];
  NiPoint3 origin, target;
  char trackingData[0xc];
  NiPoint3 AimOffset;
  char varianceState[0x10];
  float fAimVariance;
  bool hasFlag(unsigned bit) const { return ((Flags >> bit) & 1) != 0; }
    void CalculateAimOffset(Actor *actor, const NiPoint3 &location, int slot);
};
void CombatProjectileAimController::CalculateAimOffset(Actor *apTarget, const NiPoint3 &arTargetAttackOffset,
                   int aeLOSLocation) {
  if (hasFlag(6))
    return;
  AimOffset = NiPoint3_ZERO;
  if (!apTarget || fAimVariance <= 0.0f)
    return;
  float scale = pCombatAimProjectileVarianceMultArray[aeLOSLocation]->value;
  if (aeLOSLocation && !hasFlag(15) &&
      (target - origin).lengthSquared() >
          fCombatAimProjectileAdjacentLocationDistance_uValue_str * fCombatAimProjectileAdjacentLocationDistance_uValue_str) {
    int adjacent = 3;
    if (aeLOSLocation == ACTOR_LOS_LOCATION_TORSO)
      adjacent = BSRandom_UnsignedInt() < 0x7fffffffu ? 2 : 4;
    NiPoint3 adjacentAttackOffset = CombatUtilities_GetTargetAttackOffset(apTarget, adjacent);
    NiPoint3 delta = adjacentAttackOffset - arTargetAttackOffset;
    float blend = BSRandom_Float(0.0f, fCombatAimProjectileVarianceLocationMult_uValue_str * fAimVariance);
    float weight = 1.0f - blend;
    AimOffset += delta * blend;
    scale = weight * scale + blend * pCombatAimProjectileVarianceMultArray[adjacent]->value;
  }
  float spread = Actor_GetWidth(apTarget) * (scale * fAimVariance) * 0.5f;
  AimOffset +=
      NiPoint3(BSRandom_Float(-spread, spread), BSRandom_Float(-spread, spread),
               BSRandom_Float(-spread, spread));
}
}   // namespace ns_CombatProjectileAimController_CalculateAimOffset

// @f4 0x140ff4bc0  game/ai/combat/CombatAimController.cpp:1506
namespace ns_CombatDisableAimController_ctor {
// The command's vtable.  src: RTTI (??_7CombatDisableAimController@@6B@)
extern "C" void* CombatDisableAimController_vftable;

// CombatAimController constructor (the aim-controller base class).
// src: reasoned name (0x140fef110, installs ??_7CombatAimController@@6B@)
extern "C" void CombatAimController_ctor(void* self, void* owner, uint32_t mode);

// Turns the controller on or off.  src: reasoned name
extern "C" void CombatDisableAimController_SetAttackingDisabled(void* self, bool active);

// The option bits a combat command is created with.  src: reasoned name
struct CommandOptions
{
    uint32_t bits;  // 0x00
};

// An aim controller that disables aiming while it is active.  src: RTTI
// (??_7CombatDisableAimController@@6B@)
struct CombatDisableAimController
{
    void* vtable;             // 0x00
    uint8_t base008[0x2c];    // 0x08  the CombatAimController part
    uint32_t flags;           // 0x34

    CombatDisableAimController(void* owner, uint32_t mode, CommandOptions options);
};

// src: RTTI (??_7CombatDisableAimController@@6B@)
CombatDisableAimController::CombatDisableAimController(void* apCombatController, uint32_t aePriority,
                                                       CommandOptions aFlags)
{
    CombatAimController_ctor(this, apCombatController, aePriority);
    this->vtable = &CombatDisableAimController_vftable;
    this->flags |= aFlags.bits | 0x11;
    if ((this->flags & 0x80000000u) != 0)
        CombatDisableAimController_SetAttackingDisabled(this, true);
}
}   // namespace ns_CombatDisableAimController_ctor

// @f4 0x140ff4c10  game/ai/combat/CombatAimController.cpp:1516
namespace ns_CombatDisableAimController_dtor {
struct CombatAimState;
struct CombatAimController
{
    const void* dispatch;
    uintptr_t referenceState;
    CombatAimState* aimState;
    uint8_t controllerState[0x1c];
    uint32_t flags;
};

extern const void* CombatDisableAimController_vftable[];
extern const void* CombatAimController_vftable[];
extern const void* CombatAimControllerBase_vftable[];

void CombatDisableAimController_SetAttackingDisabled(CombatAimController* controller, uint32_t state);
void CombatController_RemoveAimController(CombatAimState* aimState, CombatAimController* controller);
void CombatObjectBase_dtor(CombatAimController* controller);

void CombatDisableAimController_dtor(CombatAimController* controller)
{
    controller->dispatch = CombatDisableAimController_vftable;
    if (controller->flags & 0x80000000u)
    {
        CombatDisableAimController_SetAttackingDisabled(controller, 0);
    }

    controller->dispatch = CombatAimController_vftable;
    CombatAimState* aimState = controller->aimState;
    if (aimState)
    {
        CombatController_RemoveAimController(aimState, controller);
    }

    controller->dispatch = CombatAimControllerBase_vftable;
    return CombatObjectBase_dtor(controller);
}
}   // namespace ns_CombatDisableAimController_dtor

// @f4 0x140ff4c70  game/ai/combat/CombatAimController.cpp:1524
namespace ns_CombatDisableAimController_Update {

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
    // Q14: the copy constructor is written out; with the implicit one the saved registers are stored through rsp
    // instead of r11 and the function comes out 2 bytes longer.
    BSPointerHandle() { m_handle.m_handle = 0; }
    BSPointerHandle(const BSPointerHandle& arHandle) : m_handle(arHandle.m_handle) {}

    Handle m_handle;
};


// src: PC_PDB_2019 (NiPointer<Actor>)
// Q14: this stand-in has no destructor; the reference it holds is dropped by hand where it is used.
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
    // src: PC_PDB_2019 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

// src: reasoned name (the null actor handle)
extern BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;

// src: PC_PDB_2019 (CombatHandlePtr<Actor>: a cached pointer and a handle; the handle is only used when no pointer
// is cached)
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr() : pObject(0) {}
    CombatHandlePtr(T* apObject, BSPointerHandle<T> ahObject)
        : pObject(apObject), hObject(apObject ? BSUntypedPointerHandle_21_5_hNull : ahObject) {}

    T* pObject;                         // 00
    BSPointerHandle<T> hObject;         // 08
};

// src: PC_PDB_2019 (CombatController)
// src: reasoned layout (the attacker's handle at 68 and its cached pointer at 178)
class CombatController
{
public:
    // src: reasoned name (the actor this controller fights for)
    CombatHandlePtr<Actor> GetAttackerPtr() const
    {
        return CombatHandlePtr<Actor>(pAttacker, hAttacker);
    }

    uint64_t unk0;                      // 0
    uint64_t unk8;                      // 8
    uint64_t unk10;                     // 10
    uint64_t Map_pTerminator;                     // 18
    uint64_t unk20;                     // 20
    uint64_t Map_pTable;                     // 28
    uint64_t unk30;                     // 30
    uint64_t unk38;                     // 38
    uint64_t pCombatGroup;                     // 40
    uint64_t pCombatState;                     // 48
    uint64_t pCombatInventory;                     // 50
    uint64_t pCombatBlackboard;                     // 58
    uint64_t pBehaviorController;                     // 60
    BSPointerHandle<Actor> hAttacker;   // 68
    uint32_t hTarget_iBits;                     // 6c
    uint64_t unk70;                     // 70
    uint64_t unk78;                     // 78
    uint64_t pCurrentCombatStyle;                     // 80
    uint64_t unk88;                     // 88
    uint64_t unk90;                     // 90
    uint64_t AimControllerArray_pBuffer;                     // 98
    uint64_t unka0;                     // a0
    uint64_t unka8;                     // a8
    uint64_t pActiveAimController;                     // b0
    uint64_t pCurrentAimController;                     // b8
    uint64_t ViewControllerArray_pBuffer;                     // c0
    uint64_t unkc8;                     // c8
    uint64_t unkd0;                     // d0
    uint64_t pActiveViewController;                     // d8
    uint64_t CombatAreaArray_pBuffer;                     // e0
    uint64_t unke8;                     // e8
    uint64_t unkf0;                     // f0
    uint64_t pActiveCombatArea;                     // f8
    uint64_t TargetSelectorArray_pBuffer;                    // 100
    uint64_t unk108;                    // 108
    uint64_t unk110;                    // 110
    uint64_t spDefaultTargetSelector_m_pObject;                    // 118
    uint64_t pActiveTargetSelector;                    // 120
    uint64_t CombatObjectArray_pBuffer;                    // 128
    uint64_t unk130;                    // 130
    uint64_t unk138;                    // 138
    uint64_t unk140;                    // 140
    uint64_t unk148;                    // 148
    uint64_t unk150;                    // 150
    uint64_t BehaviorTreeMap_pTerminator;                    // 158
    uint64_t unk160;                    // 160
    uint64_t BehaviorTreeMap_pTable;                    // 168
    uint64_t unk170;                    // 170
    Actor* pAttacker;                   // 178
};

// src: PC_PDB_2019 (CombatAimController)
// src: reasoned layout (its combat controller at 10)
class CombatAimController
{
public:
    virtual ~CombatAimController();

    uint64_t unk8;                      // 08
    CombatController* pCombatController;    // 10
    uint64_t unk18;                     // 18
    uint64_t unk20;                     // 20
};

// src: PC_PDB_2019 (AITimer: the time a timer was started and the time it runs out)
class AITimer
{
public:
    float fStartTime;                   // 00
    float fTargetTime;                  // 04

    // src: reasoned name (starts the timer now with no target)
    void Start(float afNow) { fStartTime = afNow; fTargetTime = 0; }
};

// src: PC_PDB_2019 (CombatDisableAimController: its CombatAimController base is at 0; 0x40 bytes)
// src: reasoned layout (two states at 28 and 2c, flags at 34, a timer at 38)
class CombatDisableAimController : public CombatAimController
{
public:
    virtual void Update();
    // src: PC_PDB_2019 0x140ff4d90
    void SetAttackingDisabled(bool abDisabled);

    uint32_t uiDisabledState;           // 28
    uint32_t uiCurrentState;            // 2c
    uint32_t uiOwnerID;                     // 30
    uint32_t uiFlags;                   // 34
    AITimer Timer;                      // 38
};

// src: reasoned name (the current game time)
extern float AITimer_fTimer;
// src: reasoned name (the equip index of the default weapon slot)
extern BGSEquipIndex BGSEquipIndex_INVALID;

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>: holds the looked-up object, or the cached pointer when there was
// no handle to look up)
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(CombatHandlePtr<T> aPtr)
    {
        if (aPtr.hObject.m_handle.m_handle) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(aPtr.hObject, spObject);
            pObject = spObject;
        } else {
            pObject = aPtr.pObject;
        }
    }

    // src: reasoned name (the object the proxy stands for)
    T* GetPointer() const { return pObject; }

    NiPointer<T> spObject;              // 00
    T* pObject;                         // 08
};

// src: PC_PDB_2019 0x140ff4c70
void CombatDisableAimController::Update()
{
    // Restart the timer now.
    Timer.Start(AITimer_fTimer);
    // Q14: the flag is tested as a shifted byte; 'uiFlags & 0x40000000' tests the dword in place.
    if ((uint8_t)(uiFlags >> 30) & 1) {
        // Look up the actor this controller's combat controller fights for.
        CombatController* pController = pCombatController;
        CombatHandlePtrProxy<Actor> spattacker(pController ? pController->GetAttackerPtr() : CombatHandlePtr<Actor>());
        // Q14: the looked-up reference is copied out and dropped by hand at the end; a proxy that drops it in its
        // own destructor keeps the pointer only in its stack slot and reads it back for the release.
        Actor* pLookedUp = spattacker.spObject;
        // Aiming stays enabled while the attacker is attacking; otherwise take the disabled state.
        uint32_t uiState = 0;
        if (!spattacker.GetPointer()->IsAttacking(BGSEquipIndex_INVALID))
            uiState = uiDisabledState;
        uiCurrentState = uiState;
        // Let the attacker attack again if attacking was disabled.
        if (uiFlags & 0x80000000)
            SetAttackingDisabled(false);
        if (pLookedUp)
            pLookedUp->DecRefCount();
    }
}
}   // namespace ns_CombatDisableAimController_Update

// @f4 0x140ff4e90  game/ai/combat/CombatAimController.cpp:117
namespace ns_CombatDisableAimController_GetObjectType {
// CombatDisableAimController_GetObjectType: 57 bytes.
// src: disasm analysis - singleton getter with lazy initialization
extern "C" uint32_t CombatDisableAimController_GetClassType_local_static_guard;  // init flag
extern "C" uint32_t CombatDisableAimController_GetClassType_uiclassType;  // cached singleton (32-bit handle)
extern "C" uint32_t CombatObjectBase_GenerateClassType(const char* name);

uint32_t CombatDisableAimController_GetObjectType(void)
{
    uint32_t flag = CombatDisableAimController_GetClassType_local_static_guard;

    if ((flag & 1) == 0) {
        // Slow path: initialize
        flag |= 1;
        CombatDisableAimController_GetClassType_local_static_guard = flag;

        uint32_t result = CombatObjectBase_GenerateClassType("CombatDisableAimController");
        CombatDisableAimController_GetClassType_uiclassType = result;

        return result;
    }

    // Fast path: return cached
    return CombatDisableAimController_GetClassType_uiclassType;
}
}   // namespace ns_CombatDisableAimController_GetObjectType

// @f4 0x140ff4ed0  game/ai/combat/CombatAimController.cpp:1573
namespace ns_CombatMatchTargetAimController_ctor {
struct CombatMatchTargetAimController;
struct Arg2;

struct CombatMatchTargetAimController
{
	void** pVtable;
	char pad08[0x1c];
	unsigned int hTarget;
};

struct Arg2
{
	unsigned int u0;
};

extern void* CombatMatchTargetAimController_vftable[];
void CombatAimController_ctor(CombatMatchTargetAimController*, unsigned __int64, unsigned int);

CombatMatchTargetAimController* CombatMatchTargetAimController_ctor(CombatMatchTargetAimController* apThis, unsigned __int64 apCombatController, Arg2* ahTarget, unsigned int aePriority)
{
	CombatAimController_ctor(apThis, apCombatController, (unsigned int)aePriority);
	apThis->pVtable = CombatMatchTargetAimController_vftable;
	apThis->hTarget = ahTarget->u0;
	return apThis;
}
}   // namespace ns_CombatMatchTargetAimController_ctor

// @f4 0x140ff4f10  game/ai/combat/CombatAimController.cpp:1579
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatMatchTargetAimController_Update {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS

extern bool Actor_GetLookAtTarget(const Actor *self, NiPoint3 &arPoint);
extern float Actor_GetAimLooking(const Actor *self);
extern float Actor_GetAimHeading(const Actor *self);

// Movement state slot 16 returns the vertical component of the eye position.
struct MovementStateVTable {
  void (*preceding[16])();
  float (*DoGetLookingHeight)(const IMovementState *);
};
static inline float GetLookingHeight(const IMovementState *state) {
  return (*reinterpret_cast<const MovementStateVTable *const *>(state))->DoGetLookingHeight(state);
}

template<class T> class CombatHandlePtrProxy {
public:
  T *pObject;
  BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > hObject;
  explicit CombatHandlePtrProxy(T *object) : pObject(object), hObject() {}
};


template<class T> class CombatHandlePtr {
public:
  NiPointer<T> spObject;
  T *pObject;
};

class CombatTargetPtr : public CombatHandlePtr<TESObjectREFR> {
public:
  Actor *pActor;
  CombatTargetPtr(const CombatTargetPtrProxy &arProxy);
};

template<class T> class CombatFlagsT {
public:
  T Flags;
  void Set(unsigned bit, bool value) {
    if (value)
      Flags |= 1u << bit;
    else
      Flags &= ~(1u << bit);
  }
};

extern float AITimer_fTimer;
extern float fCombatAimMatchTargetAimDistance_uValue_str, fCombatAimMatchTargetUpdateTime_uValue_str;
class CombatUtilities {
public:
  static NiPoint3 &CalculateHeadingVector(float afHeadingAngle, float afLookingAngle, NiPoint3 &arHeadingVector);
};

static inline void StartTimer(AITimer &timer, float time) {
  timer.fStartTime = AITimer_fTimer;
  timer.fTargetTime = time;
}


class CombatAimController : public CombatAimControllerBase {
public:
  CombatController *pCombatController;
  NiPoint3 AimLocation;
  BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;
  unsigned ePriority, eCurrentPriority, uiOwnerID;
  CombatFlagsT<int> Flags;
  AITimer UpdateTimer;

  CombatTargetPtrProxy GetTarget() const;
};

class CombatMatchTargetAimController : public CombatAimController {
public:
  virtual void Update();
};

// src: PC_PDB_2019 0x140ff4f10
void CombatMatchTargetAimController::Update() {
  StartTimer(UpdateTimer, 0.0f);
  Flags.Set(0, false);
  const CombatHandlePtrProxy<Actor> &target = CombatHandlePtrProxy<Actor>(CombatTargetPtr(GetTarget()).pActor);
  if (Actor *pTargetActor = target.pObject) {
    NiPoint3 targetAimLocation = NiPoint3::ZERO;
    if (!Actor_GetLookAtTarget(pTargetActor, targetAimLocation)) {
      float fDistance = fCombatAimMatchTargetAimDistance_uValue_str;
      __declspec(align(16)) NiPoint3A aimOffset =
          CombatUtilities::CalculateHeadingVector(Actor_GetAimHeading(pTargetActor), Actor_GetAimLooking(pTargetActor),
                                                   targetAimLocation) * fDistance;
      __declspec(align(16)) NiPoint3A eyeHeight(NiPoint3(0.0f, 0.0f, GetLookingHeight(pTargetActor)));
      NiPoint3A eyePosition(_mm_add_ps(_mm_load_ps(&pTargetActor->data.Location.x), _mm_load_ps(&eyeHeight.x)));
      aimOffset += eyePosition;
      targetAimLocation = NiPoint3A(_mm_load_ps(&aimOffset.x));
    }
    AimLocation = targetAimLocation;
    StartTimer(UpdateTimer, 0.0f);
    Flags.Set(0, true);
  }
  StartTimer(UpdateTimer, fCombatAimMatchTargetUpdateTime_uValue_str);
}
}   // namespace ns_CombatMatchTargetAimController_Update
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140ff50f0  game/ai/combat/CombatAimController.cpp:118
namespace ns_CombatMatchTargetAimController_GetObjectType {
extern uint32_t CombatMatchTargetAimController_GetClassType_local_static_guard;
extern const char str_CombatMatchTargetAimController[];
extern uint32_t CombatMatchTargetAimController_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatMatchTargetAimController_GetObjectType()
{
    if ((CombatMatchTargetAimController_GetClassType_local_static_guard & 1) == 0) {
        CombatMatchTargetAimController_GetClassType_local_static_guard |= 1;
        CombatMatchTargetAimController_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatMatchTargetAimController);
    }
    return CombatMatchTargetAimController_GetClassType_uiclassType;
}
}   // namespace ns_CombatMatchTargetAimController_GetObjectType

// @f4 0x140ff5130  game/ai/combat/CombatAimController.cpp:1624
namespace ns_CombatProjectileDebugData_ProjectileData_ctor {
struct Member10
{
	char data[0x8];
};

struct ProjectileData
{
	char pad00[0x10];
	Member10 k10;
	unsigned __int64 spProjectile;
	char pad20[0x4];
	unsigned int UpdateTimer_fStartTime;
	unsigned int UpdateTimer_fTargetTime;
};
void BSTArrayHeapAllocator_ctor(ProjectileData* apThis);
void BSTArrayBase_ctor(void* apThis);

ProjectileData* CombatProjectileDebugData_ProjectileData_ctor(ProjectileData* apThis)
{
	BSTArrayHeapAllocator_ctor(apThis);
	BSTArrayBase_ctor(&apThis->k10);
	apThis->spProjectile = 0;
	apThis->UpdateTimer_fStartTime = 0xff7fffff;
	apThis->UpdateTimer_fTargetTime = 0xff7fffff;
	return apThis;
}
}   // namespace ns_CombatProjectileDebugData_ProjectileData_ctor

// @f4 0x140ff5170  game/ai/combat/CombatAimController.cpp:1629
namespace ns_CombatProjectileDebugData_ProjectileData_dtor {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class BSTArrayHeapAllocator_dtor_ : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_dtor_() throw();
};

struct BSTArrayBase_dtor_ : public BSTArrayBase
{
    ~BSTArrayBase_dtor_() throw();
};

struct NiPoint3Pair
{
    NiPoint3 first;
    NiPoint3 second;
};

class LocalLocationArray : public BSTArrayHeapAllocator_dtor_, public BSTArrayBase_dtor_
{
public:
    ~LocalLocationArray() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};


struct Projectile
{
    char pad000[0x20];
    HandleRefObject handleRef;   // 0x20
};

struct ProjectilePointer
{
    ~ProjectilePointer() throw()
    {
        if (pObject)
        {
            HandleRefObject* ref = &pObject->handleRef;
            if ((AtomicDecrement(&ref->refCount) & 0x3ff) == 0)
                ref->DeleteThis();
        }
    }
    Projectile* pObject;
};

struct ProjectileData
{
    ~ProjectileData() throw();

    LocalLocationArray LocationArray;      // 0x00
    ProjectilePointer spProjectile;   // 0x18
    uint32_t eStatus;                           // 0x20
    uint32_t UpdateTimer;                       // 0x24
};

// src: PC_PDB_2019 0x140ff5170
ProjectileData::~ProjectileData() throw()
{
}
}   // namespace ns_CombatProjectileDebugData_ProjectileData_dtor

// @f4 0x140ff5a60  game/ai/combat/CombatAimController.cpp:1800
namespace ns_CombatProjectileDebugData_LoadGame {
struct Reader;
struct NiRefObject { virtual ~NiRefObject(); virtual void Delete() = 0; long count; };
static NiRefObject* GetReference(Projectile* projectile)
{
    return reinterpret_cast<NiRefObject*>(reinterpret_cast<char*>(projectile) + 0x20);
}
struct Segment { NiPoint3 start, end; };
struct Samples { BSTArrayHeapAllocator storage; BSTArrayBase base; };
struct Trace {
    Samples segments;
    Projectile* projectile;
    unsigned status;
    NiPoint2 time;
};
extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*);
extern void* MemoryManager_Allocate(MemoryManager*, size_t, unsigned, bool);
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator*, unsigned, unsigned);
extern bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator*, unsigned, unsigned, unsigned, unsigned, unsigned);
extern void BSTArray_SetSize_CombatProjectileDebugData(Samples*, unsigned);
extern void BGSLoadGameBuffer_LoadDataEndian(Reader*, void*, unsigned, unsigned);
extern void BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(Reader*, unsigned*);
extern void AITimeStamp_LoadGame(float*, Reader*);
extern void AITimer_LoadGame(NiPoint2*, Reader*);
extern unsigned BGSLoadGameBuffer_LoadVariableSizedValue(Reader*);
extern void BGSLoadGameBuffer_LoadFormID(Reader*, unsigned*);
extern TESForm* TESForm_GetFormByNumericID(unsigned);
struct CombatProjectileDebugData {
    void* methods;
    void* owner;
    Samples traces;
    NiPoint3 points[13];
    NiPoint2 pairs[3];
    float values[4];
    unsigned reference;
    float time;
};
extern void CombatObjectT_LoadGame_CombatObject(CombatProjectileDebugData*, Reader*);
static inline Trace* InitializeTrace(Trace* trace)
{
    BSTArrayHeapAllocator_ctor(&trace->segments.storage);
    BSTArrayBase_ctor(&trace->segments.base);
    trace->projectile = 0;
    trace->time.x = -FLT_MAX;
    trace->time.y = -FLT_MAX;
    return trace;
}
static inline Trace* NewTrace()
{
    if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Trace* trace = static_cast<Trace*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(Trace), 0, false));
    return trace ? InitializeTrace(trace) : 0;
}
static inline void ResizeSegments(Samples& samples, unsigned count)
{
    if (count == 0) {
        if (samples.storage.data) samples.base.size = 0;
    } else if (count != samples.base.size) {
        unsigned capacity = samples.storage.capacity;
        if (count > capacity) {
            bool ok;
            if (capacity == 0)
                ok = BSTArrayHeapAllocator_Allocate(&samples.storage, count, sizeof(Segment));
            else
                ok = BSTArrayHeapAllocator_Reallocate(&samples.storage, count, samples.base.size, 0, 0, sizeof(Segment));
            if (!ok) return;
        }
    }
    samples.base.size = count;
}
static inline void AssignProjectile(Projectile*& slot, Projectile* projectile)
{
    Projectile* previous = slot;
    if (previous != projectile) {
        if (projectile) _InterlockedIncrement(&GetReference(projectile)->count);
        slot = projectile;
        if (previous) {
            NiRefObject* ref = GetReference(previous);
            if (!(_InterlockedDecrement(&ref->count) & 0x3ff)) ref->Delete();
        }
    }
}
void CombatProjectileDebugData_LoadGame(CombatProjectileDebugData* data, Reader* apLoadGameBuffer)
{
    CombatObjectT_LoadGame_CombatObject(data, apLoadGameBuffer);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &data->points[0], 12, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &data->points[1], 12, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &data->points[2], 12, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &data->points[3], 12, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &data->points[4], 12, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &data->points[5], 12, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &data->points[6], 12, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &data->points[7], 12, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &data->points[8], 12, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &data->points[9], 12, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &data->points[10], 12, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &data->points[11], 12, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &data->points[12], 12, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &data->pairs[0], 8, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &data->pairs[1], 8, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &data->pairs[2], 8, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &data->values[0], 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &data->values[1], 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &data->values[2], 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &data->values[3], 4, 4);
    BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(apLoadGameBuffer, &data->reference);
    AITimeStamp_LoadGame(&data->time, apLoadGameBuffer);
    unsigned count = BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
    BSTArray_SetSize_CombatProjectileDebugData(&data->traces, count);
    for (unsigned i = 0; i < count; ++i) {
        Trace*& trace = static_cast<Trace**>(data->traces.storage.data)[i];
        trace = NewTrace();
        unsigned segmentCount = BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
        ResizeSegments(trace->segments, segmentCount);
        for (unsigned j = 0; j < segmentCount; ++j) {
            Segment& segment = static_cast<Segment*>(trace->segments.storage.data)[j];
            BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &segment.start, 12, 4);
            BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &segment.end, 12, 4);
        }
        unsigned formId = 0;
        BGSLoadGameBuffer_LoadFormID(apLoadGameBuffer, &formId);
        Projectile* projectile = dynamic_cast<Projectile*>(TESForm_GetFormByNumericID(formId));
        AssignProjectile(trace->projectile, projectile);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &trace->status, 4, 4);
        trace->status = !trace->status && !trace->projectile ? 2 : trace->status;
        AITimer_LoadGame(&trace->time, apLoadGameBuffer);
    }
}
}   // namespace ns_CombatProjectileDebugData_LoadGame

// @f4 0x140ff5f00  game/ai/AIProcess.h:1380
namespace ns_CombatAimController_lambda_9d0f66d2_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int CombatAimController_lambda_9d0f66d2_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_CombatAimController_lambda_9d0f66d2_operator_call

// @f4 0x140ff5f30  game/ai/AIProcess.h:1395
namespace ns_CombatAimController_lambda_c801f881_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int CombatAimController_lambda_c801f881_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_CombatAimController_lambda_c801f881_operator_call

// @f4 0x140ff5f50  game/ai/combat/CombatAimController.cpp:388
extern "C" void* TESObjectREFR_GetWorldLocation(void* self, void* out);

struct Out {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
};

extern "C" bool GetWorldLocation(void* self, Out* out)
{
    uint8_t buf[0x20];
    void* result = TESObjectREFR_GetWorldLocation(self, buf);
    uint8_t* src = reinterpret_cast<uint8_t*>(result);
    out->unk00 = *reinterpret_cast<uint32_t*>(src);
    out->unk04 = *reinterpret_cast<uint32_t*>(src + 4);
    uint32_t v = *reinterpret_cast<uint32_t*>(src + 8);
    uint64_t q = *reinterpret_cast<uint64_t*>(src + 0x10);
    out->unk10 = q;
    out->unk08 = v;
    return true;
}

// @f4 0x140ff5fa0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatAimController_lambda_ae9ef768_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool CombatAimController_lambda_ae9ef768_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData((char*)BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_CombatAimController_lambda_ae9ef768_operator_call

// @f4 0x140ff6020  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatAimController_lambda_412b460f_operator_call {
// <lambda_412b460f3b48b5e867f587bc9584ae3e>::operator()
// src: PDB 1.10.155 (CombatAimController.obj)

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

extern void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void *streamer, void *entry, unsigned int flags);

struct ResHandle {
	unsigned int pEntry;
};

bool CombatAimController_lambda_412b460f_operator_call(ResHandle *aHandle, void **a2)
{
	void *entry = *a2;
	if (entry) {
		char *streamer = (char *)BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200;
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(streamer, entry, aHandle->pEntry);
	}
	return false;
}
}   // namespace ns_CombatAimController_lambda_412b460f_operator_call

// @f4 0x140ff60a0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatAimController_lambda_ac41a58d_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool CombatAimController_lambda_ac41a58d_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatAimController_lambda_ac41a58d_operator_call

// @f4 0x140ff6130  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatAimController_lambda_a11ccb61_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool CombatAimController_lambda_a11ccb61_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_CombatAimController_lambda_a11ccb61_operator_call

// @f4 0x140ff6180  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatAimController_lambda_a11ccb61_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatAimController_lambda_a11ccb61_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_CombatAimController_lambda_a11ccb61_helper_func_cdecl

// @f4 0x140ff6200  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatAimController_lambda_05291c0f_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool CombatAimController_lambda_05291c0f_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatAimController_lambda_05291c0f_operator_call

// @f4 0x140ff6220  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatAimController_lambda_05291c0f_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool CombatAimController_lambda_05291c0f_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatAimController_lambda_05291c0f_helper_func_cdecl

// @f4 0x140ff6270  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatAimController_lambda_f2ad5247_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool CombatAimController_lambda_f2ad5247_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_CombatAimController_lambda_f2ad5247_operator_call

// @f4 0x140ff62c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatAimController_lambda_f2ad5247_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatAimController_lambda_f2ad5247_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_CombatAimController_lambda_f2ad5247_helper_func_cdecl

// @f4 0x140ff6340  game/ai/AIProcess.h:1441
namespace ns_CombatAimController_lambda_9467d1e5_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int CombatAimController_lambda_9467d1e5_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_CombatAimController_lambda_9467d1e5_operator_call

// @f4 0x140ff6380  game/ai/AIProcess.h:1453
namespace ns_CombatAimController_lambda_b6c60809_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int CombatAimController_lambda_b6c60809_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_CombatAimController_lambda_b6c60809_operator_call

// @f4 0x140ff63c0  game/ai/AIProcess.h:1441
namespace ns_CombatAimController_lambda_82c0bc82_operator_call {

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

uint32_t CombatAimController_lambda_82c0bc82_operator_call(Functor* self, Form** arEquippedItem)
{
    return (*self)(arEquippedItem);
}
}   // namespace ns_CombatAimController_lambda_82c0bc82_operator_call

// @f4 0x140ff6450  game/ai/combat/CombatUtilities.h:209
extern "C" {
    float CombatUtilities_CalculateDistanceSquared_NiPoint3(void* param1, void* param2);
}

struct TargetObject {
    float unk_field_0;
    uint32_t unk_field_4;
};

void* CombatUtilities_CheckDistance_TESObjectREFR_NiPoint3(TargetObject* self, void* param_rdx, void* param_r8) {
    void* param_rax = *(void**)param_rdx;
    float result_xmm0 = CombatUtilities_CalculateDistanceSquared_NiPoint3(param_rax, param_r8);
    self->unk_field_4 = 0;
    self->unk_field_0 = result_xmm0;
    return self;
}

// @f4 0x140ff6480  game/ai/combat/CombatUtilities.h:209
namespace ns_CombatUtilities_CheckDistance_CombatHandlePtr_Actor_CombatTargetPtr {
struct Pair
{
    float value;
    uint32_t extra;
};

struct Node
{
    void* pad0;
    void* data;     // 0x08
};

float CombatUtilities_CalculateDistanceSquared_TESObjectREFR(void* a, void* b);

Pair* CombatUtilities_CheckDistance_CombatHandlePtr_Actor_CombatTargetPtr(Pair* out, Node* arArg1, Node* arArg2)
{
    float v = CombatUtilities_CalculateDistanceSquared_TESObjectREFR(arArg1->data, arArg2->data);
    out->extra = 0;
    out->value = v;
    return out;
}
}   // namespace ns_CombatUtilities_CheckDistance_CombatHandlePtr_Actor_CombatTargetPtr

// @f4 0x140ff6550  bscore/bstarrayalg.h:137
namespace ns_ClearArray_CombatProjectileDebugData {
// Clears an array of owned records: destroys every element, then frees the block when asked.

// The empty functor handed to the element-destroy pass.
struct DestroyFunctor {
};

// An array of record pointers: heap block, then the element count.
struct RecordArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

void BSTArray_ForEach_CombatProjectileDebugData(RecordArray* array, DestroyFunctor* functor);

void ClearArray_CombatProjectileDebugData(RecordArray* array, bool abFreeMemory)
{
    DestroyFunctor functor;
    BSTArray_ForEach_CombatProjectileDebugData(array, &functor);
    if (array->heap.data) {
        if (abFreeMemory) {
            array->heap.Deallocate();
        }
        array->base.size = 0;
    }
}
}   // namespace ns_ClearArray_CombatProjectileDebugData

// @f4 0x140ff6680  game/savegame/buffers/BGSSaveGameBuffer.h:147
namespace ns_BGSSaveGameBuffer_SaveSimpleData_NiPoint2 {
struct BGSSaveGameBuffer
{
    void* allocator;
    unsigned char* data;
    uint32_t capacity;
    uint32_t size;
};

void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer* buffer, uint32_t capacity);


void BGSSaveGameBuffer_SaveSimpleData_NiPoint2(BGSSaveGameBuffer* buffer, NiPoint2 aData)
{
    const uint32_t nextSize = buffer->size + sizeof(aData);
    if (nextSize > buffer->capacity)
        BGSSaveGameBuffer_ExpandBuffer(buffer, nextSize);
    memcpy(buffer->data + buffer->size, &aData, sizeof(aData));
    buffer->size = nextSize;
}
}   // namespace ns_BGSSaveGameBuffer_SaveSimpleData_NiPoint2

// @f4 0x140ff66e0  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_CombatAimController_ctor {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

extern char AutoRegisterFactory_vftable_CombatAimController;
extern char AutoRegisterCombatObject_CombatAimController_vftable;
extern unsigned int CombatAimController_GetClassType_uiclassType;
extern unsigned int CombatAimController_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatAimController_ctor(Registrant* object)
{
    if ((CombatAimController_GetClassType_local_static_guard & 1) == 0) {
        CombatAimController_GetClassType_local_static_guard |= 1;
        CombatAimController_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatAimController");
    }
    unsigned int handle;
    unsigned int id = CombatAimController_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_CombatAimController;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatAimController_vftable;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatAimController_ctor

// @f4 0x140ff67d0  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_CombatDisableAimController_ctor {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

extern char AutoRegisterFactory_vftable_CombatDisableAimController;
extern char AutoRegisterCombatObject_CombatDisableAimController_vftable;
extern unsigned int CombatDisableAimController_GetClassType_uiclassType;
extern unsigned int CombatDisableAimController_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatDisableAimController_ctor(Registrant* object)
{
    if ((CombatDisableAimController_GetClassType_local_static_guard & 1) == 0) {
        CombatDisableAimController_GetClassType_local_static_guard |= 1;
        CombatDisableAimController_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatDisableAimController");
    }
    unsigned int handle;
    unsigned int id = CombatDisableAimController_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_CombatDisableAimController;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatDisableAimController_vftable;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatDisableAimController_ctor

// @f4 0x140ff68c0  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_CombatMatchTargetAimController_ctor {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

extern char AutoRegisterFactory_vftable_CombatMatchTargetAimController;
extern char AutoRegisterCombatObject_CombatMatchTargetAimController_vftable;
extern unsigned int CombatMatchTargetAimController_GetClassType_uiclassType;
extern unsigned int CombatMatchTargetAimController_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatMatchTargetAimController_ctor(Registrant* object)
{
    if ((CombatMatchTargetAimController_GetClassType_local_static_guard & 1) == 0) {
        CombatMatchTargetAimController_GetClassType_local_static_guard |= 1;
        CombatMatchTargetAimController_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMatchTargetAimController");
    }
    unsigned int handle;
    unsigned int id = CombatMatchTargetAimController_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_CombatMatchTargetAimController;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatMatchTargetAimController_vftable;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatMatchTargetAimController_ctor

// @f4 0x140ff69b0  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_CombatMeleeAimController_ctor {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

extern char AutoRegisterFactory_vftable_CombatMeleeAimController;
extern char AutoRegisterCombatObject_CombatMeleeAimController_vftable;
extern unsigned int CombatMeleeAimController_GetClassType_uiclassType;
extern unsigned int CombatMeleeAimController_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatMeleeAimController_ctor(Registrant* object)
{
    if ((CombatMeleeAimController_GetClassType_local_static_guard & 1) == 0) {
        CombatMeleeAimController_GetClassType_local_static_guard |= 1;
        CombatMeleeAimController_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMeleeAimController");
    }
    unsigned int handle;
    unsigned int id = CombatMeleeAimController_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_CombatMeleeAimController;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatMeleeAimController_vftable;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatMeleeAimController_ctor

// @f4 0x140ff6aa0  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_CombatProjectileAimController_ctor {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

extern char AutoRegisterFactory_vftable_CombatProjectileAimController;
extern char AutoRegisterCombatObject_CombatProjectileAimController_vftable;
extern unsigned int CombatProjectileAimController_GetClassType_uiclassType;
extern unsigned int CombatProjectileAimController_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatProjectileAimController_ctor(Registrant* object)
{
    if ((CombatProjectileAimController_GetClassType_local_static_guard & 1) == 0) {
        CombatProjectileAimController_GetClassType_local_static_guard |= 1;
        CombatProjectileAimController_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatProjectileAimController");
    }
    unsigned int handle;
    unsigned int id = CombatProjectileAimController_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_CombatProjectileAimController;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatProjectileAimController_vftable;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatProjectileAimController_ctor

// @f4 0x140ff6b90  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_CombatProjectileDebugData_ctor {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

extern char AutoRegisterFactory_vftable_CombatProjectileDebugData;
extern char AutoRegisterCombatObject_CombatProjectileDebugData_vftable;
extern unsigned int CombatProjectileDebugData_GetClassType_uiclassType;
extern unsigned int CombatProjectileDebugData_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatProjectileDebugData_ctor(Registrant* object)
{
    if ((CombatProjectileDebugData_GetClassType_local_static_guard & 1) == 0) {
        CombatProjectileDebugData_GetClassType_local_static_guard |= 1;
        CombatProjectileDebugData_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatProjectileDebugData");
    }
    unsigned int handle;
    unsigned int id = CombatProjectileDebugData_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_CombatProjectileDebugData;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatProjectileDebugData_vftable;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatProjectileDebugData_ctor

// @f4 0x140ff6c80  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_CombatTrackTargetAimController_ctor {
struct CombatFactoryRegistration
{
    const void* vtable;
};
struct FactoryEntry
{
    uint32_t key;
    CombatFactoryRegistration* creator;
    FactoryEntry* next;
};

struct FactoryTable
{
    uint32_t allocationFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    const FactoryEntry* chainEnd;
    FactoryEntry inlineEntries[512];
    FactoryEntry* entries;
};

struct FactoryManager
{
    const void* vtable;
    FactoryTable table;
};

struct FactoryKeyPolicy {};

extern const void* AutoRegisterFactory_vftable_CombatTrackTargetAimController;
extern const void* AutoRegisterCombatObject_CombatTrackTargetAimController_vftable;
extern uint32_t CombatTrackTargetAimController_GetClassType_uiclassType;
extern uint32_t CombatTrackTargetAimController_GetClassType_local_static_guard;

uint32_t CombatObjectBase_GenerateClassType(const char* name);
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryTable* table, FactoryEntry* entries, uint32_t hash,
                   const uint32_t* key, CombatFactoryRegistration* const* creator, const FactoryKeyPolicy* policy);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryTable* table);

CombatFactoryRegistration* AutoRegisterCombatObject_CombatTrackTargetAimController_ctor(CombatFactoryRegistration* registration)
{
    uint32_t key;
    if (!(CombatTrackTargetAimController_GetClassType_local_static_guard & 1))
    {
        CombatTrackTargetAimController_GetClassType_local_static_guard |= 1;
        key = CombatObjectBase_GenerateClassType("CombatTrackTargetAimController");
        CombatTrackTargetAimController_GetClassType_uiclassType = key;
    }
    else
    {
        key = CombatTrackTargetAimController_GetClassType_uiclassType;
    }

    {
        uint32_t keyEntry = key;
        uint32_t hash;
        CombatFactoryRegistration* creator = registration;
        registration->vtable = &AutoRegisterFactory_vftable_CombatTrackTargetAimController;
        FactoryTable* table = &BSTSingletonImplicit_QInstance_CombatObjectBase()->table;
        BSCRC32_GenerateCRC_2(&hash, key, 0);
        const uint32_t creatorHash = hash;
        FactoryKeyPolicy policy;
        if (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(table, table->entries, creatorHash, &keyEntry, &creator, &policy))
        {
            do
            {
                BSTScatterTableBase_Rehash_CombatObjectBase_512(table);
            } while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(table, table->entries, creatorHash, &keyEntry, &creator, &policy));
        }
    }
    registration->vtable = &AutoRegisterCombatObject_CombatTrackTargetAimController_vftable;
    return registration;
}
}   // namespace ns_AutoRegisterCombatObject_CombatTrackTargetAimController_ctor

// @f4 0x140ff6d70  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatAimController {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatAimController;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatAimController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatAimController, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatAimController, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatAimController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatAimController, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatAimController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatAimController

// @f4 0x140ff6dc0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatDisableAimController {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatDisableAimController;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatDisableAimController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatDisableAimController, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatDisableAimController, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatDisableAimController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatDisableAimController, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatDisableAimController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatDisableAimController

// @f4 0x140ff6e10  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatMatchTargetAimController {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatMatchTargetAimController;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatMatchTargetAimController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatMatchTargetAimController, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatMatchTargetAimController, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatMatchTargetAimController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatMatchTargetAimController, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatMatchTargetAimController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMatchTargetAimController

// @f4 0x140ff6e60  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatMeleeAimController {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatMeleeAimController;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatMeleeAimController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatMeleeAimController, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatMeleeAimController, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatMeleeAimController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatMeleeAimController, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatMeleeAimController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMeleeAimController

// @f4 0x140ff6eb0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatProjectileAimController {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatProjectileAimController;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatProjectileAimController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatProjectileAimController, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatProjectileAimController, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatProjectileAimController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatProjectileAimController, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatProjectileAimController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatProjectileAimController

// @f4 0x140ff6f00  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatProjectileDebugData {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatProjectileDebugData;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatProjectileDebugData, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatProjectileDebugData, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatProjectileDebugData, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatProjectileDebugData, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatProjectileDebugData, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatProjectileDebugData, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatProjectileDebugData

// @f4 0x140ff6f50  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatTrackTargetAimController {
extern char AutoRegisterFactory_vftable_CombatTrackTargetAimController;
extern char AutoRegisterCreator_vftable_CombatTrackTargetAimController;

// Registers a creator object with the factory manager that owns the created class.
// src: RTTI (AutoRegisterCreator / BSTCreateFactoryManager)
class AutoRegisterCreator
{
public:
    AutoRegisterCreator* AutoRegisterCreator_ctor_CombatTrackTargetAimController(unsigned long long typeId);

private:
    void* vtable;
};

struct FactoryManager
{
    void* owner;
    void* listEntry;
};

// Looks up the factory manager that adopted the creator's object.
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase(AutoRegisterCreator* pending, unsigned long long typeId);

// Stores the pending creator in the manager's registration list.
void BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(void** entry, unsigned long long typeId, AutoRegisterCreator** pending);

// Installs the class's interface tables and files the creator's object with the manager.
AutoRegisterCreator* AutoRegisterCreator::AutoRegisterCreator_ctor_CombatTrackTargetAimController(unsigned long long arIdentifier)
{
    this->vtable = &AutoRegisterFactory_vftable_CombatTrackTargetAimController;
    AutoRegisterCreator* pending = this;
    FactoryManager* manager = BSTSingletonImplicit_QInstance_CombatObjectBase(this, arIdentifier);
    BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(&manager->listEntry, arIdentifier, &pending);
    this->vtable = &AutoRegisterCreator_vftable_CombatTrackTargetAimController;
    return this;
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatTrackTargetAimController

// @f4 0x140ff6fa0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatAimController {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatAimController;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatAimController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatAimController

// @f4 0x140ff6ff0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatDisableAimController {
// vtable of AutoRegisterFactory<BSTDerivedCreator<CombatDisableAimController, CombatObjectBase>,
// BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
extern const void* const AutoRegisterFactory_vftable_CombatDisableAimController;

void* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(void* creators, const unsigned int& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<CombatDisableAimController, CombatObjectBase>, ...> (constructor):
// registers the factory under its key with the combat object factory manager.
const void** AutoRegisterFactory_CombatDisableAimController(const void** factory, const unsigned int& aIdentifier)
{
    *factory = &AutoRegisterFactory_vftable_CombatDisableAimController;
    const void* self = factory;
    BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(static_cast<char*>(BSTSingletonImplicit_QInstance_CombatObjectBase()) + 8, aIdentifier, &self);
    return factory;
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatDisableAimController

// @f4 0x140ff7040  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatMatchTargetAimController {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatMatchTargetAimController;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatMatchTargetAimController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMatchTargetAimController

// @f4 0x140ff7090  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatMeleeAimController {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatMeleeAimController;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatMeleeAimController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMeleeAimController

// @f4 0x140ff70e0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatProjectileAimController {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatProjectileAimController;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatProjectileAimController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatProjectileAimController

// @f4 0x140ff7130  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatProjectileDebugData {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatProjectileDebugData;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatProjectileDebugData, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatProjectileDebugData

// @f4 0x140ff7180  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatTrackTargetAimController {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatTrackTargetAimController;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatTrackTargetAimController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatTrackTargetAimController

// @f4 0x140ff71d0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_CombatProjectileDebugData {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_CombatProjectileDebugData(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_CombatProjectileDebugData

// @f4 0x140ff71f0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTTuple_NiPoint3_NiPoint3_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTTuple_NiPoint3_NiPoint3_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTTuple_NiPoint3_NiPoint3_BSTArrayHeapAllocator_ctor

// @f4 0x140ff7510
namespace ns_CombatProjectileAimController_ctor_CombatAimController {
extern uint8_t NiRefObject_vftable[];
extern uint8_t CombatAimController_vftable[];
extern uint8_t CombatProjectileAimController_vftable[];
extern uint32_t NiRefObject_ms_uiObjects;
void BSFixedString_ctor_2(uint64_t, uint64_t);

uint64_t * CombatProjectileAimController_ctor_CombatAimController(uint64_t *self,int64_t argument2)

{
  int64_t value1;

  *(uint32_t *)(self + 1) = 0;
  *self = (uint64_t)NiRefObject_vftable;
  _InterlockedIncrement((long *)(&NiRefObject_ms_uiObjects));
  *self = (uint64_t)CombatAimController_vftable;
  self[2] = *(uint64_t *)(argument2 + 0x10);
  *(uint32_t *)(self + 3) = *(uint32_t *)(argument2 + 0x18);
  *(uint32_t *)&((fields::CombatProjectileAimController *)self)->AimLocation_y = *(uint32_t *)(argument2 + 0x1c);
  *(uint32_t *)(self + 4) = *(uint32_t *)(argument2 + 0x20);
  ((fields::CombatProjectileAimController *)self)->hTarget_iBits = *(uint32_t *)(argument2 + 0x24);
  *(uint32_t *)(self + 5) = *(uint32_t *)(argument2 + 0x28);
  *(uint32_t *)&((fields::CombatProjectileAimController *)self)->eCurrentPriority = *(uint32_t *)(argument2 + 0x2c);
  *(uint32_t *)(self + 6) = *(uint32_t *)(argument2 + 0x30);
  *(uint32_t *)&((fields::CombatProjectileAimController *)self)->Flags_Flags = *(uint32_t *)(argument2 + 0x34);
  self[7] = *(uint64_t *)(argument2 + 0x38);
  *self = (uint64_t)CombatProjectileAimController_vftable;
  self[8] = *(uint64_t *)(argument2 + 0x40);
  *(uint32_t *)(self + 9) = *(uint32_t *)(argument2 + 0x48);
  *(uint32_t *)&((fields::CombatProjectileAimController *)self)->fProjectileRadius = *(uint32_t *)(argument2 + 0x4c);
  *(uint32_t *)(self + 10) = *(uint32_t *)(argument2 + 0x50);
  *(uint32_t *)&((fields::CombatProjectileAimController *)self)->AnticipatedLocation_x = *(uint32_t *)(argument2 + 0x54);
  *(uint32_t *)(self + 0xb) = *(uint32_t *)(argument2 + 0x58);
  *(uint32_t *)&((fields::CombatProjectileAimController *)self)->AnticipatedLocation_z = *(uint32_t *)(argument2 + 0x5c);
  *(uint32_t *)(self + 0xc) = *(uint32_t *)(argument2 + 0x60);
  *(uint32_t *)&((fields::CombatProjectileAimController *)self)->AnticipatedRotation_y = *(uint32_t *)(argument2 + 100);
  *(uint32_t *)(self + 0xd) = *(uint32_t *)(argument2 + 0x68);
  *(uint64_t *)((int64_t)self + 0x6c) = *(uint64_t *)(argument2 + 0x6c);
  *(uint32_t *)&((fields::CombatProjectileAimController *)self)->AnticipatedFireLocation_x = *(uint32_t *)(argument2 + 0x74);
  *(uint32_t *)(self + 0xf) = *(uint32_t *)(argument2 + 0x78);
  *(uint32_t *)&((fields::CombatProjectileAimController *)self)->AnticipatedFireLocation_z = *(uint32_t *)(argument2 + 0x7c);
  *(uint32_t *)(self + 0x10) = *(uint32_t *)(argument2 + 0x80);
  *(uint32_t *)&((fields::CombatProjectileAimController *)self)->TargetLocation_y = *(uint32_t *)(argument2 + 0x84);
  *(uint32_t *)(self + 0x11) = *(uint32_t *)(argument2 + 0x88);
  *(uint32_t *)&((fields::CombatProjectileAimController *)self)->TargetLocationOffset_x = *(uint32_t *)(argument2 + 0x8c);
  *(uint32_t *)(self + 0x12) = *(uint32_t *)(argument2 + 0x90);
  *(uint32_t *)&((fields::CombatProjectileAimController *)self)->TargetLocationOffset_z = *(uint32_t *)(argument2 + 0x94);
  *(uint32_t *)(self + 0x13) = *(uint32_t *)(argument2 + 0x98);
  *(uint32_t *)&((fields::CombatProjectileAimController *)self)->AimOffset_y = *(uint32_t *)(argument2 + 0x9c);
  *(uint32_t *)(self + 0x14) = *(uint32_t *)(argument2 + 0xa0);
  *(uint32_t *)&((fields::CombatProjectileAimController *)self)->fImpactTime = *(uint32_t *)(argument2 + 0xa4);
  *(uint32_t *)(self + 0x15) = *(uint32_t *)(argument2 + 0xa8);
  *(uint64_t *)((int64_t)self + 0xac) = *(uint64_t *)(argument2 + 0xac);
  *(uint32_t *)&((fields::CombatProjectileAimController *)self)->fAimVariance = *(uint32_t *)(argument2 + 0xb4);
  self[0x17] = *(uint64_t *)(argument2 + 0xb8);
  value1 = *(int64_t *)(argument2 + 0xb8);
  if (value1 != 0) {
        _InterlockedIncrement((long *)((int *)(value1 + 8)));
  }
  self[0x17] = value1;
  *(uint32_t *)(self + 0x18) = *(uint32_t *)(argument2 + 0xc0);
  BSFixedString_ctor_2((uint64_t)(self + 0x19),(uint64_t)(argument2 + 200));
  return self;
}
}   // namespace ns_CombatProjectileAimController_ctor_CombatAimController

// @f4 0x140ff76d0  game/ai/combat/CombatAimController.h:213
namespace ns_CombatProjectileAimController_ctor_CombatAimController_2 {
// src: RTTI (CombatProjectileAimController : CombatAimController : CombatObject : NiRefObject). Constructor: the
// NiRefObject part counts the new object, the aim-controller parts clear their state (unset angles = -FLT_MAX), and
// the projectile controller adds its own fields and an empty name.

extern volatile long NiRefObject_ms_uiObjects;   // NiRefObject live object count

void BSFixedString_ctor(void* string) throw();   // BSFixedString default constructor

class BSFixedString
{
public:
    BSFixedString() { BSFixedString_ctor(this); }

    const char* data;
};

// src: RTTI (NiRefObject)
class NiRefObject
{
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();

    uint32_t m_uiRefCount;   // 08
};

// src: RTTI (CombatAimController)
class __declspec(novtable) CombatAimController : public NiRefObject
{
public:
    CombatAimController() : hTarget_iBits(0), Flags_Flags(0) {}

    char unk10[0x24 - 0x10];
    uint32_t hTarget_iBits;          // 24
    char unk28[0x34 - 0x28];
    uint32_t Flags_Flags;          // 34
    struct AngleRange
    {
        AngleRange() : minAngle(-3.402823466e+38f), maxAngle(-3.402823466e+38f) {}
        float minAngle;
        float maxAngle;
    } angles;                // 38
};

// src: RTTI (CombatProjectileAimController)
class CombatProjectileAimController : public CombatAimController
{
public:
    CombatProjectileAimController();
    virtual ~CombatProjectileAimController();

    char unk40[0xac - 0x40];
    struct Pair { Pair() : a(0), b(0) {} uint32_t a; uint32_t b; } unkac;   // ac
    uint32_t fAimVariance;          // b4
    struct Ptr { Ptr() : p(0) {} void* p; } unkb8;                         // b8
    struct Angle { Angle() : v(-3.402823466e+38f) {} float v; } unkc0;     // c0
    BSFixedString name;      // c8
};

CombatProjectileAimController::CombatProjectileAimController()
{
}
}   // namespace ns_CombatProjectileAimController_ctor_CombatAimController_2

// @f4 0x140ff79c0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_CombatProjectileDebugData {
struct CombatProjectileDebugData_ProjectileData;  // CombatProjectileDebugData::ProjectileData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<CombatProjectileDebugData::ProjectileData*, BSTArrayHeapAllocator>
struct CombatProjectileDebugData_ProjectileDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_CombatProjectileDebugData();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void CombatProjectileDebugData_ProjectileDataPtrArray::BSTArray_dtor_CombatProjectileDebugData()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_CombatProjectileDebugData

// @f4 0x140ff7a00  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTTuple_NiPoint3_NiPoint3_BSTArrayHeapAllocator_dtor {
struct BSTTupleNiPoint3NiPoint3;  // BSTTuple<NiPoint3,NiPoint3>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<NiPoint3,NiPoint3>, BSTArrayHeapAllocator>
struct BSTTupleNiPoint3NiPoint3Array : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTTuple_NiPoint3_NiPoint3_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleNiPoint3NiPoint3Array::BSTArray_BSTTuple_NiPoint3_NiPoint3_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTTuple_NiPoint3_NiPoint3_BSTArrayHeapAllocator_dtor

// @f4 0x140ff7ad0
namespace ns_CombatMatchTargetAimController_dtor {
extern "C" void* CombatAimController_vftable;
extern "C" void* CombatAimControllerBase_vftable;
extern "C" void CombatController_RemoveAimController(void* ptr, void* self);
extern "C" void CombatObjectBase_dtor(void* self);

extern "C" void CombatMatchTargetAimController_dtor(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    *reinterpret_cast<void**>(p) = &CombatAimController_vftable;
    void* field = *reinterpret_cast<void**>(p + 0x10);
    if (field != nullptr) {
        CombatController_RemoveAimController(field, self);
    }
    *reinterpret_cast<void**>(p) = &CombatAimControllerBase_vftable;
    CombatObjectBase_dtor(self);
}
}   // namespace ns_CombatMatchTargetAimController_dtor

// @f4 0x140ff7b10
namespace ns_CombatMeleeAimController_dtor {
extern "C" void* CombatAimController_vftable;
extern "C" void* CombatAimControllerBase_vftable;
extern "C" void CombatController_RemoveAimController(void* ptr, void* self);
extern "C" void CombatObjectBase_dtor(void* self);

extern "C" void CombatMeleeAimController_dtor(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    *reinterpret_cast<void**>(p) = &CombatAimController_vftable;
    void* field = *reinterpret_cast<void**>(p + 0x10);
    if (field != nullptr) {
        CombatController_RemoveAimController(field, self);
    }
    *reinterpret_cast<void**>(p) = &CombatAimControllerBase_vftable;
    CombatObjectBase_dtor(self);
}
}   // namespace ns_CombatMeleeAimController_dtor

// @f4 0x140ff7b50
namespace ns_CombatProjectileAimController_dtor {
uint64_t BSFixedString_dtor(uint64_t);
uint64_t CombatObjectBase_dtor(uint64_t);
uint64_t CombatController_RemoveAimController(uint64_t, uint64_t);
class NiRefObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t DeleteThis() = 0;
};

extern unsigned char CombatAimController_vftable[];
extern unsigned char CombatAimControllerBase_vftable[];

uint64_t CombatProjectileAimController_dtor(uint64_t self)
{
    BSFixedString_dtor((self + 0xc8));
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self + 0xb8);
    if (value2 == 0) {
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(self + 0x10);
        *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(CombatAimController_vftable);
        if (value3 == 0) {
            *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(CombatAimControllerBase_vftable);
            return CombatObjectBase_dtor(self);
        }
        const uint64_t callResult2 = CombatController_RemoveAimController(value3, self);
        *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(CombatAimControllerBase_vftable);
        return CombatObjectBase_dtor(self);
    }
    const uint32_t atomicValue3 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value2 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue3 != 0) {
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(self + 0x10);
        *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(CombatAimController_vftable);
        if (value4 == 0) {
            *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(CombatAimControllerBase_vftable);
            return CombatObjectBase_dtor(self);
        }
        const uint64_t callResult2 = CombatController_RemoveAimController(value4, self);
        *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(CombatAimControllerBase_vftable);
        return CombatObjectBase_dtor(self);
    }
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value2);
    const uint64_t callResult2 = reinterpret_cast<NiRefObject*>(value2)->DeleteThis();
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(self + 0x10);
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(CombatAimController_vftable);
    if (value6 == 0) {
        *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(CombatAimControllerBase_vftable);
        return CombatObjectBase_dtor(self);
    }
    CombatController_RemoveAimController(value6, self);
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(CombatAimControllerBase_vftable);
    return CombatObjectBase_dtor(self);
}
}   // namespace ns_CombatProjectileAimController_dtor

// @f4 0x140ff7bb0  game/ai/combat/CombatAimController.h:348
namespace ns_CombatProjectileDebugData_dtor {
// src: RTTI (CombatProjectileDebugData). Destructor: deletes every entry of its array (+0x10) through a visitor
// (BSTArray_ForEach_CombatProjectileDebugData), frees the array, then the array member and the base part (CombatObjectBase_dtor).

void BSTArrayBase_dtor(BSTArrayBase* base) throw();                     // ~BSTArrayBase
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator) throw();       // ~BSTArrayHeapAllocator

struct DeleteEntries
{
};

struct EntryArray
{
    ~EntryArray() throw()
    {
        clear();
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    void clear() throw()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
    }

    void BSTArray_ForEach_CombatProjectileDebugData(DeleteEntries& visitor) throw();   // visits every entry

    BSTArrayHeapAllocator allocator;   // 00
    BSTArrayBase base;                 // 10
};

class CombatDebugData;
void CombatObjectBase_dtor(CombatDebugData* data) throw();

class __declspec(novtable) CombatDebugData
{
public:
    virtual ~CombatDebugData() { CombatObjectBase_dtor(this); }

    char unk08[0x10 - 0x08];
};

// src: RTTI (CombatProjectileDebugData)
class CombatProjectileDebugData : public CombatDebugData
{
public:
    virtual ~CombatProjectileDebugData();

    EntryArray entries;   // 10
};

CombatProjectileDebugData::~CombatProjectileDebugData()
{
    DeleteEntries visitor;
    entries.BSTArray_ForEach_CombatProjectileDebugData(visitor);
    entries.clear();
}
}   // namespace ns_CombatProjectileDebugData_dtor

// @f4 0x140ff7c30
namespace ns_CombatTrackTargetAimController_dtor {
extern "C" void* CombatAimController_vftable;
extern "C" void* CombatAimControllerBase_vftable;
extern "C" void CombatController_RemoveAimController(void* ptr, void* self);
extern "C" void CombatObjectBase_dtor(void* self);

extern "C" void CombatTrackTargetAimController_dtor(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    *reinterpret_cast<void**>(p) = &CombatAimController_vftable;
    void* field = *reinterpret_cast<void**>(p + 0x10);
    if (field != nullptr) {
        CombatController_RemoveAimController(field, self);
    }
    *reinterpret_cast<void**>(p) = &CombatAimControllerBase_vftable;
    CombatObjectBase_dtor(self);
}
}   // namespace ns_CombatTrackTargetAimController_dtor

// @f4 0x140ff7d10  bscore/bstarrayalg.h:114
namespace ns_BSContainer_ArrayElementDeleter_operator_call_CombatProjectileDebugData {
struct Object;
struct Object2;
struct NiRefObject;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
    uint8_t pad14[0x4];
    Object2* m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct NiRefObject
{
    virtual void vf0();
    virtual void* DeleteThis(Object*);
    int m_uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*);
void* BSTArrayHeapAllocator_dtor(void*);

int BSContainer_ArrayElementDeleter_operator_call_CombatProjectileDebugData(void* apArg1, Object* apThing)
{
    if (apThing != 0)
    {
        if (apThing->m18 != 0)
        {
            NiRefObject* sub = (NiRefObject*)&apThing->m18->m20;
            long result = _InterlockedExchangeAdd((long*)&sub->m_uiRefCount, -1);
            if (((result - 1) & 0x3ff) == 0)
            {
                sub->DeleteThis(apThing);
            }
        }
        if (apThing->m0 != 0)
        {
            BSTArrayHeapAllocator_Deallocate(apThing);
            apThing->m10 = 0;
        }
        BSTArrayBase_dtor(&apThing->m10);
        BSTArrayHeapAllocator_dtor(apThing);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apThing, 0);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSContainer_ArrayElementDeleter_operator_call_CombatProjectileDebugData

// @f4 0x140ff7db0
namespace ns_AutoRegisterCombatObject_CombatAimController_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatAimController;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatAimController@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatAimController, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatAimController@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatAimController, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatAimController@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatAimController@@@@)
template <>
class AutoRegisterCombatObject<CombatAimController> : public AutoRegisterCreator<CombatAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatAimController>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatAimController>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatAimController>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatAimController_scalar_deleting_dtor

// @f4 0x140ff7e00
namespace ns_AutoRegisterCombatObject_CombatDisableAimController_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatDisableAimController;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatDisableAimController@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatDisableAimController, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatDisableAimController@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatDisableAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatDisableAimController, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatDisableAimController@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatDisableAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatDisableAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatDisableAimController@@@@)
template <>
class AutoRegisterCombatObject<CombatDisableAimController> : public AutoRegisterCreator<CombatDisableAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatDisableAimController>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatDisableAimController>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatDisableAimController>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatDisableAimController_scalar_deleting_dtor

// @f4 0x140ff7e50
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatMatchTargetAimController {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatMatchTargetAimController;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatMatchTargetAimController@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatMatchTargetAimController, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatMatchTargetAimController@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatMatchTargetAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatMatchTargetAimController, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatMatchTargetAimController@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatMatchTargetAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatMatchTargetAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatMatchTargetAimController@@@@)
template <>
class AutoRegisterCombatObject<CombatMatchTargetAimController> : public AutoRegisterCreator<CombatMatchTargetAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatMatchTargetAimController>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatMatchTargetAimController>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatMatchTargetAimController>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatMatchTargetAimController

// @f4 0x140ff7ea0
namespace ns_AutoRegisterCombatObject_CombatMeleeAimController_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatMeleeAimController;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatMeleeAimController@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatMeleeAimController, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatMeleeAimController@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatMeleeAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatMeleeAimController, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatMeleeAimController@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatMeleeAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatMeleeAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatMeleeAimController@@@@)
template <>
class AutoRegisterCombatObject<CombatMeleeAimController> : public AutoRegisterCreator<CombatMeleeAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatMeleeAimController>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatMeleeAimController>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatMeleeAimController>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatMeleeAimController_scalar_deleting_dtor

// @f4 0x140ff7ef0
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatProjectileAimController {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatProjectileAimController;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatProjectileAimController@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatProjectileAimController, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatProjectileAimController@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatProjectileAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatProjectileAimController, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatProjectileAimController@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatProjectileAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatProjectileAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatProjectileAimController@@@@)
template <>
class AutoRegisterCombatObject<CombatProjectileAimController> : public AutoRegisterCreator<CombatProjectileAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatProjectileAimController>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatProjectileAimController>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatProjectileAimController>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatProjectileAimController

// @f4 0x140ff7f40
namespace ns_AutoRegisterCombatObject_CombatProjectileDebugData_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatProjectileDebugData;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatProjectileDebugData@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatProjectileDebugData, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatProjectileDebugData@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatProjectileDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatProjectileDebugData, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatProjectileDebugData@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatProjectileDebugData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatProjectileDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatProjectileDebugData@@@@)
template <>
class AutoRegisterCombatObject<CombatProjectileDebugData> : public AutoRegisterCreator<CombatProjectileDebugData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatProjectileDebugData>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatProjectileDebugData>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatProjectileDebugData>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatProjectileDebugData_scalar_deleting_dtor

// @f4 0x140ff7f90
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatTrackTargetAimController {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatTrackTargetAimController;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatTrackTargetAimController@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatTrackTargetAimController, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatTrackTargetAimController@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatTrackTargetAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatTrackTargetAimController, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatTrackTargetAimController@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatTrackTargetAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatTrackTargetAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatTrackTargetAimController@@@@)
template <>
class AutoRegisterCombatObject<CombatTrackTargetAimController> : public AutoRegisterCreator<CombatTrackTargetAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatTrackTargetAimController>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatTrackTargetAimController>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatTrackTargetAimController>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatTrackTargetAimController

// @f4 0x140ff7fe0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatAimController {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatAimController;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatAimController@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatAimController, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatAimController@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatAimController, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatAimController@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatAimController

// @f4 0x140ff8030
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatDisableAimController {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatDisableAimController;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatDisableAimController@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatDisableAimController, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatDisableAimController@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatDisableAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatDisableAimController, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatDisableAimController@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatDisableAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatDisableAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatDisableAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatDisableAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatDisableAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatDisableAimController

// @f4 0x140ff8080
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatMatchTargetAimController {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatMatchTargetAimController;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatMatchTargetAimController@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatMatchTargetAimController, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatMatchTargetAimController@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatMatchTargetAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatMatchTargetAimController, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatMatchTargetAimController@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatMatchTargetAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatMatchTargetAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatMatchTargetAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatMatchTargetAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatMatchTargetAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatMatchTargetAimController

// @f4 0x140ff80d0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatMeleeAimController {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatMeleeAimController;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatMeleeAimController@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatMeleeAimController, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatMeleeAimController@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatMeleeAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatMeleeAimController, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatMeleeAimController@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatMeleeAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatMeleeAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatMeleeAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatMeleeAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatMeleeAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatMeleeAimController

// @f4 0x140ff8120
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatProjectileAimController {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatProjectileAimController;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatProjectileAimController@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatProjectileAimController, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatProjectileAimController@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatProjectileAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatProjectileAimController, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatProjectileAimController@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatProjectileAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatProjectileAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatProjectileAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatProjectileAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatProjectileAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatProjectileAimController

// @f4 0x140ff8170
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatProjectileDebugData {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatProjectileDebugData;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatProjectileDebugData@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatProjectileDebugData, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatProjectileDebugData@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatProjectileDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatProjectileDebugData, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatProjectileDebugData@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatProjectileDebugData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatProjectileDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatProjectileDebugData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatProjectileDebugData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatProjectileDebugData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatProjectileDebugData

// @f4 0x140ff81c0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatTrackTargetAimController {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatTrackTargetAimController;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatTrackTargetAimController@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatTrackTargetAimController, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatTrackTargetAimController@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatTrackTargetAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatTrackTargetAimController, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatTrackTargetAimController@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatTrackTargetAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatTrackTargetAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatTrackTargetAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatTrackTargetAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatTrackTargetAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatTrackTargetAimController

// @f4 0x140ff8210
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatAimController {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatAimController;

class CombatObjectBase;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatAimController@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatAimController, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatAimController@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatAimController, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatAimController

// @f4 0x140ff8260
// AutoRegisterFactory_scalar_deleting_dtor_CombatDisableAimController: deleting destructor of the auto-registered creator for CombatDisableAimController
// objects. Unwinds to IBSTCreator<CombatObjectBase>, then returns the object to its pool when
// bit 0 of a_flags asks for it.

extern InstancePool MemoryManager_Instance_cbuffer;
extern PoolState MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void MemoryManager_Deallocate(InstancePool* a_pool, void* a_block, int a_unk);

class CombatObjectBase;

template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

class CombatDisableAimControllerCreator : public IBSTCreator<CombatObjectBase>
{
public:
    CombatDisableAimControllerCreator* AutoRegisterFactory_scalar_deleting_dtor_CombatDisableAimController(unsigned int a_flags);
};

CombatDisableAimControllerCreator* CombatDisableAimControllerCreator::AutoRegisterFactory_scalar_deleting_dtor_CombatDisableAimController(unsigned int a_flags)
{
    this->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (a_flags & 1) {
        if (MemoryManager_Instance_uiinitFence.state != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}

// @f4 0x140ff82b0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatMatchTargetAimController {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatMatchTargetAimController;

class CombatObjectBase;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatMatchTargetAimController@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatMatchTargetAimController, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatMatchTargetAimController@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatMatchTargetAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatMatchTargetAimController, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatMatchTargetAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatMatchTargetAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatMatchTargetAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatMatchTargetAimController

// @f4 0x140ff8300
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatMeleeAimController {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatMeleeAimController;

class CombatObjectBase;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatMeleeAimController@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatMeleeAimController, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatMeleeAimController@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatMeleeAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatMeleeAimController, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatMeleeAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatMeleeAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatMeleeAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatMeleeAimController

// @f4 0x140ff8350
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatProjectileAimController {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatProjectileAimController;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatProjectileAimController@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatProjectileAimController, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatProjectileAimController@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatProjectileAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatProjectileAimController, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatProjectileAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatProjectileAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatProjectileAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatProjectileAimController

// @f4 0x140ff83a0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatProjectileDebugData {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatProjectileDebugData;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatProjectileDebugData@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatProjectileDebugData, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatProjectileDebugData@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatProjectileDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatProjectileDebugData, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatProjectileDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatProjectileDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatProjectileDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatProjectileDebugData

// @f4 0x140ff83f0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatTrackTargetAimController {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatTrackTargetAimController;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatTrackTargetAimController@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatTrackTargetAimController, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatTrackTargetAimController@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatTrackTargetAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatTrackTargetAimController, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatTrackTargetAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatTrackTargetAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatTrackTargetAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatTrackTargetAimController

// @f4 0x140ff8440
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatAimController {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatAimController;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatAimController@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatAimController, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatAimController, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatAimController, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatAimController, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatAimController

// @f4 0x140ff8490
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatDisableAimController {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatDisableAimController;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatDisableAimController@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatDisableAimController, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatDisableAimController, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatDisableAimController, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatDisableAimController, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatDisableAimController

// @f4 0x140ff84e0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatMatchTargetAimController {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatMatchTargetAimController;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatMatchTargetAimController@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatMatchTargetAimController, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatMatchTargetAimController, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatMatchTargetAimController, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatMatchTargetAimController, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatMatchTargetAimController

// @f4 0x140ff8530
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatMeleeAimController {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatMeleeAimController;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatMeleeAimController@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatMeleeAimController, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatMeleeAimController, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatMeleeAimController, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatMeleeAimController, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatMeleeAimController

// @f4 0x140ff8580
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatProjectileAimController {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatProjectileAimController;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatProjectileAimController@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatProjectileAimController, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatProjectileAimController, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatProjectileAimController, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatProjectileAimController, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatProjectileAimController

// @f4 0x140ff85d0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatProjectileDebugData {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatProjectileDebugData;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatProjectileDebugData@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatProjectileDebugData, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatProjectileDebugData, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatProjectileDebugData, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatProjectileDebugData, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatProjectileDebugData

// @f4 0x140ff8620
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatTrackTargetAimController {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatTrackTargetAimController;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatTrackTargetAimController@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatTrackTargetAimController, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatTrackTargetAimController, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatTrackTargetAimController, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatTrackTargetAimController, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatTrackTargetAimController

// @f4 0x140ff8670
namespace ns_CombatAimController_scalar_deleting_dtor {
extern "C" void* CombatAimController_vftable;
extern "C" void* CombatAimControllerBase_vftable;
extern "C" void CombatController_RemoveAimController(void* self, void* owner);
extern "C" void CombatObjectBase_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

class CombatController;
struct CombatAimController {
    void* vtable;
    uint32_t m_uiRefCount;
    uint32_t unk0c;
    CombatController* pCombatController;
};

extern "C" CombatAimController* CombatAimController_scalar_deleting_dtor(CombatAimController* self, uint32_t flags)
{
    self->vtable = &CombatAimController_vftable;
    if (self->pCombatController != nullptr) {
        CombatController_RemoveAimController(self->pCombatController, self);
    }
    self->vtable = &CombatAimControllerBase_vftable;
    CombatObjectBase_dtor(self);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_CombatAimController_scalar_deleting_dtor

// @f4 0x140ff86f0
namespace ns_CombatAimControllerBase_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void CombatObjectBase_dtor(void* object);

// src: RTTI (CombatAimControllerBase, vtable slot 0 is its scalar deleting destructor)
class CombatAimControllerBase
{
public:
	virtual ~CombatAimControllerBase() { CombatObjectBase_dtor(this); }

	void* CombatAimControllerBase_scalar_deleting_dtor(unsigned int flags);
};

void* CombatAimControllerBase::CombatAimControllerBase_scalar_deleting_dtor(unsigned int flags)
{
	this->CombatAimControllerBase::~CombatAimControllerBase();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_CombatAimControllerBase_scalar_deleting_dtor

// @f4 0x140ff8750
namespace ns_CombatDisableAimController_scalar_deleting_dtor {
struct CombatDisableAimController;

class CombatController;
struct CombatDisableAimController
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    CombatController* pCombatController; // +0x10
    uint8_t pad18[0x1c];
    int Flags; // +0x34
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char CombatAimControllerBase_vftable[];
extern unsigned char CombatAimController_vftable[];
extern unsigned char CombatDisableAimController_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* CombatController_RemoveAimController(void*, CombatDisableAimController*);
void* CombatDisableAimController_SetAttackingDisabled(CombatDisableAimController*, int);
void* CombatObjectBase_dtor(CombatDisableAimController*);
void* MemoryManager_Deallocate(void*, CombatDisableAimController*, int);
void* MemoryManager_UpdateInitState(void*, void*);

CombatDisableAimController* CombatDisableAimController_scalar_deleting_dtor(CombatDisableAimController* apArg1, int apArg2)
{
    apArg1->m0 = CombatDisableAimController_vftable;
    if ((apArg1->Flags & 0x80000000) != 0)
    {
        CombatDisableAimController_SetAttackingDisabled(apArg1, 0);
    }
    void* value2 = apArg1->pCombatController;
    apArg1->m0 = CombatAimController_vftable;
    if (value2 != 0)
    {
        CombatController_RemoveAimController(value2, apArg1);
    }
    apArg1->m0 = CombatAimControllerBase_vftable;
    CombatObjectBase_dtor(apArg1);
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
}   // namespace ns_CombatDisableAimController_scalar_deleting_dtor

// @f4 0x140ff87f0
namespace ns_CombatMatchTargetAimController_scalar_deleting_dtor {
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

class CombatAimControllerBase;
struct CombatAimTarget;

void CombatObjectBase_dtor(CombatAimControllerBase* controller) throw();
void CombatController_RemoveAimController(CombatAimTarget* target, CombatAimControllerBase* controller) throw();

// Base of combat aim controllers; its destructor finishes in the combat-object destructor.
class CombatAimControllerBase
{
public:
    virtual ~CombatAimControllerBase() throw() { CombatObjectBase_dtor(this); }

    void* unk08;
};

// Aim controller that detaches itself from its target when destroyed.
class CombatAimController : public CombatAimControllerBase
{
public:
    ~CombatAimController() throw()
    {
        if (target)
            CombatController_RemoveAimController(target, this);
    }

    CombatAimTarget* target;  // 0x10
};

// Aim controller that matches the target's aim.
class CombatMatchTargetAimController : public CombatAimController
{
public:
    CombatMatchTargetAimController* CombatMatchTargetAimController_scalar_deleting_dtor(uint32_t flags);
};

// Deleting destructor: destroys the controller and frees it when asked to.
CombatMatchTargetAimController* CombatMatchTargetAimController::CombatMatchTargetAimController_scalar_deleting_dtor(uint32_t flags)
{
    this->CombatMatchTargetAimController::~CombatMatchTargetAimController();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace ns_CombatMatchTargetAimController_scalar_deleting_dtor

// @f4 0x140ff8870
namespace ns_CombatMeleeAimController_scalar_deleting_dtor {
extern "C" void* CombatAimController_vftable;
extern "C" void* CombatAimControllerBase_vftable;
extern "C" void CombatController_RemoveAimController(void* self, void* owner);
extern "C" void CombatObjectBase_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

class CombatController;
struct CombatAimController {
    void* vtable;
    uint32_t m_uiRefCount;
    uint32_t unk0c;
    CombatController* pCombatController;
};

extern "C" CombatAimController* CombatMeleeAimController_scalar_deleting_dtor(CombatAimController* self, uint32_t flags)
{
    self->vtable = &CombatAimController_vftable;
    if (self->pCombatController != nullptr) {
        CombatController_RemoveAimController(self->pCombatController, self);
    }
    self->vtable = &CombatAimControllerBase_vftable;
    CombatObjectBase_dtor(self);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_CombatMeleeAimController_scalar_deleting_dtor

// @f4 0x140ff88f0
namespace ns_CombatProjectileAimController_scalar_deleting_dtor {
extern const void* const CombatAimController_vftable;   // CombatAimController vtable
extern const void* const CombatAimControllerBase_vftable;   // CombatAimControllerBase vtable
extern int MemoryManager_Instance_uiinitFence;                 // memory manager initialisation state
extern uint8_t MemoryManager_Instance_cbuffer[];           // memory manager
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);
void BSFixedString_dtor(void* string);         // BSFixedString destructor

struct NiAVObject {
    virtual void DeleteThis0();
    virtual void DeleteThis();
    volatile long refCount;
};

struct CombatProjectileAimController {
    const void* vtable;
    void* unk08;
    CombatController* registration;
    uint8_t unk18[0xb8 - 0x18];
    NiAVObject* target;
    uint8_t unkc0[8];
    uint8_t name[8];
};

void CombatController_RemoveAimController(void* registration, CombatProjectileAimController* controller);
void CombatObjectBase_dtor(CombatProjectileAimController* controller);

// src: RTTI (CombatProjectileAimController vtable slot 0, the scalar deleting destructor)
CombatProjectileAimController* CombatProjectileAimController_ScalarDeletingDestructor(
    CombatProjectileAimController* controller, uint32_t flags)
{
    BSFixedString_dtor(controller->name);
    NiAVObject* target = controller->target;
    if (target && _InterlockedDecrement(&target->refCount) == 0) {
        target->DeleteThis();
    }
    controller->vtable = &CombatAimController_vftable;
    if (controller->registration) {
        CombatController_RemoveAimController(controller->registration, controller);
    }
    controller->vtable = &CombatAimControllerBase_vftable;
    CombatObjectBase_dtor(controller);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, controller, 0);
    }
    return controller;
}
}   // namespace ns_CombatProjectileAimController_scalar_deleting_dtor

// @f4 0x140ff89a0
namespace ns_CombatProjectileDebugData_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatProjectileDebugData;

void CombatProjectileDebugData_dtor(CombatProjectileDebugData* object);  // CombatProjectileDebugData's destructor

// src: RTTI (slot 0 of CombatProjectileDebugData's vtable, .?AVCombatProjectileDebugData@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatProjectileDebugData* object, unsigned int flags)
{
    CombatProjectileDebugData_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatProjectileDebugData_scalar_deleting_dtor

// @f4 0x140ff8a00
namespace ns_CombatTrackTargetAimController_scalar_deleting_dtor {
// Deleting destructor of CombatTrackTargetAimController (vtable slot 0): it runs the destructor
// chain and then returns the object's block to the main heap.
// src: RTTI (??_7CombatTrackTargetAimController@@6B@, ??_7CombatAimController@@6B@,
// ??_7CombatAimControllerBase@@6B@); the name Destroy follows the engine's own destroying helpers.

void CombatController_RemoveAimController(void* object, void* owner);
void CombatObjectBase_dtor(void* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, unsigned int flags);

// Heap state of the main memory manager: its type is set once before first use.
extern int MemoryManager_Instance_uiinitFence;
extern int MemoryManager_Instance_cbuffer;

// Base of the aim controllers; the destructor releases the reference it holds on the owner.
struct CombatAimControllerBase
{
    virtual ~CombatAimControllerBase() throw() { CombatObjectBase_dtor(this); }

    void* m_unk08;
};

// Shared part of every aim controller: the block at 0x10 is detached from its owner.
class CombatController;
struct CombatAimController : CombatAimControllerBase
{
    virtual ~CombatAimController() throw()
    {
        if (m_p10)
            CombatController_RemoveAimController(m_p10, this);
    }

    CombatController* m_p10;
};

struct CombatTrackTargetAimController : CombatAimController
{
    void* Destroy(unsigned int flags);
};

void* CombatTrackTargetAimController::Destroy(unsigned int flags)
{
    this->CombatAimController::~CombatAimController();
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_CombatTrackTargetAimController_scalar_deleting_dtor

// @f4 0x140ff8a80
namespace ns_CombatProjectileDebugData_ProjectileData_scalar_deleting_dtor {
struct ProjectileData;
struct Projectile;
struct NiRefObject;

struct ProjectileData
{
    void* LocationArray_pBuffer; // +0x0
    uint8_t pad8[0x8];
    int LocationArray_iSize; // +0x10
    uint8_t pad14[0x4];
    Projectile* spProjectile; // +0x18
};

struct Projectile
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct NiRefObject
{
    virtual void vf0();
    virtual void* DeleteThis(int);
    int m_uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*);
void* BSTArrayHeapAllocator_dtor(void*);

void* CombatProjectileDebugData_ProjectileData_scalar_deleting_dtor(ProjectileData* apArg1, int apArg2)
{
    if (apArg1->spProjectile != 0)
    {
        NiRefObject* sub = (NiRefObject*)&apArg1->spProjectile->m20;
        long result = _InterlockedExchangeAdd((long*)&sub->m_uiRefCount, -1);
        if (((result - 1) & 0x3ff) == 0)
        {
            sub->DeleteThis(apArg2);
        }
    }
    if (apArg1->LocationArray_pBuffer != 0)
    {
        BSTArrayHeapAllocator_Deallocate(apArg1);
        apArg1->LocationArray_iSize = 0;
    }
    BSTArrayBase_dtor(&apArg1->LocationArray_iSize);
    BSTArrayHeapAllocator_dtor(apArg1);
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
}   // namespace ns_CombatProjectileDebugData_ProjectileData_scalar_deleting_dtor

// @f4 0x140ff8b20  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_CombatProjectileDebugData {
struct CombatProjectileDebugData_ProjectileData;  // CombatProjectileDebugData::ProjectileData

// BSTArray<CombatProjectileDebugData::ProjectileData*, BSTArrayHeapAllocator>
struct CombatProjectileDebugData_ProjectileDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void CombatProjectileDebugData_ProjectileDataPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_CombatProjectileDebugData

// @f4 0x140ff8b50  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTTuple_NiPoint3_NiPoint3_BSTArrayHeapAllocator_Clear {
struct BSTTupleNiPoint3NiPoint3;  // BSTTuple<NiPoint3,NiPoint3>

// BSTArray<BSTTuple<NiPoint3,NiPoint3>, BSTArrayHeapAllocator>
struct BSTTupleNiPoint3NiPoint3Array : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleNiPoint3NiPoint3Array::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTTuple_NiPoint3_NiPoint3_BSTArrayHeapAllocator_Clear

// @f4 0x140ff8b80  game/ai/combat/CombatAimController.h:124
namespace ns_CombatAimController_ClearCombatController {
class CombatController;
struct CombatAimController {
    void* f0;
    void* f1;
    CombatController* pCombatController;
};

void CombatAimController_ClearCombatController(CombatAimController* self)
{
    self->pCombatController = nullptr;
}
}   // namespace ns_CombatAimController_ClearCombatController

// @f4 0x140ff8b90  bscore/BSTArray.inl:1313
// Does nothing (an empty override or callback).
void BSTArray_ConstructDefaultItems_CombatProjectileDebugData()
{
}

// @f4 0x140ff8ba0  bscore/BSTArray.inl:1313
// Does nothing (an empty override or callback).
void BSTArray_ConstructDefaultItems_BSTTuple_NiPoint3()
{
}

// @f4 0x140ff8bb0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_CombatAimController_CombatObjectBase_Create {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Makes objects of a class derived from Base.  src: modding community (Buffout 4 PDB)
template <class T, class Base>
struct BSTDerivedCreator {
    Base* Create();
};

// How many NiRefObjects exist.  src: reasoned (.data)
extern long volatile NiRefObject_ms_uiObjects;

// An object with a reference count.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();

    uint32_t refCount;
};

// The base of the combat AI objects.  src: modding community (Buffout 4 PDB, name)
class CombatObjectBase : public NiRefObject {
public:
    virtual ~CombatObjectBase();
};


// A number that starts at zero.  src: reasoned
struct Counter {
    Counter() : value(0) {}

    uint32_t value;
};

// A time that starts at the lowest float.  src: reasoned
struct Timestamp {
    Timestamp() : value(-3.402823466e+38f) {}

    float value;
};

// A pair of floats that start at the lowest float.  src: reasoned
struct AITimer {
    AITimer() : low(-3.402823466e+38f), high(-3.402823466e+38f) {}

    float low;
    float high;
};

// A byte that starts at 0xFF.  src: reasoned
struct ByteIndex {
    ByteIndex() : value(-1) {}

    int8_t value;
};

// Points the weapon of a combat actor.  src: RTTI (vtable name); layout src: reasoned
class CombatAimController : public CombatObjectBase {
public:
    CombatAimController()
    {
    }
    ~CombatAimController();

    uint8_t unknown10[0x14];
    Counter flags;
    uint8_t unknown28[0xc];
    Counter target;
    AITimer angle;
};

// Allocates and constructs a new CombatAimController.  src: modding community (Buffout 4 PDB)
template <>
CombatObjectBase* BSTDerivedCreator<CombatAimController, CombatObjectBase>::Create()
{
    void* memory = GetMemoryManager().MemoryManager_Allocate(0x40, 0, false);  // sizeof(CombatAimController)
    return memory ? new (memory) CombatAimController : 0;
}
}   // namespace ns_BSTDerivedCreator_CombatAimController_CombatObjectBase_Create

// @f4 0x140ff8c30  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_CombatDisableAimController_CombatObjectBase_Create {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);


// Makes objects of a class derived from Base.  src: modding community (Buffout 4 PDB)
template <class T, class Base>
struct BSTDerivedCreator {
    Base* Create();
};

// How many NiRefObjects exist.  src: reasoned (.data)
extern long volatile NiRefObject_ms_uiObjects;

// An object with a reference count.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();

    uint32_t refCount;
};

// The base of the combat AI objects.  src: modding community (Buffout 4 PDB, name)
class CombatObjectBase : public NiRefObject {
public:
    virtual ~CombatObjectBase();
};


// A number that starts at zero.  src: reasoned
struct Counter {
    Counter() : value(0) {}

    uint32_t value;
};

// A time that starts at the lowest float.  src: reasoned
struct Timestamp {
    Timestamp() : value(-3.402823466e+38f) {}

    float value;
};

// A pair of floats that start at the lowest float.  src: reasoned
struct AITimer {
    AITimer() : low(-3.402823466e+38f), high(-3.402823466e+38f) {}

    float low;
    float high;
};

// A byte that starts at 0xFF.  src: reasoned
struct ByteIndex {
    ByteIndex() : value(-1) {}

    int8_t value;
};

// The base of this kind of combat object.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class CombatAimController : public CombatObjectBase {
public:
    CombatAimController() {}
    virtual ~CombatAimController();

    uint8_t unknown10[0x14];
    Counter flags;
    uint8_t unknown28[0xc];
    Counter target;
    AITimer angle;
};

// An aim controller that stops aiming.  src: RTTI (vtable name); layout src: reasoned
class CombatDisableAimController : public CombatAimController {
public:
    CombatDisableAimController()
    {
    }
    ~CombatDisableAimController();

};

// Allocates and constructs a new CombatDisableAimController.  src: modding community (Buffout 4 PDB)
template <>
CombatObjectBase* BSTDerivedCreator<CombatDisableAimController, CombatObjectBase>::Create()
{
    void* memory = GetMemoryManager().MemoryManager_Allocate(0x40, 0, false);  // sizeof(CombatDisableAimController)
    return memory ? new (memory) CombatDisableAimController : 0;
}
}   // namespace ns_BSTDerivedCreator_CombatDisableAimController_CombatObjectBase_Create

// @f4 0x140ff8cb0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_CombatMatchTargetAimController_CombatObjectBase_Create {
struct BSTDerivedCreator_CombatMatchTargetAimController_CombatObjectBase_Create_Object {
    void** vtable;
    uint32_t refCount;
    uint8_t base[0x18];
    uint32_t first;
    uint8_t reserved1[0x0c];
    uint32_t second;
    uint32_t minValue;
    uint32_t maxValue;
};

void* MemoryManager_Allocate(void* pool, size_t size, size_t alignment, int flags);
void MemoryManager_UpdateInitState(void* pool, void* flag);

extern void* NiRefObject_vftable[];
extern void* CombatMatchTargetAimController_vftable[];
extern long NiRefObject_ms_uiObjects;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

struct BSTDerivedCreator_CombatMatchTargetAimController_CombatObjectBase_Create_Builder {
    static BSTDerivedCreator_CombatMatchTargetAimController_CombatObjectBase_Create_Object* Construct(void* memory)
    {
        BSTDerivedCreator_CombatMatchTargetAimController_CombatObjectBase_Create_Object* object = (BSTDerivedCreator_CombatMatchTargetAimController_CombatObjectBase_Create_Object*)memory;
        object->vtable = NiRefObject_vftable;
        object->refCount = 0;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
        object->first = 0;
        object->second = 0;
        object->minValue = 0xff7fffff;
        object->maxValue = 0xff7fffff;
        object->vtable = CombatMatchTargetAimController_vftable;
        return object;
    }
};

// Factory: allocates and constructs a target aim controller, or returns null when allocation fails.
BSTDerivedCreator_CombatMatchTargetAimController_CombatObjectBase_Create_Object* BSTDerivedCreator_CombatMatchTargetAimController_CombatObjectBase_Create()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x40, 0, 0);
    return memory ? BSTDerivedCreator_CombatMatchTargetAimController_CombatObjectBase_Create_Builder::Construct(memory) : 0;
}
}   // namespace ns_BSTDerivedCreator_CombatMatchTargetAimController_CombatObjectBase_Create

// @f4 0x140ff8d30  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_CombatMeleeAimController_CombatObjectBase_Create {
const float kNoDistance = -FLT_MAX;

extern "C" {
extern const unsigned char NiRefObject_vftable[];
extern const unsigned char CombatMeleeAimController_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern unsigned NiRefObject_ms_uiObjects;
}

extern "C" void MemoryManager_UpdateInitState(void* heap, unsigned int* state);
extern "C" void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int flags, bool aligned);

struct AimPosition
{
    float x;
    float y;
    float z;
};

struct CombatAimObject
{
    const void* vftable;
    unsigned int refCount;
    unsigned char pad0[4];
    void* combatController;
    AimPosition aimLocation;
    unsigned int targetHandle;
    unsigned int priority;
    unsigned int currentPriority;
    unsigned int ownerId;
    unsigned int flags;
    unsigned int updateTimer;
    float maxDistance;
    float minDistance;
    unsigned char trackLastSeen;
    unsigned char pad1[11];

    static void* operator new(size_t size);
    CombatAimObject();
};

void* CombatAimObject::operator new(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, (unsigned int)size, 0, false);
}

CombatAimObject::CombatAimObject()
{
    vftable = NiRefObject_vftable;
    refCount = 0;
    _InterlockedIncrement((long*)&NiRefObject_ms_uiObjects);
    targetHandle = 0;
    flags = 0;
    updateTimer = 0xff7fffff;
    maxDistance = kNoDistance;
    vftable = CombatMeleeAimController_vftable;
}

// src: PDB 1.10.155: BSTDerivedCreator<CombatMeleeAimController,CombatObjectBase>::Create
CombatAimObject* BSTDerivedCreator_CombatMeleeAimController_CombatObjectBase_Create(void* self)
{
    (void)self;
    return new CombatAimObject();
}
}   // namespace ns_BSTDerivedCreator_CombatMeleeAimController_CombatObjectBase_Create

// @f4 0x140ff8db0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_CombatProjectileAimController_CombatObjectBase_Create {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed


class CombatProjectileAimController;


void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatProjectileAimController_ctor_CombatAimController_2(void* memory);  // CombatProjectileAimController's constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatProjectileAimController, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatProjectileAimController on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatProjectileAimController, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xd0, 0, false);
    if (memory) {
        return CombatProjectileAimController_ctor_CombatAimController_2(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_CombatProjectileAimController_CombatObjectBase_Create

// @f4 0x140ff8e00  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_CombatProjectileDebugData_CombatObjectBase_Create {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed


class CombatProjectileDebugData;


void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatProjectileDebugData_ctor(void* memory);  // CombatProjectileDebugData's constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatProjectileDebugData, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatProjectileDebugData on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatProjectileDebugData, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xf8, 0, false);
    if (memory) {
        return CombatProjectileDebugData_ctor(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_CombatProjectileDebugData_CombatObjectBase_Create

// @f4 0x140ff8e50  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_CombatTrackTargetAimController_CombatObjectBase_Create {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);


// Makes objects of a class derived from Base.  src: modding community (Buffout 4 PDB)
template <class T, class Base>
struct BSTDerivedCreator {
    Base* Create();
};

// How many NiRefObjects exist.  src: reasoned (.data)
extern long volatile NiRefObject_ms_uiObjects;

// An object with a reference count.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();

    uint32_t refCount;
};

// The base of the combat AI objects.  src: modding community (Buffout 4 PDB, name)
class CombatObjectBase : public NiRefObject {
public:
    virtual ~CombatObjectBase();
};


// A number that starts at zero.  src: reasoned
struct Counter {
    Counter() : value(0) {}

    uint32_t value;
};

// A time that starts at the lowest float.  src: reasoned
struct Timestamp {
    Timestamp() : value(-3.402823466e+38f) {}

    float value;
};

// A pair of floats that start at the lowest float.  src: reasoned
struct AITimer {
    AITimer() : low(-3.402823466e+38f), high(-3.402823466e+38f) {}

    float low;
    float high;
};

// A byte that starts at 0xFF.  src: reasoned
struct ByteIndex {
    ByteIndex() : value(-1) {}

    int8_t value;
};

// The base of this kind of combat object.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class CombatAimController : public CombatObjectBase {
public:
    CombatAimController() {}
    virtual ~CombatAimController();

    uint8_t unknown10[0x14];
    Counter flags;
    uint8_t unknown28[0xc];
    Counter target;
    AITimer angle;
};

// An aim controller that follows the target.  src: RTTI (vtable name); layout src: reasoned
class CombatTrackTargetAimController : public CombatAimController {
public:
    CombatTrackTargetAimController()
    {
    }
    ~CombatTrackTargetAimController();

    void* tracked;
};

// Allocates and constructs a new CombatTrackTargetAimController.  src: modding community (Buffout 4 PDB)
template <>
CombatObjectBase* BSTDerivedCreator<CombatTrackTargetAimController, CombatObjectBase>::Create()
{
    void* memory = GetMemoryManager().MemoryManager_Allocate(0x48, 0, false);  // sizeof(CombatTrackTargetAimController)
    return memory ? new (memory) CombatTrackTargetAimController : 0;
}
}   // namespace ns_BSTDerivedCreator_CombatTrackTargetAimController_CombatObjectBase_Create

// @f4 0x140ff8ed0  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_CombatAimController_CombatObjectBase_Destroy {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatAimController;


// src: RTTI (slot 2 of BSTDerivedCreator<CombatAimController, CombatObjectBase>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<CombatAimController, CombatObjectBase>* creator, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_CombatAimController_CombatObjectBase_Destroy

// @f4 0x140ff8ef0  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_CombatDisableAimController_CombatObjectBase_Destroy {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatDisableAimController;

template <class TDerived, class TBase> struct BSTDerivedCreator;

// src: RTTI (.?AVCombatObjectBase@@)
class CombatObjectBase : public NiRefObject {
public:
    virtual ~CombatObjectBase() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<CombatDisableAimController, CombatObjectBase>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<CombatDisableAimController, CombatObjectBase>* creator, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_CombatDisableAimController_CombatObjectBase_Destroy

// @f4 0x140ff8f10  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_CombatMatchTargetAimController {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatMatchTargetAimController;

template <class TDerived, class TBase> struct BSTDerivedCreator;

// src: RTTI (.?AVCombatObjectBase@@)
class CombatObjectBase : public NiRefObject {
public:
    virtual ~CombatObjectBase() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<CombatMatchTargetAimController, CombatObjectBase>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<CombatMatchTargetAimController, CombatObjectBase>* creator, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatMatchTargetAimController

// @f4 0x140ff8f30  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_CombatMeleeAimController_CombatObjectBase_Destroy {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatMeleeAimController;

template <class TDerived, class TBase> struct BSTDerivedCreator;

// src: RTTI (.?AVCombatObjectBase@@)
class CombatObjectBase : public NiRefObject {
public:
    virtual ~CombatObjectBase() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<CombatMeleeAimController, CombatObjectBase>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<CombatMeleeAimController, CombatObjectBase>* creator, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_CombatMeleeAimController_CombatObjectBase_Destroy

// @f4 0x140ff8f50  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_CombatProjectileAimController_CombatObjectBase_Destroy {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatProjectileAimController;

template <class TDerived, class TBase> struct BSTDerivedCreator;

// src: RTTI (.?AVCombatObjectBase@@)
class CombatObjectBase : public NiRefObject {
public:
    virtual ~CombatObjectBase() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<CombatProjectileAimController, CombatObjectBase>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<CombatProjectileAimController, CombatObjectBase>* creator, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_CombatProjectileAimController_CombatObjectBase_Destroy

// @f4 0x140ff8f70  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_CombatProjectileDebugData_CombatObjectBase_Destroy {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatProjectileDebugData;

template <class TDerived, class TBase> struct BSTDerivedCreator;

// src: RTTI (.?AVCombatObjectBase@@)
class CombatObjectBase : public NiRefObject {
public:
    virtual ~CombatObjectBase() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<CombatProjectileDebugData, CombatObjectBase>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<CombatProjectileDebugData, CombatObjectBase>* creator, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_CombatProjectileDebugData_CombatObjectBase_Destroy

// @f4 0x140ff8f90  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_CombatTrackTargetAimController {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatTrackTargetAimController;

template <class TDerived, class TBase> struct BSTDerivedCreator;

// src: RTTI (.?AVCombatObjectBase@@)
class CombatObjectBase : public NiRefObject {
public:
    virtual ~CombatObjectBase() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<CombatTrackTargetAimController, CombatObjectBase>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<CombatTrackTargetAimController, CombatObjectBase>* creator, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatTrackTargetAimController

// @f4 0x140ff8fb0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_CombatProjectileDebugData()
{
}

// @f4 0x140ff8fc0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_BSTTuple_NiPoint3_NiPoint3_BSTArrayHeapAllocator_DestructItems()
{
}

// @f4 0x140ff8fd0  game/ai/combat/CombatAimController.h:98
namespace ns_CombatAimController_GetAttacker {
// Returns the owner's (+0x10) linked object (+0x178) paired with an ID: the shared ID BSUntypedPointerHandle_21_5_hNull when there is
// a linked object, otherwise the owner's own value (+0x68); an empty pair without an owner. Real names unknown.

struct LocalID
{
    LocalID(uint32_t value_) : value(value_) {}
    LocalID(const LocalID& other) : value(other.value) {}

    uint32_t value;
};

extern const LocalID BSUntypedPointerHandle_21_5_hNull;

struct Pair
{
    Pair() : object(0), id(0) {}
    Pair(void* object_, LocalID fallbackID) : object(object_), id(object_ ? BSUntypedPointerHandle_21_5_hNull : fallbackID) {}
    Pair(const Pair& other) : object(other.object), id(other.id) {}

    void* object;   // 00
    LocalID id;   // 08
};

struct Owner
{
    char unk000[0x68];
    LocalID id;          // 068
    char unk06c[0x178 - 0x6c];
    void* linked;            // 178
};

struct Holder
{
    Pair GetPair() const;

    char unk00[0x10];
    Owner* owner;   // 10
};

Pair Holder::GetPair() const
{
    Pair result = owner ? Pair(owner->linked, owner->id) : Pair();
    return result;
}
}   // namespace ns_CombatAimController_GetAttacker

// @f4 0x140ff9030  game/ai/combat/CombatAimController.h:140
namespace ns_CombatAimController_GetClassType {
extern const char str_CombatAimController[];  // "CombatAimController"
extern unsigned CombatAimController_GetClassType_uiclassType;      // cached class type
extern unsigned CombatAimController_GetClassType_local_static_guard;      // one-time initialization guard

unsigned CombatObjectBase_GenerateClassType(const char* className);  // CombatObjectBase::GenerateClassType

// CombatAimController::GetClassType // src: PDB 1.10.155
// Computes and caches the class type on first use.
unsigned CombatAimController_GetClassType()
{
    unsigned guard = CombatAimController_GetClassType_local_static_guard;
    if ((guard & 1) == 0)
    {
        CombatAimController_GetClassType_local_static_guard = guard | 1;
        CombatAimController_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatAimController);
        return CombatAimController_GetClassType_uiclassType;
    }
    return CombatAimController_GetClassType_uiclassType;
}
}   // namespace ns_CombatAimController_GetClassType

// @f4 0x140ff9070  game/ai/combat/CombatAimController.h:318
namespace ns_CombatDisableAimController_GetClassType {
extern uint32_t CombatDisableAimController_GetClassType_local_static_guard;
extern const char str_CombatDisableAimController[];
extern uint32_t CombatDisableAimController_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatDisableAimController_GetClassType()
{
    if ((CombatDisableAimController_GetClassType_local_static_guard & 1) == 0) {
        CombatDisableAimController_GetClassType_local_static_guard |= 1;
        CombatDisableAimController_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatDisableAimController);
    }
    return CombatDisableAimController_GetClassType_uiclassType;
}
}   // namespace ns_CombatDisableAimController_GetClassType

// @f4 0x140ff90b0  game/ai/combat/CombatAimController.h:337
namespace ns_CombatMatchTargetAimController_GetClassType {
extern uint32_t CombatMatchTargetAimController_GetClassType_local_static_guard;
extern const char str_CombatMatchTargetAimController[];
extern uint32_t CombatMatchTargetAimController_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatMatchTargetAimController_GetClassType()
{
    if ((CombatMatchTargetAimController_GetClassType_local_static_guard & 1) == 0) {
        CombatMatchTargetAimController_GetClassType_local_static_guard |= 1;
        CombatMatchTargetAimController_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatMatchTargetAimController);
    }
    return CombatMatchTargetAimController_GetClassType_uiclassType;
}
}   // namespace ns_CombatMatchTargetAimController_GetClassType

// @f4 0x140ff90f0  game/ai/combat/CombatAimController.h:204
namespace ns_CombatMeleeAimController_GetClassType {
extern uint32_t CombatMeleeAimController_GetClassType_local_static_guard;
extern const char str_CombatMeleeAimController[];
extern uint32_t CombatMeleeAimController_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatMeleeAimController_GetClassType()
{
    if ((CombatMeleeAimController_GetClassType_local_static_guard & 1) == 0) {
        CombatMeleeAimController_GetClassType_local_static_guard |= 1;
        CombatMeleeAimController_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatMeleeAimController);
    }
    return CombatMeleeAimController_GetClassType_uiclassType;
}
}   // namespace ns_CombatMeleeAimController_GetClassType

// @f4 0x140ff9130  game/ai/combat/CombatAimController.h:268
namespace ns_CombatProjectileAimController_GetClassType {
extern uint32_t CombatProjectileAimController_GetClassType_local_static_guard;
extern const char str_CombatProjectileAimController[];
extern uint32_t CombatProjectileAimController_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatProjectileAimController_GetClassType()
{
    if ((CombatProjectileAimController_GetClassType_local_static_guard & 1) == 0) {
        CombatProjectileAimController_GetClassType_local_static_guard |= 1;
        CombatProjectileAimController_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatProjectileAimController);
    }
    return CombatProjectileAimController_GetClassType_uiclassType;
}
}   // namespace ns_CombatProjectileAimController_GetClassType

// @f4 0x140ff9170  game/ai/combat/CombatAimController.h:407
namespace ns_CombatProjectileDebugData_GetClassType {
extern uint32_t CombatProjectileDebugData_GetClassType_local_static_guard;
extern const char str_CombatProjectileDebugData[];
extern uint32_t CombatProjectileDebugData_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatProjectileDebugData_GetClassType()
{
    if ((CombatProjectileDebugData_GetClassType_local_static_guard & 1) == 0) {
        CombatProjectileDebugData_GetClassType_local_static_guard |= 1;
        CombatProjectileDebugData_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatProjectileDebugData);
    }
    return CombatProjectileDebugData_GetClassType_uiclassType;
}
}   // namespace ns_CombatProjectileDebugData_GetClassType

// @f4 0x140ff91b0  game/ai/combat/CombatAimController.h:176
namespace ns_CombatTrackTargetAimController_GetClassType {
extern uint32_t CombatTrackTargetAimController_GetClassType_local_static_guard;
extern const char str_CombatTrackTargetAimController[];
extern uint32_t CombatTrackTargetAimController_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatTrackTargetAimController_GetClassType()
{
    if ((CombatTrackTargetAimController_GetClassType_local_static_guard & 1) == 0) {
        CombatTrackTargetAimController_GetClassType_local_static_guard |= 1;
        CombatTrackTargetAimController_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatTrackTargetAimController);
    }
    return CombatTrackTargetAimController_GetClassType_uiclassType;
}
}   // namespace ns_CombatTrackTargetAimController_GetClassType

// @f4 0x140ff91f0  game/ai/combat/CombatAimController.h:406
namespace ns_CombatProjectileDebugData_GetObjectType {
extern uint32_t CombatProjectileDebugData_GetClassType_local_static_guard;
extern const char str_CombatProjectileDebugData[];
extern uint32_t CombatProjectileDebugData_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatProjectileDebugData_GetObjectType()
{
    if ((CombatProjectileDebugData_GetClassType_local_static_guard & 1) == 0) {
        CombatProjectileDebugData_GetClassType_local_static_guard |= 1;
        CombatProjectileDebugData_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatProjectileDebugData);
    }
    return CombatProjectileDebugData_GetClassType_uiclassType;
}
}   // namespace ns_CombatProjectileDebugData_GetObjectType

// @f4 0x140ff9230  game/ai/combat/CombatAimController.h:69
namespace ns_CombatAimController_GetTargetLocation {
struct CombatAimController {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t pCombatController;
    uint8_t unk18;
};

void* CombatAimController_GetTargetLocation(CombatAimController* self) {
    return &self->unk18;
}
}   // namespace ns_CombatAimController_GetTargetLocation

// @f4 0x140ff9240  game/ai/combat/CombatAimController.h:230
namespace ns_CombatProjectileAimController_GetTargetLocation {
// CombatProjectileAimController_GetTargetLocation: returns address of the sub-object at offset 0x80.
// src: reasoned â€” field-address return via a named trailing member.
class BGSProjectile;
struct CombatProjectileAimController {
    void* f00; void* f08; void* f10; void* f18; void* f20; void* f28; void* f30; void* f38;
    BGSProjectile* pProjectile; void* f48; void* f50; void* f58; void* f60; void* f68; void* f70; void* f78;
    char value80;
};
void* CombatProjectileAimController_GetTargetLocation(CombatProjectileAimController* self) { return &self->value80; }
}   // namespace ns_CombatProjectileAimController_GetTargetLocation

// @f4 0x140ff9250  game/savegame/buffers/BGSLoadGameBuffer.h:89
namespace ns_BGSLoadGameBuffer_LoadData_NiPoint2 {
class BGSLoadGameBuffer;
class NiPoint2;
void BGSLoadGameBuffer_LoadDataEndian(void*, void*, void*, int);

void BGSLoadGameBuffer_LoadData_NiPoint2(BGSLoadGameBuffer* apArg1, NiPoint2* apData, void* auiSize)
{
    BGSLoadGameBuffer_LoadDataEndian(apArg1, apData, auiSize, 4);
}
}   // namespace ns_BGSLoadGameBuffer_LoadData_NiPoint2

// @f4 0x140ff9260  game/ai/combat/CombatDefs.h:197
namespace ns_CombatTargetPtr_QActor {
class Actor;
struct CombatTargetPtr {
    uint64_t spObject;
    uint64_t pObject;
    Actor* pActor;
    Actor* QActor();
};

Actor* CombatTargetPtr::QActor() {
    return pActor;
}
}   // namespace ns_CombatTargetPtr_QActor

// @f4 0x140ff9270  game/ai/combat/CombatInventory.h:133
struct CombatInventory {
    CombatController* pCombatController; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040; void* f048; void* f050; void* f058; void* f060; void* f068; void* f070; void* f078; void* f080; void* f088; void* f090; void* f098; void* f0a0; void* f0a8; void* f0b0; void* f0b8; void* f0c0; void* f0c8; void* f0d0; void* f0d8; void* f0e0; void* f0e8; void* f0f0; void* f0f8; void* f100; void* f108; void* f110; void* f118; void* f120; void* f128; void* f130; void* f138; void* f140; void* f148; void* f150; void* f158; void* f160; void* f168; void* f170; void* f178; void* f180; void* f188; void* f190; void* f198; void* f1a0; void* f1a8; void* f1b0; int f1b8;
    float fActorExtents;
    float QActorExtents();
};

// src: reasoned - field accessor at offset 0x1bc
float CombatInventory::QActorExtents()
{
    return fActorExtents;
}

// @f4 0x140ff9280  game/ai/combat/CombatAimController.h:88
namespace ns_CombatAimController_QEquipIndex {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x30];
	unsigned char u30;
};

struct Arg1
{
	unsigned int u0;
};

Arg1* CombatAimController_QEquipIndex(Object* apThis, Arg1* apArg1)
{
	apArg1->u0 = apThis->u30;
	return apArg1;
}
}   // namespace ns_CombatAimController_QEquipIndex

// @f4 0x140ff9290  game/ai/combat/CombatAimController.h:50
struct FlagHolder
{
    uint32_t unk00;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t unk30;
    uint32_t flags;

    bool CombatAimController_QFlags(uint32_t mask) const;
};

bool FlagHolder::CombatAimController_QFlags(uint32_t mask) const
{
    return (flags & mask) == mask;
}

// @f4 0x140ff92a0  game/ai/combat/CombatState.h:103
namespace ns_CombatState_QTargetInvestigated {
struct CombatState {
    uint64_t UnreachableTargetArray_pBuffer;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t pCombatController;
    uint32_t unk20;
    uint8_t bTargetInvestigated;
    unsigned int QTargetInvestigated();
};

unsigned int CombatState::QTargetInvestigated() {
    return bTargetInvestigated;
}
}   // namespace ns_CombatState_QTargetInvestigated

// @f4 0x140ff92b0  game/ai/combat/CombatState.h:109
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
};
int CombatState_QTargetLOSLocation(const UnknownRecord* record)
{
    return record->unk2c;
}

// @f4 0x140ff92c0  game/ai/combat/CombatState.h:110
namespace ns_CombatState_QTargetLastSeenLocation {
struct CombatState {
    uint64_t UnreachableTargetArray_pBuffer;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t pCombatController;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
    void* QTargetLastSeenLocation();
};

void* CombatState::QTargetLastSeenLocation() {
    return &unk30;
}
}   // namespace ns_CombatState_QTargetLastSeenLocation

// @f4 0x140ff92d0  game/ai/combat/CombatState.h:111
namespace ns_CombatState_QTargetLastVisibleLocation {
struct CombatState {
    uint64_t UnreachableTargetArray_pBuffer;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t pCombatController;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t TargetLastSeenLocation_z;
    uint8_t unk3C;
    void* QTargetLastVisibleLocation();
};

void* CombatState::QTargetLastVisibleLocation() {
    return &unk3C;
}
}   // namespace ns_CombatState_QTargetLastVisibleLocation

// @f4 0x140ff92e0  game/ai/combat/CombatState.h:102
namespace ns_CombatState_QTargetSuspected {
struct CombatState {
    uint64_t UnreachableTargetArray_pBuffer;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t pCombatController;
    uint16_t unk20;
    uint8_t bTargetKnown;
    uint8_t bTargetSuspected;
    unsigned int QTargetSuspected();
};

unsigned int CombatState::QTargetSuspected() {
    return bTargetSuspected;
}
}   // namespace ns_CombatState_QTargetSuspected

// @f4 0x140ff92f0  game/savegame/buffers/BGSSaveGameBuffer.h:93

// src: PC_PDB_2019 0x140ff92f0
class BGSSaveGameBuffer
{
public:
    void SaveData(const NiPoint2* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg);

    void* vtable;                     // 0x00
    char* pBuffer;                    // 0x08
    unsigned int uiBufferSize;        // 0x10
    unsigned int uiBufferPosition;    // 0x14
};

void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer* buffer, unsigned int newSize);  // ExpandBuffer
void BGSSaveGameBuffer_SaveDataEndian(BGSSaveGameBuffer* buffer, const void* data, unsigned int size, unsigned int elementSize, unsigned int metaData);  // SaveDataEndian

// Writes the point directly when the caller passes its exact size, otherwise saves it element by element.
void BGSSaveGameBuffer::SaveData(const NiPoint2* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
{
    if (auiSize == sizeof(NiPoint2))
    {
        NiPoint2 point = *apData;
        unsigned int newPosition = uiBufferPosition + auiSize;
        if (newPosition > uiBufferSize)
            BGSSaveGameBuffer_ExpandBuffer(this, newPosition);
        *(NiPoint2*)(pBuffer + uiBufferPosition) = point;
        uiBufferPosition = newPosition;
    }
    else
    {
        BGSSaveGameBuffer_SaveDataEndian(this, apData, auiSize, 4, aiUnusuedMetaDataArg);
    }
}

// @f4 0x140ff9380  bscore/BSTArray.inl:380
namespace ns_BSTArray_SetSize_CombatProjectileDebugData {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool BSTArray_SetSize_CombatProjectileDebugData(PointerArray* array, uint32_t aiNewSize)
{
    bool ok = true;
    if (aiNewSize == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (aiNewSize == array->base.size) {
        ok = true;
    } else if (aiNewSize > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            ok = BSTArrayHeapAllocator_Allocate(&array->allocator, aiNewSize, 8);
        } else {
            ok = BSTArrayHeapAllocator_Reallocate(&array->allocator, aiNewSize, array->base.size, 0, 0, 8);
        }
    }
    if (ok) {
        array->base.size = aiNewSize;
    }
    return ok;
}
}   // namespace ns_BSTArray_SetSize_CombatProjectileDebugData

// @f4 0x140ff9410  bscore/BSTArray.inl:380
namespace ns_BSTArray_BSTTuple_NiPoint3_NiPoint3_BSTArrayHeapAllocator_SetSize {
struct BSTTupleNiPoint3NiPoint3;  // BSTTuple<NiPoint3,NiPoint3>
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BSTTuple<NiPoint3,NiPoint3>, BSTArrayHeapAllocator>
struct BSTTupleNiPoint3NiPoint3Array : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BSTTupleNiPoint3NiPoint3Array::SetSize(uint32_t aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (aiNewSize == size) {
        result = true;
    } else if (aiNewSize > capacity) {
        if (capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, aiNewSize, 24  /* sizeof(BSTTuple<NiPoint3,NiPoint3>) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, 24  /* sizeof(BSTTuple<NiPoint3,NiPoint3>) */);
        }
    }
    if (result) {
        size = aiNewSize;
    }
    return result;
}
}   // namespace ns_BSTArray_BSTTuple_NiPoint3_NiPoint3_BSTArrayHeapAllocator_SetSize

// @f4 0x142ab7380  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatAimController {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatAimController();
void atexit_atonexit(void (*function)());

struct Entry
{
    uint64_t value;
    uint8_t unknown008[0x8];
};

extern Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatAimController()
{
    int count = 0x1fffff;
    Entry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject;
    do
    {
        --count;
        entry->value = 0;
        ++entry;
    } while (count >= 0);
    atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatAimController);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatAimController

// @f4 0x142ab73b0  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatAimController()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142ab73c0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatAimController {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatAimController();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatAimController()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatAimController);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatAimController

// @f4 0x142ab73d0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatAimController {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatAimController();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatAimController()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatAimController);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatAimController

// @f4 0x142ab73e0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatAimController {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatAimController();

void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatAimController()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatAimController);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatAimController

// @f4 0x142ab73f0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatAimController {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatAimController();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatAimController()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatAimController);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatAimController

// @f4 0x142ab7400  bscore/bscoremath.h:47
namespace ns_init_DEG_15_CombatAimController {
extern float DEG_1_CombatAimController;
extern float DEG_15_CombatAimController;

// Derives one global setting from another at startup.
void init_DEG_15_CombatAimController()
{
    DEG_15_CombatAimController = DEG_1_CombatAimController * 15.0f;
}
}   // namespace ns_init_DEG_15_CombatAimController

// @f4 0x142ab7420  bscore/bscoremath.h:44
namespace ns_init_DEG_1_CombatAimController {
extern float DEG_TO_RAD_CombatAimController;
extern float DEG_1_CombatAimController;

void init_DEG_1_CombatAimController()
{
    DEG_1_CombatAimController = DEG_TO_RAD_CombatAimController;
}
}   // namespace ns_init_DEG_1_CombatAimController

// @f4 0x142ab7440  bscore/bscoremath.h:58
namespace ns_init_DEG_360_CombatAimController {
extern float DEG_1_CombatAimController;
extern float DEG_360_CombatAimController;

// Derives one global setting from another at startup.
void init_DEG_360_CombatAimController()
{
    DEG_360_CombatAimController = DEG_1_CombatAimController * 360.0f;
}
}   // namespace ns_init_DEG_360_CombatAimController

// @f4 0x142ab7460  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_CombatAimController[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatAimController()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CombatAimController, 0);
}

// @f4 0x142ab7470  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatAimController {
extern float fHk2BSScaleSC_CombatAimController;
extern float fBS2HkScaleSC_CombatAimController;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_CombatAimController()
{
    fBS2HkScaleSC_CombatAimController = 1.0f / fHk2BSScaleSC_CombatAimController;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatAimController

// @f4 0x142ab7490  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatAimController {
extern float DEG_15_CombatAimController;
extern float fMaxAngleToConsiderForwardC_CombatAimController;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatAimController()
{
    fMaxAngleToConsiderForwardC_CombatAimController = DEG_15_CombatAimController;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatAimController

// @f4 0x142ab74b0  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatAimController {
extern float DEG_15_CombatAimController;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatAimController;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatAimController()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatAimController = DEG_15_CombatAimController;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatAimController

// @f4 0x142ab74d0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_CombatAimController {
extern float DEG_1_CombatAimController;
extern float fSmallAngleS_CombatAimController;

void init_Movement_Constants_fSmallAngleS_CombatAimController()
{
    fSmallAngleS_CombatAimController = DEG_1_CombatAimController;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CombatAimController

// @f4 0x142ab74f0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatAimController {
extern float DEG_1_CombatAimController;
extern float fSmallAngleSpeedS_CombatAimController;

void init_Movement_Constants_fSmallAngleSpeedS_CombatAimController()
{
    fSmallAngleSpeedS_CombatAimController = DEG_1_CombatAimController;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatAimController

// @f4 0x142ab7510  game/ai/combat/CombatAimController.cpp:82
namespace ns_init_registerCombatAimController {
struct GlobalObject;
extern GlobalObject registerCombatAimController;
void AutoRegisterCombatObject_CombatAimController_ctor(GlobalObject* object);
void atexit_registerCombatAimController();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatAimController()
{
    AutoRegisterCombatObject_CombatAimController_ctor(&registerCombatAimController);
    return atexit_atonexit(atexit_registerCombatAimController);
}
}   // namespace ns_init_registerCombatAimController

// @f4 0x142ab7530  game/ai/combat/CombatAimController.cpp:86
namespace ns_init_registerCombatDisableAimController {
struct GlobalObject;
extern GlobalObject registerCombatDisableAimController;
void AutoRegisterCombatObject_CombatDisableAimController_ctor(GlobalObject* object);
void atexit_registerCombatDisableAimController();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatDisableAimController()
{
    AutoRegisterCombatObject_CombatDisableAimController_ctor(&registerCombatDisableAimController);
    return atexit_atonexit(atexit_registerCombatDisableAimController);
}
}   // namespace ns_init_registerCombatDisableAimController

// @f4 0x142ab7550  game/ai/combat/CombatAimController.cpp:87
namespace ns_init_registerCombatMatchTargetAimController {
struct GlobalObject;
extern GlobalObject registerCombatMatchTargetAimController;
void AutoRegisterCombatObject_CombatMatchTargetAimController_ctor(GlobalObject* object);
void atexit_registerCombatMatchTargetAimController();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatMatchTargetAimController()
{
    AutoRegisterCombatObject_CombatMatchTargetAimController_ctor(&registerCombatMatchTargetAimController);
    return atexit_atonexit(atexit_registerCombatMatchTargetAimController);
}
}   // namespace ns_init_registerCombatMatchTargetAimController

// @f4 0x142ab7570  game/ai/combat/CombatAimController.cpp:84
namespace ns_init_registerCombatMeleeAimController {
struct GlobalObject;
extern GlobalObject registerCombatMeleeAimController;
void AutoRegisterCombatObject_CombatMeleeAimController_ctor(GlobalObject* object);
void atexit_registerCombatMeleeAimController();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatMeleeAimController()
{
    AutoRegisterCombatObject_CombatMeleeAimController_ctor(&registerCombatMeleeAimController);
    return atexit_atonexit(atexit_registerCombatMeleeAimController);
}
}   // namespace ns_init_registerCombatMeleeAimController

// @f4 0x142ab7590  game/ai/combat/CombatAimController.cpp:85
namespace ns_init_registerCombatProjectileAimController {
struct GlobalObject;
extern GlobalObject registerCombatProjectileAimController;
void AutoRegisterCombatObject_CombatProjectileAimController_ctor(GlobalObject* object);
void atexit_registerCombatProjectileAimController();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatProjectileAimController()
{
    AutoRegisterCombatObject_CombatProjectileAimController_ctor(&registerCombatProjectileAimController);
    return atexit_atonexit(atexit_registerCombatProjectileAimController);
}
}   // namespace ns_init_registerCombatProjectileAimController

// @f4 0x142ab75b0  game/ai/combat/CombatAimController.cpp:88
namespace ns_init_registerCombatProjectileDebugData {
struct GlobalObject;
extern GlobalObject registerCombatProjectileDebugData;
void AutoRegisterCombatObject_CombatProjectileDebugData_ctor(GlobalObject* object);
void atexit_registerCombatProjectileDebugData();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatProjectileDebugData()
{
    AutoRegisterCombatObject_CombatProjectileDebugData_ctor(&registerCombatProjectileDebugData);
    return atexit_atonexit(atexit_registerCombatProjectileDebugData);
}
}   // namespace ns_init_registerCombatProjectileDebugData

// @f4 0x142ab75d0  game/ai/combat/CombatAimController.cpp:83
namespace ns_init_registerCombatTrackTargetAimController {
struct GlobalObject;
extern GlobalObject registerCombatTrackTargetAimController;
void AutoRegisterCombatObject_CombatTrackTargetAimController_ctor(GlobalObject* object);
void atexit_registerCombatTrackTargetAimController();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatTrackTargetAimController()
{
    AutoRegisterCombatObject_CombatTrackTargetAimController_ctor(&registerCombatTrackTargetAimController);
    return atexit_atonexit(atexit_registerCombatTrackTargetAimController);
}
}   // namespace ns_init_registerCombatTrackTargetAimController

// @f4 0x142ab75f0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatAimController {
extern float fBS2HkScaleSC_CombatAimController;
extern float vBS2HkScaleSC_CombatAimController;
extern float vBS2HkScaleSC_m128_f32_1_CombatAimController;
extern float vBS2HkScaleSC_m128_f32_2_CombatAimController;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_CombatAimController()
{
    vBS2HkScaleSC_CombatAimController = fBS2HkScaleSC_CombatAimController;
    vBS2HkScaleSC_m128_f32_1_CombatAimController = fBS2HkScaleSC_CombatAimController;
    vBS2HkScaleSC_m128_f32_2_CombatAimController = fBS2HkScaleSC_CombatAimController;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatAimController

// @f4 0x142ab7620  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatAimController {
extern float fHk2BSScaleSC_CombatAimController;
extern float vHk2BSScaleSC_CombatAimController;
extern float vHk2BSScaleSC_m128_f32_1_CombatAimController;
extern float vHk2BSScaleSC_m128_f32_2_CombatAimController;

void init_bhkConvert_vHk2BSScaleSC_CombatAimController()
{
	vHk2BSScaleSC_CombatAimController = fHk2BSScaleSC_CombatAimController;
	vHk2BSScaleSC_m128_f32_1_CombatAimController = fHk2BSScaleSC_CombatAimController;
	vHk2BSScaleSC_m128_f32_2_CombatAimController = fHk2BSScaleSC_CombatAimController;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatAimController

// @f4 0x142be9ce0
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}

// @f4 0x142be9d40
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatAimController {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatAimController()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatAimController

// @f4 0x142be9d50
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatAimController {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatAimController()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatAimController

// @f4 0x142be9d60
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatAimController {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatAimController()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatAimController

// @f4 0x142be9d70
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatAimController {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatAimController()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatAimController

// @f4 0x142be9d80
namespace ns_atexit_registerCombatAimController {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_CombatObjectBase_vftable;
extern void* registerCombatAimController;

void atexit_registerCombatAimController()
{
    registerCombatAimController = &IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatAimController

// @f4 0x142be9d90
namespace ns_atexit_registerCombatDisableAimController {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_CombatObjectBase_vftable;
extern void* registerCombatDisableAimController;

void atexit_registerCombatDisableAimController()
{
    registerCombatDisableAimController = &IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatDisableAimController

// @f4 0x142be9da0
namespace ns_atexit_registerCombatMatchTargetAimController {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_CombatObjectBase_vftable;
extern void* registerCombatMatchTargetAimController;

void atexit_registerCombatMatchTargetAimController()
{
    registerCombatMatchTargetAimController = &IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatMatchTargetAimController

// @f4 0x142be9db0
namespace ns_atexit_registerCombatMeleeAimController {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_CombatObjectBase_vftable;
extern void* registerCombatMeleeAimController;

void atexit_registerCombatMeleeAimController()
{
    registerCombatMeleeAimController = &IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatMeleeAimController

// @f4 0x142be9dc0
namespace ns_atexit_registerCombatProjectileAimController {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_CombatObjectBase_vftable;
extern void* registerCombatProjectileAimController;

void atexit_registerCombatProjectileAimController()
{
    registerCombatProjectileAimController = &IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatProjectileAimController

// @f4 0x142be9dd0
namespace ns_atexit_registerCombatProjectileDebugData {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_CombatObjectBase_vftable;
extern void* registerCombatProjectileDebugData;

void atexit_registerCombatProjectileDebugData()
{
    registerCombatProjectileDebugData = &IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatProjectileDebugData

// @f4 0x142be9de0
namespace ns_atexit_registerCombatTrackTargetAimController {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_CombatObjectBase_vftable;
extern void* registerCombatTrackTargetAimController;

void atexit_registerCombatTrackTargetAimController()
{
    registerCombatTrackTargetAimController = &IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatTrackTargetAimController
