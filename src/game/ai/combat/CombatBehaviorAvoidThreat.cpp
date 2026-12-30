// Functions of game/ai/combat/CombatBehaviorAvoidThreat in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <windows.h>
#include <intrin.h>
#include <emmintrin.h>
#include <stdint.h>
#include <float.h>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <new>
#include <type_traits>
#include <atomic>
#include <string.h>
#include "MemoryManager.h"
#include <cstdint>
#include "shared/AStarNode.h"
#include "shared/BSFastNavmeshTriHandle.h"
#include "shared/BSPathingRequest.h"
#include "shared/BehaviorFrame.h"
#include "shared/BehaviorFrames.h"
#include "shared/BehaviorThread.h"
#include "shared/Blob.h"
#include "shared/ChildLink.h"
#include "shared/CombatBehaviorStack.h"
#include "shared/CombatCoveredPath.h"
#include "shared/CombatObjectBase.h"
#include "shared/CombatPathBuilder.h"
#include "shared/CombatPathDestination.h"
#include "shared/CombatPathDestinationActor.h"
#include "shared/CombatPathDestinationLocation.h"
#include "shared/CombatPathDestinationNone.h"
#include "shared/CombatPathDestinationPoint.h"
#include "shared/CombatPathDestinationRef.h"
#include "shared/CombatPathPolicyPointer.h"
#include "shared/CombatPathRefCounted.h"
#include "shared/CombatPathRefObject.h"
#include "shared/CombatPathRefOffset.h"
#include "shared/CombatPathRequestGeneric.h"
#include "shared/CombatPathRequestRotatePath.h"
#include "shared/CombatPathRequestStandard.h"
#include "shared/CombatPathRequestStraightPath.h"
#include "shared/CombatPathSmartPointer.h"
#include "shared/CombatPathT.h"
#include "shared/CombatPathingGoalPolicy.h"
#include "shared/CombatPathingGoalPolicyAvoidThreat.h"
#include "shared/CombatPathingGoalPolicyFindCover.h"
#include "shared/CombatPathingGoalPolicyFindFlankCover.h"
#include "shared/CombatPathingGoalPolicyFindValidLocation.h"
#include "shared/CombatPathingGoalPolicyFlee.h"
#include "shared/CombatPathingGoalPolicyRetreat.h"
#include "shared/CombatPathingRequestBuilder.h"
#include "shared/CombatPathingSearchPolicyCharge.h"
#include "shared/CombatPathingSearchPolicyCovered.h"
#include "shared/CombatPathingSearchPolicyDistract.h"
#include "shared/CombatPathingSearchPolicyFlank.h"
#include "shared/CombatPathingSearchPolicyStandard.h"
#include "shared/CombatPathingSearchPolicyTunnel.h"
#include "shared/CombatPathingSearchPolicyWithdraw.h"
#include "shared/ConstructedObject.h"
#include "shared/EventObjectHandle.h"
#include "shared/Factory.h"
#include "shared/FactoryManager.h"
#include "shared/FactoryRegistry.h"
#include "shared/FixedString.h"
#include "shared/HandleOwner.h"
#include "shared/IPathBuilderFactoryBase.h"
#include "shared/LocationPoint.h"
#include "shared/ManagedObject.h"
#include "shared/Member18_Object.h"
#include "shared/Member28_Object.h"
#include "shared/Member8_Object.h"
#include "shared/ObjectRegistration.h"
#include "shared/Params.h"
#include "shared/PathSource.h"
#include "shared/PopStackObject.h"
#include "shared/ThreadStateOwner.h"
#include "BSPointerHandle.h"
#include "Actor.h"
#include "shared/CombatPathingSearchPolicy.h"
#include "shared/HandleManager.h"
#include "shared/CombatBehaviorContext.h"
#include "BSHandleRefObject.h"
#include "shared/BGSSaveGameBuffer.h"
#include "NiPointer.h"
#include "shared/CombatPathRequestFlight.h"
#include "shared/CombatPathingGoalPolicySearch.h"
#include "shared/CombatSharedPathT.h"
#include "shared/CombatPtr.h"
#include "fields/CombatBehaviorThread.h"
#include "types/CombatBehaviorContextAvoidThreat.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/BSPathingLOSGridMap.h"
#include "types/BSPathingLOSMap.h"
#include "types/BSNavmesh.h"
#include "types/BSFastNavmeshEdgeHandle.h"
#include "types/CombatBehaviorTreeNode.h"
#include "AITimer.h"
#include "types/BGSLoadFormBuffer.h"
#include "types/CombatObjectSaveLoadManager.h"
#include "types/AutoSetCurrentCombatBehaviorThread.h"
#include "types/CombatRayCastPath.h"
#include "types/CombatNavmeshSearchNode.h"
#include "types/CombatGroup.h"
#include "types/CombatController.h"
#include "types/CombatDelegateBase.h"
#include "types/CombatBehaviorAccessors.h"
#include "enums/BSCRC32.h"
#include "enums/BSContainer.h"

// @f4 0x1410dfef0  bsmain/BSModelDB.h:365
namespace ns_CombatBehaviorAvoidThreat_lambda_3763db3e_ctor {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* CombatBehaviorAvoidThreat_lambda_3763db3e_ctor(PairB220* self, void* _ArHandle, void* _Pres)
{
    self->first = _ArHandle;
    self->second = _Pres;
    return self;
}
}   // namespace ns_CombatBehaviorAvoidThreat_lambda_3763db3e_ctor

// @f4 0x1410dff10  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool CombatBehaviorAvoidThreat_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::CombatBehaviorAvoidThreat_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}

// @f4 0x1410dff50  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatBehaviorAvoidThreat_lambda_3917b636_ctor {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* CombatBehaviorAvoidThreat_lambda_3917b636_ctor(unsigned int* self, const unsigned int* _AeNewPriority)
{
    *self = *_AeNewPriority;
    return self;
}
}   // namespace ns_CombatBehaviorAvoidThreat_lambda_3917b636_ctor

// @f4 0x1410dff60  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatBehaviorAvoidThreat_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool CombatBehaviorAvoidThreat_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatBehaviorAvoidThreat_lambda_3917b636_operator_call

// @f4 0x1410dffb0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorAvoidThreat_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatBehaviorAvoidThreat_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_CombatBehaviorAvoidThreat_lambda_4b841932_operator_call

// @f4 0x1410e0000  game/ai/combat/CombatBehaviorAvoidThreat.cpp:152
namespace ns_CombatBehaviorContextAvoidThreat_ProcessThreats {
class Actor;
class TESObjectREFR;

extern unsigned BSUntypedPointerHandle_21_5_hNull;
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  void IncRefCount() throw() { _InterlockedIncrement(&uiRefCount); }
  void Delete() throw() { DeleteThis(); }
  void DecRefCount() throw() {
    if (((unsigned)_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
      Delete();
  }
  long uiRefCount;
};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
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
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
  unsigned iBits;
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > HandleType;
  static bool GetSmartPointer(const HandleType &aHandle, NiPointer<T> &spSmartPointerOut) throw();
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const HandleType &aHandle, NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;

class TESForm {
public:
  virtual ~TESForm();
  char formData[0x18];
};
class Actor;
extern bool Actor_IsPathing(const Actor *self) throw();

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char refData[0x128 - 0x30];
};
class Actor : public TESObjectREFR {
public:
  bool CanMove() const throw();
  bool IsPathing() const throw() { return Actor_IsPathing(this); }
};


template <class T, class Allocator = BSTArrayHeapAllocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
  T *begin() {
    T *first;
    if (!size)
      first = 0;
    else
      first = static_cast<T *>(this->data);
    return first;
  }
  T *end() {
    T *last;
    if (!size)
      last = 0;
    else
      last = static_cast<T *>(this->data) + size;
    return last;
  }
};


class CombatThreat;

// The time stamp AI code uses; default-constructed it is "never".
struct AITimeStamp {
  float fTime;
  AITimeStamp() : fTime(-FLT_MAX) {}
};

// The controller-owned state this behaviour reads (invented name: the PDB gives none here).
struct CombatState {
  char statePad[0x68];
  AITimeStamp fPathStartedTimeStamp;
  char statePad2[0x80 - 0x6c];
  BSTArray<NiPointer<CombatThreat> > Threats;
};

struct ActorSource {
  Actor *pDirect;
  ActorHandle hActor;
  ActorSource(Actor *apActor, const ActorHandle &ahActor) throw()
      : pDirect(apActor), hActor(apActor ? *reinterpret_cast<const ActorHandle *>(&BSUntypedPointerHandle_21_5_hNull) : ahActor) {}
};
struct ActorRef {
  NiPointer<Actor> spHeld;
  Actor *pActor;
  ActorRef(const ActorSource &arSource) throw() {
    if (arSource.hActor.iBits) {
      ActorManager::GetSmartPointer(arSource.hActor, spHeld);
      pActor = spHeld;
    } else
      pActor = arSource.pDirect;
  }
  operator Actor *() const { return pActor; }
  Actor *operator->() const { return pActor; }
};

class CombatController {
public:
  char behaviorState[0x48];
  CombatState *pAvoidThreatState;
  char behaviorState2[0x68 - 0x50];
  ActorHandle hAttacker, hTarget;
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
};
struct CombatBehaviorController {
  char state[0x68];
  CombatController *pCombatController;
};
struct CombatBehaviorThread {
  char stackAndExecutionState[0x158];
  CombatBehaviorController *pController;
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;
static inline CombatController *GetCombatController() {
  return CombatBehaviorController_pCurrentThread->pController->pCombatController;
}

class CombatThreat {
public:
  virtual ~CombatThreat();
  long references;
  void DecRefCount() throw();
};

class CombatBehaviorContextAvoidThreat : public CombatBehaviorContext<CombatBehaviorContextAvoidThreat> {
public:
  NiPointer<CombatThreat> spThreat;
  bool ProcessThreats();
};

// The per-threat visitor: a lambda capturing this and the path start time (out of line in the game).
struct ProcessThreatFunctor {
  CombatBehaviorContextAvoidThreat *pThis;
  AITimeStamp *pPathStartedTimeStamp;
  int CombatBehaviorAvoidThreat_lambda_627558ed_operator_call(NiPointer<CombatThreat> &arThreat) const throw();
};

// src: PC_PDB_2019 0x1410e0000
bool CombatBehaviorContextAvoidThreat::ProcessThreats() {
  CombatController *pController = GetCombatController();
  ActorRef spattacker(ActorSource(pController->spCachedAttacker, ActorHandle(pController->hAttacker)));
  if (spattacker->CanMove()) {
    AITimeStamp fpathStartedTimeStamp =
        spattacker->IsPathing() ? GetCombatController()->pAvoidThreatState->fPathStartedTimeStamp : AITimeStamp();
    ProcessThreatFunctor kFunctor = {this, &fpathStartedTimeStamp};
    BSTArray<NiPointer<CombatThreat> > &rThreats = GetCombatController()->pAvoidThreatState->Threats;
    for (NiPointer<CombatThreat> *pIter = rThreats.begin(), *pEnd = rThreats.end(); pIter != pEnd; ++pIter) {
      if (kFunctor.CombatBehaviorAvoidThreat_lambda_627558ed_operator_call(*pIter) != 1)
        break;
    }
  }
  return spThreat != 0;
}
}   // namespace ns_CombatBehaviorContextAvoidThreat_ProcessThreats

// @f4 0x1410e0850  game/ai/combat/CombatBehaviorAvoidThreat.cpp:257
namespace ns_CombatBehaviorContextAvoidThreat_SaveGame {
struct CombatBehaviorContextAvoidThreat;
struct CombatThreat;

struct CombatBehaviorContextAvoidThreat
{
	CombatThreat* spThreat;
    void SaveGame(unsigned __int64 auiArg1);
};

struct CombatThreat
{
	char pad00[0x10];
	unsigned int iThreatID;
};

void CombatStaticBlackboard_SaveGame_CombatBehaviorContextAvoidThreat();
void BGSSaveGameBuffer_SaveFormID(unsigned __int64, unsigned int, unsigned int);

void CombatBehaviorContextAvoidThreat::SaveGame(unsigned __int64 apSaveGameBuffer)
{
	CombatStaticBlackboard_SaveGame_CombatBehaviorContextAvoidThreat();
	CombatThreat* v0 = spThreat;
	unsigned int u102;
	if (v0)
	{
	u102 = v0->iThreatID;
	}
	else
	{
	u102 = 0;
	}
	BGSSaveGameBuffer_SaveFormID(apSaveGameBuffer, u102, 0);
}
}   // namespace ns_CombatBehaviorContextAvoidThreat_SaveGame

// @f4 0x1410e0890  game/ai/combat/CombatBehaviorAvoidThreat.cpp:266
namespace ns_CombatBehaviorContextAvoidThreat_LoadGame {
uint64_t CombatStaticBlackboard_LoadGame_CombatBehaviorContextAvoidThreat();
uint64_t BGSLoadGameBuffer_LoadFormID(uint64_t, uint64_t);
uint64_t CombatThreatMap_GetThreat(uint64_t, uint32_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class NiRefObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

extern uint64_t BSTSingletonSDMBase_pinstanceS_CombatThreatMap;

uint64_t CombatBehaviorContextAvoidThreat_LoadGame(uint64_t self, uint64_t apLoadGameBuffer)
{
    uint32_t outputValue1;
    CombatStaticBlackboard_LoadGame_CombatBehaviorContextAvoidThreat();
    outputValue1 = 0;
    BGSLoadGameBuffer_LoadFormID(apLoadGameBuffer, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint32_t value421 = outputValue1;
    const uint64_t value461 = BSTSingletonSDMBase_pinstanceS_CombatThreatMap;
    const uint64_t callResult531 = CombatThreatMap_GetThreat(value461, value421);
    const uint64_t value581 = *reinterpret_cast<const uint64_t*>(self);
    if (value581 == callResult531) {
        return callResult531;
    } else {
        if (!(callResult531 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult531)->value);
        }
        *reinterpret_cast<uint64_t*>(self) = callResult531;
        if (value581 == 0) {
            return callResult531;
        } else {
            const uint32_t atomicValue831 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value581)->value));
            if (atomicValue831 != 0) {
                return callResult531;
            } else {
                const uint64_t value891 = *reinterpret_cast<const uint64_t*>(value581);
                const uint64_t callResult921 = reinterpret_cast<NiRefObject*>(value581)->Invoke();
                return callResult921;
            }
        }
    }
}
}   // namespace ns_CombatBehaviorContextAvoidThreat_LoadGame

// @f4 0x1410e0900  game/ai/combat/CombatBehaviorAvoidThreat.cpp:277
namespace ns_CombatBehaviorAvoidThreatBase_Exit {
class CombatPath;


// src: RTTI for Actor and TESObjectREFR, position inferred from path restart
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    NiPoint3 position;
};

class Actor : public TESObjectREFR
{
};

// src: PC_PDB_2019 0x140023870
template <class T>
class NiPointer
{
public:
    NiPointer() throw() : pointer(0) {}
    ~NiPointer() throw()
    {
        if (pointer)
            pointer->DecRefCount();
    }

    T* get() const { return pointer; }

    void adopt(T* acquired) throw() { pointer = acquired; }

private:
    T* pointer;
};

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    explicit BSUntypedPointerHandle(unsigned int value) : value(value) {}

    unsigned int GetValue() const { return value; }
    bool HasValue() const { return value != 0; }

private:
    unsigned int value;
};

template <class T, class UntypedHandle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public UntypedHandle
{
public:
    explicit BSPointerHandle(unsigned int value) : UntypedHandle(value) {}
};


template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer) throw(); // Q14: Handle resolution does not unwind the temporary.
};

extern const BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;

// src: reasoned handle lookup inputs for a possibly borrowed actor
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(T* directPointer, const BSPointerHandle<T>& handle) throw() :
        directPointer(directPointer), handle((directPointer ? BSUntypedPointerHandle_21_5_hNull : handle).GetValue())
    {
    }

    T* directPointer;
    BSPointerHandle<T> handle;
};

// src: PC_PDB_2019 0x140ff8fd0
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(const CombatHandlePtr<T>& source, NiPointer<T>& owner) throw()
    {
        // Q14: The temporary keeps its reference only until the caller adopts it.
        NiPointer<T>* lookup = new (&lookupStorage) NiPointer<T>();
        if (source.handle.HasValue())
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(source.handle, *lookup);
            T* acquired = lookup->get();
            pointer = acquired;
            owner.adopt(acquired);
        }
        else
        {
            pointer = source.directPointer;
        }
    }

    T* operator->() const { return pointer; }
    operator T*() const { return pointer; }

private:
    typename std::aligned_storage<sizeof(NiPointer<T>), __alignof(NiPointer<T>)>::type lookupStorage;
    T* pointer;
};

// src: PC_PDB_2019 0x1410e0190, attacker fields inferred from handle resolution
class CombatBehaviorContextAvoidThreat
{
public:
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64;
    BSPointerHandle<Actor> attackerHandle;
    uint32_t : 32;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64;
    Actor* attacker;
};

// src: reasoned active context entry
class CombatBehaviorController
{
public:
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64;
    CombatBehaviorContextAvoidThreat* pCombatController;
};

// src: PC_PDB_2019 0x1410c7930, state and active context inferred from exit
class CombatBehaviorThread
{
public:
    enum State
    {
        Aborted = 2
    };

    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64;
    State state;
    uint32_t : 32;
    uint64_t : 64;
    CombatBehaviorController* activeContext;
};

// src: reasoned thread-local value for the current combat behavior thread
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// src: PC_PDB_2019 0x1410e0900
template <class Context>
class CombatBehaviorContextAction
{
};

template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    operator T*() const { return pointer; }

private:
    T* pointer;
};

struct BSTSmartPointerIntrusiveRefCount;

class CombatBehaviorAvoidThreatBase : public CombatBehaviorContextAction<CombatBehaviorContextAvoidThreat>
{
public:
    void Exit();

protected:
    void RestartInterruptedPath(const NiPoint3& position) throw(); // src: PC_PDB_2019 0x1410e0ad0

private:
    NiPointer<CombatPath> spPath;
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spInterruptedPath;
};

// src: PC_PDB_2019 0x1410e0900
void CombatBehaviorAvoidThreatBase::Exit()
{
    const CombatBehaviorContextAvoidThreat* context = CombatBehaviorController_pCurrentThread->activeContext->pCombatController;
    const BSPointerHandle<Actor> attackerHandle = context->attackerHandle;
    const CombatHandlePtr<Actor> attackerSource(context->attacker, attackerHandle);
    NiPointer<Actor> attackerOwner;
    Actor* attacker;
    {
        const CombatHandlePtrProxy<Actor> spattacker(attackerSource, attackerOwner);
        attacker = spattacker;
    }
    if (attacker && spInterruptedPath && CombatBehaviorController_pCurrentThread->state != CombatBehaviorThread::Aborted)
        RestartInterruptedPath(attacker->position);
}
}   // namespace ns_CombatBehaviorAvoidThreatBase_Exit

// @f4 0x1410e09f0  game/ai/combat/CombatBehaviorAvoidThreat.cpp:303
namespace ns_CombatBehaviorAvoidThreatBase_SaveGame {
typedef void (*StoredCallback1)(uint64_t, uint64_t);
void CombatObjectT_Save_CombatObject(uint64_t, uint64_t);
void PathingStreamSaveGame_ctor(uint64_t, uint64_t);
void PathingStreamSaveGame_dtor(uint64_t);

void CombatBehaviorAvoidThreatBase_SaveGame(uint64_t *self,uint64_t apSaveGameBuffer)

{
  int64_t stream [2];

  CombatObjectT_Save_CombatObject((uint64_t)(apSaveGameBuffer),(uint64_t)(*self));
  PathingStreamSaveGame_ctor((uint64_t)(stream),(uint64_t)(apSaveGameBuffer));
  (*reinterpret_cast<const StoredCallback1*>((stream[0] + 0x60)))((uint64_t)(stream), (uint64_t)(self + 1));
  PathingStreamSaveGame_dtor((uint64_t)(stream));
  return;
}
}   // namespace ns_CombatBehaviorAvoidThreatBase_SaveGame

// @f4 0x1410e0a50  game/ai/combat/CombatBehaviorAvoidThreat.cpp:315
namespace ns_CombatBehaviorAvoidThreatBase_LoadGame {
uint64_t CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t PathingStreamLoadGame_ctor(uint64_t, uint64_t);
typedef uint64_t (*MemberCallback_58)(uint64_t, uint64_t);
uint64_t PathingStreamLoadGame_dtor(uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class NiRefObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t CombatBehaviorAvoidThreatBase_LoadGame(uint64_t self, uint64_t apLoadGameBuffer, uint64_t arg3, uint64_t arg4)
{
    uint64_t stream;
    const uint64_t callResult191 = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer, apLoadGameBuffer, arg3, arg4);
    const uint64_t value241 = *reinterpret_cast<const uint64_t*>(self);
    if (!(value241 == callResult191)) {
        if (!(callResult191 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult191)->value);
        }
        *reinterpret_cast<uint64_t*>(self) = callResult191;
        if (!(value241 == 0)) {
            const uint32_t atomicValue491 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value241)->value));
            if (!(atomicValue491 != 0)) {
                const uint64_t value551 = *reinterpret_cast<const uint64_t*>(value241);
                reinterpret_cast<NiRefObject*>(value241)->Invoke();
            }
        }
    }
    PathingStreamLoadGame_ctor(reinterpret_cast<uintptr_t>(&stream), apLoadGameBuffer);
    const uint64_t value741 = stream;
    (*reinterpret_cast<const MemberCallback_58*>(value741 + 0x68))(reinterpret_cast<uintptr_t>(&stream), self + 0x8);
    const uint64_t callResult961 = PathingStreamLoadGame_dtor(reinterpret_cast<uintptr_t>(&stream));
    return callResult961;
}
}   // namespace ns_CombatBehaviorAvoidThreatBase_LoadGame

// @f4 0x1410e0ad0  game/ai/combat/CombatBehaviorAvoidThreat.cpp:288
class DispatchInterface_44 {
public:

    virtual uint64_t Invoke(uint32_t, uint64_t, uint64_t) = 0;
};

void CombatBehaviorAvoidThreatBase_RestartInterruptedPath(uint64_t self, uint64_t arStartLocation, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    if (value1 == 0) {
        return;
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arStartLocation);
    *reinterpret_cast<uint32_t*>(value1 + 0x10) = value2;
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arStartLocation + 0x4);
    *reinterpret_cast<uint32_t*>(value1 + 0x14) = value4;
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(arStartLocation + 0x8);
    *reinterpret_cast<uint32_t*>(value1 + 0x18) = value6;
    const uint64_t value8 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    *reinterpret_cast<uint8_t*>(value8 + 0x3a) = (*reinterpret_cast<const uint8_t*>(value8 + 0x3a) | 2);
    const uint64_t value10 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    if (value10 == 0) {
        return;
    }
    *reinterpret_cast<uint64_t*>(self + 0x8) = 0;
    const uint32_t atomicValue12 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value10 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue12 != 0) {
        return;
    }
    reinterpret_cast<DispatchInterface_44*>(value10)->Invoke(1, self, arg4);
    return;
}

// @f4 0x1410e17a0  game/ai/combat/CombatBehaviorAvoidThreat.cpp:470
namespace ns_CombatBehaviorEvadeThreat_SaveGame {
class BSPathingStreamWrite {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void Visit(void* target);
};

struct VisitorStorage {
    void* vtable;
    void* data;
};

struct Actor;
void CombatObjectT_Save_CombatObject(Actor* actor, void* key);
void PathingStreamSaveGame_ctor(VisitorStorage* visitor, Actor* actor);
void PathingStreamSaveGame_dtor(VisitorStorage* visitor);

class CombatPath;
struct CombatBehaviorEvadeThreat {
    void CombatBehaviorEvadeThreat_SaveGame(Actor* actor);

    CombatPath* spPath;
    uint64_t spInterruptedPath;
};

// Updates the actor and visits the target with a temporary visitor.
void CombatBehaviorEvadeThreat::CombatBehaviorEvadeThreat_SaveGame(Actor* apSaveGameBuffer) {
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, spPath);
    VisitorStorage visitor;
    PathingStreamSaveGame_ctor(&visitor, apSaveGameBuffer);
    reinterpret_cast<BSPathingStreamWrite*>(&visitor)->Visit(&spInterruptedPath);
    PathingStreamSaveGame_dtor(&visitor);
}
}   // namespace ns_CombatBehaviorEvadeThreat_SaveGame

// @f4 0x1410e2810  game/ai/combat/CombatBehaviorAvoidThreat.cpp:683
namespace ns_CombatBehaviorDodgeThreat_SaveGame {
void AITimer_SaveGame(uint64_t, uint64_t);
void PathingStreamSaveGame_ctor(uint64_t, uint64_t);
void PathingStreamSaveGame_dtor(uint64_t);
void CombatObjectT_Save_CombatObject(uint64_t, uint64_t);

void CombatBehaviorDodgeThreat_SaveGame(uint64_t *self,uint64_t apSaveGameBuffer)
{
  CombatObjectT_Save_CombatObject((uint64_t)(apSaveGameBuffer), (uint64_t)(*self));
  {
    int64_t value1 [2];
    PathingStreamSaveGame_ctor((uint64_t)(value1), (uint64_t)(apSaveGameBuffer));
    (*(void (**)(uint64_t,uint64_t))(value1[0] + 0x60))((uint64_t)(value1), (uint64_t)(self + 1));
    PathingStreamSaveGame_dtor((uint64_t)(value1));
  }
  CombatObjectT_Save_CombatObject((uint64_t)(apSaveGameBuffer), (uint64_t)(self[2]));
  AITimer_SaveGame((uint64_t)(self + 3), (uint64_t)(apSaveGameBuffer));
  AITimer_SaveGame((uint64_t)(self + 4), (uint64_t)(apSaveGameBuffer));
  return;
}
}   // namespace ns_CombatBehaviorDodgeThreat_SaveGame

// @f4 0x1410e2890  game/ai/combat/CombatBehaviorAvoidThreat.cpp:694
namespace ns_CombatBehaviorDodgeThreat_LoadGame {
class CombatBehaviorAvoidThreatBase;


class CombatBehaviorDodgeThreat;
class CombatAimController;

class CombatBehaviorAvoidThreatBase
{
public:
    // src: PC_PDB_2019 0x1410e0a50
    void LoadGame(BGSLoadFormBuffer*);

    uint8_t unknown000[0x10];
};

class CombatBehaviorDodgeThreat : public CombatBehaviorAvoidThreatBase
{
public:
    void LoadGame(BGSLoadFormBuffer*);

    NiPointer<CombatAimController> spAimController;
    AITimer unknown018;
    AITimer unknown020;
};

class CombatObject : public NiRefObject
{
public:
};

class CombatAimController : public CombatObject
{
public:
};

template <class, class, class, class> class CombatObjectT;
template <>
class CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>
{
public:
    // src: PC_PDB_2019 0x14108b190
    static CombatObject* Load(BGSLoadGameBuffer*);
};


// src: PC_PDB_2019 0x1410e2890 (function name)
// src: PDB 1.10.155 (parameter names, class names, member names, member types, base classes)
void CombatBehaviorDodgeThreat::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    CombatObject* entry;

    CombatBehaviorAvoidThreatBase::LoadGame(apLoadGameBuffer);
    entry = CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer);
    this->spAimController = static_cast<CombatAimController*>(entry);
    this->unknown018.LoadGame(apLoadGameBuffer);
    this->unknown020.LoadGame(apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorDodgeThreat_LoadGame

// @f4 0x1410e3870  game/ai/combat/CombatBehaviorAvoidThreat.cpp:938
namespace ns_CombatBehaviorAvoidThreat_LoadGame {
class BGSLoadFormBuffer;
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


class CombatAimController {
public:
    virtual void FUN_slot0();
    virtual void FUN_Destroy();
    volatile long ref;
};

extern void CombatBehaviorAvoidThreatBase_LoadGame(void* self) throw();
extern CombatAimController* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(void* src) throw();
extern void AITimer_LoadGame(void* dst, void* src) throw();
extern void BGSLoadGameBuffer_LoadDataEndian(void* src, void* dst, int a, int b) throw();

struct CombatBehaviorAvoidThreat {
    char pad[0x10];
    CombatAimController* spAimController;
    char f18[8];
    char f20[8];
    char f28[8];
    void CombatBehaviorAvoidThreat_LoadGame(BGSLoadFormBuffer* src);
};

void CombatBehaviorAvoidThreat::CombatBehaviorAvoidThreat_LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    CombatBehaviorAvoidThreatBase_LoadGame(this);
    CombatAimController* n = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
    CombatAimController* old = spAimController;
    if (old != n) {
        if (n) _InterlockedIncrement(&n->ref);
        spAimController = n;
        if (old && AtomicDecrement(&old->ref) == 0) old->FUN_Destroy();
    }
    AITimer_LoadGame(f18, apLoadGameBuffer);
    AITimer_LoadGame(f20, apLoadGameBuffer);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, f28, 4, 4);
}
}   // namespace ns_CombatBehaviorAvoidThreat_LoadGame

// @f4 0x1410e3bf0  game/ai/combat/CombatBehaviorAvoidThreat.cpp:1011
namespace ns_CombatBehaviorAvoidThreatCover_SaveGame {
struct Stream;

class WriterBase
{
public:
    virtual void v0();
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
    virtual void v11();
    virtual void Write(void* field);

    char pad08[8];
};

class Writer_PathingStreamSaveGame_ctor : public WriterBase
{
public:
    Writer_PathingStreamSaveGame_ctor(Stream* stream) throw();
};

struct AITimer
{
    void AITimer_SaveGame(Stream* stream) throw();
};

class CombatPath;
struct CombatBehaviorAvoidThreatCover
{
    void CombatBehaviorAvoidThreatCover_SaveGame(Stream* stream);

    CombatPath* spPath;           // 0x00
    char field08[8];        // 0x08
    AITimer inner;  // 0x10
};

void CombatObjectT_Save_CombatObject(Stream* stream, void* header) throw();
void PathingStreamSaveGame_dtor(WriterBase* writer) throw();

void CombatBehaviorAvoidThreatCover::CombatBehaviorAvoidThreatCover_SaveGame(Stream* apSaveGameBuffer)
{
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, spPath);
    {
        Writer_PathingStreamSaveGame_ctor writer(apSaveGameBuffer);
        WriterBase& base = writer;
        base.Write(&field08);
        PathingStreamSaveGame_dtor(&writer);
    }
    inner.AITimer_SaveGame(apSaveGameBuffer);
}
}   // namespace ns_CombatBehaviorAvoidThreatCover_SaveGame

// @f4 0x1410e3c50  game/ai/combat/CombatBehaviorAvoidThreat.cpp:1020
namespace ns_CombatBehaviorAvoidThreatCover_LoadGame {
// CombatBehaviorAvoidThreatCover_LoadGame: hands the argument to the object itself, then to its member at +0x10.
// src: reasoned (name unknown)

struct Arg;

struct AITimer {
    uint64_t unk00;  // 00

    void AITimer_LoadGame(Arg* a_arg);
};

struct CombatBehaviorAvoidThreatCover {
    uint64_t         spPath;   // 00
    uint64_t         spInterruptedPath;   // 08
    AITimer member;  // 10

    void CombatBehaviorAvoidThreatBase_LoadGame(Arg* a_arg);
    void CombatBehaviorAvoidThreatCover_LoadGame(Arg* a_arg);
};

void CombatBehaviorAvoidThreatCover::CombatBehaviorAvoidThreatCover_LoadGame(Arg* apLoadGameBuffer)
{
    CombatBehaviorAvoidThreatBase_LoadGame(apLoadGameBuffer);
    member.AITimer_LoadGame(apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorAvoidThreatCover_LoadGame

// @f4 0x1410e3cd0  game/ai/combat/CombatPathingRequest.h:70
namespace ns_CombatBehaviorAvoidThreat_lambda_a0942808_operator_call {
struct Node
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node* a_node, Node* a_other);

extern MatchFunc** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct NodeRef
{
    Node* node;
};

uint32_t CombatBehaviorAvoidThreat_lambda_a0942808_operator_call(NodeRef* a_this, Node* arShape)
{
    if ((arShape->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[arShape->type][a_this->node->type](arShape, a_this->node) != (bool)(arShape->flags & 1))
    {
        return BSContainer::Continue;
    }
    return BSContainer::Stop;
}
}   // namespace ns_CombatBehaviorAvoidThreat_lambda_a0942808_operator_call

// @f4 0x1410e3d40  game/ai/combat/CombatPathingRequest.h:71
namespace ns_CombatBehaviorAvoidThreat_lambda_5fa5b3a9_operator_call {
struct Node
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node* a_node, Node* a_other);

extern MatchFunc** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct NodeRef
{
    Node* node;
};

uint32_t CombatBehaviorAvoidThreat_lambda_5fa5b3a9_operator_call(NodeRef* a_this, Node* arShape)
{
    if ((arShape->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[arShape->type][a_this->node->type](arShape, a_this->node) != (bool)(arShape->flags & 1))
    {
        return BSContainer::Continue;
    }
    return BSContainer::Stop;
}
}   // namespace ns_CombatBehaviorAvoidThreat_lambda_5fa5b3a9_operator_call

// @f4 0x1410e3db0  game/ai/combat/CombatPathingRequest.h:72
namespace ns_CombatBehaviorAvoidThreat_lambda_1d429929_operator_call {
struct CombatCondition
{
    uint16_t conditionId;
    uint8_t type;
    uint8_t flags;
};

struct CombatOperand
{
    uint16_t operandId;
    uint8_t type;
};

struct CombatConditionContext
{
    const CombatOperand* operand;
};

typedef uint8_t (*ConditionEvaluator)(const CombatCondition*, const CombatOperand*);
extern ConditionEvaluator** CombatMathUtilities_pCheckIntersectionFunctionArray;

uint32_t CombatBehaviorAvoidThreat_lambda_1d429929_operator_call(const CombatConditionContext* context, const CombatCondition* arShape)
{
    if (arShape->flags & 0x80)
    {
        const CombatOperand* operand = context->operand;
        const uint8_t result = CombatMathUtilities_pCheckIntersectionFunctionArray[arShape->type][operand->type](arShape, operand);
        if (result != static_cast<uint8_t>(arShape->flags & 1))
            return BSContainer::Stop;
    }
    return BSContainer::Continue;
}
}   // namespace ns_CombatBehaviorAvoidThreat_lambda_1d429929_operator_call

// @f4 0x1410e3e10  game/ai/combat/CombatBehaviorAvoidThreat.cpp:110
namespace ns_CombatBehaviorTreeAvoidThreat_Initialize {
struct BehaviorTree;
struct TreeNode {
    const void* dispatch;
    FixedString name;
    TreeNode* parent;
    TreeNode** children;
    uint32_t count, capacity;
};
struct TreeBranch : BSTArrayHeapAllocator, BSTArrayBase {
    void Release();
};
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);
void BSTArrayBase_dtor(BSTArrayBase*);
inline void TreeBranch::Release() {
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, int32_t*);
void* MemoryManager_Allocate(MemoryManager*, size_t, uint32_t, bool);
void CombatBehaviorTreeNode_ctor(TreeNode*);
TreeBranch* CombatBehaviorTree_AddNode(TreeBranch*, const char*, TreeNode*);
TreeBranch* CombatBehaviorTree_TreeBuilder_operator_comma(TreeBranch*, TreeBranch*);
TreeBranch* CombatBehaviorTree_TreeBuilder_operator_index(TreeBranch*, TreeBranch*);
TreeNode* CombatBehaviorTree_TreeBuilder_GetNode(TreeBranch*);
void CombatBehaviorTreeNode_AddChild(TreeNode*, TreeNode*);
void CombatBehaviorTree_CreateTree(BehaviorTree*, TreeNode*);
FixedString* BSFixedString_ctor_char(FixedString*, const char*);
void BSFixedString_operator_assign_2(FixedString*, const FixedString*);
void BSFixedString_dtor(FixedString*);
int FormatTextBuffer(char*, size_t, const char*, ...);

template<class T>
inline T* AllocateNode() {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return static_cast<T*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(T), 0, false));
}


extern const char CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorResetResource;
extern const char CombatBehaviorTreeNodeObject_CombatBehaviorAvoidThreat_vftable;
extern const char CombatBehaviorTreeNodeObject_CombatBehaviorSequence_vftable;
extern const char CombatBehaviorTreeNodeObject_CombatBehaviorAvoidThreatCover_vftable;
extern const char CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorContextAvoidThreat;
extern const char CombatBehaviorTreeNodeObject_vftable_CombatBehaviorFallbackSelector_NextChildSelector;
extern const char CombatBehaviorTreeNodeObject3_vftable_CombatBehaviorAcquireResource;
extern const char CombatBehaviorTreeNodeObject_CombatBehaviorDodgeThreat_vftable;
extern const char CombatBehaviorTreeNodeObject_vftable_IndexChildSelector;
extern const char CombatBehaviorTreeValueNodeT_vftable_CombatBehaviorContextAvoidThreat;
extern const char CombatBehaviorTreeNodeObject_CombatBehaviorEvadeThreat_vftable;
extern const char CombatBehaviorTreeNodeEvaluateFunction_vftable_CombatBehaviorContextAvoidThreat;
extern const char CombatBehaviorTreeNodeObject_vftable_CombatBehaviorImmediateFallbackSelector;
extern const char CombatBehaviorTreeCreateContextNode_vftable_CombatBehaviorContextAvoidThreat;
extern const char CombatBehaviorTreeNodeObject_vftable_CombatNewThreatEvent;

struct AvoidContext;
typedef bool (*TestThreat)(AvoidContext*);
struct NamedNode : TreeNode { FixedString resource; };
struct ResourceNode : NamedNode { unsigned priority,flags; };
struct TestNode : TreeNode { TestThreat test; };
struct ConditionalNode : TestNode { bool enabled; };
struct ValueNode : TreeNode { TreeNode* child; TestThreat test; };
extern FixedString CombatMovementResource;
void BSFixedString_ctor_2(FixedString*,const FixedString*);
bool CombatBehaviorContextAvoidThreat_CheckShouldUseCover(AvoidContext*);
bool CombatBehaviorContextAvoidThreat_CheckShouldAvoid(AvoidContext*);
bool CombatBehaviorContextAvoidThreat_CheckShouldDodge(AvoidContext*);
bool CombatBehaviorContextAvoidThreat_CheckShouldEvade(AvoidContext*);
bool CombatBehaviorContextAvoidThreat_ProcessThreats(AvoidContext*);

void CombatBehaviorTreeAvoidThreat_Initialize(BehaviorTree* tree) {
    NamedNode* reset;
    if (NamedNode* storage=AllocateNode<NamedNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorResetResource;
        BSFixedString_ctor_2(&storage->resource,&CombatMovementResource);
        reset=storage;
    } else {
        reset=0;
    }
    TreeNode* movement;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeNodeObject_CombatBehaviorAvoidThreat_vftable;
        movement=storage;
    } else {
        movement=0;
    }
    TreeNode* sequence;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeNodeObject_CombatBehaviorSequence_vftable;
        sequence=storage;
    } else {
        sequence=0;
    }
    TreeNode* cover;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeNodeObject_CombatBehaviorAvoidThreatCover_vftable;
        cover=storage;
    } else {
        cover=0;
    }
    ConditionalNode* useCover;
    if (ConditionalNode* storage=AllocateNode<ConditionalNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorContextAvoidThreat;
        storage->test=CombatBehaviorContextAvoidThreat_CheckShouldUseCover;
        storage->enabled=true;
        useCover=storage;
    } else {
        useCover=0;
    }
    char useCoverLabel[260];
    FormatTextBuffer(useCoverLabel,sizeof(useCoverLabel),"ConditionalNode - %s","Avoid Threat Using Cover");
    FixedString useCoverName;
    BSFixedString_operator_assign_2(&useCover->name,BSFixedString_ctor_char(&useCoverName,useCoverLabel));
    BSFixedString_dtor(&useCoverName);
    CombatBehaviorTreeNode_AddChild(useCover,cover);
    TreeBranch coverBranch;
    CombatBehaviorTree_AddNode(&coverBranch,"Avoid Threat Using Cover",cover);
    TreeNode* selector;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeNodeObject_vftable_CombatBehaviorFallbackSelector_NextChildSelector;
        selector=storage;
    } else {
        selector=0;
    }
    ResourceNode* avoidResource;
    if (ResourceNode* storage=AllocateNode<ResourceNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeNodeObject3_vftable_CombatBehaviorAcquireResource;
        BSFixedString_ctor_2(&storage->resource,&CombatMovementResource);
        storage->priority=5;
        storage->flags=1;
        avoidResource=storage;
    } else {
        avoidResource=0;
    }
    ConditionalNode* shouldAvoid;
    if (ConditionalNode* storage=AllocateNode<ConditionalNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorContextAvoidThreat;
        storage->test=CombatBehaviorContextAvoidThreat_CheckShouldAvoid;
        storage->enabled=true;
        shouldAvoid=storage;
    } else {
        shouldAvoid=0;
    }
    char shouldAvoidLabel[260];
    FormatTextBuffer(shouldAvoidLabel,sizeof(shouldAvoidLabel),"ConditionalNode - %s","Check Should Avoid");
    FixedString shouldAvoidName;
    BSFixedString_operator_assign_2(&shouldAvoid->name,BSFixedString_ctor_char(&shouldAvoidName,shouldAvoidLabel));
    BSFixedString_dtor(&shouldAvoidName);
    CombatBehaviorTreeNode_AddChild(shouldAvoid,avoidResource);
    TreeBranch avoidResourceBranch;
    CombatBehaviorTree_AddNode(&avoidResourceBranch,"Check Should Avoid",avoidResource);
    TreeNode* dodgeCover;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeNodeObject_CombatBehaviorAvoidThreatCover_vftable;
        dodgeCover=storage;
    } else {
        dodgeCover=0;
    }
    TreeNode* dodge;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeNodeObject_CombatBehaviorDodgeThreat_vftable;
        dodge=storage;
    } else {
        dodge=0;
    }
    TreeNode* chooseDodge;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeNodeObject_vftable_IndexChildSelector;
        chooseDodge=storage;
    } else {
        chooseDodge=0;
    }
    ValueNode* dodgeValue;
    if (ValueNode* storage=AllocateNode<ValueNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeValueNodeT_vftable_CombatBehaviorContextAvoidThreat;
        storage->child=chooseDodge;
        storage->test=CombatBehaviorContextAvoidThreat_CheckShouldUseCover;
        dodgeValue=storage;
    } else {
        dodgeValue=0;
    }
    FixedString dodgeValueName;
    BSFixedString_operator_assign_2(&chooseDodge->name,BSFixedString_ctor_char(&dodgeValueName,"Dodge Selector"));
    BSFixedString_dtor(&dodgeValueName);
    char dodgeValueLabel[260];
    FormatTextBuffer(dodgeValueLabel,sizeof(dodgeValueLabel),"ValueNode - %s","Dodge Selector");
    TreeBranch dodgeValueBranch;
    CombatBehaviorTree_AddNode(&dodgeValueBranch,dodgeValueLabel,dodgeValue);
    ResourceNode* dodgeResource;
    if (ResourceNode* storage=AllocateNode<ResourceNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeNodeObject3_vftable_CombatBehaviorAcquireResource;
        BSFixedString_ctor_2(&storage->resource,&CombatMovementResource);
        storage->priority=5;
        storage->flags=1;
        dodgeResource=storage;
    } else {
        dodgeResource=0;
    }
    ConditionalNode* shouldDodge;
    if (ConditionalNode* storage=AllocateNode<ConditionalNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorContextAvoidThreat;
        storage->test=CombatBehaviorContextAvoidThreat_CheckShouldDodge;
        storage->enabled=true;
        shouldDodge=storage;
    } else {
        shouldDodge=0;
    }
    char shouldDodgeLabel[260];
    FormatTextBuffer(shouldDodgeLabel,sizeof(shouldDodgeLabel),"ConditionalNode - %s","Check Should Dodge");
    FixedString shouldDodgeName;
    BSFixedString_operator_assign_2(&shouldDodge->name,BSFixedString_ctor_char(&shouldDodgeName,shouldDodgeLabel));
    BSFixedString_dtor(&shouldDodgeName);
    CombatBehaviorTreeNode_AddChild(shouldDodge,dodgeResource);
    TreeBranch dodgeResourceBranch;
    CombatBehaviorTree_AddNode(&dodgeResourceBranch,"Check Should Dodge",dodgeResource);
    TreeNode* evade;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeNodeObject_CombatBehaviorEvadeThreat_vftable;
        evade=storage;
    } else {
        evade=0;
    }
    ResourceNode* evadeResource;
    if (ResourceNode* storage=AllocateNode<ResourceNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeNodeObject3_vftable_CombatBehaviorAcquireResource;
        BSFixedString_ctor_2(&storage->resource,&CombatMovementResource);
        storage->priority=5;
        storage->flags=1;
        evadeResource=storage;
    } else {
        evadeResource=0;
    }
    ConditionalNode* shouldEvade;
    if (ConditionalNode* storage=AllocateNode<ConditionalNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorContextAvoidThreat;
        storage->test=CombatBehaviorContextAvoidThreat_CheckShouldEvade;
        storage->enabled=true;
        shouldEvade=storage;
    } else {
        shouldEvade=0;
    }
    char shouldEvadeLabel[260];
    FormatTextBuffer(shouldEvadeLabel,sizeof(shouldEvadeLabel),"ConditionalNode - %s","Check Should Evade");
    FixedString shouldEvadeName;
    BSFixedString_operator_assign_2(&shouldEvade->name,BSFixedString_ctor_char(&shouldEvadeName,shouldEvadeLabel));
    BSFixedString_dtor(&shouldEvadeName);
    CombatBehaviorTreeNode_AddChild(shouldEvade,evadeResource);
    TreeBranch evadeResourceBranch;
    CombatBehaviorTree_AddNode(&evadeResourceBranch,"Check Should Evade",evadeResource);
    TestNode* process;
    if (TestNode* storage=AllocateNode<TestNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeNodeEvaluateFunction_vftable_CombatBehaviorContextAvoidThreat;
        storage->test=CombatBehaviorContextAvoidThreat_ProcessThreats;
        process=storage;
    } else {
        process=0;
    }
    TreeNode* threatSelector;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeNodeObject_vftable_CombatBehaviorImmediateFallbackSelector;
        threatSelector=storage;
    } else {
        threatSelector=0;
    }
    TreeNode* context;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeCreateContextNode_vftable_CombatBehaviorContextAvoidThreat;
        context=storage;
    } else {
        context=0;
    }
    TreeNode* wait;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeNodeObject_vftable_CombatNewThreatEvent;
        wait=storage;
    } else {
        wait=0;
    }
    TreeBranch resetBranch;
    TreeBranch* resetBranchLink=CombatBehaviorTree_AddNode(&resetBranch,"Reset Movement Resource",reset);
    TreeBranch movementBranch;
    TreeBranch* movementBranchLink=CombatBehaviorTree_AddNode(&movementBranch,"Avoid Threat",movement);
    TreeBranch* movementChildren=CombatBehaviorTree_TreeBuilder_operator_comma(movementBranchLink,resetBranchLink);
    TreeBranch sequenceBranch;
    TreeBranch* sequenceBranchLink=CombatBehaviorTree_AddNode(&sequenceBranch,"Avoid Threat Sequence",sequence);
    TreeBranch* sequenceChildren=CombatBehaviorTree_TreeBuilder_operator_index(sequenceBranchLink,movementChildren);
    TreeBranch* coverChildren=CombatBehaviorTree_TreeBuilder_operator_comma(&coverBranch,sequenceChildren);
    TreeBranch selectorBranch;
    TreeBranch* selectorBranchLink=CombatBehaviorTree_AddNode(&selectorBranch,"Avoid Threat Selector",selector);
    TreeBranch* selectorChildren=CombatBehaviorTree_TreeBuilder_operator_index(selectorBranchLink,coverChildren);
    TreeBranch* avoidResourceChildren=CombatBehaviorTree_TreeBuilder_operator_index(&avoidResourceBranch,selectorChildren);
    TreeBranch dodgeCoverBranch;
    TreeBranch* dodgeCoverBranchLink=CombatBehaviorTree_AddNode(&dodgeCoverBranch,"Dodge Threat Using Cover",dodgeCover);
    TreeBranch dodgeBranch;
    TreeBranch* dodgeBranchLink=CombatBehaviorTree_AddNode(&dodgeBranch,"Dodge Threat",dodge);
    TreeBranch* dodgeChildren=CombatBehaviorTree_TreeBuilder_operator_comma(dodgeBranchLink,dodgeCoverBranchLink);
    TreeBranch* dodgeValueChildren=CombatBehaviorTree_TreeBuilder_operator_index(&dodgeValueBranch,dodgeChildren);
    TreeBranch* dodgeResourceChildren=CombatBehaviorTree_TreeBuilder_operator_index(&dodgeResourceBranch,dodgeValueChildren);
    TreeBranch evadeBranch;
    TreeBranch* evadeBranchLink=CombatBehaviorTree_AddNode(&evadeBranch,"Evade Threat",evade);
    TreeBranch* evadeResourceChildren=CombatBehaviorTree_TreeBuilder_operator_index(&evadeResourceBranch,evadeBranchLink);
    TreeBranch processBranch;
    TreeBranch* processBranchLink=CombatBehaviorTree_AddNode(&processBranch,"Process Threats",process);
    TreeBranch* processChildren=CombatBehaviorTree_TreeBuilder_operator_comma(processBranchLink,evadeResourceChildren);
    TreeBranch* dodgeAndEvade=CombatBehaviorTree_TreeBuilder_operator_comma(processChildren,dodgeResourceChildren);
    TreeBranch* allThreatResponses=CombatBehaviorTree_TreeBuilder_operator_comma(dodgeAndEvade,avoidResourceChildren);
    TreeBranch threatSelectorBranch;

    TreeBranch* threatSelectorChildren=CombatBehaviorTree_TreeBuilder_operator_index(CombatBehaviorTree_AddNode(&threatSelectorBranch,"Avoid Threat Selector",threatSelector),allThreatResponses);
    TreeBranch contextBranch;
    TreeBranch* contextBranchLink=CombatBehaviorTree_AddNode(&contextBranch,"Avoid Threat Context",context);
    TreeBranch* contextChildren=CombatBehaviorTree_TreeBuilder_operator_index(contextBranchLink,threatSelectorChildren);
    TreeBranch waitBranch;
    TreeBranch* waitBranchLink=CombatBehaviorTree_AddNode(&waitBranch,"Wait For Threat",wait);
    TreeBranch* waitChildren=CombatBehaviorTree_TreeBuilder_operator_index(waitBranchLink,contextChildren);
    CombatBehaviorTree_CreateTree(tree,CombatBehaviorTree_TreeBuilder_GetNode(waitChildren));
    waitBranch.Release();
    contextBranch.Release();
    threatSelectorBranch.Release();
    processBranch.Release();
    evadeResourceBranch.Release();
    evadeBranch.Release();
    dodgeResourceBranch.Release();
    dodgeValueBranch.Release();
    dodgeBranch.Release();
    dodgeCoverBranch.Release();
    avoidResourceBranch.Release();
    selectorBranch.Release();
    coverBranch.Release();
    sequenceBranch.Release();
    movementBranch.Release();
    resetBranch.Release();
}
}   // namespace ns_CombatBehaviorTreeAvoidThreat_Initialize

// @f4 0x1410e4d70  game/ai/combat/CombatBehaviorAvoidThreat.cpp:755
namespace ns_CombatPathingGoalPolicyAvoidThreat_SaveGame {
struct BGSSaveGameBuffer {
    void* vtable;
    char* Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
};

struct CombatPathingGoalPolicyAvoidThreat {
    uint8_t unk00[0x8];
    float fCurrentThreatScore;
    float fActorHealth;
    void SaveGame(BGSSaveGameBuffer* buffer) const;
};

void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer* buffer, uint32_t newSize);

void CombatPathingGoalPolicyAvoidThreat::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    float x = fCurrentThreatScore;
    uint32_t newPosition = apSaveGameBuffer->iBufferPosition + 4;
    if (newPosition > apSaveGameBuffer->iBufferSize)
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, newPosition);
    *reinterpret_cast<float*>(apSaveGameBuffer->Buffer + apSaveGameBuffer->iBufferPosition) = x;
    apSaveGameBuffer->iBufferPosition = newPosition;

    float y = fActorHealth;
    newPosition = apSaveGameBuffer->iBufferPosition + 4;
    if (newPosition > apSaveGameBuffer->iBufferSize)
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, newPosition);
    *reinterpret_cast<float*>(apSaveGameBuffer->Buffer + apSaveGameBuffer->iBufferPosition) = y;
    apSaveGameBuffer->iBufferPosition = newPosition;
}
}   // namespace ns_CombatPathingGoalPolicyAvoidThreat_SaveGame

// @f4 0x1410e4e00  game/ai/combat/CombatBehaviorAvoidThreat.cpp:765
namespace ns_CombatPathingGoalPolicyAvoidThreat_LoadGame {
struct CombatPathingGoalPolicyAvoidThreat;

struct Member8_Object
{
	char data[0x4];
};

struct Memberc_Object
{
	char data[0x8];
};

struct CombatPathingGoalPolicyAvoidThreat
{
	char pad00[0x8];
	Member8_Object k8;
	Memberc_Object kc;
    void LoadGame(unsigned __int64 auiArg1);
};

void BGSLoadGameBuffer_LoadDataEndian(unsigned __int64, void*, unsigned int, unsigned int);

void CombatPathingGoalPolicyAvoidThreat::LoadGame(unsigned __int64 apLoadGameBuffer)
{
	BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &k8, 4, 4);
	BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &kc, 4, 4);
}
}   // namespace ns_CombatPathingGoalPolicyAvoidThreat_LoadGame

// @f4 0x1410e4e60  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatBehaviorAvoidThreat_lambda_b1be00bf_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool CombatBehaviorAvoidThreat_lambda_b1be00bf_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB((char*)BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_CombatBehaviorAvoidThreat_lambda_b1be00bf_operator_call

// @f4 0x1410e4ee0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatBehaviorAvoidThreat_lambda_0b4b677e_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool CombatBehaviorAvoidThreat_lambda_0b4b677e_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatBehaviorAvoidThreat_lambda_0b4b677e_operator_call

// @f4 0x1410e4f70  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorAvoidThreat_lambda_dcbe2644_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool CombatBehaviorAvoidThreat_lambda_dcbe2644_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatBehaviorAvoidThreat_lambda_dcbe2644_operator_call

// @f4 0x1410e4f90  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorAvoidThreat_lambda_dcbe2644_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool CombatBehaviorAvoidThreat_lambda_dcbe2644_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
	return true;
}
}   // namespace ns_CombatBehaviorAvoidThreat_lambda_dcbe2644_helper_func_cdecl

// @f4 0x1410e4fe0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorAvoidThreat_lambda_58256544_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatBehaviorAvoidThreat_lambda_58256544_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_CombatBehaviorAvoidThreat_lambda_58256544_operator_call

// @f4 0x1410e5030  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorAvoidThreat_lambda_58256544_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatBehaviorAvoidThreat_lambda_58256544_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_CombatBehaviorAvoidThreat_lambda_58256544_helper_func_cdecl

// @f4 0x1410e50a0  game/ai/combat/CombatSharedPath.inl:260
namespace ns_CombatBehaviorAvoidThreat_lambda_dc72a21b_operator_call {
struct NiRefObject {
    virtual void unk00();
    virtual void unk08();

    void Release()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            unk08();
    }

    long m_uiRefCount;
};

struct LocalReference {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    NiRefObject handleRef;
};

struct Filter {
    Params* params;
};

struct __declspec(align(16)) ReferenceHolder {
    LocalReference* pointer;
};

void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(const uint32_t* handle, LocalReference** reference);
float CombatUtilities_CalculateDistanceSquared_NiPoint3(LocalReference* reference, const void* points);

static inline const void* PointsOrNull(const PathSource* source)
{
    return source->pointCount == 0 ? 0 : source->points;
}

static inline bool IsBeyondRadius(const Filter* self, LocalReference* reference)
{
    float distance = CombatUtilities_CalculateDistanceSquared_NiPoint3(reference, PointsOrNull(self->params->source));
    float radius = self->params->radius;
    return distance > radius * radius;
}

// src: PC_PDB_2019 0x1410e50a0
int CombatBehaviorAvoidThreat_lambda_dc72a21b_operator_call(Filter* self, const uint32_t* ahPartner, uint8_t* arbRemove)
{
    uint32_t isOutside = 0;
    uint32_t target = *ahPartner;
    ReferenceHolder sppartner;
    sppartner.pointer = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&target, &sppartner.pointer);

    LocalReference* reference = sppartner.pointer;
    if (!reference || IsBeyondRadius(self, reference))
        isOutside = 1;
    *arbRemove = (uint8_t)isOutside;

    if (reference)
        reference->handleRef.Release();
    return BSContainer::Continue;
}
}   // namespace ns_CombatBehaviorAvoidThreat_lambda_dc72a21b_operator_call

// @f4 0x1410e5170  game/ai/combat/CombatSharedPath.inl:260
namespace ns_CombatBehaviorAvoidThreat_lambda_dbf58dfc_operator_call {
struct LocalReference;
struct Reference;

struct NiRefObject {
    virtual void unk00();
    virtual void unk08();

    void Release()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            unk08();
    }

    long m_uiRefCount;
};

struct ReferenceCopy {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    NiRefObject handleRef;
};

struct Params {
    uint64_t field00; uint64_t field08; uint64_t field10; uint64_t field18; uint64_t field20; uint64_t field28; uint64_t field30; uint64_t field38; uint64_t field40; uint64_t field48; uint64_t field50; uint64_t field58; uint64_t field60; uint64_t field68; uint64_t field70;
    PathSource* source;
    uint64_t field80; uint64_t field88; uint64_t field90; uint64_t field98; uint64_t fieldA0; uint64_t fieldA8; uint64_t fieldB0; uint64_t fieldB8; uint64_t fieldC0;
    float radius;
};

struct Filter {
    Params* params;
};

struct __declspec(align(16)) ReferenceHolder {
    ReferenceCopy* pointer;
};
void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(const uint32_t*,LocalReference**);
float CombatUtilities_CalculateDistanceSquared_NiPoint3(LocalReference*,const void*);

static inline const void* PointsOrNull(const PathSource* source)
{
    return source->pointCount == 0 ? 0 : source->points;
}

static inline bool IsBeyondRadius(const Filter* self, ReferenceCopy* reference)
{
    float distance = CombatUtilities_CalculateDistanceSquared_NiPoint3((LocalReference*)(reference), PointsOrNull(self->params->source));
    float radius = self->params->radius;
    return distance > radius * radius;
}

// src: PC_PDB_2019 0x1410e5170
int CombatBehaviorAvoidThreat_lambda_dbf58dfc_operator_call(Filter* self, const uint32_t* ahPartner, uint8_t* arbRemove)
{
    uint32_t isOutside = 0;
    uint32_t target = *ahPartner;
    ReferenceHolder sppartner;
    sppartner.pointer = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&target, (LocalReference**)((Reference**)&sppartner.pointer));

    ReferenceCopy* reference = sppartner.pointer;
    if (!reference || IsBeyondRadius(self, reference))
        isOutside = 1;
    *arbRemove = (uint8_t)isOutside;

    if (reference)
        reference->handleRef.Release();
    return BSContainer::Continue;
}
}   // namespace ns_CombatBehaviorAvoidThreat_lambda_dbf58dfc_operator_call

// @f4 0x1410e52d0  game/ai/combat/CombatBehaviorExpression.h:63
namespace ns_CombatBehaviorExpression_operator_cast_unsigned_int_unsigned_int_CombatBehaviorContextAvoidThreat {
class CombatBehaviorThread {
public:
    struct ObjectPtr {
        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };
    static CombatBehaviorThread* Current();
    CombatBehaviorStack Stack;
    BehaviorFrames StackFrameArray;
    unsigned int uiStackPosition;
    ObjectPtr ContextPtr;
};
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
inline CombatBehaviorThread* CombatBehaviorThread::Current(){return CombatBehaviorController_pCurrentThread;}
class CombatBehaviorContextAvoidThreat {};
template<class Context, class FunctionType> class CombatBehaviorMemberFunc { public: FunctionType Function; };
template<class E> class CombatBehaviorExpression {
public:
    E Expression;
    template<class T> operator T() const;
};
template<class Context> inline Context* CurrentBehaviorContext() {
    CombatBehaviorThread::ObjectPtr c = CombatBehaviorThread::Current()->ContextPtr;
    return reinterpret_cast<Context*>(c.pThread->Stack.pBuffer + c.pThread->StackFrameArray.data()[c.uiStackIndex].offset);
}
// src: PC_PDB_2019 0x1410e52d0
template<> template<>
CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAvoidThreat, bool (CombatBehaviorContextAvoidThreat::*)() const> >::operator unsigned int() const {
    return (CurrentBehaviorContext<CombatBehaviorContextAvoidThreat>()->*Expression.Function)();
}
}   // namespace ns_CombatBehaviorExpression_operator_cast_unsigned_int_unsigned_int_CombatBehaviorContextAvoidThreat

// @f4 0x1410e5330  game/ai/combat/CombatBehaviorExpression.h:144
namespace ns_CombatBehaviorMemberFunc_operator_cast_unsigned_int_unsigned_int_CombatBehaviorContextAvoidThreat {
class CombatBehaviorThread {
public:
    struct ObjectPtr {
        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };
    static CombatBehaviorThread* Current();
    CombatBehaviorStack Stack;
    BehaviorFrames StackFrameArray;
    unsigned int uiStackPosition;
    ObjectPtr ContextPtr;
};
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
inline CombatBehaviorThread* CombatBehaviorThread::Current(){return CombatBehaviorController_pCurrentThread;}
class CombatBehaviorContextAvoidThreat {};
template<class Context, class FunctionType> class CombatBehaviorMemberFunc {
public:
    FunctionType Function;
    template<class T> operator T() const;
};
template<class Context> inline Context* CurrentBehaviorContext() {
    CombatBehaviorThread::ObjectPtr c = CombatBehaviorThread::Current()->ContextPtr;
    return reinterpret_cast<Context*>(c.pThread->Stack.pBuffer + c.pThread->StackFrameArray.data()[c.uiStackIndex].offset);
}
// src: PC_PDB_2019 0x1410e5330
template<> template<>
CombatBehaviorMemberFunc<CombatBehaviorContextAvoidThreat, bool (CombatBehaviorContextAvoidThreat::*)() const>::operator unsigned int() const {
    return (CurrentBehaviorContext<CombatBehaviorContextAvoidThreat>()->*Function)();
}
}   // namespace ns_CombatBehaviorMemberFunc_operator_cast_unsigned_int_unsigned_int_CombatBehaviorContextAvoidThreat

// @f4 0x1410e53f0  game/ai/combat/CombatBehaviorExpression.h:63
namespace ns_CombatBehaviorExpression_operator_cast_bool_bool_CombatBehaviorContextAvoidThreat {
class CombatBehaviorThread;

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatThreat;
class CombatBehaviorContextAvoidThreat
{
public:
    CombatThreat* pVtable;   // 0x00
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacity;
    union
    {
        void* heap;
        char local[N];
    };
};

// One frame of the behaviour thread: the node and the offset of its context on the byte stack.
struct CombatBehaviorStackFrame
{
    const CombatBehaviorTreeNode* pNode;   // 0x00
    uint32_t uiStackOffset;                // 0x08
};

struct CombatBehaviorStackFrameArray : BSTSmallArrayHeapAllocator<16 * sizeof(CombatBehaviorStackFrame)>, BSTArrayBase
{
    const CombatBehaviorStackFrame* GetData() const
    {
        return (capacity & 0x80000000) ? reinterpret_cast<const CombatBehaviorStackFrame*>(local) : static_cast<const CombatBehaviorStackFrame*>(heap);
    }
};


class CombatBehaviorThread
{
public:
    struct ObjectPtr
    {
        CombatBehaviorThread* pThread;   // 0x00
        uint32_t uiStackIndex;           // 0x08

        template <class T>
        T* Get() const
        {
            return reinterpret_cast<T*>(pThread->Stack.pBuffer + pThread->StackFrameArray.GetData()[uiStackIndex].uiStackOffset);
        }
    };

    // The context object of the current thread's context frame.
    template <class T>
    static T* GetCurrentContext()
    {
        CombatBehaviorThread* pCurrent = CombatBehaviorController_pCurrentThread;
        ObjectPtr kContext = pCurrent->ContextPtr;
        return kContext.Get<T>();
    }

    CombatBehaviorStack Stack;                       // 0x000
    CombatBehaviorStackFrameArray StackFrameArray;   // 0x010
    uint32_t uiStackPosition;                        // 0x120
    ObjectPtr ContextPtr;                            // 0x128
};

template <class Context, class Func>
class CombatBehaviorMemberFunc
{
public:
    bool operator()() const { return (CombatBehaviorThread::GetCurrentContext<Context>()->*pFunc)(); }

    Func pFunc;   // 0x00
};

struct OpNot
{
};

template <class Expr, class Op>
class CombatBehaviorUnaryExpression
{
public:
    Expr kExpression;   // 0x00
};

template <class E>
class CombatBehaviorExpression;

template <class Expr, class Op>
class CombatBehaviorExpression<CombatBehaviorUnaryExpression<Expr, Op> >
{
public:
    template <class T>
    operator T() const;

    CombatBehaviorUnaryExpression<Expr, Op> kExpression;   // 0x00
};

typedef CombatBehaviorMemberFunc<CombatBehaviorContextAvoidThreat, bool (CombatBehaviorContextAvoidThreat::*)()> AvoidMemberFunc;

// Negates the avoid threat context member function result.
// src: PC_PDB_2019 0x1410e53f0
template <>
template <>
CombatBehaviorExpression<CombatBehaviorUnaryExpression<AvoidMemberFunc, OpNot> >::operator bool() const
{
    return !(CombatBehaviorThread::GetCurrentContext<CombatBehaviorContextAvoidThreat>()->*kExpression.kExpression.pFunc)();
}
}   // namespace ns_CombatBehaviorExpression_operator_cast_bool_bool_CombatBehaviorContextAvoidThreat

// @f4 0x1410e54f0  game/ai/combat/CombatBehaviorExpression.h:50
namespace ns_CombatBehaviorUnaryExpression_operator_cast_bool_bool_CombatBehaviorContextAvoidThreat {
class CombatBehaviorThread;

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatThreat;
class CombatBehaviorContextAvoidThreat
{
public:
    CombatThreat* pVtable;   // 0x00
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacity;
    union
    {
        void* heap;
        char local[N];
    };
};

// One frame of the behaviour thread: the node and the offset of its context on the byte stack.
struct CombatBehaviorStackFrame
{
    const CombatBehaviorTreeNode* pNode;   // 0x00
    uint32_t uiStackOffset;                // 0x08
};

struct CombatBehaviorStackFrameArray : BSTSmallArrayHeapAllocator<16 * sizeof(CombatBehaviorStackFrame)>, BSTArrayBase
{
    const CombatBehaviorStackFrame* GetData() const
    {
        return (capacity & 0x80000000) ? reinterpret_cast<const CombatBehaviorStackFrame*>(local) : static_cast<const CombatBehaviorStackFrame*>(heap);
    }
};


class CombatBehaviorThread
{
public:
    struct ObjectPtr
    {
        CombatBehaviorThread* pThread;   // 0x00
        uint32_t uiStackIndex;           // 0x08

        template <class T>
        T* Get() const
        {
            return reinterpret_cast<T*>(pThread->Stack.pBuffer + pThread->StackFrameArray.GetData()[uiStackIndex].uiStackOffset);
        }
    };

    // The context object of the current thread's context frame.
    template <class T>
    static T* GetCurrentContext()
    {
        CombatBehaviorThread* pCurrent = CombatBehaviorController_pCurrentThread;
        ObjectPtr kContext = pCurrent->ContextPtr;
        return kContext.Get<T>();
    }

    CombatBehaviorStack Stack;                       // 0x000
    CombatBehaviorStackFrameArray StackFrameArray;   // 0x010
    uint32_t uiStackPosition;                        // 0x120
    ObjectPtr ContextPtr;                            // 0x128
};

template <class Context, class Func>
class CombatBehaviorMemberFunc
{
public:
    bool operator()() const { return (CombatBehaviorThread::GetCurrentContext<Context>()->*pFunc)(); }

    Func pFunc;   // 0x00
};

struct OpNot
{
};

template <class Expr, class Op>
class CombatBehaviorUnaryExpression
{
public:
    template <class T>
    operator T() const;

    Expr kExpression;   // 0x00
};

typedef CombatBehaviorMemberFunc<CombatBehaviorContextAvoidThreat, bool (CombatBehaviorContextAvoidThreat::*)()> AvoidMemberFunc;

// Negates the search context member function's result.
// src: PC_PDB_2019 0x1410e54f0
template <>
template <>
CombatBehaviorUnaryExpression<AvoidMemberFunc, OpNot>::operator bool() const
{
    return !(CombatBehaviorThread::GetCurrentContext<CombatBehaviorContextAvoidThreat>()->*kExpression.pFunc)();
}
}   // namespace ns_CombatBehaviorUnaryExpression_operator_cast_bool_bool_CombatBehaviorContextAvoidThreat

// @f4 0x1410e5600  game/ai/combat/CombatBehaviorTree.h:72
namespace ns_CombatBehaviorTree_AddValueNode_CombatBehaviorContextAvoidThreat {
void CombatBehaviorTree_AddValueNodeT_CombatBehaviorContextAvoidThreat(void* apThis);

void* CombatBehaviorTree_AddValueNode_CombatBehaviorContextAvoidThreat(void* apThis)
{
	CombatBehaviorTree_AddValueNodeT_CombatBehaviorContextAvoidThreat(apThis);
	return apThis;
}
}   // namespace ns_CombatBehaviorTree_AddValueNode_CombatBehaviorContextAvoidThreat

// @f4 0x1410e5620  game/ai/combat/CombatBehaviorTree.inl:86
namespace ns_CombatBehaviorTree_AddValueNodeT_CombatBehaviorContextAvoidThreat {
struct Allocator {
    uint32_t state;
};

struct Node {
    void* vtable;
    char field_08[0x20];
    void* field_28;
    void* field_30;
};

struct Owner {
    char field_00[8];
    FixedString field_08;
};

extern Allocator MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern char CombatBehaviorTreeValueNodeT_vftable_CombatBehaviorContextAvoidThreat;

void MemoryManager_UpdateInitState(Allocator* allocator, int* guard);
void* MemoryManager_Allocate(Allocator* allocator, size_t size, uint32_t alignment, bool flag);
void CombatBehaviorTreeNode_ctor(Node* node);
FixedString* BSFixedString_ctor_char(FixedString* string, const char* text);
void BSFixedString_operator_assign_2(FixedString* target, FixedString* source);
void BSFixedString_dtor(FixedString* string);
int BSsprintf_char_uint64(char* buffer, size_t size, const char* format, ...);
void CombatBehaviorTree_AddNode(void* result, const char* text, Node* node);

// Builds a node, registers the name on the owner and hands the node to the result.
void* CombatBehaviorTree_AddValueNodeT_CombatBehaviorContextAvoidThreat(void* result, const char* apName, void** arValue, Owner* apNode)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Node* memory = static_cast<Node*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x38, 0, false));
    Node* node;
    if (memory) {
        CombatBehaviorTreeNode_ctor(memory);
        memory->vtable = &CombatBehaviorTreeValueNodeT_vftable_CombatBehaviorContextAvoidThreat;
        memory->field_28 = apNode;
        memory->field_30 = *arValue;
        node = memory;
    } else {
        node = 0;
    }
    FixedString string;
    BSFixedString_operator_assign_2(&apNode->field_08, BSFixedString_ctor_char(&string, apName));
    BSFixedString_dtor(&string);
    char pname[0x104];
    BSsprintf_char_uint64(pname, 0x104, "ValueNode - %s", apName);
    CombatBehaviorTree_AddNode(result, pname, node);
    return result;
}
}   // namespace ns_CombatBehaviorTree_AddValueNodeT_CombatBehaviorContextAvoidThreat

// @f4 0x1410e5710  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorImmediateFallbackSelector {
extern float AITimer_fTimer; // the default weight

// A 0x10-byte record built in the buffer.
struct Record
{
    Record() : target(0xFFFFFFFF), weight(AITimer_fTimer), unk0C(0) {}

    uint32_t unk00;  // 0x00
    uint32_t target; // 0x04
    float    weight; // 0x08
    uint32_t unk0C;  // 0x0C
};

struct CombatBehaviorStack;

// A reference to a record by its offset in the buffer.
struct RecordRef
{
    CombatBehaviorStack* buffer; // 0x00
    uint32_t          offset; // 0x08
};

// A growable byte buffer of records.
struct CombatBehaviorStack
{
    RecordRef CombatBehaviorStack_Allocate_CombatBehaviorImmediateFallbackSelector();
    void                CombatBehaviorStack_CheckBuffer(uint32_t size); // makes room for size bytes

    uint8_t* pBuffer;  // 0x00
    uint32_t uiBufferSize;
    uint32_t uiSize;  // 0x0C
};

// Appends a default record and returns a reference to it.
RecordRef CombatBehaviorStack::CombatBehaviorStack_Allocate_CombatBehaviorImmediateFallbackSelector()
{
    uint32_t size = uiSize + sizeof(Record);
    CombatBehaviorStack_CheckBuffer(size);
    RecordRef ref;
    ref.buffer = this;
    ref.offset = uiSize;
    uiSize = size;
    new (pBuffer + ref.offset) Record();
    return ref;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorImmediateFallbackSelector

// @f4 0x1410e5780  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatNewThreatEvent {
uint64_t CombatBehaviorStack_CheckBuffer(uint64_t, uint32_t);
uint64_t CombatBehaviorEventSink_ctor_CombatNewThreatEvent(uint64_t);

uint64_t CombatBehaviorStack_Allocate_CombatNewThreatEvent(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    CombatBehaviorStack_CheckBuffer(arg1, (value1 + 8));
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = (value1 + 8);
    *reinterpret_cast<uint64_t*>(arg2) = arg1;
    *reinterpret_cast<uint32_t*>(arg2 + 0x8) = value3;
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1);
    if ((static_cast<uint64_t>(value3) + value7) == 0) {
        return arg2;
    }
    CombatBehaviorEventSink_ctor_CombatNewThreatEvent((static_cast<uint64_t>(value3) + value7) + 0x1);
    *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(value3) + value7) + 0x4) = 3;
    return arg2;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatNewThreatEvent

// @f4 0x1410e57e0  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorAvoidThreat {
struct CombatBehaviorAvoidThreat
{
    uint64_t m_target;
    uint64_t m_threat;
    uint64_t m_behavior;
    uint32_t m_minDistance;
    uint32_t m_maxDistance;
    uint32_t m_minAngle;
    uint32_t m_maxAngle;
    uint32_t m_flags;
};

static inline void initAvoidThreat(CombatBehaviorAvoidThreat* p)
{
    p->m_minDistance = 0xff7fffffU;
    p->m_maxDistance = 0xff7fffffU;
    p->m_target = 0;
    (&p->m_minAngle)[0] = 0xff7fffffU;
    p->m_maxAngle = 0xff7fffffU;
    p->m_threat = 0;
    p->m_flags = 0;
    p->m_behavior = 0;
}

struct CombatBehaviorStack
{
    uint8_t* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;

    struct ObjectPtr
    {
        CombatBehaviorStack* pStack;
        uint32_t uiIndex;
    };

    ObjectPtr Allocate();
};

extern "C" void CombatBehaviorStack_CheckBuffer(CombatBehaviorStack*, uint32_t);

CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate()
{
    uint32_t newSize = uiSize + 0x30;
    CombatBehaviorStack_CheckBuffer(this, newSize);
    uint32_t index = uiSize;
    ObjectPtr result;
    result.pStack = this;
    result.uiIndex = index;
    uiSize = newSize;
    CombatBehaviorAvoidThreat* p = (CombatBehaviorAvoidThreat*)(pBuffer + index);
    if (p)
    {
        initAvoidThreat(p);
    }
    return result;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorAvoidThreat

// @f4 0x1410e5860  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorAvoidThreatCover {
// CombatBehaviorStack_Allocate_CombatBehaviorAvoidThreatCover: appends a new 24-byte record to a byte buffer: makes room for it (CombatBehaviorStack_CheckBuffer), builds it in place
// (two null pointers and two floats at the lowest finite value) and returns a handle of the buffer and the record's
// offset. The buffer, the record and the handle are private stand-ins in own words; the record's fields are named by
// their offsets.

struct Record
{
    Record() : unknown00(0), unknown08(0), unknown10(-FLT_MAX), unknown14(-FLT_MAX) {}

    void* unknown00;
    void* unknown08;
    float unknown10;
    float unknown14;
};

struct CombatBehaviorStack;

struct RecordHandle
{
    CombatBehaviorStack* buffer;
    uint32_t offset;
};

struct CombatBehaviorStack
{
    RecordHandle CombatBehaviorStack_Allocate_CombatBehaviorAvoidThreatCover();
    void CombatBehaviorStack_CheckBuffer(uint32_t size);   // makes room for the given size

    uint8_t* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;
};

RecordHandle CombatBehaviorStack::CombatBehaviorStack_Allocate_CombatBehaviorAvoidThreatCover()
{
    uint32_t newSize = uiSize + sizeof(Record);
    CombatBehaviorStack_CheckBuffer(newSize);
    RecordHandle handle = { this, uiSize };
    uiSize = newSize;
    new (pBuffer + handle.offset) Record;
    return handle;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorAvoidThreatCover

// @f4 0x1410e58c0  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorContextAvoidThreat {
uint64_t BSTSingletonImplicit_QInstance_CombatBehaviorContextAvoidThreat();
uint64_t CombatBehaviorStack_CheckBuffer(uint64_t, uint32_t);
uint64_t CombatStaticBlackboard_ctor_CombatBehaviorContextAvoidThreat(uint64_t);

uint64_t CombatBehaviorStack_Allocate_CombatBehaviorContextAvoidThreat(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = BSTSingletonImplicit_QInstance_CombatBehaviorContextAvoidThreat();
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(callResult1 + 0x18);
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    CombatBehaviorStack_CheckBuffer(arg1, (((((value2 + 3) & 0xfffffffcu) + 8) & 0xfffffffcu) + value3));
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = (((((value2 + 3) & 0xfffffffcu) + 8) & 0xfffffffcu) + value3);
    *reinterpret_cast<uint64_t*>(arg2) = arg1;
    *reinterpret_cast<uint32_t*>(arg2 + 0x8) = value5;
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(arg1);
    if ((static_cast<uint64_t>(value5) + value9) == 0) {
        return arg2;
    }
    CombatStaticBlackboard_ctor_CombatBehaviorContextAvoidThreat((static_cast<uint64_t>(value5) + value9));
    *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(value5) + value9)) = 0;
    return arg2;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorContextAvoidThreat

// @f4 0x1410e5930  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorDodgeThreat {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    template <class T>
    ObjectPtr Allocate();

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::SetFailed(bool)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_SetFailed(bool failed);
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Descend_uint(uint32_t child);
    // CombatBehaviorThread::Ascend(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Ascend();

    // The running node's object.  src: reasoned
    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }

    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    uint32_t objectOffset;  // src: reasoned (where the running node's object starts)
};

// The behavior thread this game thread is running.  src: reasoned (thread-local)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// A time in the combat code; it starts as never.  src: reasoned
struct CombatTime {
    CombatTime() : time(-FLT_MAX) {}

    float time;
};

// A pointer that starts empty.  src: reasoned
struct CombatPointer {
    CombatPointer() : object(0) {}

    void* object;
};

// A behavior that dodges a threat.  src: RTTI (name); layout src: reasoned
class CombatBehaviorDodgeThreat {
public:
    CombatBehaviorDodgeThreat() : time1(-FLT_MAX), time2(-FLT_MAX), time3(-FLT_MAX), time4(-FLT_MAX) {}

    // CombatBehaviorDodgeThreat::Enter(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorDodgeThreat_Enter();
    void Enter() { CombatBehaviorDodgeThreat_Enter(); }

    CombatPointer first;
    CombatPointer second;
    CombatPointer third;
    float time1;
    float time2;
    float time3;
    float time4;
};

// Makes room for a CombatBehaviorDodgeThreat on top of the stack (rounded up to 4 bytes), constructs it there and returns where it is.
// src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorDodgeThreat>()
{
    uint32_t newSize = size + ((sizeof(CombatBehaviorDodgeThreat) + 3) & ~3u);
    CombatBehaviorStack_CheckBuffer(newSize);
    ObjectPtr object = { this, size };
    size = newSize;
    new (buffer + object.offset) CombatBehaviorDodgeThreat;
    return object;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorDodgeThreat

// @f4 0x1410e59b0  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorEvadeThreat {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    template <class T>
    ObjectPtr Allocate();

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::SetFailed(bool)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_SetFailed(bool failed);
    // CombatBehaviorThread::Ascend(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Ascend();

    // The running node's object.  src: reasoned
    template <class T>
    T* GetObject() { return (stack.buffer + objectOffset); }

    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    uint32_t objectOffset;  // src: reasoned (where the running node's object starts)
};

// The behavior thread this game thread is running.  src: reasoned (thread-local)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// A behavior that evades a threat.  src: RTTI (name); layout src: reasoned (0x18 bytes, cleared)
class CombatPath;
class BSPathingRequest;
class CombatAimController;
class CombatBehaviorEvadeThreat {
public:
    CombatBehaviorEvadeThreat() : first(0), second(0), third(0) {}

    // CombatBehaviorEvadeThreat::Enter(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorEvadeThreat_Enter();
    void Enter() { CombatBehaviorEvadeThreat_Enter(); }

    CombatPath* first;  // src: reasoned (three values, cleared)
    BSPathingRequest* second;
    CombatAimController* third;
};

// Makes room for a CombatBehaviorEvadeThreat on top of the stack (rounded up to 4 bytes), constructs it there and returns where it is.
// src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorEvadeThreat>()
{
    uint32_t newSize = size + ((sizeof(CombatBehaviorEvadeThreat) + 3) & ~3u);
    CombatBehaviorStack_CheckBuffer(newSize);
    ObjectPtr object = { this, size };
    size = newSize;
    new (buffer + object.offset) CombatBehaviorEvadeThreat;
    return object;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorEvadeThreat

// @f4 0x1410e5a10  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorResetResource {
struct BufferRef;

struct CombatBehaviorStack
{
    void CombatBehaviorStack_CheckBuffer(uint32_t a_size);
    BufferRef CombatBehaviorStack_Allocate_CombatBehaviorResetResource();

    char* pBuffer;          // 00
    uint32_t uiBufferSize;   // 08
    uint32_t uiSize;       // 0C
};

struct BufferRef
{
    BufferRef(CombatBehaviorStack* a_buffer, uint32_t a_offset) : buffer(a_buffer), offset(a_offset) {}

    CombatBehaviorStack* buffer;  // 00
    uint32_t offset;           // 08
};

BufferRef CombatBehaviorStack::CombatBehaviorStack_Allocate_CombatBehaviorResetResource()
{
    const uint32_t newSize = uiSize + 8;
    CombatBehaviorStack_CheckBuffer(newSize);
    const uint32_t offset = uiSize;
    BufferRef result(this, offset);
    uiSize = newSize;
    new (pBuffer + offset) void*(0);
    return result;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorResetResource

// @f4 0x1410e5a60  game/ai/combat/CombatBehaviorStack.inl:86
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorResetResource_BSFixedString {
struct CombatBehaviorStack;
struct Arg1;
struct Blob2;

struct Arg1;

struct CombatBehaviorStack
{
	Arg1 CombatBehaviorStack_Allocate_CombatBehaviorResetResource_BSFixedString(unsigned __int64 auiArg2);
	unsigned __int64 pBuffer;
	char pad08[0x4];
	unsigned int uiSize;
};

struct Arg1
{
	Arg1(CombatBehaviorStack* apStack, unsigned int auiOffset) : p0(apStack), u8(auiOffset) {}
	CombatBehaviorStack* p0;
	unsigned int u8;
};

void CombatBehaviorStack_CheckBuffer(CombatBehaviorStack*, unsigned int);
void CombatBehaviorResetResource_ctor(Blob2*, unsigned __int64);

Arg1 CombatBehaviorStack::CombatBehaviorStack_Allocate_CombatBehaviorResetResource_BSFixedString(unsigned __int64 arData1)
{
	unsigned int v0 = this->uiSize + 8;
	CombatBehaviorStack_CheckBuffer(this, v0);
	unsigned int v1 = this->uiSize;
	Arg1 kResult(this, v1);
	this->uiSize = (unsigned int)v0;
	Blob2* v2 = (Blob2*)(this->pBuffer + (unsigned __int64)v1);
	if (v2)
	{
	CombatBehaviorResetResource_ctor(v2, arData1);
	}
	return kResult;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorResetResource_BSFixedString

// @f4 0x1410e5ad0  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_dbf58dfc {
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long references;
  void release() {
    if ((_InterlockedDecrement(&references) & 0x3ff) == 0)
      DeleteThis();
  }
};

struct Actor {
  char form[0x20];
  BSHandleRefObject handleRef;
};

extern bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(unsigned &handle, Actor *&reference);

struct HandleList;
struct HandleIterator {
  unsigned *entry;
  HandleIterator(HandleList &list, unsigned index);
  HandleIterator(const HandleIterator &other) : entry(other.entry) {}
  ~HandleIterator() {}
  HandleIterator &operator=(const HandleIterator &rhs) {
    if (this != &rhs)
      entry = rhs.entry;
    return *this;
  }
  bool operator!=(const HandleIterator &other) const {
    return entry != other.entry;
  }
};

struct HandleList {
  BSTArrayHeapAllocator storage;
  unsigned *entries() const { return static_cast<unsigned *>(storage.data); }
  BSTArrayBase count;
};

inline HandleIterator::HandleIterator(HandleList &list, unsigned index) {
  entry = !list.count.size ? 0 : list.entries() + index;
}

enum VisitAction { Stop, Continue };

struct SearchRegion {
  char bounds[0x90];
  BSTArrayHeapAllocator points;
  BSTArrayBase pointCount;
  LocationPoint *begin() const {
    return !pointCount.size ? 0 : static_cast<LocationPoint *>(points.data);
  }
};
template <unsigned RequestSize> struct ProximityQuery {
  char request[RequestSize];
  SearchRegion *region;
  char settings[0x48];
  float radius;
};
extern float CombatUtilities_CalculateDistanceSquared_NiPoint3(Actor *, LocationPoint *);
// A lookup retains the actor until the visitor releases the reference.
struct ResolvedActor {
  Actor *retained;
  Actor *actor;
  explicit ResolvedActor(unsigned handle) : retained(0) {
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(handle, retained);
    actor = retained;
  }
  Actor *get() const { return actor; }
};
template <unsigned RequestSize> struct ProximityVisitor {
  ProximityQuery<RequestSize> *query;
  bool outside(Actor *actor) const {
    float distanceSquared = CombatUtilities_CalculateDistanceSquared_NiPoint3(actor, query->region->begin());
    return distanceSquared > query->radius * query->radius;
  }
  VisitAction operator()(unsigned entry, bool &remove) const {
    ResolvedActor owner(entry);
    Actor *actor = owner.get();
    remove = !actor || outside(actor);
    if (actor)
      actor->handleRef.release();
    return Continue;
  }
};
// src: actor handle lookup, squared-distance test and array removal.
void BSTArray_ConditionalRemove_lambda_dbf58dfc(HandleList &list, const ProximityVisitor<0x78> &aFunctor,
                   bool abRemoveFast) {
  VisitAction action = Continue;
  HandleIterator curr(list, 0u);
  while (curr != HandleIterator(list, list.count.size) && action == Continue) {
    bool remove;
    action = aFunctor(*curr.entry, remove);
    if (remove) {
      if (abRemoveFast) {
        unsigned index = static_cast<unsigned>(curr.entry - list.entries());
        unsigned remaining = list.count.size - index - 1;
        unsigned moved = remaining < 1u ? remaining : 1u;
        unsigned source = list.count.size - moved;
        list.count.MoveItems(list.entries(), index, source, moved,
                             sizeof(unsigned));
        --list.count.size;
        curr = HandleIterator(list, index);
      } else {
        unsigned index = static_cast<unsigned>(curr.entry - list.entries());
        if (list.count.size == 1) {
          if (list.entries())
            list.count.size = 0;
        } else {
          unsigned remaining = list.count.size - index - 1;
          list.count.MoveItems(list.entries(), index, index + 1, remaining,
                               sizeof(unsigned));
          --list.count.size;
        }
        curr = HandleIterator(list, index);
      }
    } else {
      ++curr.entry;
    }
  }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_dbf58dfc

// @f4 0x1410e5ce0  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_dc72a21b {
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long references;
  void release() {
    if ((_InterlockedDecrement(&references) & 0x3ff) == 0)
      DeleteThis();
  }
};

struct Actor {
  char form[0x20];
  BSHandleRefObject handleRef;
};

extern bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(unsigned &handle, Actor *&reference);

struct HandleList;
struct HandleIterator {
  unsigned *entry;
  HandleIterator(HandleList &list, unsigned index);
  HandleIterator(const HandleIterator &other) : entry(other.entry) {}
  ~HandleIterator() {}
  HandleIterator &operator=(const HandleIterator &rhs) {
    if (this != &rhs)
      entry = rhs.entry;
    return *this;
  }
  bool operator!=(const HandleIterator &other) const {
    return entry != other.entry;
  }
};

struct HandleList {
  BSTArrayHeapAllocator storage;
  unsigned *entries() const { return static_cast<unsigned *>(storage.data); }
  BSTArrayBase count;
};

inline HandleIterator::HandleIterator(HandleList &list, unsigned index) {
  entry = !list.count.size ? 0 : list.entries() + index;
}

enum VisitAction { Stop, Continue };

struct SearchRegion {
  char bounds[0x90];
  BSTArrayHeapAllocator points;
  BSTArrayBase pointCount;
  LocationPoint *begin() const {
    return !pointCount.size ? 0 : static_cast<LocationPoint *>(points.data);
  }
};
template <unsigned RequestSize> struct ProximityQuery {
  char request[RequestSize];
  SearchRegion *region;
  char settings[0x48];
  float radius;
};
extern float CombatUtilities_CalculateDistanceSquared_NiPoint3(Actor *, LocationPoint *);
// A lookup retains the actor until the visitor releases the reference.
struct ResolvedActor {
  Actor *retained;
  Actor *actor;
  explicit ResolvedActor(unsigned handle) : retained(0) {
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(handle, retained);
    actor = retained;
  }
  Actor *get() const { return actor; }
};
template <unsigned RequestSize> struct ProximityVisitor {
  ProximityQuery<RequestSize> *query;
  bool outside(Actor *actor) const {
    float distanceSquared = CombatUtilities_CalculateDistanceSquared_NiPoint3(actor, query->region->begin());
    return distanceSquared > query->radius * query->radius;
  }
  VisitAction operator()(unsigned entry, bool &remove) const {
    ResolvedActor owner(entry);
    Actor *actor = owner.get();
    remove = !actor || outside(actor);
    if (actor)
      actor->handleRef.release();
    return Continue;
  }
};
// src: actor handle lookup, squared-distance test and array removal.
void BSTArray_ConditionalRemove_lambda_dc72a21b(HandleList &list, const ProximityVisitor<0x40> &aFunctor,
                   bool abRemoveFast) {
  VisitAction action = Continue;
  HandleIterator curr(list, 0u);
  while (curr != HandleIterator(list, list.count.size) && action == Continue) {
    bool remove;
    action = aFunctor(*curr.entry, remove);
    if (remove) {
      if (abRemoveFast) {
        unsigned index = static_cast<unsigned>(curr.entry - list.entries());
        unsigned remaining = list.count.size - index - 1;
        unsigned moved = remaining < 1u ? remaining : 1u;
        unsigned source = list.count.size - moved;
        list.count.MoveItems(list.entries(), index, source, moved,
                             sizeof(unsigned));
        --list.count.size;
        curr = HandleIterator(list, index);
      } else {
        unsigned index = static_cast<unsigned>(curr.entry - list.entries());
        if (list.count.size == 1) {
          if (list.entries())
            list.count.size = 0;
        } else {
          unsigned remaining = list.count.size - index - 1;
          list.count.MoveItems(list.entries(), index, index + 1, remaining,
                               sizeof(unsigned));
          --list.count.size;
        }
        curr = HandleIterator(list, index);
      }
    } else {
      ++curr.entry;
    }
  }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_dc72a21b

// @f4 0x1410e60f0  game/ai/combat/CombatPathUtilities.inl:69
namespace ns_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyAvoidThreat {
// Factory: picks one of four object kinds from a type test and two flag bits,
// allocates it on the default heap, constructs it and runs its setup virtual.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct CombatPath;

struct Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyAvoidThreat
{
	uint64_t bits;
};

struct MadeVtbl_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyAvoidThreat
{
	void* slots[21];
	void (*Setup)(CombatPath* self, Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyAvoidThreat flags); // 0xA8
};

struct CombatPath
{
	MadeVtbl_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyAvoidThreat* vtbl;
};


bool CombatPathUtilities_CheckUseCoveredPath(Actor* source, Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyAvoidThreat flags);
bool CombatPathUtilities_CheckUseSharedPath(Actor* source, Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyAvoidThreat flags);
bool TESObjectREFR_IsCellAttached(Actor* source);
CombatPath* CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat(void* memory, Actor* source, void* target, void* extra, Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyAvoidThreat flags);
CombatPath* CombatPathT_ctor_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat(void* memory, Actor* source, void* target, void* extra, Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyAvoidThreat flags);
CombatPath* CombatPathT_ctor_CombatBehaviorAvoidThreat(void* memory, Actor* source, void* target, void* extra, Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyAvoidThreat flags);
CombatPath* CombatPathT_ctor_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat(void* memory, Actor* source, void* target, void* extra, Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyAvoidThreat flags);

static void* HeapAllocate(unsigned int size)
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

CombatPath* CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyAvoidThreat(Actor* apActor, void* arRequest, void* arDestination, Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyAvoidThreat aParameters)
{
	CombatPath* made;
	if (CombatPathUtilities_CheckUseCoveredPath(apActor, aParameters))
	{
		if (CombatPathUtilities_CheckUseSharedPath(apActor, aParameters))
		{
			void* memory = HeapAllocate(0x100);
			made = memory ? CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat(memory, apActor, arRequest, arDestination, aParameters) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0xA8);
			made = memory ? CombatPathT_ctor_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat(memory, apActor, arRequest, arDestination, aParameters) : 0;
		}
	}
	else
	{
		if (CombatPathUtilities_CheckUseSharedPath(apActor, aParameters))
		{
			void* memory = HeapAllocate(0xC8);
			made = memory ? CombatPathT_ctor_CombatBehaviorAvoidThreat(memory, apActor, arRequest, arDestination, aParameters) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0x70);
			made = memory ? CombatPathT_ctor_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat(memory, apActor, arRequest, arDestination, aParameters) : 0;
		}
	}
	made->vtbl->Setup(made, aParameters);
	return made;
}
}   // namespace ns_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410e62d0  game/ai/combat/CombatBehaviorTree.inl:178
namespace ns_CombatBehaviorTree_CreateConditionalNode_CombatBehaviorContextAvoidThreat {
// Heap that node allocations come from, and its initialisation flag.
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern char CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorContextAvoidThreat;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint32_t size, uint32_t alignment, bool clear);
void CombatBehaviorTreeNode_ctor(void* node);

// Node with a vtable, a 64-bit value and a flag byte, 0x38 bytes.
struct TreeNode {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    uint64_t value;
    bool flag;
};

static inline void* AllocateFromHeap(uint32_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

// Allocates a node, constructs its base, and stores the flag and a copy of the source value.
TreeNode* CombatBehaviorTree_CreateConditionalNode_CombatBehaviorContextAvoidThreat(const uint64_t* arCondition, bool abFail)
{
    TreeNode* node = static_cast<TreeNode*>(AllocateFromHeap(0x38));
    if (node != 0) {
        CombatBehaviorTreeNode_ctor(node);
        node->vtable = &CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorContextAvoidThreat;
        node->value = *arCondition;
        node->flag = abFail;
        return node;
    }
    return 0;
}
}   // namespace ns_CombatBehaviorTree_CreateConditionalNode_CombatBehaviorContextAvoidThreat

// @f4 0x1410e6360  game/ai/combat/CombatBehaviorTree.inl:186
namespace ns_CombatBehaviorTree_CreateContext_CombatBehaviorContextAvoidThreat {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI

// src: RTTI
class CombatBehaviorContextAvoidThreat;

// src: RTTI
template <class Context>
class CombatBehaviorTreeCreateContextNode : public CombatBehaviorTreeNode {
public:
    virtual ~CombatBehaviorTreeCreateContextNode();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node that creates the combat context)
template <class Context>
CombatBehaviorTreeNode* CombatBehaviorTreeCreateContextNode<Context>::Create()
{
    return new CombatBehaviorTreeCreateContextNode<Context>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeCreateContextNode<CombatBehaviorContextAvoidThreat>::Create();
}   // namespace ns_CombatBehaviorTree_CreateContext_CombatBehaviorContextAvoidThreat

// @f4 0x1410e6470  game/ai/combat/CombatPathUtilities.h:59
namespace ns_CombatPathUtilities_CreateGenericPath_CombatPathingGoalPolicyAvoidThreat_CombatPathingSearchPolicyStandard {
struct CombatPathingRequest {
    virtual void Destroy(uint32_t flags);
    uint32_t uiRefCount;
};

class CombatNavmeshSearch;

class CombatPathingRequest;

struct Request {
    CombatPathingRequest* handle;
    CombatPathingGoalPolicyAvoidThreat key;
    CombatPathingSearchPolicyStandard value;
};

struct Actor {
    void* CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyAvoidThreat(Request* req, void** scratch);
    void* CombatPathUtilities_CreateGenericPath_CombatPathingGoalPolicyAvoidThreat(CombatPathingGoalPolicyAvoidThreat* key, CombatPathingSearchPolicyStandard* value);
};

void* Actor::CombatPathUtilities_CreateGenericPath_CombatPathingGoalPolicyAvoidThreat(CombatPathingGoalPolicyAvoidThreat* key, CombatPathingSearchPolicyStandard* arSearchPolicy)
{
    void* scratch;
    Request req;
    req.handle = 0;
    req.key = *key;
    req.value = *arSearchPolicy;
    void* result = CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyAvoidThreat(&req, &scratch);
    if (req.handle) {
        if (_InterlockedDecrement((long*)&req.handle->uiRefCount) == 0)
            req.handle->Destroy(1);
    }
    return result;
}
}   // namespace ns_CombatPathUtilities_CreateGenericPath_CombatPathingGoalPolicyAvoidThreat_CombatPathingSearchPolicyStandard

// @f4 0x1410e64e0  game/ai/combat/CombatPathUtilities.inl:19
namespace ns_CombatPathUtilities_CreateGenericPath_CombatPathingGoalPolicyAvoidThreat_CombatPathDestinationNone {
// src: RTTI
// src: RTTI
class CombatPath;


// src: RTTI
class CombatPathingRequest;


// src: PC_PDB_2019 CombatFlagsT<__int64>
template <class T>
class CombatFlagsT {
public:
    T Flags;
};

// Reference-counted object owned by a path request.
struct CombatPathingRequest {
    virtual void Destroy(int aFlags);
    long uiRefCount;
};

// Intrusive pointer to a reference-counted object.
struct Object {
    CombatPathingRequest* pObject;

    Object() : pObject(0) {}
    ~Object()
    {
        if (pObject && _InterlockedDecrement(&pObject->uiRefCount) == 0)
            pObject->Destroy(1);
    }
};

// src: PC_PDB_2019 CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>
template <class G, class S>
class CombatPathRequestGeneric {
public:
    Object spRequest;
    G GoalData;
    S SearchData;

    CombatPathRequestGeneric(const G& arGoal, const S& arSearch)
        : GoalData(arGoal), SearchData(arSearch) {}
};

// src: PC_PDB_2019 CombatPathUtilities
class CombatPathUtilities {
public:
    template <class G, class S, class D>
    static CombatPath* CreateGenericPath(Actor* apActor, const G& arGoalPolicy, const S& arSearchPolicy,
                                         const D& arDestination, CombatFlagsT<__int64> aParameters);

protected:
    // src: PC_PDB_2019 0x1410e60f0
    template <class R, class D>
    static CombatPath* CreateCombatPath(Actor* apActor, const R& arRequest, const D& arDestination,
                                        CombatFlagsT<__int64> aParameters) throw();
};

// src: PC_PDB_2019 0x1410e64e0
template <>
CombatPath* CombatPathUtilities::CreateGenericPath<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard,
                                                  CombatPathDestinationNone>(
    Actor* apActor, const CombatPathingGoalPolicyAvoidThreat& arGoalPolicy,
    const CombatPathingSearchPolicyStandard& arSearchPolicy, const CombatPathDestinationNone& arDestination,
    CombatFlagsT<__int64> aParameters)
{
    CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard> request(
        arGoalPolicy, arSearchPolicy);
    return CreateCombatPath(apActor, request, arDestination, aParameters);
}
}   // namespace ns_CombatPathUtilities_CreateGenericPath_CombatPathingGoalPolicyAvoidThreat_CombatPathDestinationNone

// @f4 0x1410e6560  game/ai/combat/CombatBehaviorTree.inl:100
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorImmediateFallbackSelector {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

// src: RTTI
class NextChildSelector;
// src: RTTI
template <class Selector>
class CombatBehaviorImmediateFallbackSelector;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorImmediateFallbackSelector<NextChildSelector> >::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorImmediateFallbackSelector

// @f4 0x1410e65d0  game/ai/combat/CombatBehaviorTree.inl:100
namespace ns_CombatBehaviorTree_CreateObject_CombatNewThreatEvent {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

// src: RTTI
class CombatNewThreatEvent;
// src: RTTI
template <class Selector>
class CombatBehaviorWaitForEvent;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorWaitForEvent<CombatNewThreatEvent> >::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatNewThreatEvent

// @f4 0x1410e6640  game/ai/combat/CombatBehaviorTree.inl:100
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorAvoidThreat {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorAvoidThreat;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorAvoidThreat>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorAvoidThreat

// @f4 0x1410e66b0  game/ai/combat/CombatBehaviorTree.inl:100
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorAvoidThreatCover {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorAvoidThreatCover;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorAvoidThreatCover>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorAvoidThreatCover

// @f4 0x1410e6720  game/ai/combat/CombatBehaviorTree.inl:100
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorDodgeThreat {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorDodgeThreat;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorDodgeThreat>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorDodgeThreat

// @f4 0x1410e6790  game/ai/combat/CombatBehaviorTree.inl:100
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorEvadeThreat {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorEvadeThreat;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorEvadeThreat>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorEvadeThreat

// @f4 0x1410e6800  game/ai/combat/CombatBehaviorTree.inl:109
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorResetResource {
// CombatBehaviorTreeNode: the base of every node in a combat behavior tree.  // src: PDB 1.10.155
struct CombatBehaviorTreeNode
{
    const void *pvfTable;                    // 0x00
    unsigned __int8 padName[0x8];           // 0x08  BSFixedString Name
    CombatBehaviorTreeNode *pParent;        // 0x10
    CombatBehaviorTreeNode **pChildArray;    // 0x18
    unsigned int uiChildCount;              // 0x20
};

// A node carrying one data member beyond the base node.  // src: PDB 1.10.155
template <class DataT>
struct CombatBehaviorTreeNodeObject1 : CombatBehaviorTreeNode
{
    DataT Data1; // 0x28
};

// CombatBehaviorTree: builds and owns the nodes of a combat behavior tree.  // src: PDB 1.10.155
namespace CombatBehaviorTree
{
    CombatBehaviorTreeNodeObject1<BSFixedString> *CreateObject(const BSFixedString *arData1);
}

// The reset-resource node this factory builds.  // src: PDB 1.10.155
typedef CombatBehaviorTreeNodeObject1<BSFixedString> CombatBehaviorResetResource;

// The node buffer shared by the behavior tree, guarded by the init fence next to it.
extern "C" unsigned char MemoryManager_Instance_cbuffer[]; // combat behavior tree node buffer
extern "C" unsigned MemoryManager_Instance_uiinitFence;        // init fence: 2 when the buffer exists
// Vtable of CombatBehaviorTreeNodeObject1<CombatBehaviorResetResource, BSFixedString>.
extern "C" const void *CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorResetResource[];   // src: PDB 1.10.155

// MemoryManager::UpdateInitState, MemoryManager::Allocate.  // src: PDB 1.10.155
void MemoryManager_UpdateInitState(void *apBuffer, unsigned *apInitFence);
void *MemoryManager_Allocate(void *apBuffer, unsigned int aSize, unsigned int aAlign, bool aZero);
// CombatBehaviorTreeNode::CombatBehaviorTreeNode.  // src: PDB 1.10.155
void CombatBehaviorTreeNode_ctor(CombatBehaviorTreeNode *pThis);
// BSFixedString::BSFixedString.  // src: PDB 1.10.155
void BSFixedString_ctor_2(BSFixedString *pThis, const BSFixedString *arRhs);

// Builds one reset-resource node from the supplied string data.
CombatBehaviorResetResource *CombatBehaviorTree::CreateObject(const BSFixedString *arData1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    CombatBehaviorResetResource *node =
        (CombatBehaviorResetResource *)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x30u, 0u, false);
    if (node != nullptr)
    {
        CombatBehaviorTreeNode_ctor(node);
        node->pvfTable = CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorResetResource;
        BSFixedString_ctor_2(&node->Data1, arData1);
        return node;
    }
    return node;
}
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorResetResource

// @f4 0x1410e6890  game/ai/combat/CombatBehaviorStack.inl:138
namespace ns_CombatBehaviorStack_Deallocate_CombatNewThreatEvent {
void CombatBehaviorWaitForEvent_CombatNewThreatEvent_scalar_deleting_dtor(void* item, void* replacement);

// A stack of 8-byte items kept in a byte buffer.
struct CombatBehaviorStack {
    void CombatBehaviorStack_Deallocate_CombatNewThreatEvent();

    char* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;
};

// Pops the top item: releases it, then drops its 8 bytes.
void CombatBehaviorStack::CombatBehaviorStack_Deallocate_CombatNewThreatEvent()
{
    CombatBehaviorWaitForEvent_CombatNewThreatEvent_scalar_deleting_dtor(pBuffer + (uiSize - 8), 0);
    uiSize -= 8;
}
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatNewThreatEvent

// @f4 0x1410e68c0  game/ai/combat/CombatBehaviorStack.inl:138
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorAvoidThreat {
struct Object2;
struct NiRefObject;
struct BSPathingRequest;
struct Object5;


struct Object2
{
    Object5* m0; // +0x0
    BSPathingRequest* m8; // +0x8
    NiRefObject* m10; // +0x10
};

struct NiRefObject
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct BSPathingRequest
{
    virtual void vf0(int);
    int m8; // +0x8
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

void CombatBehaviorStack_Deallocate_CombatBehaviorAvoidThreat(CombatBehaviorStack* apArg1)
{
    Object2* sub = (Object2*)(apArg1->pBuffer + ((unsigned __int64)(unsigned int)(apArg1->uiSize - 0x30)));
    if (sub->m10 != 0)
    {
        NiRefObject* value2 = sub->m10;
        long count0 = _InterlockedDecrement((long*)&sub->m10->m8);
        if (count0 == 0)
        {
            value2->vf1();
        }
    }
    if (sub->m8 != 0)
    {
        BSPathingRequest* value3 = sub->m8;
        if (_InterlockedDecrement((long*)&sub->m8->m8) == 0)
        {
            value3->vf0(1);
        }
    }
    if (sub->m0 != 0)
    {
        Object5* value4 = sub->m0;
        if (_InterlockedDecrement((long*)&sub->m0->m8) == 0)
        {
            value4->vf1();
        }
    }
    apArg1->uiSize += -0x30;
}
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorAvoidThreat

// @f4 0x1410e6940  game/ai/combat/CombatBehaviorStack.inl:138
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorAvoidThreatCover {
class NiRefObject {
public:
    virtual void vfunc00();
    virtual void Destroy();
    long m_uiRefCount;
};

class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
    long uiRefCount;
};

struct Entry {
    NiRefObject* node;
    BSPathingRequest* handle;
    void* extra;
};

struct CombatBehaviorStack {
    char* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;
    void Deallocate();
};

void CombatBehaviorStack::Deallocate()
{
    uint32_t offset = uiSize - sizeof(Entry);
    Entry* entry = (Entry*)(pBuffer + offset);
    BSPathingRequest* handle = entry->handle;
    if (handle) {
        uint32_t newRefCount = _InterlockedDecrement(&handle->uiRefCount);
        if (newRefCount == 0)
            delete handle;
    }
    NiRefObject* node = entry->node;
    if (node) {
        uint32_t newRefCount = _InterlockedDecrement(&node->m_uiRefCount);
        if (newRefCount == 0)
            node->Destroy();
    }
    uiSize -= sizeof(Entry);
}
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorAvoidThreatCover

// @f4 0x1410e69a0  game/ai/combat/CombatBehaviorStack.inl:138
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorContextAvoidThreat {
struct CombatBehaviorStack
{
    uint8_t* pBuffer;
    uint8_t unknown008[4];
    uint32_t uiSize;
    void Deallocate();
};

struct AllocState
{
    uint8_t unknown000[0x18];
    uint32_t alignment;
};

AllocState* BSTSingletonImplicit_QInstance_CombatBehaviorContextAvoidThreat();

void CombatBehaviorContextAvoidThreat_dtor(uint8_t* destination);

void CombatBehaviorStack::Deallocate()
{
    AllocState* state = BSTSingletonImplicit_QInstance_CombatBehaviorContextAvoidThreat();
    uint32_t size = uiSize;
    uint32_t blockSize = ((state->alignment + 3) & 0xfffffffc) + 8;
    uint8_t* destination = pBuffer + (size - blockSize);
    CombatBehaviorContextAvoidThreat_dtor(destination);
    uiSize -= (blockSize + 3) & 0xfffffffc;
}
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorContextAvoidThreat

// @f4 0x1410e69e0  game/ai/combat/CombatBehaviorStack.inl:138
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorDodgeThreat {
struct Object2;
struct NiRefObject;
struct BSPathingRequest;
struct Object5;


struct Object2
{
    Object5* m0; // +0x0
    BSPathingRequest* m8; // +0x8
    NiRefObject* m10; // +0x10
};

struct NiRefObject
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct BSPathingRequest
{
    virtual void vf0(int);
    int m8; // +0x8
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

void CombatBehaviorStack_Deallocate_CombatBehaviorDodgeThreat(CombatBehaviorStack* apArg1)
{
    Object2* sub = (Object2*)(apArg1->pBuffer + ((unsigned __int64)(unsigned int)(apArg1->uiSize - 0x28)));
    if (sub->m10 != 0)
    {
        NiRefObject* value2 = sub->m10;
        long count0 = _InterlockedDecrement((long*)&sub->m10->m8);
        if (count0 == 0)
        {
            value2->vf1();
        }
    }
    if (sub->m8 != 0)
    {
        BSPathingRequest* value3 = sub->m8;
        if (_InterlockedDecrement((long*)&sub->m8->m8) == 0)
        {
            value3->vf0(1);
        }
    }
    if (sub->m0 != 0)
    {
        Object5* value4 = sub->m0;
        if (_InterlockedDecrement((long*)&sub->m0->m8) == 0)
        {
            value4->vf1();
        }
    }
    apArg1->uiSize += -0x28;
}
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorDodgeThreat

// @f4 0x1410e6a60  game/ai/combat/CombatBehaviorStack.inl:138
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorEvadeThreat {
struct Object2;
struct NiRefObject;
struct BSPathingRequest;
struct Object5;


struct Object2
{
    Object5* m0; // +0x0
    BSPathingRequest* m8; // +0x8
    NiRefObject* m10; // +0x10
};

struct NiRefObject
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct BSPathingRequest
{
    virtual void vf0(int);
    int m8; // +0x8
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

void CombatBehaviorStack_Deallocate_CombatBehaviorEvadeThreat(CombatBehaviorStack* apArg1)
{
    Object2* sub = (Object2*)(apArg1->pBuffer + ((unsigned __int64)(unsigned int)(apArg1->uiSize - 0x18)));
    if (sub->m10 != 0)
    {
        NiRefObject* value2 = sub->m10;
        long count0 = _InterlockedDecrement((long*)&sub->m10->m8);
        if (count0 == 0)
        {
            value2->vf1();
        }
    }
    if (sub->m8 != 0)
    {
        BSPathingRequest* value3 = sub->m8;
        if (_InterlockedDecrement((long*)&sub->m8->m8) == 0)
        {
            value3->vf0(1);
        }
    }
    if (sub->m0 != 0)
    {
        Object5* value4 = sub->m0;
        if (_InterlockedDecrement((long*)&sub->m0->m8) == 0)
        {
            value4->vf1();
        }
    }
    apArg1->uiSize += -0x18;
}
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorEvadeThreat

// @f4 0x1410e6ae0  game/ai/combat/CombatBehaviorStack.inl:138
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorResetResource {
// src: reasoned layout from this function: a 8-byte stack element, a reference-counted pointer first
struct PopStackElement8 {
    PopStackObject* object;  // 00

    ~PopStackElement8() throw()
    {
        PopStackObject* released = object;
        if (released && _InterlockedDecrement(&released->refCount) == 0) {
            released->DeleteThis();
        }
    }
};

// src: reasoned layout from this function: a byte stack (data, capacity, used size)
struct CombatBehaviorStack {
    uint8_t* pBuffer;       // 00
    uint32_t uiBufferSize;   // 08
    uint32_t uiSize;       // 0C
    void Deallocate();
};

// src: the function's name is not known. Pops the stack's last 8-byte element: releases its pointer and shrinks the
// size.
void CombatBehaviorStack::Deallocate()
{
    reinterpret_cast<PopStackElement8*>(pBuffer + static_cast<uint32_t>(uiSize - static_cast<uint32_t>(sizeof(PopStackElement8))))->~PopStackElement8();
    uiSize -= sizeof(PopStackElement8);
}
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorResetResource

// @f4 0x1410e6b10  game/ai/combat/CombatBehaviorTree.inl:160
namespace ns_CombatBehaviorTree_EvaluateFunction_CombatBehaviorContextAvoidThreat {
struct Node {
    void* vtable;
    uint8_t field_08[0x20];
    uint64_t field_28;
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern char CombatBehaviorTreeNodeEvaluateFunction_vftable_CombatBehaviorContextAvoidThreat;

extern void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool flag);
extern void MemoryManager_UpdateInitState(void* heap, void* state);
extern void CombatBehaviorTreeNode_ctor(Node* node);

// Allocates and constructs a node holding a copy of the source value.
Node* CombatBehaviorTree_EvaluateFunction_CombatBehaviorContextAvoidThreat(uint64_t* arFunction)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Node* node = static_cast<Node*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x30, 0, false));
    if (node != 0) {
        CombatBehaviorTreeNode_ctor(node);
        node->vtable = &CombatBehaviorTreeNodeEvaluateFunction_vftable_CombatBehaviorContextAvoidThreat;
        node->field_28 = *arFunction;
        return node;
    }
    return 0;
}
}   // namespace ns_CombatBehaviorTree_EvaluateFunction_CombatBehaviorContextAvoidThreat

// @f4 0x1410e6b90  bscore/bstarrayalg.h:197
namespace ns_Find_lambda_77d020f9 {
struct SearchEntry {
    char field_00[8];
    unsigned short key;
    char field_0a[14];
};

struct SearchKey {
    unsigned short key;
};

struct SearchArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    SearchEntry* entries() { return static_cast<SearchEntry*>(allocator.data); }
};

// Linear search of an array from a start index for the first entry whose key matches; -1 if none.
int Find_lambda_77d020f9(SearchArray* arArray, SearchKey* arValue, unsigned int aiStartIndex)
{
    int found = -1;
    for (unsigned int index = aiStartIndex; index < arArray->base.size && found == -1; ++index) {
        if (arArray->entries()[index].key == arValue->key)
            found = index;
    }
    return found;
}
}   // namespace ns_Find_lambda_77d020f9

// @f4 0x1410e6be0  bscore/bstarrayalg.h:197
namespace ns_Find_lambda_804f4603 {
struct SearchEntry {
    char field_00[8];
    unsigned short key;
    char field_0a[14];
};

struct SearchKey {
    unsigned short key;
};

struct SearchArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    SearchEntry* entries() { return static_cast<SearchEntry*>(allocator.data); }
};

// Linear search of an array from a start index for the first entry whose key matches; -1 if none.
int Find_lambda_804f4603(SearchArray* arArray, SearchKey* arValue, unsigned int aiStartIndex)
{
    int found = -1;
    for (unsigned int index = aiStartIndex; index < arArray->base.size && found == -1; ++index) {
        if (arArray->entries()[index].key == arValue->key)
            found = index;
    }
    return found;
}
}   // namespace ns_Find_lambda_804f4603

// @f4 0x1410e6c30  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_1d429929 {
namespace BSContainer {
// What a for-each functor tells the loop.  src: modding community (Buffout 4 PDB)
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

namespace CombatMathUtilities {

// A shape the combat code tests against: a type and flags, then the shape data.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned (0xA0 bytes, type at +2, flags at +3)
struct GenericShape {
    uint8_t pad00[2];
    uint8_t type;
    uint8_t inverted : 1;  // src: reasoned (the test passes when the result differs from this bit)
    uint8_t flagBits : 6;
    uint8_t disabled : 1;  // src: reasoned (skipped shapes have the top bit set)
    uint8_t pad04[0x9C];
};

// Tests one shape against another (one function for each pair of shape types).  src: reasoned
typedef bool (*ShapeTestFunction)(const GenericShape& a, const GenericShape& b);

}

// The shape test functions, indexed by the two shape types.  src: reasoned (a table of tables)
extern CombatMathUtilities::ShapeTestFunction** CombatMathUtilities_pCheckIntersectionFunctionArray;

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? localData : heapData; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

template <class T, class Allocator>
class BSTArray;

// _lambda_1d429929c8350a6ba1a8166c392e4b04_: stops at the first flagged shape whose test result differs from its inverted bit (its type has no name in C++).
struct ShapeTest1d429929c8350a6ba1a8166c392e4b04 {
    const CombatMathUtilities::GenericShape& other;

    BSContainer::ForEachResult operator()(const CombatMathUtilities::GenericShape& shape) const
    {
        if (!shape.disabled) {
            return BSContainer::kContinue;
        }
        bool hit = CombatMathUtilities_pCheckIntersectionFunctionArray[shape.type][other.type](shape, other);
        if (hit == shape.inverted) {
            return BSContainer::kContinue;
        }
        return BSContainer::kStop;
    }
};

// BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>
template <>
class BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> > : public BSTSmallArrayHeapAllocator<320> {
public:
    typedef CombatMathUtilities::GenericShape* iterator;

    iterator begin() { return size == 0 ? 0 : static_cast<iterator>(GetData()); }
    iterator end() { return size == 0 ? 0 : static_cast<iterator>(GetData()) + size; }

    // BSTArray<GenericShape, BSTSmallArrayHeapAllocator<320>>::ForEach<_lambda_1d429929c8350a6ba1a8166c392e4b04_>
    // src: modding community (Buffout 4 PDB)
    template <class Functor>
    BSContainer::ForEachResult BSTArray_ForEach_lambda_1d429929(Functor& functor);

    uint32_t size;
};

// Calls functor on each shape until it asks to stop.
template <>
BSContainer::ForEachResult BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> >::BSTArray_ForEach_lambda_1d429929<ShapeTest1d429929c8350a6ba1a8166c392e4b04>(ShapeTest1d429929c8350a6ba1a8166c392e4b04& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    iterator it = begin();
    iterator last = end();
    for (; it != last; ++it) {
        result = functor(*it);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_1d429929

// @f4 0x1410e6d00  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_5fa5b3a9 {
namespace BSContainer {
// What a for-each functor tells the loop.  src: modding community (Buffout 4 PDB)
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

namespace CombatMathUtilities {

// A shape the combat code tests against: a type and flags, then the shape data.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned (0xA0 bytes, type at +2, flags at +3)
struct GenericShape {
    uint8_t pad00[2];
    uint8_t type;
    uint8_t inverted : 1;  // src: reasoned (the test passes when the result differs from this bit)
    uint8_t flagBits : 6;
    uint8_t disabled : 1;  // src: reasoned (skipped shapes have the top bit set)
    uint8_t pad04[0x9C];
};

// Tests one shape against another (one function for each pair of shape types).  src: reasoned
typedef bool (*ShapeTestFunction)(const GenericShape& a, const GenericShape& b);

}

// The shape test functions, indexed by the two shape types.  src: reasoned (a table of tables)
extern CombatMathUtilities::ShapeTestFunction** CombatMathUtilities_pCheckIntersectionFunctionArray;

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? static_cast<void*>(localData) : heapData; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

template <class T, class Allocator>
class BSTArray;

// _lambda_5fa5b3a935e3c733d720ef6300a768b4_: stops at the first tested shape whose test result equals its inverted bit (its type has no name in C++).
struct ShapeTest5fa5b3a935e3c733d720ef6300a768b4 {
    const CombatMathUtilities::GenericShape& other;

    BSContainer::ForEachResult operator()(const CombatMathUtilities::GenericShape& shape) const
    {
        if (shape.disabled) {
            return BSContainer::kContinue;
        }
        bool hit = CombatMathUtilities_pCheckIntersectionFunctionArray[shape.type][other.type](shape, other);
        if (hit != shape.inverted) {
            return BSContainer::kContinue;
        }
        return BSContainer::kStop;
    }
};

// BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>
template <>
class BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> > : public BSTSmallArrayHeapAllocator<320> {
public:
    typedef CombatMathUtilities::GenericShape* iterator;

    iterator begin() { return size == 0 ? 0 : static_cast<iterator>(GetData()); }
    iterator end() { return size == 0 ? 0 : static_cast<iterator>(GetData()) + size; }

    // BSTArray<GenericShape, BSTSmallArrayHeapAllocator<320>>::ForEach<_lambda_5fa5b3a935e3c733d720ef6300a768b4_>
    // src: modding community (Buffout 4 PDB)
    template <class Functor>
    BSContainer::ForEachResult BSTArray_ForEach_lambda_5fa5b3a9(Functor& functor);

    uint32_t size;
};

// Calls functor on each shape until it asks to stop.
template <>
BSContainer::ForEachResult BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> >::BSTArray_ForEach_lambda_5fa5b3a9<ShapeTest5fa5b3a935e3c733d720ef6300a768b4>(ShapeTest5fa5b3a935e3c733d720ef6300a768b4& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    iterator it = begin();
    iterator last = end();
    for (; it != last; ++it) {
        result = functor(*it);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_5fa5b3a9

// @f4 0x1410e6dd0  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_627558ed {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int CombatBehaviorAvoidThreat_lambda_627558ed_operator_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_lambda_627558ed(ElementList* list, void* functor)
{
    int result = 1;
    for (void*& element : *list) {
        result = CombatBehaviorAvoidThreat_lambda_627558ed_operator_call(functor, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_627558ed

// @f4 0x1410e6e60  game/ai/combat/CombatPathBuilder.inl:82
namespace ns_CombatPathBuilderUtilities_GetBuilderType_CombatPathingRequestGeneric_CombatPathingGoalPolicyAvoidThreat {
extern void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* hash, const char* string, int unk1, int unk2);
// "CombatPathBuilderStandard"
extern const char str_CombatPathBuilderStandard[];
extern uint32_t CombatPathBuilderStandard_GetClassType_local_static_guard;
extern uint32_t CombatPathBuilderStandard_GetClassType_uiclassType;
extern uint32_t CombatPathBuilderOpen_GetClassType_local_static_guard;
extern uint32_t CombatPathBuilderOpen_GetClassType_uiclassType;

// Path object flags at +0x144.  src: reasoned layout (bit tests)
struct CombatPath {
    uint8_t unk000[0x144];
    union {
        uint32_t flags;
        uint8_t lowFlags;
    };

    inline bool IsBuilt() const { return ((flags >> 1) & 1) != 0; }
    inline bool IsOpen() const { return (lowFlags & 1) != 0; }
};

__forceinline uint32_t GetStandardBuilderTypeId()
{
    if (!(CombatPathBuilderStandard_GetClassType_local_static_guard & 1)) {
        CombatPathBuilderStandard_GetClassType_local_static_guard |= 1;
        uint32_t hash;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&hash, str_CombatPathBuilderStandard, BSCRC32::FORCE_CASE_NONE, 0);
        CombatPathBuilderStandard_GetClassType_uiclassType = hash;
    }
    return CombatPathBuilderStandard_GetClassType_uiclassType;
}

__forceinline uint32_t GetOpenBuilderTypeId()
{
    if (!(CombatPathBuilderOpen_GetClassType_local_static_guard & 1)) {
        CombatPathBuilderOpen_GetClassType_local_static_guard |= 1;
        uint32_t hash;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&hash, "CombatPathBuilderOpen", BSCRC32::FORCE_CASE_NONE, 0);
        CombatPathBuilderOpen_GetClassType_uiclassType = hash;
    }
    return CombatPathBuilderOpen_GetClassType_uiclassType;
}

// src: reasoned name (name hash of the path builder type the path uses: standard when both flag bits are set, else open)
uint32_t CombatPath_GetPathBuilderTypeId(CombatPath* path)
{
    bool built = path->IsBuilt();
    if (built && path->IsOpen())
        return GetStandardBuilderTypeId();
    if (built && !path->IsOpen())
        return GetOpenBuilderTypeId();
    return GetOpenBuilderTypeId();
}
}   // namespace ns_CombatPathBuilderUtilities_GetBuilderType_CombatPathingRequestGeneric_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410e6f10  game/ai/combat/CombatPathBuilder.inl:78
namespace ns_CombatPathBuilderUtilities_GetBuilderType_CombatPathingGoalPolicyAvoidThreat {
extern unsigned int CombatPathBuilderOpen_GetClassType_local_static_guard;
extern unsigned int CombatPathBuilderOpen_GetClassType_uiclassType;
void BSCRC32_GenerateCRC_char_ForceCaseMode(unsigned int* crc, const char* text, int mode, unsigned int seed);

// src: string (CRC32 of "CombatPathBuilderOpen", cached in a function-local static)
unsigned int GetTypeCRC_CombatPathBuilderOpen()
{
    if (!(CombatPathBuilderOpen_GetClassType_local_static_guard & 1))
    {
        CombatPathBuilderOpen_GetClassType_local_static_guard |= 1;
        unsigned int crc;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&crc, "CombatPathBuilderOpen", BSCRC32::FORCE_CASE_NONE, 0);
        CombatPathBuilderOpen_GetClassType_uiclassType = crc;
    }
    return CombatPathBuilderOpen_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathBuilderUtilities_GetBuilderType_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410e6fb0  game/ai/combat/CombatPathBuilder.h:325
namespace ns_CombatNavmeshSearch_GetGoalPolicy_CombatPathingGoalPolicyAvoidThreat {
class CombatNavmeshSearch
{
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual bool WriteTypeID(uint32_t typeID);
};

extern uint32_t CombatPathingGoalPolicyAvoidThreat_GetClassType_local_static_guard;
extern uint32_t CombatPathingGoalPolicyAvoidThreat_GetClassType_uiclassType;
void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* typeID, const char* name, void* arg3, void* arg4);

// src: STRING "CombatPathingGoalPolicyAvoidThreat": hands the class's lazily registered type id to the sink
void WriteCombatPathingGoalPolicyAvoidThreatType(CombatNavmeshSearch* sink)
{
    uint32_t typeID;
    if (!(CombatPathingGoalPolicyAvoidThreat_GetClassType_local_static_guard & 1)) {
        CombatPathingGoalPolicyAvoidThreat_GetClassType_local_static_guard |= 1;
        typeID = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&typeID, "CombatPathingGoalPolicyAvoidThreat", nullptr, nullptr);
        CombatPathingGoalPolicyAvoidThreat_GetClassType_uiclassType = typeID;
    }
    sink->WriteTypeID(CombatPathingGoalPolicyAvoidThreat_GetClassType_uiclassType);
}
}   // namespace ns_CombatNavmeshSearch_GetGoalPolicy_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410e7170  game/ai/combat/CombatBehaviorStack.h:97
namespace ns_CombatBehaviorStack_GetObjectSize_CombatBehaviorContextAvoidThreat {
struct Data
{
    uint8_t unknown000[0x18];
    uint32_t unknown018;
};

Data* BSTSingletonImplicit_QInstance_CombatBehaviorContextAvoidThreat();

uint32_t CombatBehaviorStack_GetObjectSize_CombatBehaviorContextAvoidThreat()
{
    return ((BSTSingletonImplicit_QInstance_CombatBehaviorContextAvoidThreat()->unknown018 + 3) & 0xfffffffc) + 8;
}
}   // namespace ns_CombatBehaviorStack_GetObjectSize_CombatBehaviorContextAvoidThreat

// @f4 0x1410e7190  game/ai/combat/CombatBehaviorStack.h:50
namespace ns_CombatBehaviorStackUtilities_GetObjectSize_CombatBehaviorContextAvoidThreat {
struct UnknownStruct {
    uint8_t pad0[0x18];
    uint32_t field18;
};

UnknownStruct* BSTSingletonImplicit_QInstance_CombatBehaviorContextAvoidThreat();

int CombatBehaviorStackUtilities_GetObjectSize_CombatBehaviorContextAvoidThreat()
{
    UnknownStruct* ptr = BSTSingletonImplicit_QInstance_CombatBehaviorContextAvoidThreat();
    int value = ptr->field18;
    value += 3;
    value &= 0xfffffffc;
    value += 8;
    return value;
}
}   // namespace ns_CombatBehaviorStackUtilities_GetObjectSize_CombatBehaviorContextAvoidThreat

// @f4 0x1410e7230  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorAvoidThreat {
extern char AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_10;
extern char AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatCoveredPath_5;

uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorAvoidThreat(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_10;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatCoveredPath_5;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorAvoidThreat

// @f4 0x1410e72f0  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorAvoidThreat {
extern char AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_9;
extern char AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatPath_5;

uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorAvoidThreat(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_9;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatPath_5;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorAvoidThreat

// @f4 0x1410e73b0  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat {
extern char AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatCoveredPath_5;
extern char AutoRegisterCombatObject_vftable_2;

uint32_t CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatCoveredPath_5;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_2;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410e7470  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat {
extern char AutoRegisterFactory_vftable_CombatPath_CombatPathingGoalPolicyAvoidThreat_CombatPathDestinationNone;
extern char AutoRegisterCombatObject_vftable_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat;

uint32_t CombatPathT_GetClassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_CombatPath_CombatPathingGoalPolicyAvoidThreat_CombatPathDestinationNone;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410e7530  game/ai/combat/combatpathingrequestgeneric.h:98
namespace ns_AutoRegisterCombatPathingRequestGeneric_ctor_CombatPathingGoalPolicyAvoidThreat {
extern int CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyAvoidThreat();
extern void AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyAvoidThreat(void* subobject, int value);
extern void AutoRegisterPathBuilderFactory_ctor_CombatPathingGoalPolicyAvoidThreat(void* subobject, int value);
extern void AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyAvoidThreat(void* subobject);

extern char AutoRegisterCombatPathingRequestGeneric_vftable_23;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_24;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_CombatPathingGoalPolicyAvoidThreat_CombatPath;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_CombatPathingGoalPolicyAvoidThreat_CombatCoveredPath;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_25;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_26;

struct MultiBaseObject {
    void* vtable0;
    void* vtable1;
    void* vtable2;
    void* vtable3;
    void* vtable4;
    void* vtable5;
};

// Constructor of an object with several base sub-objects, each with its own vtable.
MultiBaseObject* AutoRegisterCombatPathingRequestGeneric_ctor_CombatPathingGoalPolicyAvoidThreat(MultiBaseObject* object)
{
    AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyAvoidThreat(&object->vtable0, CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyAvoidThreat());
    AutoRegisterPathBuilderFactory_ctor_CombatPathingGoalPolicyAvoidThreat(&object->vtable1, CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyAvoidThreat());
    AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyAvoidThreat(&object->vtable2);
    object->vtable0 = &AutoRegisterCombatPathingRequestGeneric_vftable_23;
    object->vtable1 = &AutoRegisterCombatPathingRequestGeneric_vftable_24;
    object->vtable2 = &AutoRegisterCombatPathingRequestGeneric_vftable_CombatPathingGoalPolicyAvoidThreat_CombatPath;
    object->vtable3 = &AutoRegisterCombatPathingRequestGeneric_vftable_CombatPathingGoalPolicyAvoidThreat_CombatCoveredPath;
    object->vtable4 = &AutoRegisterCombatPathingRequestGeneric_vftable_25;
    object->vtable5 = &AutoRegisterCombatPathingRequestGeneric_vftable_26;
    return object;
}
}   // namespace ns_AutoRegisterCombatPathingRequestGeneric_ctor_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410e75c0
namespace ns_AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyAvoidThreat {
struct Part {
    void* vtable;
};

struct Request {
    Part part_00;
    Part part_08;
    Part part_10;
    Part part_18;
};

extern char AutoRegisterCombatPathingRequestGenericPath_vftable_17;
extern char AutoRegisterCombatPathingRequestGenericPath_vftable_18;
extern char AutoRegisterCombatPathingRequestGenericPath_vftable_19;
extern char AutoRegisterCombatPathingRequestGenericPath_vftable_20;

void AutoRegisterCombatObject_ctor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat(Part* part);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat(Part* part);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorAvoidThreat(Part* part);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorAvoidThreat(Part* part);

// Constructs the four sub-objects, then installs their vtables.
Request* AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyAvoidThreat(Request* object)
{
    AutoRegisterCombatObject_ctor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat(&object->part_00);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat(&object->part_08);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorAvoidThreat(&object->part_10);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorAvoidThreat(&object->part_18);
    object->part_00.vtable = &AutoRegisterCombatPathingRequestGenericPath_vftable_17;
    object->part_08.vtable = &AutoRegisterCombatPathingRequestGenericPath_vftable_18;
    object->part_10.vtable = &AutoRegisterCombatPathingRequestGenericPath_vftable_19;
    object->part_18.vtable = &AutoRegisterCombatPathingRequestGenericPath_vftable_20;
    return object;
}
}   // namespace ns_AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410e7640  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorAvoidThreat {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationNone;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyAvoidThreat;
class CombatPathingSearchPolicyStandard;
template <class T0>
class CombatSharedPathT;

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
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase > {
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
class AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorAvoidThreat

// @f4 0x1410e7690  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorAvoidThreat {
// RTTI vtables installed by this constructor (src: RTTI symbols in the executable):
// ??_7?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@...@@6B@ at 0x142d682f8
// ??_7?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@...@@6B@ at 0x142d68318
extern "C" char AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_9[];
extern "C" char AutoRegisterCreator_vftable_CombatPathingGoalPolicyAvoidThreat[];

extern "C" void* BSTSingletonImplicit_QInstance_CombatObjectBase(void* self);
extern "C" void BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(void* creator, void* arg, void** storage);

// Constructor of the AutoRegisterCreator for the AvoidThreat shared combat path.  src: RTTI.
// The inlined AutoRegisterFactory base constructor stamps the factory vtable, builds the
// creator in a local slot and registers it; the derived constructor then stamps its own vtable.
void* RegisterAvoidThreatSharedPathCreator(void* self, void* arIdentifier)
{
    *(void**)self = &AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_9;
    void* local = self;
    void* creator = BSTSingletonImplicit_QInstance_CombatObjectBase(self);
    BSTScatterTableBase_SetAtImpl_CombatObjectBase_512((void*)((uintptr_t)creator + 8), arIdentifier, &local);
    *(void**)self = &AutoRegisterCreator_vftable_CombatPathingGoalPolicyAvoidThreat;
    return self;
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorAvoidThreat

// @f4 0x1410e76e0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationNone;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyAvoidThreat;
class CombatPathingSearchPolicyStandard;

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
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase > {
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
class AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410e7730  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatPath_CombatPathingGoalPolicyAvoidThreat_CombatPathDestinationNone {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationNone;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyAvoidThreat;
class CombatPathingSearchPolicyStandard;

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
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase > {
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
class AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPath_CombatPathingGoalPolicyAvoidThreat_CombatPathDestinationNone

// @f4 0x1410e7780  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatPathingRequestGeneric_CombatPathingGoalPolicyAvoidThreat {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class CombatPathingGoalPolicyAvoidThreat;
template <class T0, class T1>
class CombatPathingRequestGeneric;
class CombatPathingSearchPolicyStandard;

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
    bool BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(uint32_t& key, IBSTCreator<BSPathingRequest>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_BSPathingRequest();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard >, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > : public BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard >, BSPathingRequest > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<BSPathingRequest>* creator = this;
        BSTSingletonImplicit_QInstance_BSPathingRequest()->creators.BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard >, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard >, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathingRequestGeneric_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410e77d0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorAvoidThreat {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationNone;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyAvoidThreat;
class CombatPathingSearchPolicyStandard;
template <class T0>
class CombatSharedPathT;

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
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorAvoidThreat

// @f4 0x1410e7820  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorAvoidThreat {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationNone;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyAvoidThreat;
class CombatPathingSearchPolicyStandard;
template <class T0>
class CombatSharedPathT;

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
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorAvoidThreat

// @f4 0x1410e7870  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatBehaviorAvoidThreat {
// vftable (src: RTTI): the AutoRegisterFactory.
extern const void* const AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatCoveredPath_5[];

struct Key {
    const void* data;
};

struct FactoryManager {
    void* vftable;       // 00
    char factories[1];   // 08 (map key -> creator)
};
// The factory manager singleton.
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();
// Register a creator under a key.
void BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(void* factories, const Key& key, void* const& creator);

// Stand-in for the AutoRegisterFactory.
struct LocalAutoRegisterFactory {
    const void* const* vftable;

    LocalAutoRegisterFactory* AutoRegisterFactory_ctor_CombatPathingGoalPolicyAvoidThreat(const Key& key);
};

// src: RTTI - AutoRegisterFactory constructor: register this factory under `key`.
LocalAutoRegisterFactory* LocalAutoRegisterFactory::AutoRegisterFactory_ctor_CombatPathingGoalPolicyAvoidThreat(const Key& aIdentifier)
{
    vftable = AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatCoveredPath_5;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(BSTSingletonImplicit_QInstance_CombatObjectBase()->factories, aIdentifier, self);
    return this;
}
}   // namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatBehaviorAvoidThreat

// @f4 0x1410e78c0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatPath_CombatPathingGoalPolicyAvoidThreat_CombatPathDestinationNone {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationNone;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyAvoidThreat;
class CombatPathingSearchPolicyStandard;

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
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatPath_CombatPathingGoalPolicyAvoidThreat_CombatPathDestinationNone

// @f4 0x1410e7910  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatPathingRequestGeneric_CombatPathingGoalPolicyAvoidThreat {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class CombatPathingGoalPolicyAvoidThreat;
template <class T0, class T1>
class CombatPathingRequestGeneric;
class CombatPathingSearchPolicyStandard;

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
    bool BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(uint32_t& key, IBSTCreator<BSPathingRequest>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_BSPathingRequest();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard >, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<BSPathingRequest>* creator = this;
    BSTSingletonImplicit_QInstance_BSPathingRequest()->creators.BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatPathingRequestGeneric_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410e7960  bspathfinding/BSPathfind.h:553
template <class T0, class T1>
class CombatPathingRequestGeneric;

char* BSTSingletonImplicit_QInstance_IPathBuilderFactoryBase();
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);
bool BSTScatterTableKernel_SetAt_QuestPathingRequest_2(char* registry, void* entries, unsigned int hash, unsigned int* key, void** factory, bool* inserted);
void BSTScatterTableBase_Rehash_IPathBuilderFactoryBase(char* registry);

// src: RTTI (AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathingRequestBuilder>)
template <class Request, class Builder>
class AutoRegisterPathBuilderFactory
{
public:
    AutoRegisterPathBuilderFactory(unsigned int typeId);
    virtual ~AutoRegisterPathBuilderFactory();
    virtual void* CreateBuilder();
};

// Registers the factory under its type id, growing the registry until the
// insert succeeds.
template <class Request, class Builder>
AutoRegisterPathBuilderFactory<Request, Builder>::AutoRegisterPathBuilderFactory(unsigned int typeId)
{
    const unsigned int key = typeId;
    void* factory = this;
    char* registry = BSTSingletonImplicit_QInstance_IPathBuilderFactoryBase() + 8;
    unsigned int hashOut;
    BSCRC32_GenerateCRC_2(&hashOut, key, 0);
    const unsigned int hash = hashOut;
    bool inserted;
    while (!BSTScatterTableKernel_SetAt_QuestPathingRequest_2(registry, *(void**)(registry + 0x618), hash, &typeId, &factory, &inserted))
    {
        BSTScatterTableBase_Rehash_IPathBuilderFactoryBase(registry);
    }
}

template AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathingRequestBuilder>::AutoRegisterPathBuilderFactory(unsigned int);

// @f4 0x1410e7a20  bspathfinding/bstpathingfactory.h:127
namespace ns_AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyAvoidThreat {
extern const uint8_t AutoRegisterFactory_vftable_CombatPathingRequestGeneric_CombatPathingGoalPolicyAvoidThreat;
extern const uint8_t AutoRegisterSmartPtrDerivedPathingType_vftable_CombatPathingGoalPolicyAvoidThreat;

struct FactoryManager {
    uint8_t field_0[0x618];
    void* registry;
};

struct FactoryInstance {
    uint64_t field_0;
    FactoryManager manager;
};

FactoryInstance* BSTSingletonImplicit_QInstance_BSPathingRequest();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
bool BSTScatterTableKernel_SetAt_QuestPathingRequest(FactoryManager* manager, void* registry, uint32_t hash, uint32_t* key,
                   Factory** owner, bool* inserted);
void BSTScatterTableBase_Rehash_BSPathingRequest_64(FactoryManager* manager);

// Registers the factory with the factory manager, retrying until the registration is accepted.
Factory* AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyAvoidThreat(Factory* factory, uint32_t aiIdentifier)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = aiIdentifier;
    factory->vtable = &AutoRegisterFactory_vftable_CombatPathingRequestGeneric_CombatPathingGoalPolicyAvoidThreat;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_BSPathingRequest()->manager;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_QuestPathingRequest(manager, manager->registry, bucket, &aiIdentifier, &owner, &inserted)) {
        BSTScatterTableBase_Rehash_BSPathingRequest_64(manager);
    }
    factory->vtable = &AutoRegisterSmartPtrDerivedPathingType_vftable_CombatPathingGoalPolicyAvoidThreat;
    return factory;
}
}   // namespace ns_AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410e7b60
namespace ns_CombatBehaviorContext_CombatBehaviorContextAvoidThreat_ctor {
void CombatStaticBlackboard_ctor_CombatBehaviorContextAvoidThreat(void* apThis);

void* CombatBehaviorContext_CombatBehaviorContextAvoidThreat_ctor(void* apThis)
{
	CombatStaticBlackboard_ctor_CombatBehaviorContextAvoidThreat(apThis);
	return apThis;
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextAvoidThreat_ctor

// @f4 0x1410e7b80  game/ai/combat/CombatBehaviorFlowControl.inl:336
namespace ns_CombatBehaviorEventSink_ctor_CombatNewThreatEvent {
struct Target;

struct Manager {
    char field_000[0x68];
    Target* target;
};

struct Context {
    char field_000[0x158];
    Manager* manager;
};


extern __declspec(thread) Context* CombatBehaviorController_pCurrentThread;
extern int CombatEventT_CombatNewThreatEvent_uiEventID;

void CombatPtr_ctor_CombatBehaviorThread(CombatDelegateBase* request, Context* context, char* item);
void CombatBehaviorEventSink_EvalBehaviorFunction_CombatNewThreatEvent();
void CombatEventSource_Register(Target* target, int id, CombatDelegateBase* request);

// Builds a request for an item and its context and hands it to the context's target.
char* CombatBehaviorEventSink_ctor_CombatNewThreatEvent(char* object)
{
    Context* context = CombatBehaviorController_pCurrentThread;
    CombatDelegateBase delegate;
    CombatPtr_ctor_CombatBehaviorThread(&delegate, context, object ? object - 1 : 0);
    delegate.pFunction = CombatBehaviorEventSink_EvalBehaviorFunction_CombatNewThreatEvent;
    CombatEventSource_Register(context->manager->target, CombatEventT_CombatNewThreatEvent_uiEventID, &delegate);
    return object;
}
}   // namespace ns_CombatBehaviorEventSink_ctor_CombatNewThreatEvent

// @f4 0x1410e7c70
struct ComponentBlock
{
    void CombatStaticBlackboard_ctor_CombatBehaviorContextAvoidThreat();
    ComponentBlock* CombatBehaviorStaticBlackboard_ctor_CombatBehaviorContextAvoidThreat();
};

// Runs the block's initialiser and returns the block.
ComponentBlock* ComponentBlock::CombatBehaviorStaticBlackboard_ctor_CombatBehaviorContextAvoidThreat()
{
    CombatStaticBlackboard_ctor_CombatBehaviorContextAvoidThreat();
    return this;
}

// @f4 0x1410e7c90  game/ai/combat/CombatBehaviorTreeNode.h:224
namespace ns_CombatBehaviorTreeConditionalNode_ctor_CombatBehaviorContextAvoidThreat {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x20];
	unsigned __int64 u28;
	unsigned char u30;
};

struct Arg1
{
	unsigned __int64 u0;
};

extern void* CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorContextAvoidThreat[];
void CombatBehaviorTreeNode_ctor();

Object* CombatBehaviorTreeConditionalNode_ctor_CombatBehaviorContextAvoidThreat(Object* apThis, Arg1* arCondition, unsigned char abFail)
{
	CombatBehaviorTreeNode_ctor();
	apThis->pVtable = CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorContextAvoidThreat;
	apThis->u28 = arCondition->u0;
	apThis->u30 = (unsigned char)((unsigned char)abFail);
	return apThis;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_ctor_CombatBehaviorContextAvoidThreat

// @f4 0x1410e7ce0
namespace ns_CombatBehaviorTreeCreateContextNode_ctor_CombatBehaviorContextAvoidThreat {
// Base constructor of the object.
void CombatBehaviorTreeNode_ctor(ConstructedObject* object);

extern const char CombatBehaviorTreeCreateContextNode_vftable_CombatBehaviorContextAvoidThreat;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* CombatBehaviorTreeCreateContextNode_ctor_CombatBehaviorContextAvoidThreat(ConstructedObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &CombatBehaviorTreeCreateContextNode_vftable_CombatBehaviorContextAvoidThreat;
    return object;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_ctor_CombatBehaviorContextAvoidThreat

// @f4 0x1410e7d10  game/ai/combat/CombatBehaviorTreeNode.h:194
namespace ns_CombatBehaviorTreeNodeEvaluateFunction_ctor_CombatBehaviorContextAvoidThreat {
extern void* CombatBehaviorTreeNodeEvaluateFunction_vftable_CombatBehaviorContextAvoidThreat[];
void CombatBehaviorTreeNode_ctor(void* apThis);

void** CombatBehaviorTreeNodeEvaluateFunction_ctor_CombatBehaviorContextAvoidThreat(void** apThis, void* const* arFunc)
{
	CombatBehaviorTreeNode_ctor(apThis);
	*apThis = CombatBehaviorTreeNodeEvaluateFunction_vftable_CombatBehaviorContextAvoidThreat;
	apThis[5] = *arFunc;
	return apThis;
}
}   // namespace ns_CombatBehaviorTreeNodeEvaluateFunction_ctor_CombatBehaviorContextAvoidThreat

// @f4 0x1410e7d50  game/ai/combat/CombatBehaviorTreeNode.h:110
namespace ns_CombatBehaviorTreeNodeObject1_ctor_CombatBehaviorResetResource {
struct CombatBehaviorTreeNodeObject1_ctor_CombatBehaviorResetResource_Object {
    void** vtable;
    uint8_t base[0x20];
    void* name;
};

void CombatBehaviorTreeNode_ctor(CombatBehaviorTreeNodeObject1_ctor_CombatBehaviorResetResource_Object* object);
void BSFixedString_ctor_2(void* destination, void* source);

extern void* CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorResetResource[];

// Constructor: runs the base constructor, installs the vtable and copies the fixed string argument.
CombatBehaviorTreeNodeObject1_ctor_CombatBehaviorResetResource_Object* CombatBehaviorTreeNodeObject1_ctor_CombatBehaviorResetResource(CombatBehaviorTreeNodeObject1_ctor_CombatBehaviorResetResource_Object* object, void* arData1)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorResetResource;
    BSFixedString_ctor_2(&object->name, arData1);
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject1_ctor_CombatBehaviorResetResource

// @f4 0x1410e7d90
namespace ns_CombatBehaviorTreeNodeObject_ctor_CombatBehaviorImmediateFallbackSelector {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObject_vftable_CombatBehaviorImmediateFallbackSelector[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObject_ctor_CombatBehaviorImmediateFallbackSelector();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObject_ctor_CombatBehaviorImmediateFallbackSelector()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObject_vftable_CombatBehaviorImmediateFallbackSelector;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_ctor_CombatBehaviorImmediateFallbackSelector

// @f4 0x1410e7dc0
namespace ns_CombatBehaviorTreeNodeObject_ctor_CombatNewThreatEvent {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObject_vftable_CombatNewThreatEvent[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObject_ctor_CombatNewThreatEvent();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObject_ctor_CombatNewThreatEvent()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObject_vftable_CombatNewThreatEvent;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_ctor_CombatNewThreatEvent

// @f4 0x1410e7df0
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorAvoidThreat_ctor {
// vftable of CombatBehaviorTreeNodeObject<CombatBehaviorAvoidThreat>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObject_CombatBehaviorAvoidThreat_vftable[];

struct BehaviorNode {
    const void* const* vftable;

    BehaviorNode* CombatBehaviorTreeNodeObject_CombatBehaviorAvoidThreat_ctor();
};
// CombatBehaviorTreeNode base constructor.
void CombatBehaviorTreeNode_ctor(BehaviorNode* node);

// src: RTTI - CombatBehaviorTreeNodeObject<CombatBehaviorAvoidThreat> constructor.
BehaviorNode* BehaviorNode::CombatBehaviorTreeNodeObject_CombatBehaviorAvoidThreat_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObject_CombatBehaviorAvoidThreat_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorAvoidThreat_ctor

// @f4 0x1410e7e20
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorAvoidThreatCover_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObject_CombatBehaviorAvoidThreatCover_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObject_CombatBehaviorAvoidThreatCover_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObject_CombatBehaviorAvoidThreatCover_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObject_CombatBehaviorAvoidThreatCover_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorAvoidThreatCover_ctor

// @f4 0x1410e7e50
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorDodgeThreat_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObject_CombatBehaviorDodgeThreat_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObject_CombatBehaviorDodgeThreat_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObject_CombatBehaviorDodgeThreat_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObject_CombatBehaviorDodgeThreat_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorDodgeThreat_ctor

// @f4 0x1410e7e80
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorEvadeThreat_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObject_CombatBehaviorEvadeThreat_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObject_CombatBehaviorEvadeThreat_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObject_CombatBehaviorEvadeThreat_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObject_CombatBehaviorEvadeThreat_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorEvadeThreat_ctor

// @f4 0x1410e7eb0
namespace ns_CombatBehaviorTreeNodeObjectBase_ctor_CombatBehaviorImmediateFallbackSelector {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObjectBase_vftable_CombatBehaviorImmediateFallbackSelector[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_ctor_CombatBehaviorImmediateFallbackSelector();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_ctor_CombatBehaviorImmediateFallbackSelector()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObjectBase_vftable_CombatBehaviorImmediateFallbackSelector;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_ctor_CombatBehaviorImmediateFallbackSelector

// @f4 0x1410e7ee0
namespace ns_CombatBehaviorTreeNodeObjectBase_ctor_CombatNewThreatEvent {
struct CombatNodeDispatch;
struct CombatWaitForNewThreatNode;

extern const CombatNodeDispatch CombatBehaviorTreeNodeObjectBase_vftable_CombatNewThreatEvent;
extern void CombatBehaviorTreeNode_ctor(CombatWaitForNewThreatNode* node);

struct CombatWaitForNewThreatNode {
    const CombatNodeDispatch* dispatch;

    CombatWaitForNewThreatNode* CombatBehaviorTreeNodeObjectBase_ctor_CombatNewThreatEvent();
};

CombatWaitForNewThreatNode* CombatWaitForNewThreatNode::CombatBehaviorTreeNodeObjectBase_ctor_CombatNewThreatEvent() {
    CombatBehaviorTreeNode_ctor(this);
    dispatch = &CombatBehaviorTreeNodeObjectBase_vftable_CombatNewThreatEvent;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_ctor_CombatNewThreatEvent

// @f4 0x1410e7f10
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAvoidThreat_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObjectBase_CombatBehaviorAvoidThreat_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_CombatBehaviorAvoidThreat_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_CombatBehaviorAvoidThreat_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObjectBase_CombatBehaviorAvoidThreat_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAvoidThreat_ctor

// @f4 0x1410e7f40
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAvoidThreatCover_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObjectBase_CombatBehaviorAvoidThreatCover_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_CombatBehaviorAvoidThreatCover_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_CombatBehaviorAvoidThreatCover_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObjectBase_CombatBehaviorAvoidThreatCover_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAvoidThreatCover_ctor

// @f4 0x1410e7f70
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorDodgeThreat_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObjectBase_CombatBehaviorDodgeThreat_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_CombatBehaviorDodgeThreat_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_CombatBehaviorDodgeThreat_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObjectBase_CombatBehaviorDodgeThreat_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorDodgeThreat_ctor

// @f4 0x1410e7fa0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorEvadeThreat_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObjectBase_CombatBehaviorEvadeThreat_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_CombatBehaviorEvadeThreat_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_CombatBehaviorEvadeThreat_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObjectBase_CombatBehaviorEvadeThreat_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorEvadeThreat_ctor

// @f4 0x1410e7fd0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorResetResource_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObjectBase_CombatBehaviorResetResource_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_CombatBehaviorResetResource_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_CombatBehaviorResetResource_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObjectBase_CombatBehaviorResetResource_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorResetResource_ctor

// @f4 0x1410e8000  game/ai/combat/CombatBehaviorTreeNode.h:281
namespace ns_CombatBehaviorTreeValueNodeT_ctor_CombatBehaviorContextAvoidThreat {
// CombatBehaviorTreeValueNodeT<I, CombatBehaviorExpression<...>>: a behavior tree node that evaluates a bound
// member-function expression.  src: RTTI
struct CombatBehaviorExpressionMemberFunc8 {
    void* function;
};
struct LocalCombatBehaviorTreeValueNodeT {
    const void* const* vtable;
    uint8_t node[0x20];
    void* value;
    CombatBehaviorExpressionMemberFunc8 expression;
};

// vtable of this CombatBehaviorTreeValueNodeT instantiation (src: RTTI)
extern const void* const CombatBehaviorTreeValueNodeT_vftable_CombatBehaviorContextAvoidThreat[];
// CombatBehaviorTreeNode base constructor
void CombatBehaviorTreeNode_ctor(void* node);

// src: RTTI: constructor of
// ??_7?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextAvoidThreat@@P81@EBA_NXZ@@@@@@6B@
LocalCombatBehaviorTreeValueNodeT* ConstructCombatBehaviorTreeValueNodeT(LocalCombatBehaviorTreeValueNodeT* object, const CombatBehaviorExpressionMemberFunc8& arValue, void* apNode)
{
    CombatBehaviorTreeNode_ctor(object);
    object->value = apNode;
    object->vtable = CombatBehaviorTreeValueNodeT_vftable_CombatBehaviorContextAvoidThreat;
    object->expression = arValue;
    return object;
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_ctor_CombatBehaviorContextAvoidThreat

// @f4 0x1410e8060  game/ai/combat/CombatBehaviorFlowControl.h:377
namespace ns_CombatBehaviorWaitForEvent_CombatNewThreatEvent_ctor {
// src: reasoned name. The part built at +1.
struct BytePart3 {
    char unk[3];
};

void CombatBehaviorEventSink_ctor_CombatNewThreatEvent(BytePart3* part);  // builds the part

// src: reasoned name. A 32-bit value passed as a struct.
struct WordValue {
    uint32_t value;  // 00
};

// src: reasoned name. A byte, a three-byte part and a 32-bit value.
struct PartAndValue {
    char unk00;        // 00
    BytePart3 part;    // 01
    WordValue value;   // 04
};

// src: reasoned name. Builds the part, then stores the value.
PartAndValue* CombatBehaviorWaitForEvent_CombatNewThreatEvent_ctor(PartAndValue* object, WordValue aFlags)
{
    CombatBehaviorEventSink_ctor_CombatNewThreatEvent(&object->part);
    object->value = aFlags;
    return object;
}
}   // namespace ns_CombatBehaviorWaitForEvent_CombatNewThreatEvent_ctor

// @f4 0x1410e8090  game/ai/combat/CombatBehaviorFlowControl.h:356
namespace ns_CombatBehaviorWaitForEventBase_ctor_CombatNewThreatEvent {
// src: reasoned name. The part built at +1.
struct BytePart3 {
    char unk[3];
};

void CombatBehaviorEventSink_ctor_CombatNewThreatEvent(BytePart3* part);  // builds the part

// src: reasoned name. A 32-bit value passed as a struct.
struct WordValue {
    uint32_t value;  // 00
};

// src: reasoned name. A byte, a three-byte part and a 32-bit value.
struct PartAndValue {
    char unk00;        // 00
    BytePart3 part;    // 01
    WordValue value;   // 04
};

// src: reasoned name. Builds the part, then stores the value.
PartAndValue* CombatBehaviorWaitForEventBase_ctor_CombatNewThreatEvent(PartAndValue* object, WordValue aFlags)
{
    CombatBehaviorEventSink_ctor_CombatNewThreatEvent(&object->part);
    object->value = aFlags;
    return object;
}
}   // namespace ns_CombatBehaviorWaitForEventBase_ctor_CombatNewThreatEvent

// @f4 0x1410e80c0  game/ai/combat/combatdelegate.h:87
namespace ns_CombatDelegate_void_cdecl_CombatNewThreatEvent_ctor {
void CombatPtr_ctor_CombatBehaviorThread(void*, void*, void*, uint64_t);

struct Self {
    void* unk00;
    void* unk08;
    uint64_t field10;
};

Self* CombatDelegate_void_cdecl_CombatNewThreatEvent_ctor(Self* self, void* apThread, void* apObject, uint64_t apFunction)
{
    CombatPtr_ctor_CombatBehaviorThread(self, apThread, apObject, apFunction);
    self->field10 = apFunction;
    return self;
}
}   // namespace ns_CombatDelegate_void_cdecl_CombatNewThreatEvent_ctor

// @f4 0x1410e80f0  game/ai/combat/CombatPathBuilder.inl:203
namespace ns_CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyAvoidThreat_CombatPathingSearchPolicyTunnel {
struct SearchPolicy {
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint8_t unk14;
    uint32_t unk18;
    uint8_t unk1c;
};

struct Search {
    uint8_t unk00[0x170];
    void* unk170;
    uint8_t unk178[0x50];
    uint32_t unk1c8;
    void* unk1d0;
    uint8_t unk1d8[0x08];
    void* unk1e0;
    void* unk1e8;
    uint32_t unk1f0;
    uint8_t unk1f4;
    uint32_t unk1f8;
    uint8_t unk1fc;
};

void CombatNavmeshSearch_ctor(Search* search);
void CombatPathingSearchPolicyStandard_Setup_CombatNavmeshSearch(SearchPolicy* policy, Search* search);
float CombatTunnelPathController_CalculateTunnelCost(void* object);

extern void* CombatNavmeshSearchT_vftable_CombatPathingGoalPolicyAvoidThreat;

Search* CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyAvoidThreat_CombatPathingSearchPolicyTunnel(Search* search)
{
    CombatNavmeshSearch_ctor(search);

    search->unk1d0 = 0;

    SearchPolicy* policy = (SearchPolicy*)&search->unk1e0;
    policy->unk00 = 0;
    policy->unk08 = 0;
    policy->unk14 = 0;
    policy->unk18 = 0;
    policy->unk1c = 0;
    policy->unk10 = 0x10000;

    void* unk170 = search->unk170;
    *(void**)search = &CombatNavmeshSearchT_vftable_CombatPathingGoalPolicyAvoidThreat;

    if (!((bool(*)(void*, void*))((*(void***)unk170)[0x40 / 8]))(unk170, search))
        search->unk1c8 = 2;

    search->unk1d0 = search;
    CombatPathingSearchPolicyStandard_Setup_CombatNavmeshSearch(policy, search);

    void* inner = *(void**)policy;
    void* unk170b = *(void**)((uint8_t*)inner + 0x170);
    float result = CombatTunnelPathController_CalculateTunnelCost(unk170b);

    policy->unk1c = 0;
    *(float*)&policy->unk18 = result;

    return search;
}
}   // namespace ns_CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyAvoidThreat_CombatPathingSearchPolicyTunnel

// @f4 0x1410e8210  game/ai/combat/CombatTunnelPath.inl:96
namespace ns_CombatNavmeshSearchTunnel_ctor_CombatPathingGoalPolicyAvoidThreat {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatNavmeshSearchTunnel_vftable_CombatPathingGoalPolicyAvoidThreat[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatNavmeshSearchTunnel_ctor_CombatPathingGoalPolicyAvoidThreat();
};
// Base class constructor.
void CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyAvoidThreat_CombatPathingSearchPolicyTunnel(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatNavmeshSearchTunnel_ctor_CombatPathingGoalPolicyAvoidThreat()
{
    CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyAvoidThreat_CombatPathingSearchPolicyTunnel(this);
    vftable = CombatNavmeshSearchTunnel_vftable_CombatPathingGoalPolicyAvoidThreat;
    return this;
}
}   // namespace ns_CombatNavmeshSearchTunnel_ctor_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410e8240  game/ai/combat/CombatPathBuilder.h:175
namespace ns_CombatPathBuilderT_ctor_CombatPathingGoalPolicyAvoidThreat {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatPathBuilderT_vftable_CombatPathingGoalPolicyAvoidThreat[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatPathBuilderT_ctor_CombatPathingGoalPolicyAvoidThreat();
};
// Base class constructor.
void CombatPathBuilderOpen_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatPathBuilderT_ctor_CombatPathingGoalPolicyAvoidThreat()
{
    CombatPathBuilderOpen_ctor(this);
    vftable = CombatPathBuilderT_vftable_CombatPathingGoalPolicyAvoidThreat;
    return this;
}
}   // namespace ns_CombatPathBuilderT_ctor_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410e8340  game/ai/combat/CombatPath.h:256
namespace ns_CombatPathT_ctor_CombatBehaviorAvoidThreat {
void CombatPath_ctor(void* path, void* a, void* b) throw();
void CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatPathRequestFlight_ctor(void* request) throw();
void CombatPathingGoalPolicySearch_ctor(void* data, const void* other) throw();

// src: RTTI (CombatPath)
class __declspec(novtable) CombatPath {
public:
    virtual ~CombatPath();
    CombatPath(void* a, void* b) { CombatPath_ctor(this, a, b); }
    char data[0x38];
};

// src: RTTI (CombatCoveredPath)
class __declspec(novtable) CombatCoveredPath {
public:
    virtual ~CombatCoveredPath();
    CombatCoveredPath(void* a, void* b) { CombatCoveredPath_ctor_Actor(this, a, b); }
    char data[0x70];
};

// src: RTTI (CombatSharedPathT<Path>: a path plus shared data; the real constructor per Path)
template <class Path>
class __declspec(novtable) CombatSharedPathT {
public:
    virtual ~CombatSharedPathT();
    CombatSharedPathT(void* a, void* b) { Construct(this, a, b); }
    static void Construct(CombatSharedPathT<CombatPath>* path, void* a, void* b) { CombatSharedPathT_CombatPath_ctor_Actor(path, a, b); }
    static void Construct(CombatSharedPathT<CombatCoveredPath>* path, void* a, void* b) { CombatSharedPathT_CombatCoveredPath_ctor_Actor(path, a, b); }
    char data[sizeof(Path) + 0x50];
};


// Search goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathSearchGoalData {
    CombatPathSearchGoalData(const CombatPathSearchGoalData& other) { CombatPathingGoalPolicySearch_ctor(this, &other); }
    char data[0x50];
};


// src: RTTI (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric {
public:
    CombatPathSmartPointer request;
    Goal goal;
    Search search;
};

// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination {
public:
    virtual ~CombatPathT();
    CombatPathT(void* a, const Destination* destination, void* b) : Path(a, b), Request(), Destination(*destination) {}
    CombatPathT(void* a, const Request* request, const Destination* destination, void* b)
        : Path(a, b), Request(*request), Destination(*destination) {}
};

// src: RTTI (constructor of the CombatPathT whose vtables it stores)
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CombatPathT(void*, const CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>*, const CombatPathDestinationNone*, void*);
}   // namespace ns_CombatPathT_ctor_CombatBehaviorAvoidThreat

// @f4 0x1410e83c0  game/ai/combat/CombatPath.h:252
namespace ns_CombatPathT_ctor_CombatBehaviorAvoidThreat_2 {
// src: RTTI (all class names below)

void CombatSharedPathT_CombatCoveredPath_ctor_CombatBehaviorChargingMovement(CombatSharedPathT<CombatCoveredPath>* path) throw();

template <>
class __declspec(novtable) CombatSharedPathT<CombatCoveredPath>
{
public:
    CombatSharedPathT() { CombatSharedPathT_CombatCoveredPath_ctor_CombatBehaviorChargingMovement(this); }
    virtual ~CombatSharedPathT();

    char padding[0xc8];
};

template <class GoalPolicy, class SearchPolicy>
class CombatPathRequestGeneric
{
public:
    CombatPathRequestGeneric() : pRequest(0), pPathingData(0), pGoal(0), pSearch(0), usAttempts(0), usPriority(1), bComplete(false) {}

    void*    pRequest;      // D0
    void*    pPathingData;  // D8
    void*    pUnknownE0;    // E0
    void*    pGoal;         // E8
    void*    pSearch;       // F0
    uint16_t usAttempts;    // F8
    uint16_t usPriority;    // FA
    bool     bComplete;     // FC
};

template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination
{
public:
    CombatPathT();
    virtual ~CombatPathT();
};

template <class Path, class Request, class Destination>
CombatPathT<Path, Request, Destination>::CombatPathT()
{
}

template CombatPathT<CombatSharedPathT<CombatCoveredPath>,
                     CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>,
                     CombatPathDestinationNone>::CombatPathT();
}   // namespace ns_CombatPathT_ctor_CombatBehaviorAvoidThreat_2

// @f4 0x1410e8410  game/ai/combat/CombatPath.h:256
namespace ns_CombatPathT_ctor_CombatBehaviorAvoidThreat_3 {
void CombatPath_ctor(void* path, void* a, void* b) throw();
void CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatPathRequestFlight_ctor(void* request) throw();
void CombatPathingGoalPolicySearch_ctor(void* data, const void* other) throw();

// src: RTTI (CombatPath)
class __declspec(novtable) CombatPath {
public:
    virtual ~CombatPath();
    CombatPath(void* a, void* b) { CombatPath_ctor(this, a, b); }
    char data[0x38];
};


// src: RTTI (CombatSharedPathT<Path>: a path plus shared data; the real constructor per Path)
template <class Path>
class __declspec(novtable) CombatSharedPathT {
public:
    virtual ~CombatSharedPathT();
    CombatSharedPathT(void* a, void* b) { Construct(this, a, b); }
    static void Construct(CombatSharedPathT<CombatPath>* path, void* a, void* b) { CombatSharedPathT_CombatPath_ctor_Actor(path, a, b); }
    static void Construct(CombatSharedPathT<CombatCoveredPath>* path, void* a, void* b) { CombatSharedPathT_CombatCoveredPath_ctor_Actor(path, a, b); }
    char data[sizeof(Path) + 0x50];
};


// Search goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathSearchGoalData {
    CombatPathSearchGoalData(const CombatPathSearchGoalData& other) { CombatPathingGoalPolicySearch_ctor(this, &other); }
    char data[0x50];
};


// src: RTTI (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric {
public:
    CombatPathSmartPointer request;
    Goal goal;
    Search search;
};

// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination {
public:
    virtual ~CombatPathT();
    CombatPathT(void* a, const Destination* destination, void* b) : Path(a, b), Request(), Destination(*destination) {}
    CombatPathT(void* a, const Request* request, const Destination* destination, void* b)
        : Path(a, b), Request(*request), Destination(*destination) {}
};

// src: RTTI (constructor of the CombatPathT whose vtables it stores)
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CombatPathT(void*, const CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>*, const CombatPathDestinationNone*, void*);
}   // namespace ns_CombatPathT_ctor_CombatBehaviorAvoidThreat_3

// @f4 0x1410e8490  game/ai/combat/CombatPath.h:252
namespace ns_CombatPathT_ctor_CombatBehaviorAvoidThreat_4 {
// Base class constructor: CombatSharedPathT<CombatPath>::CombatSharedPathT<CombatPath>.
extern "C" void CombatSharedPathT_CombatPath_ctor_CombatBehaviorChargingMovement(void* self);

// Vftable of CombatPathT<CombatSharedPathT<CombatPath>,
// CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,
// CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>.
extern char CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat[];

// Minimal stand-in for the CombatPathT layout used by this constructor.
struct CombatPathFields {
    void* vftable;              // +0x00
    char reserved0[0x98 - 0x08];
    void* field98;              // +0x98
    void* fieldA0;              // +0xa0
    char reserved1[0x08];
    void* fieldB0;              // +0xb0
    void* fieldB8;              // +0xb8
    uint32_t flags;             // +0xc0
    uint8_t flagByte;           // +0xc4
    char reserved2[0x03];
};

// src: PC_PDB_2019 0x1410e8490
CombatPathFields* CombatPathT_ctor_CombatBehaviorAvoidThreat_2(CombatPathFields* self)
{
    CombatSharedPathT_CombatPath_ctor_CombatBehaviorChargingMovement(self);
    self->field98 = 0;
    self->fieldA0 = 0;
    self->fieldB0 = 0;
    self->fieldB8 = 0;
    self->flagByte = 0;
    uint32_t* fp = &self->flags;
    *fp = 0x10000;
    self->vftable = &CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat;
    return self;
}
}   // namespace ns_CombatPathT_ctor_CombatBehaviorAvoidThreat_4

// @f4 0x1410e84e0  game/ai/combat/CombatPath.h:256
namespace ns_CombatPathT_ctor_CombatBehaviorAvoidThreat_5 {
void CombatPath_ctor(void* path, void* a, void* b) throw();
void CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatPathRequestFlight_ctor(void* request) throw();
void CombatPathingGoalPolicySearch_ctor(void* data, const void* other) throw();

// src: RTTI (CombatPath)
class __declspec(novtable) CombatPath {
public:
    virtual ~CombatPath();
    CombatPath(void* a, void* b) { CombatPath_ctor(this, a, b); }
    char data[0x38];
};

// src: RTTI (CombatCoveredPath)
class __declspec(novtable) CombatCoveredPath {
public:
    virtual ~CombatCoveredPath();
    CombatCoveredPath(void* a, void* b) { CombatCoveredPath_ctor_Actor(this, a, b); }
    char data[0x70];
};


// Search goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathSearchGoalData {
    CombatPathSearchGoalData(const CombatPathSearchGoalData& other) { CombatPathingGoalPolicySearch_ctor(this, &other); }
    char data[0x50];
};


// src: RTTI (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric {
public:
    CombatPathSmartPointer request;
    Goal goal;
    Search search;
};

// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination {
public:
    virtual ~CombatPathT();
    CombatPathT(void* a, const Destination* destination, void* b) : Path(a, b), Request(), Destination(*destination) {}
    CombatPathT(void* a, const Request* request, const Destination* destination, void* b)
        : Path(a, b), Request(*request), Destination(*destination) {}
};

// src: RTTI (constructor of the CombatPathT whose vtables it stores)
template CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CombatPathT(void*, const CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>*, const CombatPathDestinationNone*, void*);
}   // namespace ns_CombatPathT_ctor_CombatBehaviorAvoidThreat_5

// @f4 0x1410e8560  game/ai/combat/CombatPath.h:252
namespace ns_CombatPathT_ctor_CombatBehaviorAvoidThreat_6 {
// src: PDB 1.10.155


// The request base holds the path request state.  Its inline constructor is
// folded into the derived constructor before the derived vptr is installed.
template <class GoalPolicy, class SearchPolicy>
class CombatPathRequestGeneric {
public:
    CombatPathRequestGeneric()
        : f00(0), f08(0), f18(0), f20(0), f28(0x10000), f2c(0)
    {
    }

    uint64_t f00;
    uint64_t f08;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint32_t f28;
    uint8_t  f2c;
};

// The base path type is polymorphic: its vptr sits at offset 0 and the derived
// class overwrites it once construction is complete.
class CombatCoveredPath {
public:
    CombatCoveredPath();
    virtual ~CombatCoveredPath();

    uint64_t pathNode;
    uint64_t pathData;
    uint64_t pathStart;
    uint64_t pathEnd;
    uint64_t pathCurrent;
    uint64_t pathTarget;
    uint64_t pathFlags;
    uint64_t pathCost;
    uint64_t pathParent;
    uint64_t pathScratch;
    uint64_t pathTemp1;
    uint64_t pathTemp2;
    uint64_t pathTemp3;
    uint64_t pathTemp4;
};

template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request {
public:
    CombatPathT() {}
};

template CombatPathT<
    CombatCoveredPath,
    CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>,
    CombatPathDestinationNone
>::CombatPathT();
}   // namespace ns_CombatPathT_ctor_CombatBehaviorAvoidThreat_6

// @f4 0x1410e85b0  game/ai/combat/CombatPath.h:256
namespace ns_CombatPathT_ctor_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat {
void CombatPath_ctor(void* path, void* a, void* b) throw();
void CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatPathRequestFlight_ctor(void* request) throw();
void CombatPathingGoalPolicySearch_ctor(void* data, const void* other) throw();

// src: RTTI (CombatPath)
class __declspec(novtable) CombatPath {
public:
    virtual ~CombatPath();
    CombatPath(void* a, void* b) { CombatPath_ctor(this, a, b); }
    char data[0x38];
};


// Search goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathSearchGoalData {
    CombatPathSearchGoalData(const CombatPathSearchGoalData& other) { CombatPathingGoalPolicySearch_ctor(this, &other); }
    char data[0x50];
};


// src: RTTI (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric {
public:
    CombatPathSmartPointer request;
    Goal goal;
    Search search;
};

// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination {
public:
    virtual ~CombatPathT();
    CombatPathT(void* a, const Destination* destination, void* b) : Path(a, b), Request(), Destination(*destination) {}
    CombatPathT(void* a, const Request* request, const Destination* destination, void* b)
        : Path(a, b), Request(*request), Destination(*destination) {}
};

// src: RTTI (constructor of the CombatPathT whose vtables it stores)
template CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CombatPathT(void*, const CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>*, const CombatPathDestinationNone*, void*);
}   // namespace ns_CombatPathT_ctor_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410e8690  game/ai/combat/combatpathingrequestgeneric.h:59
namespace ns_CombatPathingRequestGeneric_ctor_CombatBehaviorAvoidThreat {
struct Object;
struct CombatPathingGoalPolicyAvoidThreat;
struct CombatPathingSearchPolicyStandard;

struct Object
{
	void** pVtable;
	char pad08[0x160];
	unsigned __int64 u168;
	unsigned __int64 u170;
	unsigned __int64 u178;
	unsigned __int64 u180;
	unsigned __int64 u188;
};

struct CombatPathingGoalPolicyAvoidThreat
{
	unsigned __int64 pSearch;
	unsigned __int64 u8;
};

struct CombatPathingSearchPolicyStandard
{
	unsigned __int64 pSearch;
	unsigned __int64 pRequest;
	unsigned __int64 u10;
};

extern void* CombatPathingRequestGeneric_vftable_CombatPathingGoalPolicyAvoidThreat[];
void CombatPathingRequest_ctor();

Object* CombatPathingRequestGeneric_ctor_CombatBehaviorAvoidThreat(Object* apThis, CombatPathingGoalPolicyAvoidThreat* arGoalPolicy, CombatPathingSearchPolicyStandard* arSearchPolicy)
{
	CombatPathingRequest_ctor();
	apThis->pVtable = CombatPathingRequestGeneric_vftable_CombatPathingGoalPolicyAvoidThreat;
	apThis->u168 = arGoalPolicy->pSearch;
	apThis->u170 = arGoalPolicy->u8;
	apThis->u178 = arSearchPolicy->pSearch;
	apThis->u180 = arSearchPolicy->pRequest;
	apThis->u188 = arSearchPolicy->u10;
	return apThis;
}
}   // namespace ns_CombatPathingRequestGeneric_ctor_CombatBehaviorAvoidThreat

// @f4 0x1410e8700  game/ai/combat/combatpathingrequestgeneric.h:58
namespace ns_CombatPathingRequestGeneric_ctor_CombatBehaviorAvoidThreat_2 {
struct Object
{
	void** pVtable;
	char pad08[0x160];
	volatile unsigned __int64 u168;
	char pad170[0x8];
	volatile unsigned __int64 u178;
	volatile unsigned __int64 u180;
	volatile unsigned int u188;
	volatile unsigned char u18c;
};
extern void* CombatPathingRequestGeneric_vftable_CombatPathingGoalPolicyAvoidThreat[];
void CombatPathingRequest_ctor(Object* apThis);

Object* CombatPathingRequestGeneric_ctor_CombatBehaviorAvoidThreat_2(Object* apThis)
{
	CombatPathingRequest_ctor(apThis);
	apThis->pVtable = CombatPathingRequestGeneric_vftable_CombatPathingGoalPolicyAvoidThreat;
	apThis->u168 = 0;
	apThis->u178 = 0;
	apThis->u180 = 0;
	apThis->u18c = 0;
	apThis->u188 = 0x10000;
	return apThis;
}
}   // namespace ns_CombatPathingRequestGeneric_ctor_CombatBehaviorAvoidThreat_2

// @f4 0x1410e8750  game/ai/combat/CombatBlackboard.inl:580
namespace ns_CombatStaticBlackboard_ctor_CombatBehaviorContextAvoidThreat {
// src: reasoned name. One field of a data layout: it constructs its part of the block (virtual slot 3).
class LayoutField {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Construct(void* part);  // 03 (reasoned name)

    char unk08[8];
    uint32_t offset;  // 10
};

// src: reasoned name. A data layout: its fields and the size of the block they describe.
struct DataLayout {
    LayoutField** fields;  // 00
    uint32_t capacity;     // 08
    char unk0C[4];
    uint32_t count;        // 10
    char unk14[4];
    uint32_t size;         // 18
};

// src: reasoned name. An object whose data block at +0x8 is described by a layout.
struct LayoutData8 {
    char unk00[0x8];
    char block[1];  // 8
};

DataLayout* BSTSingletonImplicit_QInstance_CombatBehaviorContextAvoidThreat();  // the layout of the block

// src: reasoned name (one instance of a template). Clears the block and lets every field of the layout construct
// its part; returns the object.
LayoutData8* CombatStaticBlackboard_ctor_CombatBehaviorContextAvoidThreat(LayoutData8* object)
{
    DataLayout* layout = BSTSingletonImplicit_QInstance_CombatBehaviorContextAvoidThreat();
    if (layout->count) {
        memset(object->block, 0, layout->size);
        for (uint32_t i = 0; i < layout->count; ++i) {
            LayoutField* field = layout->fields[i];
            field->Construct(reinterpret_cast<char*>(object) + field->offset);
        }
    }
    return object;
}
}   // namespace ns_CombatStaticBlackboard_ctor_CombatBehaviorContextAvoidThreat

// @f4 0x1410e87d0
namespace ns_CombatStaticBlackboardMemberArray_ctor_CombatBehaviorContextAvoidThreat {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* CombatStaticBlackboardMemberArray_ctor_CombatBehaviorContextAvoidThreat(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace ns_CombatStaticBlackboardMemberArray_ctor_CombatBehaviorContextAvoidThreat

// @f4 0x1410e8850
namespace ns_CombatBehaviorContextAvoidThreat_ctor {
struct CombatBehaviorContextAvoidThreat
{
	unsigned __int64 spThreat;
};
void CombatStaticBlackboard_ctor_CombatBehaviorContextAvoidThreat(CombatBehaviorContextAvoidThreat* apThis);

CombatBehaviorContextAvoidThreat* CombatBehaviorContextAvoidThreat_ctor(CombatBehaviorContextAvoidThreat* apThis)
{
	CombatStaticBlackboard_ctor_CombatBehaviorContextAvoidThreat(apThis);
	apThis->spThreat = 0;
	return apThis;
}
}   // namespace ns_CombatBehaviorContextAvoidThreat_ctor

// @f4 0x1410e88d0  game/ai/combat/CombatBehaviorAvoidThreat.cpp:104
namespace ns_CombatBehaviorTreeAvoidThreat_ctor {
class CombatBehaviorTreeAvoidThreat;
extern const char str_AvoidThreat[];          // "AvoidThreat"
extern const unsigned char CombatBehaviorTreeAvoidThreat_vftable[]; // CombatBehaviorTreeAvoidThreat vftable  // src: PDB 1.10.155

extern void CombatBehaviorTree_ctor(void *thisPtr, const char *apName); // CombatBehaviorTree::CombatBehaviorTree  // src: PDB 1.10.155

// CombatBehaviorTreeAvoidThreat::CombatBehaviorTreeAvoidThreat  // src: PDB 1.10.155
void *CombatBehaviorTreeAvoidThreat_ctor(CombatBehaviorTreeAvoidThreat* thisPtr)
{
    CombatBehaviorTree_ctor(thisPtr, str_AvoidThreat);
    *reinterpret_cast<const void **>(thisPtr) = CombatBehaviorTreeAvoidThreat_vftable;
    return thisPtr;
}
}   // namespace ns_CombatBehaviorTreeAvoidThreat_ctor

// @f4 0x1410e8900  game/ai/combat/CombatBehaviorAvoidThreat.cpp:725
float TESObjectREFR_GetHealth(uint64_t);

uint64_t CombatPathingGoalPolicyAvoidThreat_ctor(uint64_t self, uint64_t apActor, float afCurrentThreatScore)
{
    *reinterpret_cast<float*>(self + 0x8) = afCurrentThreatScore;
    *reinterpret_cast<uint64_t*>(self) = 0;
    const float callResult1 = TESObjectREFR_GetHealth(apActor);
    *reinterpret_cast<float*>(self + 0xc) = callResult1;
    return self;
}

// @f4 0x1410e8b10
namespace ns_CombatBehaviorContext_CombatBehaviorContextAvoidThreat_dtor {
// Applies every member descriptor of the object's type to the matching member of this object: each descriptor gets
// the address of its field, found by its offset.

class MemberDescriptor
{
public:
	virtual void Unk00();
	virtual void Unk08();
	virtual void Unk10();
	virtual void Unk18();
	virtual void Apply(void* a_field);

	uint64_t unk08;   // 08
	uint32_t offset;  // 10
};

struct DescriptorArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

struct DescribedObject
{
	DescriptorArray* BSTSingletonImplicit_QInstance_CombatBehaviorContextAvoidThreat();
	void CombatBehaviorContext_CombatBehaviorContextAvoidThreat_dtor();

	uint64_t unk00;  // 00
};

void DescribedObject::CombatBehaviorContext_CombatBehaviorContextAvoidThreat_dtor()
{
	DescriptorArray* descriptors = BSTSingletonImplicit_QInstance_CombatBehaviorContextAvoidThreat();
	if (descriptors->size) {
		for (uint32_t i = 0; i < descriptors->size; ++i) {
			MemberDescriptor* descriptor = static_cast<MemberDescriptor**>(descriptors->data)[i];
			descriptor->Apply(reinterpret_cast<char*>(this) + descriptor->offset);
		}
	}
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextAvoidThreat_dtor

// @f4 0x1410e8b70  game/ai/combat/CombatBehaviorFlowControl.inl:349
namespace ns_CombatBehaviorEventSink_dtor_CombatNewThreatEvent {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* CombatBehaviorController_pCurrentThread;  // this thread's current state object

// src: reasoned name. The part of the state object holding the owner.
struct ThreadStateView158 {
    char unk000[0x158];
    ThreadStateOwner* owner;  // 158
};

// src: reasoned name. The part of the object before the one the caller holds (0x1 bytes).
struct EventObjectFront1 {
    char unk[0x1];
};

// src: reasoned name. The part of the object the caller holds.
struct EventObjectBack {
    char unk;
};

// src: reasoned name. The object the event is about, reached from the part the caller holds.
struct EventObject1 : public EventObjectFront1, public EventObjectBack {
};

EventObjectHandle* CombatPtr_ctor_CombatBehaviorThread(EventObjectHandle* handle, ThreadState* state, void* object);  // makes the handle
void CombatEventSource_Unregister(EventHandler* handler, uint32_t event, EventObjectHandle* handle);  // sends the event

extern uint32_t CombatEventT_CombatNewThreatEvent_uiEventID;  // the event's id

// src: reasoned name (one instance of a template). Makes a handle to the whole object with the running thread's state
// and sends the event to that state's event handler.
void CombatBehaviorEventSink_dtor_CombatNewThreatEvent(EventObjectBack* part)
{
    ThreadState* state = CombatBehaviorController_pCurrentThread;
    EventObject1* object = static_cast<EventObject1*>(part);
    EventHandler* handler = reinterpret_cast<ThreadStateView158*>(state)->owner->handler;
    EventObjectHandle handle;
    CombatEventSource_Unregister(handler, CombatEventT_CombatNewThreatEvent_uiEventID, CombatPtr_ctor_CombatBehaviorThread(&handle, state, object));
}
}   // namespace ns_CombatBehaviorEventSink_dtor_CombatNewThreatEvent

// @f4 0x1410e8bd0
namespace ns_CombatBehaviorStaticBlackboard_dtor_CombatBehaviorContextAvoidThreat {
// Array of pointers: the heap block and the element count, in the order the engine lays them out.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

PointerArray* BSTSingletonImplicit_QInstance_CombatBehaviorContextAvoidThreat(void* object);

void CombatBehaviorStaticBlackboard_dtor_CombatBehaviorContextAvoidThreat(void* object) {
    PointerArray* children = BSTSingletonImplicit_QInstance_CombatBehaviorContextAvoidThreat(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace ns_CombatBehaviorStaticBlackboard_dtor_CombatBehaviorContextAvoidThreat

// @f4 0x1410e8c60
namespace ns_CombatBehaviorTreeNodeObject1_dtor {
struct Object {
    uint8_t pad0[0x28];
    uintptr_t vtable;
};

void BSFixedString_dtor(Object* obj);
void CombatBehaviorTreeNode_dtor(Object* obj);

void CombatBehaviorTreeNodeObject1_dtor(Object* obj)
{
    BSFixedString_dtor(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 0x28));
    CombatBehaviorTreeNode_dtor(obj);
}
}   // namespace ns_CombatBehaviorTreeNodeObject1_dtor

// @f4 0x1410e8d60
namespace ns_CombatBehaviorWaitForEvent_CombatNewThreatEvent_dtor {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* CombatBehaviorController_pCurrentThread;  // this thread's current state object

// src: reasoned name. The part of the state object holding the owner.
struct ThreadStateView158 {
    char unk000[0x158];
    ThreadStateOwner* owner;  // 158
};

// src: reasoned name. The part of the object before the one the caller holds (0x1 bytes).
struct EventObjectFront1 {
    char unk[0x1];
};

// src: reasoned name. The part of the object the caller holds.
struct EventObjectHeldPart {
    char unk;

    EventObjectHeldPart* Part()
    {
        return this;
    }
};

// src: reasoned name. The object the event is about, reached from the part the caller holds.
struct HeldEventObject1 : public EventObjectFront1, public EventObjectHeldPart {
};

EventObjectHandle* CombatPtr_ctor_CombatBehaviorThread(EventObjectHandle* handle, ThreadState* state, void* object);  // makes the handle
void CombatEventSource_Unregister(EventHandler* handler, uint32_t event, EventObjectHandle* handle);  // sends the event

extern uint32_t CombatEventT_CombatNewThreatEvent_uiEventID;  // the event's id

// src: reasoned name (one instance of a template). Makes a handle to the whole object with the running thread's state
// and sends the event to that state's event handler.
void CombatBehaviorWaitForEvent_CombatNewThreatEvent_dtor(HeldEventObject1* whole)
{
    EventObjectHeldPart* part = whole->Part();
    ThreadState* state = CombatBehaviorController_pCurrentThread;
    HeldEventObject1* object = static_cast<HeldEventObject1*>(part);
    EventHandler* handler = reinterpret_cast<ThreadStateView158*>(state)->owner->handler;
    EventObjectHandle handle;
    CombatEventSource_Unregister(handler, CombatEventT_CombatNewThreatEvent_uiEventID, CombatPtr_ctor_CombatBehaviorThread(&handle, state, object));
}
}   // namespace ns_CombatBehaviorWaitForEvent_CombatNewThreatEvent_dtor

// @f4 0x1410e8dc0
namespace ns_CombatBehaviorWaitForEventBase_dtor_CombatNewThreatEvent {
struct EventGroup;
struct EventTable;

struct ThreadContext
{
    EventGroup* GetGroup() const
    {
        const size_t groupOffset = 0x158;
        return *reinterpret_cast<EventGroup* const*>(reinterpret_cast<const unsigned char*>(this) + groupOffset);
    }
};

struct EventGroup
{
    EventTable* GetTable() const
    {
        const size_t tableOffset = 0x68;
        return *reinterpret_cast<EventTable* const*>(reinterpret_cast<const unsigned char*>(this) + tableOffset);
    }
};

struct EventValue
{
    ThreadContext* context;
    int32_t relativeValue;
};

struct TrackedEvent
{
    uint8_t eventType;
    uint8_t eventTag;
};

extern __declspec(thread) ThreadContext* CombatBehaviorController_pCurrentThread;
extern uint32_t CombatEventT_CombatNewThreatEvent_uiEventID;

EventValue* CombatPtr_ctor_CombatBehaviorThread(EventValue* result, ThreadContext* context, const void* value);
void CombatEventSource_Unregister(EventTable* table, uint32_t eventID, const EventValue* value);

void CombatBehaviorWaitForEventBase_dtor_CombatNewThreatEvent(TrackedEvent* event)
{
    const uint8_t* tag = &event->eventTag;
    ThreadContext* thread = CombatBehaviorController_pCurrentThread;
    const void* value = tag ? tag - offsetof(TrackedEvent, eventTag) : 0;

    EventTable* table = thread->GetGroup()->GetTable();
    EventValue encoded;
    CombatEventSource_Unregister(table, CombatEventT_CombatNewThreatEvent_uiEventID, CombatPtr_ctor_CombatBehaviorThread(&encoded, thread, value));
}
}   // namespace ns_CombatBehaviorWaitForEventBase_dtor_CombatNewThreatEvent

// @f4 0x1410e8e50
namespace ns_CombatPathBuilderT_dtor_CombatPathingGoalPolicyAvoidThreat {
struct Object {
    char pad00[0x80];
    char member[8];  // 80

    void CombatPathBuilderT_dtor_CombatPathingGoalPolicyAvoidThreat();
};
// Destructor of the member at +0x80.
void CombatRayCastPath_dtor(void* member);
// Base class destructor.
void CombatPathBuilder_dtor(Object* object);

// Destructor: destroy the member at +0x80, then the base.
void Object::CombatPathBuilderT_dtor_CombatPathingGoalPolicyAvoidThreat()
{
    CombatRayCastPath_dtor(member);
    CombatPathBuilder_dtor(this);
}
}   // namespace ns_CombatPathBuilderT_dtor_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410e8eb0  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat {
uint64_t CombatSharedPathT_CombatCoveredPath_dtor(uint64_t);
class CombatPathingRequest {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};
uint64_t CombatPath_Fail();

extern unsigned char CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat[];

uint64_t CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat(uint64_t self)
{
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat);
    const uint32_t value191 = *reinterpret_cast<const uint32_t*>(self + 0x14);
    if (!((value191 - 1) > 3)) {
        CombatPath_Fail();
    }
    const uint64_t value341 = *reinterpret_cast<const uint64_t*>(self + 0xd0);
    if (!(value341 == 0)) {
        const uint32_t atomicValue461 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value341 + 0x8)->fetch_sub(1) - 1);
        if (!(atomicValue461 != 0)) {
            const uint64_t value521 = *reinterpret_cast<const uint64_t*>(value341);
            reinterpret_cast<CombatPathingRequest*>(value341)->Invoke(1);
        }
    }
    return CombatSharedPathT_CombatCoveredPath_dtor(self);
}
}   // namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410e8f00  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat {
// CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat destroys a CombatPathT<...> path object: it restores the
// object's own vtable, tears down the request for a subset of path states,
// releases the held destination object and forwards remaining work to its
// base-class destructor. Names of the vtable and callees come from RTTI and
// the shared symbol map.
extern "C" void CombatPath_Fail(void* self);
extern "C" void CombatSharedPathT_CombatPath_dtor_CombatPath(void* self);
extern "C" long _InterlockedDecrement(volatile long* value);

// Vtable of CombatPathT<CombatSharedPathT<CombatPath>,
// CombatPathRequestGeneric<AvoidThreat, SearchStandard>, CombatPathDestinationNone>.
extern void* CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat;

struct CombatPathingRequest {
    void (**vtable)(CombatPathingRequest*, int); // +0x00
    volatile long refCount;        // +0x08
};

struct PathObject {
    void** vtable;                 // +0x00
    unsigned char gap08[0x14 - 0x08];
    uint32_t state;                // +0x14
    unsigned char gap18[0x98 - 0x18];
    CombatPathingRequest* held;              // +0x98
};

void CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat(PathObject* self) {
    self->vtable = &CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat;
    uint32_t state = self->state;
    if (state - 1u <= 3u) {
        CombatPath_Fail(self);
    }
    CombatPathingRequest* held = self->held;
    if (held) {
        if (_InterlockedDecrement(&held->refCount) == 0) {
            held->vtable[0](held, 1);
        }
    }
    CombatSharedPathT_CombatPath_dtor_CombatPath(self);
}
}   // namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410e8f50  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat {
// vftable of CombatPathT<CombatCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation>.  src: RTTI
extern const void* const CombatPathT_vftable_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat[];

// A reference-counted object (BSIntrusiveRefCounted with a virtual destructor).
struct CombatPathingRequest {
    virtual void DeleteThis(uint32_t flags);  // scalar deleting destructor
    volatile long refCount;  // 08
};

struct CombatPath {
    const void* const* vftable;  // 00
    char pad08[0xc];
    uint32_t state;              // 14
    char pad18[0x60];
    CombatPathingRequest* request;   // 78

    void CombatPathT_dtor_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat();
};
// Stop the path while it is pending or running.
void CombatPath_Fail(CombatPath* path);
// Base class destructor.
void CombatCoveredPath_dtor(CombatPath* path);

// src: RTTI - CombatPathT<CombatCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation> destructor.
void CombatPath::CombatPathT_dtor_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat()
{
    vftable = CombatPathT_vftable_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat;
    if (state >= 1 && state <= 4)
    {
        CombatPath_Fail(this);
    }
    CombatPathingRequest* object = request;
    if (object != NULL && _InterlockedDecrement(&object->refCount) == 0)
    {
        object->DeleteThis(1);
    }
    CombatCoveredPath_dtor(this);
}
}   // namespace ns_CombatPathT_dtor_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410e8fa0  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat {
extern char CombatPathT_vftable_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat;

void CombatPath_Fail(void* object);
void* CombatPath_dtor(void* object);

struct CombatPathingRequest {
    virtual ~CombatPathingRequest();
    long uiRefCount;
};

struct ObjectWithShared {
    void* vtable;
    uint64_t field_08;
    uint32_t field_10;
    int32_t state;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
    CombatPathingRequest* shared;
};

// Restores the vtable, releases the state owned by the path, then runs the base destructor.
void* CombatPathT_dtor_CombatPath_CombatPathingGoalPolicyAvoidThreat_CombatPathDestinationNone(ObjectWithShared* object)
{
    object->vtable = &CombatPathT_vftable_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat;

    if (object->state >= 1 && object->state <= 4)
    {
        CombatPath_Fail(object);
    }

    CombatPathingRequest* shared = object->shared;
    if (shared)
    {
        if (_InterlockedDecrement(&shared->uiRefCount) == 0)
        {
            delete shared;
        }
    }

    return CombatPath_dtor(object);
}
}   // namespace ns_CombatPathT_dtor_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410e9000  game/ai/combat/CombatBlackboard.inl:601
namespace ns_CombatStaticBlackboard_dtor_CombatBehaviorContextAvoidThreat {
// Array of pointers: the heap block and the element count, in the order the engine lays them out.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

PointerArray* BSTSingletonImplicit_QInstance_CombatBehaviorContextAvoidThreat(void* object);

void CombatStaticBlackboard_dtor_CombatBehaviorContextAvoidThreat(void* object) {
    PointerArray* children = BSTSingletonImplicit_QInstance_CombatBehaviorContextAvoidThreat(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace ns_CombatStaticBlackboard_dtor_CombatBehaviorContextAvoidThreat

// @f4 0x1410e9060
namespace ns_CombatStaticBlackboardMemberArray_dtor_CombatBehaviorContextAvoidThreat {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray on the game heap.
struct HeapArray : BSTArrayHeapAllocator, BSTArrayBase
{
    void CombatStaticBlackboardMemberArray_dtor_CombatBehaviorContextAvoidThreat();
};

// Destroys the array: frees the block, empties the count, then destroys the base and the allocator.
void HeapArray::CombatStaticBlackboardMemberArray_dtor_CombatBehaviorContextAvoidThreat()
{
    if (data)
    {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_CombatStaticBlackboardMemberArray_dtor_CombatBehaviorContextAvoidThreat

// @f4 0x1410e90a0
namespace ns_CombatBehaviorAvoidThreat_dtor {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface_4c {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
class BSPathingRequest {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};
class NiRefObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

struct CombatBehaviorAvoidThreat {
    uint64_t spPath;
    uint64_t spInterruptedPath;
    uint64_t spAimController;
};

void CombatBehaviorAvoidThreat_dtor(const CombatBehaviorAvoidThreat* typed1)
{
    const uint64_t value131 = typed1->spAimController;
    if (!(value131 == 0)) {
        const uint32_t atomicValue221 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value131)->value));
        if (!(atomicValue221 != 0)) {
            const uint64_t value281 = *reinterpret_cast<const uint64_t*>(value131);
            reinterpret_cast<NiRefObject*>(value131)->Invoke();
        }
    }
    const uint64_t value341 = typed1->spInterruptedPath;
    if (!(value341 == 0)) {
        const uint32_t atomicValue431 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value341)->value));
        if (!(atomicValue431 != 0)) {
            const uint64_t value491 = *reinterpret_cast<const uint64_t*>(value341);
            reinterpret_cast<BSPathingRequest*>(value341)->Invoke(1);
        }
    }
    const uint64_t value591 = typed1->spPath;
    if (!(value591 == 0)) {
        const uint32_t atomicValue671 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value591)->value));
        if (!(atomicValue671 != 0)) {
            const uint64_t value731 = *reinterpret_cast<const uint64_t*>(value591);
            reinterpret_cast<DispatchInterface_4c*>(value591)->Invoke();
        }
    }
}
}   // namespace ns_CombatBehaviorAvoidThreat_dtor

// @f4 0x1410e9100
namespace ns_CombatBehaviorAvoidThreatBase_dtor {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object that deletes itself through its first virtual (the deleting destructor, flag 1 = free
// the memory) when the count at +8 reaches zero.
class BSPathingRequest
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

// The part of an object that this teardown touches: a reference-counted pointer at +0 (deleted through its
// second virtual) and one at +0x8 (deleted through its first virtual, the deleting destructor).
struct CombatBehaviorAvoidThreatBase
{
	NiPointer<NiRefObject>      m_first;   // 0
	NiPointer<BSPathingRequest> m_second;  // 8

	void CombatBehaviorAvoidThreatBase_dtor();
};

// The teardown written out: the pointers are released last to first (members in reverse order).
void CombatBehaviorAvoidThreatBase::CombatBehaviorAvoidThreatBase_dtor()
{
	m_second.Release();
	m_first.Release();
}
}   // namespace ns_CombatBehaviorAvoidThreatBase_dtor

// @f4 0x1410e9150
namespace ns_CombatBehaviorAvoidThreatCover_dtor {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object that deletes itself through its first virtual (the deleting destructor, flag 1 = free
// the memory) when the count at +8 reaches zero.
class BSPathingRequest
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

// The part of an object that this teardown touches: a reference-counted pointer at +0 (deleted through its
// second virtual) and one at +0x8 (deleted through its first virtual, the deleting destructor).
struct CombatBehaviorAvoidThreatCover
{
	NiPointer<NiRefObject>      m_first;   // 0
	NiPointer<BSPathingRequest> m_second;  // 8

	void CombatBehaviorAvoidThreatCover_dtor();
};

// The teardown written out: the pointers are released last to first (members in reverse order).
void CombatBehaviorAvoidThreatCover::CombatBehaviorAvoidThreatCover_dtor()
{
	m_second.Release();
	m_first.Release();
}
}   // namespace ns_CombatBehaviorAvoidThreatCover_dtor

// @f4 0x1410e91a0
namespace ns_CombatBehaviorContextAvoidThreat_dtor {
class CombatThreat {
public:
    virtual void V00();
    virtual void DeleteThis();
    int32_t m_uiRefCount;
};

class Listener {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void Apply(void* target);

    uint64_t unk08;
    uint32_t offset;
};

struct SingletonArray {
    Listener** data;
    uint64_t capacity;
    uint32_t size;
};

SingletonArray* GetSingletonArray();

struct CombatBehaviorContextAvoidThreat {
    CombatThreat* spThreat;
};

void CombatBehaviorContextAvoidThreat_dtor(CombatBehaviorContextAvoidThreat* self)
{
    CombatThreat* old = self->spThreat;
    if (old) {
        uint32_t remaining = _InterlockedDecrement((long*)&old->m_uiRefCount);
        if (remaining == 0)
            old->DeleteThis();
    }
    SingletonArray* array = GetSingletonArray();
    uint32_t count = array->size;
    if (count) {
        uint32_t i = 0;
        while (i < array->size) {
            {
                Listener* l = array->data[i];
                l->Apply((uint8_t*)self + l->offset);
                ++i;
            }
        }
    }
}
}   // namespace ns_CombatBehaviorContextAvoidThreat_dtor

// @f4 0x1410e9210
namespace ns_CombatBehaviorDodgeThreat_dtor {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface_4c {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
class BSPathingRequest {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};
class NiRefObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

struct CombatBehaviorDodgeThreat {
    uint64_t spPath;
    uint64_t spInterruptedPath;
    uint64_t spAimController;
};

void CombatBehaviorDodgeThreat_dtor(const CombatBehaviorDodgeThreat* typed1)
{
    const uint64_t value131 = typed1->spAimController;
    if (!(value131 == 0)) {
        const uint32_t atomicValue221 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value131)->value));
        if (!(atomicValue221 != 0)) {
            const uint64_t value281 = *reinterpret_cast<const uint64_t*>(value131);
            reinterpret_cast<NiRefObject*>(value131)->Invoke();
        }
    }
    const uint64_t value341 = typed1->spInterruptedPath;
    if (!(value341 == 0)) {
        const uint32_t atomicValue431 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value341)->value));
        if (!(atomicValue431 != 0)) {
            const uint64_t value491 = *reinterpret_cast<const uint64_t*>(value341);
            reinterpret_cast<BSPathingRequest*>(value341)->Invoke(1);
        }
    }
    const uint64_t value591 = typed1->spPath;
    if (!(value591 == 0)) {
        const uint32_t atomicValue671 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value591)->value));
        if (!(atomicValue671 != 0)) {
            const uint64_t value731 = *reinterpret_cast<const uint64_t*>(value591);
            reinterpret_cast<DispatchInterface_4c*>(value591)->Invoke();
        }
    }
}
}   // namespace ns_CombatBehaviorDodgeThreat_dtor

// @f4 0x1410e9270
namespace ns_CombatBehaviorEvadeThreat_dtor {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface_4c {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
class BSPathingRequest {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};
class NiRefObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

struct CombatBehaviorEvadeThreat {
    uint64_t spPath;
    uint64_t spInterruptedPath;
    uint64_t spAimController;
};

void CombatBehaviorEvadeThreat_dtor(const CombatBehaviorEvadeThreat* typed1)
{
    const uint64_t value131 = typed1->spAimController;
    if (!(value131 == 0)) {
        const uint32_t atomicValue221 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value131)->value));
        if (!(atomicValue221 != 0)) {
            const uint64_t value281 = *reinterpret_cast<const uint64_t*>(value131);
            reinterpret_cast<NiRefObject*>(value131)->Invoke();
        }
    }
    const uint64_t value341 = typed1->spInterruptedPath;
    if (!(value341 == 0)) {
        const uint32_t atomicValue431 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value341)->value));
        if (!(atomicValue431 != 0)) {
            const uint64_t value491 = *reinterpret_cast<const uint64_t*>(value341);
            reinterpret_cast<BSPathingRequest*>(value341)->Invoke(1);
        }
    }
    const uint64_t value591 = typed1->spPath;
    if (!(value591 == 0)) {
        const uint32_t atomicValue671 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value591)->value));
        if (!(atomicValue671 != 0)) {
            const uint64_t value731 = *reinterpret_cast<const uint64_t*>(value591);
            reinterpret_cast<DispatchInterface_4c*>(value591)->Invoke();
        }
    }
}
}   // namespace ns_CombatBehaviorEvadeThreat_dtor

// @f4 0x1410e9380
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorAvoidThreat {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyAvoidThreat;

class CombatPathingSearchPolicyStandard;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>> : public AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorAvoidThreat

// @f4 0x1410e93d0
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorAvoidThreat {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyAvoidThreat;

class CombatPathingSearchPolicyStandard;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>> : public AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorAvoidThreat

// @f4 0x1410e9420
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatCoveredPath_CombatBehaviorAvoidThreat {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyAvoidThreat;

class CombatPathingSearchPolicyStandard;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>> : public AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatCoveredPath_CombatBehaviorAvoidThreat

// @f4 0x1410e9470
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatPath_CombatBehaviorAvoidThreat {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyAvoidThreat;

class CombatPathingSearchPolicyStandard;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>> : public AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatPath_CombatBehaviorAvoidThreat

// @f4 0x1410e94c0
namespace ns_AutoRegisterCombatPathingRequestGeneric_scalar_deleting_dtor_CombatPathingGoalPolicyAvoidThreat {
extern "C" {
    extern void* IPathBuilderFactoryBase_vftable[];
    extern void* IBSTCreator_BSPathingRequest_vftable[];
    extern void* IBSTCreator_CombatObjectBase_vftable[];
    extern uint32_t MemoryManager_Instance_uiinitFence;
    extern MemoryManager MemoryManager_Instance_cbuffer;
    void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
}

struct Creators {
    void* v0;
    void* v1;
    void* v2;
    void* v3;
    void* v4;
    void* v5;
    // Restores factory base vtables and optionally frees object memory.
    // src: RTTI
    void* ScalarDtor(uint32_t flags);
};

void* Creators::ScalarDtor(uint32_t flags) {
    v5 = IBSTCreator_CombatObjectBase_vftable;
    v4 = IBSTCreator_CombatObjectBase_vftable;
    v3 = IBSTCreator_CombatObjectBase_vftable;
    v2 = IBSTCreator_CombatObjectBase_vftable;
    v1 = IPathBuilderFactoryBase_vftable;
    v0 = IBSTCreator_BSPathingRequest_vftable;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_AutoRegisterCombatPathingRequestGeneric_scalar_deleting_dtor_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410e9540
namespace ns_AutoRegisterCombatPathingRequestGenericPath_scalar_deleting_dtor_CombatPathingGoalPolicyAvoidThreat {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_CombatObjectBase_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct MultiBaseObject {
    void* baseVtable0;
    void* baseVtable1;
    void* baseVtable2;
    void* baseVtable3;
};

// Resets the vtable pointers of the four bases to the base vtable, then frees the object when the low flag bit is set.
void* AutoRegisterCombatPathingRequestGenericPath_scalar_deleting_dtor_CombatPathingGoalPolicyAvoidThreat(MultiBaseObject* object, uint32_t flags)
{
    object->baseVtable3 = &IBSTCreator_CombatObjectBase_vftable;
    object->baseVtable2 = &IBSTCreator_CombatObjectBase_vftable;
    object->baseVtable1 = &IBSTCreator_CombatObjectBase_vftable;
    object->baseVtable0 = &IBSTCreator_CombatObjectBase_vftable;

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
}   // namespace ns_AutoRegisterCombatPathingRequestGenericPath_scalar_deleting_dtor_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410e95a0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorAvoidThreat {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyAvoidThreat;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorAvoidThreat

// @f4 0x1410e95f0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorAvoidThreat {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyAvoidThreat;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorAvoidThreat

// @f4 0x1410e9640
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatCoveredPath_CombatBehaviorAvoidThreat {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyAvoidThreat;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatCoveredPath_CombatBehaviorAvoidThreat

// @f4 0x1410e9690
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatBehaviorAvoidThreat {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyAvoidThreat;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatBehaviorAvoidThreat

// @f4 0x1410e96e0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathingRequestGeneric_CombatPathingGoalPolicyAvoidThreat {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class BSPathingRequest;

class CombatPathingGoalPolicyAvoidThreat;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, int T1> class BSTSmartPointerPathingFactoryManager;

template <class T0, class T1> class CombatPathingRequestGeneric;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VBSPathingRequest@@@@)
template <>
struct IBSTCreator<BSPathingRequest> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VBSPathingRequest@@@@)
template <>
struct BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, BSPathingRequest> : public IBSTCreator<BSPathingRequest> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VBSPathingRequest@@@@V?$BSTSmartPointerPathingFactoryManager@VBSPathingRequest@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>> : public BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, BSPathingRequest> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@V?$BSTSmartPointerPathingFactoryManager@VBSPathingRequest@@$0EA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathingRequestGeneric_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410e9730
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatBehaviorAvoidTh {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyAvoidThreat;

class CombatPathingSearchPolicyStandard;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatBehaviorAvoidTh

// @f4 0x1410e9780
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatBehaviorAvoidTh_2 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyAvoidThreat;

class CombatPathingSearchPolicyStandard;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatBehaviorAvoidTh_2

// @f4 0x1410e97d0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatBehaviorAvoidThreat {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyAvoidThreat;

class CombatPathingSearchPolicyStandard;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatBehaviorAvoidThreat

// @f4 0x1410e9820
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatBehaviorAvoidThreat {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyAvoidThreat;

class CombatPathingSearchPolicyStandard;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatBehaviorAvoidThreat

// @f4 0x1410e9870
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathingRequestGeneric_CombatBehaviorAvoidThreat {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class BSPathingRequest;

class CombatPathingGoalPolicyAvoidThreat;

class CombatPathingSearchPolicyStandard;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, int T1> class BSTSmartPointerPathingFactoryManager;

template <class T0, class T1> class CombatPathingRequestGeneric;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VBSPathingRequest@@@@)
template <>
struct IBSTCreator<BSPathingRequest> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VBSPathingRequest@@@@)
template <>
struct BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, BSPathingRequest> : public IBSTCreator<BSPathingRequest> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VBSPathingRequest@@@@V?$BSTSmartPointerPathingFactoryManager@VBSPathingRequest@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>> : public BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, BSPathingRequest> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathingRequestGeneric_CombatBehaviorAvoidThreat

// @f4 0x1410e98c0
namespace ns_AutoRegisterPathBuilderFactory_scalar_deleting_dtor_CombatPathingGoalPolicyAvoidThreat {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatPathingGoalPolicyAvoidThreat;

class CombatPathingSearchPolicyStandard;

template <class T0, class T1> class AutoRegisterPathBuilderFactory;

template <class T0, class T1> class CombatPathingRequestGeneric;

// src: RTTI (.?AV?$AutoRegisterPathBuilderFactory@V?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathingRequestBuilder@@@@)
template <>
class AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathingRequestBuilder> : public CombatPathingRequestBuilder {
public:
    virtual ~AutoRegisterPathBuilderFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathingRequestBuilder>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathingRequestBuilder>* object, unsigned int flags)
{
    object->AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathingRequestBuilder>::~AutoRegisterPathBuilderFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterPathBuilderFactory_scalar_deleting_dtor_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410e9910
namespace ns_AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_CombatPathingGoalPolicyAvoidThreat {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class BSPathingRequest;

class CombatPathingGoalPolicyAvoidThreat;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class T0, class T1, int T2> struct AutoRegisterSmartPtrDerivedPathingType;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, int T1> class BSTSmartPointerPathingFactoryManager;

template <class T0, class T1> class CombatPathingRequestGeneric;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VBSPathingRequest@@@@)
template <>
struct IBSTCreator<BSPathingRequest> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VBSPathingRequest@@@@)
template <>
struct BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, BSPathingRequest> : public IBSTCreator<BSPathingRequest> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VBSPathingRequest@@@@V?$BSTSmartPointerPathingFactoryManager@VBSPathingRequest@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>> : public BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, BSPathingRequest> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@V?$BSTSmartPointerPathingFactoryManager@VBSPathingRequest@@$0EA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AU?$AutoRegisterSmartPtrDerivedPathingType@V?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VBSPathingRequest@@$0EA@@@)
template <>
struct AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, BSPathingRequest, 64> : public AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>> {
public:
    virtual ~AutoRegisterSmartPtrDerivedPathingType() {}
};

// src: RTTI (slot 0 of AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, BSPathingRequest, 64>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, BSPathingRequest, 64>* object, unsigned int flags)
{
    object->AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, BSPathingRequest, 64>::~AutoRegisterSmartPtrDerivedPathingType();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410e9960
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorAvoidThreat {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyAvoidThreat;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorAvoidThreat

// @f4 0x1410e99b0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorAvoidThreat {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyAvoidThreat;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorAvoidThreat

// @f4 0x1410e9a00
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatCoveredPath_CombatBehaviorAvoidThreat {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyAvoidThreat;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatCoveredPath_CombatBehaviorAvoidThreat

// @f4 0x1410e9a50
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatBehaviorAvoidThreat {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyAvoidThreat;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatBehaviorAvoidThreat

// @f4 0x1410e9aa0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathingRequestGeneric_CombatPathingGoalPolicyAvoidThreat {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, uint32_t options);

inline void ReleaseMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
}

// Creator base for BSPathingRequest factories: the virtual destructor releases the object when the delete flag is set.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}

    IBSTCreator* BSTDerivedCreator_scalar_deleting_dtor_CombatPathingRequestGeneric(uint8_t deleteFlags)
    {
        this->IBSTCreator::~IBSTCreator();
        if (deleteFlags & 1)
        {
            ReleaseMemory(this);
        }
        return this;
    }
};

template class IBSTCreator<BSPathingRequest>;
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathingRequestGeneric_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410e9af0
namespace ns_CombatBehaviorTreeConditionalNode_scalar_deleting_dtor_CombatBehaviorContextAvoidThreat {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorContextAvoidThreat;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T> class CombatBehaviorTreeConditionalNode;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAvoidThreat, bool (CombatBehaviorContextAvoidThreat::*)() const>>>* object);  // CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAvoidThreat, bool (CombatBehaviorContextAvoidThreat::*)() const>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAvoidThreat, bool (CombatBehaviorContextAvoidThreat::*)() const>>>'s vtable, .?AV?$CombatBehaviorTreeConditionalNode@V?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextAvoidThreat@@P81@EBA_NXZ@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAvoidThreat, bool (CombatBehaviorContextAvoidThreat::*)() const>>>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_scalar_deleting_dtor_CombatBehaviorContextAvoidThreat

// @f4 0x1410e9b50
namespace ns_CombatBehaviorTreeCreateContextNode_scalar_deleting_dtor_CombatBehaviorContextAvoidThreat {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorContextAvoidThreat;

template <class T> class CombatBehaviorTreeCreateContextNode;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeCreateContextNode<CombatBehaviorContextAvoidThreat>* object);  // CombatBehaviorTreeCreateContextNode<CombatBehaviorContextAvoidThreat>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeCreateContextNode<CombatBehaviorContextAvoidThreat>'s vtable, .?AV?$CombatBehaviorTreeCreateContextNode@VCombatBehaviorContextAvoidThreat@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeCreateContextNode<CombatBehaviorContextAvoidThreat>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_scalar_deleting_dtor_CombatBehaviorContextAvoidThreat

// @f4 0x1410e9bb0
namespace ns_CombatBehaviorTreeNodeEvaluateFunction_scalar_deleting_dtor_CombatBehaviorContextAvoidThreat {
struct MemoryManager;
struct Object;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void CombatBehaviorTreeNode_dtor(Object* object);

Object* CombatBehaviorTreeNodeEvaluateFunction_scalar_deleting_dtor_CombatBehaviorUnaryExpression(Object* object, uint32_t flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeEvaluateFunction_scalar_deleting_dtor_CombatBehaviorContextAvoidThreat

// @f4 0x1410e9c10
namespace ns_CombatBehaviorTreeNodeObject1_scalar_deleting_dtor_CombatBehaviorResetResource {
struct OwnedObject;

struct Object
{
    void* vtable;
    uint8_t unk08[0x20];
    void* member;
};

extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

void BSFixedString_dtor(void** member);
void CombatBehaviorTreeNode_dtor(Object* object);
void MemoryManager_UpdateInitState(uint64_t*,int*);
void MemoryManager_Deallocate(uint64_t*,OwnedObject*,int);

// Scalar deleting destructor: tears the object down and frees it when bit 0 of the flags is set.
Object* CombatBehaviorTreeNodeObject1_scalar_deleting_dtor_CombatBehaviorResetResource(Object* object, unsigned int deleteFlags)
{
    BSFixedString_dtor(&object->member);
    CombatBehaviorTreeNode_dtor(object);
    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState((uint64_t*)&MemoryManager_Instance_cbuffer, (int*)&MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate((uint64_t*)&MemoryManager_Instance_cbuffer, (OwnedObject*)object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject1_scalar_deleting_dtor_CombatBehaviorResetResource

// @f4 0x1410e9c80
namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorImmediateFallbackSelector {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class NextChildSelector;

template <class T> class CombatBehaviorImmediateFallbackSelector;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorImmediateFallbackSelector<NextChildSelector>>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorImmediateFallbackSelector<NextChildSelector>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorImmediateFallbackSelector<NextChildSelector>>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@V?$CombatBehaviorImmediateFallbackSelector@VNextChildSelector@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorImmediateFallbackSelector<NextChildSelector>>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorImmediateFallbackSelector

// @f4 0x1410e9ce0
namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatNewThreatEvent {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatNewThreatEvent;

template <class T> class CombatBehaviorTreeNodeObject;

template <class T> class CombatBehaviorWaitForEvent;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorWaitForEvent<CombatNewThreatEvent>>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorWaitForEvent<CombatNewThreatEvent>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorWaitForEvent<CombatNewThreatEvent>>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@V?$CombatBehaviorWaitForEvent@VCombatNewThreatEvent@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorWaitForEvent<CombatNewThreatEvent>>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatNewThreatEvent

// @f4 0x1410e9d40
namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorAvoidThreat {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorAvoidThreat;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorAvoidThreat>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorAvoidThreat>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorAvoidThreat>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorAvoidThreat@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorAvoidThreat>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorAvoidThreat

// @f4 0x1410e9da0
namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorAvoidThreatCover {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorAvoidThreatCover;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorAvoidThreatCover>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorAvoidThreatCover>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorAvoidThreatCover>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorAvoidThreatCover@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorAvoidThreatCover>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorAvoidThreatCover

// @f4 0x1410e9e00
namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorDodgeThreat {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorDodgeThreat;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorDodgeThreat>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorDodgeThreat>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorDodgeThreat>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorDodgeThreat@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorDodgeThreat>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorDodgeThreat

// @f4 0x1410e9e60
namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorEvadeThreat {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorEvadeThreat;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorEvadeThreat>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorEvadeThreat>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorEvadeThreat>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorEvadeThreat@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorEvadeThreat>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorEvadeThreat

// @f4 0x1410e9ec0
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorImmediateFallbackSelector {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class NextChildSelector;

template <class T> class CombatBehaviorImmediateFallbackSelector;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorImmediateFallbackSelector<NextChildSelector>>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorImmediateFallbackSelector<NextChildSelector>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorImmediateFallbackSelector<NextChildSelector>>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@V?$CombatBehaviorImmediateFallbackSelector@VNextChildSelector@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorImmediateFallbackSelector<NextChildSelector>>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorImmediateFallbackSelector

// @f4 0x1410e9f20
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatNewThreatEvent {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatNewThreatEvent;

template <class T> class CombatBehaviorTreeNodeObjectBase;

template <class T> class CombatBehaviorWaitForEvent;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitForEvent<CombatNewThreatEvent>>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitForEvent<CombatNewThreatEvent>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitForEvent<CombatNewThreatEvent>>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@V?$CombatBehaviorWaitForEvent@VCombatNewThreatEvent@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitForEvent<CombatNewThreatEvent>>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatNewThreatEvent

// @f4 0x1410e9f80
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorAvoidThreat {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorAvoidThreat;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAvoidThreat>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorAvoidThreat>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorAvoidThreat>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorAvoidThreat@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAvoidThreat>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorAvoidThreat

// @f4 0x1410e9fe0
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorAvoidThreatCover {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorAvoidThreatCover;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAvoidThreatCover>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorAvoidThreatCover>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorAvoidThreatCover>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorAvoidThreatCover@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAvoidThreatCover>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorAvoidThreatCover

// @f4 0x1410ea040
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorDodgeThreat {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorDodgeThreat;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorDodgeThreat>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorDodgeThreat>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorDodgeThreat>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorDodgeThreat@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorDodgeThreat>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorDodgeThreat

// @f4 0x1410ea0a0
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorEvadeThreat {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorEvadeThreat;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorEvadeThreat>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorEvadeThreat>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorEvadeThreat>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorEvadeThreat@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorEvadeThreat>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorEvadeThreat

// @f4 0x1410ea100
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorResetResource {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorResetResource;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorResetResource>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorResetResource>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorResetResource>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorResetResource@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorResetResource>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorResetResource

// @f4 0x1410ea160
namespace ns_CombatBehaviorTreeValueNodeT_scalar_deleting_dtor_CombatBehaviorContextAvoidThreat {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorContextAvoidThreat;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T0, class T1> class CombatBehaviorTreeValueNodeT;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAvoidThreat, bool (CombatBehaviorContextAvoidThreat::*)() const>>>* object);  // CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAvoidThreat, bool (CombatBehaviorContextAvoidThreat::*)() const>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAvoidThreat, bool (CombatBehaviorContextAvoidThreat::*)() const>>>'s vtable, .?AV?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextAvoidThreat@@P81@EBA_NXZ@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAvoidThreat, bool (CombatBehaviorContextAvoidThreat::*)() const>>>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_scalar_deleting_dtor_CombatBehaviorContextAvoidThreat

// @f4 0x1410ea1c0
namespace ns_CombatBehaviorWaitForEvent_CombatNewThreatEvent_scalar_deleting_dtor {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern unsigned int CombatEventT_CombatNewThreatEvent_uiEventID;

class CombatNewThreatEvent;
template <class Event> class CombatBehaviorWaitForEvent;

class MemoryManager
{
public:
    friend class CombatBehaviorWaitForEvent<CombatNewThreatEvent>;
    void Deallocate(void* memory, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

class CombatBehaviorThread;
struct NewThreatListener;


class CombatEventSource
{
protected:
    friend struct NewThreatListener;
    void Unregister(unsigned int event, const CombatPtr& listener);
};

struct CombatBehaviorController
{
    unsigned char state[0x68];
    CombatEventSource* pCombatController;
};

class CombatBehaviorThread
{
public:
    unsigned char threadState[0x158];
    CombatBehaviorController* events;
};

struct NewThreatContext {};
struct NewThreatListener
{
    ~NewThreatListener();
};

template <>
class CombatBehaviorWaitForEvent<CombatNewThreatEvent> : public NewThreatContext, public NewThreatListener
{
public:
    void* CombatBehaviorWaitForEvent_CombatNewThreatEvent_scalar_deleting_dtor(unsigned int flags);
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
const CombatPtr& CombatPtr_ctor_CombatBehaviorThread(CombatPtr* listener, CombatBehaviorThread* thread, CombatBehaviorWaitForEvent<CombatNewThreatEvent>* behavior);

inline NewThreatListener::~NewThreatListener()
{
    CombatBehaviorThread* thread = CombatBehaviorController_pCurrentThread;
    CombatBehaviorWaitForEvent<CombatNewThreatEvent>* behavior = static_cast<CombatBehaviorWaitForEvent<CombatNewThreatEvent>*>(this);
    CombatEventSource* source = thread->events->pCombatController;
    CombatPtr listener;
    const CombatPtr& listenerPtr = CombatPtr_ctor_CombatBehaviorThread(&listener, thread, behavior);
    source->Unregister(CombatEventT_CombatNewThreatEvent_uiEventID, listenerPtr);
}

// src: PC_PDB_2019 0x1410ea1c0 (scalar deleting destructor)
void* CombatBehaviorWaitForEvent<CombatNewThreatEvent>::CombatBehaviorWaitForEvent_CombatNewThreatEvent_scalar_deleting_dtor(unsigned int flags)
{
    this->~CombatBehaviorWaitForEvent<CombatNewThreatEvent>();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager::UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer)->Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_CombatBehaviorWaitForEvent_CombatNewThreatEvent_scalar_deleting_dtor

// @f4 0x1410ea270
namespace ns_CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathingGoalPolicyAvoidThreat_CombatPathingSearchPolicyTunnel {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatPathingGoalPolicyAvoidThreat;

class CombatPathingSearchPolicyStandard;

template <class T0, class T1> class CombatNavmeshSearchT;

template <class T> class CombatPathingSearchPolicyTunnel;

void CombatNavmeshSearch_dtor(CombatNavmeshSearchT<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>* object);  // CombatNavmeshSearchT<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>'s destructor

// src: RTTI (slot 0 of CombatNavmeshSearchT<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>'s vtable, .?AV?$CombatNavmeshSearchT@VCombatPathingGoalPolicyAvoidThreat@@V?$CombatPathingSearchPolicyTunnel@VCombatPathingSearchPolicyStandard@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatNavmeshSearchT<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>* object, unsigned int flags)
{
    CombatNavmeshSearch_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathingGoalPolicyAvoidThreat_CombatPathingSearchPolicyTunnel

// @f4 0x1410ea2d0
namespace ns_CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathingGoalPolicyAvoidThreat_CombatPathingSearchPolicyStandard {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatPathingGoalPolicyAvoidThreat;

class CombatPathingSearchPolicyStandard;

template <class T0, class T1> class CombatNavmeshSearchT;

void CombatNavmeshSearch_dtor(CombatNavmeshSearchT<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>* object);  // CombatNavmeshSearchT<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>'s destructor

// src: RTTI (slot 0 of CombatNavmeshSearchT<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>'s vtable, .?AV?$CombatNavmeshSearchT@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatNavmeshSearchT<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>* object, unsigned int flags)
{
    CombatNavmeshSearch_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathingGoalPolicyAvoidThreat_CombatPathingSearchPolicyStandard

// @f4 0x1410ea330
namespace ns_CombatNavmeshSearchTunnel_scalar_deleting_dtor_CombatPathingGoalPolicyAvoidThreat {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatPathingGoalPolicyAvoidThreat;

class CombatPathingSearchPolicyStandard;

template <class T0, class T1> class CombatNavmeshSearchTunnel;

void CombatNavmeshSearch_dtor(CombatNavmeshSearchTunnel<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>* object);  // CombatNavmeshSearchTunnel<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>'s destructor

// src: RTTI (slot 0 of CombatNavmeshSearchTunnel<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>'s vtable, .?AV?$CombatNavmeshSearchTunnel@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatNavmeshSearchTunnel<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>* object, unsigned int flags)
{
    CombatNavmeshSearch_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatNavmeshSearchTunnel_scalar_deleting_dtor_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410ea390
namespace ns_CombatPathBuilderT_scalar_deleting_dtor_CombatPathingGoalPolicyAvoidThreat {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);


struct Object
{
	char pad00[0x80];
	CombatRayCastPath k80;
};
void CombatRayCastPath_dtor(void* apThis);
void CombatPathBuilder_dtor(Object* apThis);

Object* CombatPathBuilderT_scalar_deleting_dtor_CombatPathingGoalPolicyAvoidThreat(Object* apThis, unsigned int auiFlags)
{
	CombatRayCastPath_dtor(&apThis->k80);
	CombatPathBuilder_dtor(apThis);
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_CombatPathBuilderT_scalar_deleting_dtor_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410ea400
namespace ns_CombatPathT_scalar_deleting_dtor_CombatSharedPathT_CombatCoveredPath_CombatBehaviorAvoidThreat {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>.  src: RTTI
struct CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicyAvoidThreat_SearchPolicyStandard_DestinationNone {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0xb8];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@6B@
extern const void* const CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat[];
void CombatPath_Fail(CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicyAvoidThreat_SearchPolicyStandard_DestinationNone* path);
void CombatSharedPathT_CombatCoveredPath_dtor(CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicyAvoidThreat_SearchPolicyStandard_DestinationNone* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicyAvoidThreat_SearchPolicyStandard_DestinationNone* CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicyAvoidThreat_SearchPolicyStandard_DestinationNone_ScalarDeletingDestructor(CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicyAvoidThreat_SearchPolicyStandard_DestinationNone* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatSharedPathT_CombatCoveredPath_dtor(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatSharedPathT_CombatCoveredPath_CombatBehaviorAvoidThreat

// @f4 0x1410ea490
namespace ns_CombatPathT_scalar_deleting_dtor_CombatSharedPathT_CombatPath_CombatBehaviorAvoidThreat {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>.  src: RTTI
struct CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicyAvoidThreat_SearchPolicyStandard_DestinationNone {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x80];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@6B@
extern const void* const CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat[];
void CombatPath_Fail(CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicyAvoidThreat_SearchPolicyStandard_DestinationNone* path);
void CombatSharedPathT_CombatPath_dtor_CombatPath(CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicyAvoidThreat_SearchPolicyStandard_DestinationNone* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicyAvoidThreat_SearchPolicyStandard_DestinationNone* CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicyAvoidThreat_SearchPolicyStandard_DestinationNone_ScalarDeletingDestructor(CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicyAvoidThreat_SearchPolicyStandard_DestinationNone* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatSharedPathT_CombatPath_dtor_CombatPath(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatSharedPathT_CombatPath_CombatBehaviorAvoidThreat

// @f4 0x1410ea520
namespace ns_CombatPathT_scalar_deleting_dtor_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>.  src: RTTI
struct CombatPathT_CoveredPath_RequestGeneric_GoalPolicyAvoidThreat_SearchPolicyStandard_DestinationNone {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x60];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@6B@
extern const void* const CombatPathT_vftable_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat[];
void CombatPath_Fail(CombatPathT_CoveredPath_RequestGeneric_GoalPolicyAvoidThreat_SearchPolicyStandard_DestinationNone* path);
void CombatCoveredPath_dtor(CombatPathT_CoveredPath_RequestGeneric_GoalPolicyAvoidThreat_SearchPolicyStandard_DestinationNone* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_CoveredPath_RequestGeneric_GoalPolicyAvoidThreat_SearchPolicyStandard_DestinationNone* CombatPathT_CoveredPath_RequestGeneric_GoalPolicyAvoidThreat_SearchPolicyStandard_DestinationNone_ScalarDeletingDestructor(CombatPathT_CoveredPath_RequestGeneric_GoalPolicyAvoidThreat_SearchPolicyStandard_DestinationNone* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatCoveredPath_dtor(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410ea5b0
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>.  src: RTTI
struct CombatPathT_Path_RequestGeneric_GoalPolicyAvoidThreat_SearchPolicyStandard_DestinationNone {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x28];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@6B@
extern const void* const CombatPathT_vftable_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat[];
void CombatPath_Fail(CombatPathT_Path_RequestGeneric_GoalPolicyAvoidThreat_SearchPolicyStandard_DestinationNone* path);
void CombatPath_dtor(CombatPathT_Path_RequestGeneric_GoalPolicyAvoidThreat_SearchPolicyStandard_DestinationNone* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_Path_RequestGeneric_GoalPolicyAvoidThreat_SearchPolicyStandard_DestinationNone* CombatPathT_Path_RequestGeneric_GoalPolicyAvoidThreat_SearchPolicyStandard_DestinationNone_ScalarDeletingDestructor(CombatPathT_Path_RequestGeneric_GoalPolicyAvoidThreat_SearchPolicyStandard_DestinationNone* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatPath_dtor(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410ea640
namespace ns_CombatPathingRequestGeneric_scalar_deleting_dtor_CombatPathingGoalPolicyAvoidThreat {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatPathingGoalPolicyAvoidThreat;

class CombatPathingSearchPolicyStandard;

template <class T0, class T1> class CombatPathingRequestGeneric;

void CombatPathingRequest_dtor(CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>* object);  // CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>'s destructor

// src: RTTI (slot 0 of CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>'s vtable, .?AV?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>* object, unsigned int flags)
{
    CombatPathingRequest_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatPathingRequestGeneric_scalar_deleting_dtor_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410ea6a0
namespace ns_CombatBehaviorAvoidThreat_scalar_deleting_dtor {
struct CombatBehaviorAvoidThreat;
struct CombatAimController;
struct BSPathingRequest;
struct CombatPath;

struct CombatBehaviorAvoidThreat
{
    CombatPath* spPath_m_pObject; // +0x0
    BSPathingRequest* spInterruptedPath_pPtr; // +0x8
    CombatAimController* spAimController_m_pObject; // +0x10
};

struct CombatAimController
{
    virtual void vf0();
    virtual void DeleteThis(int);
    int m_uiRefCount; // +0x8
};

struct BSPathingRequest
{
    virtual void vf0(int);
    int uiRefCount; // +0x8
};

struct CombatPath
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorAvoidThreat_scalar_deleting_dtor(CombatBehaviorAvoidThreat* apArg1, int apArg2)
{
    if (apArg1->spAimController_m_pObject != 0)
    {
        CombatAimController* value = apArg1->spAimController_m_pObject;
        long count0 = _InterlockedDecrement((long*)&apArg1->spAimController_m_pObject->m_uiRefCount);
        if (count0 == 0)
        {
            value->DeleteThis(apArg2);
        }
    }
    if (apArg1->spInterruptedPath_pPtr != 0)
    {
        BSPathingRequest* value2 = apArg1->spInterruptedPath_pPtr;
        if (_InterlockedDecrement((long*)&apArg1->spInterruptedPath_pPtr->uiRefCount) == 0)
        {
            value2->vf0(1);
        }
    }
    if (apArg1->spPath_m_pObject != 0)
    {
        CombatPath* value3 = apArg1->spPath_m_pObject;
        if (_InterlockedDecrement((long*)&apArg1->spPath_m_pObject->m_uiRefCount) == 0)
        {
            value3->DeleteThis();
        }
    }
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
}   // namespace ns_CombatBehaviorAvoidThreat_scalar_deleting_dtor

// @f4 0x1410ea740
namespace ns_CombatBehaviorAvoidThreatCover_scalar_deleting_dtor {
struct CombatBehaviorAvoidThreatCover;
struct BSPathingRequest;
struct CombatPath;

struct CombatBehaviorAvoidThreatCover
{
    CombatPath* spPath_m_pObject; // +0x0
    BSPathingRequest* spInterruptedPath_pPtr; // +0x8
};

struct BSPathingRequest
{
    virtual void vf0(int);
    int uiRefCount; // +0x8
};

struct CombatPath
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorAvoidThreatCover_scalar_deleting_dtor(CombatBehaviorAvoidThreatCover* apArg1, int apArg2)
{
    if (apArg1->spInterruptedPath_pPtr != 0)
    {
        BSPathingRequest* value = apArg1->spInterruptedPath_pPtr;
        long count0 = _InterlockedDecrement((long*)&apArg1->spInterruptedPath_pPtr->uiRefCount);
        if (count0 == 0)
        {
            value->vf0(1);
        }
    }
    if (apArg1->spPath_m_pObject != 0)
    {
        CombatPath* value2 = apArg1->spPath_m_pObject;
        if (_InterlockedDecrement((long*)&apArg1->spPath_m_pObject->m_uiRefCount) == 0)
        {
            value2->DeleteThis();
        }
    }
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
}   // namespace ns_CombatBehaviorAvoidThreatCover_scalar_deleting_dtor

// @f4 0x1410ea7d0
namespace ns_CombatBehaviorContextAvoidThreat_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorContextAvoidThreat_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorContextAvoidThreat_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatBehaviorContextAvoidThreat_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorContextAvoidThreat_scalar_deleting_dtor

// @f4 0x1410ea830
namespace ns_CombatBehaviorDodgeThreat_scalar_deleting_dtor {
struct CombatBehaviorDodgeThreat;
struct CombatAimController;
struct BSPathingRequest;
struct CombatPath;

struct CombatBehaviorDodgeThreat
{
    CombatPath* spPath_m_pObject; // +0x0
    BSPathingRequest* spInterruptedPath_pPtr; // +0x8
    CombatAimController* spAimController_m_pObject; // +0x10
};

struct CombatAimController
{
    virtual void vf0();
    virtual void DeleteThis(int);
    int m_uiRefCount; // +0x8
};

struct BSPathingRequest
{
    virtual void vf0(int);
    int uiRefCount; // +0x8
};

struct CombatPath
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorDodgeThreat_scalar_deleting_dtor(CombatBehaviorDodgeThreat* apArg1, int apArg2)
{
    if (apArg1->spAimController_m_pObject != 0)
    {
        CombatAimController* value = apArg1->spAimController_m_pObject;
        long count0 = _InterlockedDecrement((long*)&apArg1->spAimController_m_pObject->m_uiRefCount);
        if (count0 == 0)
        {
            value->DeleteThis(apArg2);
        }
    }
    if (apArg1->spInterruptedPath_pPtr != 0)
    {
        BSPathingRequest* value2 = apArg1->spInterruptedPath_pPtr;
        if (_InterlockedDecrement((long*)&apArg1->spInterruptedPath_pPtr->uiRefCount) == 0)
        {
            value2->vf0(1);
        }
    }
    if (apArg1->spPath_m_pObject != 0)
    {
        CombatPath* value3 = apArg1->spPath_m_pObject;
        if (_InterlockedDecrement((long*)&apArg1->spPath_m_pObject->m_uiRefCount) == 0)
        {
            value3->DeleteThis();
        }
    }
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
}   // namespace ns_CombatBehaviorDodgeThreat_scalar_deleting_dtor

// @f4 0x1410ea8d0
namespace ns_CombatBehaviorEvadeThreat_scalar_deleting_dtor {
struct CombatBehaviorEvadeThreat;
struct CombatAimController;
struct BSPathingRequest;
struct CombatPath;

struct CombatBehaviorEvadeThreat
{
    CombatPath* spPath_m_pObject; // +0x0
    BSPathingRequest* spInterruptedPath_pPtr; // +0x8
    CombatAimController* spAimController_m_pObject; // +0x10
};

struct CombatAimController
{
    virtual void vf0();
    virtual void DeleteThis(int);
    int m_uiRefCount; // +0x8
};

struct BSPathingRequest
{
    virtual void vf0(int);
    int uiRefCount; // +0x8
};

struct CombatPath
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorEvadeThreat_scalar_deleting_dtor(CombatBehaviorEvadeThreat* apArg1, int apArg2)
{
    if (apArg1->spAimController_m_pObject != 0)
    {
        CombatAimController* value = apArg1->spAimController_m_pObject;
        long count0 = _InterlockedDecrement((long*)&apArg1->spAimController_m_pObject->m_uiRefCount);
        if (count0 == 0)
        {
            value->DeleteThis(apArg2);
        }
    }
    if (apArg1->spInterruptedPath_pPtr != 0)
    {
        BSPathingRequest* value2 = apArg1->spInterruptedPath_pPtr;
        if (_InterlockedDecrement((long*)&apArg1->spInterruptedPath_pPtr->uiRefCount) == 0)
        {
            value2->vf0(1);
        }
    }
    if (apArg1->spPath_m_pObject != 0)
    {
        CombatPath* value3 = apArg1->spPath_m_pObject;
        if (_InterlockedDecrement((long*)&apArg1->spPath_m_pObject->m_uiRefCount) == 0)
        {
            value3->DeleteThis();
        }
    }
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
}   // namespace ns_CombatBehaviorEvadeThreat_scalar_deleting_dtor

// @f4 0x1410ea970
namespace ns_CombatBehaviorResetResource_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct CombatBehaviorResource {
    virtual void Destroy();
    virtual void DeleteThis();
    uint32_t m_uiRefCount;
};

struct CombatBehaviorResetResource {
    CombatBehaviorResource* spResource;
};

// Releases the held object, then frees the holder when the low flag bit is set.
CombatBehaviorResetResource* CombatBehaviorResetResource_scalar_deleting_dtor(CombatBehaviorResetResource* holder, uint32_t flags)
{
    CombatBehaviorResource* object = holder->spResource;
    if (object) {
        if (_InterlockedDecrement(&object->m_uiRefCount) == 0)
            object->DeleteThis();
    }

    if ((flags & 1) != 0) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, holder, 0);
    }

    return holder;
}
}   // namespace ns_CombatBehaviorResetResource_scalar_deleting_dtor

// @f4 0x1410ea9e0  game/ai/combat/CombatBehaviorContext.inl:23
namespace ns_CombatBehaviorContext_CombatBehaviorContextAvoidThreat_Abort {
// src: PC_PDB_2019 0x1410ea9e0
template<class Context> class CombatBehaviorContext {
public:
    void Abort();
    void Fail();
};
struct CombatState {
    char behaviorData[0x148];
    unsigned state;
    unsigned previousState;
    unsigned flags;
    char contextData[12];
    CombatState* parent;
};
extern __declspec(thread) CombatState* CombatBehaviorController_pCurrentThread;
template<> void CombatBehaviorContext<CombatBehaviorContextAvoidThreat>::Abort() {
    CombatState* current = CombatBehaviorController_pCurrentThread;
    if (current->state == 2 && (static_cast<unsigned char>(current->flags >> 3) & 1) &&
        (!current->parent || current->parent->state != 2)) {
        current->state = 0;
        current->flags &= ~8u;
    }
    Fail();
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextAvoidThreat_Abort

// @f4 0x1410eaa50  game/ai/combat/CombatBehaviorTreeNode.inl:287
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorContext_CombatBehaviorContextAvoidThreat_Abort(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeCreateContextNode_Abort_CombatBehaviorContextAvoidThreat(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeCreateContextNode_Abort_CombatBehaviorContextAvoidThreat(BehaviorThread* thread)
{
    CombatBehaviorContext_CombatBehaviorContextAvoidThreat_Abort(thread->stack + thread->frameOffset);
}

// @f4 0x1410eaa60  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_Abort_CombatBehaviorImmediateFallbackSelector {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class NextChildSelector;

template <class T> class CombatBehaviorImmediateFallbackSelector;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorImmediateFallbackSelector<NextChildSelector>>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorImmediateFallbackSelector<NextChildSelector>>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Abort_CombatBehaviorImmediateFallbackSelector

// @f4 0x1410eaa90  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_Abort_CombatNewThreatEvent {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatNewThreatEvent;

template <class T> class CombatBehaviorTreeNodeObjectBase;

template <class T> class CombatBehaviorWaitForEvent;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitForEvent<CombatNewThreatEvent>>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitForEvent<CombatNewThreatEvent>>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Abort_CombatNewThreatEvent

// @f4 0x1410eaac0  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAvoidThreat_Abort {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorAvoidThreat;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorAvoidThreat>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAvoidThreat>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAvoidThreat_Abort

// @f4 0x1410eaaf0  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAvoidThreatCover_Abort {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorAvoidThreatCover;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorAvoidThreatCover>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAvoidThreatCover>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAvoidThreatCover_Abort

// @f4 0x1410eab20  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorDodgeThreat_Abort {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorDodgeThreat;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorDodgeThreat>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorDodgeThreat>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorDodgeThreat_Abort

// @f4 0x1410eab50  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorEvadeThreat_Abort {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorEvadeThreat;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorEvadeThreat>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorEvadeThreat>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorEvadeThreat_Abort

// @f4 0x1410eab80  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorResetResource_Abort {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorResetResource;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorResetResource>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorResetResource>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorResetResource_Abort

// @f4 0x1410eabb0  bssystem/BSTSmartPointer.h:416
namespace ns_BSTSmartPointerIntrusiveRefCount_Acquire_CombatPathingGoalPolicyAvoidThreat {
extern "C" long _InterlockedIncrement(long volatile*);
struct Obj {
    char m_pad_0x0[0x8];
    long m_refs;
};

Obj* BSTSmartPointerIntrusiveRefCount_Acquire_CombatPathingGoalPolicyAvoidThreat(Obj* apPtr) { if (apPtr) _InterlockedIncrement(&apPtr->m_refs); return apPtr; }
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_Acquire_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410eb330  game/ai/combat/CombatPathBuilder.inl:219
namespace ns_CombatNavmeshSearchT_AddStartNode_CombatPathingGoalPolicyAvoidThreat_CombatPathingSearchPolicyTunnel {
// CombatNavmeshSearchT<CombatPathingGoalPolicyAvoidThreat,
//                      CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::AddStartNode
// Game/AI/Combat/CombatBehaviorAvoidThreat.cpp
//
// The start node is built in `node` and handed to AddNode as a by-value copy (an inline helper taking the
// node by value). That keeps `node` itself unexposed, so the key's triangle read after the virtual
// QNavmeshID call comes from a register, and the copy is what lands on the stack before the call.

template <class T>
class NiPointer
{
public:
    T* m_pObject;  // +0x00

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
};

template <class T>
class BSTSmartPointer
{
public:
    T* pPtr;  // +0x00

    T* operator->() const { return pPtr; }
};

class BSNavmesh
{
public:
    virtual ~BSNavmesh();
    virtual unsigned int QNavmeshID() const = 0;  // slot 1
};

struct BSFastNavmeshTriHandle
{
    BSNavmesh* pNavmesh;        // +0x00
    unsigned short iTriangle;   // +0x08

    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& arHandle) : pNavmesh(arHandle.pNavmesh), iTriangle(arHandle.iTriangle) {}

    unsigned int QKey() const { return (pNavmesh->QNavmeshID() << 16) | iTriangle; }
};

struct BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle
{
    NiPoint3 Location;  // +0x10
};

struct BSFastNavmeshEdgeHandle : public BSFastNavmeshTriHandle
{
    int iEdge;  // +0x10
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation
{
public:
    enum { FLAG_PREFERRED = 4 };

    float fDistance;            // +0x20
    unsigned short usUserData;  // +0x24
    unsigned char ucGoalIndex;  // +0x26
    unsigned char ucFlags;      // +0x27

    CombatNavmeshSearchNode() {}
    CombatNavmeshSearchNode(const BSFastNavmeshTriLocation& arLocation, bool abPreferred)
        : BSFastNavmeshTriLocation(arLocation), fDistance(0.0f), usUserData(0), ucGoalIndex(0),
          ucFlags(abPreferred ? FLAG_PREFERRED : 0)
    {
    }
};

template <class NODE, class LINK>
class AStarNode;

class CombatPathingSearchArea
{
public:
    bool CheckPreferredLocation(const NiPoint3& arLocation, float afRadius) const;
};

class CombatPathingRequest
{
public:
    unsigned int uiRefCount;                           // +0x00
    unsigned int uiRequestID;                          // +0x04
    NiPoint3 kStartLocations[15];                      // +0x08
    float fActorHeight;                                // +0xBC
    float fRadius;                                     // +0xC0 (ActorAttributes.fRadius)
    NiPoint3 kGoalLocations[12];                       // +0xC4
    unsigned int uiFlags;                              // +0x154
    NiPointer<CombatPathingSearchArea> spSearchArea;   // +0x158
};

template <class NODE, class LINK, int SIZE>
class AStarSearch
{
public:
    virtual ~AStarSearch();

    AStarNode<NODE, LINK>* AddNode(unsigned __int64 auiKey, const NODE& arNode, float afCost, float afHeuristic);

    AStarNode<NODE, LINK>* AddStartNodeCopy(unsigned __int64 auiKey, NODE aNode, float afCost, float afHeuristic)
    {
        AStarNode<NODE, LINK>* pNode = AddNode(auiKey, aNode, afCost, afHeuristic);
        if (!pStartAStarNode)
            pStartAStarNode = pNode;
        return pNode;
    }

    void* apOpenList[35];                       // +0x008
    AStarNode<NODE, LINK>* pStartAStarNode;     // +0x120
    AStarNode<NODE, LINK>* pGoalAStarNode;      // +0x128
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>
{
public:
    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddStartNode(
        const BSFastNavmeshTriLocation& arStartNode, float afCost) = 0;

    bool IsPreferredLocation(const NiPoint3& arLocation) const
    {
        CombatPathingSearchArea* pSearchArea = spRequest->spSearchArea;
        return pSearchArea && pSearchArea->CheckPreferredLocation(arLocation, spRequest->fRadius);
    }

    void* apSearchData[8];                                // +0x130
    BSTSmartPointer<CombatPathingRequest> spRequest;      // +0x170
    void* apSearchState[11];                              // +0x178
};

class CombatPathingGoalPolicyAvoidThreat
{
public:
    float GetHeuristic(const CombatNavmeshSearchNode& arNode) const { return 0.0f; }

    CombatNavmeshSearch* pSearch;                // +0x00
    NiPoint3 kValidLocation;      // +0x08
    float fValidDistance;         // +0x14
};

class CombatPathingSearchPolicyStandard
{
public:
    unsigned int GetNodeKey(const CombatNavmeshSearchNode& arNode) const { return arNode.QKey(); }

    CombatNavmeshSearch* pSearch;    // +0x00
    float fCostMult;  // +0x08
};

template <class POLICY>
class CombatPathingSearchPolicyTunnel : public POLICY
{
public:
    float fTunnelCost;  // +0x0C
    bool bTunneled;     // +0x10
};

template <class GOAL_POLICY, class SEARCH_POLICY>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GOAL_POLICY, public SEARCH_POLICY
{
public:
    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddStartNode(
        const BSFastNavmeshTriLocation& arStartNode, float afCost);
};

// src: PC_PDB_2019 0x1410eb330
template <>
AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>*
CombatNavmeshSearchT<CombatPathingGoalPolicyAvoidThreat,
                     CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::AddStartNode(
    const BSFastNavmeshTriLocation& arStartNode, float afCost)
{
    CombatNavmeshSearchNode node(arStartNode, IsPreferredLocation(arStartNode.Location));
    return AddStartNodeCopy(GetNodeKey(node), node, afCost, GetHeuristic(node));
}
}   // namespace ns_CombatNavmeshSearchT_AddStartNode_CombatPathingGoalPolicyAvoidThreat_CombatPathingSearchPolicyTunnel

// @f4 0x1410eb430  game/ai/combat/CombatPathBuilder.inl:219
namespace ns_CombatNavmeshSearchT_AddStartNode_CombatPathingGoalPolicyAvoidThreat {
// CombatNavmeshSearchT<CombatPathingGoalPolicyAvoidThreat,
//                      CombatPathingSearchPolicyStandard>::AddStartNode
// Game/AI/Combat/CombatBehaviorAvoidThreat.cpp
//
// The start node is built in `node` and handed to AddNode as a by-value copy (an inline helper taking the
// node by value). That keeps `node` itself unexposed, so the key's triangle read after the virtual
// QNavmeshID call comes from a register, and the copy is what lands on the stack before the call.


template <class T>
class BSTSmartPointer
{
public:
    T* pPtr;  // +0x00

    T* operator->() const { return pPtr; }
};

class BSNavmesh
{
public:
    virtual ~BSNavmesh();
    virtual unsigned int QNavmeshID() const = 0;  // slot 1
};

struct BSFastNavmeshTriHandle
{
    BSNavmesh* pNavmesh;        // +0x00
    unsigned short iTriangle;   // +0x08

    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& arHandle) : pNavmesh(arHandle.pNavmesh), iTriangle(arHandle.iTriangle) {}

    unsigned int QKey() const { return (pNavmesh->QNavmeshID() << 16) | iTriangle; }
};

struct BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle
{
    NiPoint3 Location;  // +0x10
};

struct BSFastNavmeshEdgeHandle : public BSFastNavmeshTriHandle
{
    int iEdge;  // +0x10
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation
{
public:
    enum { FLAG_PREFERRED = 4 };

    float fDistance;            // +0x20
    unsigned short usUserData;  // +0x24
    unsigned char ucGoalIndex;  // +0x26
    unsigned char ucFlags;      // +0x27

    CombatNavmeshSearchNode() {}
    CombatNavmeshSearchNode(const BSFastNavmeshTriLocation& arLocation, bool abPreferred)
        : BSFastNavmeshTriLocation(arLocation), fDistance(0.0f), usUserData(0), ucGoalIndex(0),
          ucFlags(abPreferred ? FLAG_PREFERRED : 0)
    {
    }
};

template <class NODE, class LINK>
class AStarNode;

class CombatPathingSearchArea
{
public:
    bool CheckPreferredLocation(const NiPoint3& arLocation, float afRadius) const;
};

class CombatPathingRequest
{
public:
    unsigned int uiRefCount;                           // +0x00
    unsigned int uiRequestID;                          // +0x04
    NiPoint3 kStartLocations[15];                      // +0x08
    float fActorHeight;                                // +0xBC
    float fRadius;                                     // +0xC0 (ActorAttributes.fRadius)
    NiPoint3 kGoalLocations[12];                       // +0xC4
    unsigned int uiFlags;                              // +0x154
    NiPointer<CombatPathingSearchArea> spSearchArea;   // +0x158
};

template <class NODE, class LINK, int SIZE>
class AStarSearch
{
public:
    virtual ~AStarSearch();

    AStarNode<NODE, LINK>* AddNode(unsigned __int64 auiKey, const NODE& arNode, float afCost, float afHeuristic);

    AStarNode<NODE, LINK>* AddStartNodeCopy(unsigned __int64 auiKey, NODE aNode, float afCost, float afHeuristic)
    {
        AStarNode<NODE, LINK>* pNode = AddNode(auiKey, aNode, afCost, afHeuristic);
        if (!pStartAStarNode)
            pStartAStarNode = pNode;
        return pNode;
    }

    void* apOpenList[35];                       // +0x008
    AStarNode<NODE, LINK>* pStartAStarNode;     // +0x120
    AStarNode<NODE, LINK>* pGoalAStarNode;      // +0x128
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>
{
public:
    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddStartNode(
        const BSFastNavmeshTriLocation& arStartNode, float afCost) = 0;

    bool IsPreferredLocation(const NiPoint3& arLocation) const
    {
        CombatPathingSearchArea* pSearchArea = spRequest->spSearchArea;
        return pSearchArea && pSearchArea->CheckPreferredLocation(arLocation, spRequest->fRadius);
    }

    void* apSearchData[8];                                // +0x130
    BSTSmartPointer<CombatPathingRequest> spRequest;      // +0x170
    void* apSearchState[11];                              // +0x178
};

class CombatPathingGoalPolicyAvoidThreat
{
public:
    float GetHeuristic(const CombatNavmeshSearchNode& arNode) const { return 0.0f; }

    CombatNavmeshSearch* pSearch;                // +0x00
    NiPoint3 kValidLocation;      // +0x08
    float fValidDistance;         // +0x14
};

class CombatPathingSearchPolicyStandard
{
public:
    unsigned int GetNodeKey(const CombatNavmeshSearchNode& arNode) const { return arNode.QKey(); }

    CombatNavmeshSearch* pSearch;    // +0x00
    float fCostMult;  // +0x08
};

template <class GOAL_POLICY, class SEARCH_POLICY>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GOAL_POLICY, public SEARCH_POLICY
{
public:
    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddStartNode(
        const BSFastNavmeshTriLocation& arStartNode, float afCost);
};

// src: PC_PDB_2019 0x1410eb430
template <>
AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>*
CombatNavmeshSearchT<CombatPathingGoalPolicyAvoidThreat,
                     CombatPathingSearchPolicyStandard>::AddStartNode(
    const BSFastNavmeshTriLocation& arStartNode, float afCost)
{
    CombatNavmeshSearchNode node(arStartNode, IsPreferredLocation(arStartNode.Location));
    return AddStartNodeCopy(GetNodeKey(node), node, afCost, GetHeuristic(node));
}
}   // namespace ns_CombatNavmeshSearchT_AddStartNode_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410eb530  game/ai/combat/CombatPathBuilder.inl:229
namespace ns_CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicyAvoidThreat_CombatPathingSearchPolicyTunnel {
struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element* begin() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data);
    }
    Element* end() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data) + base.size;
    }
};

struct Container {
    uint64_t field_00;
    ElementArray elements;
};

struct Handler {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void process(Element* element, float value);
};

// Calls a virtual function on the handler for every element of the container.
void CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicyAvoidThreat_CombatPathingSearchPolicyTunnel(Handler* handler, Container* arStartNodeArray)
{
    for (Element& element : arStartNodeArray->elements)
        handler->process(&element, 0.0f);
}
}   // namespace ns_CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicyAvoidThreat_CombatPathingSearchPolicyTunnel

// @f4 0x1410eb590  game/ai/combat/CombatPathBuilder.inl:229
namespace ns_CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicyAvoidThreat_CombatPathingSearchPolicyStandard {
struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element* begin() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data);
    }
    Element* end() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data) + base.size;
    }
};

struct Container {
    uint64_t field_00;
    ElementArray elements;
};

struct Handler {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void process(Element* element, float value);
};

// Calls a virtual function on the handler for every element of the container.
void CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicyAvoidThreat_CombatPathingSearchPolicyStandard(Handler* handler, Container* arStartNodeArray)
{
    for (Element& element : arStartNodeArray->elements)
        handler->process(&element, 0.0f);
}
}   // namespace ns_CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicyAvoidThreat_CombatPathingSearchPolicyStandard

// @f4 0x1410eb870  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat {
// src: reasoned name

void* CombatPathRequest_Build_CombatPathingGoalPolicyAvoidThreat(void*, void*);

void* CombatPathT_BuildPath_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat(char* rcx)
{
    return CombatPathRequest_Build_CombatPathingGoalPolicyAvoidThreat(rcx + 208, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410eb880  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat {
// src: reasoned name

void* CombatPathRequest_Build_CombatPathingGoalPolicyAvoidThreat(void*, void*);

void* CombatPathT_BuildPath_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat(char* rcx)
{
    return CombatPathRequest_Build_CombatPathingGoalPolicyAvoidThreat(rcx + 152, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410eb890  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat {
// src: reasoned name

void* CombatPathRequest_Build_CombatPathingGoalPolicyAvoidThreat(void*, void*);

void* CombatPathT_BuildPath_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat(char* rcx)
{
    return CombatPathRequest_Build_CombatPathingGoalPolicyAvoidThreat(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410eb8a0  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat {
// src: reasoned name

void* CombatPathRequest_Build_CombatPathingGoalPolicyAvoidThreat(void*, void*);

void* CombatPathT_BuildPath_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat(char* rcx)
{
    return CombatPathRequest_Build_CombatPathingGoalPolicyAvoidThreat(rcx + 64, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410eb8b0  game/ai/combat/CombatPath.h:295
namespace ns_CombatPathRequest_CloneRequest_CombatPathingGoalPolicyAvoidThreat {
// CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard> >::CloneRequest
// src: PC_PDB_2019 0x1410eb8b0

// MemoryManager::Instance cbuffer and init fence.  // src: PDB 1.10.155
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

extern "C" {
void MemoryManager_UpdateInitState(void* cbuffer, unsigned int* uiinitFence);                      // MemoryManager::UpdateInitState
void* MemoryManager_Allocate(void* cbuffer, unsigned int size, void* alignment, bool zero); // MemoryManager::Allocate
}

class CombatNavmeshSearch;

// Goal policy data of the avoid-threat request.  // src: PDB 1.10.155
class CombatPathingGoalPolicyAvoidThreat
{
public:
    CombatPathingGoalPolicyAvoidThreat() throw() : pSearch(nullptr) {}

    CombatNavmeshSearch* pSearch;  // 0x00
    float fCurrentThreatScore;     // 0x08
    float fActorHealth;            // 0x0c
};

// Search policy data of the standard search.  // src: PDB 1.10.155
class CombatPathingSearchPolicyStandard
{
public:
    CombatPathingSearchPolicyStandard() throw()
        : pSearch(nullptr), pRequest(nullptr), uiSearchFlags(0x10000), bCanFloat(false) {}

    CombatNavmeshSearch* pSearch;  // 0x00
    CombatPathingRequest* pRequest;                // 0x08
    unsigned int uiSearchFlags;    // 0x10
    bool bCanFloat;                // 0x14
};

// Pathing request base: refcounted and polymorphic.  // src: PDB 1.10.155
class CombatPathingRequest
{
public:
    CombatPathingRequest() throw();
    virtual ~CombatPathingRequest();
    virtual unsigned int GetType();
    virtual void CopyTo(CombatPathingRequest* other);

    volatile long m_uiRefCount;  // 0x008
    char payload[0x15c];         // 0x00c (BSPathingRequest payload)
};

// Playable request for one goal/search policy pair.  // src: PDB 1.10.155
template <class GoalData, class SearchData>
class CombatPathingRequestGeneric : public CombatPathingRequest
{
public:
    CombatPathingRequestGeneric() throw() : Goal(), Search() {}

    virtual void CopyTo(CombatPathingRequest* other);

    GoalData Goal;      // 0x168
    SearchData Search;  // 0x178
};

typedef CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard> AvoidThreatRequest;

// Holder whose only member is the BSTSmartPointer to the request.  // src: PDB 1.10.155
template <class T>
class CombatPathRequest
{
public:
    T* spRequest;  // 0x00
};

typedef CombatPathRequest<AvoidThreatRequest> AvoidThreatRequestHolder;

// BSTSmartPointer assign: attach the new pointer, release the old one.  // src: CommonLibF4
static void AssignSlot(AvoidThreatRequest** slot, AvoidThreatRequest* copy)
{
    AvoidThreatRequest* oldPtr = *slot;
    if (copy != oldPtr) {
        if (copy)
            _InterlockedIncrement(&copy->m_uiRefCount);
        *slot = copy;
        if (oldPtr != nullptr) {
            if (_InterlockedDecrement(&oldPtr->m_uiRefCount) == 0)
                delete oldPtr;
        }
    }
}

AvoidThreatRequest* CombatPathRequest_CloneRequest_CombatPathingGoalPolicyAvoidThreat(AvoidThreatRequestHolder* self)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    AvoidThreatRequest* copy = new (MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x190u, nullptr, false)) AvoidThreatRequest;

    self->spRequest->CopyTo(copy);
    AssignSlot(&self->spRequest, copy);
    return self->spRequest;
}
}   // namespace ns_CombatPathRequest_CloneRequest_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410eb9b0  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void CombatPathRequest_CloneRequest_CombatPathingGoalPolicyAvoidThreat(void*);

void CombatPathT_CloneRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat(Object* apArg1)
{
    CombatPathRequest_CloneRequest_CombatPathingGoalPolicyAvoidThreat(&apArg1->md0);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410eb9c0  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void CombatPathRequest_CloneRequest_CombatPathingGoalPolicyAvoidThreat(void*);

void CombatPathT_CloneRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat(Object* apArg1)
{
    CombatPathRequest_CloneRequest_CombatPathingGoalPolicyAvoidThreat(&apArg1->m98);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410eb9d0  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void CombatPathRequest_CloneRequest_CombatPathingGoalPolicyAvoidThreat(void*);

void CombatPathT_CloneRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat(Object* apArg1)
{
    CombatPathRequest_CloneRequest_CombatPathingGoalPolicyAvoidThreat(&apArg1->m78);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410eb9e0  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void CombatPathRequest_CloneRequest_CombatPathingGoalPolicyAvoidThreat(void*);

void CombatPathT_CloneRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat(Object* apArg1)
{
    CombatPathRequest_CloneRequest_CombatPathingGoalPolicyAvoidThreat(&apArg1->m40);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410eb9f0  game/ai/combat/combatpathingrequestgeneric.inl:14
namespace ns_CombatPathingRequestGeneric_CopyTo_CombatPathingGoalPolicyAvoidThreat {
// CombatPathingRequest_CopyTo: helper invoked before the fields are copied.
void CombatPathingRequest_CopyTo(void* arg1, void* arg2);

// CombatPathingRequestGeneric: only the fields touched by this function are modelled.
// src: RTTI (class key from the owner of virtual slot 2)
struct CombatPathingRequestGeneric {
    uint64_t field00;
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    uint64_t field30;
    uint64_t field38;
    uint64_t field40;
    uint64_t field48;
    uint64_t field50;
    uint64_t field58;
    uint64_t field60;
    uint64_t field68;
    uint64_t field70;
    uint64_t field78;
    uint64_t field80;
    uint64_t field88;
    uint64_t field90;
    uint64_t field98;
    uint64_t fieldA0;
    uint64_t fieldA8;
    uint64_t fieldB0;
    uint64_t fieldB8;
    uint64_t fieldC0;
    uint64_t fieldC8;
    uint64_t fieldD0;
    uint64_t fieldD8;
    uint64_t fieldE0;
    uint64_t fieldE8;
    uint64_t fieldF0;
    uint64_t fieldF8;
    uint64_t field100;
    uint64_t field108;
    uint64_t field110;
    uint64_t field118;
    uint64_t field120;
    uint64_t field128;
    uint64_t field130;
    uint64_t field138;
    uint64_t field140;
    uint64_t field148;
    uint64_t field150;
    uint64_t field158;
    uint64_t field160;
    uint64_t field168;
    uint64_t field170;
    uint64_t field178;
    uint64_t field180;
    uint64_t field188;
    void CopyTo(CombatPathingRequestGeneric* out);
};

// CombatPathingRequestGeneric_CopyTo_CombatPathingGoalPolicyAvoidThreat: virtual function slot 2 of the generic combat pathing request with the
// avoid-threat goal policy and the standard search policy (src: RTTI).
void CombatPathingRequestGeneric::CopyTo(CombatPathingRequestGeneric* apRequest)
{
    CombatPathingRequest_CopyTo(this, apRequest);
    apRequest->field168 = field168;
    apRequest->field170 = field170;
    apRequest->field178 = field178;
    apRequest->field180 = field180;
    apRequest->field188 = field188;
}
}   // namespace ns_CombatPathingRequestGeneric_CopyTo_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410ebb80  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat {
extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);


template <class GoalPolicy, class SearchPolicy>
class CombatPathRequestGeneric
{
public:
    CombatPathRequestGeneric() throw() : mode(0), searchType(1), done(0) {}

    uint16_t mode;
    uint16_t searchType;
    uint8_t done;
};

class CombatPathBase_CombatCoveredPath_ctor
{
public:
    CombatPathBase_CombatCoveredPath_ctor() throw();
    virtual void Dummy0();

    char pad08[0x78 - 8];
};

class __declspec(novtable) CoveredPathData : public CombatPathBase_CombatCoveredPath_ctor
{
public:
    CoveredPathData() throw() : field78(0), field80(0), field90(0), field98(0) {}

    void* field78;
    void* field80;
    char pad88[8];
    void* field90;
    void* field98;
};

template <class Path, class Request, class Destination>
class CombatPathT : public CoveredPathData, public Request
{
public:
    CombatPathT() throw() {}

    static void* operator new(size_t size) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }

    virtual void Dummy();
};

typedef CombatPathT<CombatCoveredPath,
                    CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>,
                    CombatPathDestinationNone> CoveredPath;

template <class Derived, class Base>
struct BSTDerivedCreator
{
    virtual void Dummy0();
    Base* Create();
};

template <>
CombatObjectBase* BSTDerivedCreator<CoveredPath, CombatObjectBase>::Create()
{
    return (CombatObjectBase*)new CoveredPath();
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410ebc10  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPath_CombatPathingGoalPolicyAvoidThreat_CombatPathDestinationNone {
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);

extern long NiRefObject_ms_uiObjects;

class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();
    virtual void DeleteThis();
    unsigned refCount;
};

class CombatObjectBase : public NiRefObject {
public:
    virtual ~CombatObjectBase();
};

class CombatObjectSaveLoadManager;
class BGSLoadGameBuffer;
template<class T, class Manager, class Save, class Load>
class CombatObjectT : public CombatObjectBase {};
class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {};

struct AITimer {
    float fStartTime, fTargetTime;
    AITimer() : fStartTime(-FLT_MAX), fTargetTime(-FLT_MAX) {}
};

template<class T>
class NiPointer {
    T* ptr;
public:
    NiPointer() : ptr(nullptr) {}
};
class CombatPathController;
class CombatPath : public CombatObject {
    unsigned hActor, eState, eLastState, eSpeed;
    AITimer RetryTimer, WaitTimer;
    NiPointer<CombatPathController> spPathController;
    unsigned Flags;
public:
    CombatPath() : hActor(0), Flags(0) {}
};

class CombatPathingGoalPolicyAvoidThreat {
    CombatPathingRequest* pRequest;
    float fCurrentThreatScore, fActorHealth;
public:
    CombatPathingGoalPolicyAvoidThreat() : pRequest(nullptr) {}
};
class CombatNavmeshSearch;
class CombatPathingSearchPolicyStandard {
public:
    CombatPathingSearchPolicyStandard()
        : pState(0), pRequest(0), bBackwardSearch(false), bLargeActor(false),
          bCanWalk(true), bCanSwim(false), bCanFloat(false) {}
    CombatNavmeshSearch* pState;
    CombatPathingRequest* pRequest;
    bool bBackwardSearch, bLargeActor, bCanWalk, bCanSwim, bCanFloat;
};


typedef CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone> AvoidThreatPath;

template<class Base>
class IBSTCreator {
public:
    virtual ~IBSTCreator();
    virtual Base* Create() const = 0;
};

template<class Derived, class Base>
class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template<>
// src: PC_PDB_2019 0x1410ebc10
CombatObjectBase* BSTDerivedCreator<AvoidThreatPath, CombatObjectBase>::Create() const {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(AvoidThreatPath), 0, false);
    return new (storage) AvoidThreatPath;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPath_CombatPathingGoalPolicyAvoidThreat_CombatPathDestinationNone

// @f4 0x1410ebcc0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathingRequestGeneric_CombatPathingGoalPolicyAvoidThreat {
struct MemoryManager;
struct PathingTarget;
struct ThreatData;

struct AvoidThreatRequest
{
    const void* dispatch;
    std::aligned_storage<0x160, 8>::type baseRequest;
    PathingTarget* target;
    uint64_t goalConfiguration;
    ThreatData* threats;
    struct SearchState
    {
        void* context;
        uint32_t flags;
        bool hasGoal;

        void Initialize()
        {
            context = nullptr;
            hasGoal = false;
            flags = 0x10000;
        }
    };
    SearchState search;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern const void* const CombatPathingRequestGeneric_vftable_CombatPathingGoalPolicyAvoidThreat[];

void MemoryManager_UpdateInitState(MemoryManager*, int32_t* state);
void* MemoryManager_Allocate(MemoryManager*, size_t bytes, uint32_t alignment, bool aligned);
void CombatPathingRequest_ctor(AvoidThreatRequest* request);

AvoidThreatRequest* BSTDerivedCreator_Create_CombatPathingRequestGeneric_CombatPathingGoalPolicyAvoidThreat()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    AvoidThreatRequest* request = static_cast<AvoidThreatRequest*>(
        MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(AvoidThreatRequest), 0, false));
    if (request)
    {
        CombatPathingRequest_ctor(request);
        request->dispatch = CombatPathingRequestGeneric_vftable_CombatPathingGoalPolicyAvoidThreat;
        request->target = nullptr;
        request->threats = nullptr;
        request->search.Initialize();
        return request;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathingRequestGeneric_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410ebd50  game/ai/combat/combatpathingrequestgeneric.h:63
namespace ns_CombatPathingRequestGeneric_CreateBuilder_CombatPathingGoalPolicyAvoidThreat {
class CombatPathBuilder;
class BSPathingSolution;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCountPolicy> class BSTSmartPointer;
typedef BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> PathingSolutionPtr;

class CombatPathingGoalPolicyAvoidThreat;
class CombatPathingSearchPolicyStandard;

template <class GoalPolicy, class SearchPolicy> class CombatPathingRequestGeneric {
public:
    virtual CombatPathBuilder* CreateBuilder(const PathingSolutionPtr& solution);
};

typedef CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard> Request;

namespace CombatPathBuilderUtilities {
    template <class RequestType, class GoalPolicy, class SearchPolicy>
    CombatPathBuilder* CreateBuilder(RequestType* request, const PathingSolutionPtr& solution);
}

extern "C" CombatPathBuilder* CombatPathBuilderUtilities_CreateBuilder_CombatBehaviorAvoidThreat_2(Request* request, const PathingSolutionPtr& solution);

struct BuilderFlags {
    unsigned int bits;
    bool useStandardGoal() const { return (bits >> 1) & 1; }
    bool finishedBuilding() const { return (bits & 1) != 0; }
};

// src: PC_PDB_2019 0x1410ebd50
template <>
CombatPathBuilder* CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>::CreateBuilder(
    const PathingSolutionPtr& arspSolution)
{
    const BuilderFlags& flags = *reinterpret_cast<const BuilderFlags*>(reinterpret_cast<const char*>(this) + 0x144);
    bool standard = flags.useStandardGoal();
    if (standard && !flags.finishedBuilding())
        standard = false;
    if (standard)
        return CombatPathBuilderUtilities_CreateBuilder_CombatBehaviorAvoidThreat_2(this, arspSolution);
    return CombatPathBuilderUtilities::CreateBuilder<Request, CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>(this, arspSolution);
}
}   // namespace ns_CombatPathingRequestGeneric_CreateBuilder_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410ebd70  game/ai/combat/CombatPathBuilder.inl:162
namespace ns_CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyAvoidThreat {
// CombatPathBuilderT, virtual slot 6: makes the navmesh search for this
// builder. Mode 0 makes the plain search; modes 1-3 make the tunnel search.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
// vtable of CombatNavmeshSearchTunnel<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>
extern char CombatNavmeshSearchTunnel_vftable_CombatPathingGoalPolicyAvoidThreat;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct CombatPathingRequest
{
    char pad[0x144];
    int Flags;
};

struct PathBuilder_CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyAvoidThreat
{
    void* vtbl;
    CombatPathingRequest* owner;
};

struct CombatNavmeshSearch
{
    void* vtbl;
};

void CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyAvoidThreat_CombatPathingSearchPolicyTunnel(void* memory, PathBuilder_CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyAvoidThreat* builder, CombatPathingRequest** owner);
CombatNavmeshSearch* CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyAvoidThreat_CombatPathingSearchPolicyStandard(void* memory, PathBuilder_CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyAvoidThreat* builder, CombatPathingRequest** owner);

CombatNavmeshSearch* CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyAvoidThreat(PathBuilder_CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyAvoidThreat* self)
{
    switch ((self->owner->Flags >> 30) & 3)
    {
    case 0:
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x1f8, 0, false);
            if (memory)
                return CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyAvoidThreat_CombatPathingSearchPolicyStandard(memory, self, &self->owner);
            return 0;
        }
    case 1:
    case 2:
    case 3:
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            CombatNavmeshSearch* search = (CombatNavmeshSearch*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x200, 0, false);
            if (search)
            {
                CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyAvoidThreat_CombatPathingSearchPolicyTunnel(search, self, &self->owner);
                search->vtbl = &CombatNavmeshSearchTunnel_vftable_CombatPathingGoalPolicyAvoidThreat;
                return search;
            }
            return 0;
        }
    }
    return 0;
}
}   // namespace ns_CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410ec550  game/ai/combat/CombatPath.h:478
namespace ns_CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyAvoidThreat {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t      MemoryManager_Instance_uiinitFence; // 2 once the heap is initialised

void  MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state) throw();
void* MemoryManager_Allocate(MemoryManager* manager, uint64_t size, uint32_t alignment, bool aligned) throw();

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// src: reasoned (a reference-counted job object, deleting destructor in slot 0)
struct CombatPathingRequest
{
    virtual void DeleteThis(uint32_t free); // slot 0

    volatile long refCount; // 0x08
};

CombatPathingRequest* CombatPathingRequestGeneric_ctor_CombatBehaviorAvoidThreat(void* memory, void* settings, void* target); // constructs the job in place

// src: reasoned
struct Owner_1410ec550
{
    CombatPathingRequest* CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyAvoidThreat();

    CombatPathingRequest* job;          // 0x00
    uint8_t        settings[0x10]; // 0x08
    uint8_t        target[0x10];   // 0x18
};

// Creates a new job from the owner's settings, makes it the current job and returns it.
CombatPathingRequest* Owner_1410ec550::CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyAvoidThreat()
{
    void* memory = MemoryManager_Allocate(&MemoryManager::GetSingleton(), 0x190, 0, false);
    CombatPathingRequest* created = memory ? CombatPathingRequestGeneric_ctor_CombatBehaviorAvoidThreat(memory, settings, target) : NULL;
    CombatPathingRequest* old = job;
    if (created != old)
    {
        if (created)
            _InterlockedIncrement(&created->refCount);
        job = created;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            old->DeleteThis(1);
    }
    return job;
}
}   // namespace ns_CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410ec5e0  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatBehaviorAvoidThreat {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyAvoidThreat(void*);

void CombatPathT_CreateRequest_CombatBehaviorAvoidThreat(Object* apArg1)
{
    CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyAvoidThreat(&apArg1->md0);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatBehaviorAvoidThreat

// @f4 0x1410ec5f0  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyAvoidThreat(void*);

void CombatPathT_CreateRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat(Object* apArg1)
{
    CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyAvoidThreat(&apArg1->m98);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410ec600  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyAvoidThreat(void*);

void CombatPathT_CreateRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat(Object* apArg1)
{
    CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyAvoidThreat(&apArg1->m78);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410ec610  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyAvoidThreat(void*);

void CombatPathT_CreateRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat(Object* apArg1)
{
    CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyAvoidThreat(&apArg1->m40);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410ec620  game/ai/combat/CombatBlackboard.inl:706
namespace ns_CombatBehaviorStaticBlackboardBase_DeallocateBuffer_CombatBehaviorContextAvoidThreat {
// Does nothing (an empty override or callback).
void CombatBehaviorStaticBlackboardBase_DeallocateBuffer_CombatBehaviorContextAvoidThreat()
{
}
}   // namespace ns_CombatBehaviorStaticBlackboardBase_DeallocateBuffer_CombatBehaviorContextAvoidThreat

// @f4 0x1410ec630  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorAvoidThreat(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1410ec650  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorAvoidThreat {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorAvoidThreat(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorAvoidThreat
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1410ec670  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1410ec690  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatPath_CombatPathingGoalPolicyAvoidThreat_CombatPathDestinationNone {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPath_CombatPathingGoalPolicyAvoidThreat_CombatPathDestinationNone(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPath_CombatPathingGoalPolicyAvoidThreat_CombatPathDestinationNone
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1410ec6b0  bssystem/bstcreatefactory.h:111
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingRequest_DESTRUCTOR_DECLARED
#define BSPathingRequest_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathingRequestGeneric_CombatPathingGoalPolicyAvoidThreat(void*, BSPathingRequest* product)
{
    delete product;
}
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

// @f4 0x1410ec6d0  game/ai/combat/CombatBehaviorContext.h:54
// Does nothing (an empty override or callback).
void CombatBehaviorContext_CombatBehaviorContextAvoidThreat_Enter()
{
}

// @f4 0x1410ec6e0  game/ai/combat/CombatBehaviorTreeNode.inl:214
namespace ns_CombatBehaviorTreeConditionalNode_Enter_CombatBehaviorContextAvoidThreat {
typedef uint64_t code_t(...);


extern __declspec(thread) uint8_t CombatBehaviorController_pCurrentThread;
void CombatBehaviorThread_Ascend(int64_t a1);
void CombatBehaviorThread_Descend_uint(int64_t a1,uint32_t a2);

void CombatBehaviorTreeConditionalNode_Enter_CombatBehaviorContextAvoidThreat(int64_t self,int64_t apThread)
{
  int64_t l1;
  int64_t *pl2;
  char c3;
  int64_t *pl4;

  l1 = *(int64_t *) ((int64_t)&CombatBehaviorController_pCurrentThread);
  pl2 = *(int64_t **)(l1 + 0x128);
  pl4 = pl2 + 3;
  if ((*(uint32_t *)(pl2 + 2) & 0x80000000) == 0) {
    pl4 = (int64_t *)(*(int64_t **)(l1 + 0x128))[3];
  }
  c3 = (char)((**(code_t **)(self + 0x28)) ((uint64_t)*(uint32_t *)(pl4 + (uint64_t)*(uint32_t *)(l1 + 0x130) * 2 + 1) + *(*(int64_t **)(l1 + 0x128))));
  if (c3 != '\0') {
    CombatBehaviorThread_Descend_uint(apThread,0);
    return;
  }
  if (*(char *)(self + 0x30) != '\0') {
    *(uint32_t *)&((fields::CombatBehaviorThread *)apThread)->eStatus = 1;
  }
  CombatBehaviorThread_Ascend(apThread);
  return;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_Enter_CombatBehaviorContextAvoidThreat

// @f4 0x1410ec840  game/ai/combat/CombatBehaviorTreeNode.inl:107
namespace ns_CombatBehaviorTreeNodeObject1_Enter_CombatBehaviorResetResource {
struct CombatBehaviorThread;
struct Object;

struct CombatBehaviorThread
{
	unsigned __int64 Stack_pBuffer;
	char pad08[0x4];
	unsigned int Stack_uiSize;
	char pad10[0x110];
	unsigned int uiStackPosition;
};

struct Object
{
	char pad00[0x28];
	Member28_Object k28;
};

void CombatBehaviorStack_CheckBuffer(CombatBehaviorThread*, unsigned int);
void CombatBehaviorResetResource_ctor(unsigned __int64, void*);
void CombatBehaviorResetResource_Enter(unsigned __int64);

void CombatBehaviorTreeNodeObject1_Enter_CombatBehaviorResetResource(Object* apThis, CombatBehaviorThread* apThread)
{
	unsigned int v0 = apThread->Stack_uiSize + 8;
	CombatBehaviorStack_CheckBuffer(apThread, v0);
	unsigned int v1 = apThread->Stack_uiSize;
	apThread->Stack_uiSize = v0;
	unsigned __int64 v2 = (unsigned __int64)v1 + apThread->Stack_pBuffer;
	if ((v2))
	{
	CombatBehaviorResetResource_ctor(v2, &apThis->k28);
	}
	CombatBehaviorResetResource_Enter((unsigned __int64)apThread->uiStackPosition + apThread->Stack_pBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObject1_Enter_CombatBehaviorResetResource

// @f4 0x1410ec8a0  game/ai/combat/CombatBehaviorTreeNode.inl:95
namespace ns_CombatBehaviorTreeNodeObject_Enter_CombatBehaviorImmediateFallbackSelector {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    // Makes room for bytes (rounded up to 4) on top of the stack; returns where they start.  src: reasoned
    void* Allocate(uint32_t bytes)
    {
        uint32_t newSize = size + ((bytes + 3) & ~3u);
        CombatBehaviorStack_CheckBuffer(newSize);
        uint32_t offset = size;
        size = newSize;
        return buffer + offset;
    }

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::SetFailed(bool)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_SetFailed(bool failed);
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Descend_uint(uint32_t child);
    // CombatBehaviorThread::Ascend(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Ascend();

    // The running node's object.  src: reasoned
    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }

    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    uint32_t objectOffset;  // src: reasoned (where the running node's object starts)
};

// The behavior thread this game thread is running.  src: reasoned (thread-local)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// The game time.  src: reasoned (a .data float read as "now" by several behaviors)
extern float AITimer_fTimer;

// Picks the next child.  src: modding community (Buffout 4 PDB)
class NextChildSelector {
};

// A selector that falls back to the next child at once.  src: RTTI (name); layout src: reasoned (0x10 bytes)
template <class Selector>
class CombatBehaviorImmediateFallbackSelector {
public:
    CombatBehaviorImmediateFallbackSelector() : child(-1), startTime(AITimer_fTimer), count(0) {}

    // CombatBehaviorFallbackSelector<NextChildSelector>::Enter(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorFallbackSelector_NextChildSelector_Enter();
    void Enter() { CombatBehaviorFallbackSelector_NextChildSelector_Enter(); }

    uint32_t unset;  // src: reasoned (not set by the constructor)
    uint32_t child;  // src: reasoned (-1: none)
    float startTime;  // src: reasoned (now)
    uint32_t count;  // src: reasoned (0)
};

// A tree node that keeps a behavior object on the thread's stack.  src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject {
public:
    void Enter(CombatBehaviorThread* thread);
};

// Enters the node: makes its behavior object on top of the thread's stack and starts it.  src: modding community
// (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorImmediateFallbackSelector<NextChildSelector>>::Enter(CombatBehaviorThread* thread)
{
    new (thread->stack.Allocate(sizeof(CombatBehaviorImmediateFallbackSelector<NextChildSelector>))) CombatBehaviorImmediateFallbackSelector<NextChildSelector>;
    thread->GetObject<CombatBehaviorImmediateFallbackSelector<NextChildSelector>>()->Enter();
}
}   // namespace ns_CombatBehaviorTreeNodeObject_Enter_CombatBehaviorImmediateFallbackSelector

// @f4 0x1410ec900  game/ai/combat/CombatBehaviorTreeNode.inl:95
namespace ns_CombatBehaviorTreeNodeObject_Enter_CombatNewThreatEvent {
// Stand-in for the event waiter's sink member; its constructor is CombatBehaviorEventSink_ctor_CombatNewThreatEvent.
class EventSink_CombatBehaviorEventSink_ctor_CombatNewThreatEvent
{
public:
    EventSink_CombatBehaviorEventSink_ctor_CombatNewThreatEvent() throw();
};

// src: RTTI (CombatBehaviorTreeNodeObject<CombatBehaviorWaitForEvent<CombatNewThreatEvent>>, virtual slot 2)
struct WaitForEvent_1410ec900
{
    WaitForEvent_1410ec900() throw() : state(3) {}

    char tag;                         // 0x00
    EventSink_CombatBehaviorEventSink_ctor_CombatNewThreatEvent sink;     // 0x01
    uint32_t state;                   // 0x04
};

struct CombatBehaviorThread
{
    char* Stack_pBuffer;                       // 0x000
    uint32_t Stack_uiBufferSize;
    uint32_t Stack_uiSize;                     // 0x00C
    char pad010[0x120 - 0x10];
    uint32_t uiStackPosition;                   // 0x120
};

struct CombatContext_1410ec900
{
    char pad000[0x150];
    uint32_t flags;                   // 0x150
};

extern __declspec(thread) CombatContext_1410ec900* CombatBehaviorController_pCurrentThread;

void CombatBehaviorStack_CheckBuffer(CombatBehaviorThread* stack, uint32_t size);

// Pushes a new wait-for-new-threat behavior, flags the current frame (4) and the thread's combat context (1).
void CombatBehaviorTreeNodeObject_Enter_CombatNewThreatEvent(void* node, CombatBehaviorThread* apThread)
{
    uint32_t top = apThread->Stack_uiSize + sizeof(WaitForEvent_1410ec900);
    CombatBehaviorStack_CheckBuffer(apThread, top);
    uint32_t offset = apThread->Stack_uiSize;
    apThread->Stack_uiSize = top;
    new (apThread->Stack_pBuffer + offset) WaitForEvent_1410ec900;
    *(uint32_t*)(apThread->Stack_pBuffer + apThread->uiStackPosition + 4) |= 4;
    CombatBehaviorController_pCurrentThread->flags |= 1;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_Enter_CombatNewThreatEvent

// @f4 0x1410ec980  game/ai/combat/CombatBehaviorTreeNode.inl:95
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorAvoidThreat_Enter {
extern "C" void CombatBehaviorStack_CheckBuffer(uint64_t, uint32_t);
extern "C" void CombatBehaviorAvoidThreat_Enter(uint64_t);

struct Words_1410ec980
{
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
};

struct Quads_1410ec980
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

void CombatBehaviorTreeNodeObject_CombatBehaviorAvoidThreat_Enter(uint64_t self, int64_t* apThread)
{
    uint32_t stack_uiSize;
    int value3;

    value3 = *(int *)&((fields::CombatBehaviorThread *)apThread)->Stack_uiSize + 0x30;
    CombatBehaviorStack_CheckBuffer((uint64_t)(apThread), (uint32_t)(value3));
    stack_uiSize = ((fields::CombatBehaviorThread *)apThread)->Stack_uiSize;
    *(int *)&((fields::CombatBehaviorThread *)apThread)->Stack_uiSize = value3;
    uint64_t base = (uint64_t)stack_uiSize + *apThread;
    if (base != 0) {
        Quads_1410ec980* quads = (Quads_1410ec980*)base;
        Words_1410ec980* words = (Words_1410ec980*)(base + 0x18);
        words->unk18 = 0xff7fffff;
        words->unk1c = 0xff7fffff;
        quads->unk00 = 0;
        words->unk20 = 0xff7fffff;
        words->unk24 = 0xff7fffff;
        quads->unk08 = 0;
        words->unk28 = 0;
        quads->unk10 = 0;
    }
    CombatBehaviorAvoidThreat_Enter((uint64_t)((uint64_t)*(uint32_t *)(apThread + 0x24) + *apThread));
    return;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorAvoidThreat_Enter

// @f4 0x1410ec9f0  game/ai/combat/CombatBehaviorTreeNode.inl:95
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorAvoidThreatCover_Enter {
void CombatBehaviorStack_CheckBuffer(void* object, int value);
void CombatBehaviorAvoidThreatCover_Enter(void* pointer);

struct Element
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint32_t unknown010;
    uint32_t unknown014;
};

struct CombatBehaviorThread
{
    uint8_t* Stack_pBuffer;
    uint8_t unknown008[4];
    uint32_t Stack_uiSize;
    uint8_t unknown010[0x110];
    uint32_t uiStackPosition;
};

void CombatBehaviorTreeNodeObject_CombatBehaviorAvoidThreatCover_Enter(void* context, CombatBehaviorThread* apThread)
{
    uint32_t nextOffset = apThread->Stack_uiSize + 0x18;
    CombatBehaviorStack_CheckBuffer(apThread, nextOffset);
    uint32_t currentOffset = apThread->Stack_uiSize;
    apThread->Stack_uiSize = nextOffset;
    Element* element = (Element*)(apThread->Stack_pBuffer + currentOffset);
    if (element != nullptr)
    {
        element->unknown010 = 0xff7fffff;
        element->unknown014 = 0xff7fffff;
        element->unknown000 = 0;
        element->unknown008 = 0;
    }
    CombatBehaviorAvoidThreatCover_Enter(apThread->Stack_pBuffer + apThread->uiStackPosition);
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorAvoidThreatCover_Enter

// @f4 0x1410eca50  game/ai/combat/CombatBehaviorTreeNode.inl:95
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorDodgeThreat_Enter {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    // Makes room for bytes (rounded up to 4) on top of the stack; returns where they start.  src: reasoned
    void* Allocate(uint32_t bytes)
    {
        uint32_t newSize = size + ((bytes + 3) & ~3u);
        CombatBehaviorStack_CheckBuffer(newSize);
        uint32_t offset = size;
        size = newSize;
        return buffer + offset;
    }

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::SetFailed(bool)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_SetFailed(bool failed);
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Descend_uint(uint32_t child);
    // CombatBehaviorThread::Ascend(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Ascend();

    // The running node's object.  src: reasoned
    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }

    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    uint32_t objectOffset;  // src: reasoned (where the running node's object starts)
};

// The behavior thread this game thread is running.  src: reasoned (thread-local)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// A time in the combat code; it starts as never.  src: reasoned
struct CombatTime {
    CombatTime() : time(-FLT_MAX) {}

    float time;
};

// A pointer that starts empty.  src: reasoned
struct CombatPointer {
    CombatPointer() : object(0) {}

    void* object;
};

// A behavior that dodges a threat.  src: RTTI (name); layout src: reasoned
class CombatBehaviorDodgeThreat {
public:
    CombatBehaviorDodgeThreat() : time1(-FLT_MAX), time2(-FLT_MAX), time3(-FLT_MAX), time4(-FLT_MAX) {}

    // CombatBehaviorDodgeThreat::Enter(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorDodgeThreat_Enter();
    void Enter() { CombatBehaviorDodgeThreat_Enter(); }

    CombatPointer first;
    CombatPointer second;
    CombatPointer third;
    float time1;
    float time2;
    float time3;
    float time4;
};

// A tree node that keeps a behavior object on the thread's stack.  src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject {
public:
    void Enter(CombatBehaviorThread* thread);
};

// Enters the node: makes its behavior object on top of the thread's stack and starts it.  src: modding community
// (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorDodgeThreat>::Enter(CombatBehaviorThread* thread)
{
    new (thread->stack.Allocate(sizeof(CombatBehaviorDodgeThreat))) CombatBehaviorDodgeThreat;
    thread->GetObject<CombatBehaviorDodgeThreat>()->Enter();
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorDodgeThreat_Enter

// @f4 0x1410ecac0  game/ai/combat/CombatBehaviorTreeNode.inl:95
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorEvadeThreat_Enter {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    // Makes room for bytes (rounded up to 4) on top of the stack; returns where they start.  src: reasoned
    void* Allocate(uint32_t bytes)
    {
        uint32_t newSize = size + ((bytes + 3) & ~3u);
        CombatBehaviorStack_CheckBuffer(newSize);
        uint32_t offset = size;
        size = newSize;
        return buffer + offset;
    }

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::SetFailed(bool)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_SetFailed(bool failed);
    // CombatBehaviorThread::Ascend(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Ascend();

    // The running node's object.  src: reasoned
    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }

    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    uint32_t objectOffset;  // src: reasoned (where the running node's object starts)
};

// The behavior thread this game thread is running.  src: reasoned (thread-local)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// A behavior that evades a threat.  src: RTTI (name); layout src: reasoned (0x18 bytes, cleared)
class CombatPath;
class BSPathingRequest;
class CombatAimController;
class CombatBehaviorEvadeThreat {
public:
    CombatBehaviorEvadeThreat() : first(0), second(0), third(0) {}

    // CombatBehaviorEvadeThreat::Enter(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorEvadeThreat_Enter();
    void Enter() { CombatBehaviorEvadeThreat_Enter(); }

    CombatPath* first;  // src: reasoned (three values, cleared)
    BSPathingRequest* second;
    CombatAimController* third;
};

// A tree node that keeps a behavior object on the thread's stack.  src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject {
public:
    void Enter(CombatBehaviorThread* thread);
};

// Enters the node: makes its behavior object on top of the thread's stack and starts it.  src: modding community
// (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorEvadeThreat>::Enter(CombatBehaviorThread* thread)
{
    new (thread->stack.Allocate(sizeof(CombatBehaviorEvadeThreat))) CombatBehaviorEvadeThreat;
    thread->GetObject<CombatBehaviorEvadeThreat>()->Enter();
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorEvadeThreat_Enter

// @f4 0x1410ecb40  game/ai/combat/CombatBehaviorTreeNode.inl:332
namespace ns_CombatBehaviorTreeCreateContextNode_EnterContext_CombatBehaviorContextAvoidThreat {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        // The object, or none when the pointer has no stack.  src: reasoned
        template <class T>
        T* Get() const { return stack ? reinterpret_cast<T*>(stack->buffer + offset) : 0; }

        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    // Puts a copy of value on top of the stack.  src: reasoned
    template <class T>
    void Push(const T& value)
    {
        uint32_t newSize = size + sizeof(T);
        CombatBehaviorStack_CheckBuffer(newSize);
        T* slot = reinterpret_cast<T*>(buffer + size);
        size = newSize;
        *slot = value;
    }

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorTreeNode;
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Descend_uint(uint32_t child);

    CombatBehaviorStack stack;
    uint8_t pad010[0x108];
    uint32_t lastObjectOffset;  // src: reasoned (the new context is the object at this offset minus one)
    uint8_t pad11c[0xC];
    CombatBehaviorStack::ObjectPtr context;
    CombatBehaviorTreeNode* activeNode;  // src: reasoned (compared before and after the context's Enter)
    uint8_t pad140[0x8];
    uint32_t state;  // src: reasoned (1: do not descend)
};

// The context CombatBehaviorContextAvoidThreat behaviors run in.  src: RTTI
class CombatBehaviorContextAvoidThreat {
public:
    // Nothing to do here for this context.  src: reasoned
    void Enter() {}
    // Nothing to do here for this context.  src: reasoned
    void Update() {}
};

// A tree node that makes a new context for its children.  src: RTTI
template <class Context>
class CombatBehaviorTreeCreateContextNode {
public:
    void EnterContext(CombatBehaviorThread* thread, CombatBehaviorStack::ObjectPtr object);
};

// Saves the thread's context and makes the newest stack object the context. The context starts; unless that changed
// the thread's node, it updates once and the thread enters the first child.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextAvoidThreat>::EnterContext(CombatBehaviorThread* apThread, CombatBehaviorStack::ObjectPtr apContextPtr)
{
    apThread->stack.Push(apThread->context);
    CombatBehaviorStack::ObjectPtr newContext = { &apThread->stack, apThread->lastObjectOffset - 1 };
    apThread->context = newContext;
    void* node = apThread->activeNode;
    CombatBehaviorContextAvoidThreat* context = apContextPtr.Get<CombatBehaviorContextAvoidThreat>();
    context->Enter();
    if (node == apThread->activeNode) {
        context->Update();
        if (apThread->state != 1) {
            apThread->CombatBehaviorThread_Descend_uint(0);
        }
    }
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_EnterContext_CombatBehaviorContextAvoidThreat

// @f4 0x1410ecbc0  game/ai/combat/CombatBehaviorFlowControl.inl:329
namespace ns_CombatBehaviorEventSink_EvalBehaviorFunction_CombatNewThreatEvent {
struct BehaviorContext;


AutoSetCurrentCombatBehaviorThread* AutoSetCurrentCombatBehaviorThread_ctor(AutoSetCurrentCombatBehaviorThread* scope, BehaviorContext* context);
void AutoSetCurrentCombatBehaviorThread_dtor(AutoSetCurrentCombatBehaviorThread* scope);
void CombatBehaviorThread_Resume(BehaviorContext* context);

extern __declspec(thread) BehaviorContext* CombatBehaviorController_pCurrentThread;

struct NodeState
{
    uint32_t unk00;
    uint32_t flags;

    bool IsPending() const { return (flags >> 2) & 1; }
};

struct CombatPtr
{
    BehaviorContext* pPointer;   // 00
    int32_t uiOffset;             // 08

    NodeState* CombatPtr_GetObjectA();
    void CombatBehaviorEventSink_EvalBehaviorFunction_CombatNewThreatEvent();
};

void CombatPtr::CombatBehaviorEventSink_EvalBehaviorFunction_CombatNewThreatEvent()
{
    AutoSetCurrentCombatBehaviorThread scope;
    AutoSetCurrentCombatBehaviorThread_ctor(&scope, pPointer);
    NodeState* state = CombatPtr_GetObjectA();
    if (state->IsPending())
    {
        state->flags &= ~4u;
        CombatBehaviorThread_Resume(CombatBehaviorController_pCurrentThread);
    }
    AutoSetCurrentCombatBehaviorThread_dtor(&scope);
}
}   // namespace ns_CombatBehaviorEventSink_EvalBehaviorFunction_CombatNewThreatEvent

// @f4 0x1410ecc40  game/ai/combat/CombatBehaviorTreeNode.inl:297
namespace ns_CombatBehaviorTreeCreateContextNode_Exit_CombatBehaviorContextAvoidThreat {
struct CombatBehaviorThread
{
    char* Stack_pBuffer;
    uint32_t Stack_uiBufferSize;
    uint32_t Stack_uiSize;
    uint64_t unk10;
    uint64_t StackFrameArray_ExtendedBuffer_Core_Buffer;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t ContextPtr_pThread;
    uint64_t second130;
};

struct StackEntry_1410ecc40
{
    uint64_t first;
    uint64_t second;
};

struct SingletonArray_1410effb0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    unsigned int uiCount;
};

extern "C" SingletonArray_1410effb0* BSTSingletonImplicit_QInstance_CombatBehaviorContextAvoidThreat() throw();
extern "C" void CombatBehaviorContextAvoidThreat_dtor(void*) throw();

// src: PC_PDB_2019 0x1410ecc40
void CombatBehaviorTreeCreateContextNode_Exit_CombatBehaviorContextAvoidThreat(void* apThis, CombatBehaviorThread* apThread)
{
    uint32_t old = apThread->Stack_uiSize;
    const StackEntry_1410ecc40* pOld = (const StackEntry_1410ecc40*)(apThread->Stack_pBuffer + (old - 16));
    uint64_t first = pOld->first;
    uint64_t second = pOld->second;
    apThread->Stack_uiSize = old - 16;

    SingletonArray_1410effb0* pSingleton = BSTSingletonImplicit_QInstance_CombatBehaviorContextAvoidThreat();
    uint32_t size = 8 + ((pSingleton->uiCount + 3) & 0xfffffffcu);
    CombatBehaviorContextAvoidThreat_dtor(apThread->Stack_pBuffer + (apThread->Stack_uiSize - size));
    apThread->Stack_uiSize -= (size + 3) & 0xfffffffcu;
    uint64_t& rFirst = apThread->ContextPtr_pThread;
    uint64_t& rSecond = apThread->second130;
    rFirst = first;
    rSecond = second;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_Exit_CombatBehaviorContextAvoidThreat

// @f4 0x1410eccc0  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_Exit_CombatBehaviorImmediateFallbackSelector {
// Evaluation stack of the combat behavior tree interpreter: a base pointer and a
// byte offset marking the current top of the stack.
struct CombatBehaviorThread {
    void* Stack_pBuffer;        // 0x00
    unsigned int Stack_uiBufferSize; // 0x08
    int Stack_uiSize;           // 0x0C
};

// Stand-in for the node object base of the immediate-fallback selector tree.
class CombatBehaviorTreeNodeObjectBase {
public:
    virtual void CombatBehaviorTreeNodeObjectBase_Exit_CombatBehaviorImmediateFallbackSelector(CombatBehaviorThread* stack);
};

// src: reasoned name - drops the top 16-byte frame from the evaluation stack.
void CombatBehaviorTreeNodeObjectBase::CombatBehaviorTreeNodeObjectBase_Exit_CombatBehaviorImmediateFallbackSelector(CombatBehaviorThread* apThread)
{
    apThread->Stack_uiSize -= 16;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Exit_CombatBehaviorImmediateFallbackSelector

// @f4 0x1410eccd0  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_Exit_CombatNewThreatEvent {
// A list of 8-byte items: a pointer to the item storage, an unused word, and the byte count.
struct WaitForEventItemList {
    uint8_t* items;
    uint32_t field_8;
    uint32_t byteCount;
};

void* CombatBehaviorWaitForEvent_CombatNewThreatEvent_scalar_deleting_dtor(void* item, uint32_t flags);

// Removes the last 8-byte item from the list, passes it to CombatBehaviorWaitForEvent_CombatNewThreatEvent_scalar_deleting_dtor, and returns that call's result.
void* CombatBehaviorTreeNodeObjectBase_Exit_CombatNewThreatEvent(void*, WaitForEventItemList* apThread) {
    uint32_t lastOffset = apThread->byteCount - 8;
    void* result = CombatBehaviorWaitForEvent_CombatNewThreatEvent_scalar_deleting_dtor(apThread->items + lastOffset, 0);
    apThread->byteCount -= 8;
    return result;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Exit_CombatNewThreatEvent

// @f4 0x1410ecd00  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAvoidThreat_Exit {
// A node carrying a block-relative pointer: the base at +0, the byte offset at +0x120.  src: reasoned name
struct CombatBehaviorThread {
    char* Stack_pBuffer;             // 0x00
    uint8_t pad008[0x118];  // 0x08
    uint32_t uiStackPosition;        // 0x120
};

extern "C" void CombatBehaviorAvoidThreatBase_Exit(void* data);
extern "C" void CombatBehaviorStack_Deallocate_CombatBehaviorAvoidThreat(void* node);

// Resolves the node's relative pointer, hands the result to the reader and then
// re-evaluates the node itself.  src: reasoned name
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorAvoidThreat_Exit(void* self, CombatBehaviorThread* apThread)
{
    CombatBehaviorAvoidThreatBase_Exit(apThread->Stack_pBuffer + apThread->uiStackPosition);
    CombatBehaviorStack_Deallocate_CombatBehaviorAvoidThreat(apThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAvoidThreat_Exit

// @f4 0x1410ecd30  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAvoidThreatCover_Exit {
class CombatBehaviorThread {
public:
    unsigned char* stack;
    unsigned capacity, size;
    unsigned char executionState[0x110];
    unsigned currentFrame;
};


class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
    long uiRefCount;

};

template <class T>
class IntrusivePointer {
    T* ptr;
public:
    ~IntrusivePointer() throw()
    {
        if (ptr)
            ptr->DecRefCount();
    }
};

template <>
IntrusivePointer<BSPathingRequest>::~IntrusivePointer() throw()
{
    BSPathingRequest* reference = ptr;
    if (reference && !_InterlockedDecrement(&reference->uiRefCount))
        delete reference;
}

class CombatBehaviorAvoidThreatCover {
public:
    IntrusivePointer<NiRefObject> object;
    IntrusivePointer<BSPathingRequest> cover;
    unsigned __int64 state;
};

extern void CombatBehaviorAvoidThreatBase_Exit(CombatBehaviorAvoidThreatCover*);

template <class T>
class CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
public:
    virtual void Exit(CombatBehaviorThread* apThread) const;
};

template <>
// src: PC_PDB_2019 0x1410ecd30
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorAvoidThreatCover>::Exit(CombatBehaviorThread* apThread) const
{
    CombatBehaviorAvoidThreatBase_Exit(reinterpret_cast<CombatBehaviorAvoidThreatCover*>(apThread->stack + apThread->currentFrame));
    const unsigned frameSize = sizeof(CombatBehaviorAvoidThreatCover);
    CombatBehaviorAvoidThreatCover* frame = reinterpret_cast<CombatBehaviorAvoidThreatCover*>(
        apThread->stack + (apThread->size - frameSize));
    frame->~CombatBehaviorAvoidThreatCover();
    apThread->size -= frameSize;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAvoidThreatCover_Exit

// @f4 0x1410ecda0  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorDodgeThreat_Exit {
uint64_t CombatBehaviorAvoidThreatBase_Exit(uint64_t);
uint64_t CombatBehaviorStack_Deallocate_CombatBehaviorDodgeThreat(uint64_t);

uint64_t CombatBehaviorTreeNodeObjectBase_CombatBehaviorDodgeThreat_Exit(uint64_t self, uint64_t apThread)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(apThread + 0x120);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(apThread);
    CombatBehaviorAvoidThreatBase_Exit((static_cast<uint64_t>(value1) + value2));
    return CombatBehaviorStack_Deallocate_CombatBehaviorDodgeThreat(apThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorDodgeThreat_Exit

// @f4 0x1410ecdd0  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorEvadeThreat_Exit {
// Points the buffer at the requested offset.  src: reasoned name
extern "C" void CombatBehaviorAvoidThreatBase_Exit(void* address);

// Finishes the operation on the buffer.  src: reasoned name
extern "C" void CombatBehaviorStack_Deallocate_CombatBehaviorEvadeThreat(void* buffer);

// The buffer: the block base at 0 and the current offset at 0x120.
// src: reasoned name
struct Buffer {
    uint8_t* base;      // 0x000
    uint8_t pad008[0x118];
    uint32_t offset;    // 0x120
};

// Moves the buffer to its stored offset and finishes it.
// src: reasoned name
void Buffer_Seek(void* unused, Buffer* apThread)
{
    CombatBehaviorAvoidThreatBase_Exit(apThread->base + apThread->offset);
    CombatBehaviorStack_Deallocate_CombatBehaviorEvadeThreat(apThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorEvadeThreat_Exit

// @f4 0x1410ece00  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorResetResource_Exit {


// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    uint8_t* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    // Stack offset of the current node's object.  src: reasoned
    uint32_t objectOffset;

    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }
};

// class key unknown (no RTTI)
class CombatBehaviorResetResource {
public:
    // The data it keeps on the behavior stack (8 bytes).  src: reasoned
    struct Context {
        NiPointer<NiRefObject> object00;
    };

    // CombatBehaviorResetResource::Exit  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorResetResource_Exit();
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void Exit(CombatBehaviorThread* thread);
};

// Leaves the current T and pops its data.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorResetResource>::Exit(CombatBehaviorThread* apThread)
{
    apThread->GetObject<CombatBehaviorResetResource>()->CombatBehaviorResetResource_Exit();
    CombatBehaviorStack& stack = apThread->stack;
    const uint32_t popped = (sizeof(CombatBehaviorResetResource::Context) + 3) & ~3u;
    CombatBehaviorResetResource::Context* context = reinterpret_cast<CombatBehaviorResetResource::Context*>(stack.buffer + (stack.size - popped));
    context->~Context();
    stack.size -= popped;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorResetResource_Exit

// @f4 0x1410ece40  game/ai/combat/CombatBehaviorContext.inl:35
namespace ns_CombatBehaviorContext_CombatBehaviorContextAvoidThreat_Fail {
struct ScrapStackEntry_1410ece40
{
    void* data;            // 00
    unsigned int offset;   // 08
    unsigned int pad0C;    // 0C
};

struct ScrapStackEntryArray_1410ece40
{
    unsigned int capacity;        // 00, high bit set while the entries are stored locally
    unsigned int pad04;           // 04
    union
    {
        ScrapStackEntry_1410ece40* heap;
        ScrapStackEntry_1410ece40 local[16];
    } storage;                    // 08
    unsigned int size;            // 108

    ScrapStackEntry_1410ece40* GetData() { return (capacity & 0x80000000) ? storage.local : storage.heap; }
    ScrapStackEntry_1410ece40& operator[](unsigned int i) { return GetData()[i]; }
};

struct CombatBehaviorThread
{
    char* Stack_pBuffer;                   // 000
    unsigned long long unk08;     // 008
    ScrapStackEntryArray_1410ece40 StackFrameArray; // 010
};

__declspec(thread) extern CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_SetFailed(CombatBehaviorThread* stack, bool flag);
void CombatBehaviorThread_Ascend(CombatBehaviorThread* stack);
void CombatBehaviorThread_Abort(CombatBehaviorThread* stack);

void CombatBehaviorContext_CombatBehaviorContextAvoidThreat_Fail(void* address)
{
    CombatBehaviorThread* stack = CombatBehaviorController_pCurrentThread;
    unsigned int index = stack->StackFrameArray.size - 1;
    if (stack->Stack_pBuffer + stack->StackFrameArray[index].offset == address)
    {
        CombatBehaviorThread_SetFailed(stack, true);
        CombatBehaviorThread_Ascend(stack);
    }
    else
    {
        CombatBehaviorThread_Abort(stack);
    }
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextAvoidThreat_Fail

// @f4 0x1410eceb0  game/ai/combat/CombatBlackboard.inl:568
namespace ns_CombatStaticBlackboardMemberArray_FindMember_CombatBehaviorContextAvoidThreat {
struct Entry;

struct EntryArray
{
    BSTArrayHeapAllocator storage;
    BSTArrayBase base;
};

bool FindCombatBlackboardMember(Entry* entry, void* key);

Entry* CombatStaticBlackboardMemberArray_FindMember_CombatBehaviorContextAvoidThreat(EntryArray* array, void* arName)
{
    uint32_t found = 0xFFFFFFFF;
    uint32_t count = array->base.size;
    for (uint32_t i = 0; i < count && found == 0xFFFFFFFF; ++i) {
        Entry** entries = static_cast<Entry**>(array->storage.data);
        if (FindCombatBlackboardMember(entries[i], arName)) {
            found = i;
        }
    }
    return found != 0xFFFFFFFF ? static_cast<Entry**>(array->storage.data)[found] : 0;
}
}   // namespace ns_CombatStaticBlackboardMemberArray_FindMember_CombatBehaviorContextAvoidThreat

// @f4 0x1410ecf30  game/ai/combat/CombatPathBuilder.inl:378
namespace ns_CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyAvoidThreat_CombatPathingSearchPolicyTunnel {
struct CombatPathingRequest
{
    virtual bool unk00();
    virtual bool GetType();
    virtual bool CopyTo();
    virtual bool Write();
    virtual bool Read();
    virtual bool CheckValid();
    virtual bool PrintDebugText();
    virtual bool UpdateRequest();
    virtual bool SetupSearch();
    virtual bool StartSearch();
    virtual bool Check(void* owner);
};

struct State
{
    char unk00[0x170];
    CombatPathingRequest* handler;
    char unk178[0x50];
    int status;
};

void CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyAvoidThreat_CombatPathingSearchPolicyTunnel(State* self)
{
    if (!self->handler->Check(self))
        self->status = 2;
}
}   // namespace ns_CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyAvoidThreat_CombatPathingSearchPolicyTunnel

// @f4 0x1410ecf60  game/ai/combat/CombatPathBuilder.inl:378
struct Virtual11
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual void F5();
	virtual void F6();
	virtual void F7();
	virtual void F8();
	virtual void F9();
	virtual bool F10(void* apArg);
};

void CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyAvoidThreat(char* apThis)
{
	if (!(*reinterpret_cast<Virtual11**>(apThis + 0x170))->F10(apThis))
		*reinterpret_cast<int*>(apThis + 0x1c8) = 2;
}

// @f4 0x1410ecf90  game/ai/combat/combatpathingrequestgeneric.inl:50
namespace ns_CombatPathingRequestGeneric_FinishedBuilding_CombatPathingGoalPolicyAvoidThreat {
void CombatPathingRequest_FinishedBuilding();

void CombatPathingRequestGeneric_FinishedBuilding_CombatPathingGoalPolicyAvoidThreat(void)
{
    CombatPathingRequest_FinishedBuilding();
    return;
}
}   // namespace ns_CombatPathingRequestGeneric_FinishedBuilding_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410ecfa0  game/ai/combat/CombatBehavior.h:60

struct ThreadState1410ecfa0 {
    char pad000[0x148];
    int32_t mode;  // 148
};

// The current thread's state object (thread-local).
extern __declspec(thread) ThreadState1410ecfa0* CombatBehaviorController_pCurrentThread;

// Whether the current thread's state is in mode 2.
bool CombatBehaviorAccessors::GetAborted()
{
    return CombatBehaviorController_pCurrentThread->mode == 2;
}


// @f4 0x1410ecfd0  game/ai/combat/CombatBehavior.h:51
namespace ns_CombatBehaviorAccessors_GetAttackerHandle {
extern __declspec(thread) uint64_t CombatBehaviorController_pCurrentThread;

uint64_t CombatBehaviorAccessors_GetAttackerHandle(uint64_t arg1)
{
    const uint64_t value251 = CombatBehaviorController_pCurrentThread;
    const uint64_t value291 = *reinterpret_cast<const uint64_t*>(value251 + 0x158);
    const uint64_t value361 = *reinterpret_cast<const uint64_t*>(value291 + 0x68);
    const uint32_t value401 = *reinterpret_cast<const uint32_t*>(value361 + 0x68);
    *reinterpret_cast<uint32_t*>(arg1) = value401;
    return arg1;
}
}   // namespace ns_CombatBehaviorAccessors_GetAttackerHandle

// @f4 0x1410ed010  game/ai/combat/CombatBlackboard.inl:714
void* CombatBehaviorStaticBlackboardBase_GetBuffer_CombatBehaviorContextAvoidThreat(void* value)
{
    return value;
}

// @f4 0x1410ed020  game/ai/combat/combatpathingrequestgeneric.h:62
namespace ns_CombatPathingRequestGeneric_GetBuilderType_CombatPathingGoalPolicyAvoidThreat {
void CombatPathBuilderUtilities_GetBuilderType_CombatPathingGoalPolicyAvoidThreat();

void CombatPathingRequestGeneric_GetBuilderType_CombatPathingGoalPolicyAvoidThreat(void)
{
    CombatPathBuilderUtilities_GetBuilderType_CombatPathingGoalPolicyAvoidThreat();
    return;
}
}   // namespace ns_CombatPathingRequestGeneric_GetBuilderType_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410ed030  game/ai/combat/CombatBehaviorContext.inl:48
// src: reasoned layout from this function: a 16-byte table entry (an offset at +8)
struct OffsetTableEntry {
    uint64_t unk00;    // 00
    uint32_t offset;   // 08
    uint32_t unk0C;    // 0C
};

// src: reasoned layout from this function: the table (a base, flags with 0x80000000 = entries stored in place at
// +0x18, else a pointer to them there)
struct OffsetTable {
    uint8_t* base;              // 00
    uint64_t unk08;             // 08
    uint32_t flags;             // 10
    uint32_t unk14;             // 14
    OffsetTableEntry* entries;  // 18
};

// src: reasoned layout from this function: the owner (the table at +0x128, the index at +0x130)
struct OffsetTableOwner {
    uint8_t unk000[0x128];
    OffsetTable* table;   // 128
    uint64_t index;       // 130
};

// src: the function's name is not known. Returns the table's base plus the offset of the owner's entry.
uint8_t* CombatBehaviorContext_CombatBehaviorContextAvoidThreat_GetClass(OffsetTableOwner* owner)
{
    OffsetTable* table = owner->table;
    uint64_t index = owner->index;
    OffsetTableEntry* entries = (table->flags & 0x80000000) ? reinterpret_cast<OffsetTableEntry*>(&table->entries)
                                                            : table->entries;
    return table->base + entries[static_cast<uint32_t>(index)].offset;
}

// @f4 0x1410ed060  game/ai/combat/CombatBehaviorTreeNode.h:231
namespace ns_CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorContextAvoidThreat {
extern int CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorContextAvoidThreat;
extern unsigned char CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextAvoidThreat[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextAvoidThreat();

void* CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorContextAvoidThreat()
{
    if ((CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorContextAvoidThreat & 1) == 0)
    {
        CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorContextAvoidThreat = CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorContextAvoidThreat | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextAvoidThreat, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextAvoidThreat);
    }
    return CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextAvoidThreat;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorContextAvoidThreat

// @f4 0x1410ed0c0  game/ai/combat/CombatBehaviorTreeNode.h:199
namespace ns_CombatBehaviorTreeNodeEvaluateFunction_GetClassType_CombatBehaviorContextAvoidThreat {
extern int CombatBehaviorTreeNodeEvaluateFunction_local_static_guard_CombatBehaviorContextAvoidThreat;
extern unsigned char CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorContextAvoidThreat[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorContextAvoidThreat();

void* CombatBehaviorTreeNodeEvaluateFunction_GetClassType_CombatBehaviorContextAvoidThreat()
{
    if ((CombatBehaviorTreeNodeEvaluateFunction_local_static_guard_CombatBehaviorContextAvoidThreat & 1) == 0)
    {
        CombatBehaviorTreeNodeEvaluateFunction_local_static_guard_CombatBehaviorContextAvoidThreat = CombatBehaviorTreeNodeEvaluateFunction_local_static_guard_CombatBehaviorContextAvoidThreat | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorContextAvoidThreat, "CombatBehaviorTreeNodeEvaluateFunction");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorContextAvoidThreat);
    }
    return CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorContextAvoidThreat;
}
}   // namespace ns_CombatBehaviorTreeNodeEvaluateFunction_GetClassType_CombatBehaviorContextAvoidThreat

// @f4 0x1410ed120  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorImmediateFallbackSelector {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorImmediateFallbackSelector;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorImmediateFallbackSelector[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorImmediateFallbackSelector();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorImmediateFallbackSelector()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorImmediateFallbackSelector & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorImmediateFallbackSelector = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorImmediateFallbackSelector | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorImmediateFallbackSelector, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorImmediateFallbackSelector);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorImmediateFallbackSelector;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorImmediateFallbackSelector

// @f4 0x1410ed180  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatNewThreatEvent {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatNewThreatEvent;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatNewThreatEvent[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatNewThreatEvent();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatNewThreatEvent()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatNewThreatEvent & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatNewThreatEvent = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatNewThreatEvent | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatNewThreatEvent, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatNewThreatEvent);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatNewThreatEvent;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatNewThreatEvent

// @f4 0x1410ed1e0  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAvoidThreat_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAvoidThreat;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAvoidThreat[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAvoidThreat();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorAvoidThreat_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAvoidThreat & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAvoidThreat = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAvoidThreat | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAvoidThreat, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAvoidThreat);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAvoidThreat;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAvoidThreat_GetClassType

// @f4 0x1410ed240  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorAvoidThreatCover {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAvoidThreatCover;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAvoidThreatCover[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAvoidThreatCover();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorAvoidThreatCover()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAvoidThreatCover & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAvoidThreatCover = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAvoidThreatCover | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAvoidThreatCover, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAvoidThreatCover);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAvoidThreatCover;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorAvoidThreatCover

// @f4 0x1410ed2a0  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorDodgeThreat_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorDodgeThreat;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorDodgeThreat[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorDodgeThreat();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorDodgeThreat_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorDodgeThreat & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorDodgeThreat = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorDodgeThreat | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorDodgeThreat, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorDodgeThreat);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorDodgeThreat;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorDodgeThreat_GetClassType

// @f4 0x1410ed300  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorEvadeThreat_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorEvadeThreat;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorEvadeThreat[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorEvadeThreat();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorEvadeThreat_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorEvadeThreat & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorEvadeThreat = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorEvadeThreat | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorEvadeThreat, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorEvadeThreat);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorEvadeThreat;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorEvadeThreat_GetClassType

// @f4 0x1410ed360  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorResetResource {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorResetResource;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorResetResource[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorResetResource();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorResetResource()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorResetResource & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorResetResource = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorResetResource | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorResetResource, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorResetResource);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorResetResource;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorResetResource

// @f4 0x1410ed3c0  game/ai/combat/CombatPath.h:488
namespace ns_CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyAvoidThreat {
extern void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* hash, const char* string, int unk1, int unk2);
extern uint32_t CombatObjectBase_GenerateClassType(const char* name);
extern uint32_t CombatPathRequestGeneric_local_static_guard_CombatPathingGoalPolicyAvoidThreat;
extern uint32_t CombatPathRequestGeneric_uiclassType_CombatPathingGoalPolicyAvoidThreat;
extern uint32_t CombatPathingGoalPolicyAvoidThreat_GetClassType_local_static_guard;
extern uint32_t CombatPathingGoalPolicyAvoidThreat_GetClassType_uiclassType;
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_uiclassType;

// src: STRING "CombatPathRequestGeneric" (type id of CombatPathRequestGeneric combined with its goal and search policy name hashes: CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard)
uint32_t GetCombatPathRequestGenericTypeId()
{
    if (!(CombatPathRequestGeneric_local_static_guard_CombatPathingGoalPolicyAvoidThreat & 1)) {
        CombatPathRequestGeneric_local_static_guard_CombatPathingGoalPolicyAvoidThreat |= 1;
        uint32_t goalHash;
        uint32_t searchHash;
        if (!(CombatPathingGoalPolicyAvoidThreat_GetClassType_local_static_guard & 1)) {
            CombatPathingGoalPolicyAvoidThreat_GetClassType_local_static_guard |= 1;
            goalHash = 0;
            BSCRC32_GenerateCRC_char_ForceCaseMode(&goalHash, "CombatPathingGoalPolicyAvoidThreat", BSCRC32::FORCE_CASE_NONE, 0);
            CombatPathingGoalPolicyAvoidThreat_GetClassType_uiclassType = goalHash;
        }
        uint32_t goalPolicy = CombatPathingGoalPolicyAvoidThreat_GetClassType_uiclassType;
        if (!(CombatPathingSearchPolicyStandard_GetClassType_local_static_guard & 1)) {
            CombatPathingSearchPolicyStandard_GetClassType_local_static_guard |= 1;
            searchHash = 0;
            BSCRC32_GenerateCRC_char_ForceCaseMode(&searchHash, "CombatPathingSearchPolicyStandard", BSCRC32::FORCE_CASE_NONE, 0);
            CombatPathingSearchPolicyStandard_GetClassType_uiclassType = searchHash;
        }
        uint32_t searchPolicy = CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
        CombatPathRequestGeneric_uiclassType_CombatPathingGoalPolicyAvoidThreat = CombatObjectBase_GenerateClassType("CombatPathRequestGeneric") ^ searchPolicy ^ goalPolicy;
    }
    return CombatPathRequestGeneric_uiclassType_CombatPathingGoalPolicyAvoidThreat;
}
}   // namespace ns_CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410ed4a0  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat {
extern uint32_t CombatPathT_local_static_guard_6;
extern uint32_t CombatPathT_uiclassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat;
extern uint32_t CombatPathDestinationNone_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationNone_GetClassType_uiclassType;

uint32_t CombatObjectBase_GenerateClassType(const char* name);
uint32_t CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyAvoidThreat();
uint32_t CombatSharedPathT_CombatCoveredPath_GetClassType();

// Lazily computes and caches a combined identifier.
uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat()
{
    if ((CombatPathT_local_static_guard_6 & 1) == 0) {
        CombatPathT_local_static_guard_6 |= 1;
        if ((CombatPathDestinationNone_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationNone_GetClassType_local_static_guard |= 1;
            CombatPathDestinationNone_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
        }
        uint32_t base = CombatPathDestinationNone_GetClassType_uiclassType;
        uint32_t id = CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyAvoidThreat() ^ CombatSharedPathT_CombatCoveredPath_GetClassType() ^ base;
        CombatPathT_uiclassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat = id;
        return id;
    }
    return CombatPathT_uiclassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat;
}
}   // namespace ns_CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410ed530  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat {
extern uint32_t CombatPathT_local_static_guard_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat;
extern uint32_t CombatPathT_uiclassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat;
extern uint32_t CombatPathDestinationNone_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationNone_GetClassType_uiclassType;

uint32_t CombatObjectBase_GenerateClassType(const char* name);
uint32_t CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyAvoidThreat();
uint32_t CombatSharedPathT_CombatPath_GetClassType();

// Lazily computes and caches a combined identifier.
uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat()
{
    if ((CombatPathT_local_static_guard_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat & 1) == 0) {
        CombatPathT_local_static_guard_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat |= 1;
        if ((CombatPathDestinationNone_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationNone_GetClassType_local_static_guard |= 1;
            CombatPathDestinationNone_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
        }
        uint32_t base = CombatPathDestinationNone_GetClassType_uiclassType;
        uint32_t id = CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyAvoidThreat() ^ CombatSharedPathT_CombatPath_GetClassType() ^ base;
        CombatPathT_uiclassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat = id;
        return id;
    }
    return CombatPathT_uiclassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat;
}
}   // namespace ns_CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410ed5c0  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat {
extern uint32_t CombatPathDestinationNone_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationNone_GetClassType_local_static_guard;
extern uint32_t CombatCoveredPath_GetClassType_uiclassType;
extern uint32_t CombatCoveredPath_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat;
extern uint32_t CombatPathT_local_static_guard_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat;

uint32_t CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyAvoidThreat();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat()
{
    if ((CombatPathT_local_static_guard_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat & 1) == 0) {
        CombatPathT_local_static_guard_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat |= 1;
        if ((CombatCoveredPath_GetClassType_local_static_guard & 1) == 0) {
            CombatCoveredPath_GetClassType_local_static_guard |= 1;
            CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatCoveredPath");
        }
        uint32_t value = CombatCoveredPath_GetClassType_uiclassType;
        if ((CombatPathDestinationNone_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationNone_GetClassType_local_static_guard |= 1;
            CombatPathDestinationNone_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
        }
        uint32_t value2 = CombatPathDestinationNone_GetClassType_uiclassType;
        CombatPathT_uiclassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat = CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyAvoidThreat() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat;
}
}   // namespace ns_CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410ed670  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat {
extern uint32_t CombatPathDestinationNone_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationNone_GetClassType_local_static_guard;
extern uint32_t CombatPath_GetClassType_uiclassType;
extern uint32_t CombatPath_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat;
extern uint32_t CombatPathT_local_static_guard_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat;

uint32_t CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyAvoidThreat();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat()
{
    if ((CombatPathT_local_static_guard_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat & 1) == 0) {
        CombatPathT_local_static_guard_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat |= 1;
        if ((CombatPath_GetClassType_local_static_guard & 1) == 0) {
            CombatPath_GetClassType_local_static_guard |= 1;
            CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPath");
        }
        uint32_t value = CombatPath_GetClassType_uiclassType;
        if ((CombatPathDestinationNone_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationNone_GetClassType_local_static_guard |= 1;
            CombatPathDestinationNone_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
        }
        uint32_t value2 = CombatPathDestinationNone_GetClassType_uiclassType;
        CombatPathT_uiclassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat = CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyAvoidThreat() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410ed720  game/ai/combat/combatpathingrequestgeneric.h:72
namespace ns_CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyAvoidThreat {
extern "C" {
    extern uint32_t CombatPathingRequestGeneric_local_static_guard_CombatPathingGoalPolicyAvoidThreat;
    extern uint32_t CombatPathingRequestGeneric_uiclassType_CombatPathingGoalPolicyAvoidThreat;
    extern uint32_t CombatPathingGoalPolicyAvoidThreat_GetClassType_local_static_guard;
    extern uint32_t CombatPathingGoalPolicyAvoidThreat_GetClassType_uiclassType;
    extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;
    extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
    void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* outCrc, const char* str, uint32_t seed, uint32_t len);
    void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t val, uint32_t seed);
}

static __forceinline uint32_t GetPolicy1() {
    if (!(CombatPathingGoalPolicyAvoidThreat_GetClassType_local_static_guard & 1)) {
        CombatPathingGoalPolicyAvoidThreat_GetClassType_local_static_guard |= 1;
        uint32_t v = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&v, "CombatPathingGoalPolicyAvoidThreat", BSCRC32::FORCE_CASE_NONE, 0);
        CombatPathingGoalPolicyAvoidThreat_GetClassType_uiclassType = v;
    }
    return CombatPathingGoalPolicyAvoidThreat_GetClassType_uiclassType;
}

static __forceinline uint32_t GetPolicy2() {
    if (!(CombatPathingSearchPolicyStandard_GetClassType_local_static_guard & 1)) {
        CombatPathingSearchPolicyStandard_GetClassType_local_static_guard |= 1;
        uint32_t v = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&v, "CombatPathingSearchPolicyStandard", BSCRC32::FORCE_CASE_NONE, 0);
        CombatPathingSearchPolicyStandard_GetClassType_uiclassType = v;
    }
    return CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
}

static __forceinline uint32_t CalcStrCrc(const char* s) {
    uint32_t h = 0;
    BSCRC32_GenerateCRC_char_ForceCaseMode(&h, s, BSCRC32::FORCE_CASE_NONE, 0);
    return h;
}

static __forceinline uint32_t CalcPairHash(uint64_t x) {
    uint32_t h;
    BSCRC32_GenerateCRC_uint64(&h, x, 0);
    return h;
}

// Computes and caches the combined policy hash for CombatPathingGoalPolicyAvoidThreat + CombatPathingSearchPolicyStandard.
// src: reasoned name
uint32_t GetPolicyHash() {
    if (!(CombatPathingRequestGeneric_local_static_guard_CombatPathingGoalPolicyAvoidThreat & 1)) {
        CombatPathingRequestGeneric_local_static_guard_CombatPathingGoalPolicyAvoidThreat |= 1;
        uint64_t comb = ((uint64_t)GetPolicy1() << 32) | GetPolicy2();
        CombatPathingRequestGeneric_uiclassType_CombatPathingGoalPolicyAvoidThreat = CalcStrCrc("CombatPathingRequestGeneric") ^ CalcPairHash(comb);
    }
    return CombatPathingRequestGeneric_uiclassType_CombatPathingGoalPolicyAvoidThreat;
}
}   // namespace ns_CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410ed830  game/ai/combat/CombatBehaviorAvoidThreat.cpp:732

void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* id, const char* name, uint64_t unk3, uint64_t unk4); // computes a type id from a name

// The function's static id and its "initialised" flag, written out because a static local cannot be
// bound to these addresses by name.
extern uint32_t CombatPathingGoalPolicyAvoidThreat_GetClassType_uiclassType;
extern uint32_t CombatPathingGoalPolicyAvoidThreat_GetClassType_local_static_guard;

// Returns the type id of CombatPathingGoalPolicyAvoidThreat.  src: STRING "CombatPathingGoalPolicyAvoidThreat"
uint32_t CombatPathingGoalPolicyAvoidThreat::GetClassType()
{
    if (!(CombatPathingGoalPolicyAvoidThreat_GetClassType_local_static_guard & 1))
    {
        CombatPathingGoalPolicyAvoidThreat_GetClassType_local_static_guard |= 1;
        uint32_t id = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&id, "CombatPathingGoalPolicyAvoidThreat", BSCRC32::FORCE_CASE_NONE, 0);
        CombatPathingGoalPolicyAvoidThreat_GetClassType_uiclassType = id;
    }
    return CombatPathingGoalPolicyAvoidThreat_GetClassType_uiclassType;
}


// @f4 0x1410ed8d0  game/ai/combat/CombatBehaviorContext.inl:16
namespace ns_CombatBehaviorContextChild_GetContext_CombatBehaviorContextAvoidThreat {
struct ScopedOffsetEntry
{
    void* owner;
    uint32_t offset;
};

struct ScopedOffsetTable
{
    char* base;
    uint64_t unk08;
    uint32_t sizeAndFlags;
    uint32_t unk14;
    ScopedOffsetEntry* entries;
};

struct ScopedOffsetContext
{
    char unk000[0x128];
    ScopedOffsetTable* table;
    uint64_t index;
};

extern __declspec(thread) ScopedOffsetContext* CombatBehaviorController_pCurrentThread;

// src: reasoned name (returns the current thread's entry address within its offset table)
char* GetThreadScopedEntryAddress()
{
    ScopedOffsetContext* context = CombatBehaviorController_pCurrentThread;
    ScopedOffsetTable* table = context->table;
    uint64_t index = context->index;
    ScopedOffsetEntry* entries;
    if (table->sizeAndFlags & 0x80000000)
        entries = (ScopedOffsetEntry*)&table->entries;
    else
        entries = table->entries;
    return table->base + entries[(uint32_t)index].offset;
}
}   // namespace ns_CombatBehaviorContextChild_GetContext_CombatBehaviorContextAvoidThreat

// @f4 0x1410ed920  game/ai/combat/CombatPathingPolicy.h:40
// Always false (a trivial override).
bool CombatPathingGoalPolicy_GetGoalLocation()
{
    return false;
}

// @f4 0x1410ed930  game/ai/combat/CombatPathBuilder.inl:554
namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatPathingGoalPolicyAvoidThreat_CombatPathingSearchPolicyTunnel {
// Cached type id of the goal policy class, and the flag that guards its lookup.
extern uint32_t CombatPathingGoalPolicyAvoidThreat_GetClassType_uiclassType;
extern uint32_t CombatPathingGoalPolicyAvoidThreat_GetClassType_local_static_guard;

// Resolves a class name to the engine's type id.
void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* typeId, const char* className, int flags, int reserved);


// The search object; the goal policy sub-object follows the search state.
struct CombatNavmeshSearchT {
    unsigned char searchState[0x1d0];
    CombatPathingGoalPolicyAvoidThreat goalPolicy;
};

CombatPathingGoalPolicyAvoidThreat* CombatNavmeshSearchT_GetGoalPolicy_CombatPathingGoalPolicyAvoidThreat_CombatPathingSearchPolicyTunnel(CombatNavmeshSearchT* self, uint32_t typeId)
{
    if ((CombatPathingGoalPolicyAvoidThreat_GetClassType_local_static_guard & 1) == 0) {
        CombatPathingGoalPolicyAvoidThreat_GetClassType_local_static_guard |= 1;
        uint32_t resolved = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&resolved, "CombatPathingGoalPolicyAvoidThreat", BSCRC32::FORCE_CASE_NONE, 0);
        CombatPathingGoalPolicyAvoidThreat_GetClassType_uiclassType = resolved;
    }

    if (CombatPathingGoalPolicyAvoidThreat_GetClassType_uiclassType == typeId && self != 0)
        return &self->goalPolicy;
    return 0;
}
}   // namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatPathingGoalPolicyAvoidThreat_CombatPathingSearchPolicyTunnel

// @f4 0x1410ed9b0  game/ai/combat/CombatPathBuilder.inl:554
namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatPathingGoalPolicyAvoidThreat_CombatPathingSearchPolicyStandard {
// Lazily computed goal-policy type hash and its one-time initialization flag.
extern "C" uint32_t CombatPathingGoalPolicyAvoidThreat_GetClassType_uiclassType;
extern "C" uint32_t CombatPathingGoalPolicyAvoidThreat_GetClassType_local_static_guard;

// String hash: writes the hash of `text` into `out`.  src: callee of this virtual slot.
extern "C" uint32_t BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* out, const char* text, uint32_t mode, uint32_t seed);

// CombatNavmeshSearchT<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>
// virtual slot 8: returns the avoid-threat goal policy stored at offset 0x1d0 when the
// requested policy id matches this search's cached goal-policy type id.
void* CombatNavmeshSearchT_GetGoalPolicy_CombatPathingGoalPolicyAvoidThreat_CombatPathingSearchPolicyStandard(void* self, uint32_t goalPolicyId)
{
    uint32_t state = CombatPathingGoalPolicyAvoidThreat_GetClassType_local_static_guard;
    uint32_t policyHash;
    if ((state & 1) == 0) {
        CombatPathingGoalPolicyAvoidThreat_GetClassType_local_static_guard = state | 1;
        policyHash = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&policyHash, "CombatPathingGoalPolicyAvoidThreat", BSCRC32::FORCE_CASE_NONE, 0);
        CombatPathingGoalPolicyAvoidThreat_GetClassType_uiclassType = policyHash;
    } else {
        policyHash = CombatPathingGoalPolicyAvoidThreat_GetClassType_uiclassType;
    }

    if (policyHash == goalPolicyId && self != nullptr) {
        return (char*)self + 0x1d0;
    }
    return nullptr;
}
}   // namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatPathingGoalPolicyAvoidThreat_CombatPathingSearchPolicyStandard

// @f4 0x1410eda30  game/ai/combat/CombatBlackboard.inl:733
namespace ns_CombatBehaviorStaticBlackboardBase_GetMemberSize_CombatBehaviorContextAvoidThreat {
struct Object
{
    uint8_t pad0[0x18];
    int field;
};

Object* BSTSingletonImplicit_QInstance_CombatBehaviorContextAvoidThreat();

int CombatBehaviorStaticBlackboardBase_GetMemberSize_CombatBehaviorContextAvoidThreat()
{
    Object* obj = BSTSingletonImplicit_QInstance_CombatBehaviorContextAvoidThreat();
    return obj->field;
}
}   // namespace ns_CombatBehaviorStaticBlackboardBase_GetMemberSize_CombatBehaviorContextAvoidThreat

// @f4 0x1410ee620  game/ai/combat/CombatBehaviorContext.inl:67
namespace ns_CombatBehaviorContext_GetObjectExtraSize_CombatBehaviorContextAvoidThreat {
struct Result0;

struct Result0
{
	char pad00[0x18];
	unsigned int u18;
};

Result0* BSTSingletonImplicit_QInstance_CombatBehaviorContextAvoidThreat();

unsigned int CombatBehaviorContext_GetObjectExtraSize_CombatBehaviorContextAvoidThreat()
{
	Result0* combatBehaviorContextAvoidThreat = BSTSingletonImplicit_QInstance_CombatBehaviorContextAvoidThreat();
	return (combatBehaviorContextAvoidThreat->u18 + 3) & 0xfffffffc;
}
}   // namespace ns_CombatBehaviorContext_GetObjectExtraSize_CombatBehaviorContextAvoidThreat

// @f4 0x1410ee640  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatBehaviorAvoidThreat {
void CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat();

void CombatPathT_GetObjectType_CombatBehaviorAvoidThreat(void)
{
    CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatBehaviorAvoidThreat

// @f4 0x1410ee650  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat {
void CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat();

void CombatPathT_GetObjectType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat(void)
{
    CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410ee660  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat {
void CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat();

void CombatPathT_GetObjectType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat(void)
{
    CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410ee670  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat {
void CombatPathT_GetClassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat();

void CombatPathT_GetObjectType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat(void)
{
    CombatPathT_GetClassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410ee680  game/ai/combat/CombatPath.inl:45
namespace ns_CombatPathT_GetPathDestination_CombatBehaviorAvoidThreat {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.

extern uint32_t CombatPathDestinationNone_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationNone_GetClassType_uiclassType;

struct Actor
{
    uint8_t unknown000[0x100];
    uint8_t unknown100;
};

uint32_t CombatObjectBase_GenerateClassType(const char* className);

uint8_t* CombatPathT_GetPathDestination_CombatBehaviorAvoidThreat(Actor* object, uint32_t auiType)
{
    uint32_t cachedTypeID = CombatPathDestinationNone_GetClassType_local_static_guard;
    if ((cachedTypeID & 1) == 0)
    {
        CombatPathDestinationNone_GetClassType_local_static_guard = cachedTypeID | 1;
        cachedTypeID = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
        CombatPathDestinationNone_GetClassType_uiclassType = cachedTypeID;
    }
    else
    {
        cachedTypeID = CombatPathDestinationNone_GetClassType_uiclassType;
    }
    if (cachedTypeID == auiType && object != NULL)
        return &object->unknown100;
    return NULL;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatBehaviorAvoidThreat

// @f4 0x1410ee6f0  game/ai/combat/CombatPath.inl:45
namespace ns_CombatPathT_GetPathDestination_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat {
extern "C" {
    extern uint32_t CombatPathDestinationNone_GetClassType_local_static_guard;
    extern uint32_t CombatPathDestinationNone_GetClassType_uiclassType;
    uint32_t CombatObjectBase_GenerateClassType(const char* name);
}

struct Base {
    uint8_t unk00[0xc8];
};

struct Derived : Base {
    uint32_t dummy;
};

// Looks up cached RTTI/type id for "CombatPathDestinationNone" and casts obj with offset adjustment.
// src: reasoned name
// src: RTTI
Derived* Cast(void* obj, uint32_t auiType) {
    uint32_t guard = CombatPathDestinationNone_GetClassType_local_static_guard;
    uint32_t id;
    if (!(guard & 1)) {
        CombatPathDestinationNone_GetClassType_local_static_guard = guard | 1;
        id = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
        CombatPathDestinationNone_GetClassType_uiclassType = id;
    } else {
        id = CombatPathDestinationNone_GetClassType_uiclassType;
    }
    return (id == auiType && obj) ? (Derived*)((uint8_t*)obj + 0xc8) : 0;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410ee760  game/ai/combat/CombatPath.inl:45
namespace ns_CombatPathT_GetPathDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.

extern uint32_t CombatPathDestinationNone_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationNone_GetClassType_uiclassType;

struct Actor
{
    uint8_t unknown000[0xa8];
    uint8_t unknown0a8;
};

uint32_t CombatObjectBase_GenerateClassType(const char* className);

uint8_t* CombatPathT_GetPathDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat(Actor* object, uint32_t auiType)
{
    uint32_t cachedTypeId;
    if ((CombatPathDestinationNone_GetClassType_local_static_guard & 1) == 0)
    {
        CombatPathDestinationNone_GetClassType_local_static_guard |= 1;
        cachedTypeId = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
        CombatPathDestinationNone_GetClassType_uiclassType = cachedTypeId;
    }
    else
    {
        cachedTypeId = CombatPathDestinationNone_GetClassType_uiclassType;
    }
    if (cachedTypeId == auiType && object != NULL)
        return &object->unknown0a8;
    return NULL;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410ee7d0  game/ai/combat/CombatPath.inl:45
namespace ns_CombatPathT_GetPathDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.

struct Actor
{
    uint8_t unknown000[0x70];
    uint8_t unknown070;
};

extern uint32_t CombatPathDestinationNone_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationNone_GetClassType_uiclassType;

uint32_t CombatObjectBase_GenerateClassType(const char* className);

uint8_t* CombatPathT_GetPathDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat(Actor* object, uint32_t auiType)
{
    uint32_t cachedTypeID = CombatPathDestinationNone_GetClassType_local_static_guard;
    if ((cachedTypeID & 1) == 0)
    {
        CombatPathDestinationNone_GetClassType_local_static_guard = cachedTypeID | 1;
        cachedTypeID = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
        CombatPathDestinationNone_GetClassType_uiclassType = cachedTypeID;
    }
    else
    {
        cachedTypeID = CombatPathDestinationNone_GetClassType_uiclassType;
    }
    if (cachedTypeID == auiType && object != NULL)
        return &object->unknown070;
    return NULL;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410ee840  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatBehaviorAvoidThreat {
// The sub-object handed out at 0xD0.
struct SubObject
{
    int unk00;
};

// The object being queried.
struct SomeObject
{
    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    SubObject target;  // D0
};

uint32_t CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyAvoidThreat(SomeObject* object);

// Hands out the sub-object when the object reports the wanted kind.
SubObject* CombatPathT_GetPathRequest_CombatBehaviorAvoidThreat(SomeObject* object, uint32_t auiType)
{
    if (CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyAvoidThreat(object) == auiType && object != 0)
        return &object->target;
    return 0;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatBehaviorAvoidThreat

// @f4 0x1410ee880  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat {
int CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyAvoidThreat(void* a1);

void* CombatPathT_GetPathRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat(void* self, int auiType)
{
    int result = CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyAvoidThreat(self);
    if (result == auiType && self != nullptr)
    {
        return static_cast<char*>(self) + 0x98;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410ee8c0  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat {
int CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyAvoidThreat(void* a1);

void* CombatPathT_GetPathRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat(void* self, int auiType)
{
    int result = CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyAvoidThreat(self);
    if (result == auiType && self != nullptr)
    {
        return static_cast<char*>(self) + 0x78;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410ee900  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat {
int CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyAvoidThreat(void* a1);

void* CombatPathT_GetPathRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat(void* self, int auiType)
{
    int result = CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyAvoidThreat(self);
    if (result == auiType && self != nullptr)
    {
        return static_cast<char*>(self) + 0x40;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410ee940  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat {
void CombatSharedPathT_CombatCoveredPath_GetClassType();

void CombatPathT_GetPathType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat(void)
{
    CombatSharedPathT_CombatCoveredPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410ee950  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat {
void CombatSharedPathT_CombatPath_GetClassType();

void CombatPathT_GetPathType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat(void)
{
    CombatSharedPathT_CombatPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410ee960  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat {
extern uint32_t CombatCoveredPath_GetClassType_local_static_guard, CombatCoveredPath_GetClassType_uiclassType;
extern const char str_CombatCoveredPath[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatCoveredPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat() {
    if (!(CombatCoveredPath_GetClassType_local_static_guard & 1)) {
        CombatCoveredPath_GetClassType_local_static_guard |= 1;
        return CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatCoveredPath);
    }
    return CombatCoveredPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410ee9a0  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat {
extern uint32_t CombatPath_GetClassType_local_static_guard, CombatPath_GetClassType_uiclassType;
extern const char str_CombatPath[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat() {
    if (!(CombatPath_GetClassType_local_static_guard & 1)) {
        CombatPath_GetClassType_local_static_guard |= 1;
        return CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPath);
    }
    return CombatPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410ee9f0  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatBehaviorAvoidThreat {
// CombatPathT_GetPathingRequest_CombatBehaviorAvoidThreat: qword getter at far offset 0xd0.
// src: reasoned â€” far-offset getter via byte arithmetic (Q4).
long long CombatPathT_GetPathingRequest_CombatBehaviorAvoidThreat(void* self) { return *(long long*)((char*)self + 0xd0); }
}   // namespace ns_CombatPathT_GetPathingRequest_CombatBehaviorAvoidThreat

// @f4 0x1410eea00  game/ai/combat/CombatPath.h:275
// CombatPathT_GetPathingRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat: qword getter at far offset 0x98.
// src: reasoned â€” far-offset getter via byte arithmetic (Q4).
long long CombatPathT_GetPathingRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat(void* self) { return *(long long*)((char*)self + 0x98); }

// @f4 0x1410eea10  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    void* unk78;
};

void* CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat(UnkObject* self) {
    return self->unk78;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410eea20  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

void* CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat(UnkObject* self) {
    return self->unk40;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410eea30  game/ai/combat/CombatPath.h:293
namespace ns_CombatPathRequest_GetRequest_CombatPathingGoalPolicyAvoidThreat {
__int64 CombatPathRequest_GetRequest_CombatPathingGoalPolicyAvoidThreat(const __int64* value)
{
    return *value;
}
}   // namespace ns_CombatPathRequest_GetRequest_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410eea40  game/ai/combat/CombatPath.h:274
// CombatPathT_GetRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat: qword getter at far offset 0xd0.
// src: reasoned â€” far-offset getter via byte arithmetic (Q4).
long long CombatPathT_GetRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat(void* self) { return *(long long*)((char*)self + 0xd0); }

// @f4 0x1410eea50  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat {
// CombatPathT_GetRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat: qword getter at far offset 0x98.
// src: reasoned â€” far-offset getter via byte arithmetic (Q4).
long long CombatPathT_GetRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat(void* self) { return *(long long*)((char*)self + 0x98); }
}   // namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410eea60  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    void* unk78;
};

void* CombatPathT_GetRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat(UnkObject* self) {
    return self->unk78;
}
}   // namespace ns_CombatPathT_GetRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410eea70  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

void* CombatPathT_GetRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat(UnkObject* self) {
    return self->unk40;
}
}   // namespace ns_CombatPathT_GetRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410eea80  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatBehaviorAvoidThreat {
void CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyAvoidThreat();

void CombatPathT_GetRequestType_CombatBehaviorAvoidThreat(void)
{
    CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyAvoidThreat();
    return;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatBehaviorAvoidThreat

// @f4 0x1410eea90  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat {
void CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyAvoidThreat();

void CombatPathT_GetRequestType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat(void)
{
    CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyAvoidThreat();
    return;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410eeaa0  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat {
void CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyAvoidThreat();

void CombatPathT_GetRequestType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat(void)
{
    CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyAvoidThreat();
    return;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410eeab0  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat {
void CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyAvoidThreat();

void CombatPathT_GetRequestType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat(void)
{
    CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyAvoidThreat();
    return;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410eeac0  game/ai/combat/CombatPathBuilder.inl:563
namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyAvoidThreat_CombatPathingSearchPolicyTunnel {
extern void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* hash, const char* string, int unk1, int unk2);
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_uiclassType;

// the path request's data ahead of its search policy base.  src: reasoned
struct CombatPathRequestData {
    char data[0x1e0];
};

// the search policy base subobject.  src: reasoned (named by the type string below)
struct CombatPathingSearchPolicy {
    uint32_t unk00;
};

struct CombatPathRequest : CombatPathRequestData, CombatPathingSearchPolicy {
};

// src: reasoned name (returns the "CombatPathingSearchPolicyStandard" base when asked for that type id)
CombatPathingSearchPolicy* GetSearchPolicy(CombatPathRequest* request, uint32_t typeID)
{
    if (!(CombatPathingSearchPolicyStandard_GetClassType_local_static_guard & 1)) {
        CombatPathingSearchPolicyStandard_GetClassType_local_static_guard |= 1;
        uint32_t hash = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&hash, "CombatPathingSearchPolicyStandard", BSCRC32::FORCE_CASE_NONE, 0);
        CombatPathingSearchPolicyStandard_GetClassType_uiclassType = hash;
    }
    CombatPathingSearchPolicy* policy = 0;
    if (CombatPathingSearchPolicyStandard_GetClassType_uiclassType == typeID) policy = request;
    return policy;
}
}   // namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyAvoidThreat_CombatPathingSearchPolicyTunnel

// @f4 0x1410eeb40  game/ai/combat/CombatPathBuilder.inl:563
namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyAvoidThreat_CombatPathingSearchPolicyStandard {
extern void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* hash, const char* string, int unk1, int unk2);
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_uiclassType;

// the path request's data ahead of its search policy base.  src: reasoned
struct CombatPathRequestData {
    char data[0x1e0];
};

// the search policy base subobject.  src: reasoned (named by the type string below)
struct CombatPathingSearchPolicy {
    uint32_t unk00;
};

struct CombatPathRequest : CombatPathRequestData, CombatPathingSearchPolicy {
};

// src: reasoned name (returns the "CombatPathingSearchPolicyStandard" base when asked for that type id)
CombatPathingSearchPolicy* GetSearchPolicy(CombatPathRequest* request, uint32_t typeID)
{
    if (!(CombatPathingSearchPolicyStandard_GetClassType_local_static_guard & 1)) {
        CombatPathingSearchPolicyStandard_GetClassType_local_static_guard |= 1;
        uint32_t hash = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&hash, "CombatPathingSearchPolicyStandard", BSCRC32::FORCE_CASE_NONE, 0);
        CombatPathingSearchPolicyStandard_GetClassType_uiclassType = hash;
    }
    CombatPathingSearchPolicy* policy = 0;
    if (CombatPathingSearchPolicyStandard_GetClassType_uiclassType == typeID) policy = request;
    return policy;
}
}   // namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyAvoidThreat_CombatPathingSearchPolicyStandard

// @f4 0x1410eebd0  game/ai/combat/CombatBehaviorTreeNode.h:230

extern FixedString CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextAvoidThreat;
extern uint32_t CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorContextAvoidThreat;
void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextAvoidThreat();

void BSFixedString_ctor_char(FixedString* name, const char* text);
int atexit_atonexit(void (*cleanup)());

FixedString* CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorContextAvoidThreat()
{
    if (!(CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorContextAvoidThreat & 1))
    {
        CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorContextAvoidThreat |= 1;
        BSFixedString_ctor_char(&CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextAvoidThreat, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextAvoidThreat);
    }
    return &CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextAvoidThreat;
}

// @f4 0x1410eec30  game/ai/combat/CombatBehaviorTreeNode.h:198
namespace ns_CombatBehaviorTreeNodeEvaluateFunction_GetType_CombatBehaviorContextAvoidThreat {
extern int CombatBehaviorTreeNodeEvaluateFunction_local_static_guard_CombatBehaviorContextAvoidThreat;
extern unsigned char CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorContextAvoidThreat[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorContextAvoidThreat();

void* CombatBehaviorTreeNodeEvaluateFunction_GetType_CombatBehaviorContextAvoidThreat()
{
    if ((CombatBehaviorTreeNodeEvaluateFunction_local_static_guard_CombatBehaviorContextAvoidThreat & 1) == 0)
    {
        CombatBehaviorTreeNodeEvaluateFunction_local_static_guard_CombatBehaviorContextAvoidThreat = CombatBehaviorTreeNodeEvaluateFunction_local_static_guard_CombatBehaviorContextAvoidThreat | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorContextAvoidThreat, "CombatBehaviorTreeNodeEvaluateFunction");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorContextAvoidThreat);
    }
    return CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorContextAvoidThreat;
}
}   // namespace ns_CombatBehaviorTreeNodeEvaluateFunction_GetType_CombatBehaviorContextAvoidThreat

// @f4 0x1410eec90  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorImmediateFallbackSelector {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorImmediateFallbackSelector;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorImmediateFallbackSelector[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorImmediateFallbackSelector();

void* CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorImmediateFallbackSelector()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorImmediateFallbackSelector & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorImmediateFallbackSelector = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorImmediateFallbackSelector | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorImmediateFallbackSelector, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorImmediateFallbackSelector);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorImmediateFallbackSelector;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorImmediateFallbackSelector

// @f4 0x1410eecf0  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatNewThreatEvent {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatNewThreatEvent;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatNewThreatEvent[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatNewThreatEvent();

void* CombatBehaviorTreeNodeObjectBase_GetType_CombatNewThreatEvent()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatNewThreatEvent & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatNewThreatEvent = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatNewThreatEvent | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatNewThreatEvent, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatNewThreatEvent);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatNewThreatEvent;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatNewThreatEvent

// @f4 0x1410eed50  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAvoidThreat_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAvoidThreat;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAvoidThreat[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAvoidThreat();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorAvoidThreat_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAvoidThreat & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAvoidThreat = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAvoidThreat | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAvoidThreat, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAvoidThreat);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAvoidThreat;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAvoidThreat_GetType

// @f4 0x1410eedb0  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAvoidThreatCover_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAvoidThreatCover;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAvoidThreatCover[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAvoidThreatCover();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorAvoidThreatCover_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAvoidThreatCover & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAvoidThreatCover = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAvoidThreatCover | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAvoidThreatCover, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAvoidThreatCover);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAvoidThreatCover;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAvoidThreatCover_GetType

// @f4 0x1410eee10  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorDodgeThreat_GetType {
extern uint32_t CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorDodgeThreat; // initialization guard bits
extern BSFixedString CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorDodgeThreat;

void BSFixedString_ctor_char(BSFixedString* str, const char* text);
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorDodgeThreat();
int atexit_atonexit(void (*function)());

// Returns the shared type name string of combat behavior tree object nodes.  src: STRING "CombatBehaviorTreeNodeObject"
BSFixedString* CombatBehaviorTreeNodeObjectBase_CombatBehaviorDodgeThreat_GetType()
{
    if (!(CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorDodgeThreat & 1)) {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorDodgeThreat |= 1;
        BSFixedString_ctor_char(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorDodgeThreat, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorDodgeThreat);
    }
    return &CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorDodgeThreat;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorDodgeThreat_GetType

// @f4 0x1410eee70  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorEvadeThreat_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorEvadeThreat;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorEvadeThreat[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorEvadeThreat();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorEvadeThreat_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorEvadeThreat & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorEvadeThreat = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorEvadeThreat | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorEvadeThreat, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorEvadeThreat);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorEvadeThreat;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorEvadeThreat_GetType

// @f4 0x1410eeed0  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorResetResource_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorResetResource;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorResetResource[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorResetResource();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorResetResource_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorResetResource & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorResetResource = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorResetResource | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorResetResource, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorResetResource);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorResetResource;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorResetResource_GetType

// @f4 0x1410eef30  game/ai/combat/combatpathingrequestgeneric.h:71
namespace ns_CombatPathingRequestGeneric_GetType_CombatPathingGoalPolicyAvoidThreat {
void CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyAvoidThreat();

void CombatPathingRequestGeneric_GetType_CombatPathingGoalPolicyAvoidThreat(void)
{
    CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyAvoidThreat();
    return;
}
}   // namespace ns_CombatPathingRequestGeneric_GetType_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410eef40  game/ai/combat/CombatBehaviorTreeNode.h:283
namespace ns_CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorContextAvoidThreat {
struct CombatBehaviorTreeNode;
class CombatBehaviorThread {
public:
    struct ObjectPtr {
        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };
    static CombatBehaviorThread* Current();
    CombatBehaviorStack Stack;
    BehaviorFrames StackFrameArray;
    unsigned int uiStackPosition;
    ObjectPtr ContextPtr;
};
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
inline CombatBehaviorThread* CombatBehaviorThread::Current(){return CombatBehaviorController_pCurrentThread;}
template<class Context, class FunctionType> class CombatBehaviorMemberFunc {
public:
    FunctionType Function;
    template<class T> operator T() const;
};
template<class E> class CombatBehaviorExpression {
public:
    E Expression;
    template<class T> operator T() const;
};
template<class Context> inline Context* CurrentBehaviorContext() {
    CombatBehaviorThread::ObjectPtr c = CombatBehaviorThread::Current()->ContextPtr;
    return reinterpret_cast<Context*>(c.pThread->Stack.pBuffer + c.pThread->StackFrameArray.data()[c.uiStackIndex].offset);
}
template<class Context, class FunctionType> template<class T> inline CombatBehaviorMemberFunc<Context,FunctionType>::operator T() const {
    return (CurrentBehaviorContext<Context>()->*Function)();
}
struct CombatBehaviorTreeNode {
public:
    virtual ~CombatBehaviorTreeNode();
    char pad08[0x28];
};
template<class T, class E> class CombatBehaviorTreeValueNodeT : public CombatBehaviorTreeNode {
public:
    E Value;
    virtual T GetValue() const;
};
// src: PC_PDB_2019 0x1410eef40
template<>
unsigned int CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAvoidThreat, bool (CombatBehaviorContextAvoidThreat::*)() const> > >::GetValue() const {
    return (CurrentBehaviorContext<CombatBehaviorContextAvoidThreat>()->*Value.Expression.Function)();
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorContextAvoidThreat

// @f4 0x1410eefa0  game/ai/combat/CombatBehaviorAvoidThreat.cpp:745
namespace ns_CombatPathingGoalPolicyAvoidThreat_IsGoal {
struct CombatPathingGoalPolicyAvoidThreat;
struct CombatNavmeshSearch;
struct CombatPathingRequest;
struct CombatNavmeshSearchNode;

struct CombatPathingGoalPolicyAvoidThreat
{
    CombatNavmeshSearch* __restrict m0; // +0x0
    float fCurrentThreatScore; // +0x8
    float fActorHealth; // +0xc
    bool IsGoal(CombatNavmeshSearchNode* __restrict apArg2);
};

struct CombatNavmeshSearch
{
    uint8_t pad0[0x170];
    CombatPathingRequest* spRequest; // +0x170
};

struct CombatPathingRequest
{
    uint8_t pad0[0xc0];
    float ActorAttributes_fRadius; // +0xc0
    char padc4[0x7c];
    int hActor; // +0x140
};

struct CombatNavmeshSearchNode
{
    int8_t pad0[0x10u];
    uint8_t m10; // +0x10
};

extern float fCombatAvoidThreatThreatScorePercentage_uValue_str;
extern float fCombatAvoidThreatCalculateThreatScoreTime_uValue_str;
extern void* __restrict BSTSingletonSDMBase_pinstanceS_CombatThreatMap;
float CombatThreatMap_CalculateThreatScore_BSPointerHandle(void*, void*, void*, float, float, float, float) throw();
bool CombatPathingGoalPolicyAvoidThreat::IsGoal(CombatNavmeshSearchNode* __restrict arNode)
{
    uint32_t tmp;
    float value2;
    value2 = (&m0->spRequest->ActorAttributes_fRadius)[0];
    tmp = (&m0->spRequest->hActor)[0];
    float score = CombatThreatMap_CalculateThreatScore_BSPointerHandle(BSTSingletonSDMBase_pinstanceS_CombatThreatMap, &tmp, &arNode->m10, value2, (&fActorHealth)[0], 0.0f, fCombatAvoidThreatCalculateThreatScoreTime_uValue_str);
    float threshold = fCombatAvoidThreatThreatScorePercentage_uValue_str * (&fCurrentThreatScore)[0];
    return threshold > score;
}
}   // namespace ns_CombatPathingGoalPolicyAvoidThreat_IsGoal

// @f4 0x1410ef020  game/ai/combat/CombatPathBuilder.inl:465
namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyAvoidThreat_CombatPathingSearchPolicyTunnel {

struct AStarNode
{
    uint64_t reserved[1];
    CombatNavmeshSearchNode nodeData; // +0x08
};

// Goal policy subobject used to classify a candidate goal node.
struct CombatPathingGoalPolicyAvoidThreat
{
    bool CombatPathingGoalPolicyAvoidThreat_IsGoal(const CombatNavmeshSearchNode* data);
};

struct CombatNavmeshSearchT
{
    uint64_t reserved[0x1c0 / 8];
    const AStarNode* pAlternateGoalNode; // +0x1c0
    uint64_t reserved2[8 / 8];           // +0x1c8
    CombatPathingGoalPolicyAvoidThreat goalPolicy; // +0x1d0
    bool IsGoalNode(const AStarNode* apNode);
};

void CombatNavmeshSearch_AddWaypoint(CombatNavmeshSearchT* search, const AStarNode* node);
void AStarSearch_BuildPathStart_CombatNavmeshSearchNode(CombatNavmeshSearchT* search);

// CombatNavmeshSearchT<...>::IsGoalNode  // src: PDB 1.10.155
bool CombatNavmeshSearchT::IsGoalNode(const AStarNode* apNode)
{
    int isGoal = goalPolicy.CombatPathingGoalPolicyAvoidThreat_IsGoal(&apNode->nodeData);
    if (isGoal == 5)
    {
        CombatNavmeshSearch_AddWaypoint(this, apNode);
        AStarSearch_BuildPathStart_CombatNavmeshSearchNode(this);
    }
    else if (isGoal == 2)
    {
        pAlternateGoalNode = apNode;
    }
    return isGoal == 1;
}
}   // namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyAvoidThreat_CombatPathingSearchPolicyTunnel

// @f4 0x1410ef090  game/ai/combat/CombatPathBuilder.inl:465
namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyAvoidThreat_CombatPathingSearchPolicyStandard {

struct SearchNode
{
    uint64_t unk00;
    CombatNavmeshSearchNode unk08;
};

struct SearchState
{
    uint8_t unk00[8];
};

struct NavSearch
{
    uint8_t pad[0x1c0];
    SearchNode* unk1C0;
    uint8_t pad2[8];
    SearchState unk1D0;
};

uint8_t CombatPathingGoalPolicyAvoidThreat_IsGoal(SearchState* state, CombatNavmeshSearchNode* payload);
void CombatNavmeshSearch_AddWaypoint(NavSearch* self, SearchNode* node);
void AStarSearch_BuildPathStart_CombatNavmeshSearchNode(NavSearch* self);

bool CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyAvoidThreat_CombatPathingSearchPolicyStandard(NavSearch* self, SearchNode* apNode)
{
    uint32_t result = CombatPathingGoalPolicyAvoidThreat_IsGoal(&self->unk1D0, &apNode->unk08);
    if (result == 5) {
        CombatNavmeshSearch_AddWaypoint(self, apNode);
        AStarSearch_BuildPathStart_CombatNavmeshSearchNode(self);
    } else if (result == 2) {
        self->unk1C0 = apNode;
    }
    return result == 1;
}
}   // namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyAvoidThreat_CombatPathingSearchPolicyStandard

// @f4 0x1410ef120  game/ai/combat/CombatBehaviorFlowControl.inl:156
namespace ns_CombatBehaviorImmediateFallbackSelector_NextChildSelector_LoadGame {
struct Object;

struct Member4_Object
{
	char data[0x4];
};

struct Object
{
	char pad00[0x4];
	Member4_Object k4;
	Member8_Object k8;
};

void BGSLoadGameBuffer_LoadDataEndian(unsigned __int64, void*, unsigned int, unsigned int);
void AITimer_LoadGame(void*, unsigned __int64);

void CombatBehaviorImmediateFallbackSelector_NextChildSelector_LoadGame(Object* apThis, unsigned __int64 apLoadGameBuffer)
{
	BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &apThis->k4, 4, 4);
	AITimer_LoadGame(&apThis->k8, apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorImmediateFallbackSelector_NextChildSelector_LoadGame

// @f4 0x1410ef270  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorImmediateFallbackSelector {
struct Arg1;
struct Blob1;
struct Blob2;

struct Arg1
{
	unsigned __int64 u0;
	char pad08[0x4];
	unsigned int uc;
	char pad10[0x110];
	unsigned int u120;
};

struct Blob1
{
	char pad00[0x4];
	unsigned int u4;
	float f8;
	unsigned int uc;
};

struct Member4_Blob2
{
	char data[0x4];
};

struct Member8_Blob2
{
	char data[0x8];
};

struct Blob2
{
	char pad00[0x4];
	Member4_Blob2 k4;
	Member8_Blob2 k8;
};

extern float AITimer_fTimer;
void CombatBehaviorStack_CheckBuffer(Arg1*, unsigned int);
void BGSLoadGameBuffer_LoadDataEndian(unsigned __int64, void*, unsigned int, unsigned int);
void AITimer_LoadGame(void*, unsigned __int64);

void CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorImmediateFallbackSelector(void*, Arg1* apThread, unsigned __int64 apLoadGameBuffer)
{
	unsigned int v0 = apThread->uc + 0x10;
	CombatBehaviorStack_CheckBuffer(apThread, v0);
	unsigned int v1 = apThread->uc;
	apThread->uc = v0;
	Blob1* v2 = (Blob1*)(apThread->u0 + (unsigned __int64)v1);
	if (v2)
	{
	v2->u4 = 0xffffffff;
	float v3 = AITimer_fTimer;
	v2->uc = 0;
	v2->f8 = v3;
	}
	Blob2* u1202 = (Blob2*)(apThread->u0 + (unsigned __int64)apThread->u120);
	BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &u1202->k4, 4, 4);
	AITimer_LoadGame(&u1202->k8, apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorImmediateFallbackSelector

// @f4 0x1410ef300  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatNewThreatEvent {
struct SaveStream;
struct ContextNode;

struct Record
{
    uint8_t header;
    uint8_t context[3];
    uint32_t value;
};

struct RecordBuffer
{
    uint8_t* data;
    uint32_t capacity;
    uint32_t used;
    uint8_t writerState[0x110];
    uint32_t recordOffset;

    void CombatBehaviorStack_CheckBuffer(uint32_t required);
};

void CombatBehaviorEventSink_ctor_CombatNewThreatEvent(uint8_t* context);
void CombatFlagsT_int_LoadGame(void* destination, SaveStream* stream);

void CombatBehaviorTreeNodeObjectBase_LoadGame_CombatNewThreatEvent(ContextNode*, RecordBuffer* apThread, SaveStream* apLoadGameBuffer)
{
    const uint32_t newSize = apThread->used + sizeof(Record);
    apThread->CombatBehaviorStack_CheckBuffer(newSize);
    const uint32_t offset = apThread->used;
    apThread->used = newSize;
    Record* appended = reinterpret_cast<Record*>(apThread->data + offset);
    if (appended)
    {
        CombatBehaviorEventSink_ctor_CombatNewThreatEvent(appended->context);
        appended->value = 3;
    }

    Record* current = reinterpret_cast<Record*>(apThread->data + apThread->recordOffset);
    CombatFlagsT_int_LoadGame(&current->value, apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatNewThreatEvent

// @f4 0x1410ef370  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAvoidThreat_LoadGame {
// Pair of values starting unset (lowest value).
struct AITimer {
    float start;
    float end;
    AITimer() : start(-FLT_MAX), end(-FLT_MAX) {}
};

// Pointer starting empty.
struct EmptyPointer {
    void* object;
    EmptyPointer() : object(0) {}
};

// Counter starting at zero.
struct ZeroCount {
    uint32_t value;
    ZeroCount() : value(0) {}
};

class BSPathingRequest;
class CombatAimController;
class CombatBehaviorAvoidThreat {  // src: RTTI
public:
    CombatBehaviorAvoidThreat() : spInterruptedPath_pPtr(0) {
        spAimController_m_pObject = 0;
    }

    EmptyPointer unk00;
    BSPathingRequest* spInterruptedPath_pPtr;
    CombatAimController* spAimController_m_pObject;
    AITimer unk18;
    AITimer unk20;
    ZeroCount unk28;
};

// Behavior-tree context: a byte stack (data, capacity, size) and the current frame offset at +0x120.
struct CombatBehaviorContext {
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;

    void CombatBehaviorStack_CheckBuffer(uint32_t newSize);
    uint32_t& FrameOffset() { return *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(this) + 0x120); }
};

void CombatBehaviorAvoidThreat_LoadGame(void* frame, void* argument);

template <class T>
class CombatBehaviorTreeNodeObjectBase {  // src: RTTI
public:
    void LoadGame(CombatBehaviorContext& context, void* argument);
};

// Pushes a new behavior object onto the context's stack, then continues with the current frame.
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorAvoidThreat>::LoadGame(CombatBehaviorContext& apThread,
                                                                                  void* apLoadGameBuffer) {
    uint32_t newSize = apThread.size + sizeof(CombatBehaviorAvoidThreat);
    apThread.CombatBehaviorStack_CheckBuffer(newSize);
    uint32_t offset = apThread.size;
    apThread.size = newSize;
    new (apThread.data + offset) CombatBehaviorAvoidThreat();
    CombatBehaviorAvoidThreat_LoadGame(apThread.data + apThread.FrameOffset(), apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAvoidThreat_LoadGame

// @f4 0x1410ef3f0  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAvoidThreatCover_LoadGame {
struct Arg1;
struct Blob1;
struct Blob2;

struct Arg1
{
	unsigned __int64 u0;
	char pad08[0x4];
	unsigned int uc;
	char pad10[0x110];
	unsigned int u120;
};

struct Blob1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned int u10;
	unsigned int u14;
};

struct Member10_Blob2
{
	char data[0x8];
};

struct Blob2
{
	char pad00[0x10];
	Member10_Blob2 k10;
};

void CombatBehaviorStack_CheckBuffer(Arg1*, unsigned int);
void CombatBehaviorAvoidThreatBase_LoadGame(Blob2*, unsigned __int64);
void AITimer_LoadGame(void*, unsigned __int64);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorAvoidThreatCover_LoadGame(void*, Arg1* apThread, unsigned __int64 apLoadGameBuffer)
{
	unsigned int v0 = apThread->uc + 0x18;
	CombatBehaviorStack_CheckBuffer(apThread, v0);
	unsigned int v1 = apThread->uc;
	apThread->uc = v0;
	Blob1* v2 = (Blob1*)(apThread->u0 + (unsigned __int64)v1);
	if (v2)
	{
	v2->u10 = 0xff7fffff;
	v2->u14 = 0xff7fffff;
	v2->u0 = 0;
	v2->u8 = 0;
	}
	Blob2* u1202 = (Blob2*)(apThread->u0 + (unsigned __int64)apThread->u120);
	CombatBehaviorAvoidThreatBase_LoadGame(u1202, apLoadGameBuffer);
	AITimer_LoadGame(&u1202->k10, apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAvoidThreatCover_LoadGame

// @f4 0x1410ef540  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorEvadeThreat_LoadGame {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    // Makes room for bytes (rounded up to 4) on top of the stack; returns where they start.  src: reasoned
    void* Allocate(uint32_t bytes)
    {
        uint32_t newSize = size + ((bytes + 3) & ~3u);
        CombatBehaviorStack_CheckBuffer(newSize);
        uint32_t offset = size;
        size = newSize;
        return buffer + offset;
    }

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// A buffer a saved game is read from.  src: RTTI
class BGSLoadFormBuffer;

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::SetFailed(bool)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_SetFailed(bool failed);
    // CombatBehaviorThread::Ascend(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Ascend();

    // The running node's object.  src: reasoned
    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }

    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    uint32_t objectOffset;  // src: reasoned (where the running node's object starts)
};

// The behavior thread this game thread is running.  src: reasoned (thread-local)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// A behavior that evades a threat.  src: RTTI (name); layout src: reasoned (0x18 bytes, cleared)
class CombatPath;
class BSPathingRequest;
class CombatAimController;
class CombatBehaviorEvadeThreat {
public:
    CombatBehaviorEvadeThreat() : first(0), second(0), third(0) {}

    // CombatBehaviorEvadeThreat::Enter(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorEvadeThreat_Enter();
    void Enter() { CombatBehaviorEvadeThreat_Enter(); }
    // CombatBehaviorAvoidThreatBase::LoadGame(BGSLoadFormBuffer*)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorAvoidThreatBase_LoadGame(BGSLoadFormBuffer* buffer);
    void LoadGame(BGSLoadFormBuffer* buffer) { CombatBehaviorAvoidThreatBase_LoadGame(buffer); }

    CombatPath* first;  // src: reasoned (three values, cleared)
    BSPathingRequest* second;
    CombatAimController* third;
};

// The part of a behavior tree node that keeps its behavior object on the thread's stack.  src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObjectBase {
public:
    void LoadGame(CombatBehaviorThread* thread, BGSLoadFormBuffer* buffer);
};

// Loads the node: makes its behavior object on top of the thread's stack and lets it read its saved state.
// src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorEvadeThreat>::LoadGame(CombatBehaviorThread* thread, BGSLoadFormBuffer* buffer)
{
    new (thread->stack.Allocate(sizeof(CombatBehaviorEvadeThreat))) CombatBehaviorEvadeThreat;
    thread->GetObject<CombatBehaviorEvadeThreat>()->LoadGame(buffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorEvadeThreat_LoadGame

// @f4 0x1410ef5a0  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorResetResource_LoadGame {
struct RecordSource;
struct CombatBehaviorResetResource
{
    uint64_t spResource;
};

struct RecordBuffer
{
    uint8_t* data;
    uint32_t capacity;
    uint32_t used;
    uint8_t writerState[0x110];
    uint32_t recordOffset;

    void CombatBehaviorStack_CheckBuffer(uint32_t required);
};

void CombatBehaviorResetResource_LoadGame(CombatBehaviorResetResource* record, const RecordSource* source);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorResetResource_LoadGame(void*, RecordBuffer* apThread, const RecordSource* apLoadGameBuffer)
{
    uint32_t newSize = apThread->used + sizeof(CombatBehaviorResetResource);
    apThread->CombatBehaviorStack_CheckBuffer(newSize);
    uint32_t offset = apThread->used;
    apThread->used = newSize;
    CombatBehaviorResetResource* appended = reinterpret_cast<CombatBehaviorResetResource*>(apThread->data + offset);
    if (appended)
        appended->spResource = 0;
    return CombatBehaviorResetResource_LoadGame(reinterpret_cast<CombatBehaviorResetResource*>(apThread->data + apThread->recordOffset), apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorResetResource_LoadGame

// @f4 0x1410ef6b0  game/ai/combat/CombatPath.inl:207
namespace ns_CombatPathRequestGeneric_LoadGame_CombatPathingGoalPolicyAvoidThreat {
struct Object;

struct Member10_Object
{
	char data[0x4];
};

struct Member14_Object
{
	char data[0x4];
};

struct Object
{
	char pad00[0x10];
	Member10_Object k10;
	Member14_Object k14;
	Member18_Object k18;
};

void CombatPathRequest_LoadGame_CombatPathingGoalPolicyAvoidThreat();
void BGSLoadGameBuffer_LoadDataEndian(unsigned __int64, void*, unsigned int, unsigned int);
void CombatPathingSearchPolicyStandard_LoadGame(void*, unsigned __int64);

void CombatPathRequestGeneric_LoadGame_CombatPathingGoalPolicyAvoidThreat(Object* apThis, unsigned __int64 apLoadGameBuffer)
{
	CombatPathRequest_LoadGame_CombatPathingGoalPolicyAvoidThreat();
	BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &apThis->k10, 4, 4);
	BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &apThis->k14, 4, 4);
	CombatPathingSearchPolicyStandard_LoadGame(&apThis->k18, apLoadGameBuffer);
}
}   // namespace ns_CombatPathRequestGeneric_LoadGame_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410ef710  game/ai/combat/CombatPath.inl:73
namespace ns_CombatPathT_LoadGame_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat {
// src: symbol map (BGSLoadGameBuffer)
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};


void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);     // UpdateInitState: creates the singleton
extern MemoryManager MemoryManager_Instance_cbuffer;                               // the memory manager singleton
extern uint32_t MemoryManager_Instance_uiinitFence;                                    // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// src: PC_PDB_2019 (BSPathingSolution)
class BSPathingSolution
{
public:
    void BSPathingSolution_dtor();                                         // destructor

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy()
    {
        BSPathingSolution_dtor();
        GetMemoryManager().Deallocate(this, false);
    }

    volatile long m_refCount;   // 00
};

// src: symbol map (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : m_pointer(0) {}
    explicit BSTSmartPointer(T* pointer) : m_pointer(pointer)
    {
        if (m_pointer)
            _InterlockedIncrement(&m_pointer->m_refCount);
    }

    // src: reasoned name (drops the reference without the destructor)
    void Release()
    {
        T* pointer = m_pointer;
        if (pointer && _InterlockedDecrement(&pointer->m_refCount) == 0)
            pointer->Destroy();
    }

    T* m_pointer;
};

// src: RTTI (BSPathingStreamRead)
class BSPathingStreamRead
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    // src: reasoned name (slot 13, reads a pathing request smart pointer)
    virtual void ReadRequest(BSTSmartPointer<BSPathingRequest>& request);
    // src: reasoned name (slot 14, reads a pathing solution smart pointer)
    virtual void ReadSolution(BSTSmartPointer<BSPathingSolution>& solution);
};

// src: symbol map (PathingStreamLoadGame); constructor and destructor are out of line
struct PathingStreamLoadGame
{
    void PathingStreamLoadGame_ctor(BGSLoadGameBuffer* buffer);                // constructor
    void PathingStreamLoadGame_dtor();                                         // destructor

    BSPathingStreamRead& Stream() { return *reinterpret_cast<BSPathingStreamRead*>(this); }

    void* m_vtable;                 // 00
    BGSLoadGameBuffer* m_buffer;    // 08
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath
{
public:
    virtual ~CombatPath();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void vf04();
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual void vf08();
    virtual void vf09();
    virtual void GetPathDistance();
    virtual void CheckFinalPathSegment();
    virtual void CalculatePathLocation();
    virtual void vf0d();
    virtual void vf0e();
    virtual void SetAccelerationDecelerationMult();
    virtual void GetPathRequest();
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    // src: reasoned name (slot 18, the pathing request of the path)
    virtual BSPathingRequest* GetPathingRequest() const;

    // src: reasoned name (the request state of the path)
    int32_t GetState() const { return eState; }

    uint8_t pad08[0x14 - 0x08];
    int32_t eState;                 // 14
    uint8_t pad18[0x40 - 0x18];
};

// src: PC_PDB_2019 (CombatPathManager)
class CombatPathManager
{
public:
    bool SetPath(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request, const BSTSmartPointer<BSPathingSolution>& solution);
    bool QueueRequest(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request);
};

extern CombatPathManager* BSTSingletonSDMBase_pinstanceS_CombatPathManager;    // the combat path manager


// src: PC_PDB_2019 (CombatCoveredPath)
class CombatCoveredPath : public CombatPath
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    // src: reasoned name (the request state of the covered path)
    int32_t GetState() const { return m_coveredState; }

    int32_t m_coveredState;         // 40
    uint8_t pad44[0x78 - 0x44];
};

// src: PC_PDB_2019 (CombatSharedPathT<T>)
template <class T>
class CombatSharedPathT : public T
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    // src: reasoned name (the request state of the shared path)
    int32_t GetState() const { return m_sharedState; }

    uint8_t padShared[0x40];
    int32_t m_sharedState;          // +40
    uint8_t padShared44[0x58 - 0x44];
};

// src: PC_PDB_2019 (CombatPathingGoalPolicyAvoidThreat)
class CombatPathingGoalPolicyAvoidThreat : public CombatPathingGoalPolicy
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        apLoadGameBuffer->LoadDataEndian(&fCurrentThreatScore, sizeof(fCurrentThreatScore), sizeof(fCurrentThreatScore));
        apLoadGameBuffer->LoadDataEndian(&fActorHealth, sizeof(fActorHealth), sizeof(fActorHealth));
    }

    float fCurrentThreatScore;      // 08
    float fActorHealth;             // 0c
};


// src: PC_PDB_2019 (CombatPathDestinationNone)
class CombatPathDestinationNone
{
public:
    void LoadGame(BGSLoadGameBuffer*) {}
};
// src: symbol map (CombatPathingRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathingRequestGeneric
{
};

// src: symbol map (CombatPathRequest<T>)
template <class T>
class CombatPathRequest
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    void* m_request;                // 00
};

// src: PC_PDB_2019 (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >::LoadGame(apLoadGameBuffer);
        GoalPolicy.LoadGame(apLoadGameBuffer);
        SearchPolicy.LoadGame(apLoadGameBuffer);
    }

    Goal GoalPolicy;                // 08
    Search SearchPolicy;            // 20
};

// src: PC_PDB_2019 (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 0x1410ef710
template <class Path, class Request, class Destination>
void CombatPathT<Path, Request, Destination>::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    Path::LoadGame(apLoadGameBuffer);
    Request::LoadGame(apLoadGameBuffer);
    Destination::LoadGame(apLoadGameBuffer);
    if (this->GetState() == 8) {
        PathingStreamLoadGame stream;
        stream.PathingStreamLoadGame_ctor(apLoadGameBuffer);
        BSTSmartPointer<BSPathingSolution> sppath;
        stream.Stream().ReadSolution(sppath);
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        BSTSingletonSDMBase_pinstanceS_CombatPathManager->SetPath(this, request, sppath);
        request.Release();
        sppath.Release();
        stream.PathingStreamLoadGame_dtor();
    } else if (this->GetState() == 7) {
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        BSTSingletonSDMBase_pinstanceS_CombatPathManager->QueueRequest(this, request);
        request.Release();
    }
}

template class CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>;
}   // namespace ns_CombatPathT_LoadGame_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410ef8b0  game/ai/combat/CombatPath.inl:73
namespace ns_CombatPathT_LoadGame_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat {
// src: symbol map (BGSLoadGameBuffer)
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};


void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);     // UpdateInitState: creates the singleton
extern MemoryManager MemoryManager_Instance_cbuffer;                               // the memory manager singleton
extern uint32_t MemoryManager_Instance_uiinitFence;                                    // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// src: PC_PDB_2019 (BSPathingSolution)
class BSPathingSolution
{
public:
    void BSPathingSolution_dtor();                                         // destructor

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy()
    {
        BSPathingSolution_dtor();
        GetMemoryManager().Deallocate(this, false);
    }

    volatile long m_refCount;   // 00
};

// src: symbol map (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : m_pointer(0) {}
    explicit BSTSmartPointer(T* pointer) : m_pointer(pointer)
    {
        if (m_pointer)
            _InterlockedIncrement(&m_pointer->m_refCount);
    }

    // src: reasoned name (drops the reference without the destructor)
    void Release()
    {
        T* pointer = m_pointer;
        if (pointer && _InterlockedDecrement(&pointer->m_refCount) == 0)
            pointer->Destroy();
    }

    T* m_pointer;
};

// src: RTTI (BSPathingStreamRead)
class BSPathingStreamRead
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    // src: reasoned name (slot 13, reads a pathing request smart pointer)
    virtual void ReadRequest(BSTSmartPointer<BSPathingRequest>& request);
    // src: reasoned name (slot 14, reads a pathing solution smart pointer)
    virtual void ReadSolution(BSTSmartPointer<BSPathingSolution>& solution);
};

// src: symbol map (PathingStreamLoadGame); constructor and destructor are out of line
struct PathingStreamLoadGame
{
    void PathingStreamLoadGame_ctor(BGSLoadGameBuffer* buffer);                // constructor
    void PathingStreamLoadGame_dtor();                                         // destructor

    BSPathingStreamRead& Stream() { return *reinterpret_cast<BSPathingStreamRead*>(this); }

    void* m_vtable;                 // 00
    BGSLoadGameBuffer* m_buffer;    // 08
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath
{
public:
    virtual ~CombatPath();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void vf04();
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual void vf08();
    virtual void vf09();
    virtual void GetPathDistance();
    virtual void CheckFinalPathSegment();
    virtual void CalculatePathLocation();
    virtual void vf0d();
    virtual void vf0e();
    virtual void SetAccelerationDecelerationMult();
    virtual void GetPathRequest();
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    // src: reasoned name (slot 18, the pathing request of the path)
    virtual BSPathingRequest* GetPathingRequest() const;

    // src: reasoned name (the request state of the path)
    int32_t GetState() const { return eState; }

    uint8_t pad08[0x14 - 0x08];
    int32_t eState;                 // 14
    uint8_t pad18[0x40 - 0x18];
};

// src: PC_PDB_2019 (CombatPathManager)
class CombatPathManager
{
public:
    bool SetPath(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request, const BSTSmartPointer<BSPathingSolution>& solution);
    bool QueueRequest(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request);
};

extern CombatPathManager* BSTSingletonSDMBase_pinstanceS_CombatPathManager;    // the combat path manager


// src: PC_PDB_2019 (CombatSharedPathT<T>)
template <class T>
class CombatSharedPathT : public T
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    // src: reasoned name (the request state of the shared path)
    int32_t GetState() const { return m_sharedState; }

    uint8_t padShared[0x40];
    int32_t m_sharedState;          // +40
    uint8_t padShared44[0x58 - 0x44];
};

// src: PC_PDB_2019 (CombatPathingGoalPolicyAvoidThreat)
class CombatPathingGoalPolicyAvoidThreat : public CombatPathingGoalPolicy
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        apLoadGameBuffer->LoadDataEndian(&fCurrentThreatScore, sizeof(fCurrentThreatScore), sizeof(fCurrentThreatScore));
        apLoadGameBuffer->LoadDataEndian(&fActorHealth, sizeof(fActorHealth), sizeof(fActorHealth));
    }

    float fCurrentThreatScore;      // 08
    float fActorHealth;             // 0c
};


// src: PC_PDB_2019 (CombatPathDestinationNone)
class CombatPathDestinationNone
{
public:
    void LoadGame(BGSLoadGameBuffer*) {}
};
// src: symbol map (CombatPathingRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathingRequestGeneric
{
};

// src: symbol map (CombatPathRequest<T>)
template <class T>
class CombatPathRequest
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    void* m_request;                // 00
};

// src: PC_PDB_2019 (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >::LoadGame(apLoadGameBuffer);
        GoalPolicy.LoadGame(apLoadGameBuffer);
        SearchPolicy.LoadGame(apLoadGameBuffer);
    }

    Goal GoalPolicy;                // 08
    Search SearchPolicy;            // 20
};

// src: PC_PDB_2019 (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 0x1410ef8b0
template <class Path, class Request, class Destination>
void CombatPathT<Path, Request, Destination>::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    Path::LoadGame(apLoadGameBuffer);
    Request::LoadGame(apLoadGameBuffer);
    Destination::LoadGame(apLoadGameBuffer);
    if (this->GetState() == 8) {
        PathingStreamLoadGame stream;
        stream.PathingStreamLoadGame_ctor(apLoadGameBuffer);
        BSTSmartPointer<BSPathingSolution> sppath;
        stream.Stream().ReadSolution(sppath);
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        BSTSingletonSDMBase_pinstanceS_CombatPathManager->SetPath(this, request, sppath);
        request.Release();
        sppath.Release();
        stream.PathingStreamLoadGame_dtor();
    } else if (this->GetState() == 7) {
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        BSTSingletonSDMBase_pinstanceS_CombatPathManager->QueueRequest(this, request);
        request.Release();
    }
}

template class CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>;
}   // namespace ns_CombatPathT_LoadGame_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410efa50  game/ai/combat/CombatPath.inl:73
namespace ns_CombatPathT_LoadGame_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat {
// src: symbol map (BGSLoadGameBuffer)
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};


void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);     // UpdateInitState: creates the singleton
extern MemoryManager MemoryManager_Instance_cbuffer;                               // the memory manager singleton
extern uint32_t MemoryManager_Instance_uiinitFence;                                    // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// src: PC_PDB_2019 (BSPathingSolution)
class BSPathingSolution
{
public:
    void BSPathingSolution_dtor();                                         // destructor

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy()
    {
        BSPathingSolution_dtor();
        GetMemoryManager().Deallocate(this, false);
    }

    volatile long m_refCount;   // 00
};

// src: symbol map (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : m_pointer(0) {}
    explicit BSTSmartPointer(T* pointer) : m_pointer(pointer)
    {
        if (m_pointer)
            _InterlockedIncrement(&m_pointer->m_refCount);
    }

    // src: reasoned name (drops the reference without the destructor)
    void Release()
    {
        T* pointer = m_pointer;
        if (pointer && _InterlockedDecrement(&pointer->m_refCount) == 0)
            pointer->Destroy();
    }

    T* m_pointer;
};

// src: RTTI (BSPathingStreamRead)
class BSPathingStreamRead
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    // src: reasoned name (slot 13, reads a pathing request smart pointer)
    virtual void ReadRequest(BSTSmartPointer<BSPathingRequest>& request);
    // src: reasoned name (slot 14, reads a pathing solution smart pointer)
    virtual void ReadSolution(BSTSmartPointer<BSPathingSolution>& solution);
};

// src: symbol map (PathingStreamLoadGame); constructor and destructor are out of line
struct PathingStreamLoadGame
{
    void PathingStreamLoadGame_ctor(BGSLoadGameBuffer* buffer);                // constructor
    void PathingStreamLoadGame_dtor();                                         // destructor

    BSPathingStreamRead& Stream() { return *reinterpret_cast<BSPathingStreamRead*>(this); }

    void* m_vtable;                 // 00
    BGSLoadGameBuffer* m_buffer;    // 08
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath
{
public:
    virtual ~CombatPath();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void vf04();
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual void vf08();
    virtual void vf09();
    virtual void GetPathDistance();
    virtual void CheckFinalPathSegment();
    virtual void CalculatePathLocation();
    virtual void vf0d();
    virtual void vf0e();
    virtual void SetAccelerationDecelerationMult();
    virtual void GetPathRequest();
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    // src: reasoned name (slot 18, the pathing request of the path)
    virtual BSPathingRequest* GetPathingRequest() const;

    // src: reasoned name (the request state of the path)
    int32_t GetState() const { return eState; }

    uint8_t pad08[0x14 - 0x08];
    int32_t eState;                 // 14
    uint8_t pad18[0x40 - 0x18];
};

// src: PC_PDB_2019 (CombatPathManager)
class CombatPathManager
{
public:
    bool SetPath(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request, const BSTSmartPointer<BSPathingSolution>& solution);
    bool QueueRequest(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request);
};

extern CombatPathManager* BSTSingletonSDMBase_pinstanceS_CombatPathManager;    // the combat path manager


// src: PC_PDB_2019 (CombatCoveredPath)
class CombatCoveredPath : public CombatPath
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    // src: reasoned name (the request state of the covered path)
    int32_t GetState() const { return m_coveredState; }

    int32_t m_coveredState;         // 40
    uint8_t pad44[0x78 - 0x44];
};

// src: PC_PDB_2019 (CombatPathingGoalPolicyAvoidThreat)
class CombatPathingGoalPolicyAvoidThreat : public CombatPathingGoalPolicy
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        apLoadGameBuffer->LoadDataEndian(&fCurrentThreatScore, sizeof(fCurrentThreatScore), sizeof(fCurrentThreatScore));
        apLoadGameBuffer->LoadDataEndian(&fActorHealth, sizeof(fActorHealth), sizeof(fActorHealth));
    }

    float fCurrentThreatScore;      // 08
    float fActorHealth;             // 0c
};


// src: PC_PDB_2019 (CombatPathDestinationNone)
class CombatPathDestinationNone
{
public:
    void LoadGame(BGSLoadGameBuffer*) {}
};
// src: symbol map (CombatPathingRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathingRequestGeneric
{
};

// src: symbol map (CombatPathRequest<T>)
template <class T>
class CombatPathRequest
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    void* m_request;                // 00
};

// src: PC_PDB_2019 (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >::LoadGame(apLoadGameBuffer);
        GoalPolicy.LoadGame(apLoadGameBuffer);
        SearchPolicy.LoadGame(apLoadGameBuffer);
    }

    Goal GoalPolicy;                // 08
    Search SearchPolicy;            // 20
};

// src: PC_PDB_2019 (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 0x1410efa50
template <class Path, class Request, class Destination>
void CombatPathT<Path, Request, Destination>::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    Path::LoadGame(apLoadGameBuffer);
    Request::LoadGame(apLoadGameBuffer);
    Destination::LoadGame(apLoadGameBuffer);
    if (this->GetState() == 8) {
        PathingStreamLoadGame stream;
        stream.PathingStreamLoadGame_ctor(apLoadGameBuffer);
        BSTSmartPointer<BSPathingSolution> sppath;
        stream.Stream().ReadSolution(sppath);
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        BSTSingletonSDMBase_pinstanceS_CombatPathManager->SetPath(this, request, sppath);
        request.Release();
        sppath.Release();
        stream.PathingStreamLoadGame_dtor();
    } else if (this->GetState() == 7) {
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        BSTSingletonSDMBase_pinstanceS_CombatPathManager->QueueRequest(this, request);
        request.Release();
    }
}

template class CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>;
}   // namespace ns_CombatPathT_LoadGame_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410efbe0  game/ai/combat/CombatPath.inl:73
namespace ns_CombatPathT_LoadGame_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat {
// src: symbol map (BGSLoadGameBuffer)
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};


void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);     // UpdateInitState: creates the singleton
extern MemoryManager MemoryManager_Instance_cbuffer;                               // the memory manager singleton
extern uint32_t MemoryManager_Instance_uiinitFence;                                    // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// src: PC_PDB_2019 (BSPathingSolution)
class BSPathingSolution
{
public:
    void BSPathingSolution_dtor();                                         // destructor

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy()
    {
        BSPathingSolution_dtor();
        GetMemoryManager().Deallocate(this, false);
    }

    volatile long m_refCount;   // 00
};

// src: symbol map (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : m_pointer(0) {}
    explicit BSTSmartPointer(T* pointer) : m_pointer(pointer)
    {
        if (m_pointer)
            _InterlockedIncrement(&m_pointer->m_refCount);
    }

    // src: reasoned name (drops the reference without the destructor)
    void Release()
    {
        T* pointer = m_pointer;
        if (pointer && _InterlockedDecrement(&pointer->m_refCount) == 0)
            pointer->Destroy();
    }

    T* m_pointer;
};

// src: RTTI (BSPathingStreamRead)
class BSPathingStreamRead
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    // src: reasoned name (slot 13, reads a pathing request smart pointer)
    virtual void ReadRequest(BSTSmartPointer<BSPathingRequest>& request);
    // src: reasoned name (slot 14, reads a pathing solution smart pointer)
    virtual void ReadSolution(BSTSmartPointer<BSPathingSolution>& solution);
};

// src: symbol map (PathingStreamLoadGame); constructor and destructor are out of line
struct PathingStreamLoadGame
{
    void PathingStreamLoadGame_ctor(BGSLoadGameBuffer* buffer);                // constructor
    void PathingStreamLoadGame_dtor();                                         // destructor

    BSPathingStreamRead& Stream() { return *reinterpret_cast<BSPathingStreamRead*>(this); }

    void* m_vtable;                 // 00
    BGSLoadGameBuffer* m_buffer;    // 08
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath
{
public:
    virtual ~CombatPath();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void vf04();
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual void vf08();
    virtual void vf09();
    virtual void GetPathDistance();
    virtual void CheckFinalPathSegment();
    virtual void CalculatePathLocation();
    virtual void vf0d();
    virtual void vf0e();
    virtual void SetAccelerationDecelerationMult();
    virtual void GetPathRequest();
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    // src: reasoned name (slot 18, the pathing request of the path)
    virtual BSPathingRequest* GetPathingRequest() const;

    // src: reasoned name (the request state of the path)
    int32_t GetState() const { return eState; }

    uint8_t pad08[0x14 - 0x08];
    int32_t eState;                 // 14
    uint8_t pad18[0x40 - 0x18];
};

// src: PC_PDB_2019 (CombatPathManager)
class CombatPathManager
{
public:
    bool SetPath(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request, const BSTSmartPointer<BSPathingSolution>& solution);
    bool QueueRequest(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request);
};

extern CombatPathManager* BSTSingletonSDMBase_pinstanceS_CombatPathManager;    // the combat path manager

// src: symbol map (CombatPathingGoalPolicyAvoidThreat)
class CombatPathingGoalPolicyAvoidThreat
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        apLoadGameBuffer->LoadDataEndian(&m_field08, sizeof(m_field08), sizeof(m_field08));
        apLoadGameBuffer->LoadDataEndian(&m_field0c, sizeof(m_field0c), sizeof(m_field0c));
    }

    uint8_t pad08[0x8];
    uint32_t m_field08;    // 08
    uint32_t m_field0c;    // 0c
};


// src: PC_PDB_2019 (CombatPathDestinationNone)
class CombatPathDestinationNone
{
public:
    void LoadGame(BGSLoadGameBuffer*) {}
};
// src: symbol map (CombatPathingRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathingRequestGeneric
{
};

// src: symbol map (CombatPathRequest<T>)
template <class T>
class CombatPathRequest
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    void* m_request;                // 00
};

// src: PC_PDB_2019 (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >::LoadGame(apLoadGameBuffer);
        GoalPolicy.LoadGame(apLoadGameBuffer);
        SearchPolicy.LoadGame(apLoadGameBuffer);
    }

    Goal GoalPolicy;                // 08
    Search SearchPolicy;            // 20
};

// src: PC_PDB_2019 (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 0x1410efbe0
template <class Path, class Request, class Destination>
void CombatPathT<Path, Request, Destination>::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    Path::LoadGame(apLoadGameBuffer);
    Request::LoadGame(apLoadGameBuffer);
    Destination::LoadGame(apLoadGameBuffer);
    if (this->GetState() == 8) {
        PathingStreamLoadGame stream;
        stream.PathingStreamLoadGame_ctor(apLoadGameBuffer);
        BSTSmartPointer<BSPathingSolution> sppath;
        stream.Stream().ReadSolution(sppath);
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        BSTSingletonSDMBase_pinstanceS_CombatPathManager->SetPath(this, request, sppath);
        request.Release();
        sppath.Release();
        stream.PathingStreamLoadGame_dtor();
    } else if (this->GetState() == 7) {
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        BSTSingletonSDMBase_pinstanceS_CombatPathManager->QueueRequest(this, request);
        request.Release();
    }
}

template class CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>;
}   // namespace ns_CombatPathT_LoadGame_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410efd70  game/ai/combat/combatpathingrequestgeneric.inl:73
namespace ns_CombatPathingRequestGeneric_LoadGame_CombatPathingGoalPolicyAvoidThreat {
struct Object;

struct Member170_Object
{
	char data[0x4];
};

struct Member174_Object
{
	char data[0x4];
};


struct Object
{
	char pad00[0x170];
	Member170_Object k170;
	Member174_Object k174;
	CombatPathingSearchPolicyStandard k178;
};

void CombatPathingRequest_LoadGame();
void BGSLoadGameBuffer_LoadDataEndian(unsigned __int64, void*, unsigned int, unsigned int);
void CombatPathingSearchPolicyStandard_LoadGame(void*, unsigned __int64);

void CombatPathingRequestGeneric_LoadGame_CombatPathingGoalPolicyAvoidThreat(Object* apThis, unsigned __int64 apLoadGameBuffer)
{
	CombatPathingRequest_LoadGame();
	BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &apThis->k170, 4, 4);
	BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &apThis->k174, 4, 4);
	CombatPathingSearchPolicyStandard_LoadGame(&apThis->k178, apLoadGameBuffer);
}
}   // namespace ns_CombatPathingRequestGeneric_LoadGame_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410efdd0  game/ai/combat/CombatBlackboard.inl:644
namespace ns_CombatStaticBlackboard_LoadGame_CombatBehaviorContextAvoidThreat {
// addr: 0x140886780
// src: reasoned name

extern "C" {
void* BSTSingletonImplicit_QInstance_CombatBehaviorContextAvoidThreat(void*);
uint32_t BGSLoadGameBuffer_LoadVariableSizedValue(void*);
void BSFixedString_ctor(void*);
void BGSLoadGameBuffer_LoadStringA_BSFixedString(void*, void*);
bool FindCombatBlackboardMember(void*, void*);
void BSFixedString_dtor(void*);
}

static inline bool cmpslot(void** data, uint64_t off, void* local) { return FindCombatBlackboardMember(*(void**)((char*)data+off), local); }
struct ShapeList {
    void** data;
    char pad[8];
    uint32_t count;
};

struct ShapeOwner {
    char pad[0x24];
    uint32_t value;
};

struct Context {
    void CombatStaticBlackboard_LoadGame_CombatBehaviorContextAvoidThreat(void* arg2);
};

void Context::CombatStaticBlackboard_LoadGame_CombatBehaviorContextAvoidThreat(void* apLoadGameBuffer)
{
    void* arg1 = this;
    uint64_t memberName;
    ShapeList* list = (ShapeList*)BSTSingletonImplicit_QInstance_CombatBehaviorContextAvoidThreat(arg1);
    uint32_t num = BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
    if (num == 0) return;

    uint64_t count = num;
    do {
        BSFixedString_ctor(&memberName);
        BGSLoadGameBuffer_LoadStringA_BSFixedString(apLoadGameBuffer, &memberName);

        uint32_t n = list->count;
        uint32_t index = 0xffffffff;
        for (uint32_t i = 0; i < n && index == 0xffffffff; ++i) {
            if (cmpslot(list->data, (uint64_t)i*8, &memberName))
                index = i;
        }

        void* item;
        if (index != 0xffffffff)
            item = *(void**)((char*)list->data + (uint64_t)index*8);
        else
            item = nullptr;

        uint32_t newVal = BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
        uint32_t oldVal = ((ShapeOwner*)apLoadGameBuffer)->value;
        if (item) {
            void** vt = *(void***)item;
            uintptr_t off = *(uint32_t*)((char*)item + 0x10) + (uintptr_t)arg1;
            ((void(*)(void*, void*, uintptr_t))vt[7])(item, apLoadGameBuffer, off);
        }
        uint32_t total = oldVal + newVal;
        if (((ShapeOwner*)apLoadGameBuffer)->value < total)
            ((ShapeOwner*)apLoadGameBuffer)->value = total;

        BSFixedString_dtor(&memberName);
    } while (--count != 0);
}
}   // namespace ns_CombatStaticBlackboard_LoadGame_CombatBehaviorContextAvoidThreat

// @f4 0x1410effb0  bscore/bstsingleton.h:412
namespace ns_BSTSingletonImplicit_QInstance_CombatBehaviorContextAvoidThreat {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);
extern "C" int atexit_atonexit(void (*function)());
void atexit_BSTSingletonImplicit_instance_CombatBehaviorContextAvoidThreat();

// BSTArray<T> with the heap allocator.  src: shared header layout
struct SingletonArray {
    SingletonArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// one-time initialization state: 0 = not started, 1 = in progress, 2 = done; shared between threads.  src: reasoned
extern volatile long BSTSingletonImplicit_initBarrier_CombatBehaviorContextAvoidThreat;
extern uint32_t BSTSingletonImplicit_local_static_guard_CombatBehaviorContextAvoidThreat;
extern SingletonArray BSTSingletonImplicit_instance_CombatBehaviorContextAvoidThreat;

// src: reasoned name (thread-safe accessor of a function-static BSTArray singleton)
SingletonArray* GetSingletonArray()
{
    long state = BSTSingletonImplicit_initBarrier_CombatBehaviorContextAvoidThreat;
    if (state != 2) {
        state = _InterlockedCompareExchange(&BSTSingletonImplicit_initBarrier_CombatBehaviorContextAvoidThreat, 1, 0);
        if (state == 1) {
            uint32_t spins = 0;
            do {
                Sleep(spins < 10000 ? (++spins, 0) : 1);
                state = BSTSingletonImplicit_initBarrier_CombatBehaviorContextAvoidThreat;
            } while (state == 1);
        }
    }
    if (!(BSTSingletonImplicit_local_static_guard_CombatBehaviorContextAvoidThreat & 1)) {
        BSTSingletonImplicit_local_static_guard_CombatBehaviorContextAvoidThreat |= 1;
        BSTSingletonImplicit_instance_CombatBehaviorContextAvoidThreat.SingletonArray::SingletonArray();
        atexit_atonexit(atexit_BSTSingletonImplicit_instance_CombatBehaviorContextAvoidThreat);
    }
    if (state == 0) {
        _mm_mfence();
        BSTSingletonImplicit_initBarrier_CombatBehaviorContextAvoidThreat = 2;
    }
    return &BSTSingletonImplicit_instance_CombatBehaviorContextAvoidThreat;
}
}   // namespace ns_BSTSingletonImplicit_QInstance_CombatBehaviorContextAvoidThreat

// @f4 0x1410f00e0  game/ai/combat/CombatPath.inl:112
namespace ns_CombatPathRequest_Queue_CombatPathingGoalPolicyAvoidThreat {
struct BSPathingRequest {
    virtual void Destroy(int);
    volatile long refCount;
};
struct SmartPtr {
    BSPathingRequest* ptr;
    SmartPtr(BSPathingRequest* p) : ptr(p) {
        if (ptr) _InterlockedIncrement(&ptr->refCount);
    }
    ~SmartPtr() {
        BSPathingRequest* r = ptr;
        if (r && _InterlockedDecrement(&r->refCount) == 0) {
            r->Destroy(1);
        }
    }
};
extern "C" void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern "C" bool CombatPathManager_QueuePath(void*, void*, const SmartPtr& p);
bool CombatPathRequest_Queue_CombatPathingGoalPolicyAvoidThreat(BSPathingRequest** self, void* apPath) {
    return CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, apPath, SmartPtr(*self));
}
}   // namespace ns_CombatPathRequest_Queue_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410f0130  game/ai/combat/CombatPath.h:272
extern "C" {
uint8_t CombatPathManager_QueuePath(void* mgr, void* self, void** out);
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
}

uint8_t CombatPathT_QueueRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 208);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}

// @f4 0x1410f0190  game/ai/combat/CombatPath.h:272
namespace ns_CombatPathT_QueueRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat {
extern "C" {
uint8_t CombatPathManager_QueuePath(void* mgr, void* self, void** out);
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
}

uint8_t CombatPathT_QueueRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 152);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace ns_CombatPathT_QueueRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410f01f0  game/ai/combat/CombatPath.h:272
extern "C" {
uint8_t CombatPathManager_QueuePath(void* mgr, void* self, void** out);
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
}

uint8_t CombatPathT_QueueRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 120);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}

// @f4 0x1410f0250  game/ai/combat/CombatPath.h:272
extern "C" {
uint8_t CombatPathManager_QueuePath(void* mgr, void* self, void** out);
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
}

uint8_t CombatPathT_QueueRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 64);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}

// @f4 0x1410f0300  game/ai/combat/CombatBehaviorFlowControl.inl:146
namespace ns_CombatBehaviorImmediateFallbackSelector_NextChildSelector_SaveGame {
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t count);
extern "C" void AITimer_SaveGame(void* self, void* other);

struct Cls_a {
    uint32_t unk00;
    uint32_t value;
};

struct BGSSaveFormBuffer {
    uint8_t unk00[8];
    void* Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
};

extern "C" void CombatBehaviorImmediateFallbackSelector_NextChildSelector_SaveGame(Cls_a* self, BGSSaveFormBuffer* apSaveGameBuffer)
{
    uint32_t value = self->value;
    uint32_t newSize = apSaveGameBuffer->iBufferPosition + 4;
    if (newSize > apSaveGameBuffer->iBufferSize) {
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, newSize);
    }
    uint32_t idx = apSaveGameBuffer->iBufferPosition;
    *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(apSaveGameBuffer->Buffer) + idx) = value;
    apSaveGameBuffer->iBufferPosition = newSize;
    AITimer_SaveGame(&self->unk00 + 2, apSaveGameBuffer);
}
}   // namespace ns_CombatBehaviorImmediateFallbackSelector_NextChildSelector_SaveGame

// @f4 0x1410f0360  game/ai/combat/CombatBehaviorTreeNode.inl:357
namespace ns_CombatBehaviorTreeCreateContextNode_SaveGame_CombatBehaviorContextAvoidThreat {
struct Node {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t value;
};

struct CombatBehaviorThread {
    uint64_t Stack_pBuffer;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t StackFrameArray_ExtendedBuffer_Core_Buffer;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint32_t uiStackPosition;
};

Node* CombatStaticBlackboard_SaveGame_CombatBehaviorContextAvoidThreat(void* slot, void* key);
int BGSSaveGameBuffer_SaveFormID(void* target, uint32_t value, uint32_t extra);

int CombatBehaviorTreeCreateContextNode_SaveGame_CombatBehaviorContextAvoidThreat(void* key, CombatBehaviorThread* apThread, void* apSaveGameBuffer)
{
    Node** slot = (Node**)(apThread->uiStackPosition + apThread->Stack_pBuffer);
    CombatStaticBlackboard_SaveGame_CombatBehaviorContextAvoidThreat(slot, apSaveGameBuffer);
    Node* node = *slot;
    uint32_t value = node ? node->value : 0;
    return BGSSaveGameBuffer_SaveFormID(apSaveGameBuffer, value, 0);
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_SaveGame_CombatBehaviorContextAvoidThreat

// @f4 0x1410f03b0  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorImmediateFallbackSelector {
struct BGSSaveFormBuffer {
    void* vtable;
    char* Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
};

struct BufferOwner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint32_t offset;
};

struct CombatBehaviorThread {
    uint64_t Stack_pBuffer;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t StackFrameArray_ExtendedBuffer_Core_Buffer;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint32_t uiStackPosition;
};

void BGSSaveGameBuffer_ExpandBuffer(BGSSaveFormBuffer* buffer, uint32_t newSize);
void* AITimer_SaveGame(void* target, void* value);

void* CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorImmediateFallbackSelector(BufferOwner* owner, CombatBehaviorThread* apThread, BGSSaveFormBuffer* apSaveGameBuffer)
{
    char* entries = reinterpret_cast<char*>(apThread->Stack_pBuffer + apThread->uiStackPosition);
    uint32_t value = *reinterpret_cast<uint32_t*>(entries + 4);
    uint32_t newPosition = apSaveGameBuffer->iBufferPosition + 4;
    if (newPosition > apSaveGameBuffer->iBufferSize)
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, newPosition);
    *reinterpret_cast<uint32_t*>(apSaveGameBuffer->Buffer + apSaveGameBuffer->iBufferPosition) = value;
    apSaveGameBuffer->iBufferPosition = newPosition;
    return AITimer_SaveGame(entries + 8, apSaveGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorImmediateFallbackSelector

// @f4 0x1410f0420  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatNewThreatEvent {
// The serialized behavior node data.  src: reasoned name
struct CombatBehaviorThread {
    char* Stack_pBuffer;        // +0x00
    char pad08[0x118];
    uint32_t uiStackPosition;   // +0x120
};

void* CombatFlagsT_int_SaveGame(void* data, void* arg);

// Passes the offset part of the node data to the reader.  src: reasoned name
void* CombatBehaviorTreeNodeObjectBase_SaveGame_CombatNewThreatEvent(void* self, CombatBehaviorThread* apThread, void* apSaveGameBuffer)
{
    uint64_t offset = (uint64_t)apThread->uiStackPosition + 4;
    return CombatFlagsT_int_SaveGame((void*)((uintptr_t)apThread->Stack_pBuffer + offset), apSaveGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatNewThreatEvent

// @f4 0x1410f0440  game/ai/combat/CombatBehaviorTreeNode.inl:59
// Table that holds a base pointer and a 32-bit element index at 0x120.
struct LookupSource
{
    void* unk000;   // 0x000
    void* unk008;   // 0x008
    void* unk010;   // 0x010
    void* unk018;   // 0x018
    void* unk020;   // 0x020
    void* unk028;   // 0x028
    void* unk030;   // 0x030
    void* unk038;   // 0x038
    void* unk040;   // 0x040
    void* unk048;   // 0x048
    void* unk050;   // 0x050
    void* unk058;   // 0x058
    void* unk060;   // 0x060
    void* unk068;   // 0x068
    void* unk070;   // 0x070
    void* unk078;   // 0x078
    void* unk080;   // 0x080
    void* unk088;   // 0x088
    void* unk090;   // 0x090
    void* unk098;   // 0x098
    void* unk0a0;   // 0x0a0
    void* unk0a8;   // 0x0a8
    void* unk0b0;   // 0x0b0
    void* unk0b8;   // 0x0b8
    void* unk0c0;   // 0x0c0
    void* unk0c8;   // 0x0c8
    void* unk0d0;   // 0x0d0
    void* unk0d8;   // 0x0d8
    void* unk0e0;   // 0x0e0
    void* unk0e8;   // 0x0e8
    void* unk0f0;   // 0x0f0
    void* unk0f8;   // 0x0f8
    void* unk100;   // 0x100
    void* unk108;   // 0x108
    void* unk110;   // 0x110
    void* unk118;   // 0x118
    uint32_t unk120;   // 0x120
};

// Consumes one element of the table together with the caller's argument.
void CombatBehaviorAvoidThreat_SaveGame(void* element, void* arg);

// Resolves the source's element and forwards it.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorAvoidThreat_SaveGame(void* unused, LookupSource* source, void* arg)
{
    CombatBehaviorAvoidThreat_SaveGame(static_cast<char*>(source->unk000) + source->unk120, arg);
}

// @f4 0x1410f0460  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAvoidThreatCover_SaveGame {
struct Stream;

class WriterBase
{
public:
    virtual void v0();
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
    virtual void v11();
    virtual void Write(void* field);

    char pad08[8];
};

class Writer_PathingStreamSaveGame_ctor : public WriterBase
{
public:
    Writer_PathingStreamSaveGame_ctor(Stream* stream) throw();
};

struct Inner
{
    void AITimer_SaveGame(Stream* stream) throw();
};

struct Target
{
    void* header;           // 0x00
    char field08[8];        // 0x08
    Inner inner;  // 0x10
};

struct CombatBehaviorThread
{
    char* Stack_pBuffer;             // 0x00
    char pad08[0x118];
    uint32_t uiStackPosition;        // 0x120
};

void CombatObjectT_Save_CombatObject(Stream* stream, void* header) throw();
void PathingStreamSaveGame_dtor(WriterBase* writer) throw();

struct Object
{
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorAvoidThreatCover_SaveGame(CombatBehaviorThread* ctx, Stream* stream);
};

void Object::CombatBehaviorTreeNodeObjectBase_CombatBehaviorAvoidThreatCover_SaveGame(CombatBehaviorThread* apThread, Stream* apSaveGameBuffer)
{
    Target* target = (Target*)(apThread->Stack_pBuffer + apThread->uiStackPosition);
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, target->header);
    {
        Writer_PathingStreamSaveGame_ctor writer(apSaveGameBuffer);
        WriterBase& base = writer;
        base.Write(&target->field08);
        PathingStreamSaveGame_dtor(&writer);
    }
    target->inner.AITimer_SaveGame(apSaveGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAvoidThreatCover_SaveGame

// @f4 0x1410f04c0  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorDodgeThreat_SaveGame {
struct Context;
struct Arg;

void CombatBehaviorDodgeThreat_SaveGame(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorDodgeThreat_SaveGame(Context* context, Blob* apThread, Arg* apSaveGameBuffer)
{
    CombatBehaviorDodgeThreat_SaveGame(apThread->base + apThread->offset, apSaveGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorDodgeThreat_SaveGame

// @f4 0x1410f04e0  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorEvadeThreat_SaveGame {
typedef void (*StoredCallback1)(uint64_t, uint64_t);
void CombatObjectT_Save_CombatObject(uint64_t, uint64_t);
void PathingStreamSaveGame_ctor(uint64_t, uint64_t);
void PathingStreamSaveGame_dtor(uint64_t);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorEvadeThreat_SaveGame(uint64_t self,int64_t *apThread,uint64_t apSaveGameBuffer)

{
  uint32_t value1;
  int64_t value2;
  int64_t alStack_18 [2];

  value1 = *(uint32_t *)(apThread + 0x24);
  value2 = *apThread;
  CombatObjectT_Save_CombatObject((uint64_t)(apSaveGameBuffer),(uint64_t)(*(uint64_t *)((uint64_t)value1 + value2)));
  PathingStreamSaveGame_ctor((uint64_t)(alStack_18),(uint64_t)(apSaveGameBuffer));
  (*reinterpret_cast<const StoredCallback1*>((alStack_18[0] + 0x60)))((uint64_t)(alStack_18), (uint64_t)((uint64_t *)((uint64_t)value1 + value2) + 1));
  PathingStreamSaveGame_dtor((uint64_t)(alStack_18));
  return;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorEvadeThreat_SaveGame

// @f4 0x1410f0540  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorResetResource_SaveGame {
struct Context;
struct Arg;

void CombatBehaviorResetResource_SaveGame(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorResetResource_SaveGame(Context* context, Blob* apThread, Arg* apSaveGameBuffer)
{
    CombatBehaviorResetResource_SaveGame(apThread->base + apThread->offset, apSaveGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorResetResource_SaveGame

// @f4 0x1410f0560  game/ai/combat/CombatBehaviorFlowControl.inl:405
namespace ns_CombatBehaviorWaitForEventBase_SaveGame_CombatBehaviorWaitForEvent {
struct Object;

struct Object
{
    uint8_t pad0[0x4];
    unsigned char m4; // +0x4
};

void CombatFlagsT_int_SaveGame(void*);

void CombatBehaviorWaitForEventBase_SaveGame_CombatBehaviorWaitForEvent(Object* apArg1)
{
    CombatFlagsT_int_SaveGame(&apArg1->m4);
}
}   // namespace ns_CombatBehaviorWaitForEventBase_SaveGame_CombatBehaviorWaitForEvent

// @f4 0x1410f0570  game/ai/combat/CombatPath.inl:175
namespace ns_CombatPathRequest_SaveGame_CombatPathingGoalPolicyAvoidThreat {
struct CombatPathingRequest {
    virtual void* DeleteThis(uint32_t flags);
    long uiRefCount;
};

struct Handler;

struct HandlerVtable {
    void* slots[12];
    void (*invoke)(Handler* handler, CombatPathingRequest** reference);
};

struct Handler {
    const HandlerVtable* vtable;
    uint8_t pad[8];
};

struct Holder {
    CombatPathingRequest* reference;
};

void PathingStreamSaveGame_ctor(Handler* handler);
void PathingStreamSaveGame_dtor(Handler* handler);

// Builds a handler and invokes it with a counted reference to the holder's object.
void CombatPathRequest_SaveGame_CombatPathingGoalPolicyAvoidThreat(Holder* holder)
{
    Handler stream;
    PathingStreamSaveGame_ctor(&stream);
    CombatPathingRequest* reference = holder->reference;
    if (reference)
        _InterlockedIncrement(&reference->uiRefCount);
    stream.vtable->invoke(&stream, &reference);
    CombatPathingRequest* object = reference;
    if (object) {
        if (_InterlockedDecrement(&object->uiRefCount) == 0)
            object->DeleteThis(1);
    }
    PathingStreamSaveGame_dtor(&stream);
}
}   // namespace ns_CombatPathRequest_SaveGame_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410f05d0  game/ai/combat/CombatPath.inl:196
namespace ns_CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyAvoidThreat {
class BGSSaveFormBuffer;

class CombatPathingRequest
{
public:
    virtual ~CombatPathingRequest();

    long uiRefCount;  // 08
};

struct PathingObjectPointer
{
    CombatPathingRequest* object;

    void Release()
    {
        CombatPathingRequest* current = object;
        if (current && !_InterlockedDecrement(&current->uiRefCount))
            delete current;
    }
};

class BSPathingStreamWrite
{
public:
    virtual ~BSPathingStreamWrite();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void DoWriteNumericID();
    virtual void WriteObject(const PathingObjectPointer& object);
};

// Stack image of a PathingStreamSaveGame (vtable and save buffer).
struct PathingStreamSaveGameData
{
    const void* const* vtable;
    BGSSaveFormBuffer* buffer;
};

void PathingStreamSaveGame_ctor(PathingStreamSaveGameData* stream, BGSSaveFormBuffer* buffer);
void PathingStreamSaveGame_dtor(PathingStreamSaveGameData* stream);

class CombatNavmeshSearch;
struct CombatPathingGoalPolicyAvoidThreat
{
    CombatNavmeshSearch* pSearch;
    void* unk08;

    void CombatPathingGoalPolicyAvoidThreat_SaveGame(BGSSaveFormBuffer* buffer);
};

struct CombatPathingSearchPolicyStandard
{
    void CombatPathingSearchPolicyStandard_SaveGame(BGSSaveFormBuffer* buffer);
};

struct PathingSaveOwner
{
    CombatPathingRequest* object;  // 00
    CombatPathingGoalPolicyAvoidThreat part08;   // 08
    CombatPathingSearchPolicyStandard part18;   // 18

    void CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyAvoidThreat(BGSSaveFormBuffer* buffer);
};

// Writes the owned pathing object through a save-game pathing stream, then saves both parts.
void PathingSaveOwner::CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyAvoidThreat(BGSSaveFormBuffer* apSaveGameBuffer)
{
    {
        PathingStreamSaveGameData stream;
        PathingStreamSaveGame_ctor(&stream, apSaveGameBuffer);
        PathingObjectPointer copy;
        copy.object = object;
        if (copy.object)
            _InterlockedIncrement(&copy.object->uiRefCount);
        reinterpret_cast<BSPathingStreamWrite*>(&stream)->WriteObject(copy);
        copy.Release();
        PathingStreamSaveGame_dtor(&stream);
    }
    part08.CombatPathingGoalPolicyAvoidThreat_SaveGame(apSaveGameBuffer);
    part18.CombatPathingSearchPolicyStandard_SaveGame(apSaveGameBuffer);
}
}   // namespace ns_CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410f0660  game/ai/combat/CombatPath.inl:53
namespace ns_CombatPathT_SaveGame_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat {
extern "C" {
void CombatSharedPathT_CombatCoveredPath_SaveGame(void* p, void* arg);
void CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyAvoidThreat(void* p, void* arg);
void PathingStreamSaveGame_ctor(void* tmp, void* arg);
void CombatPathManager_GetPath(void* mgr, void* self, void** out);
void BSPathingSolution_dtor(void* p);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
void PathingStreamSaveGame_dtor(void* tmp);
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void CombatPathT_SaveGame_CombatSharedPathT_CombatCoveredPath_CombatPathingGoalPolicyAvoidThreat(uint8_t* self, void* apSaveGameBuffer)
{
    CombatSharedPathT_CombatCoveredPath_SaveGame(self, apSaveGameBuffer);
    CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyAvoidThreat(self + 208, apSaveGameBuffer);
    if (*reinterpret_cast<uint32_t*>(self + 184) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* stream[2];
        PathingStreamSaveGame_ctor(stream, apSaveGameBuffer);
        void* p = nullptr;
        CombatPathManager_GetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, self, &p);
        stream[0][0x68 / 8](stream, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            BSPathingSolution_dtor(q);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, q, 0);
        }
        PathingStreamSaveGame_dtor(stream);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410f0730  game/ai/combat/CombatPath.inl:53
extern "C" {
void CombatSharedPathT_CombatPath_SaveGame(void* p, void* arg);
void CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyAvoidThreat(void* p, void* arg);
void PathingStreamSaveGame_ctor(void* tmp, void* arg);
void CombatPathManager_GetPath(void* mgr, void* self, void** out);
void BSPathingSolution_dtor(void* p);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
void PathingStreamSaveGame_dtor(void* tmp);
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void CombatPathT_SaveGame_CombatSharedPathT_CombatPathingGoalPolicyAvoidThreat(uint8_t* self, void* arg)
{
    CombatSharedPathT_CombatPath_SaveGame(self, arg);
    CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyAvoidThreat(self + 152, arg);
    if (*reinterpret_cast<uint32_t*>(self + 128) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        PathingStreamSaveGame_ctor(tmp, arg);
        void* p = nullptr;
        CombatPathManager_GetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            BSPathingSolution_dtor(q);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, q, 0);
        }
        PathingStreamSaveGame_dtor(tmp);
    }
}

// @f4 0x1410f0800  game/ai/combat/CombatPath.inl:53
namespace ns_CombatPathT_SaveGame_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat {
extern "C" {
void CombatCoveredPath_SaveGame(void* p, void* arg);
void CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyAvoidThreat(void* p, void* arg);
void PathingStreamSaveGame_ctor(void* tmp, void* arg);
void CombatPathManager_GetPath(void* mgr, void* self, void** out);
void BSPathingSolution_dtor(void* p);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
void PathingStreamSaveGame_dtor(void* tmp);
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void CombatPathT_SaveGame_CombatCoveredPath_CombatPathingGoalPolicyAvoidThreat_CombatPathDestinationNone(uint8_t* self, void* apSaveGameBuffer)
{
    CombatCoveredPath_SaveGame(self, apSaveGameBuffer);
    CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyAvoidThreat(self + 120, apSaveGameBuffer);
    if (*reinterpret_cast<uint32_t*>(self + 64) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* stream[2];
        PathingStreamSaveGame_ctor(stream, apSaveGameBuffer);
        void* p = nullptr;
        CombatPathManager_GetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, self, &p);
        stream[0][0x68 / 8](stream, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            BSPathingSolution_dtor(q);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, q, 0);
        }
        PathingStreamSaveGame_dtor(stream);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410f08d0  game/ai/combat/CombatPath.inl:53
extern "C" {
void CombatPath_SaveGame(void* p, void* arg);
void CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyAvoidThreat(void* p, void* arg);
void PathingStreamSaveGame_ctor(void* tmp, void* arg);
void CombatPathManager_GetPath(void* mgr, void* self, void** out);
void BSPathingSolution_dtor(void* p);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
void PathingStreamSaveGame_dtor(void* tmp);
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void CombatPathT_SaveGame_CombatPathingGoalPolicyAvoidThreat_CombatPathDestinationNone(uint8_t* self, void* arg)
{
    CombatPath_SaveGame(self, arg);
    CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyAvoidThreat(self + 64, arg);
    if (*reinterpret_cast<uint32_t*>(self + 20) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        PathingStreamSaveGame_ctor(tmp, arg);
        void* p = nullptr;
        CombatPathManager_GetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            BSPathingSolution_dtor(q);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, q, 0);
        }
        PathingStreamSaveGame_dtor(tmp);
    }
}

// @f4 0x1410f09a0  game/ai/combat/combatpathingrequestgeneric.inl:62
namespace ns_CombatPathingRequestGeneric_SaveGame_CombatPathingGoalPolicyAvoidThreat {
struct Object;


struct Object
{
	char pad00[0x168];
	CombatPathingGoalPolicyAvoidThreat k168;
	CombatPathingSearchPolicyStandard k178;
};

void CombatPathingRequest_SaveGame();
void CombatPathingGoalPolicyAvoidThreat_SaveGame(void*, unsigned __int64);
void CombatPathingSearchPolicyStandard_SaveGame(void*, unsigned __int64);

void CombatPathingRequestGeneric_SaveGame_CombatPathingGoalPolicyAvoidThreat(Object* apThis, unsigned __int64 apSaveGameBuffer)
{
	CombatPathingRequest_SaveGame();
	CombatPathingGoalPolicyAvoidThreat_SaveGame(&apThis->k168, apSaveGameBuffer);
	CombatPathingSearchPolicyStandard_SaveGame(&apThis->k178, apSaveGameBuffer);
}
}   // namespace ns_CombatPathingRequestGeneric_SaveGame_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410f09e0  game/ai/combat/CombatBlackboard.inl:623
namespace ns_CombatStaticBlackboard_SaveGame_CombatBehaviorContextAvoidThreat {
struct BGSSaveGameBuffer {
    uint8_t field_00[0x14];
    uint32_t iBufferPosition;
};

struct Entry;

struct EntryVtable {
    void* slots_00[6];
    void (*write)(Entry* entry, BGSSaveGameBuffer* stream, uintptr_t base);
};

struct Entry {
    EntryVtable* vtable;
    uint8_t field_08[8];
    uint32_t offset;
};

struct EntryList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry** begin() { return static_cast<Entry**>(allocator.data); }
};

struct Owner;

EntryList* BSTSingletonImplicit_QInstance_CombatBehaviorContextAvoidThreat(Owner* owner);
void* BSFixedString_QString(void* object);
void BGSSaveGameBuffer_SaveString(BGSSaveGameBuffer* stream, void* value, int flag);
uint32_t BGSSaveGameBuffer_StartVariableSizedValue(BGSSaveGameBuffer* stream);
void BGSSaveGameBuffer_SaveVariableSizedValue(BGSSaveGameBuffer* stream, uint32_t count);
void BGSSaveGameBuffer_SaveVariableSizedValue_2(BGSSaveGameBuffer* stream, uint32_t size, uint32_t mark);

// Writes every entry of the owner's list to a stream, bracketed by its element count.
void CombatStaticBlackboard_SaveGame_CombatBehaviorContextAvoidThreat(Owner* owner, BGSSaveGameBuffer* apSaveGameBuffer)
{
    EntryList* list = BSTSingletonImplicit_QInstance_CombatBehaviorContextAvoidThreat(owner);
    BGSSaveGameBuffer_SaveVariableSizedValue(apSaveGameBuffer, list->base.size);
    for (uint32_t index = 0; index < list->base.size; ++index) {
        Entry* entry = list->begin()[index];
        BGSSaveGameBuffer_SaveString(apSaveGameBuffer, BSFixedString_QString(&entry->field_08), 0);
        uint32_t mark = BGSSaveGameBuffer_StartVariableSizedValue(apSaveGameBuffer);
        uint32_t start = apSaveGameBuffer->iBufferPosition;
        entry->vtable->write(entry, apSaveGameBuffer, entry->offset + reinterpret_cast<uintptr_t>(owner));
        BGSSaveGameBuffer_SaveVariableSizedValue_2(apSaveGameBuffer, apSaveGameBuffer->iBufferPosition - start, mark);
    }
}
}   // namespace ns_CombatStaticBlackboard_SaveGame_CombatBehaviorContextAvoidThreat

// @f4 0x1410f0aa0  game/ai/combat/CombatPathBuilder.inl:305
namespace ns_CombatNavmeshSearchT_Search_CombatPathingGoalPolicyAvoidThreat_CombatPathingSearchPolicyTunnel {
extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;


struct BSFastNavmeshTriLocation {
    BSNavmesh* pNavmesh;        // +0x00
    uint16_t usTriangle;   // +0x08
    uint16_t unk0a;
    uint32_t unk0c;
    BSFastNavmeshTriHandle GetHandle() const {
        BSFastNavmeshTriHandle h;
        h.pNavmesh = pNavmesh;
        h.usTriangle = usTriangle;
        return h;
    }
    NiPoint3 Location;     // +0x10
    uint32_t unk1c;
};


class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;       // +0x20
    uint16_t usUserData;   // +0x24
    uint8_t ucGoalIndex;   // +0x26
    int8_t Flags;          // +0x27
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
    const T& operator[](uint32_t i) const { return data[i]; }
    T& Back() { return static_cast<T*>(data)[size - 1]; }
    const T& Back() const { return static_cast<const T*>(data)[size - 1]; }
    void Clear()
    {
        if (data) {
            size = 0;
        }
    }
};

struct ShapeBase {
    uint16_t unk00;
    uint8_t unk02;
    uint8_t unk03;
    __forceinline ShapeBase() : unk00(0), unk02(CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType), unk03(0) {}
};
struct SphereQuery : public ShapeBase {
    NiPoint3 center;
    float radius;
    __forceinline SphereQuery(const NiPoint3& c, float r) : center(c), radius(r) {}
};

struct SphereLambda {
    const SphereQuery* pSphere;
};

extern int32_t BSTArray_ForEach_lambda_2ebd2f63(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach_lambda_2ebd2f63(Shapes, fn) == 1;
    }
};

class CombatNavmeshSearch;

class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();           // +0x00
    virtual void vfn08();                      // +0x08
    virtual void vfn10();                      // +0x10
    virtual void vfn18();                      // +0x18
    virtual void vfn20();                      // +0x20
    virtual void vfn28();                      // +0x28
    virtual void vfn30();                      // +0x30
    virtual void vfn38();                      // +0x38
    virtual void vfn40();                      // +0x40
    virtual bool CheckSearchStarted(CombatNavmeshSearch* search);   // +0x48
    virtual bool CheckSearchCompleted(CombatNavmeshSearch* search); // +0x50

    uint8_t unk08[0xb2];
    uint8_t ucSearchFlags;                      // +0xba
    uint8_t unkbb[5];
    float fActorRadius;                         // +0xc0
    uint8_t unkc4[0x94];
    CombatPathingSearchArea* spSearchArea;      // +0x158

    bool CheckLocationBlocked(const NiPoint3& loc, float radius) const;
    __forceinline bool CheckSearchArea(const NiPoint3& loc) const
    {
        if (spSearchArea) {
            SphereQuery q(loc, fActorRadius);
            SphereLambda fn;
            fn.pSphere = &q;
            if (BSTArray_ForEach_lambda_2ebd2f63(spSearchArea->Shapes, fn) != 1) {
                return false;
            }
        }
        return true;
    }
};

template <class Node, class Edge, uint32_t MaxConnected>
class AStarSearch {
public:
    virtual ~AStarSearch();

    uint8_t unk08[0x110];
    AStarNode<Node, Edge>* pLastSearchedNode;   // +0x118
    uint8_t unk120[0x48];

    template <class Allocator>
    bool Search(BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray, bool flag);

    template <class Allocator>
    void GetPathToNode(const AStarNode<Node, Edge>* node, BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray);

    __forceinline bool IsSearching() const { return pLastSearchedNode != 0; }
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    enum STATE {
        STATE_SEARCHING = 0,
        STATE_SUCCESS = 1,
        STATE_FAILED = 2,
    };

    CombatPathBuilder* pBuilder;                                         // +0x168
    CombatPathingRequest* spRequest;                                     // +0x170
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> NodeArray;  // +0x178
    BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> LinkArray;  // +0x190
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> WaypointArray; // +0x1a8
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pAlternateGoalNode; // +0x1c0
    STATE eState;                                                        // +0x1c8
    uint32_t unk1cc;

    virtual STATE Search() = 0;

protected:
    void SetupSearch();
};

class CombatPathingGoalPolicyWithdraw {
public:
    uint8_t unk00[8];
    bool GetGoalLocation(NiPoint3&) { return false; }
};

class CombatPathingGoalPolicyAvoidThreat {
public:
    uint8_t unk00[8];
    bool GetGoalLocation(NiPoint3&) { return false; }
};


template <class BasePolicy>
class CombatPathingSearchPolicyTunnel {
public:
    uint8_t unk00[0x20];
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual STATE Search();
};

// src: PC_PDB_2019 0x1410f0aa0
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::Search()
{
    if (eState != STATE_FAILED) {
        STATE state = STATE_FAILED;
        SetupSearch();
        bool bStarted = IsSearching();
        if (!bStarted) {
            bStarted = spRequest->CheckSearchStarted(this);
        }
        if (bStarted) {
            if (AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::Search(
                    NodeArray, LinkArray, (spRequest->ucSearchFlags & 1) != 0)) {
                state = STATE_SUCCESS;
            } else {
                state = (pLastSearchedNode == 0) ? STATE_FAILED : STATE_SEARCHING;
                if (state == STATE_FAILED && pAlternateGoalNode) {
                    GetPathToNode(pAlternateGoalNode, NodeArray, LinkArray);
                    state = STATE_SUCCESS;
                }
            }
            if (state == STATE_SUCCESS && NodeArray.size != 0) {
                uint32_t nodeCount = NodeArray.size;
                if (nodeCount == 2) {
                    if (NodeArray[0].GetHandle() == NodeArray.Back().GetHandle()) {
                        LinkArray.Clear();
                    }
                }
                NiPoint3 goalLocation;
                if (this->GetGoalLocation(goalLocation)) {
                    if (NodeArray.size == 1) {
                        NodeArray.Add(NodeArray[0]);
                    }
                    CombatPathingRequest* req = spRequest;
                    float radius = pBuilder->GetActorRadius();
                    if (req->CheckSearchArea(goalLocation) &&
                        !req->CheckLocationBlocked(goalLocation, radius)) {
                        NodeArray[NodeArray.size - 1].Location = goalLocation;
                    } else {
                        state = STATE_FAILED;
                    }
                }
            }
        }
        eState = state;
    }

    if (eState != STATE_SEARCHING && !spRequest->CheckSearchCompleted(this)) {
        eState = STATE_FAILED;
    }
    return eState;
}
}   // namespace ns_CombatNavmeshSearchT_Search_CombatPathingGoalPolicyAvoidThreat_CombatPathingSearchPolicyTunnel

// @f4 0x1410f0c10  game/ai/combat/CombatPathBuilder.inl:305
namespace ns_CombatNavmeshSearchT_Search_CombatPathingGoalPolicyAvoidThreat_CombatPathingSearchPolicyStandard {
extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;


struct BSFastNavmeshTriLocation {
    BSNavmesh* pNavmesh;        // +0x00
    uint16_t usTriangle;   // +0x08
    uint16_t unk0a;
    uint32_t unk0c;
    BSFastNavmeshTriHandle GetHandle() const {
        BSFastNavmeshTriHandle h;
        h.pNavmesh = pNavmesh;
        h.usTriangle = usTriangle;
        return h;
    }
    NiPoint3 Location;     // +0x10
    uint32_t unk1c;
};


class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;       // +0x20
    uint16_t usUserData;   // +0x24
    uint8_t ucGoalIndex;   // +0x26
    int8_t Flags;          // +0x27
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
    const T& operator[](uint32_t i) const { return data[i]; }
    T& Back() { return static_cast<T*>(data)[size - 1]; }
    const T& Back() const { return static_cast<const T*>(data)[size - 1]; }
    void Clear()
    {
        if (data) {
            size = 0;
        }
    }
};

struct ShapeBase {
    uint16_t unk00;
    uint8_t unk02;
    uint8_t unk03;
    __forceinline ShapeBase() : unk00(0), unk02(CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType), unk03(0) {}
};
struct SphereQuery : public ShapeBase {
    NiPoint3 center;
    float radius;
    __forceinline SphereQuery(const NiPoint3& c, float r) : center(c), radius(r) {}
};

struct SphereLambda {
    const SphereQuery* pSphere;
};

extern int32_t BSTArray_ForEach_lambda_2ebd2f63(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach_lambda_2ebd2f63(Shapes, fn) == 1;
    }
};

class CombatNavmeshSearch;

class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();           // +0x00
    virtual void vfn08();                      // +0x08
    virtual void vfn10();                      // +0x10
    virtual void vfn18();                      // +0x18
    virtual void vfn20();                      // +0x20
    virtual void vfn28();                      // +0x28
    virtual void vfn30();                      // +0x30
    virtual void vfn38();                      // +0x38
    virtual void vfn40();                      // +0x40
    virtual bool CheckSearchStarted(CombatNavmeshSearch* search);   // +0x48
    virtual bool CheckSearchCompleted(CombatNavmeshSearch* search); // +0x50

    uint8_t unk08[0xb2];
    uint8_t ucSearchFlags;                      // +0xba
    uint8_t unkbb[5];
    float fActorRadius;                         // +0xc0
    uint8_t unkc4[0x94];
    CombatPathingSearchArea* spSearchArea;      // +0x158

    bool CheckLocationBlocked(const NiPoint3& loc, float radius) const;
    __forceinline bool CheckSearchArea(const NiPoint3& loc) const
    {
        if (spSearchArea) {
            SphereQuery q(loc, fActorRadius);
            SphereLambda fn;
            fn.pSphere = &q;
            if (BSTArray_ForEach_lambda_2ebd2f63(spSearchArea->Shapes, fn) != 1) {
                return false;
            }
        }
        return true;
    }
};

template <class Node, class Edge, uint32_t MaxConnected>
class AStarSearch {
public:
    virtual ~AStarSearch();

    uint8_t unk08[0x110];
    AStarNode<Node, Edge>* pLastSearchedNode;   // +0x118
    uint8_t unk120[0x48];

    template <class Allocator>
    bool Search(BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray, bool flag);

    template <class Allocator>
    void GetPathToNode(const AStarNode<Node, Edge>* node, BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray);

    __forceinline bool IsSearching() const { return pLastSearchedNode != 0; }
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    enum STATE {
        STATE_SEARCHING = 0,
        STATE_SUCCESS = 1,
        STATE_FAILED = 2,
    };

    CombatPathBuilder* pBuilder;                                         // +0x168
    CombatPathingRequest* spRequest;                                     // +0x170
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> NodeArray;  // +0x178
    BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> LinkArray;  // +0x190
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> WaypointArray; // +0x1a8
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pAlternateGoalNode; // +0x1c0
    STATE eState;                                                        // +0x1c8
    uint32_t unk1cc;

    virtual STATE Search() = 0;

protected:
    void SetupSearch();
};

class CombatPathingGoalPolicyWithdraw {
public:
    uint8_t unk00[8];
    bool GetGoalLocation(NiPoint3&) { return false; }
};

class CombatPathingGoalPolicyAvoidThreat {
public:
    uint8_t unk00[8];
    bool GetGoalLocation(NiPoint3&) { return false; }
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t unk00[0x20];
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual STATE Search();
};

// src: PC_PDB_2019 0x1410f0c10
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>::Search()
{
    if (eState != STATE_FAILED) {
        STATE state = STATE_FAILED;
        SetupSearch();
        bool bStarted = IsSearching();
        if (!bStarted) {
            bStarted = spRequest->CheckSearchStarted(this);
        }
        if (bStarted) {
            if (AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::Search(
                    NodeArray, LinkArray, (spRequest->ucSearchFlags & 1) != 0)) {
                state = STATE_SUCCESS;
            } else {
                state = (pLastSearchedNode == 0) ? STATE_FAILED : STATE_SEARCHING;
                if (state == STATE_FAILED && pAlternateGoalNode) {
                    GetPathToNode(pAlternateGoalNode, NodeArray, LinkArray);
                    state = STATE_SUCCESS;
                }
            }
            if (state == STATE_SUCCESS && NodeArray.size != 0) {
                uint32_t nodeCount = NodeArray.size;
                if (nodeCount == 2) {
                    if (NodeArray[0].GetHandle() == NodeArray.Back().GetHandle()) {
                        LinkArray.Clear();
                    }
                }
                NiPoint3 goalLocation;
                if (this->GetGoalLocation(goalLocation)) {
                    if (NodeArray.size == 1) {
                        NodeArray.Add(NodeArray[0]);
                    }
                    CombatPathingRequest* req = spRequest;
                    float radius = pBuilder->GetActorRadius();
                    if (req->CheckSearchArea(goalLocation) &&
                        !req->CheckLocationBlocked(goalLocation, radius)) {
                        NodeArray[NodeArray.size - 1].Location = goalLocation;
                    } else {
                        state = STATE_FAILED;
                    }
                }
            }
        }
        eState = state;
    }

    if (eState != STATE_SEARCHING && !spRequest->CheckSearchCompleted(this)) {
        eState = STATE_FAILED;
    }
    return eState;
}
}   // namespace ns_CombatNavmeshSearchT_Search_CombatPathingGoalPolicyAvoidThreat_CombatPathingSearchPolicyStandard

// @f4 0x1410f1010  game/ai/combat/CombatPath.h:269
namespace ns_CombatPathT_SetupDestination_CombatBehaviorAvoidThreat {
// src: reasoned name

void* CombatPathDestinationNone_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatBehaviorAvoidThreat(char* rcx)
{
    return CombatPathDestinationNone_SetupRequest(rcx + 256, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatBehaviorAvoidThreat

// @f4 0x1410f1020  game/ai/combat/CombatPath.h:269
namespace ns_CombatPathT_SetupDestination_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat {
// src: reasoned name

void* CombatPathDestinationNone_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat(char* rcx)
{
    return CombatPathDestinationNone_SetupRequest(rcx + 200, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410f1030  game/ai/combat/CombatPath.h:269
namespace ns_CombatPathT_SetupDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat {
// src: reasoned name

void* CombatPathDestinationNone_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat(char* rcx)
{
    return CombatPathDestinationNone_SetupRequest(rcx + 168, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410f1040  game/ai/combat/CombatPath.h:269
namespace ns_CombatPathT_SetupDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat {
// src: reasoned name

void* CombatPathDestinationNone_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat(char* rcx)
{
    return CombatPathDestinationNone_SetupRequest(rcx + 112, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410f1050  game/ai/combat/CombatPath.h:302
namespace ns_CombatPathRequest_SetupRequest_CombatPathingGoalPolicyAvoidThreat {
// Does nothing (an empty override or callback).
void CombatPathRequest_SetupRequest_CombatPathingGoalPolicyAvoidThreat()
{
}
}   // namespace ns_CombatPathRequest_SetupRequest_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410f1060  game/ai/combat/CombatPath.h:270
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat()
{
}

// @f4 0x1410f1070  game/ai/combat/CombatPath.h:270
namespace ns_CombatPathT_SetupRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat {
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat()
{
}
}   // namespace ns_CombatPathT_SetupRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410f1080  game/ai/combat/CombatPath.h:270
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat()
{
}

// @f4 0x1410f1090  game/ai/combat/CombatPath.h:270
namespace ns_CombatPathT_SetupRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat {
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat()
{
}
}   // namespace ns_CombatPathT_SetupRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410f10a0  game/ai/combat/combatpathingrequestgeneric.inl:30
namespace ns_CombatPathingRequestGeneric_SetupSearch_CombatPathingGoalPolicyAvoidThreat {
struct CombatPathingRequest;

struct AvoidThreatSettings
{
    uint64_t data[2];
};

struct StandardSearchSettings
{
    uint64_t data[3];
};

struct PathingPolicySettings
{
    AvoidThreatSettings avoidThreat;
    StandardSearchSettings standardSearch;
};

struct CombatPathingSetup
{
    bool CombatPathingRequestGeneric_SetupSearch_CombatPathingGoalPolicyAvoidThreat(CombatPathingRequest& request);

    const PathingPolicySettings& PolicySettings() const
    {
        return *reinterpret_cast<const PathingPolicySettings*>(
            this + 0x168);
    }
};

bool CombatPathingRequest_SetupSearch(CombatPathingSetup* setup, CombatPathingRequest& request);
AvoidThreatSettings* CombatNavmeshSearch_GetGoalPolicy_CombatPathingGoalPolicyAvoidThreat(CombatPathingRequest& request);
StandardSearchSettings* CombatNavmeshSearch_GetSearchPolicy_CombatPathingSearchPolicyStandard(CombatPathingRequest& request);

bool CombatPathingSetup::CombatPathingRequestGeneric_SetupSearch_CombatPathingGoalPolicyAvoidThreat(CombatPathingRequest& apSearch)
{
    const bool ready = CombatPathingRequest_SetupSearch(this, apSearch);
    if (ready)
    {
        if (AvoidThreatSettings* settings = CombatNavmeshSearch_GetGoalPolicy_CombatPathingGoalPolicyAvoidThreat(apSearch))
            memcpy(settings, &PolicySettings().avoidThreat, sizeof(*settings));
        if (StandardSearchSettings* settings = CombatNavmeshSearch_GetSearchPolicy_CombatPathingSearchPolicyStandard(apSearch))
            memcpy(settings, &PolicySettings().standardSearch, sizeof(*settings));
    }
    return ready;
}
}   // namespace ns_CombatPathingRequestGeneric_SetupSearch_CombatPathingGoalPolicyAvoidThreat
