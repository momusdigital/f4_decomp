// Functions of game/ai/combat/CombatBehaviorFindAttackLocation in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include "BSScrapArray.h"
#include <new>
#include <float.h>
#include <string.h>
#include <cstdint>
#include <atomic>
#include "MemoryManager.h"
#include "BSFixedString.h"
#include <windows.h>
#include <emmintrin.h>
#include "shared/AStarNode.h"
#include "shared/ArrayCount.h"
#include "shared/BGSSaveGameBuffer.h"
#include "shared/BSFastNavmeshTriHandle.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BehaviorThread.h"
#include "shared/ChildLink.h"
#include "shared/CombatObjectBase.h"
#include "shared/CombatPathBuilder.h"
#include "shared/CombatPathDestination.h"
#include "shared/CombatPathDestinationActor.h"
#include "shared/CombatPathDestinationLocation.h"
#include "shared/CombatPathDestinationNone.h"
#include "shared/CombatPathDestinationPoint.h"
#include "shared/CombatPathDestinationRef.h"
#include "shared/CombatPathIntrusiveObject.h"
#include "shared/CombatPathIntrusivePointer.h"
#include "shared/CombatPathPolicyPointer.h"
#include "shared/CombatPathRefCounted.h"
#include "shared/CombatPathRefObject.h"
#include "shared/CombatPathRefOffset.h"
#include "shared/CombatPathRequestCovered.h"
#include "shared/CombatPathRequestLanding.h"
#include "shared/CombatPathRequestOrbit.h"
#include "shared/CombatPathRequestRotatePath.h"
#include "shared/CombatPathRequestStandard.h"
#include "shared/CombatPathRequestStraightPath.h"
#include "shared/CombatPathSmartPointer.h"
#include "shared/CombatPathingGoalPolicyAvoidThreat.h"
#include "shared/CombatPathingGoalPolicyFindAttackLocation.h"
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
#include "shared/CombatStaticBlackboardMemberBase.h"
#include "shared/ConstructedObject.h"
#include "shared/DispatchObject.h"
#include "shared/Factory.h"
#include "shared/FactoryManager.h"
#include "shared/FactoryRegistry.h"
#include "shared/FixedString.h"
#include "shared/HashMap.h"
#include "shared/IPathBuilderFactoryBase.h"
#include "shared/InitializedOwner.h"
#include "shared/LocationPoint.h"
#include "shared/ManagedObject.h"
#include "shared/Member38_Object.h"
#include "shared/ObjectRegistration.h"
#include "shared/OwnedRef.h"
#include "shared/Params.h"
#include "shared/PathSource.h"
#include "shared/PopStackObject.h"
#include "shared/RefCounted.h"
#include "NiPointer.h"
#include "shared/CombatCoveredPath.h"
#include "shared/BSTDerivedCreator.h"
#include "shared/CombatPathRequestGeneric.h"
#include "shared/CombatPathT.h"
#include "shared/CombatSharedPathT.h"
#include "shared/BSPathingRequest.h"
#include "TESForm.h"
#include "shared/BGSObjectInstance.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/CombatPathRequestFlight.h"
#include "shared/CombatPathingGoalPolicyCharge.h"
#include "fields/CombatBehaviorTreeNode.h"
#include "fields/CombatBehaviorThread.h"
#include "types/CombatBehaviorContextFindAttackLocation.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/CombatObjectSaveLoadManager.h"
#include "types/BSNavmesh.h"
#include "types/BSFastNavmeshEdgeHandle.h"
#include "types/CombatState.h"
#include "types/CombatBehaviorThread.h"
#include "types/CombatNavmeshSearchNode.h"
#include "types/CombatPathingGoalPolicyReturnToCombatArea.h"
#include "types/CombatPathingGoalPolicyInvestigateLocation.h"
#include "types/CombatPathingGoalPolicyDistract.h"
#include "types/CombatPathingGoalPolicyFindTargetLocation.h"
#include "types/CombatPathingGoalPolicyFlank.h"
#include "shared/CombatRange.h"
#include "Actor.h"
#include "AITimer.h"
#include "types/CombatGroup.h"
#include "types/CombatController.h"
#include "enums/BSCRC32.h"
#include "enums/BSContainer.h"

// @f4 0x141107520  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatBehaviorFindAttackLocation_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool CombatBehaviorFindAttackLocation_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatBehaviorFindAttackLocation_lambda_3917b636_operator_call

// @f4 0x141107570  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorFindAttackLocation_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatBehaviorFindAttackLocation_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_CombatBehaviorFindAttackLocation_lambda_4b841932_operator_call

// @f4 0x141107600  game/ai/combat/CombatPathingRequest.h:70
namespace ns_CombatBehaviorFindAttackLocation_lambda_ef860cb8_operator_call {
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

uint32_t CombatBehaviorFindAttackLocation_lambda_ef860cb8_operator_call(NodeRef* a_this, Node* arShape)
{
    if ((arShape->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[arShape->type][a_this->node->type](arShape, a_this->node) != (bool)(arShape->flags & 1))
    {
        return BSContainer::Continue;
    }
    return BSContainer::Stop;
}
}   // namespace ns_CombatBehaviorFindAttackLocation_lambda_ef860cb8_operator_call

// @f4 0x141107670  game/ai/combat/CombatPathingRequest.h:71
namespace ns_CombatBehaviorFindAttackLocation_lambda_03c43929_operator_call {
struct Condition
{
    uint16_t id;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*ConditionEvaluator)(const Condition* condition, const Condition* subject);
extern ConditionEvaluator** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct ConditionContext
{
    const Condition* subject;

    uint32_t CombatBehaviorFindAttackLocation_lambda_03c43929_operator_call(const Condition* condition) const;
};

uint32_t ConditionContext::CombatBehaviorFindAttackLocation_lambda_03c43929_operator_call(const Condition* arShape) const
{
    if (!(arShape->flags & 0x80))
    {
        const Condition* input = subject;
        const bool value = CombatMathUtilities_pCheckIntersectionFunctionArray[arShape->type][input->type](arShape, input);
        const uint8_t expected = arShape->flags & 1;
        if (static_cast<uint8_t>(value) == expected)
            return BSContainer::Stop;
    }
    return BSContainer::Continue;
}
}   // namespace ns_CombatBehaviorFindAttackLocation_lambda_03c43929_operator_call

// @f4 0x1411076e0  game/ai/combat/CombatPathingRequest.h:72
namespace ns_CombatBehaviorFindAttackLocation_lambda_4cd50639_operator_call {
struct Node {
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*PredFn)(Node*, Node*);
extern PredFn** CombatMathUtilities_pCheckIntersectionFunctionArray;

// src: reasoned name (evaluate node predicate via 2D dispatch table)
int CombatBehaviorFindAttackLocation_lambda_4cd50639_operator_call(Node** a, Node* arShape) {
    if ((arShape->flags & 0x80) != 0) {
        Node* n = *a;
        if (CombatMathUtilities_pCheckIntersectionFunctionArray[arShape->type][n->type](arShape, n) != ((arShape->flags & 1) != 0)) {
            return false;
        }
    }
    return true;
}
}   // namespace ns_CombatBehaviorFindAttackLocation_lambda_4cd50639_operator_call

// @f4 0x1411079c0  game/ai/combat/CombatBehaviorFindAttackLocation.cpp:102
namespace ns_CombatBehaviorContextFindAttackLocation_CheckTargetVisible {
class CombatAimController;
struct CombatAimControllerVTable {
    void* precedingMethods[10];
    bool (*HasTargetLOS)(CombatAimController*,float);
};
template<class T> class CombatFlagsT { public: T value; bool QFlag(unsigned int bit) const { return (static_cast<unsigned int>(value) >> bit)&1; } };
class CombatAimController {
public:
    virtual void UnknownVirtual0();
    virtual void UnknownVirtual1();
    virtual void UnknownVirtual2();
    virtual void UnknownVirtual3();
    virtual void UnknownVirtual4();
    virtual void UnknownVirtual5();
    virtual void UnknownVirtual6();
    virtual void UnknownVirtual7();
    virtual void UnknownVirtual8();
    virtual void UnknownVirtual9();
    virtual bool HasTargetLOS(float tolerance);
    unsigned char unknown08[44];
    CombatFlagsT<int> Flags;
};
class CombatController { public: unsigned char unknown00[72]; CombatState* pCombatState; unsigned char unknown50[96]; CombatAimController* pActiveAimController; };
class CombatBehaviorController { public: unsigned char unknown00[104]; CombatController* pCombatController; };
class CombatBehaviorThread { public: unsigned char unknown00[344]; CombatBehaviorController* pController; };
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
extern const float real_7f7fffff;
class CombatBehaviorContextFindAttackLocation { public: static bool CheckTargetVisible(); };
// src: PC_PDB_2019 0x1411079c0
bool CombatBehaviorContextFindAttackLocation::CheckTargetVisible() {
    CombatController* controller=CombatBehaviorController_pCurrentThread->pController->pCombatController;
    bool visible=false;
    if(controller->pCombatState->bTarget360LOS) {
        CombatAimController* aim=controller->pActiveAimController;
        if(!aim || !aim->Flags.QFlag(5) || aim->HasTargetLOS(real_7f7fffff)) visible=true;
    }
    return visible;
}

}   // namespace ns_CombatBehaviorContextFindAttackLocation_CheckTargetVisible

// @f4 0x141107fd0  game/ai/combat/CombatBehaviorFindAttackLocation.cpp:172
namespace ns_CombatBehaviorFindLateralAttackLocation_Update {

// The behavior thread the calling thread is running.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// A path being followed; its state is the number at 0x14.
class CombatPath {
public:
    virtual void Unknown0();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void Update();

    // Whether the path has failed (state 6).
    bool HasFailed() const { return state == 6; }
    // Whether the path is in one of its four active states.
    bool IsActive() const { return state >= 1 && state <= 4; }

    uint64_t unk08;
    uint32_t hActor_iBits;
    uint32_t state;
};

bool CombatBehaviorContextFindAttackLocation_CheckTargetVisible();

// The current combat time.
extern float AITimer_fTimer;
// How long to wait between checks.
extern float fCombatFindAttackLocationCheckLOSUpdateTime_uValue_str;

// A timer on the combat clock.
struct AITimer {
    bool IsElapsed() const { return AITimer_fTimer - fStartTime >= duration; }
    void Start(float seconds)
    {
        fStartTime = AITimer_fTimer;
        duration = seconds;
    }

    float fStartTime;
    float duration;
};

struct CombatBehaviorFindLateralAttackLocation {
    void CombatBehaviorFindLateralAttackLocation_Update();

    CombatPath* path;
    uint64_t spAimController;
    AITimer checkTimer;
};

// One step of the behavior: updates the path; a path in state 6 ends the behavior with the flag set, a path outside
// states 1 to 4 ends it plainly, and while the path is active a periodic check may end it too.
void CombatBehaviorFindLateralAttackLocation::CombatBehaviorFindLateralAttackLocation_Update()
{
    path->Update();
    if (path->HasFailed()) {
        CombatBehaviorThread* thread = CombatBehaviorController_pCurrentThread;
        thread->SetFailed(true);
        thread->Ascend();
    } else if (!path->IsActive()) {
        CombatBehaviorController_pCurrentThread->Ascend();
    } else {
        if (checkTimer.IsElapsed()) {
            if (CombatBehaviorContextFindAttackLocation_CheckTargetVisible()) {
                CombatBehaviorController_pCurrentThread->Ascend();
            }
            checkTimer.Start(fCombatFindAttackLocationCheckLOSUpdateTime_uValue_str);
        }
    }
}
}   // namespace ns_CombatBehaviorFindLateralAttackLocation_Update

// @f4 0x1411080c0  game/ai/combat/CombatBehaviorFindAttackLocation.cpp:193
namespace ns_CombatBehaviorFindLateralAttackLocation_SaveGame {
class BGSSaveFormBuffer;
class CombatBehaviorFindLateralAttackLocation;
void AITimer_SaveGame(void*, void*);
void CombatObjectT_Save_CombatObject(void*, void*);

void CombatBehaviorFindLateralAttackLocation_SaveGame(void* apArg1, void* apSaveGameBuffer)
{
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, *reinterpret_cast<void**>(apArg1));
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(apArg1) + 8));
    AITimer_SaveGame(reinterpret_cast<uint8_t*>(apArg1) + 0x10, apSaveGameBuffer);
}
}   // namespace ns_CombatBehaviorFindLateralAttackLocation_SaveGame

// @f4 0x141108110  game/ai/combat/CombatBehaviorFindAttackLocation.cpp:205
namespace ns_CombatBehaviorFindLateralAttackLocation_LoadGame {
class BGSLoadFormBuffer;


struct CombatBehaviorFindLateralAttackLocation {
    NiPointer<NiRefObject> m_first;
    NiPointer<NiRefObject> m_second;
    uint64_t CheckLOSTimer;
    void LoadGame(BGSLoadFormBuffer* object);
};

extern NiRefObject* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(void* object);
extern void AITimer_LoadGame(void* dest, void* object);

// src: none; placeholder name.
void CombatBehaviorFindLateralAttackLocation::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    m_first = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
    m_second = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
    AITimer_LoadGame(&CheckLOSTimer, apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorFindLateralAttackLocation_LoadGame

// @f4 0x141108260  game/ai/combat/CombatBehaviorFindAttackLocation.cpp:317
namespace ns_CombatPathingGoalPolicyFindAttackLocation_Setup {
struct ActorHandle {
  unsigned value;
  ActorHandle(unsigned id) : value(id) {}
  ActorHandle() : value(0) {}
  ActorHandle(const ActorHandle &src) : value(src.value) {}
};
extern ActorHandle BSUntypedPointerHandle_21_5_hNull;
struct NiRefObject {
  virtual ~NiRefObject();
  virtual void DeleteThis() throw();
  long m_uiRefCount;
  void release() throw() {
    if (!(_InterlockedDecrement(&m_uiRefCount) & 0x3ff))
      DeleteThis();
  }
};
struct NiPoint3 {
  float x, y, z;
  NiPoint3 operator-(const NiPoint3 &right) const {
    NiPoint3 p = {x - right.x, y - right.y, z - right.z};
    return p;
  }
};
struct AimQuery {
  unsigned short slot;
  unsigned char mode;
};
struct CombatActor {
  struct Methods {
    void *objectMethods[0x898 / 8];
    NiPoint3 *(*getPoint)(CombatActor *, NiPoint3 *, unsigned);
  } *methods;
  char form[0x18];
  NiRefObject references;
  char actorState[0xd0 - 0x30];
  NiPoint3 position;
  bool Actor_GetStanceLocationOffset(void *, AimQuery &, NiPoint3 &) throw();
};
extern bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle &, CombatActor *&) throw();
struct ActorSource {
  CombatActor *cached;
  ActorHandle selected;
  ActorSource() : cached(0), selected() {}
  ActorSource(const ActorSource &src)
      : cached(src.cached), selected(src.selected) {}
  ActorSource(CombatActor *actor, ActorHandle handle)
      : cached(actor), selected(actor ? BSUntypedPointerHandle_21_5_hNull : handle) {}
};
struct ResolvedActor {
  struct HeldActor {
    CombatActor *ptr;
    HeldActor() : ptr(0) {}
    ~HeldActor() throw() {
      CombatActor *previous = ptr;
      if (previous) {
        previous->references.release();
      }
    }
  } retained;
  CombatActor *actor;
  explicit ResolvedActor(const ActorSource &src) throw() { resolve(src); }
  CombatActor *resolve(const ActorSource &source) {
    if (source.selected.value) {
      BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(source.selected, retained.ptr);
      actor = retained.ptr;
    } else {
      actor = source.cached;
    }
    return actor;
  }
};

struct ActorSlot {
  CombatActor *actor;
  void assign(CombatActor *const &value) throw() {
    CombatActor *old = actor;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->references.m_uiRefCount);
      actor = value;
      if (old)
        old->references.release();
    }
  }
};
struct CombatController {
  char controllerData[0x68];
  ActorHandle owner;
  char runtimeData[0x178 - 0x6c];
  CombatActor *cachedOwner;
};
struct TargetSelection {
  ActorSource primary, fallback;
};
struct CombatTarget {
  char targetData[0x10];
  CombatController *controller;
  TargetSelection CombatAimController_GetTarget() throw();
  ActorSource owner() const {
    return controller ? ActorSource(controller->cachedOwner, controller->owner)
                      : ActorSource();
  }
};
class CombatPathingRequest;
struct CombatNavmeshSearch {
  char settings[0x170];
  CombatPathingRequest* spRequest;
  char runtimeData[0x1c8 - 0x178];
  unsigned eState;
};
struct CombatPathingGoalPolicyFindAttackLocation {
  CombatNavmeshSearch *pSearch;
  char requestData[0x20];
  CombatTarget *spAimController;
  char selection[0x10];
  ActorSlot owner, opponent;
  NiPoint3 LOSLocationOffset;
  void CombatPathingGoalPolicyLocation_SetupGoal(void *) throw();
    void Setup(CombatNavmeshSearch *runtime);
};
void CombatPathingGoalPolicyFindAttackLocation::Setup(CombatNavmeshSearch *apSearch) {
  pSearch = apSearch;
  CombatPathingGoalPolicyLocation_SetupGoal(apSearch->spRequest);
  {
    ResolvedActor resolved(spAimController->owner());
    owner.assign(resolved.actor);
  }
  {
    ResolvedActor resolved(spAimController->CombatAimController_GetTarget().primary);
    opponent.assign(resolved.actor);
  }
  if (!owner.actor) {
    apSearch->eState = 2;
  } else {
    AimQuery query = {0, 0};
    if (!owner.actor->Actor_GetStanceLocationOffset(0, query, LOSLocationOffset)) {
      CombatActor *actor = owner.actor;
      NiPoint3 point;
      LOSLocationOffset =
          *actor->methods->getPoint(actor, &point, true) - actor->position;
    }
  }
}
}   // namespace ns_CombatPathingGoalPolicyFindAttackLocation_Setup

// @f4 0x141108490  game/ai/combat/CombatBehaviorFindAttackLocation.cpp:353
namespace ns_CombatPathingGoalPolicyFindAttackLocation_SaveGame {
struct CombatPathingGoalPolicyFindAttackLocation;


struct CombatPathingGoalPolicyFindAttackLocation
{
	char pad00[0x28];
	unsigned __int64 spAimController;
	CombatRange OptimalRange;
	Member38_Object k38;
    void SaveGame(unsigned __int64 auiArg1);
};

void CombatObjectT_Save_CombatObject(unsigned __int64, unsigned __int64);
void CombatRange_SaveGame(void*, unsigned __int64);

void CombatPathingGoalPolicyFindAttackLocation::SaveGame(unsigned __int64 apSaveGameBuffer)
{
	CombatObjectT_Save_CombatObject(apSaveGameBuffer, spAimController);
	CombatRange_SaveGame(&OptimalRange, apSaveGameBuffer);
	CombatRange_SaveGame(&k38, apSaveGameBuffer);
}
}   // namespace ns_CombatPathingGoalPolicyFindAttackLocation_SaveGame

// @f4 0x1411084e0  game/ai/combat/CombatBehaviorFindAttackLocation.cpp:365
namespace ns_CombatPathingGoalPolicyFindAttackLocation_LoadGame {


struct LoadSource;

NiRefObject* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(LoadSource* a_source);


void CombatRange_LoadGame(CombatRange* a_value, LoadSource* a_source);

// Loads the object pointer at +0x28 from the source, then the values at +0x30 and +0x38.
class CombatNavmeshSearch;
struct CombatPathingGoalPolicyFindAttackLocation
{
	CombatNavmeshSearch*                  pSearch;     // 00
	BSNavmesh*                  Goal_pNavMesh;     // 08
	void*                  unk10;     // 10
	void*                  unk18;     // 18
	void*                  unk20;     // 20
	NiPointer<NiRefObject> m_object;  // 28
	CombatRange            OptimalRange;   // 30
	CombatRange            MaximumRange;  // 38

	void CombatPathingGoalPolicyFindAttackLocation_LoadGame(LoadSource* a_source);
};

void CombatPathingGoalPolicyFindAttackLocation::CombatPathingGoalPolicyFindAttackLocation_LoadGame(LoadSource* apLoadGameBuffer)
{
	m_object = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
	CombatRange_LoadGame(&OptimalRange, apLoadGameBuffer);
	CombatRange_LoadGame(&MaximumRange, apLoadGameBuffer);
}
}   // namespace ns_CombatPathingGoalPolicyFindAttackLocation_LoadGame

// @f4 0x141108550  game/ai/combat/CombatBehaviorFindAttackLocation.cpp:342
namespace ns_CombatPathingGoalPolicyFindAttackLocation_operator_assign {

template <class T>
class NiPointer
{
public:
	NiPointer& operator=(T* a_object)
	{
		T* old = m_object;
		if (old != a_object) {
			if (a_object) {
				a_object->IncRefCount();
			}
			m_object = a_object;
			if (old) {
				old->DecRefCount();
			}
		}
		return *this;
	}

	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

struct CopiedValue
{
	void* m_data;  // 00
};

// Copies the first field, the object pointer at +0x28 (NiPointer assignment) and the values at +0x30 and +0x38 from
// another instance; the fields between +8 and +0x20 are left as they are.
struct PointerAndTwoValues
{
	void*                  m_head;    // 00
	void*                  unk08;     // 08
	void*                  unk10;     // 10
	void*                  unk18;     // 18
	void*                  unk20;     // 20
	NiPointer<NiRefObject> m_object;  // 28
	CopiedValue            m_first;   // 30
	CopiedValue            m_second;  // 38

	void CombatPathingGoalPolicyFindAttackLocation_operator_assign(const PointerAndTwoValues& a_other);
};

void PointerAndTwoValues::CombatPathingGoalPolicyFindAttackLocation_operator_assign(const PointerAndTwoValues& arPolicy)
{
	m_head = arPolicy.m_head;
	NiRefObject* old = m_object.m_object;
	NiRefObject* object = arPolicy.m_object.m_object;
	if (old != object) {
		if (object) {
			object->IncRefCount();
		}
		m_object.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
	m_first = arPolicy.m_first;
	m_second = arPolicy.m_second;
}
}   // namespace ns_CombatPathingGoalPolicyFindAttackLocation_operator_assign

// @f4 0x1411085c0  game/ai/combat/CombatBehaviorFindAttackLocation.cpp:333
namespace ns_CombatPathingGoalPolicyFindAttackLocation_CalculateKey {
extern "C" void CombatUtilities_GetAimAnglesFromVector(float* out, float* a, float* b);
extern "C" float RAD_TO_DEG_CombatBehaviorFindAttackLocation;
extern "C" float real_3f800000;
extern "C" float fCombatFindAttackLocationKeyAngle_uValue_str;

struct CombatPathingGoalPolicyFindAttackLocation {
    uint8_t unk00[0x28];
    uint8_t* spAimController;
};

extern "C" int CombatPathingGoalPolicyFindAttackLocation_CalculateKey(CombatPathingGoalPolicyFindAttackLocation* self, float* vec)
{
    uint8_t* rax = self->spAimController;
    float z = vec[2];
    float y = vec[1];
    float out0 = 0.0f;
    float out1 = 0.0f;
    z -= *reinterpret_cast<float*>(rax + 0x20);
    y -= *reinterpret_cast<float*>(rax + 0x1c);
    float x = vec[0];
    x -= *reinterpret_cast<float*>(rax + 0x18);
    float in[3];
    in[0] = x;
    in[1] = y;
    in[2] = z;
    CombatUtilities_GetAimAnglesFromVector(in, &out0, &out1);
    float scale = real_3f800000 / fCombatFindAttackLocationKeyAngle_uValue_str;
    float q = RAD_TO_DEG_CombatBehaviorFindAttackLocation;
    float a = q * out0 * scale;
    float b = q * out1 * scale;
    int ic = static_cast<int>(b);
    int ia = static_cast<int>(a);
    return (ia << 0x10) + ic;
}
}   // namespace ns_CombatPathingGoalPolicyFindAttackLocation_CalculateKey

// @f4 0x141108e90  game/ai/combat/CombatBehaviorFindAttackLocation.cpp:433
namespace ns_CombatBehaviorFindAttackLocation_SaveGame {
class BGSSaveFormBuffer;
class CombatBehaviorFindAttackLocation;
void AITimer_SaveGame(void*, void*);
void CombatObjectT_Save_CombatObject(void*, void*);

void CombatBehaviorFindAttackLocation_SaveGame(void* apArg1, void* apSaveGameBuffer)
{
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, *reinterpret_cast<void**>(apArg1));
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(apArg1) + 8));
    AITimer_SaveGame(reinterpret_cast<uint8_t*>(apArg1) + 0x10, apSaveGameBuffer);
}
}   // namespace ns_CombatBehaviorFindAttackLocation_SaveGame

// @f4 0x141108ee0  game/ai/combat/CombatBehaviorFindAttackLocation.cpp:444
namespace ns_CombatBehaviorFindAttackLocation_LoadGame {
class BGSLoadFormBuffer;


struct CombatBehaviorFindAttackLocation {
    NiPointer<NiRefObject> m_first;
    NiPointer<NiRefObject> m_second;
    uint64_t CheckLOSTimer;
    void LoadGame(BGSLoadFormBuffer* object);
};

extern NiRefObject* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(void* object);
extern void AITimer_LoadGame(void* dest, void* object);

// src: none; placeholder name.
void CombatBehaviorFindAttackLocation::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    m_first = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
    m_second = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
    AITimer_LoadGame(&CheckLOSTimer, apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorFindAttackLocation_LoadGame

// @f4 0x141109490  game/ai/combat/CombatBehaviorFindAttackLocation.cpp:541
namespace ns_CombatBehaviorFindAllyAttackLocation_Update {
struct CombatController;

struct CombatPath
{
    virtual void Start();
    virtual void Stop();
    virtual void Pause();
    virtual void Resume();
    virtual void Reset();
    virtual void Update();

    uint32_t m_uiRefCount;
    uint32_t actionId;
    uint32_t hActor;
    uint32_t eState;
    uint32_t ReadState() const volatile { return eState; }
};

struct CombatBehaviorFindAllyAttackLocation
{
    CombatPath* spPath;
    float CheckLOSTimer_fStartTime;
    float CheckLOSTimer_fTargetTime;
    void Update();
};

extern __declspec(thread) CombatController* CombatBehaviorController_pCurrentThread;
extern float AITimer_fTimer;
extern float fCombatFindAttackLocationCheckLOSUpdateTime_uValue_str;

void CombatBehaviorThread_SetFailed(CombatController* controller, bool enabled);
void CombatBehaviorThread_Ascend(CombatController* controller);
bool CombatBehaviorContextFindAttackLocation_CheckTargetVisible();

void CombatBehaviorFindAllyAttackLocation::Update()
{
    spPath->Update();
    if (spPath->eState == 6)
    {
        CombatController* controller = CombatBehaviorController_pCurrentThread;
        CombatBehaviorThread_SetFailed(controller, true);
        return CombatBehaviorThread_Ascend(controller);
    }

    if (spPath->ReadState() - 1 > 3)
    {
        return CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
    }

    if (AITimer_fTimer - CheckLOSTimer_fStartTime >= CheckLOSTimer_fTargetTime)
    {
        if (CombatBehaviorContextFindAttackLocation_CheckTargetVisible())
        {
            CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
        }
        const float interval = fCombatFindAttackLocationCheckLOSUpdateTime_uValue_str;
        CheckLOSTimer_fStartTime = AITimer_fTimer;
        CheckLOSTimer_fTargetTime = interval;
    }
}
}   // namespace ns_CombatBehaviorFindAllyAttackLocation_Update

// @f4 0x141109580  game/ai/combat/CombatBehaviorFindAttackLocation.cpp:562
namespace ns_CombatBehaviorFindAllyAttackLocation_SaveGame {
class BGSSaveFormBuffer;
class CombatBehaviorFindAllyAttackLocation;
void AITimer_SaveGame(void*, void*);
void CombatObjectT_Save_CombatObject(void*, void*);

void CombatBehaviorFindAllyAttackLocation_SaveGame(void* apArg1, void* apSaveGameBuffer)
{
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, *reinterpret_cast<void**>(apArg1));
    AITimer_SaveGame(reinterpret_cast<uint8_t*>(apArg1) + 8, apSaveGameBuffer);
}
}   // namespace ns_CombatBehaviorFindAllyAttackLocation_SaveGame

// @f4 0x1411095c0  game/ai/combat/CombatBehaviorFindAttackLocation.cpp:572
namespace ns_CombatBehaviorFindAllyAttackLocation_LoadGame {


struct LoadSource;

NiRefObject* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(LoadSource* a_source);

struct AITimer;

void AITimer_LoadGame(AITimer* a_record, LoadSource* a_source);

struct AITimer
{
	void* m_data;  // 00
};

// Loads the object pointer at +0 from the source, then the record at +8.
struct CombatBehaviorFindAllyAttackLocation
{
	NiPointer<NiRefObject> m_object;  // 00
	AITimer           CheckLOSTimer;  // 08

	void CombatBehaviorFindAllyAttackLocation_LoadGame(LoadSource* a_source);
};

void CombatBehaviorFindAllyAttackLocation::CombatBehaviorFindAllyAttackLocation_LoadGame(LoadSource* apLoadGameBuffer)
{
	m_object = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
	AITimer_LoadGame(&CheckLOSTimer, apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorFindAllyAttackLocation_LoadGame

// @f4 0x1411099d0  game/ai/combat/CombatBehaviorFindAttackLocation.cpp:638
namespace ns_CombatBehaviorFindHoldPositionAttackLocation_Update {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct CombatController;

struct CombatPath
{
    virtual void Start();
    virtual void Stop();
    virtual void Pause();
    virtual void Resume();
    virtual void Reset();
    virtual void Update();

    uint32_t m_uiRefCount;
    uint32_t actionId;
    uint32_t hActor;
    uint32_t eState;
    uint32_t ReadState() const volatile { return eState; }
};

struct CombatBehaviorFindHoldPositionAttackLocation
{
    CombatPath* spPath;
    float CheckLOSTimer_fStartTime;
    float CheckLOSTimer_fTargetTime;
    void Update();
};

extern __declspec(thread) CombatController* CombatBehaviorController_pCurrentThread;
extern float AITimer_fTimer;
extern float fCombatFindAttackLocationCheckLOSUpdateTime_uValue_str;

void CombatBehaviorThread_SetFailed(CombatController* controller, bool enabled);
void CombatBehaviorThread_Ascend(CombatController* controller);
bool CombatBehaviorContextFindAttackLocation_CheckTargetVisible();

// CombatBehaviorFindHoldPositionAttackLocation::Update in the 2019 PC symbols; placeholder name kept (this parameter type CombatUpdate* is not a stand-in)
void CombatBehaviorFindHoldPositionAttackLocation::Update()
{
    spPath->Update();
    if (spPath->eState == 6)
    {
        CombatController* controller = CombatBehaviorController_pCurrentThread;
        CombatBehaviorThread_SetFailed(controller, true);
        return CombatBehaviorThread_Ascend(controller);
    }

    if (spPath->ReadState() - 1 > 3)
    {
        return CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
    }

    if (AITimer_fTimer - CheckLOSTimer_fStartTime >= CheckLOSTimer_fTargetTime)
    {
        if (CombatBehaviorContextFindAttackLocation_CheckTargetVisible())
        {
            CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
        }
        const float interval = fCombatFindAttackLocationCheckLOSUpdateTime_uValue_str;
        CheckLOSTimer_fStartTime = AITimer_fTimer;
        CheckLOSTimer_fTargetTime = interval;
    }
}
}   // namespace ns_CombatBehaviorFindHoldPositionAttackLocation_Update

// @f4 0x141109ac0  game/ai/combat/CombatBehaviorFindAttackLocation.cpp:659
namespace ns_CombatBehaviorFindHoldPositionAttackLocation_SaveGame {
class BGSSaveFormBuffer;
class CombatBehaviorFindHoldPositionAttackLocation;
void AITimer_SaveGame(void*, void*);
void CombatObjectT_Save_CombatObject(void*, void*);

void CombatBehaviorFindHoldPositionAttackLocation_SaveGame(void* apArg1, void* apSaveGameBuffer)
{
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, *reinterpret_cast<void**>(apArg1));
    AITimer_SaveGame(reinterpret_cast<uint8_t*>(apArg1) + 8, apSaveGameBuffer);
}
}   // namespace ns_CombatBehaviorFindHoldPositionAttackLocation_SaveGame

// @f4 0x141109b00  game/ai/combat/CombatBehaviorFindAttackLocation.cpp:669
namespace ns_CombatBehaviorFindHoldPositionAttackLocation_LoadGame {


struct LoadSource;

NiRefObject* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(LoadSource* a_source);


void AITimer_LoadGame(AITimer* a_record, LoadSource* a_source);


// Loads the object pointer at +0 from the source, then the record at +8.
struct CombatBehaviorFindHoldPositionAttackLocation
{
	NiPointer<NiRefObject> m_object;  // 00
	AITimer           CheckLOSTimer;  // 08

	void CombatBehaviorFindHoldPositionAttackLocation_LoadGame(LoadSource* a_source);
};

void CombatBehaviorFindHoldPositionAttackLocation::CombatBehaviorFindHoldPositionAttackLocation_LoadGame(LoadSource* apLoadGameBuffer)
{
	m_object = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
	AITimer_LoadGame(&CheckLOSTimer, apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorFindHoldPositionAttackLocation_LoadGame

// @f4 0x141109b60  game/ai/combat/CombatBehaviorFindAttackLocation.cpp:60
namespace ns_CombatBehaviorTreeFindAttackLocation_Initialize {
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


struct TimestampKey;
extern TimestampKey FindAttackLocationFailedTimeStampKey;
float AITimer_QTimer();
struct TimestampNode : TreeNode { TimestampKey* key; float (*clock)(); };
extern const char CombatBehaviorTreeNodeObject2_vftable_CombatBehaviorSetBlackboardData;
extern const char CombatBehaviorTreeNodeObject_vftable_CombatBehaviorFindAllyAttackLocation;
extern const char CombatBehaviorTreeNodeObject_vftable_CombatBehaviorFindHoldPositionAttackLocation;
extern const char CombatBehaviorTreeNodeObject_CombatBehaviorFindAttackLocation_vftable;
extern const char CombatBehaviorTreeNodeObject_vftable_CombatBehaviorFindLateralAttackLocation;
extern const char CombatBehaviorTreeNodeObject_vftable_CombatBehaviorFallbackSelector_NextChildSelector;
extern const char CombatBehaviorTreeCreateContextNode_vftable_CombatBehaviorContextFindAttackLocation;

void CombatBehaviorTreeFindAttackLocation_Initialize(BehaviorTree* tree)
{
    TimestampNode* timestamp;
    if (TimestampNode* storage = AllocateNode<TimestampNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeNodeObject2_vftable_CombatBehaviorSetBlackboardData;
        storage->key = &FindAttackLocationFailedTimeStampKey;
        storage->clock = AITimer_QTimer;
        timestamp = storage;
    } else {
        timestamp = 0;
    }
    TreeNode* ally;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeNodeObject_vftable_CombatBehaviorFindAllyAttackLocation;
        ally = storage;
    } else {
        ally = 0;
    }
    TreeNode* hold;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeNodeObject_vftable_CombatBehaviorFindHoldPositionAttackLocation;
        hold = storage;
    } else {
        hold = 0;
    }
    TreeNode* move;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeNodeObject_CombatBehaviorFindAttackLocation_vftable;
        move = storage;
    } else {
        move = 0;
    }
    TreeNode* lateral;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeNodeObject_vftable_CombatBehaviorFindLateralAttackLocation;
        lateral = storage;
    } else {
        lateral = 0;
    }
    TreeNode* selector;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeNodeObject_vftable_CombatBehaviorFallbackSelector_NextChildSelector;
        selector = storage;
    } else {
        selector = 0;
    }
    TreeNode* context;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeCreateContextNode_vftable_CombatBehaviorContextFindAttackLocation;
        context = storage;
    } else {
        context = 0;
    }
    TreeBranch timestampBranch;
    TreeBranch* timestampResult = CombatBehaviorTree_AddNode(&timestampBranch, "Set Failed Timestamp", timestamp);
    TreeBranch allyBranch;
    TreeBranch* allyResult = CombatBehaviorTree_AddNode(&allyBranch, "Find Ally Attack Location", ally);
    TreeBranch holdBranch;
    TreeBranch* holdResult = CombatBehaviorTree_AddNode(&holdBranch, "Find Hold Position Location", hold);
    TreeBranch moveBranch;
    TreeBranch* moveResult = CombatBehaviorTree_AddNode(&moveBranch, "Find Attack Location", move);
    TreeBranch lateralBranch;
    TreeBranch* lateralResult = CombatBehaviorTree_AddNode(&lateralBranch, "Find Lateral Attack Location", lateral);
    TreeBranch* children1 = CombatBehaviorTree_TreeBuilder_operator_comma(lateralResult, moveResult);
    TreeBranch* children2 = CombatBehaviorTree_TreeBuilder_operator_comma(children1, holdResult);
    TreeBranch* children3 = CombatBehaviorTree_TreeBuilder_operator_comma(children2, allyResult);
    TreeBranch* children4 = CombatBehaviorTree_TreeBuilder_operator_comma(children3, timestampResult);
    TreeBranch selectorBranch;
    TreeBranch* selectorResult = CombatBehaviorTree_AddNode(&selectorBranch, "Find Attack Location Selector", selector);
    TreeBranch* subtree5 = CombatBehaviorTree_TreeBuilder_operator_index(selectorResult, children4);
    TreeBranch contextBranch;
    TreeBranch* contextResult = CombatBehaviorTree_AddNode(&contextBranch, "Find Attack Location Context", context);
    TreeBranch* subtree6 = CombatBehaviorTree_TreeBuilder_operator_index(contextResult, subtree5);
    TreeNode* root = CombatBehaviorTree_TreeBuilder_GetNode(subtree6);
    CombatBehaviorTree_CreateTree(tree, root);
    contextBranch.Release();
    selectorBranch.Release();
    lateralBranch.Release();
    moveBranch.Release();
    holdBranch.Release();
    allyBranch.Release();
    timestampBranch.Release();
}
}   // namespace ns_CombatBehaviorTreeFindAttackLocation_Initialize

// @f4 0x14110a010  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatBehaviorFindAttackLocation_lambda_afae9c71_operator_call {
struct Resource;
struct ResourceQueue {};
struct ResourceManager
{
    uint8_t managerState[0x200];
    ResourceQueue queue;
};

extern ResourceManager* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(ResourceQueue* queue, Resource* resource, uint32_t priority);

struct RaisePriority
{
    uint32_t priority;
    bool CombatBehaviorFindAttackLocation_lambda_afae9c71_operator_call(Resource* const& resource) const;
};

bool RaisePriority::CombatBehaviorFindAttackLocation_lambda_afae9c71_operator_call(Resource* const& aHandle) const
{
    Resource* requested = aHandle;
    if (requested)
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->queue,
                      requested, priority);
    return false;
}
}   // namespace ns_CombatBehaviorFindAttackLocation_lambda_afae9c71_operator_call

// @f4 0x14110a090  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatBehaviorFindAttackLocation_lambda_bc25a364_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool CombatBehaviorFindAttackLocation_lambda_bc25a364_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatBehaviorFindAttackLocation_lambda_bc25a364_operator_call

// @f4 0x14110a120  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorFindAttackLocation_lambda_4cc297a0_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool CombatBehaviorFindAttackLocation_lambda_4cc297a0_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatBehaviorFindAttackLocation_lambda_4cc297a0_operator_call

// @f4 0x14110a140  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorFindAttackLocation_lambda_4cc297a0_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool CombatBehaviorFindAttackLocation_lambda_4cc297a0_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatBehaviorFindAttackLocation_lambda_4cc297a0_helper_func_cdecl

// @f4 0x14110a190  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorFindAttackLocation_lambda_6a8857ba_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatBehaviorFindAttackLocation_lambda_6a8857ba_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_CombatBehaviorFindAttackLocation_lambda_6a8857ba_operator_call

// @f4 0x14110a1e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorFindAttackLocation_lambda_6a8857ba_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatBehaviorFindAttackLocation_lambda_6a8857ba_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_CombatBehaviorFindAttackLocation_lambda_6a8857ba_helper_func_cdecl

// @f4 0x14110a250  game/ai/combat/CombatSharedPath.inl:260
namespace ns_CombatBehaviorFindAttackLocation_lambda_21fe1087_operator_call {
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

struct Reference {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    NiRefObject handleRef;
};

struct Filter {
    Params* params;
};

struct __declspec(align(16)) ReferenceHolder {
    Reference* pointer;
};

void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(const uint32_t* handle, Reference** reference);
float CombatUtilities_CalculateDistanceSquared_NiPoint3(Reference* reference, const void* points);

static inline const void* PointsOrNull(const PathSource* source)
{
    return source->pointCount == 0 ? 0 : source->points;
}

static inline bool IsBeyondRadius(const Filter* self, Reference* reference)
{
    float distance = CombatUtilities_CalculateDistanceSquared_NiPoint3(reference, PointsOrNull(self->params->source));
    float radius = self->params->radius;
    return distance > radius * radius;
}

// src: PC_PDB_2019 0x14110a250
int CombatBehaviorFindAttackLocation_lambda_21fe1087_operator_call(Filter* self, const uint32_t* ahPartner, uint8_t* arbRemove)
{
    uint32_t isOutside = 0;
    uint32_t target = *ahPartner;
    ReferenceHolder sppartner;
    sppartner.pointer = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&target, &sppartner.pointer);

    Reference* reference = sppartner.pointer;
    if (!reference || IsBeyondRadius(self, reference))
        isOutside = 1;
    *arbRemove = (uint8_t)isOutside;

    if (reference)
        reference->handleRef.Release();
    return BSContainer::Continue;
}
}   // namespace ns_CombatBehaviorFindAttackLocation_lambda_21fe1087_operator_call

// @f4 0x14110a320  game/ai/combat/CombatSharedPath.inl:260
namespace ns_CombatBehaviorFindAttackLocation_lambda_dabc7b9d_operator_call {
// Distance check against a looked-up reference; the result is written through the out pointer.
struct NiRefObject {
    virtual void Slot0();
    virtual void Destroy();
    uint32_t m_uiRefCount;
};

struct Reference {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    NiRefObject part;
};

struct PointTable {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* data;
    void* unk98;
    uint32_t count;
};

struct CheckOwner {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    PointTable* table;
    void* unk0x80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
    void* unkC0;
    float radius;
};

struct DistanceCheck {
    CheckOwner* owner;
    int CombatBehaviorFindAttackLocation_lambda_dabc7b9d_operator_call(uint32_t* id, uint8_t* result);
};

struct RefHolder {
    Reference* p;
    void* extra;
    RefHolder() : p(0) {}
};

void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(uint32_t* id, RefHolder* out);
float CombatUtilities_CalculateDistanceSquared_NiPoint3(Reference* ref, void* point);

int DistanceCheck::CombatBehaviorFindAttackLocation_lambda_dabc7b9d_operator_call(uint32_t* id, uint8_t* arbRemove)
{
    uint32_t outside = 0;
    uint32_t handle = *id;
    RefHolder sppartner;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&handle, &sppartner);
    Reference* ref = sppartner.p;
    if (ref) {
        PointTable* table = owner->table;
        void* point = table->count == 0 ? 0 : table->data;
        float dist = CombatUtilities_CalculateDistanceSquared_NiPoint3(ref, point);
        float radius = owner->radius;
        if (dist > radius * radius) {
            outside = 1;
        }
    } else {
        outside = 1;
    }
    *arbRemove = outside;
    if (ref) {
        NiRefObject* part = &ref->part;
        uint32_t remaining = _InterlockedExchangeAdd((long*)&part->m_uiRefCount, -1) - 1;
        if ((remaining & 0x3ff) == 0) {
            part->Destroy();
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_CombatBehaviorFindAttackLocation_lambda_dabc7b9d_operator_call

// @f4 0x14110a480  game/ai/combat/CombatBehaviorMisc.h:134
namespace ns_CombatBehaviorSetBlackboardData_ctor {
struct ValueTable
{
    void CombatBlackboard_Set_AITimeStamp(const uint32_t& key, const float& value);
};

struct ProcessLists
{
    uint8_t unk00[0x58];
    ValueTable* LowActorHandleArray_pBuffer;
};

struct ProcessManager
{
    uint8_t unk00[0x68];
    ProcessLists* unk68;
};

struct ThreadData
{
    uint8_t unk000[0x158];
    ProcessManager* unk158;
};

extern __declspec(thread) ThreadData* CombatBehaviorController_pCurrentThread;

class CallResult
{
public:
    CallResult() {}
};

typedef float (*ValueGetter)();

CallResult CombatBehaviorSetBlackboardData_ctor(const uint32_t& apKey, const ValueGetter& arData)
{
    ValueTable* table = CombatBehaviorController_pCurrentThread->unk158->unk68->LowActorHandleArray_pBuffer;
    table->CombatBlackboard_Set_AITimeStamp(apKey, arData());
    return CallResult();
}
}   // namespace ns_CombatBehaviorSetBlackboardData_ctor

// @f4 0x14110a4f0  game/ai/combat/CombatBehaviorExpression.h:63
namespace ns_CombatBehaviorExpression_operator_cast_AITimeStamp_AITimeStamp {
// src: reasoned layout from this function: an object whose first field is a function taking it
struct FloatCallback {
    float (*compute)(FloatCallback* self);   // 00
};

// src: the function's name is not known. Stores the callback's result through the second argument and returns it.
float* CombatBehaviorExpression_operator_cast_AITimeStamp_AITimeStamp(FloatCallback* callback, float* result)
{
    *result = callback->compute(callback);
    return result;
}
}   // namespace ns_CombatBehaviorExpression_operator_cast_AITimeStamp_AITimeStamp

// @f4 0x14110a510  game/ai/combat/CombatBehaviorExpression.h:86
namespace ns_CombatBehaviorFunc_operator_cast_AITimeStamp_AITimeStamp {
// src: reasoned layout from this function: an object whose first field is a function taking it
struct FloatCallback {
    float (*compute)(FloatCallback* self);   // 00
};

// src: the function's name is not known. Stores the callback's result through the second argument and returns it.
float* CombatBehaviorFunc_operator_cast_AITimeStamp_AITimeStamp(FloatCallback* callback, float* result)
{
    *result = callback->compute(callback);
    return result;
}
}   // namespace ns_CombatBehaviorFunc_operator_cast_AITimeStamp_AITimeStamp

// @f4 0x14110a530  bscore/BSTArray.inl:641
namespace ns_BSTArray_Add_BSTTuple_BGSWorldLocation_float {
// A point in space.  src: Gamebryo naming
class NiPoint3 {
public:
    NiPoint3(const NiPoint3& other) throw() : x(other.x), y(other.y), z(other.z) {}

    float x;
    float y;
    float z;
};

// Where something is and what it relates to.
struct Placement {
    NiPoint3 position;
    void* reference;
};

// A placement with a size.
struct SizedPlacement {
    SizedPlacement(const Placement& placement, float size) throw()
        : position(placement.position), reference(placement.reference), size(size)
    {
    }

    NiPoint3 position;
    void* reference;
    float size;
};

struct SizedPlacementArray : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_BSTTuple_BGSWorldLocation(const Placement& placement, float size);
};

// Appends the placement with the given size and returns its index, or 0xFFFFFFFF when the array cannot grow.
uint32_t SizedPlacementArray::BSTArray_Add_BSTTuple_BGSWorldLocation(const Placement& aP0, float aP1)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t index = AddUninitialized(functor, capacity, sizeof(SizedPlacement));
    if (index != 0xFFFFFFFF) {
        SizedPlacement item(aP0, aP1);
        new (&static_cast<SizedPlacement*>(data)[index]) SizedPlacement(item);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSTTuple_BGSWorldLocation_float

// @f4 0x14110a690  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorFindAttackLocation {
// CombatBehaviorStack_Allocate_CombatBehaviorFindAttackLocation: appends a new 24-byte record to a byte buffer: makes room for it (CombatBehaviorStack_CheckBuffer), builds it in place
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
    RecordHandle CombatBehaviorStack_Allocate_CombatBehaviorFindAttackLocation();
    void CombatBehaviorStack_CheckBuffer(uint32_t size);   // makes room for the given size

    uint8_t* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;
};

RecordHandle CombatBehaviorStack::CombatBehaviorStack_Allocate_CombatBehaviorFindAttackLocation()
{
    uint32_t newSize = uiSize + sizeof(Record);
    CombatBehaviorStack_CheckBuffer(newSize);
    RecordHandle handle = { this, uiSize };
    uiSize = newSize;
    new (pBuffer + handle.offset) Record;
    return handle;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorFindAttackLocation

// @f4 0x14110a750  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorFindLateralAttackLocation {
// CombatBehaviorStack_Allocate_CombatBehaviorFindLateralAttackLocation: appends a new 24-byte record to a byte buffer: makes room for it (CombatBehaviorStack_CheckBuffer), builds it in place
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
    RecordHandle CombatBehaviorStack_Allocate_CombatBehaviorFindLateralAttackLocation();
    void CombatBehaviorStack_CheckBuffer(uint32_t size);   // makes room for the given size

    uint8_t* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;
};

RecordHandle CombatBehaviorStack::CombatBehaviorStack_Allocate_CombatBehaviorFindLateralAttackLocation()
{
    uint32_t newSize = uiSize + sizeof(Record);
    CombatBehaviorStack_CheckBuffer(newSize);
    RecordHandle handle = { this, uiSize };
    uiSize = newSize;
    new (pBuffer + handle.offset) Record;
    return handle;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorFindLateralAttackLocation

// @f4 0x14110a7b0  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorSetBlackboardData {
// A growable buffer with its used size at +0x0c.  src: reasoned name
struct Buffer {
    char unknown000[0xc];
    uint32_t size;
};

// Where a reserved field lives.  src: reasoned name
struct Cursor {
    Buffer* buffer;
    uint32_t offset;
};

void CombatBehaviorStack_CheckBuffer(Buffer* buffer, uint32_t size);

// Reserves four bytes at the end and returns where they are.
Cursor* CombatBehaviorStack_Allocate_CombatBehaviorSetBlackboardData(Buffer* buffer, Cursor* out)
{
    uint32_t newSize = buffer->size + 4;
    CombatBehaviorStack_CheckBuffer(buffer, newSize);
    uint32_t offset = buffer->size;
    out->buffer = buffer;
    out->offset = offset;
    buffer->size = newSize;
    return out;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorSetBlackboardData

// @f4 0x14110a800  game/ai/combat/CombatBehaviorStack.inl:99
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorSetBlackboardData_CombatBlackboardKey {
// Appends a 4-byte record to the byte buffer: makes room (CombatBehaviorStack_CheckBuffer), returns a reference (buffer, offset) to
// the new record and constructs it in place from `source` and `context` (CombatBehaviorSetBlackboardData_ctor, skipped for a null address
// like a placement new). Real names unknown.

struct Source;
struct Context;

struct Record
{
    void CombatBehaviorSetBlackboardData_ctor(Source* source, Context* context);   // constructor

    char data[4];
};

struct ByteBuffer;

struct RecordRef
{
    ByteBuffer* buffer;   // 00
    uint32_t offset;               // 08
};

struct ByteBuffer
{
    RecordRef Append(Source* const& source, Context* context);
    void CombatBehaviorStack_CheckBuffer(uint32_t size);   // reserves `size` bytes

    char* data;         // 00
    uint32_t unk08;     // 08
    uint32_t size;      // 0c
};

RecordRef ByteBuffer::Append(Source* const& arData1, Context* arData2)
{
    uint32_t newSize = size + sizeof(Record);
    CombatBehaviorStack_CheckBuffer(newSize);
    RecordRef ref;
    ref.buffer = this;
    ref.offset = size;
    size = newSize;
    Record* record = (Record*)(data + ref.offset);
    if (record)
        record->CombatBehaviorSetBlackboardData_ctor(arData1, arData2);
    return ref;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorSetBlackboardData_CombatBlackboardKey

// @f4 0x14110a890  game/ai/combat/CombatUtilities.h:209
namespace ns_CombatUtilities_CheckDistance_CombatHandlePtrProxy_Actor_NiPoint3 {
struct Object;
struct Object2;
struct NiRefObject;
struct Object4;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct NiRefObject
{
    virtual void vf0();
    virtual void* vf1();
    int m_uiRefCount; // +0x8
};

struct Object4
{
    float m0; // +0x0
    int m4; // +0x4
};

struct StackObj20
{
    Object2* m0; // +0x0
    void* m8; // +0x8
};


void* BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(void*, void*, void*);
float CombatUtilities_CalculateDistanceSquared_NiPoint3(void*, void*);

void* CombatUtilities_CheckDistance_CombatHandlePtrProxy_Actor_NiPoint3(Object4* apArg1, Object* arArg1, void* arArg2)
{
    StackObj20 tmp;
    void* value6;
    void* result;
    NiRefObject* sub;
    long result2;
    void* result3;
    float result4;
    tmp.m0 = 0;
    void* value5;
    if (arArg1->m8 != 0)
    {
        result = BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(&arArg1->m8, &tmp, arArg2);
        tmp.m8 = tmp.m0;
        if (tmp.m0 == 0)
        {
            value6 = tmp.m0;
            goto L_61;
        }
        sub = (NiRefObject*)&tmp.m0->m20;
        result2 = _InterlockedExchangeAdd((long*)&sub->m_uiRefCount, -1);
        if (((result2 - 1) & 0x3ff) == 0)
        {
            result3 = sub->vf1();
        }
        value5 = tmp.m8;
    }
    else
    {
        value5 = arArg1->m0;
    }
    value6 = value5;
    L_61: ;
    result4 = CombatUtilities_CalculateDistanceSquared_NiPoint3(value6, arArg2);
    apArg1->m4 = 0;
    apArg1->m0 = result4;
    return apArg1;
}
}   // namespace ns_CombatUtilities_CheckDistance_CombatHandlePtrProxy_Actor_NiPoint3

// @f4 0x14110a920  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_21fe1087 {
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
void BSTArray_ConditionalRemove_lambda_21fe1087(HandleList &list, const ProximityVisitor<0x40> &aFunctor,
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
}   // namespace ns_BSTArray_ConditionalRemove_lambda_21fe1087

// @f4 0x14110ab30  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_dabc7b9d {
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

extern bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(const unsigned &handle, Actor *&reference);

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
struct ProximityQuery {
  char request[0x78];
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
struct ProximityVisitor {
  ProximityQuery *query;
  bool outside(Actor *actor) const {
    float distance = CombatUtilities_CalculateDistanceSquared_NiPoint3(actor, query->region->begin());
    return distance > query->radius * query->radius;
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
void BSTArray_ConditionalRemove_lambda_dabc7b9d(HandleList &list, const ProximityVisitor &aFunctor,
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
}   // namespace ns_BSTArray_ConditionalRemove_lambda_dabc7b9d

// @f4 0x14110ad40  bscore/BSTArray.inl:1366
namespace ns_BSTArray_ConstructItems_BSTTuple_BGSWorldLocation_float_BSScrapArrayAllocator {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& pt) : x(pt.x), y(pt.y), z(pt.z) {}
};

class BGSWorldLocation {
public:
    NiPoint3 Point;
    TESForm* pSpace;
};

class ScrapHeap;
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned uiAllocSize;
};

template<class A, class B>
struct BSTTuple {
    A first;
    B second;
    BSTTuple(const A& a, const B& b) : first(a), second(b) {}
};
typedef BSTTuple<BGSWorldLocation, float> LocationTuple;

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P, class Q> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0, Q aP1);
};

template<> template<>
// src: PC_PDB_2019 0x14110ad40
void BSTArray<LocationTuple, BSScrapArrayAllocator>::ConstructItems<BGSWorldLocation, float>(
    unsigned aiStartIndex, unsigned aiCount, BGSWorldLocation aP0, float aP1)
{
    LocationTuple* next = static_cast<LocationTuple*>(pBuffer) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) LocationTuple(aP0, aP1);
}
}   // namespace ns_BSTArray_ConstructItems_BSTTuple_BGSWorldLocation_float_BSScrapArrayAllocator

// @f4 0x14110b080  game/ai/combat/CombatPathUtilities.inl:69
namespace ns_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFindAttackLocation {
// Factory: picks one of four object kinds from a type test and two flag bits,
// allocates it on the default heap, constructs it and runs its setup virtual.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct CombatPath;

struct Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFindAttackLocation
{
	uint64_t bits;
};

struct MadeVtbl_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFindAttackLocation
{
	void* slots[21];
	void (*Setup)(CombatPath* self, Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFindAttackLocation flags); // 0xA8
};

struct CombatPath
{
	MadeVtbl_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFindAttackLocation* vtbl;
};




bool CombatPathUtilities_CheckUseCoveredPath(Actor* source, Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFindAttackLocation flags);
bool CombatPathUtilities_CheckUseSharedPath(Actor* source, Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFindAttackLocation flags);
bool TESObjectREFR_IsCellAttached(Actor* source);
CombatPath* CombatPathT_ctor_CombatBehaviorFindAttackLocation(void* memory, Actor* source, void* target, void* extra, Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFindAttackLocation flags);
CombatPath* CombatPathT_ctor_CombatBehaviorFindAttackLocation_5(void* memory, Actor* source, void* target, void* extra, Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFindAttackLocation flags);
CombatPath* CombatPathT_ctor_CombatBehaviorFindAttackLocation_3(void* memory, Actor* source, void* target, void* extra, Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFindAttackLocation flags);
CombatPath* CombatPathT_ctor_CombatBehaviorFindAttackLocation_7(void* memory, Actor* source, void* target, void* extra, Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFindAttackLocation flags);

static void* HeapAllocate(unsigned int size)
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

CombatPath* CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFindAttackLocation(Actor* apActor, void* arRequest, void* arDestination, Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFindAttackLocation aParameters)
{
	CombatPath* made;
	if (CombatPathUtilities_CheckUseCoveredPath(apActor, aParameters))
	{
		if (CombatPathUtilities_CheckUseSharedPath(apActor, aParameters))
		{
			void* memory = HeapAllocate(0x1A8);
			made = memory ? CombatPathT_ctor_CombatBehaviorFindAttackLocation(memory, apActor, arRequest, arDestination, aParameters) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0x150);
			made = memory ? CombatPathT_ctor_CombatBehaviorFindAttackLocation_5(memory, apActor, arRequest, arDestination, aParameters) : 0;
		}
	}
	else
	{
		if (CombatPathUtilities_CheckUseSharedPath(apActor, aParameters))
		{
			void* memory = HeapAllocate(0x170);
			made = memory ? CombatPathT_ctor_CombatBehaviorFindAttackLocation_3(memory, apActor, arRequest, arDestination, aParameters) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0x118);
			made = memory ? CombatPathT_ctor_CombatBehaviorFindAttackLocation_7(memory, apActor, arRequest, arDestination, aParameters) : 0;
		}
	}
	made->vtbl->Setup(made, aParameters);
	return made;
}
}   // namespace ns_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x14110b260  game/ai/combat/CombatBehaviorTree.inl:186
namespace ns_CombatBehaviorTree_CreateContext_CombatBehaviorContextFindAttackLocation {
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
class CombatBehaviorContextFindAttackLocation;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeCreateContextNode<CombatBehaviorContextFindAttackLocation>::Create();
}   // namespace ns_CombatBehaviorTree_CreateContext_CombatBehaviorContextFindAttackLocation

// @f4 0x14110b2d0  game/ai/combat/CombatPathUtilities.inl:19
namespace ns_CombatPathUtilities_CreateGenericPath_CombatPathingGoalPolicyFindAttackLocation {
// A reference-counted object (count at +8).  src: reasoned name
struct CombatPathingRequest {
    virtual void DeleteThis(uint32_t flags);
    volatile long refCount;
};

// A counted pointer that starts empty.  src: reasoned name
struct RefPtr {
    CombatPathingRequest* object;
    RefPtr() : object(0) {}
    ~RefPtr()
    {
        CombatPathingRequest* o = object;
        if (o && _InterlockedDecrement(&o->refCount) == 0)
            o->DeleteThis(1);
    }
};

// Three words passed by value.  src: reasoned name
class CombatNavmeshSearch;
class CombatPathingRequest;
struct CombatPathingSearchPolicyStandard {
    CombatNavmeshSearch* pSearch;
    CombatPathingRequest* pRequest;
    void* c;
};

struct Request;
void CombatPathingGoalPolicyFindAttackLocation_ctor(Request* request) throw();
void CombatPathingGoalPolicyFindAttackLocation_dtor(Request* request) throw();

// A request object built around the caller's triple.  src: reasoned name
struct Request {
    char unknown00[0x98];
    CombatPathingSearchPolicyStandard triple;

    Request(const CombatPathingSearchPolicyStandard& t) { CombatPathingGoalPolicyFindAttackLocation_ctor(this); triple.pSearch = t.pSearch; triple.pRequest = t.pRequest; triple.c = t.c; }
    ~Request() { CombatPathingGoalPolicyFindAttackLocation_dtor(this); }
};

// The result pointer and the request it is filled from.  src: reasoned name
struct PendingCall {
    RefPtr result;
    Request request;
    PendingCall(const CombatPathingSearchPolicyStandard& t) : request(t) {}
};

// src: reasoned name
struct Actor;
void* CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFindAttackLocation(Actor* owner, RefPtr* out, void* arg, void* extra) throw();

// src: reasoned name
struct Actor {
    void* CombatPathUtilities_CreateGenericPath_CombatPathingGoalPolicyFindAttackLocation(void* unused, const CombatPathingSearchPolicyStandard* triple, void* arg, void* extra);
};

// Runs the request with a fresh result pointer.
void* Actor::CombatPathUtilities_CreateGenericPath_CombatPathingGoalPolicyFindAttackLocation(void* arGoalPolicy, const CombatPathingSearchPolicyStandard* arSearchPolicy, void* arDestination, void* aParameters)
{
    PendingCall call(*arSearchPolicy);
    return CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFindAttackLocation(this, &call.result, arDestination, aParameters);
}
}   // namespace ns_CombatPathUtilities_CreateGenericPath_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x14110b380  game/ai/combat/CombatBehaviorTree.inl:100
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorFindAllyAttackLocation {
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

class CombatBehaviorFindAllyAttackLocation;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorFindAllyAttackLocation>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorFindAllyAttackLocation

// @f4 0x14110b3f0  game/ai/combat/CombatBehaviorTree.inl:100
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorFindAttackLocation {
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

class CombatBehaviorFindAttackLocation;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorFindAttackLocation>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorFindAttackLocation

// @f4 0x14110b460  game/ai/combat/CombatBehaviorTree.inl:100
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorFindHoldPositionAttackLocation {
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

class CombatBehaviorFindHoldPositionAttackLocation;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorFindHoldPositionAttackLocation>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorFindHoldPositionAttackLocation

// @f4 0x14110b4d0  game/ai/combat/CombatBehaviorTree.inl:100
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorFindLateralAttackLocation {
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

class CombatBehaviorFindLateralAttackLocation;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorFindLateralAttackLocation>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorFindLateralAttackLocation

// @f4 0x14110b540  game/ai/combat/CombatBehaviorTree.inl:119
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorSetBlackboardData {
struct ConstructedObject;

extern const void* const CombatBehaviorTreeNodeObject2_vftable_CombatBehaviorSetBlackboardData[];

extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

struct Object
{
    const void* const* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
    void* unk30;
};

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void* MemoryManager_Allocate(uint64_t*,size_t,uint32_t,bool);
void CombatBehaviorTreeNode_ctor(ConstructedObject*);

Object* CombatBehaviorTree_CreateObject_CombatBehaviorSetBlackboardData(void** arData1, void** arData2)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    Object* node = (Object*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x38, 0, 0);
    if (node)
    {
        CombatBehaviorTreeNode_ctor((ConstructedObject*)node);
        node->vtable = CombatBehaviorTreeNodeObject2_vftable_CombatBehaviorSetBlackboardData;
        node->unk28 = *arData1;
        node->unk30 = *arData2;

        return node;
    }

    return 0;
}
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorSetBlackboardData

// @f4 0x14110b5e0  game/ai/combat/CombatBehaviorStack.inl:138
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorContextFindAttackLocation {
extern "C" void* BSTSingletonImplicit_QInstance_CombatBehaviorContextFindAttackLocation();

// The singleton's registered static members. // src: PDB 1.10.155
struct BlackboardMemberArray
{
    void** members;
    char pad[8];
    uint32_t count;
    char pad2[4];
    uint32_t memberSize;
};

// A registered static blackboard member. // src: PDB 1.10.155
struct StaticBlackboardMember
{
    void** vtable;
    char pad[8];
    uint32_t offset;
};

// CombatBehaviorStack  // src: PDB 1.10.155
struct CombatBehaviorStack
{
    unsigned char* buffer;
    uint32_t bufferSize;
    uint32_t size;
};

// CombatBehaviorStack::Deallocate<CombatBehaviorContextFindAttackLocation>  // src: PDB 1.10.155
void CombatBehaviorStack_Deallocate_CombatBehaviorContextFindAttackLocation(CombatBehaviorStack* stack)
{
    uint32_t step = (((BlackboardMemberArray*)BSTSingletonImplicit_QInstance_CombatBehaviorContextFindAttackLocation())->memberSize + 3) & 0xFFFFFFFC;
    step += 4;
    unsigned char* base = &stack->buffer[stack->size - step];

    BlackboardMemberArray* members = (BlackboardMemberArray*)BSTSingletonImplicit_QInstance_CombatBehaviorContextFindAttackLocation();
    uint32_t count = members->count;
    if (count != 0)
    {
        for (uint32_t i = 0; i < members->count; ++i)
        {
            StaticBlackboardMember* member = (StaticBlackboardMember*)members->members[i];
            ((void(__fastcall**)(void*, unsigned char*))member->vtable)[4](member, &base[member->offset]);
        }
    }

    stack->size -= (step + 3) & 0xFFFFFFFC;
}
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorContextFindAttackLocation

// @f4 0x14110b670  game/ai/combat/CombatBehaviorStack.inl:138
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorFindAllyAttackLocation {
// src: reasoned layout from this function: a 16-byte stack element, a reference-counted pointer first
struct PopStackElement16 {
    PopStackObject* object;  // 00
    uint8_t unk08[8];

    ~PopStackElement16() throw()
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

// src: the function's name is not known. Pops the stack's last 16-byte element: releases its pointer and shrinks the
// size.
void CombatBehaviorStack::Deallocate()
{
    reinterpret_cast<PopStackElement16*>(pBuffer + static_cast<uint32_t>(uiSize - static_cast<uint32_t>(sizeof(PopStackElement16))))->~PopStackElement16();
    uiSize -= sizeof(PopStackElement16);
}
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorFindAllyAttackLocation

// @f4 0x14110b6a0  game/ai/combat/CombatBehaviorStack.inl:138
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorFindAttackLocation {
struct CombatBehaviorStack;
struct Object2;
struct NiRefObject;
struct Object4;

struct CombatBehaviorStack
{
    void* pBuffer; // +0x0
    uint8_t pad8[0x4];
    int uiSize; // +0xc
    void Deallocate();
};

struct Object2
{
    Object4* m0; // +0x0
    NiRefObject* m8; // +0x8
};

struct NiRefObject
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

void CombatBehaviorStack::Deallocate()
{
    Object2* sub = (Object2*)((uint8_t*)pBuffer + ((unsigned __int64)(unsigned int)(uiSize - 0x18)));
    if (sub->m8 != 0)
    {
        NiRefObject* value2 = sub->m8;
        long count0 = _InterlockedDecrement((long*)&sub->m8->m8);
        if (count0 == 0)
        {
            value2->vf1();
        }
    }
    if (sub->m0 != 0)
    {
        Object4* value3 = sub->m0;
        if (_InterlockedDecrement((long*)&sub->m0->m8) == 0)
        {
            value3->vf1();
        }
    }
    uiSize += -0x18;
}
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorFindAttackLocation

// @f4 0x14110b700  game/ai/combat/CombatBehaviorStack.inl:138
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorFindHoldPositionAttackLocation {
// src: reasoned layout from this function: a 16-byte stack element, a reference-counted pointer first
struct PopStackElement16 {
    PopStackObject* object;  // 00
    uint8_t unk08[8];

    ~PopStackElement16() throw()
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

// src: the function's name is not known. Pops the stack's last 16-byte element: releases its pointer and shrinks the
// size.
void CombatBehaviorStack::Deallocate()
{
    reinterpret_cast<PopStackElement16*>(pBuffer + static_cast<uint32_t>(uiSize - static_cast<uint32_t>(sizeof(PopStackElement16))))->~PopStackElement16();
    uiSize -= sizeof(PopStackElement16);
}
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorFindHoldPositionAttackLocation

// @f4 0x14110b730  game/ai/combat/CombatBehaviorStack.inl:138
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorFindLateralAttackLocation {
struct CombatBehaviorStack;
struct Object2;
struct NiRefObject;
struct Object4;

struct CombatBehaviorStack
{
    void* pBuffer; // +0x0
    uint8_t pad8[0x4];
    int uiSize; // +0xc
    void Deallocate();
};

struct Object2
{
    Object4* m0; // +0x0
    NiRefObject* m8; // +0x8
};

struct NiRefObject
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

void CombatBehaviorStack::Deallocate()
{
    Object2* sub = (Object2*)((uint8_t*)pBuffer + ((unsigned __int64)(unsigned int)(uiSize - 0x18)));
    if (sub->m8 != 0)
    {
        NiRefObject* value2 = sub->m8;
        long count0 = _InterlockedDecrement((long*)&sub->m8->m8);
        if (count0 == 0)
        {
            value2->vf1();
        }
    }
    if (sub->m0 != 0)
    {
        Object4* value3 = sub->m0;
        if (_InterlockedDecrement((long*)&sub->m0->m8) == 0)
        {
            value3->vf1();
        }
    }
    uiSize += -0x18;
}
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorFindLateralAttackLocation

// @f4 0x14110b7a0  bscore/bstarrayalg.h:197
namespace ns_Find_lambda_7c22b5ea {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindWordKeyAt8Stride18FromIndex(const BSTArrayHeapAllocator* arArray, const uint16_t* arValue, uint32_t aiStartIndex) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(arArray + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = aiStartIndex; i < base->size && result == UINT32_MAX; ++i) {
        const uint16_t* data = static_cast<const uint16_t*>(arArray->data);
        if (data[static_cast<size_t>(i) * 12 + 4] == *arValue) {
            result = i;
        }
    }
    return result;
}
}   // namespace ns_Find_lambda_7c22b5ea

// @f4 0x14110b7f0  bscore/bstarrayalg.h:197
namespace ns_Find_lambda_99c3a047 {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindWordKeyAt8Stride18FromIndex(const BSTArrayHeapAllocator* arArray, const uint16_t* arValue, uint32_t aiStartIndex) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(arArray + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = aiStartIndex; i < base->size && result == UINT32_MAX; ++i) {
        const uint16_t* data = static_cast<const uint16_t*>(arArray->data);
        if (data[static_cast<size_t>(i) * 12 + 4] == *arValue) {
            result = i;
        }
    }
    return result;
}
}   // namespace ns_Find_lambda_99c3a047

// @f4 0x14110b850  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_03c43929 {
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

// _lambda_03c43929d188259af55dcdd4874c2ea2_: stops at the first tested shape whose test result equals its inverted bit (its type has no name in C++).
struct ShapeTest03c43929d188259af55dcdd4874c2ea2 {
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

    // BSTArray<GenericShape, BSTSmallArrayHeapAllocator<320>>::ForEach<_lambda_03c43929d188259af55dcdd4874c2ea2_>
    // src: modding community (Buffout 4 PDB)
    template <class Functor>
    BSContainer::ForEachResult BSTArray_ForEach_lambda_03c43929(Functor& functor);

    uint32_t size;
};

// Calls functor on each shape until it asks to stop.
template <>
BSContainer::ForEachResult BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> >::BSTArray_ForEach_lambda_03c43929<ShapeTest03c43929d188259af55dcdd4874c2ea2>(ShapeTest03c43929d188259af55dcdd4874c2ea2& functor)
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
}   // namespace ns_BSTArray_ForEach_lambda_03c43929

// @f4 0x14110b920  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_4cd50639 {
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

// _lambda_4cd50639fe2301a6d7d8390cc2904e8b_: stops at the first flagged shape whose test result differs from its inverted bit (its type has no name in C++).
struct ShapeTest4cd50639fe2301a6d7d8390cc2904e8b {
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

    // BSTArray<GenericShape, BSTSmallArrayHeapAllocator<320>>::ForEach<_lambda_4cd50639fe2301a6d7d8390cc2904e8b_>
    // src: modding community (Buffout 4 PDB)
    template <class Functor>
    BSContainer::ForEachResult BSTArray_ForEach_lambda_4cd50639(Functor& functor);

    uint32_t size;
};

// Calls functor on each shape until it asks to stop.
template <>
BSContainer::ForEachResult BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> >::BSTArray_ForEach_lambda_4cd50639<ShapeTest4cd50639fe2301a6d7d8390cc2904e8b>(ShapeTest4cd50639fe2301a6d7d8390cc2904e8b& functor)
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
}   // namespace ns_BSTArray_ForEach_lambda_4cd50639

// @f4 0x14110b9f0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_CombatNavmeshSearchNode {
extern "C" {
    void BSCRC32_GenerateCRC_2(void* outHash, uint32_t key, int seed);
    bool BSTScatterTableKernel_SetAt_CombatNavmeshSearchNode_NoOpPreviousValueFunctor(void* tbl, void* entries, uint32_t hash, const uint32_t* keyPtr, const void* valPtr, void* outCreated);
    void BSTScatterTableBase_Rehash_CombatNavmeshSearchNode(void* tbl);
}

struct Val {
    uint8_t data[40];
};

struct Entry {
    uint32_t key;
    uint8_t pad_kv[4];
    Val val;
    Entry* next;
};

struct Table {
    uint32_t pad00;
    uint32_t capacity;
    uint64_t pad08[3];
    Entry* entries;

    void InsertOrGrow(const uint32_t& k, const Val& v)
    {
        uint32_t h;
        bool created;
        BSCRC32_GenerateCRC_2(&h, k, 0);
        uint32_t hh = h;
        if (!BSTScatterTableKernel_SetAt_CombatNavmeshSearchNode_NoOpPreviousValueFunctor(this, entries, hh, &k, &v, &created)) {
            do {
                BSTScatterTableBase_Rehash_CombatNavmeshSearchNode(this);
            } while (!BSTScatterTableKernel_SetAt_CombatNavmeshSearchNode_NoOpPreviousValueFunctor(this, entries, hh, &k, &v, &created));
        }
    }
};

struct Outer {
    uint64_t pad0;
    Table tbl;
};

struct DstWrap {
    Outer* inner;
};

struct SrcTable {
    uint32_t pad00;
    uint32_t capacity;
    uint64_t pad08[3];
    Entry* entries;

    // Copies all occupied scatter-table entries into a destination wrapper table.
    // src: PC_PDB_2019 0x14110b9f0
    void ForEachImpl(DstWrap* dst);
};

void SrcTable::ForEachImpl(DstWrap* aFunctor)
{
    Entry* cur = NULL;
    Entry* end = NULL;
    if (entries) {
        cur = entries;
        end = entries + capacity;
        bool go = true;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    Entry* end2 = entries ? entries + capacity : NULL;
    while (cur != end2) {
        aFunctor->inner->tbl.InsertOrGrow(cur->key, cur->val);
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_CombatNavmeshSearchNode

// @f4 0x14110bb80  game/ai/combat/CombatPathBuilder.inl:82
namespace ns_CombatPathBuilderUtilities_GetBuilderType_CombatPathingRequestGeneric_CombatPathingGoalPolicyFindAttackLocation {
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
}   // namespace ns_CombatPathBuilderUtilities_GetBuilderType_CombatPathingRequestGeneric_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x14110bc30  game/ai/combat/CombatPathBuilder.inl:78
namespace ns_CombatPathBuilderUtilities_GetBuilderType_CombatPathingGoalPolicyFindAttackLocation {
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
}   // namespace ns_CombatPathBuilderUtilities_GetBuilderType_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x14110bc80  game/ai/combat/CombatPathBuilder.h:325
namespace ns_CombatNavmeshSearch_GetGoalPolicy_CombatPathingGoalPolicyFindAttackLocation {
// Hashes a string into a 32-bit id (mode 0: case-sensitive).
void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* hash, const char* text, int mode, uint32_t seed);

extern uint32_t CombatPathingGoalPolicyFindAttackLocation_GetClassType_local_static_guard;  // guard bit of the cached type id
extern uint32_t CombatPathingGoalPolicyFindAttackLocation_GetClassType_uiclassType;  // cached type id

class CombatNavmeshSearch
{
public:
    virtual ~CombatNavmeshSearch();
    virtual void GetNodeConnections();
    virtual void IsGoalNode();
    virtual void AddStartNode();
    virtual void AddStartNodes();
    virtual void AddNode();
    virtual void AddGoalNode();
    virtual void Search();
    virtual void ReceiveTypeId(uint32_t id);
};

// Hands the type id of CombatPathingGoalPolicyFindAttackLocation (its name hashed once, then cached) to the sink.
void CombatNavmeshSearch_GetGoalPolicy_CombatPathingGoalPolicyFindAttackLocation(CombatNavmeshSearch* sink)
{
    uint32_t hash;
    if (!(CombatPathingGoalPolicyFindAttackLocation_GetClassType_local_static_guard & 1))
    {
        CombatPathingGoalPolicyFindAttackLocation_GetClassType_local_static_guard |= 1;
        hash = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&hash, "CombatPathingGoalPolicyFindAttackLocation", BSCRC32::FORCE_CASE_NONE, 0);
        CombatPathingGoalPolicyFindAttackLocation_GetClassType_uiclassType = hash;
    }
    sink->ReceiveTypeId(CombatPathingGoalPolicyFindAttackLocation_GetClassType_uiclassType);
}
}   // namespace ns_CombatNavmeshSearch_GetGoalPolicy_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x14110bda0  game/ai/combat/CombatBehaviorStack.h:97
namespace ns_CombatBehaviorStack_GetObjectSize {
struct UnkStruct {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct* BSTSingletonImplicit_QInstance_CombatBehaviorContextFindAttackLocation();

uint32_t CombatBehaviorStack_GetObjectSize()
{
    UnkStruct* ptr = BSTSingletonImplicit_QInstance_CombatBehaviorContextFindAttackLocation();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    val += 4;
    return val;
}
}   // namespace ns_CombatBehaviorStack_GetObjectSize

// @f4 0x14110bdc0  game/ai/combat/CombatBehaviorStack.h:50
namespace ns_CombatBehaviorStackUtilities_GetObjectSize_CombatBehaviorContextFindAttackLocation {
struct UnkStruct {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct* BSTSingletonImplicit_QInstance_CombatBehaviorContextFindAttackLocation();

uint32_t CombatBehaviorStackUtilities_GetObjectSize_CombatBehaviorContextFindAttackLocation()
{
    UnkStruct* ptr = BSTSingletonImplicit_QInstance_CombatBehaviorContextFindAttackLocation();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    val += 4;
    return val;
}
}   // namespace ns_CombatBehaviorStackUtilities_GetObjectSize_CombatBehaviorContextFindAttackLocation

// @f4 0x14110be80  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_CombatNavmeshSearchNode {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void BSTScatterTableBase_KillTable_CombatNavmeshSearchNode(uint8_t* self, void (*aFunctor)(void*, void*), bool abFreeMemory) {
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (table != nullptr) {
        uint32_t i = *reinterpret_cast<const uint32_t*>(self + 4);
        while (i != 0) {
            --i;
            if (*reinterpret_cast<void* const*>(table + 48) != nullptr) {
                aFunctor(table, table + 8);
                *reinterpret_cast<void**>(table + 48) = nullptr;
            }
            table += 56;
        }
        if (abFreeMemory) {
            HeapFree(*reinterpret_cast<void**>(self + 0x20));
            *reinterpret_cast<uint32_t*>(self + 4) = 0;
            *reinterpret_cast<void**>(self + 0x20) = nullptr;
        }
    } else {
        *reinterpret_cast<uint32_t*>(self + 4) = 0;
    }
    uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
    *reinterpret_cast<uint32_t*>(self + 8) = cap;
    *reinterpret_cast<uint32_t*>(self + 0xc) = cap;
}
}   // namespace ns_BSTScatterTableBase_KillTable_CombatNavmeshSearchNode

// @f4 0x14110bf40  game/ai/combat/CombatBlackboard.h:101
namespace ns_CombatBlackboard_Set {
void CombatBlackboard_Set_AITimeStamp(void* a, void* b, float* value);

void FUN_0x(void* a, void* arKey, float (**fn)(void*, void*))
{
    float value = (*fn)(a, arKey);
    CombatBlackboard_Set_AITimeStamp(a, arKey, &value);
}
}   // namespace ns_CombatBlackboard_Set

// @f4 0x14110c160  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_uint_CombatNavmeshSearchNode_BSTScatterTableKernel {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_CombatNavmeshSearchNode_NoOpPreviousValueFunctor(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_CombatNavmeshSearchNode(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_uint_CombatNavmeshSearchNode_BSTScatterTableKernel(Object* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_CombatNavmeshSearchNode_NoOpPreviousValueFunctor(object, object->field_20, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_CombatNavmeshSearchNode(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_CombatNavmeshSearchNode_BSTScatterTableKernel

// @f4 0x14110c1f0  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorFindAttackLocation {
extern char AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_12;
extern char AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatCoveredPath_6;

uint32_t CombatPathT_GetClassType_CombatBehaviorFindAttackLocation();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorFindAttackLocation(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatBehaviorFindAttackLocation();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_12;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatCoveredPath_6;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorFindAttackLocation

// @f4 0x14110c2b0  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorFindAttackLocation {
extern char AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_11;
extern char AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatPath_6;

uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorFindAttackLocation(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_11;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatPath_6;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorFindAttackLocation

// @f4 0x14110c370  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatBehaviorFindAttackLocation {
extern char AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatCoveredPath_6;
extern char AutoRegisterCombatObject_vftable_3;

uint32_t CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatBehaviorFindAttackLocation(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatCoveredPath_6;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_3;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatBehaviorFindAttackLocation

// @f4 0x14110c430  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation {
extern char AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatPath_4;
extern char AutoRegisterCombatObject_vftable_CombatPathT_CombatPath_CombatPathRequestGeneric_2;

uint32_t CombatPathT_GetClassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatPath_4;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPathT_CombatPath_CombatPathRequestGeneric_2;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x14110c4f0  game/ai/combat/combatpathingrequestgeneric.h:98
namespace ns_AutoRegisterCombatPathingRequestGeneric_ctor_CombatPathingGoalPolicyFindAttackLocation {
// Constructor of AutoRegisterCombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,
// CombatPathingSearchPolicyStandard, CombatPathDestinationLocation>. // src: PDB 1.10.155
// Constructs the base subobjects with the request class type, then installs the adapter's
// vftables for the base interfaces. // src: PDB 1.10.155

extern unsigned int CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFindAttackLocation(); // CombatPathingRequestGeneric<FindAttackLocation, Standard>::GetClassType // src: PDB 1.10.155
extern void AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyFindAttackLocation(void* apSmartPtrBase, unsigned int auiClassType);
extern void AutoRegisterPathBuilderFactory_ctor_CombatPathingGoalPolicyFindAttackLocation(void* apFactoryBase, unsigned int auiClassType);
extern void AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyFindAttackLocation(void* apRequestPath);

extern const void* AutoRegisterCombatPathingRequestGeneric_vftable_27[]; // vftable{for AutoRegisterSmartPtrDerivedPathingType}
extern const void* AutoRegisterCombatPathingRequestGeneric_vftable_28[]; // vftable{for AutoRegisterPathBuilderFactory}
extern const void* AutoRegisterCombatPathingRequestGeneric_vftable_29[]; // vftable for AutoRegisterCombatObject<CombatPathT<CombatPath, ...>>
extern const void* AutoRegisterCombatPathingRequestGeneric_vftable_30[]; // vftable for AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, ...>>
extern const void* AutoRegisterCombatPathingRequestGeneric_vftable_31[]; // vftable for AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, ...>>
extern const void* AutoRegisterCombatPathingRequestGeneric_vftable_32[]; // vftable for AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, ...>>

// Layout of the registration object: one vftable slot per base interface, // src: PDB 1.10.155
// then the path subobject holding one creator vftable per combat path type.
struct AutoRegisterCombatPathingRequest {
    void* pvftableSmartPtr;          // +0x00  IBSTCreator<BSPathingRequest>
    void* pvftableFactory;           // +0x08  IPathBuilderFactoryBase
    void* pvftablePath;              // +0x10  creator for CombatPathT<CombatPath, ...>
    void* pvftableCoveredPath;       // +0x18  creator for CombatPathT<CombatCoveredPath, ...>
    void* pvftableSharedPath;        // +0x20  creator for CombatPathT<CombatSharedPathT<CombatPath>, ...>
    void* pvftableSharedCoveredPath; // +0x28  creator for CombatPathT<CombatSharedPathT<CombatCoveredPath>, ...>
};

AutoRegisterCombatPathingRequest* AutoRegisterCombatPathingRequestGeneric_ctor_CombatPathingGoalPolicyFindAttackLocation(AutoRegisterCombatPathingRequest* apThis) {
    unsigned int uiClassType = CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFindAttackLocation();
    AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyFindAttackLocation(apThis, uiClassType);
    AutoRegisterPathBuilderFactory_ctor_CombatPathingGoalPolicyFindAttackLocation(&apThis->pvftableFactory, CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFindAttackLocation());
    AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyFindAttackLocation(&apThis->pvftablePath);

    apThis->pvftableSmartPtr = AutoRegisterCombatPathingRequestGeneric_vftable_27;
    apThis->pvftableFactory = AutoRegisterCombatPathingRequestGeneric_vftable_28;
    apThis->pvftablePath = AutoRegisterCombatPathingRequestGeneric_vftable_29;
    apThis->pvftableCoveredPath = AutoRegisterCombatPathingRequestGeneric_vftable_30;
    apThis->pvftableSharedPath = AutoRegisterCombatPathingRequestGeneric_vftable_31;
    apThis->pvftableSharedCoveredPath = AutoRegisterCombatPathingRequestGeneric_vftable_32;
    return apThis;
}
}   // namespace ns_AutoRegisterCombatPathingRequestGeneric_ctor_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x14110c580
namespace ns_AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyFindAttackLocation {
extern void AutoRegisterCombatObject_ctor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation(void* p);
extern void AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatBehaviorFindAttackLocation(void* p);
extern void AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorFindAttackLocation(void* p);
extern void AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorFindAttackLocation(void* p);
extern const void* const AutoRegisterCombatPathingRequestGenericPath_vftable_21[];
extern const void* const AutoRegisterCombatPathingRequestGenericPath_vftable_22[];
extern const void* const AutoRegisterCombatPathingRequestGenericPath_vftable_23[];
extern const void* const AutoRegisterCombatPathingRequestGenericPath_vftable_24[];

struct AutoRegisterFindAttackLocationGenericPath {
    const void* const* vtable0;
    const void* const* vtable1;
    const void* const* vtable2;
    const void* const* vtable3;
};

// src: RTTI (vtable of AutoRegisterCombatPathingRequestGenericPath<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard, CombatPathDestinationLocation>; constructor)
AutoRegisterFindAttackLocationGenericPath* AutoRegisterFindAttackLocationGenericPath_Construct(AutoRegisterFindAttackLocationGenericPath* obj)
{
    AutoRegisterCombatObject_ctor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation(obj);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatBehaviorFindAttackLocation(&obj->vtable1);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorFindAttackLocation(&obj->vtable2);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorFindAttackLocation(&obj->vtable3);
    obj->vtable0 = AutoRegisterCombatPathingRequestGenericPath_vftable_21;
    obj->vtable1 = AutoRegisterCombatPathingRequestGenericPath_vftable_22;
    obj->vtable2 = AutoRegisterCombatPathingRequestGenericPath_vftable_23;
    obj->vtable3 = AutoRegisterCombatPathingRequestGenericPath_vftable_24;
    return obj;
}
}   // namespace ns_AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x14110c600  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorFindAttackLocation {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationLocation;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyFindAttackLocation;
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
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, CombatObjectBase > {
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
class AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorFindAttackLocation

// @f4 0x14110c650  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorFindAttackLocation {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationLocation;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyFindAttackLocation;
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
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, CombatObjectBase > {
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
class AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorFindAttackLocation

// @f4 0x14110c6a0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatCoveredPath_CombatBehaviorFindAttackLocation {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationLocation;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyFindAttackLocation;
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
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, CombatObjectBase > {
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
class AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatCoveredPath_CombatBehaviorFindAttackLocation

// @f4 0x14110c6f0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationLocation;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyFindAttackLocation;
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
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, CombatObjectBase > {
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
class AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x14110c740  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatPathingRequestGeneric_CombatPathingGoalPolicyFindAttackLocation {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class CombatPathingGoalPolicyFindAttackLocation;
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
class AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > : public BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, BSPathingRequest > {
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
class AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathingRequestGeneric_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x14110c790  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatBehaviorFindAttackLocation {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationLocation;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyFindAttackLocation;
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
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatBehaviorFindAttackLocation

// @f4 0x14110c7e0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorFindAttackLocation {
// vftable (src: RTTI): the AutoRegisterFactory.
extern const void* const AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_11[];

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

    LocalAutoRegisterFactory* AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT(const Key& key);
};

// src: RTTI - AutoRegisterFactory constructor: register this factory under `key`.
LocalAutoRegisterFactory* LocalAutoRegisterFactory::AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT(const Key& aIdentifier)
{
    vftable = AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_11;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(BSTSingletonImplicit_QInstance_CombatObjectBase()->factories, aIdentifier, self);
    return this;
}
}   // namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorFindAttackLocation

// @f4 0x14110c830  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatBehaviorFindAttackLocation {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationLocation;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyFindAttackLocation;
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
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatBehaviorFindAttackLocation

// @f4 0x14110c880  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatPath_CombatBehaviorFindAttackLocation {
struct CombatPathCreator
{
    const void* dispatch;
};

struct FactoryMap;
struct FactoryManager
{
    const void* dispatch;

    FactoryMap* GetFactories()
    {
        return reinterpret_cast<FactoryMap*>(this + 1);
    }
};

extern const void* const AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatPath_4[];
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(FactoryMap* factories, const uint32_t& key, CombatPathCreator* const& creator);

CombatPathCreator* AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatPath(CombatPathCreator* creator, const uint32_t& aIdentifier)
{
    creator->dispatch = AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatPath_4;
    CombatPathCreator* registered = creator;
    BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(BSTSingletonImplicit_QInstance_CombatObjectBase()->GetFactories(), aIdentifier, registered);
    return creator;
}
}   // namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatPath_CombatBehaviorFindAttackLocation

// @f4 0x14110c8d0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatPathingRequestGeneric_CombatPathingGoalPolicyFindAttackLocation {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class CombatPathingGoalPolicyFindAttackLocation;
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
AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<BSPathingRequest>* creator = this;
    BSTSingletonImplicit_QInstance_BSPathingRequest()->creators.BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatPathingRequestGeneric_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x14110c920  bspathfinding/BSPathfind.h:553
template <class T0, class T1>
class CombatPathingRequestGeneric;

char* BSTSingletonImplicit_QInstance_IPathBuilderFactoryBase();
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);
bool BSTScatterTableKernel_SetAt_QuestPathingRequest_2(char* registry, void* entries, unsigned int hash, unsigned int* key, void** factory, bool* inserted);
void BSTScatterTableBase_Rehash_IPathBuilderFactoryBase(char* registry);

// src: RTTI (AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathingRequestBuilder>)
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

template AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathingRequestBuilder>::AutoRegisterPathBuilderFactory(unsigned int);

// @f4 0x14110c9e0  bspathfinding/bstpathingfactory.h:127
namespace ns_AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyFindAttackLocation {
extern const uint8_t AutoRegisterFactory_vftable_CombatPathingRequestGeneric_CombatPathingGoalPolicyFindAttackLocation;
extern const uint8_t AutoRegisterSmartPtrDerivedPathingType_vftable_CombatPathingGoalPolicyFindAttackLocation;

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
Factory* AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyFindAttackLocation(Factory* factory, uint32_t aiIdentifier)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = aiIdentifier;
    factory->vtable = &AutoRegisterFactory_vftable_CombatPathingRequestGeneric_CombatPathingGoalPolicyFindAttackLocation;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_BSPathingRequest()->manager;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_QuestPathingRequest(manager, manager->registry, bucket, &aiIdentifier, &owner, &inserted)) {
        BSTScatterTableBase_Rehash_BSPathingRequest_64(manager);
    }
    factory->vtable = &AutoRegisterSmartPtrDerivedPathingType_vftable_CombatPathingGoalPolicyFindAttackLocation;
    return factory;
}
}   // namespace ns_AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x14110caa0  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_BSTTuple_BGSWorldLocation_float_ctor {
void BSTArrayBase_ctor(void* child);

InitializedOwner* BSScrapArray_BSTTuple_BGSWorldLocation_float_ctor(InitializedOwner* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace ns_BSScrapArray_BSTTuple_BGSWorldLocation_float_ctor

// @f4 0x14110cad0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTTuple_BGSWorldLocation_float_BSScrapArrayAllocator_ctor {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* BSTArrayBase_ctor(BSTArrayBase* base);

PointerListB* BSTArray_BSTTuple_BGSWorldLocation_float_BSScrapArrayAllocator_ctor(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTTuple_BGSWorldLocation_float_BSScrapArrayAllocator_ctor

// @f4 0x14110cb00  bscore/BSTScatterTable.h:1679
namespace ns_BSTDefaultScatterTable_unsigned_int_CombatNavmeshSearchNode_ctor {
void BSTScatterTableBase_ctor_CombatNavmeshSearchNode(void* apThis);

void* BSTDefaultScatterTable_unsigned_int_CombatNavmeshSearchNode_ctor(void* apThis)
{
	BSTScatterTableBase_ctor_CombatNavmeshSearchNode(apThis);
	return apThis;
}
}   // namespace ns_BSTDefaultScatterTable_unsigned_int_CombatNavmeshSearchNode_ctor

// @f4 0x14110cb90  bscore/bsthashmap.h:457
namespace ns_BSTHashMap_ctor_CombatNavmeshSearchNode {
struct Object {
    uint8_t unknown000[8];
    uint8_t unknown008;
};

struct SourceDetail {
    uint8_t unknown000[4];
    int32_t unknown004;
    int32_t unknown008;
};

struct Source {
    uint8_t unknown000[8];
    SourceDetail unknown008;
};

struct Context {
    Object* object;
};

void BSTScatterTableBase_ctor_CombatNavmeshSearchNode(void* detail, int32_t amount);
void BSTScatterTableBase_ForEachImpl_CombatNavmeshSearchNode(void* detail, Context* context);

Object* BSTHashMap_ctor_CombatNavmeshSearchNode(Object* object, Source* aRhs)
{
    SourceDetail* detail = &aRhs->unknown008;
    BSTScatterTableBase_ctor_CombatNavmeshSearchNode(&object->unknown008, detail->unknown004 - detail->unknown008);
    Context context;
    context.object = object;
    BSTScatterTableBase_ForEachImpl_CombatNavmeshSearchNode(detail, &context);
    return object;
}
}   // namespace ns_BSTHashMap_ctor_CombatNavmeshSearchNode

// @f4 0x14110cbf0  bscore/bsthashmap.inl:16
namespace ns_BSTHashMapBase_ctor_CombatNavmeshSearchNode_BSTDefaultScatterTable {
struct Object {
    uint8_t unknown000[8];
    uint8_t unknown008;
};

struct SourceDetail {
    uint8_t unknown000[4];
    int32_t unknown004;
    int32_t unknown008;
};

struct Source {
    uint8_t unknown000[8];
    SourceDetail unknown008;
};

struct Context {
    Object* object;
};

void BSTScatterTableBase_ctor_CombatNavmeshSearchNode(void* detail, int32_t amount);
void BSTScatterTableBase_ForEachImpl_CombatNavmeshSearchNode(void* detail, Context* context);

Object* BSTHashMapBase_ctor_CombatNavmeshSearchNode_BSTDefaultScatterTable(Object* object, Source* aRhs)
{
    SourceDetail* detail = &aRhs->unknown008;
    BSTScatterTableBase_ctor_CombatNavmeshSearchNode(&object->unknown008, detail->unknown004 - detail->unknown008);
    Context context;
    context.object = object;
    BSTScatterTableBase_ForEachImpl_CombatNavmeshSearchNode(detail, &context);
    return object;
}
}   // namespace ns_BSTHashMapBase_ctor_CombatNavmeshSearchNode_BSTDefaultScatterTable

// @f4 0x14110cc50  bscore/BSTScatterTable.h:1593
namespace ns_BSTScatterTable_ctor_CombatNavmeshSearchNode {
void BSTScatterTableBase_ctor_CombatNavmeshSearchNode(void* apThis);

void* BSTScatterTable_ctor_CombatNavmeshSearchNode(void* apThis)
{
	BSTScatterTableBase_ctor_CombatNavmeshSearchNode(apThis);
	return apThis;
}
}   // namespace ns_BSTScatterTable_ctor_CombatNavmeshSearchNode

// @f4 0x14110cc90  bscore/BSTScatterTable.h:1012
namespace ns_BSTScatterTableBase_ctor_CombatNavmeshSearchNode {

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};


extern uint32_t BSTScatterTableKernel_deadbeef_CombatNavmeshSearchNode;
extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(char* apBuffer, uint32_t* apInitFence);
extern void* MemoryManager_Allocate(void* apManager, size_t auiSize, uint32_t auiAlignment, bool abAligned);

inline void* AllocateMemory(size_t auiSize)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, auiSize, 0, false);
}

template <class Entry>
struct BSTScatterTableHeapAllocator
{
    uint8_t ucPad;

    Entry* Allocate(uint32_t auiSize)
    {
        return static_cast<Entry*>(AllocateMemory(static_cast<size_t>(auiSize) * sizeof(Entry)));
    }
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, uint32_t MinSize>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value mapped_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef Allocator allocator_type;
};

template <class Traits>
class BSTScatterTableKernel
{
public:
    typedef typename Traits::entry_type entry_type;

    static uint32_t NextPowerOfTwo(uint32_t auiSize)
    {
        if (auiSize)
        {
            uint32_t uiPower = 1;
            uint32_t uiShift = 31;
            while (uiPower < auiSize && uiShift--)
            {
                uiPower <<= 1;
            }
            return uiPower;
        }
        return 0;
    }

    BSTScatterTableKernel(uint32_t auiSize)
    {
        uint32_t uiCap = NextPowerOfTwo(auiSize);
        uiSize = uiCap;
        uiFreeCount = uiCap;
        uiFreeOffset = uiCap;
        pSentinel = reinterpret_cast<entry_type*>(&BSTScatterTableKernel_deadbeef_CombatNavmeshSearchNode);
    }

    uint32_t uiPad00;
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiFreeOffset;
    entry_type* pSentinel;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    typedef typename Traits::entry_type entry_type;

protected:
    BSTScatterTableBase(uint32_t auiSize);

    entry_type* pTable;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* p;
};


typedef BSTScatterTableTraits<
    unsigned int,
    CombatNavmeshSearchNode,
    BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned int>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatNavmeshSearchNode, BSTScatterTableDefaultKVStorage> >,
    8>
    CombatNavmeshTableTraits;

// src: PC_PDB_2019 0x14110cc90
template <>
BSTScatterTableBase<CombatNavmeshTableTraits>::BSTScatterTableBase(unsigned int auiSize)
    : BSTScatterTableKernel<CombatNavmeshTableTraits>(auiSize),
      pTable(auiSize ? Allocate(uiSize) : 0)
{
    if (auiSize && pTable)
    {
        uint32_t uiCount = uiSize;
        entry_type* pEntry = pTable;
        while (uiCount--)
        {
            pEntry->pNext = 0;
            ++pEntry;
        }
    }
}
}   // namespace ns_BSTScatterTableBase_ctor_CombatNavmeshSearchNode

// @f4 0x14110cf20
namespace ns_CombatBehaviorContext_CombatBehaviorContextFindAttackLocation_ctor {
void CombatStaticBlackboard_ctor_CombatBehaviorContextFindAttackLocation(void* apThis);

void* CombatBehaviorContext_CombatBehaviorContextFindAttackLocation_ctor(void* apThis)
{
	CombatStaticBlackboard_ctor_CombatBehaviorContextFindAttackLocation(apThis);
	return apThis;
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextFindAttackLocation_ctor

// @f4 0x14110cf40
namespace ns_CombatBehaviorStaticBlackboard_ctor_CombatBehaviorContextFindAttackLocation {
void CombatStaticBlackboard_ctor_CombatBehaviorContextFindAttackLocation(void* apThis);

void* CombatBehaviorStaticBlackboard_ctor_CombatBehaviorContextFindAttackLocation(void* apThis)
{
	CombatStaticBlackboard_ctor_CombatBehaviorContextFindAttackLocation(apThis);
	return apThis;
}
}   // namespace ns_CombatBehaviorStaticBlackboard_ctor_CombatBehaviorContextFindAttackLocation

// @f4 0x14110cf60
namespace ns_CombatBehaviorTreeCreateContextNode_ctor_CombatBehaviorContextFindAttackLocation {
// Base constructor of the object.
void CombatBehaviorTreeNode_ctor(ConstructedObject* object);

extern const char CombatBehaviorTreeCreateContextNode_vftable_CombatBehaviorContextFindAttackLocation;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* CombatBehaviorTreeCreateContextNode_ctor_CombatBehaviorContextFindAttackLocation(ConstructedObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &CombatBehaviorTreeCreateContextNode_vftable_CombatBehaviorContextFindAttackLocation;
    return object;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_ctor_CombatBehaviorContextFindAttackLocation

// @f4 0x14110cf90  game/ai/combat/CombatBehaviorTreeNode.h:122
namespace ns_CombatBehaviorTreeNodeObject2_ctor_CombatBehaviorSetBlackboardData {
extern "C" void CombatBehaviorTreeNode_ctor(void* self);
extern "C" void* CombatBehaviorTreeNodeObject2_vftable_CombatBehaviorSetBlackboardData;

struct CombatBehaviorTreeNodeObject2_ctor_CombatBehaviorSetBlackboardData_Struct
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

extern "C" CombatBehaviorTreeNodeObject2_ctor_CombatBehaviorSetBlackboardData_Struct* CombatBehaviorTreeNodeObject2_ctor_CombatBehaviorSetBlackboardData(CombatBehaviorTreeNodeObject2_ctor_CombatBehaviorSetBlackboardData_Struct* self, uint64_t* arData1, uint64_t* arData2)
{
    CombatBehaviorTreeNode_ctor(self);
    self->vtable = &CombatBehaviorTreeNodeObject2_vftable_CombatBehaviorSetBlackboardData;
    self->unk28 = *arData1;
    self->unk30 = *arData2;
    return self;
}
}   // namespace ns_CombatBehaviorTreeNodeObject2_ctor_CombatBehaviorSetBlackboardData

// @f4 0x14110cfe0
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorFindAllyAttackLocation_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObject_vftable_CombatBehaviorFindAllyAttackLocation[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObject_CombatBehaviorFindAllyAttackLocation_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObject_CombatBehaviorFindAllyAttackLocation_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObject_vftable_CombatBehaviorFindAllyAttackLocation;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorFindAllyAttackLocation_ctor

// @f4 0x14110d010
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorFindAttackLocation_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObject_CombatBehaviorFindAttackLocation_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObject_CombatBehaviorFindAttackLocation_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObject_CombatBehaviorFindAttackLocation_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObject_CombatBehaviorFindAttackLocation_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorFindAttackLocation_ctor

// @f4 0x14110d040
namespace ns_CombatBehaviorTreeNodeObject_ctor_CombatBehaviorFindHoldPositionAttackLocation {
extern const char CombatBehaviorTreeNodeObject_vftable_CombatBehaviorFindHoldPositionAttackLocation[];
void CombatBehaviorTreeNode_ctor(DispatchObject* self);

DispatchObject* CombatBehaviorTreeNodeObject_ctor_CombatBehaviorFindHoldPositionAttackLocation(DispatchObject* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = CombatBehaviorTreeNodeObject_vftable_CombatBehaviorFindHoldPositionAttackLocation;
    return self;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_ctor_CombatBehaviorFindHoldPositionAttackLocation

// @f4 0x14110d070
namespace ns_CombatBehaviorTreeNodeObject_ctor_CombatBehaviorFindLateralAttackLocation {
extern const char CombatBehaviorTreeNodeObject_vftable_CombatBehaviorFindLateralAttackLocation[];
void CombatBehaviorTreeNode_ctor(DispatchObject* self);

DispatchObject* CombatBehaviorTreeNodeObject_ctor_CombatBehaviorFindLateralAttackLocation(DispatchObject* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = CombatBehaviorTreeNodeObject_vftable_CombatBehaviorFindLateralAttackLocation;
    return self;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_ctor_CombatBehaviorFindLateralAttackLocation

// @f4 0x14110d0a0
namespace ns_CombatBehaviorTreeNodeObjectBase_ctor_CombatBehaviorFindAllyAttackLocation {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObjectBase_vftable_CombatBehaviorFindAllyAttackLocation[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_ctor_CombatBehaviorFindAllyAttackLocation();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_ctor_CombatBehaviorFindAllyAttackLocation()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObjectBase_vftable_CombatBehaviorFindAllyAttackLocation;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_ctor_CombatBehaviorFindAllyAttackLocation

// @f4 0x14110d0d0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindAttackLocation_ctor {
extern const char CombatBehaviorTreeNodeObjectBase_vftable_CombatBehaviorFindAttackLocation[];
void CombatBehaviorTreeNode_ctor(DispatchObject* self);

DispatchObject* CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindAttackLocation_ctor(DispatchObject* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = CombatBehaviorTreeNodeObjectBase_vftable_CombatBehaviorFindAttackLocation;
    return self;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindAttackLocation_ctor

// @f4 0x14110d100
namespace ns_CombatBehaviorTreeNodeObjectBase_ctor_CombatBehaviorFindHoldPositionAttackLocation {
extern const char CombatBehaviorTreeNodeObjectBase_vftable_CombatBehaviorFindHoldPositionAttackLocation[];
void CombatBehaviorTreeNode_ctor(DispatchObject* self);

DispatchObject* CombatBehaviorTreeNodeObjectBase_ctor_CombatBehaviorFindHoldPositionAttackLocation(DispatchObject* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = CombatBehaviorTreeNodeObjectBase_vftable_CombatBehaviorFindHoldPositionAttackLocation;
    return self;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_ctor_CombatBehaviorFindHoldPositionAttackLocation

// @f4 0x14110d130
namespace ns_CombatBehaviorTreeNodeObjectBase_ctor_CombatBehaviorFindLateralAttackLocation {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObjectBase_vftable_CombatBehaviorFindLateralAttackLocation[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_ctor_CombatBehaviorFindLateralAttackLocation();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_ctor_CombatBehaviorFindLateralAttackLocation()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObjectBase_vftable_CombatBehaviorFindLateralAttackLocation;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_ctor_CombatBehaviorFindLateralAttackLocation

// @f4 0x14110d160
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSetBlackboardData_ctor {
extern const char CombatBehaviorTreeNodeObjectBase_CombatBehaviorSetBlackboardData_vftable[];
void CombatBehaviorTreeNode_ctor(DispatchObject* self);

DispatchObject* CombatBehaviorTreeNodeObjectBase_CombatBehaviorSetBlackboardData_ctor(DispatchObject* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = CombatBehaviorTreeNodeObjectBase_CombatBehaviorSetBlackboardData_vftable;
    return self;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSetBlackboardData_ctor

// @f4 0x14110d3d0  game/ai/combat/CombatTunnelPath.inl:96
namespace ns_CombatNavmeshSearchTunnel_ctor_CombatPathingGoalPolicyFindAttackLocation {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatNavmeshSearchTunnel_vftable_CombatPathingGoalPolicyFindAttackLocation[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatNavmeshSearchTunnel_ctor_CombatPathingGoalPolicyFindAttackLocation();
};
// Base class constructor.
void CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyFindAttackLocation_CombatPathingSearchPolicyTunnel(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatNavmeshSearchTunnel_ctor_CombatPathingGoalPolicyFindAttackLocation()
{
    CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyFindAttackLocation_CombatPathingSearchPolicyTunnel(this);
    vftable = CombatNavmeshSearchTunnel_vftable_CombatPathingGoalPolicyFindAttackLocation;
    return this;
}
}   // namespace ns_CombatNavmeshSearchTunnel_ctor_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x14110d400  game/ai/combat/CombatPathBuilder.h:175
namespace ns_CombatPathBuilderT_ctor_CombatPathingGoalPolicyFindAttackLocation {
extern const char CombatPathBuilderT_vftable_CombatPathingGoalPolicyFindAttackLocation[];
void CombatPathBuilderOpen_ctor(DispatchObject* self);

DispatchObject* CombatPathBuilderT_ctor_CombatPathingGoalPolicyFindAttackLocation(DispatchObject* self)
{
    CombatPathBuilderOpen_ctor(self);
    self->dispatch = CombatPathBuilderT_vftable_CombatPathingGoalPolicyFindAttackLocation;
    return self;
}
}   // namespace ns_CombatPathBuilderT_ctor_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x14110d460
namespace ns_CombatPathRequestGeneric_ctor_CombatBehaviorFindAttackLocation {
struct SharedRef_140 {
    void* ptr;
    uint32_t refCount;
};

struct ManagedBlock_110d460 {
    void* unk00;
    void* unk08;
    uint8_t unk10[0x90 - 0x10];
    void* unk90;
    uint8_t unk98[0xa0 - 0x98];
    uint64_t field_a0;
    uint64_t field_a8;
    uint64_t field_b0;
};

void CombatPathingGoalPolicyFindAttackLocation_ctor(void* dst, void* src);

ManagedBlock_110d460* CombatPathRequestGeneric_ctor_CombatBehaviorFindAttackLocation(ManagedBlock_110d460* dst, ManagedBlock_110d460* src)
{
    dst->unk00 = src->unk00;
    if (src->unk00 != 0)
        _InterlockedIncrement((long*)((char*)src->unk00 + 8));
    CombatPathingGoalPolicyFindAttackLocation_ctor(&dst->unk08, &src->unk08);
    dst->field_a0 = src->field_a0;
    dst->field_a8 = src->field_a8;
    dst->field_b0 = src->field_b0;
    return dst;
}
}   // namespace ns_CombatPathRequestGeneric_ctor_CombatBehaviorFindAttackLocation

// @f4 0x14110d4d0  game/ai/combat/CombatPath.h:476
namespace ns_CombatPathRequestGeneric_ctor_CombatBehaviorFindAttackLocation_2 {
struct CombatPathingSearchPolicyStandard
{
    uint64_t a;
    uint64_t b;
    uint64_t c;
};

struct Inner;

struct Object
{
    void* head;                 // 0x00
    char inner[0x98];           // 0x08
    uint64_t a;                 // 0xa0
    uint64_t b;                 // 0xa8
    uint64_t c;                 // 0xb0
};

void CombatPathingGoalPolicyFindAttackLocation_ctor(void* inner, void* arg) throw();

Object* CombatPathRequestGeneric_ctor_CombatBehaviorFindAttackLocation_2(Object* self, void* arGoalPolicy, const CombatPathingSearchPolicyStandard* arSearchPolicy)
{
    self->head = 0;
    CombatPathingGoalPolicyFindAttackLocation_ctor(self->inner, arGoalPolicy);
    self->a = arSearchPolicy->a;
    self->b = arSearchPolicy->b;
    self->c = arSearchPolicy->c;
    return self;
}
}   // namespace ns_CombatPathRequestGeneric_ctor_CombatBehaviorFindAttackLocation_2

// @f4 0x14110d520  game/ai/combat/CombatPath.h:475
namespace ns_CombatPathRequestGeneric_ctor_CombatBehaviorFindAttackLocation_3 {
struct NiPoint3
{
    float x;
    float y;
    float z;

    void CopyFrom(const NiPoint3& source)
    {
        x = source.x;
        y = source.y;
        z = source.z;
    }
};

struct QueryCompletion
{
    void* filter;
    void* callback;
    void* callbackContext;
    uint32_t flags;
    bool enabled;

    void Reset()
    {
        callback = 0;
        callbackContext = 0;
        flags = 0x10000;
        enabled = false;
    }
};

struct QueryContext
{
    void* owner;
    void* target;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    void* source;
    void* firstResult;
    void* lastResult;
    void* activeResult;
    void* resultStorage;
    NiPoint3 origin;
    NiPoint3 destination;
    uint32_t field70;
    uint32_t field74;
    uint32_t field78;
    NiPoint3 offset;
    const void* defaults;
    uint64_t field90;
    QueryCompletion completion;
};

extern const char BSTScatterTableKernel_deadbeef_CombatNavmeshSearchNode[];
extern NiPoint3 NiPoint3_ZERO;

QueryContext* CombatPathRequestGeneric_ctor_CombatBehaviorFindAttackLocation_3(QueryContext* query)
{
    query->firstResult = 0;
    query->lastResult = 0;
    query->owner = 0;
    query->target = 0;
    query->source = 0;
    query->activeResult = 0;
    query->resultStorage = 0;

    query->origin.CopyFrom(NiPoint3_ZERO);
    query->destination.CopyFrom(NiPoint3_ZERO);

    query->defaults = BSTScatterTableKernel_deadbeef_CombatNavmeshSearchNode;
    query->offset.x = 0.0f;
    query->offset.y = 0.0f;
    query->offset.z = 0.0f;
    query->completion.filter = 0;
    query->completion.Reset();
    return query;
}
}   // namespace ns_CombatPathRequestGeneric_ctor_CombatBehaviorFindAttackLocation_3

// @f4 0x14110d5d0  game/ai/combat/CombatPath.h:256
namespace ns_CombatPathT_ctor_CombatBehaviorFindAttackLocation {
void CombatPath_ctor(void* path, void* a, void* b) throw();
void CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatPathRequestFlight_ctor(void* request) throw();
void CombatPathingGoalPolicySearch_ctor(void* data, const void* other) throw();
void CombatPathingGoalPolicyFindAttackLocation_ctor(void* data, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorMisc(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorSearch(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorChargingMovement(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorCloseMovement(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement_3(void* request, const void* other) throw();
void CombatPathingGoalPolicyFollow_ctor_CombatPathUtilities(void* data, const void* other) throw();
void BSTArray_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(void* data, const void* other) throw();
void BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(void* destination, const void* other) throw();
void CombatPathDestinationRefs_ctor_CombatPathUtilities(void* destination, const void* other) throw();
void CombatPathDestinationFollowActor_ctor_CombatPathUtilities(void* destination, const void* other) throw();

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

// src: RTTI (CombatPathingGoalPolicySearch)
class CombatPathingGoalPolicySearch {
public:
    CombatPathSearchGoalData search;
};

// Attack-location goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathAttackGoalData {
    CombatPathAttackGoalData(const CombatPathAttackGoalData& other) { CombatPathingGoalPolicyFindAttackLocation_ctor(this, &other); }
    void* data[19];
};

// src: RTTI (CombatPathingGoalPolicyFindAttackLocation)
class CombatPathingGoalPolicyFindAttackLocation {
public:
    CombatPathAttackGoalData attack;
};

// Follow goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathFollowGoalData {
    CombatPathFollowGoalData(const CombatPathFollowGoalData& other) { CombatPathingGoalPolicyFollow_ctor_CombatPathUtilities(this, &other); }
    void* data[13];
};

// src: RTTI (CombatPathingGoalPolicyFollow)
class CombatPathingGoalPolicyFollow {
public:
    CombatPathFollowGoalData follow;
};

// src: RTTI (goal policies whose request copy is not inlined)
class CombatPathingSearchPolicyCharge;
class CombatPathingSearchPolicyDistract;
class CombatPathingSearchPolicyFlank;

// src: RTTI (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric {
public:
    CombatPathSmartPointer request;
    Goal goal;
    Search search;
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, ...>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard> {
public:
    void* data[12];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorMisc(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, ...>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard> {
public:
    void* data[12];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorSearch(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorChargingMovement(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorCloseMovement(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement_3(this, &other); }
};

// Goal list of a weighted multi-goal request, copied by its own copy constructor.  src: reasoned
struct CombatPathGoalList {
    CombatPathGoalList(const CombatPathGoalList& other) { BSTArray_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(this, &other); }
    void* data[3];
};

// src: RTTI (CombatPathRequestWeightedMultiGoal)
class CombatPathRequestWeightedMultiGoal {
public:
    CombatPathSmartPointer request;
    CombatPathGoalList goals;
};

// src: RTTI (CombatPathDestinationLocations): copied by its copy constructor
class CombatPathDestinationLocations {
public:
    void* data[3];
    CombatPathDestinationLocations(const CombatPathDestinationLocations& other) { BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(this, &other); }
};

// src: RTTI (CombatPathDestinationRefs): copied by its copy constructor (which sets the vtable itself)
class __declspec(novtable) CombatPathDestinationRefs {
public:
    virtual ~CombatPathDestinationRefs();
    void* data[9];
    CombatPathDestinationRefs(const CombatPathDestinationRefs& other) { CombatPathDestinationRefs_ctor_CombatPathUtilities(this, &other); }
};

// src: RTTI (CombatPathDestinationFollowActor): copied by its copy constructor (which sets the vtable itself)
class __declspec(novtable) CombatPathDestinationFollowActor {
public:
    virtual ~CombatPathDestinationFollowActor();
    void* data[8];
    CombatPathDestinationFollowActor(const CombatPathDestinationFollowActor& other) { CombatPathDestinationFollowActor_ctor_CombatPathUtilities(this, &other); }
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
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::CombatPathT(void*, const CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>*, const CombatPathDestinationLocation*, void*);
}   // namespace ns_CombatPathT_ctor_CombatBehaviorFindAttackLocation

// @f4 0x14110d690  game/ai/combat/CombatPath.h:252
namespace ns_CombatPathT_ctor_CombatBehaviorFindAttackLocation_2 {
// vftable of CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>.  src: RTTI
extern const void* const CombatPathT_vftable_17[];

struct Point {
    float x, y, z;
};
extern Point NiPoint3_ZERO;  // NiPoint3::ZERO
extern float CombatPath_DEFAULT_RADIUS;           // default search radius

// CombatPathDestinationLocation: the location, a reference, and the acceptance radius.
struct Destination {
    void Init()
    {
        location.x = NiPoint3_ZERO.x;
        location.y = NiPoint3_ZERO.y;
        location.z = NiPoint3_ZERO.z;
        reference = NULL;
        radius = CombatPath_DEFAULT_RADIUS;
    }

    Point location;  // 00
    char pad0c[4];
    void* reference;          // 10
    float radius;             // 18
};

struct CombatPath {
    const void* const* vftable;    // 000
    char pad008[0xc8];
    char request[0xb8];            // 0d0
    Destination target;   // 188

    CombatPath* CombatPathT_ctor_CombatBehaviorFindAttackLocation_2();
};
// CombatSharedPathT<CombatCoveredPath> constructor.
void CombatSharedPathT_CombatCoveredPath_ctor_CombatBehaviorChargingMovement(CombatPath* path);
// CombatPathRequestGeneric<...FindAttackLocation...> constructor.
void CombatPathRequestGeneric_ctor_CombatBehaviorFindAttackLocation_3(void* request);

// src: RTTI - CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<...FindAttackLocation...>, CombatPathDestinationLocation> constructor.
CombatPath* CombatPath::CombatPathT_ctor_CombatBehaviorFindAttackLocation_2()
{
    CombatSharedPathT_CombatCoveredPath_ctor_CombatBehaviorChargingMovement(this);
    CombatPathRequestGeneric_ctor_CombatBehaviorFindAttackLocation_3(request);
    target.Init();
    vftable = CombatPathT_vftable_17;
    return this;
}
}   // namespace ns_CombatPathT_ctor_CombatBehaviorFindAttackLocation_2

// @f4 0x14110d710  game/ai/combat/CombatPath.h:256
namespace ns_CombatPathT_ctor_CombatBehaviorFindAttackLocation_3 {
void CombatPath_ctor(void* path, void* a, void* b) throw();
void CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatPathRequestFlight_ctor(void* request) throw();
void CombatPathingGoalPolicySearch_ctor(void* data, const void* other) throw();
void CombatPathingGoalPolicyFindAttackLocation_ctor(void* data, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorMisc(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorSearch(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorChargingMovement(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorCloseMovement(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement_3(void* request, const void* other) throw();
void CombatPathingGoalPolicyFollow_ctor_CombatPathUtilities(void* data, const void* other) throw();
void BSTArray_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(void* data, const void* other) throw();
void BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(void* destination, const void* other) throw();
void CombatPathDestinationRefs_ctor_CombatPathUtilities(void* destination, const void* other) throw();
void CombatPathDestinationFollowActor_ctor_CombatPathUtilities(void* destination, const void* other) throw();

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

// src: RTTI (CombatPathingGoalPolicySearch)
class CombatPathingGoalPolicySearch {
public:
    CombatPathSearchGoalData search;
};

// Attack-location goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathAttackGoalData {
    CombatPathAttackGoalData(const CombatPathAttackGoalData& other) { CombatPathingGoalPolicyFindAttackLocation_ctor(this, &other); }
    void* data[19];
};

// src: RTTI (CombatPathingGoalPolicyFindAttackLocation)
class CombatPathingGoalPolicyFindAttackLocation {
public:
    CombatPathAttackGoalData attack;
};

// Follow goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathFollowGoalData {
    CombatPathFollowGoalData(const CombatPathFollowGoalData& other) { CombatPathingGoalPolicyFollow_ctor_CombatPathUtilities(this, &other); }
    void* data[13];
};

// src: RTTI (CombatPathingGoalPolicyFollow)
class CombatPathingGoalPolicyFollow {
public:
    CombatPathFollowGoalData follow;
};

// src: RTTI (goal policies whose request copy is not inlined)
class CombatPathingSearchPolicyCharge;
class CombatPathingSearchPolicyDistract;
class CombatPathingSearchPolicyFlank;

// src: RTTI (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric {
public:
    CombatPathSmartPointer request;
    Goal goal;
    Search search;
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, ...>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard> {
public:
    void* data[12];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorMisc(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, ...>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard> {
public:
    void* data[12];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorSearch(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorChargingMovement(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorCloseMovement(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement_3(this, &other); }
};

// Goal list of a weighted multi-goal request, copied by its own copy constructor.  src: reasoned
struct CombatPathGoalList {
    CombatPathGoalList(const CombatPathGoalList& other) { BSTArray_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(this, &other); }
    void* data[3];
};

// src: RTTI (CombatPathRequestWeightedMultiGoal)
class CombatPathRequestWeightedMultiGoal {
public:
    CombatPathSmartPointer request;
    CombatPathGoalList goals;
};

// src: RTTI (CombatPathDestinationLocations): copied by its copy constructor
class CombatPathDestinationLocations {
public:
    void* data[3];
    CombatPathDestinationLocations(const CombatPathDestinationLocations& other) { BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(this, &other); }
};

// src: RTTI (CombatPathDestinationRefs): copied by its copy constructor (which sets the vtable itself)
class __declspec(novtable) CombatPathDestinationRefs {
public:
    virtual ~CombatPathDestinationRefs();
    void* data[9];
    CombatPathDestinationRefs(const CombatPathDestinationRefs& other) { CombatPathDestinationRefs_ctor_CombatPathUtilities(this, &other); }
};

// src: RTTI (CombatPathDestinationFollowActor): copied by its copy constructor (which sets the vtable itself)
class __declspec(novtable) CombatPathDestinationFollowActor {
public:
    virtual ~CombatPathDestinationFollowActor();
    void* data[8];
    CombatPathDestinationFollowActor(const CombatPathDestinationFollowActor& other) { CombatPathDestinationFollowActor_ctor_CombatPathUtilities(this, &other); }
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
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::CombatPathT(void*, const CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>*, const CombatPathDestinationLocation*, void*);
}   // namespace ns_CombatPathT_ctor_CombatBehaviorFindAttackLocation_3

// @f4 0x14110d7d0  game/ai/combat/CombatPath.h:252
namespace ns_CombatPathT_ctor_CombatBehaviorFindAttackLocation_4 {
// vftable of CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,
// CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>.  src: RTTI
extern const void* const CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation[];

struct Point {
    float x, y, z;
};
extern Point NiPoint3_ZERO;  // NiPoint3::ZERO
extern float CombatPath_DEFAULT_RADIUS;           // default search radius

// CombatPathDestinationLocation: the location, a reference, and the acceptance radius.
struct Destination {
    void Init()
    {
        location.x = NiPoint3_ZERO.x;
        location.y = NiPoint3_ZERO.y;
        location.z = NiPoint3_ZERO.z;
        reference = NULL;
        radius = CombatPath_DEFAULT_RADIUS;
    }

    Point location;  // 00
    char pad0c[4];
    void* reference;          // 10
    float radius;             // 18
};

struct LocalCombatPath {
    const void* const* vftable;    // 000
    char pad008[0x90];
    char request[0xb8];            // 098
    Destination target;   // 150

    LocalCombatPath* CombatPathT_ctor_CombatBehaviorFindAttackLocation_4();
};
// CombatSharedPathT constructor.
void CombatSharedPathT_CombatPath_ctor_CombatBehaviorChargingMovement(LocalCombatPath* path);
// CombatPathRequestGeneric<...> constructor.
void CombatPathRequestGeneric_ctor_CombatBehaviorFindAttackLocation_3(void* request);

// src: RTTI - CombatPathT<CombatSharedPathT<CombatPath>, ...FindAttackLocation..., CombatPathDestinationLocation> constructor.
LocalCombatPath* LocalCombatPath::CombatPathT_ctor_CombatBehaviorFindAttackLocation_4()
{
    CombatSharedPathT_CombatPath_ctor_CombatBehaviorChargingMovement(this);
    CombatPathRequestGeneric_ctor_CombatBehaviorFindAttackLocation_3(request);
    target.Init();
    vftable = CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation;
    return this;
}
}   // namespace ns_CombatPathT_ctor_CombatBehaviorFindAttackLocation_4

// @f4 0x14110d850  game/ai/combat/CombatPath.h:256
namespace ns_CombatPathT_ctor_CombatBehaviorFindAttackLocation_5 {
void CombatPath_ctor(void* path, void* a, void* b) throw();
void CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatPathRequestFlight_ctor(void* request) throw();
void CombatPathingGoalPolicySearch_ctor(void* data, const void* other) throw();
void CombatPathingGoalPolicyFindAttackLocation_ctor(void* data, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorMisc(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorSearch(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorChargingMovement(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorCloseMovement(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement_3(void* request, const void* other) throw();
void CombatPathingGoalPolicyFollow_ctor_CombatPathUtilities(void* data, const void* other) throw();
void BSTArray_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(void* data, const void* other) throw();
void BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(void* destination, const void* other) throw();
void CombatPathDestinationRefs_ctor_CombatPathUtilities(void* destination, const void* other) throw();
void CombatPathDestinationFollowActor_ctor_CombatPathUtilities(void* destination, const void* other) throw();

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

// src: RTTI (CombatPathingGoalPolicySearch)
class CombatPathingGoalPolicySearch {
public:
    CombatPathSearchGoalData search;
};

// Attack-location goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathAttackGoalData {
    CombatPathAttackGoalData(const CombatPathAttackGoalData& other) { CombatPathingGoalPolicyFindAttackLocation_ctor(this, &other); }
    void* data[19];
};

// src: RTTI (CombatPathingGoalPolicyFindAttackLocation)
class CombatPathingGoalPolicyFindAttackLocation {
public:
    CombatPathAttackGoalData attack;
};

// Follow goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathFollowGoalData {
    CombatPathFollowGoalData(const CombatPathFollowGoalData& other) { CombatPathingGoalPolicyFollow_ctor_CombatPathUtilities(this, &other); }
    void* data[13];
};

// src: RTTI (CombatPathingGoalPolicyFollow)
class CombatPathingGoalPolicyFollow {
public:
    CombatPathFollowGoalData follow;
};

// src: RTTI (goal policies whose request copy is not inlined)
class CombatPathingSearchPolicyCharge;
class CombatPathingSearchPolicyDistract;
class CombatPathingSearchPolicyFlank;

// src: RTTI (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric {
public:
    CombatPathSmartPointer request;
    Goal goal;
    Search search;
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, ...>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard> {
public:
    void* data[12];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorMisc(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, ...>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard> {
public:
    void* data[12];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorSearch(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorChargingMovement(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorCloseMovement(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement_3(this, &other); }
};

// Goal list of a weighted multi-goal request, copied by its own copy constructor.  src: reasoned
struct CombatPathGoalList {
    CombatPathGoalList(const CombatPathGoalList& other) { BSTArray_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(this, &other); }
    void* data[3];
};

// src: RTTI (CombatPathRequestWeightedMultiGoal)
class CombatPathRequestWeightedMultiGoal {
public:
    CombatPathSmartPointer request;
    CombatPathGoalList goals;
};

// src: RTTI (CombatPathDestinationLocations): copied by its copy constructor
class CombatPathDestinationLocations {
public:
    void* data[3];
    CombatPathDestinationLocations(const CombatPathDestinationLocations& other) { BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(this, &other); }
};

// src: RTTI (CombatPathDestinationRefs): copied by its copy constructor (which sets the vtable itself)
class __declspec(novtable) CombatPathDestinationRefs {
public:
    virtual ~CombatPathDestinationRefs();
    void* data[9];
    CombatPathDestinationRefs(const CombatPathDestinationRefs& other) { CombatPathDestinationRefs_ctor_CombatPathUtilities(this, &other); }
};

// src: RTTI (CombatPathDestinationFollowActor): copied by its copy constructor (which sets the vtable itself)
class __declspec(novtable) CombatPathDestinationFollowActor {
public:
    virtual ~CombatPathDestinationFollowActor();
    void* data[8];
    CombatPathDestinationFollowActor(const CombatPathDestinationFollowActor& other) { CombatPathDestinationFollowActor_ctor_CombatPathUtilities(this, &other); }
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
template CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::CombatPathT(void*, const CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>*, const CombatPathDestinationLocation*, void*);
}   // namespace ns_CombatPathT_ctor_CombatBehaviorFindAttackLocation_5

// @f4 0x14110d910  game/ai/combat/CombatPath.h:252
namespace ns_CombatPathT_ctor_CombatBehaviorFindAttackLocation_6 {
extern "C" void CombatCoveredPath_ctor(void* self);
extern "C" void CombatPathRequestGeneric_ctor_CombatBehaviorFindAttackLocation_3(void* self);

extern "C" void* CombatPathT_vftable_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation;
extern "C" float NiPoint3_ZERO;
extern "C" float NiPoint3_ZERO_y;
extern "C" float NiPoint3_ZERO_z;
extern "C" float CombatPath_DEFAULT_RADIUS;

struct CombatPathT {
    void* vtable;
    uint64_t unk08[14];
    uint64_t unk78;
    uint64_t unk80[22];
    float unk130;
    float unk134;
    float unk138;
    uint32_t unk13c;
    uint64_t unk140;
    float unk148;
};

extern "C" CombatPathT* CombatPathT_ctor_CombatBehaviorFindAttackLocation_6(CombatPathT* self)
{
    CombatCoveredPath_ctor(self);
    CombatPathRequestGeneric_ctor_CombatBehaviorFindAttackLocation_3(&self->unk78);
    void* vtable = &CombatPathT_vftable_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation;
    float f130 = NiPoint3_ZERO;
    self->unk130 = f130;
    float f134 = NiPoint3_ZERO_y;
    self->unk134 = f134;
    float f138 = NiPoint3_ZERO_z;
    self->unk138 = f138;
    self->unk140 = 0;
    float f148 = CombatPath_DEFAULT_RADIUS;
    (&self->unk148)[0] = f148;
    self->vtable = vtable;
    return self;
}
}   // namespace ns_CombatPathT_ctor_CombatBehaviorFindAttackLocation_6

// @f4 0x14110d990  game/ai/combat/CombatPath.h:256
namespace ns_CombatPathT_ctor_CombatBehaviorFindAttackLocation_7 {
void CombatPath_ctor(void* path, void* a, void* b) throw();
void CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatPathRequestFlight_ctor(void* request) throw();
void CombatPathingGoalPolicySearch_ctor(void* data, const void* other) throw();
void CombatPathingGoalPolicyFindAttackLocation_ctor(void* data, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorMisc(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorSearch(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorChargingMovement(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorCloseMovement(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement_3(void* request, const void* other) throw();
void CombatPathingGoalPolicyFollow_ctor_CombatPathUtilities(void* data, const void* other) throw();
void BSTArray_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(void* data, const void* other) throw();
void BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(void* destination, const void* other) throw();
void CombatPathDestinationRefs_ctor_CombatPathUtilities(void* destination, const void* other) throw();
void CombatPathDestinationFollowActor_ctor_CombatPathUtilities(void* destination, const void* other) throw();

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

// src: RTTI (CombatPathingGoalPolicySearch)
class CombatPathingGoalPolicySearch {
public:
    CombatPathSearchGoalData search;
};

// Attack-location goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathAttackGoalData {
    CombatPathAttackGoalData(const CombatPathAttackGoalData& other) { CombatPathingGoalPolicyFindAttackLocation_ctor(this, &other); }
    void* data[19];
};

// src: RTTI (CombatPathingGoalPolicyFindAttackLocation)
class CombatPathingGoalPolicyFindAttackLocation {
public:
    CombatPathAttackGoalData attack;
};

// Follow goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathFollowGoalData {
    CombatPathFollowGoalData(const CombatPathFollowGoalData& other) { CombatPathingGoalPolicyFollow_ctor_CombatPathUtilities(this, &other); }
    void* data[13];
};

// src: RTTI (CombatPathingGoalPolicyFollow)
class CombatPathingGoalPolicyFollow {
public:
    CombatPathFollowGoalData follow;
};

// src: RTTI (goal policies whose request copy is not inlined)
class CombatPathingSearchPolicyCharge;
class CombatPathingSearchPolicyDistract;
class CombatPathingSearchPolicyFlank;

// src: RTTI (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric {
public:
    CombatPathSmartPointer request;
    Goal goal;
    Search search;
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, ...>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard> {
public:
    void* data[12];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorMisc(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, ...>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard> {
public:
    void* data[12];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorSearch(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorChargingMovement(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorCloseMovement(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement_3(this, &other); }
};

// Goal list of a weighted multi-goal request, copied by its own copy constructor.  src: reasoned
struct CombatPathGoalList {
    CombatPathGoalList(const CombatPathGoalList& other) { BSTArray_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(this, &other); }
    void* data[3];
};

// src: RTTI (CombatPathRequestWeightedMultiGoal)
class CombatPathRequestWeightedMultiGoal {
public:
    CombatPathSmartPointer request;
    CombatPathGoalList goals;
};

// src: RTTI (CombatPathDestinationLocations): copied by its copy constructor
class CombatPathDestinationLocations {
public:
    void* data[3];
    CombatPathDestinationLocations(const CombatPathDestinationLocations& other) { BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(this, &other); }
};

// src: RTTI (CombatPathDestinationRefs): copied by its copy constructor (which sets the vtable itself)
class __declspec(novtable) CombatPathDestinationRefs {
public:
    virtual ~CombatPathDestinationRefs();
    void* data[9];
    CombatPathDestinationRefs(const CombatPathDestinationRefs& other) { CombatPathDestinationRefs_ctor_CombatPathUtilities(this, &other); }
};

// src: RTTI (CombatPathDestinationFollowActor): copied by its copy constructor (which sets the vtable itself)
class __declspec(novtable) CombatPathDestinationFollowActor {
public:
    virtual ~CombatPathDestinationFollowActor();
    void* data[8];
    CombatPathDestinationFollowActor(const CombatPathDestinationFollowActor& other) { CombatPathDestinationFollowActor_ctor_CombatPathUtilities(this, &other); }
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
template CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::CombatPathT(void*, const CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>*, const CombatPathDestinationLocation*, void*);
}   // namespace ns_CombatPathT_ctor_CombatBehaviorFindAttackLocation_7

// @f4 0x14110db10  game/ai/combat/combatpathingrequestgeneric.h:59
namespace ns_CombatPathingRequestGeneric_ctor_CombatBehaviorFindAttackLocation {
struct Object;
struct CombatPathingSearchPolicyStandard;

struct CombatPathingGoalPolicyFindAttackLocation
{
	char data[0x98];
};

struct Object
{
	void** pVtable;
	char pad08[0x160];
	CombatPathingGoalPolicyFindAttackLocation k168;
	unsigned __int64 u200;
	unsigned __int64 u208;
	unsigned __int64 u210;
};

struct CombatPathingSearchPolicyStandard
{
	unsigned __int64 pSearch;
	unsigned __int64 pRequest;
	unsigned __int64 u10;
};

extern void* CombatPathingRequestGeneric_vftable_CombatPathingGoalPolicyFindAttackLocation[];
void CombatPathingRequest_ctor();
void CombatPathingGoalPolicyFindAttackLocation_ctor(void*, unsigned __int64);

Object* CombatPathingRequestGeneric_ctor_CombatBehaviorFindAttackLocation(Object* apThis, unsigned __int64 arGoalPolicy, CombatPathingSearchPolicyStandard* arSearchPolicy)
{
	CombatPathingRequest_ctor();
	apThis->pVtable = CombatPathingRequestGeneric_vftable_CombatPathingGoalPolicyFindAttackLocation;
	CombatPathingGoalPolicyFindAttackLocation_ctor(&apThis->k168, arGoalPolicy);
	apThis->u200 = arSearchPolicy->pSearch;
	apThis->u208 = arSearchPolicy->pRequest;
	apThis->u210 = arSearchPolicy->u10;
	return apThis;
}
}   // namespace ns_CombatPathingRequestGeneric_ctor_CombatBehaviorFindAttackLocation

// @f4 0x14110db80  game/ai/combat/combatpathingrequestgeneric.h:58
namespace ns_CombatPathingRequestGeneric_ctor_CombatBehaviorFindAttackLocation_2 {
extern unsigned char CombatPathingRequestGeneric_vftable_CombatPathingGoalPolicyFindAttackLocation[];
extern unsigned char BSTScatterTableKernel_deadbeef_CombatNavmeshSearchNode[];
extern unsigned char NiPoint3_ZERO[];
extern unsigned char NiPoint3_ZERO_y[];
extern unsigned char NiPoint3_ZERO_z[];
void CombatPathingRequest_ctor(void*);

void* CombatPathingRequestGeneric_ctor_CombatBehaviorFindAttackLocation_2(__int64 self)
{
    __int64 v1002;
    __int64 v1016;
    __int64 v1017;
    __int64 v1018;
    float v1019;
    float v1020;
    float v1021;
    float v1022;
    float v1023;
    float v1024;
    v1002 = (__int64)((__int64)(self));
    CombatPathingRequest_ctor((void*)v1002);
    v1016 = (unsigned int)((unsigned int)0);
    v1017 = (__int64)((__int64)CombatPathingRequestGeneric_vftable_CombatPathingGoalPolicyFindAttackLocation);
    *(__int64*)((char*)(v1002)) = (__int64)(v1017);
    (&*(__int64*)((char*)(v1002) + 408))[0] = (__int64)(v1016);
    *(__int64*)((char*)(v1002) + 416) = (__int64)(v1016);
    *(__int64*)((char*)(v1002) + 360) = (__int64)(v1016);
    *(__int64*)((char*)(v1002) + 400) = (__int64)(v1016);
    *(__int64*)((char*)(v1002) + 424) = (__int64)(v1016);
    *(__int64*)((char*)(v1002) + 432) = (__int64)(v1016);
    v1018 = (__int64)((__int64)BSTScatterTableKernel_deadbeef_CombatNavmeshSearchNode);
    v1019 = (float)((float)(*(float*)NiPoint3_ZERO));
    *(float*)((char*)(v1002) + 440) = (float)(v1019);
    v1020 = (float)((float)(*(float*)NiPoint3_ZERO_y));
    *(float*)((char*)(v1002) + 444) = (float)(v1020);
    v1021 = (float)((float)(*(float*)NiPoint3_ZERO_z));
    *(float*)((char*)(v1002) + 448) = (float)(v1021);
    v1022 = (float)((float)(*(float*)NiPoint3_ZERO));
    *(float*)((char*)(v1002) + 452) = (float)(v1022);
    v1023 = (float)((float)(*(float*)NiPoint3_ZERO_y));
    *(float*)((char*)(v1002) + 456) = (float)(v1023);
    v1024 = (float)((float)(*(float*)NiPoint3_ZERO_z));
    *(float*)((char*)(v1002) + 460) = (float)(v1024);
    (&*(__int64*)((char*)(v1002) + 488))[0] = (__int64)(v1018);
    *(__int64*)((char*)(v1002) + 476) = (__int64)(v1016);
    *(int*)((char*)(v1002) + 484) = (int)((unsigned int)(v1016));
    (&*(__int64*)((char*)(v1002) + 504))[0] = (__int64)(v1016);
    *(__int64*)((char*)(v1002) + 512) = (__int64)(v1016);
    *(__int64*)((char*)(v1002) + 520) = (__int64)(v1016);
    *(int*)((char*)(v1002) + 528) = (int)((int)65536);
    *(unsigned char*)((char*)(v1002) + 532) = (unsigned char)((unsigned char)(v1016));
    return (void*)v1002;
}
}   // namespace ns_CombatPathingRequestGeneric_ctor_CombatBehaviorFindAttackLocation_2

// @f4 0x14110dc70  game/ai/combat/CombatBlackboard.inl:580
namespace ns_CombatStaticBlackboard_ctor_CombatBehaviorContextFindAttackLocation {
struct DescItem {
    void** vtbl;
    uint64_t f08;
    uint32_t offset;
    void InitField(void* target) {
        typedef void (__fastcall *Fn)(void*, void*);
        ((Fn)vtbl[3])(this, target);
    }
};

struct DescList {
    DescItem** items;
    uint64_t unk08;
    uint32_t count;
    uint32_t unk14;
    uint32_t allocSize;
};

extern "C" DescList* BSTSingletonImplicit_QInstance_CombatBehaviorContextFindAttackLocation();

struct Obj {
    uint8_t unk00[0x4];
    uint8_t dataBlock[1];

    // Clears the dynamic field storage block and initializes each registered field.
    // src: reasoned name
    Obj* InitFields();
};

Obj* Obj::InitFields() {
    DescList* desc = BSTSingletonImplicit_QInstance_CombatBehaviorContextFindAttackLocation();
    if (desc->count) {
        memset(dataBlock, 0, desc->allocSize);
        for (uint32_t i = 0; i < desc->count; ++i) {
            DescItem* item = desc->items[i];
            item->InitField((uint8_t*)this + item->offset);
        }
    }
    return this;
}
}   // namespace ns_CombatStaticBlackboard_ctor_CombatBehaviorContextFindAttackLocation

// @f4 0x14110dcf0
namespace ns_CombatStaticBlackboardMemberArray_ctor_CombatBehaviorContextFindAttackLocation {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// CombatStaticBlackboardMemberArray_ctor_CombatBehaviorContextFindAttackLocation: construct the array allocator and base, then return it.
void* CombatStaticBlackboardMemberArray_ctor_CombatBehaviorContextFindAttackLocation(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_CombatStaticBlackboardMemberArray_ctor_CombatBehaviorContextFindAttackLocation

// @f4 0x14110dd40
namespace ns_CombatBehaviorContextFindAttackLocation_ctor {
class CombatBehaviorContextFindAttackLocation;
void CombatStaticBlackboard_ctor_CombatBehaviorContextFindAttackLocation(void* apThis);

void* CombatBehaviorContextFindAttackLocation_ctor(CombatBehaviorContextFindAttackLocation* apThis)
{
	CombatStaticBlackboard_ctor_CombatBehaviorContextFindAttackLocation(apThis);
	return apThis;
}
}   // namespace ns_CombatBehaviorContextFindAttackLocation_ctor

// @f4 0x14110ddf0  game/ai/combat/CombatBehaviorFindAttackLocation.cpp:54
namespace ns_CombatBehaviorTreeFindAttackLocation_ctor {
// The behavior tree object constructed here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeFindAttackLocation {
    const void* const* vtable;
};

// vtable of CombatBehaviorTreeFindAttackLocation (src: RTTI)
extern const void* const CombatBehaviorTreeFindAttackLocation_vftable[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);

// src: RTTI + STRING "FindAttackLocation": constructor of CombatBehaviorTreeFindAttackLocation
CombatBehaviorTreeFindAttackLocation* ConstructCombatBehaviorTreeFindAttackLocation(CombatBehaviorTreeFindAttackLocation* tree)
{
    CombatBehaviorTree_ctor(tree, "FindAttackLocation");
    tree->vtable = CombatBehaviorTreeFindAttackLocation_vftable;
    return tree;
}
}   // namespace ns_CombatBehaviorTreeFindAttackLocation_ctor

// @f4 0x14110de20
namespace ns_CombatPathingGoalPolicyFindAttackLocation_ctor {
extern "C" void BSTScatterTableBase_ctor_CombatNavmeshSearchNode(void* self, uint32_t count);
extern "C" void BSTScatterTableBase_ForEachImpl_CombatNavmeshSearchNode(void* self, void** out);

struct RefCounted2 {
    uint8_t unk00[0x28];
    volatile long refCount;
};

class CombatAimController;
struct CombatPathingGoalPolicyFindAttackLocation {
    uint8_t unk00[0x10];
    uint16_t Goal_usTriangle;
    uint8_t unk12[6];
    uint32_t Goal_Location_x;
    uint32_t Goal_Location_y;
    uint32_t Goal_Location_z;
    uint8_t unk24[4];
    void* spAimController;
    void* OptimalRange;
    void* MaximumRange;
    void* spAttacker;
    void* spTarget;
    uint32_t LOSLocationOffset_x;
    uint32_t LOSLocationOffset_y;
    uint32_t LOSLocationOffset_z;
    uint32_t GoalLocation_x;
    uint32_t GoalLocation_y;
    uint32_t GoalLocation_z;
    uint8_t unk68[8];
    uint8_t unk70[0x10];
};

extern "C" CombatPathingGoalPolicyFindAttackLocation* CombatPathingGoalPolicyFindAttackLocation_ctor(CombatPathingGoalPolicyFindAttackLocation* self, CombatPathingGoalPolicyFindAttackLocation* src)
{
    *reinterpret_cast<uint64_t*>(self->unk00) = *reinterpret_cast<uint64_t*>(src->unk00);
    *reinterpret_cast<uint64_t*>(self->unk00 + 8) = *reinterpret_cast<uint64_t*>(src->unk00 + 8);
    self->Goal_usTriangle = src->Goal_usTriangle;
    self->Goal_Location_x = src->Goal_Location_x;
    self->Goal_Location_y = src->Goal_Location_y;
    self->Goal_Location_z = src->Goal_Location_z;
    self->spAimController = src->spAimController;
    void* p28 = src->spAimController;
    if (p28 != nullptr) {
        _InterlockedIncrement(&reinterpret_cast<RefCounted*>(p28)->refCount);
    }
    self->spAimController = p28;
    self->OptimalRange = src->OptimalRange;
    self->MaximumRange = src->MaximumRange;
    self->spAttacker = src->spAttacker;
    void* p40 = src->spAttacker;
    if (p40 != nullptr) {
        _InterlockedIncrement(&reinterpret_cast<RefCounted2*>(p40)->refCount);
    }
    self->spAttacker = p40;
    self->spTarget = src->spTarget;
    void* p48 = src->spTarget;
    if (p48 != nullptr) {
        _InterlockedIncrement(&reinterpret_cast<RefCounted2*>(p48)->refCount);
    }
    self->spTarget = p48;
    self->LOSLocationOffset_x = src->LOSLocationOffset_x;
    self->LOSLocationOffset_y = src->LOSLocationOffset_y;
    self->LOSLocationOffset_z = src->LOSLocationOffset_z;
    self->GoalLocation_x = src->GoalLocation_x;
    self->GoalLocation_y = src->GoalLocation_y;
    self->GoalLocation_z = src->GoalLocation_z;
    uint8_t* rdi = src->unk70;
    uint8_t* rbx = self->unk68;
    uint32_t count = *reinterpret_cast<uint32_t*>(rdi + 4) - *reinterpret_cast<uint32_t*>(rdi + 8);
    BSTScatterTableBase_ctor_CombatNavmeshSearchNode(rbx + 8, count);
    void* out = rbx;
    BSTScatterTableBase_ForEachImpl_CombatNavmeshSearchNode(rdi, &out);
    return self;
}
}   // namespace ns_CombatPathingGoalPolicyFindAttackLocation_ctor

// @f4 0x14110e1b0
namespace ns_BSScrapArray_BSTTuple_BGSWorldLocation_float_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_BSTTuple_BGSWorldLocation_float_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_BSTTuple_BGSWorldLocation_float_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_BSTTuple_BGSWorldLocation_float_dtor

// @f4 0x14110e1e0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTTuple_BGSWorldLocation_float_BSScrapArrayAllocator_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_BSTTuple_BGSWorldLocation_float_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_BSTTuple_BGSWorldLocation_float_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_BSTTuple_BGSWorldLocation_float_BSScrapArrayAllocator_dtor

// @f4 0x14110e2a0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_CombatNavmeshSearchNode {
extern "C" {
void BSTScatterTableKernel_NoOpFunctor_CombatNavmeshSearchNode(void* entry, void* val);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void BSTScatterTableBase_dtor_CombatNavmeshSearchNode(uint8_t* self)
{
    uint8_t* entries = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (entries) {
        uint32_t count = *reinterpret_cast<uint32_t*>(self + 4);
        while (count) {
            --count;
            if (*reinterpret_cast<void**>(entries + 48)) {
                BSTScatterTableKernel_NoOpFunctor_CombatNavmeshSearchNode(entries, entries + 8);
                *reinterpret_cast<void**>(entries + 48) = nullptr;
            }
            entries += 56;
        }
        void* buf = *reinterpret_cast<void**>(self + 0x20);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, buf, 0);
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    } else {
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_CombatNavmeshSearchNode

// @f4 0x14110e3c0
namespace ns_CombatBehaviorContext_CombatBehaviorContextFindAttackLocation_dtor {
// Array of pointers: the heap block and the element count, in the order the engine lays them out.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

PointerArray* BSTSingletonImplicit_QInstance_CombatBehaviorContextFindAttackLocation(void* object);

void CombatBehaviorContext_CombatBehaviorContextFindAttackLocation_dtor(void* object) {
    PointerArray* children = BSTSingletonImplicit_QInstance_CombatBehaviorContextFindAttackLocation(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextFindAttackLocation_dtor

// @f4 0x14110e420
namespace ns_CombatBehaviorStaticBlackboard_dtor_CombatBehaviorContextFindAttackLocation {
// Array of pointers: the heap block and the element count, in the order the engine lays them out.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

PointerArray* BSTSingletonImplicit_QInstance_CombatBehaviorContextFindAttackLocation(void* object);

void CombatBehaviorStaticBlackboard_dtor_CombatBehaviorContextFindAttackLocation(void* object) {
    PointerArray* children = BSTSingletonImplicit_QInstance_CombatBehaviorContextFindAttackLocation(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace ns_CombatBehaviorStaticBlackboard_dtor_CombatBehaviorContextFindAttackLocation

// @f4 0x14110e530
namespace ns_CombatNavmeshSearchT_dtor_CombatPathingGoalPolicyFindAttackLocation_CombatPathingSearchPolicyTunnel {
extern uint64_t BSTSingletonExplicit_pInstanceS_ActiveSetForAnimationDrivenAllowControlsRotationActorDescription;

void CombatPathingGoalPolicyFindAttackLocation_dtor(void*);
void CombatNavmeshSearch_dtor(void*);

void CombatNavmeshSearchT_dtor_CombatPathingGoalPolicyFindAttackLocation_CombatPathingSearchPolicyTunnel(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x1d0;
    CombatPathingGoalPolicyFindAttackLocation_dtor(adjustedPtr);
    CombatNavmeshSearch_dtor(apArg1);
}
}   // namespace ns_CombatNavmeshSearchT_dtor_CombatPathingGoalPolicyFindAttackLocation_CombatPathingSearchPolicyTunnel

// @f4 0x14110e560
namespace ns_CombatNavmeshSearchT_dtor_CombatPathingGoalPolicyFindAttackLocation {
extern uint64_t BSTSingletonExplicit_pInstanceS_ActiveSetForAnimationDrivenAllowControlsRotationActorDescription;

void CombatPathingGoalPolicyFindAttackLocation_dtor(void*);
void CombatNavmeshSearch_dtor(void*);

void CombatNavmeshSearchT_dtor_CombatPathingGoalPolicyFindAttackLocation(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x1d0;
    CombatPathingGoalPolicyFindAttackLocation_dtor(adjustedPtr);
    CombatNavmeshSearch_dtor(apArg1);
}
}   // namespace ns_CombatNavmeshSearchT_dtor_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x14110e590
namespace ns_CombatNavmeshSearchTunnel_dtor_CombatPathingGoalPolicyFindAttackLocation {
extern uint64_t BSTSingletonExplicit_pInstanceS_ActiveSetForAnimationDrivenAllowControlsRotationActorDescription;

void CombatPathingGoalPolicyFindAttackLocation_dtor(void*);
void CombatNavmeshSearch_dtor(void*);

void CombatNavmeshSearchTunnel_dtor_CombatPathingGoalPolicyFindAttackLocation(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x1d0;
    CombatPathingGoalPolicyFindAttackLocation_dtor(adjustedPtr);
    CombatNavmeshSearch_dtor(apArg1);
}
}   // namespace ns_CombatNavmeshSearchTunnel_dtor_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x14110e5c0
namespace ns_CombatPathBuilderT_dtor_CombatPathingGoalPolicyFindAttackLocation {
void CombatRayCastPath_dtor(void*);
void CombatPathBuilder_dtor(void*);

void CombatPathBuilderT_dtor_CombatPathingGoalPolicyFindAttackLocation(void* apArg1)
{
    CombatRayCastPath_dtor(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x80));
    CombatPathBuilder_dtor(apArg1);
}
}   // namespace ns_CombatPathBuilderT_dtor_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x14110e600
namespace ns_CombatPathRequestGeneric_dtor_CombatPathingGoalPolicyFindAttackLocation {
extern "C" void CombatPathingGoalPolicyFindAttackLocation_dtor(void* self);

struct RefCounted {
    void** vtable;
    volatile long refCount;
};

extern "C" void CombatPathRequestGeneric_dtor_CombatPathingGoalPolicyFindAttackLocation(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    CombatPathingGoalPolicyFindAttackLocation_dtor(p + 8);
    RefCounted* obj = *reinterpret_cast<RefCounted**>(p);
    if (obj != nullptr) {
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            void** vtable = obj->vtable;
            typedef void (*DeletingDtor)(RefCounted*, int);
            DeletingDtor fn = reinterpret_cast<DeletingDtor>(vtable[0]);
            fn(obj, 1);
        }
    }
}
}   // namespace ns_CombatPathRequestGeneric_dtor_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x14110e640  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation {
uint64_t CombatPathingGoalPolicyFindAttackLocation_dtor(uint64_t);
uint64_t CombatSharedPathT_CombatCoveredPath_dtor(uint64_t);
class CombatPathingRequest {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};
uint64_t CombatPath_Fail();

extern unsigned char CombatPathT_vftable_17[];

uint64_t CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation(uint64_t self)
{
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(CombatPathT_vftable_17);
    const uint32_t value191 = *reinterpret_cast<const uint32_t*>(self + 0x14);
    if (!((value191 - 1) > 3)) {
        CombatPath_Fail();
    }
    CombatPathingGoalPolicyFindAttackLocation_dtor(self + 0xd8);
    const uint64_t value461 = *reinterpret_cast<const uint64_t*>(self + 0xd0);
    if (!(value461 == 0)) {
        const uint32_t atomicValue581 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value461 + 0x8)->fetch_sub(1) - 1);
        if (!(atomicValue581 != 0)) {
            const uint64_t value641 = *reinterpret_cast<const uint64_t*>(value461);
            reinterpret_cast<CombatPathingRequest*>(value461)->Invoke(1);
        }
    }
    return CombatSharedPathT_CombatCoveredPath_dtor(self);
}
}   // namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x14110e6a0  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation {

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
class CombatPathingRequest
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

// The class's vtable. src: RTTI (??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@6B@
// at CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation, the vtable this teardown installs).
extern const void* CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation;

// A combat path (shared path, FindAttackLocation request, Location destination): the shared-path base part (torn down by CombatSharedPathT_CombatPath_dtor_CombatPath)
// up to +0x98, then the request: its reference-counted pointer and its goal policy.
struct CombatPathFindAttackLocation0e6a0
{
	const void*  m_vtable;  // 00
	uint64_t     unk08;     // 08
	unsigned int unk10;     // 10
	unsigned int m_state;   // 14
	uint64_t unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;  // 18-57
	uint64_t unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90;  // 58-97
	NiPointer<CombatPathingRequest> m_request;  // 98
	CombatPathingGoalPolicyFindAttackLocation m_goalPolicy;  // A0  (the request's goal policy; its teardown CombatPathingGoalPolicyFindAttackLocation_dtor)

	void CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation();
	void CombatPath_Fail();
	void CombatSharedPathT_CombatPath_dtor_CombatPath();
};

// The destructor written out: installs the class's vtable, finishes the path when its state is 1 to 4, tears down the
// goal policy at +0xa0, releases the pointer at +0x98, then the base part's teardown.
void CombatPathFindAttackLocation0e6a0::CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation()
{
	m_vtable = &CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation;
	if (m_state - 1 <= 3) {
		CombatPath_Fail();
	}
	m_goalPolicy.CombatPathingGoalPolicyFindAttackLocation_dtor();
	m_request.Release();
	CombatSharedPathT_CombatPath_dtor_CombatPath();
}
}   // namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x14110e700  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation {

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
class CombatPathingRequest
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

// The base part's class: only its virtual destructor is used here.
class CombatCoveredPath
{
public:
	virtual ~CombatCoveredPath();
};

// The class's vtable. src: RTTI (??_7?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@6B@
// at CombatPathT_vftable_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation, the vtable this teardown installs).
extern const void* CombatPathT_vftable_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation;

// A combat path (covered path, FindAttackLocation request, Location destination): the CombatCoveredPath base part (destroyed by ~CombatCoveredPath)
// up to +0x78, then the request: its reference-counted pointer and its goal policy.
struct CombatPathFindAttackLocation0e700
{
	const void*  m_vtable;  // 00
	uint64_t     unk08;     // 08
	unsigned int unk10;     // 10
	unsigned int m_state;   // 14
	uint64_t unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;  // 18-57
	uint64_t unk58, unk60, unk68, unk70;  // 58-77
	NiPointer<CombatPathingRequest> m_request;  // 78
	CombatPathingGoalPolicyFindAttackLocation m_goalPolicy;  // 80  (the request's goal policy; its teardown CombatPathingGoalPolicyFindAttackLocation_dtor)

	void CombatPathT_dtor_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation();
	void CombatPath_Fail();
};

// The destructor written out: installs the class's vtable, finishes the path when its state is 1 to 4, tears down the
// goal policy at +0x80, releases the pointer at +0x78, then the base part's teardown.
void CombatPathFindAttackLocation0e700::CombatPathT_dtor_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation()
{
	m_vtable = &CombatPathT_vftable_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation;
	if (m_state - 1 <= 3) {
		CombatPath_Fail();
	}
	m_goalPolicy.CombatPathingGoalPolicyFindAttackLocation_dtor();
	m_request.Release();
	reinterpret_cast<CombatCoveredPath*>(this)->CombatCoveredPath::~CombatCoveredPath();
}
}   // namespace ns_CombatPathT_dtor_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x14110e760  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation {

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
class CombatPathingRequest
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

// The class's vtable. src: RTTI (??_7?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@6B@
// at CombatPathT_vftable_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation, the vtable this teardown installs).
extern const void* CombatPathT_vftable_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation;

// A combat path (plain path, FindAttackLocation request, Location destination): the path base part (torn down by CombatPath_dtor)
// up to +0x40, then the request: its reference-counted pointer and its goal policy.
struct CombatPathFindAttackLocation0e760
{
	const void*  m_vtable;  // 00
	uint64_t     unk08;     // 08
	unsigned int unk10;     // 10
	unsigned int m_state;   // 14
	uint64_t unk18, unk20, unk28, unk30, unk38;  // 18-3F
	NiPointer<CombatPathingRequest> m_request;  // 40
	CombatPathingGoalPolicyFindAttackLocation m_goalPolicy;  // 48  (the request's goal policy; its teardown CombatPathingGoalPolicyFindAttackLocation_dtor)

	void CombatPathT_dtor_CombatPath_CombatPathingGoalPolicyFindAttackLocation_CombatPathDestinationLocation();
	void CombatPath_Fail();
	void CombatPath_dtor();
};

// The destructor written out: installs the class's vtable, finishes the path when its state is 1 to 4, tears down the
// goal policy at +0x48, releases the pointer at +0x40, then the base part's teardown.
void CombatPathFindAttackLocation0e760::CombatPathT_dtor_CombatPath_CombatPathingGoalPolicyFindAttackLocation_CombatPathDestinationLocation()
{
	m_vtable = &CombatPathT_vftable_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation;
	if (m_state - 1 <= 3) {
		CombatPath_Fail();
	}
	m_goalPolicy.CombatPathingGoalPolicyFindAttackLocation_dtor();
	m_request.Release();
	CombatPath_dtor();
}
}   // namespace ns_CombatPathT_dtor_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x14110e7c0
namespace ns_CombatPathingRequestGeneric_dtor_CombatPathingGoalPolicyFindAttackLocation {
// CombatPathingRequestGeneric_dtor_CombatPathingGoalPolicyFindAttackLocation: runs CombatPathingGoalPolicyFindAttackLocation_dtor on its part at +0x168, then CombatPathingRequest_dtor on itself.
// src: reasoned (name unknown)
struct CombatPathingGoalPolicyFindAttackLocation {
    uint64_t pSearch;  // 00

    void CombatPathingGoalPolicyFindAttackLocation_dtor();
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    CombatPathingGoalPolicyFindAttackLocation part;  // 168

    void CombatPathingRequest_dtor();
    void CombatPathingRequestGeneric_dtor_CombatPathingGoalPolicyFindAttackLocation();
};

void Object::CombatPathingRequestGeneric_dtor_CombatPathingGoalPolicyFindAttackLocation()
{
    part.CombatPathingGoalPolicyFindAttackLocation_dtor();
    CombatPathingRequest_dtor();
}
}   // namespace ns_CombatPathingRequestGeneric_dtor_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x14110e7f0  game/ai/combat/CombatBlackboard.inl:601
namespace ns_CombatStaticBlackboard_dtor_CombatBehaviorContextFindAttackLocation {
// Array of pointers: the heap block and the element count, in the order the engine lays them out.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

PointerArray* BSTSingletonImplicit_QInstance_CombatBehaviorContextFindAttackLocation(void* object);

void CombatStaticBlackboard_dtor_CombatBehaviorContextFindAttackLocation(void* object) {
    PointerArray* children = BSTSingletonImplicit_QInstance_CombatBehaviorContextFindAttackLocation(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace ns_CombatStaticBlackboard_dtor_CombatBehaviorContextFindAttackLocation

// @f4 0x14110e850
namespace ns_CombatStaticBlackboardMemberArray_dtor_CombatBehaviorContextFindAttackLocation {
// The same machine code as BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>::~BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>(void) (0x140010ad0); the declarations below are named after that copy's types.

struct BGSProcedureBase_ParameterArray_Parameter;  // BGSProcedureBase::ParameterArray::Parameter
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSProcedureBase::ParameterArray::Parameter, BSTArrayHeapAllocator>
struct BGSProcedureBase_ParameterArray_ParameterArray : BSTArrayHeapAllocator, BSTArrayBase {
    void CombatStaticBlackboardMemberArray_dtor_CombatBehaviorContextFindAttackLocation();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSProcedureBase_ParameterArray_ParameterArray::CombatStaticBlackboardMemberArray_dtor_CombatBehaviorContextFindAttackLocation()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_CombatStaticBlackboardMemberArray_dtor_CombatBehaviorContextFindAttackLocation

// @f4 0x14110e890
namespace ns_CombatBehaviorContextFindAttackLocation_dtor {
// Array of pointers: the heap block and the element count, in the order the engine lays them out.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

PointerArray* BSTSingletonImplicit_QInstance_CombatBehaviorContextFindAttackLocation(void* object);

void CombatBehaviorContextFindAttackLocation_dtor(void* object) {
    PointerArray* children = BSTSingletonImplicit_QInstance_CombatBehaviorContextFindAttackLocation(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace ns_CombatBehaviorContextFindAttackLocation_dtor

// @f4 0x14110e910
namespace ns_CombatBehaviorFindAttackLocation_dtor {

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

// Two reference-counted pointers; CombatBehaviorFindAttackLocation_dtor releases both, the second first.
struct CombatBehaviorFindAttackLocation
{
	NiPointer<NiRefObject> m_first;   // 00
	NiPointer<NiRefObject> m_second;  // 08

	void CombatBehaviorFindAttackLocation_dtor();
};

void CombatBehaviorFindAttackLocation::CombatBehaviorFindAttackLocation_dtor()
{
	m_second.Release();
	m_first.Release();
}
}   // namespace ns_CombatBehaviorFindAttackLocation_dtor

// @f4 0x14110e980
namespace ns_CombatBehaviorFindLateralAttackLocation_dtor {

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

// Two reference-counted pointers; CombatBehaviorFindLateralAttackLocation_dtor releases both, the second first.
struct CombatBehaviorFindLateralAttackLocation
{
	NiPointer<NiRefObject> m_first;   // 00
	NiPointer<NiRefObject> m_second;  // 08

	void CombatBehaviorFindLateralAttackLocation_dtor();
};

void CombatBehaviorFindLateralAttackLocation::CombatBehaviorFindLateralAttackLocation_dtor()
{
	m_second.Release();
	m_first.Release();
}
}   // namespace ns_CombatBehaviorFindLateralAttackLocation_dtor

// @f4 0x14110e9e0
namespace ns_CombatPathingGoalPolicyFindAttackLocation_dtor {

template <class T>
class NiPointer
{
public:
	NiPointer& operator=(T* a_object)
	{
		T* old = m_object;
		if (old != a_object) {
			if (a_object) {
				a_object->IncRefCount();
			}
			m_object = a_object;
			if (old) {
				old->DecRefCount();
			}
		}
		return *this;
	}

	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A handle-counted object: the low ten bits of the count at +8 are the references.
struct HandleCountedObject
{
	virtual ~HandleCountedObject();
	virtual void DeleteThis();

	void DecRefCount()
	{
		if ((_InterlockedDecrement(&m_refCount) & 0x3FF) == 0) {
			DeleteThis();
		}
	}

	volatile long m_refCount;  // 08
};

// The object such a pointer holds; its handle-counted base sits at +0x20.
struct HandleOwnerBase
{
	virtual ~HandleOwnerBase();

	void* m_unk08;  // 08
	void* m_unk10;  // 10
	void* m_unk18;  // 18
};


// A counted pointer to such an object.
struct HandlePointer
{
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	Actor* m_object;
};

struct TailMember;

void BSTScatterTableBase_dtor_CombatNavmeshSearchNode(TailMember* a_member);

struct TailMember
{
	void* m_unk00;  // 00
};

// Teardown: the member at +0x70, then the two handle pointers and the object pointer, last to first.
class CombatNavmeshSearch;
struct CombatPathingGoalPolicyFindAttackLocation
{
	CombatNavmeshSearch*                  pSearch;   // 00
	BSNavmesh*                  Goal_pNavMesh;   // 08
	void*                  m_unk10;   // 10
	void*                  m_unk18;   // 18
	void*                  m_unk20;   // 20
	NiPointer<NiRefObject> m_object;  // 28
	void*                  OptimalRange;   // 30
	void*                  MaximumRange;   // 38
	HandlePointer          m_first;   // 40
	HandlePointer          m_second;  // 48
	void*                  m_unk50;   // 50
	void*                  m_unk58;   // 58
	void*                  m_unk60;   // 60
	void*                  m_unk68;   // 68
	TailMember             m_tail;    // 70

	void CombatPathingGoalPolicyFindAttackLocation_dtor();
};

void CombatPathingGoalPolicyFindAttackLocation::CombatPathingGoalPolicyFindAttackLocation_dtor()
{
	BSTScatterTableBase_dtor_CombatNavmeshSearchNode(&m_tail);
	m_second.Release();
	m_first.Release();
	m_object.Release();
}
}   // namespace ns_CombatPathingGoalPolicyFindAttackLocation_dtor

// @f4 0x14110ea70  gamebryo/corelibs/nimain/nismartpointer.h:143
// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_CombatAimController_operator_assign_CombatBehaviorFindAttackLocation(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}

// @f4 0x14110eaf0  bscore/bsthashmap.h:435
namespace ns_BSTHashMapBase_CopyKV_operator_call_CombatNavmeshSearchNode {
void BSTScatterTableBase_SetAtImpl_uint_CombatNavmeshSearchNode_BSTScatterTableHeapAllocator(void*);

int BSTHashMapBase_CopyKV_operator_call_CombatNavmeshSearchNode(void* apArg1)
{
    void* v1 = *(void**)apArg1;
    v1 = (void*)((uintptr_t)v1 + 8);
    BSTScatterTableBase_SetAtImpl_uint_CombatNavmeshSearchNode_BSTScatterTableHeapAllocator(v1);
    return BSContainer::Continue;
}
}   // namespace ns_BSTHashMapBase_CopyKV_operator_call_CombatNavmeshSearchNode

// @f4 0x14110eb70
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorFi {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationLocation;

class CombatPathingGoalPolicyFindAttackLocation;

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

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>> : public AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorFi

// @f4 0x14110ebc0
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorFindAttackLocation {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationLocation;

class CombatPathingGoalPolicyFindAttackLocation;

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

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>> : public AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorFindAttackLocation

// @f4 0x14110ec10
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatCoveredPath_CombatBehaviorFindAttackLocation {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationLocation;

class CombatPathingGoalPolicyFindAttackLocation;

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

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>> : public AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatCoveredPath_CombatBehaviorFindAttackLocation

// @f4 0x14110ec60
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatPath_CombatBehaviorFindAttackLocation {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationLocation;

class CombatPathingGoalPolicyFindAttackLocation;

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

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>> : public AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatPath_CombatBehaviorFindAttackLocation

// @f4 0x14110ecb0
namespace ns_AutoRegisterCombatPathingRequestGeneric_scalar_deleting_dtor_CombatPathingGoalPolicyFindAttackLocation {
extern const void* const IBSTCreator_CombatObjectBase_vftable[];
extern const void* const IPathBuilderFactoryBase_vftable[];
extern const void* const IBSTCreator_BSPathingRequest_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI AutoRegisterCombatPathingRequestGenericOfCombatPathingGoalPolicyFindAttackLocation; REASONED destroys the object and conditionally releases its storage.
void* DeleteAutoRegisterCombatPathingRequestGenericOfCombatPathingGoalPolicyFindAttackLocation(void* object, uint32_t flags) {
    auto vtables = static_cast<const void* const**>(object);
    vtables[5] = IBSTCreator_CombatObjectBase_vftable;
    vtables[4] = IBSTCreator_CombatObjectBase_vftable;
    vtables[3] = IBSTCreator_CombatObjectBase_vftable;
    vtables[2] = IBSTCreator_CombatObjectBase_vftable;
    vtables[1] = IPathBuilderFactoryBase_vftable;
    vtables[0] = IBSTCreator_BSPathingRequest_vftable;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatPathingRequestGeneric_scalar_deleting_dtor_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x14110ed30
namespace ns_AutoRegisterCombatPathingRequestGenericPath_scalar_deleting_dtor_CombatPathingGoalPolicyFindAttackLocation {
extern const void* const IBSTCreator_CombatObjectBase_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI AutoRegisterCombatPathingRequestGenericPathOfCombatPathingGoalPolicyFindAttackLocation; REASONED destroys the object and conditionally releases its storage.
void* DeleteAutoRegisterCombatPathingRequestGenericPathOfCombatPathingGoalPolicyFindAttackLocation(void* object, uint32_t flags) {
    auto vtables = static_cast<const void* const**>(object);
    vtables[3] = IBSTCreator_CombatObjectBase_vftable;
    vtables[2] = IBSTCreator_CombatObjectBase_vftable;
    vtables[1] = IBSTCreator_CombatObjectBase_vftable;
    vtables[0] = IBSTCreator_CombatObjectBase_vftable;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatPathingRequestGenericPath_scalar_deleting_dtor_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x14110ed90
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorFindAtt {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationLocation;

class CombatPathingGoalPolicyFindAttackLocation;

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

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorFindAtt

// @f4 0x14110ede0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorFindAttackLocation {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationLocation;

class CombatPathingGoalPolicyFindAttackLocation;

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

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorFindAttackLocation

// @f4 0x14110ee30
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatCoveredPath_CombatBehaviorFindAttackLocation {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationLocation;

class CombatPathingGoalPolicyFindAttackLocation;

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

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatCoveredPath_CombatBehaviorFindAttackLocation

// @f4 0x14110ee80
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatBehaviorFindAttackLocation {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationLocation;

class CombatPathingGoalPolicyFindAttackLocation;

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

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatBehaviorFindAttackLocation

// @f4 0x14110eed0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathingRequestGeneric_CombatPathingGoalPolicyFindAttackLocation {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class BSPathingRequest;

class CombatPathingGoalPolicyFindAttackLocation;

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

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VBSPathingRequest@@@@)
template <>
struct BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest> : public IBSTCreator<BSPathingRequest> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VBSPathingRequest@@@@V?$BSTSmartPointerPathingFactoryManager@VBSPathingRequest@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>> : public BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@V?$BSTSmartPointerPathingFactoryManager@VBSPathingRequest@@$0EA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathingRequestGeneric_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x14110ef20
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatBehaviorFindAtt {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationLocation;

class CombatPathingGoalPolicyFindAttackLocation;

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

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatBehaviorFindAtt

// @f4 0x14110ef70
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatBehaviorFindAtt_2 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationLocation;

class CombatPathingGoalPolicyFindAttackLocation;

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

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatBehaviorFindAtt_2

// @f4 0x14110efc0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatBehaviorFindAtt {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationLocation;

class CombatPathingGoalPolicyFindAttackLocation;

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

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatBehaviorFindAtt

// @f4 0x14110f010
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatBehaviorFindAttackLocation {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationLocation;

class CombatPathingGoalPolicyFindAttackLocation;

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

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatBehaviorFindAttackLocation

// @f4 0x14110f060
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathingRequestGeneric_CombatBehaviorFindAttackLocation {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class BSPathingRequest;

class CombatPathingGoalPolicyFindAttackLocation;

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

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VBSPathingRequest@@@@)
template <>
struct BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest> : public IBSTCreator<BSPathingRequest> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VBSPathingRequest@@@@V?$BSTSmartPointerPathingFactoryManager@VBSPathingRequest@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>> : public BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathingRequestGeneric_CombatBehaviorFindAttackLocation

// @f4 0x14110f0b0
namespace ns_AutoRegisterPathBuilderFactory_scalar_deleting_dtor_CombatPathingGoalPolicyFindAttackLocation {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatPathingGoalPolicyFindAttackLocation;

class CombatPathingSearchPolicyStandard;

template <class T0, class T1> class AutoRegisterPathBuilderFactory;

template <class T0, class T1> class CombatPathingRequestGeneric;

// src: RTTI (.?AV?$AutoRegisterPathBuilderFactory@V?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathingRequestBuilder@@@@)
template <>
class AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathingRequestBuilder> : public CombatPathingRequestBuilder {
public:
    virtual ~AutoRegisterPathBuilderFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathingRequestBuilder>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathingRequestBuilder>* object, unsigned int flags)
{
    object->AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathingRequestBuilder>::~AutoRegisterPathBuilderFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterPathBuilderFactory_scalar_deleting_dtor_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x14110f100
namespace ns_AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_CombatPathingGoalPolicyFindAttackLocation {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class BSPathingRequest;

class CombatPathingGoalPolicyFindAttackLocation;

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

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VBSPathingRequest@@@@)
template <>
struct BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest> : public IBSTCreator<BSPathingRequest> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VBSPathingRequest@@@@V?$BSTSmartPointerPathingFactoryManager@VBSPathingRequest@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>> : public BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@V?$BSTSmartPointerPathingFactoryManager@VBSPathingRequest@@$0EA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AU?$AutoRegisterSmartPtrDerivedPathingType@V?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VBSPathingRequest@@$0EA@@@)
template <>
struct AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest, 64> : public AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>> {
public:
    virtual ~AutoRegisterSmartPtrDerivedPathingType() {}
};

// src: RTTI (slot 0 of AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest, 64>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest, 64>* object, unsigned int flags)
{
    object->AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest, 64>::~AutoRegisterSmartPtrDerivedPathingType();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x14110f150
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorFindAttackLocation {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationLocation;

class CombatPathingGoalPolicyFindAttackLocation;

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

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorFindAttackLocation

// @f4 0x14110f1a0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorFindAttackLocation {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationLocation;

class CombatPathingGoalPolicyFindAttackLocation;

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

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorFindAttackLocation

// @f4 0x14110f1f0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatCoveredPath_CombatBehaviorFindAttackLocation {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationLocation;

class CombatPathingGoalPolicyFindAttackLocation;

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

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatCoveredPath_CombatBehaviorFindAttackLocation

// @f4 0x14110f240
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatBehaviorFindAttackLocation {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationLocation;

class CombatPathingGoalPolicyFindAttackLocation;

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

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatBehaviorFindAttackLocation

// @f4 0x14110f290
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathingRequestGeneric_CombatPathingGoalPolicyFindAttackLocation {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class BSPathingRequest;

class CombatPathingGoalPolicyFindAttackLocation;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathingRequestGeneric;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VBSPathingRequest@@@@)
template <>
struct IBSTCreator<BSPathingRequest> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VBSPathingRequest@@@@)
template <>
struct BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest> : public IBSTCreator<BSPathingRequest> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathingRequestGeneric_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x14110f2e0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_CombatNavmeshSearchNode {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_CombatNavmeshSearchNode(void** self, uint32_t flags) {
    self[6] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_CombatNavmeshSearchNode

// @f4 0x14110f330
namespace ns_CombatBehaviorTreeCreateContextNode_scalar_deleting_dtor_CombatBehaviorContextFindAttackLocation {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorContextFindAttackLocation;

template <class T> class CombatBehaviorTreeCreateContextNode;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeCreateContextNode<CombatBehaviorContextFindAttackLocation>* object);  // CombatBehaviorTreeCreateContextNode<CombatBehaviorContextFindAttackLocation>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeCreateContextNode<CombatBehaviorContextFindAttackLocation>'s vtable, .?AV?$CombatBehaviorTreeCreateContextNode@VCombatBehaviorContextFindAttackLocation@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeCreateContextNode<CombatBehaviorContextFindAttackLocation>* object, unsigned int flags)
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
}   // namespace ns_CombatBehaviorTreeCreateContextNode_scalar_deleting_dtor_CombatBehaviorContextFindAttackLocation

// @f4 0x14110f390
namespace ns_CombatBehaviorTreeNodeObject2_scalar_deleting_dtor_CombatBehaviorSetBlackboardData {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class AITimeStamp;

class CombatBehaviorSetBlackboardData;

template <class T> class CombatBehaviorExpression;

template <class T> class CombatBehaviorFunc;

template <class T0, class T1, class T2> class CombatBehaviorTreeNodeObject2;

template <class T> class CombatBlackboardKey;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject2<CombatBehaviorSetBlackboardData, CombatBlackboardKey<AITimeStamp>*, CombatBehaviorExpression<CombatBehaviorFunc<float (*)()>>>* object);  // CombatBehaviorTreeNodeObject2<CombatBehaviorSetBlackboardData, CombatBlackboardKey<AITimeStamp>*, CombatBehaviorExpression<CombatBehaviorFunc<float (*)()>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject2<CombatBehaviorSetBlackboardData, CombatBlackboardKey<AITimeStamp>*, CombatBehaviorExpression<CombatBehaviorFunc<float (*)()>>>'s vtable, .?AV?$CombatBehaviorTreeNodeObject2@VCombatBehaviorSetBlackboardData@@PEAV?$CombatBlackboardKey@VAITimeStamp@@@@V?$CombatBehaviorExpression@V?$CombatBehaviorFunc@P6AMXZ@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject2<CombatBehaviorSetBlackboardData, CombatBlackboardKey<AITimeStamp>*, CombatBehaviorExpression<CombatBehaviorFunc<float (*)()>>>* object, unsigned int flags)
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
}   // namespace ns_CombatBehaviorTreeNodeObject2_scalar_deleting_dtor_CombatBehaviorSetBlackboardData

// @f4 0x14110f3f0
namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorFindAllyAttackLocation {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorFindAllyAttackLocation;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorFindAllyAttackLocation>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorFindAllyAttackLocation>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorFindAllyAttackLocation>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorFindAllyAttackLocation@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorFindAllyAttackLocation>* object, unsigned int flags)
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
}   // namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorFindAllyAttackLocation

// @f4 0x14110f450
namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorFindAttackLocation {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorFindAttackLocation;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorFindAttackLocation>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorFindAttackLocation>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorFindAttackLocation>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorFindAttackLocation@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorFindAttackLocation>* object, unsigned int flags)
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
}   // namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorFindAttackLocation

// @f4 0x14110f4b0
namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorFindHoldPositionAttackLocation {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorFindHoldPositionAttackLocation;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorFindHoldPositionAttackLocation>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorFindHoldPositionAttackLocation>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorFindHoldPositionAttackLocation>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorFindHoldPositionAttackLocation@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorFindHoldPositionAttackLocation>* object, unsigned int flags)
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
}   // namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorFindHoldPositionAttackLocation

// @f4 0x14110f510
namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorFindLateralAttackLocation {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorFindLateralAttackLocation;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorFindLateralAttackLocation>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorFindLateralAttackLocation>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorFindLateralAttackLocation>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorFindLateralAttackLocation@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorFindLateralAttackLocation>* object, unsigned int flags)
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
}   // namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorFindLateralAttackLocation

// @f4 0x14110f570
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorFindAllyAttackLocation {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorFindAllyAttackLocation;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindAllyAttackLocation>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindAllyAttackLocation>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindAllyAttackLocation>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorFindAllyAttackLocation@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindAllyAttackLocation>* object, unsigned int flags)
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
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorFindAllyAttackLocation

// @f4 0x14110f5d0
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorFindAttackLocation {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorFindAttackLocation;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindAttackLocation>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindAttackLocation>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindAttackLocation>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorFindAttackLocation@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindAttackLocation>* object, unsigned int flags)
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
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorFindAttackLocation

// @f4 0x14110f630
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorFindHoldPositionAttackLocation {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorFindHoldPositionAttackLocation;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindHoldPositionAttackLocation>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindHoldPositionAttackLocation>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindHoldPositionAttackLocation>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorFindHoldPositionAttackLocation@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindHoldPositionAttackLocation>* object, unsigned int flags)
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
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorFindHoldPositionAttackLocation

// @f4 0x14110f690
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorFindLateralAttackLocation {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorFindLateralAttackLocation;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindLateralAttackLocation>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindLateralAttackLocation>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindLateralAttackLocation>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorFindLateralAttackLocation@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindLateralAttackLocation>* object, unsigned int flags)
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
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorFindLateralAttackLocation

// @f4 0x14110f6f0
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorSetBlackboardData {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorSetBlackboardData;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorSetBlackboardData>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorSetBlackboardData>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorSetBlackboardData>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorSetBlackboardData@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorSetBlackboardData>* object, unsigned int flags)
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
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorSetBlackboardData

// @f4 0x14110f750
namespace ns_CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathingGoalPolicyFindAttackLocation_CombatPathingSearchPolicyTunnel {
// Deleting destructor: destroys the member at +0x1D0, runs the base destructor and, when bit 0 of the flags is set,
// frees the object to the game heap; returns the object.

struct MemoryManager
{
	void MemoryManager_UpdateInitState(int32_t* a_state);
	void MemoryManager_Deallocate(void* a_memory, bool a_aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

struct Member1D0
{
	void CombatPathingGoalPolicyFindAttackLocation_dtor();
};

struct Object
{
	Object* CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathingGoalPolicyFindAttackLocation_CombatPathingSearchPolicyTunnel(uint32_t a_flags);
	void CombatNavmeshSearch_dtor();

	uint64_t unk000;  // 000
	uint64_t unk008;  // 008
	uint64_t unk010;  // 010
	uint64_t unk018;  // 018
	uint64_t unk020;  // 020
	uint64_t unk028;  // 028
	uint64_t unk030;  // 030
	uint64_t unk038;  // 038
	uint64_t unk040;  // 040
	uint64_t unk048;  // 048
	uint64_t unk050;  // 050
	uint64_t unk058;  // 058
	uint64_t unk060;  // 060
	uint64_t unk068;  // 068
	uint64_t unk070;  // 070
	uint64_t unk078;  // 078
	uint64_t unk080;  // 080
	uint64_t unk088;  // 088
	uint64_t unk090;  // 090
	uint64_t unk098;  // 098
	uint64_t unk0A0;  // 0A0
	uint64_t unk0A8;  // 0A8
	uint64_t unk0B0;  // 0B0
	uint64_t unk0B8;  // 0B8
	uint64_t unk0C0;  // 0C0
	uint64_t unk0C8;  // 0C8
	uint64_t unk0D0;  // 0D0
	uint64_t unk0D8;  // 0D8
	uint64_t unk0E0;  // 0E0
	uint64_t unk0E8;  // 0E8
	uint64_t unk0F0;  // 0F0
	uint64_t unk0F8;  // 0F8
	uint64_t unk100;  // 100
	uint64_t unk108;  // 108
	uint64_t unk110;  // 110
	uint64_t unk118;  // 118
	uint64_t unk120;  // 120
	uint64_t unk128;  // 128
	uint64_t unk130;  // 130
	uint64_t unk138;  // 138
	uint64_t unk140;  // 140
	uint64_t unk148;  // 148
	uint64_t unk150;  // 150
	uint64_t unk158;  // 158
	uint64_t unk160;  // 160
	uint64_t unk168;  // 168
	uint64_t unk170;  // 170
	uint64_t unk178;  // 178
	uint64_t unk180;  // 180
	uint64_t unk188;  // 188
	uint64_t unk190;  // 190
	uint64_t unk198;  // 198
	uint64_t unk1A0;  // 1A0
	uint64_t unk1A8;  // 1A8
	uint64_t unk1B0;  // 1B0
	uint64_t unk1B8;  // 1B8
	uint64_t unk1C0;  // 1C0
	uint64_t unk1C8;  // 1C8
	Member1D0 unk1D0;  // 1D0
};

Object* Object::CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathingGoalPolicyFindAttackLocation_CombatPathingSearchPolicyTunnel(uint32_t a_flags)
{
	unk1D0.CombatPathingGoalPolicyFindAttackLocation_dtor();
	CombatNavmeshSearch_dtor();
	if (a_flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.MemoryManager_Deallocate(this, false);
	}
	return this;
}
}   // namespace ns_CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathingGoalPolicyFindAttackLocation_CombatPathingSearchPolicyTunnel

// @f4 0x14110f7c0
namespace ns_CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathingGoalPolicyFindAttackLocation_CombatPathingSearchPolicyStandard {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline MemoryManager* GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return &MemoryManager_Instance_cbuffer;
}

struct Object {
    uint8_t unk000[0x1d0];
    uint8_t member[0x8];
};

void CombatPathingGoalPolicyFindAttackLocation_dtor(void* member);
void CombatNavmeshSearch_dtor(Object* object);

// Deleting destructor: destroys the member and the base part, then frees the object when asked to.
Object* CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathingGoalPolicyFindAttackLocation_CombatPathingSearchPolicyStandard(Object* object, uint32_t flags)
{
    CombatPathingGoalPolicyFindAttackLocation_dtor(object->member);
    CombatNavmeshSearch_dtor(object);
    if (flags & 1)
        MemoryManager_Deallocate(GetMemoryManager(), object, false);
    return object;
}
}   // namespace ns_CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathingGoalPolicyFindAttackLocation_CombatPathingSearchPolicyStandard

// @f4 0x14110f830
namespace ns_CombatNavmeshSearchTunnel_scalar_deleting_dtor_CombatPathingGoalPolicyFindAttackLocation {
void CombatPathingGoalPolicyFindAttackLocation_dtor(void* subobject);
void CombatNavmeshSearch_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI CombatNavmeshSearchTunnelOfCombatPathingGoalPolicyFindAttackLocation; REASONED; destroys the object and conditionally releases its storage.
void* DeleteCombatNavmeshSearchTunnelOfCombatPathingGoalPolicyFindAttackLocation(void* object, uint32_t flags) {
    CombatPathingGoalPolicyFindAttackLocation_dtor(static_cast<unsigned char*>(object) + 0x1d0);
    CombatNavmeshSearch_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_CombatNavmeshSearchTunnel_scalar_deleting_dtor_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x14110f8a0
namespace ns_CombatPathBuilderT_scalar_deleting_dtor_CombatPathingGoalPolicyFindAttackLocation {
struct HeapManager;
extern HeapManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(HeapManager* heap, int* state);
void MemoryManager_Deallocate(HeapManager* heap, void* block, bool aligned);

struct Member80;
void CombatRayCastPath_dtor(Member80* member);

struct Object
{
    void CombatPathBuilder_dtor();
    Object* CombatPathBuilderT_scalar_deleting_dtor_CombatPathingGoalPolicyFindAttackLocation(uint32_t flags);
};

// Scalar deleting destructor: destroys the member at +0x80, runs the base destructor, and frees the
// block when bit 0 of the flags is set.
Object* Object::CombatPathBuilderT_scalar_deleting_dtor_CombatPathingGoalPolicyFindAttackLocation(uint32_t flags)
{
    CombatRayCastPath_dtor(reinterpret_cast<Member80*>(reinterpret_cast<uint8_t*>(this) + 0x80));
    CombatPathBuilder_dtor();
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_CombatPathBuilderT_scalar_deleting_dtor_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x14110f910
namespace ns_CombatPathT_scalar_deleting_dtor_CombatSharedPathT_CombatCoveredPath_CombatBehaviorFindAttackLocation {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>.  src: RTTI
struct CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicyFindAttackLocation_SearchPolicyStandard_DestinationLocation {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0xb8];
    CombatPathRefObject* sharedData;
    char request[8];
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@6B@
extern const void* const CombatPathT_vftable_17[];
void CombatPath_Fail(CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicyFindAttackLocation_SearchPolicyStandard_DestinationLocation* path);
void CombatPathingGoalPolicyFindAttackLocation_dtor(void* request);
void CombatSharedPathT_CombatCoveredPath_dtor(CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicyFindAttackLocation_SearchPolicyStandard_DestinationLocation* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicyFindAttackLocation_SearchPolicyStandard_DestinationLocation* CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicyFindAttackLocation_SearchPolicyStandard_DestinationLocation_ScalarDeletingDestructor(CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicyFindAttackLocation_SearchPolicyStandard_DestinationLocation* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_17;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathingGoalPolicyFindAttackLocation_dtor(path->request);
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
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatSharedPathT_CombatCoveredPath_CombatBehaviorFindAttackLocation

// @f4 0x14110f9b0
namespace ns_CombatPathT_scalar_deleting_dtor_CombatSharedPathT_CombatPath_CombatBehaviorFindAttackLocation {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>.  src: RTTI
struct CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicyFindAttackLocation_SearchPolicyStandard_DestinationLocation {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x80];
    CombatPathRefObject* sharedData;
    char request[8];
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@6B@
extern const void* const CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation[];
void CombatPath_Fail(CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicyFindAttackLocation_SearchPolicyStandard_DestinationLocation* path);
void CombatPathingGoalPolicyFindAttackLocation_dtor(void* request);
void CombatSharedPathT_CombatPath_dtor_CombatPath(CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicyFindAttackLocation_SearchPolicyStandard_DestinationLocation* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicyFindAttackLocation_SearchPolicyStandard_DestinationLocation* CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicyFindAttackLocation_SearchPolicyStandard_DestinationLocation_ScalarDeletingDestructor(CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicyFindAttackLocation_SearchPolicyStandard_DestinationLocation* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathingGoalPolicyFindAttackLocation_dtor(path->request);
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
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatSharedPathT_CombatPath_CombatBehaviorFindAttackLocation

// @f4 0x14110fa50
namespace ns_CombatPathT_scalar_deleting_dtor_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>.  src: RTTI
struct CombatPathT_CoveredPath_RequestGeneric_GoalPolicyFindAttackLocation_SearchPolicyStandard_DestinationLocation {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x60];
    CombatPathRefObject* sharedData;
    char request[8];
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@6B@
extern const void* const CombatPathT_vftable_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation[];
void CombatPath_Fail(CombatPathT_CoveredPath_RequestGeneric_GoalPolicyFindAttackLocation_SearchPolicyStandard_DestinationLocation* path);
void CombatPathingGoalPolicyFindAttackLocation_dtor(void* request);
void CombatCoveredPath_dtor(CombatPathT_CoveredPath_RequestGeneric_GoalPolicyFindAttackLocation_SearchPolicyStandard_DestinationLocation* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_CoveredPath_RequestGeneric_GoalPolicyFindAttackLocation_SearchPolicyStandard_DestinationLocation* CombatPathT_CoveredPath_RequestGeneric_GoalPolicyFindAttackLocation_SearchPolicyStandard_DestinationLocation_ScalarDeletingDestructor(CombatPathT_CoveredPath_RequestGeneric_GoalPolicyFindAttackLocation_SearchPolicyStandard_DestinationLocation* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathingGoalPolicyFindAttackLocation_dtor(path->request);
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
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x14110faf0
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>.  src: RTTI
struct CombatPathT_Path_RequestGeneric_GoalPolicyFindAttackLocation_SearchPolicyStandard_DestinationLocation {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x28];
    CombatPathRefObject* sharedData;
    char request[8];
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@6B@
extern const void* const CombatPathT_vftable_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation[];
void CombatPath_Fail(CombatPathT_Path_RequestGeneric_GoalPolicyFindAttackLocation_SearchPolicyStandard_DestinationLocation* path);
void CombatPathingGoalPolicyFindAttackLocation_dtor(void* request);
void CombatPath_dtor(CombatPathT_Path_RequestGeneric_GoalPolicyFindAttackLocation_SearchPolicyStandard_DestinationLocation* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_Path_RequestGeneric_GoalPolicyFindAttackLocation_SearchPolicyStandard_DestinationLocation* CombatPathT_Path_RequestGeneric_GoalPolicyFindAttackLocation_SearchPolicyStandard_DestinationLocation_ScalarDeletingDestructor(CombatPathT_Path_RequestGeneric_GoalPolicyFindAttackLocation_SearchPolicyStandard_DestinationLocation* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathingGoalPolicyFindAttackLocation_dtor(path->request);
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
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x14110fb90
namespace ns_CombatPathingRequestGeneric_scalar_deleting_dtor_CombatPathingGoalPolicyFindAttackLocation {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct CombatPathingGoalPolicyFindAttackLocation
{
	char data[0x8];
};

struct Object
{
	char pad00[0x168];
	CombatPathingGoalPolicyFindAttackLocation k168;
};
void CombatPathingGoalPolicyFindAttackLocation_dtor(void* apThis);
void CombatPathingRequest_dtor(Object* apThis);

Object* CombatPathingRequestGeneric_scalar_deleting_dtor_CombatPathingGoalPolicyFindAttackLocation(Object* apThis, unsigned int auiFlags)
{
	CombatPathingGoalPolicyFindAttackLocation_dtor(&apThis->k168);
	CombatPathingRequest_dtor(apThis);
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_CombatPathingRequestGeneric_scalar_deleting_dtor_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x14110fc00
namespace ns_CombatBehaviorContextFindAttackLocation_scalar_deleting_dtor {
// src: PC_PDB_2019 0x14110fc00
// Game/AI/Combat/CombatBehaviorFindAttackLocation.cpp: CombatBehaviorContextFindAttackLocation::`scalar deleting destructor'

class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void Deallocate(void* pvMem, bool bAligned);

protected:
    static void UpdateInitState(char* pcInstance, unsigned int* puiState);
};

// The global memory manager and its initialization state.
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// A BSTArray<CombatStaticBlackboardMemberBase*>.
struct CombatStaticBlackboardMemberArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
    CombatStaticBlackboardMemberBase* GetAt(unsigned int uiIndex) const { return static_cast<CombatStaticBlackboardMemberBase**>(data)[uiIndex]; }
};

// BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<
//     CombatBehaviorContextFindAttackLocation, CombatBehaviorContextBase>>>::QInstance
CombatStaticBlackboardMemberArray* BSTSingletonImplicit_QInstance_CombatBehaviorContextFindAttackLocation();

template <class T>
class CombatBehaviorContext
{
public:
    ~CombatBehaviorContext()
    {
        CombatStaticBlackboardMemberArray* pArray = BSTSingletonImplicit_QInstance_CombatBehaviorContextFindAttackLocation();
        if (pArray->size)
        {
            for (unsigned int i = 0; i < pArray->size; ++i)
            {
                CombatStaticBlackboardMemberBase* pMember = pArray->GetAt(i);
                pMember->Destruct(this + pMember->uiOffset);
            }
        }
    }
};

class CombatBehaviorContextFindAttackLocation : public CombatBehaviorContext<CombatBehaviorContextFindAttackLocation>
{
};

void* CombatBehaviorContextFindAttackLocation_scalar_deleting_dtor(CombatBehaviorContextFindAttackLocation* pContext, unsigned int uiFlags)
{
    pContext->~CombatBehaviorContextFindAttackLocation();
    if (uiFlags & 1)
        MemoryManager::GetSingleton().Deallocate(pContext, false);
    return pContext;
}
}   // namespace ns_CombatBehaviorContextFindAttackLocation_scalar_deleting_dtor

// @f4 0x14110fca0
namespace ns_CombatBehaviorFindAllyAttackLocation_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* CombatBehaviorFindAllyAttackLocation_scalar_deleting_dtor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_CombatBehaviorFindAllyAttackLocation_scalar_deleting_dtor

// @f4 0x14110fd10
namespace ns_CombatBehaviorFindAttackLocation_scalar_deleting_dtor {
struct CombatBehaviorFindAttackLocation;
struct CombatAimController;
struct CombatPath;

struct CombatBehaviorFindAttackLocation
{
    CombatPath* spPath_m_pObject; // +0x0
    CombatAimController* spAimController_m_pObject; // +0x8
};

struct CombatAimController
{
    virtual void vf0();
    virtual void DeleteThis(int);
    int m_uiRefCount; // +0x8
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

void* CombatBehaviorFindAttackLocation_scalar_deleting_dtor(CombatBehaviorFindAttackLocation* apArg1, int apArg2)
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
}   // namespace ns_CombatBehaviorFindAttackLocation_scalar_deleting_dtor

// @f4 0x14110fda0
namespace ns_CombatBehaviorFindHoldPositionAttackLocation_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* CombatBehaviorFindHoldPositionAttackLocation_scalar_deleting_dtor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_CombatBehaviorFindHoldPositionAttackLocation_scalar_deleting_dtor

// @f4 0x14110fe10
namespace ns_CombatBehaviorFindLateralAttackLocation_scalar_deleting_dtor {
struct CombatBehaviorFindLateralAttackLocation;
struct CombatAimController;
struct CombatPath;

struct CombatBehaviorFindLateralAttackLocation
{
    CombatPath* spPath_m_pObject; // +0x0
    CombatAimController* spAimController_m_pObject; // +0x8
};

struct CombatAimController
{
    virtual void vf0();
    virtual void DeleteThis(int);
    int m_uiRefCount; // +0x8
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

void* CombatBehaviorFindLateralAttackLocation_scalar_deleting_dtor(CombatBehaviorFindLateralAttackLocation* apArg1, int apArg2)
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
}   // namespace ns_CombatBehaviorFindLateralAttackLocation_scalar_deleting_dtor

// @f4 0x14110fea0  game/ai/combat/CombatBehaviorContext.inl:23
namespace ns_CombatBehaviorContext_CombatBehaviorContextFindAttackLocation_Abort {
struct ThreadState {
    uint64_t unk000; uint64_t unk008; uint64_t unk010; uint64_t unk018;
    uint64_t unk020; uint64_t unk028; uint64_t unk030; uint64_t unk038;
    uint64_t unk040; uint64_t unk048; uint64_t unk050; uint64_t unk058;
    uint64_t unk060; uint64_t unk068; uint64_t unk070; uint64_t unk078;
    uint64_t unk080; uint64_t unk088; uint64_t unk090; uint64_t unk098;
    uint64_t unk0a0; uint64_t unk0a8; uint64_t unk0b0; uint64_t unk0b8;
    uint64_t unk0c0; uint64_t unk0c8; uint64_t unk0d0; uint64_t unk0d8;
    uint64_t unk0e0; uint64_t unk0e8; uint64_t unk0f0; uint64_t unk0f8;
    uint64_t unk100; uint64_t unk108; uint64_t unk110; uint64_t unk118;
    uint64_t unk120; uint64_t unk128; uint64_t unk130; uint64_t unk138;
    uint64_t unk140;
    uint32_t state;   // 0x148
    uint32_t unk14c;  // 0x14c
    uint32_t flags;   // 0x150
    uint32_t unk154; uint32_t unk158; uint32_t unk15c;  // 0x154..0x15f
    ThreadState* dependent;  // 0x160
};

extern __declspec(thread) ThreadState* CombatBehaviorController_pCurrentThread;
extern "C" void CombatBehaviorContext_CombatBehaviorContextFindAttackLocation_Fail(void* arg);

void CombatBehaviorContext_CombatBehaviorContextFindAttackLocation_Abort(void* arg)
{
    ThreadState* state = CombatBehaviorController_pCurrentThread;
    if (state->state == 2) {
        uint32_t flags = state->flags;
        bool active = (flags >> 3) & 1u;
        if (active) {
            ThreadState* dependent = state->dependent;
            if (!dependent || dependent->state != 2) {
                state->state = 0;
                flags &= ~8u;
                state->flags = flags;
            }
        }
    }
    CombatBehaviorContext_CombatBehaviorContextFindAttackLocation_Fail(arg);
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextFindAttackLocation_Abort

// @f4 0x14110ff10  game/ai/combat/CombatBehaviorTreeNode.inl:287
namespace ns_CombatBehaviorTreeCreateContextNode_Abort_CombatBehaviorContextFindAttackLocation {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorContext_CombatBehaviorContextFindAttackLocation_Abort(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeCreateContextNode_Abort_CombatBehaviorContextFindAttackLocation(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeCreateContextNode_Abort_CombatBehaviorContextFindAttackLocation(BehaviorThread* apThread)
{
    CombatBehaviorContext_CombatBehaviorContextFindAttackLocation_Abort(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_Abort_CombatBehaviorContextFindAttackLocation

// @f4 0x14110ff20  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_Abort_CombatBehaviorFindAllyAttackLocation {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorFindAllyAttackLocation;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindAllyAttackLocation>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindAllyAttackLocation>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Abort_CombatBehaviorFindAllyAttackLocation

// @f4 0x14110ff50  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindAttackLocation_Abort {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorFindAttackLocation;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindAttackLocation>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindAttackLocation>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindAttackLocation_Abort

// @f4 0x14110ff80  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_Abort_CombatBehaviorFindHoldPositionAttackLocation {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorFindHoldPositionAttackLocation;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindHoldPositionAttackLocation>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindHoldPositionAttackLocation>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Abort_CombatBehaviorFindHoldPositionAttackLocation

// @f4 0x14110ffb0  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_Abort_CombatBehaviorFindLateralAttackLocation {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorFindLateralAttackLocation;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindLateralAttackLocation>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindLateralAttackLocation>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Abort_CombatBehaviorFindLateralAttackLocation

// @f4 0x14110ffe0  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSetBlackboardData_Abort {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorSetBlackboardData;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorSetBlackboardData>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorSetBlackboardData>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSetBlackboardData_Abort

// @f4 0x141110010  bssystem/BSTSmartPointer.h:416
namespace ns_BSTSmartPointerIntrusiveRefCount_Acquire_CombatPathingGoalPolicyFindAttackLocation {
extern "C" long _InterlockedIncrement(long volatile*);
struct Obj {
    char m_pad_0x0[0x8];
    long m_refs;
};

Obj* BSTSmartPointerIntrusiveRefCount_Acquire_CombatPathingGoalPolicyFindAttackLocation(Obj* apPtr) { if (apPtr) _InterlockedIncrement(&apPtr->m_refs); return apPtr; }
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_Acquire_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x141110bb0  game/ai/combat/CombatPathBuilder.inl:229
namespace ns_CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicyFindAttackLocation_CombatPathingSearchPolicyTunnel {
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
void CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicyFindAttackLocation_CombatPathingSearchPolicyTunnel(Handler* handler, Container* arStartNodeArray)
{
    for (Element& element : arStartNodeArray->elements)
        handler->process(&element, 0.0f);
}
}   // namespace ns_CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicyFindAttackLocation_CombatPathingSearchPolicyTunnel

// @f4 0x141110c10  game/ai/combat/CombatPathBuilder.inl:229
namespace ns_CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicyFindAttackLocation_CombatPathingSearchPolicyStandard {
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
void CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicyFindAttackLocation_CombatPathingSearchPolicyStandard(Handler* handler, Container* arStartNodeArray)
{
    for (Element& element : arStartNodeArray->elements)
        handler->process(&element, 0.0f);
}
}   // namespace ns_CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicyFindAttackLocation_CombatPathingSearchPolicyStandard

// @f4 0x141110c70  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTTuple_BGSWorldLocation_float_BSScrapArrayAllocator {
struct BSTTupleBGSWorldLocationFloat;  // BSTTuple<BGSWorldLocation,float>
class ScrapHeap;

// BSTArray<BSTTuple<BGSWorldLocation,float>, BSScrapArrayAllocator>
struct BSTTupleBGSWorldLocationFloatArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleBGSWorldLocationFloatArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 32  /* sizeof(BSTTuple<BGSWorldLocation,float>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BSTTuple_BGSWorldLocation_float_BSScrapArrayAllocator

// @f4 0x141110cb0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_CombatNavmeshSearchNode {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_CombatNavmeshSearchNode(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 56;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_CombatNavmeshSearchNode

// @f4 0x141110fc0  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatBehaviorFindAttackLocation {
// src: reasoned name

void* CombatPathRequest_Build_CombatPathingGoalPolicyFindAttackLocation(void*, void*);

void* CombatPathT_BuildPath_CombatBehaviorFindAttackLocation(char* rcx)
{
    return CombatPathRequest_Build_CombatPathingGoalPolicyFindAttackLocation(rcx + 208, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatBehaviorFindAttackLocation

// @f4 0x141110fd0  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation {
// src: reasoned name

void* CombatPathRequest_Build_CombatPathingGoalPolicyFindAttackLocation(void*, void*);

void* CombatPathT_BuildPath_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation(char* rcx)
{
    return CombatPathRequest_Build_CombatPathingGoalPolicyFindAttackLocation(rcx + 152, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x141110fe0  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation {
// src: reasoned name

void* CombatPathRequest_Build_CombatPathingGoalPolicyFindAttackLocation(void*, void*);

void* CombatPathT_BuildPath_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation(char* rcx)
{
    return CombatPathRequest_Build_CombatPathingGoalPolicyFindAttackLocation(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x141110ff0  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation {
// src: reasoned name

void* CombatPathRequest_Build_CombatPathingGoalPolicyFindAttackLocation(void*, void*);

void* CombatPathT_BuildPath_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation(char* rcx)
{
    return CombatPathRequest_Build_CombatPathingGoalPolicyFindAttackLocation(rcx + 64, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x141111000  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTTuple_BGSWorldLocation_float_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_BSTTuple_BGSWorldLocation_float_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_BSTTuple_BGSWorldLocation_float_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_BSTTuple_BGSWorldLocation_float_BSScrapArrayAllocator_Clear

// @f4 0x141111030  game/ai/combat/CombatPath.h:295
namespace ns_CombatPathRequest_CloneRequest_CombatPathingGoalPolicyFindAttackLocation {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
void* CombatPathingRequestGeneric_ctor_CombatBehaviorFindAttackLocation_2(void* mem);
}

struct CombatPathingRequest {
    virtual void DeleteThis(uint32_t flags);
    virtual void v1();
    virtual void Attach(CombatPathingRequest* other);
    long uiRefCount;
};

struct Ptr {
    CombatPathingRequest* ptr;
    CombatPathingRequest* Assign(CombatPathingRequest* rhs) {
        CombatPathingRequest* old = ptr;
        if (rhs != old) {
            if (rhs) _InterlockedIncrement(&rhs->uiRefCount);
            ptr = rhs;
            if (old && _InterlockedDecrement(&old->uiRefCount) == 0) {
                old->DeleteThis(1);
            }
        }
        return ptr;
    }
};

// Allocates a child object of size 0x218, attaches it, and updates the pointer.
// src: reasoned name
CombatPathingRequest* AttachNewChild(Ptr* self) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x218, 0, false);
    CombatPathingRequest* obj = mem ? (CombatPathingRequest*)CombatPathingRequestGeneric_ctor_CombatBehaviorFindAttackLocation_2(mem) : 0;
    self->ptr->Attach(obj);
    return self->Assign(obj);
}
}   // namespace ns_CombatPathRequest_CloneRequest_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x141111100  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatBehaviorFindAttackLocation {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void CombatPathRequest_CloneRequest_CombatPathingGoalPolicyFindAttackLocation(void*);

void CombatPathT_CloneRequest_CombatBehaviorFindAttackLocation(Object* apArg1)
{
    CombatPathRequest_CloneRequest_CombatPathingGoalPolicyFindAttackLocation(&apArg1->md0);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatBehaviorFindAttackLocation

// @f4 0x141111110  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void CombatPathRequest_CloneRequest_CombatPathingGoalPolicyFindAttackLocation(void*);

void CombatPathT_CloneRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation(Object* apArg1)
{
    CombatPathRequest_CloneRequest_CombatPathingGoalPolicyFindAttackLocation(&apArg1->m98);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x141111120  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void CombatPathRequest_CloneRequest_CombatPathingGoalPolicyFindAttackLocation(void*);

void CombatPathT_CloneRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation(Object* apArg1)
{
    CombatPathRequest_CloneRequest_CombatPathingGoalPolicyFindAttackLocation(&apArg1->m78);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x141111130  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void CombatPathRequest_CloneRequest_CombatPathingGoalPolicyFindAttackLocation(void*);

void CombatPathT_CloneRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation(Object* apArg1)
{
    CombatPathRequest_CloneRequest_CombatPathingGoalPolicyFindAttackLocation(&apArg1->m40);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x141111140  bscore/BSTScatterTable.h:209
namespace ns_BSTScatterTableKernel_ConstructEntry_CombatNavmeshSearchNode {
struct SoundManager;
struct SoundSource;

struct NiPoint3
{
    float x;
    float y;
    float z;

    void CopyFrom(const NiPoint3& source)
    {
        x = source.x;
        y = source.y;
        z = source.z;
    }
};

struct CombatNavmeshSearchNode
{
    SoundSource* pNavMesh;
    uint16_t usTriangle;
    uint32_t positionFlags;
    NiPoint3 position;
    uint32_t playbackContext;
    uint32_t fDistance;
    uint16_t usUserData;
    uint8_t ucGoalIndex;
    uint8_t Flags;

    void CopyFrom(const CombatNavmeshSearchNode& settings)
    {
        pNavMesh = settings.pNavMesh;
        usTriangle = settings.usTriangle;
        position.CopyFrom(settings.position);
        fDistance = settings.fDistance;
        usUserData = settings.usUserData;
        ucGoalIndex = settings.ucGoalIndex;
        Flags = settings.Flags;
    }
};

struct SoundRequest
{
    uint32_t id;
    CombatNavmeshSearchNode data;
    SoundManager* manager;
};

void BSTScatterTableKernel_ConstructEntry_CombatNavmeshSearchNode(SoundRequest* apEntry, SoundManager* apNext, const uint32_t& aKey,
                   const CombatNavmeshSearchNode& aValue)
{
    if (apEntry)
    {
        apEntry->id = aKey;
        apEntry->data.CopyFrom(aValue);
        apEntry->manager = apNext;
    }
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_CombatNavmeshSearchNode

// @f4 0x1411111a0  game/ai/combat/combatpathingrequestgeneric.inl:14
namespace ns_CombatPathingRequestGeneric_CopyTo_CombatPathingGoalPolicyFindAttackLocation {

template <class T>
class NiPointer
{
public:
	NiPointer& operator=(T* a_object)
	{
		T* old = m_object;
		if (old != a_object) {
			if (a_object) {
				a_object->IncRefCount();
			}
			m_object = a_object;
			if (old) {
				old->DecRefCount();
			}
		}
		return *this;
	}

	T* m_object;
};


// The part of the record that CombatPathingRequest_CopyTo copies.
struct RecordBase
{
	void* m_unk00;  // 00
	void* m_unk08;  // 08
	void* m_unk10;  // 10
	void* m_unk18;  // 18
	void* m_unk20;  // 20
	void* m_unk28;  // 28
	void* m_unk30;  // 30
	void* m_unk38;  // 38
	void* m_unk40;  // 40
	void* m_unk48;  // 48
	void* m_unk50;  // 50
	void* m_unk58;  // 58
	void* m_unk60;  // 60
	void* m_unk68;  // 68
	void* m_unk70;  // 70
	void* m_unk78;  // 78
	void* m_unk80;  // 80
	void* m_unk88;  // 88
	void* m_unk90;  // 90
	void* m_unk98;  // 98
	void* m_unkA0;  // A0
	void* m_unkA8;  // A8
	void* m_unkB0;  // B0
	void* m_unkB8;  // B8
	void* m_unkC0;  // C0
	void* m_unkC8;  // C8
	void* m_unkD0;  // D0
	void* m_unkD8;  // D8
	void* m_unkE0;  // E0
	void* m_unkE8;  // E8
	void* m_unkF0;  // F0
	void* m_unkF8;  // F8
	void* m_unk100;  // 100
	void* m_unk108;  // 108
	void* m_unk110;  // 110
	void* m_unk118;  // 118
	void* m_unk120;  // 120
	void* m_unk128;  // 128
	void* m_unk130;  // 130
	void* m_unk138;  // 138
	void* m_unk140;  // 140
	void* m_unk148;  // 148
	void* m_unk150;  // 150
	void* m_unk158;  // 158
	void* m_unk160;  // 160

	void CombatPathingRequest_CopyTo(RecordBase* a_destination) const;
};

// Copies this record into another: the base part, then the fields this level adds (the object pointer as a
// counted assignment, written out: old pointer first).
struct CopiedRecord : RecordBase
{
	void*                  m_value168;  // 168
	void*                  m_unk170;  // 170
	void*                  m_unk178;  // 178
	void*                  m_unk180;  // 180
	void*                  m_unk188;  // 188
	NiPointer<NiRefObject> m_object;    // 190
	void*                  m_value198;  // 198
	void*                  m_value1A0;  // 1A0
	void*                  m_unk1A8;  // 1A8
	void*                  m_unk1B0;  // 1B0
	void*                  m_unk1B8;  // 1B8
	void*                  m_unk1C0;  // 1C0
	void*                  m_unk1C8;  // 1C8
	void*                  m_unk1D0;  // 1D0
	void*                  m_unk1D8;  // 1D8
	void*                  m_unk1E0;  // 1E0
	void*                  m_unk1E8;  // 1E8
	void*                  m_unk1F0;  // 1F0
	void*                  m_unk1F8;  // 1F8
	void*                  m_value200;  // 200
	void*                  m_value208;  // 208
	void*                  m_value210;  // 210

	void CombatPathingRequestGeneric_CopyTo_CombatPathingGoalPolicyFindAttackLocation(CopiedRecord* a_destination) const;
};

void CopiedRecord::CombatPathingRequestGeneric_CopyTo_CombatPathingGoalPolicyFindAttackLocation(CopiedRecord* apRequest) const
{
	RecordBase::CombatPathingRequest_CopyTo(apRequest);
	apRequest->m_value168 = m_value168;
	NiPointer<NiRefObject>& target = apRequest->m_object;
	NiRefObject* old = target.m_object;
	NiRefObject* object = m_object.m_object;
	if (old != object) {
		if (object) {
			object->IncRefCount();
		}
		target.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
	apRequest->m_value198 = m_value198;
	apRequest->m_value1A0 = m_value1A0;
	apRequest->m_value200 = m_value200;
	apRequest->m_value208 = m_value208;
	apRequest->m_value210 = m_value210;
}
}   // namespace ns_CombatPathingRequestGeneric_CopyTo_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x141111250  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorFindAttackLocation {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed


void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatBehaviorFindAttackLocation_2(void* memory);  // CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x1a8, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatBehaviorFindAttackLocation_2(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorFindAttackLocation

// @f4 0x1411112a0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorFindAttackLocation {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed


class CombatPath;


void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatBehaviorFindAttackLocation_4(void* memory);  // CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x170, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatBehaviorFindAttackLocation_4(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorFindAttackLocation

// @f4 0x1411112f0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatCoveredPath_CombatBehaviorFindAttackLocation {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed


void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatBehaviorFindAttackLocation_6(void* memory);  // CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x150, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatBehaviorFindAttackLocation_6(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatCoveredPath_CombatBehaviorFindAttackLocation

// @f4 0x141111340  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed


class CombatPath;


void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatBehaviorFindAttackLocation_8(void* memory);  // CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x118, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatBehaviorFindAttackLocation_8(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x141111390  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathingRequestGeneric_CombatPathingGoalPolicyFindAttackLocation {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed


template <class T0, class T1> class CombatPathingRequestGeneric;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
BSPathingRequest* CombatPathingRequestGeneric_ctor_CombatBehaviorFindAttackLocation_2(void* memory);  // CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest>'s vtable, shared by the factory classes built on it). Makes a new CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard> on the
// engine heap for this creator.
BSPathingRequest* Create(BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x218, 0, false);
    if (memory) {
        return CombatPathingRequestGeneric_ctor_CombatBehaviorFindAttackLocation_2(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathingRequestGeneric_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x1411113e0  game/ai/combat/combatpathingrequestgeneric.h:63
namespace ns_CombatPathingRequestGeneric_CreateBuilder_CombatPathingGoalPolicyFindAttackLocation {
class CombatPathBuilder;
class BSPathingSolution;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCountPolicy> class BSTSmartPointer;
typedef BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> PathingSolutionPtr;

class CombatPathingGoalPolicyFindAttackLocation;
class CombatPathingSearchPolicyStandard;

template <class GoalPolicy, class SearchPolicy> class CombatPathingRequestGeneric {
public:
    virtual CombatPathBuilder* CreateBuilder(const PathingSolutionPtr& solution);
};

typedef CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard> Request;

namespace CombatPathBuilderUtilities {
    template <class RequestType, class GoalPolicy, class SearchPolicy>
    CombatPathBuilder* CreateBuilder(RequestType* request, const PathingSolutionPtr& solution);
}

extern "C" CombatPathBuilder* CombatPathBuilderUtilities_CreateBuilder_CombatBehaviorFindAttackLocation_2(Request* request, const PathingSolutionPtr& solution);

struct BuilderFlags {
    unsigned int bits;
    bool useStandardGoal() const { return (bits >> 1) & 1; }
    bool finishedBuilding() const { return (bits & 1) != 0; }
};

// src: PC_PDB_2019 0x1411113e0
template <>
CombatPathBuilder* CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>::CreateBuilder(
    const PathingSolutionPtr& arspSolution)
{
    const BuilderFlags& flags = *reinterpret_cast<const BuilderFlags*>(reinterpret_cast<const char*>(this) + 0x144);
    bool standard = flags.useStandardGoal();
    if (standard && !flags.finishedBuilding())
        standard = false;
    if (standard)
        return CombatPathBuilderUtilities_CreateBuilder_CombatBehaviorFindAttackLocation_2(this, arspSolution);
    return CombatPathBuilderUtilities::CreateBuilder<Request, CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>(this, arspSolution);
}
}   // namespace ns_CombatPathingRequestGeneric_CreateBuilder_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x141111400  game/ai/combat/CombatPathBuilder.inl:162
namespace ns_CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyFindAttackLocation {
// CombatPathBuilderT, virtual slot 6: makes the navmesh search for this
// builder. Mode 0 makes the plain search; modes 1-3 make the tunnel search.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
// vtable of CombatNavmeshSearchTunnel<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>
extern char CombatNavmeshSearchTunnel_vftable_CombatPathingGoalPolicyFindAttackLocation;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct CombatPathingRequest
{
    char pad[0x144];
    int Flags;
};

struct PathBuilder_CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyFindAttackLocation
{
    void* vtbl;
    CombatPathingRequest* owner;
};

struct CombatNavmeshSearch
{
    void* vtbl;
};

void CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyFindAttackLocation_CombatPathingSearchPolicyTunnel(void* memory, PathBuilder_CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyFindAttackLocation* builder, CombatPathingRequest** owner);
CombatNavmeshSearch* CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyFindAttackLocation(void* memory, PathBuilder_CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyFindAttackLocation* builder, CombatPathingRequest** owner);

CombatNavmeshSearch* CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyFindAttackLocation(PathBuilder_CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyFindAttackLocation* self)
{
    switch ((self->owner->Flags >> 30) & 3)
    {
    case 0:
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x280, 0, false);
            if (memory)
                return CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyFindAttackLocation(memory, self, &self->owner);
            return 0;
        }
    case 1:
    case 2:
    case 3:
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            CombatNavmeshSearch* search = (CombatNavmeshSearch*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x288, 0, false);
            if (search)
            {
                CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyFindAttackLocation_CombatPathingSearchPolicyTunnel(search, self, &self->owner);
                search->vtbl = &CombatNavmeshSearchTunnel_vftable_CombatPathingGoalPolicyFindAttackLocation;
                return search;
            }
            return 0;
        }
    }
    return 0;
}
}   // namespace ns_CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x141111c20  game/ai/combat/CombatPath.h:478
namespace ns_CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyFindAttackLocation {
// CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>::CreateRequest  // src: PDB 1.10.155

struct CombatPathingRequest
{
    void** __vftable;           // +0x00
    volatile long m_uiRefCount; // +0x08
};

// Goal data for the find-attack-location policy; only its address is used here. // src: PDB 1.10.155
struct CombatPathingGoalPolicyFindAttackLocation
{
    char pad_0x98[0x98];
};


struct CombatPathRequestGenericFindAttackLocation
{
    CombatPathingRequest* pPtr;                          // +0x00 spRequest.pPtr
    CombatPathingGoalPolicyFindAttackLocation GoalData;         // +0x08
    CombatPathingSearchPolicyStandard SearchData;               // +0xa0
};

extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

extern "C" {
void MemoryManager_UpdateInitState(void* cbuffer, unsigned int* uiinitFence); // MemoryManager::UpdateInitState // src: PDB 1.10.155
void* MemoryManager_Allocate(void* cbuffer, unsigned int size, void* alignment, bool zero); // MemoryManager::Allocate // src: PDB 1.10.155
CombatPathingRequest* CombatPathingRequestGeneric_ctor_CombatBehaviorFindAttackLocation(CombatPathingRequest* mem, CombatPathingGoalPolicyFindAttackLocation* goal, CombatPathingSearchPolicyStandard* search); // CombatPathingRequestGeneric ctor // src: PDB 1.10.155
}

// BSTSmartPointer assign: attach the new pointer, release the old one. // src: CommonLibF4
static void AssignSlot(CombatPathingRequest** slot, CombatPathingRequest* copy)
{
    CombatPathingRequest* oldPtr = *slot;
    if (copy != oldPtr) {
        if (copy)
            _InterlockedIncrement(&copy->m_uiRefCount);
        *slot = copy;
        if (oldPtr != nullptr) {
            if (_InterlockedDecrement(&oldPtr->m_uiRefCount) == 0)
                ((void(__fastcall*)(CombatPathingRequest*, int))oldPtr->__vftable[0])(oldPtr, 1);
        }
    }
}

CombatPathingRequest* CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyFindAttackLocation(CombatPathRequestGenericFindAttackLocation* self)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    CombatPathingRequest* copy = (CombatPathingRequest*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x218u, nullptr, false);
    if (copy != nullptr)
        copy = CombatPathingRequestGeneric_ctor_CombatBehaviorFindAttackLocation(copy, &self->GoalData, &self->SearchData);

    AssignSlot(&self->pPtr, copy);
    return self->pPtr;
}
}   // namespace ns_CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x141111cb0  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatCoveredPath_CombatBehaviorFindAttackLocation {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyFindAttackLocation(void*);

void CombatPathT_CreateRequest_CombatSharedPathT_CombatCoveredPath_CombatBehaviorFindAttackLocation(Object* apArg1)
{
    CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyFindAttackLocation(&apArg1->md0);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatCoveredPath_CombatBehaviorFindAttackLocation

// @f4 0x141111cc0  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatPath_CombatBehaviorFindAttackLocation {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyFindAttackLocation(void*);

void CombatPathT_CreateRequest_CombatSharedPathT_CombatPath_CombatBehaviorFindAttackLocation(Object* apArg1)
{
    CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyFindAttackLocation(&apArg1->m98);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatPath_CombatBehaviorFindAttackLocation

// @f4 0x141111cd0  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyFindAttackLocation(void*);

void CombatPathT_CreateRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation(Object* apArg1)
{
    CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyFindAttackLocation(&apArg1->m78);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x141111ce0  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyFindAttackLocation(void*);

void CombatPathT_CreateRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation(Object* apArg1)
{
    CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyFindAttackLocation(&apArg1->m40);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x141111cf0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_CombatNavmeshSearchNode {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_CombatNavmeshSearchNode(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_CombatNavmeshSearchNode

// @f4 0x141111d40  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorFindAttackLocation(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141111d60  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorFindAttackLocation {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorFindAttackLocation(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorFindAttackLocation
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141111d80  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatPathT_CombatCoveredPath_CombatBehaviorFindAttackLocation {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatCoveredPath_CombatBehaviorFindAttackLocation(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPathT_CombatCoveredPath_CombatBehaviorFindAttackLocation
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141111da0  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141111dc0  bssystem/bstcreatefactory.h:111
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatPathingRequestGeneric_CombatPathingGoalPolicyFindAttackLocation {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingRequest_DESTRUCTOR_DECLARED
#define BSPathingRequest_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathingRequestGeneric_CombatPathingGoalPolicyFindAttackLocation(void*, BSPathingRequest* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPathingRequestGeneric_CombatPathingGoalPolicyFindAttackLocation
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

// @f4 0x141111de0  bscore/BSTScatterTable.h:211
struct Self {
    void* f0;
    void* f1;
    void* f2;
    void* f3;
    void* f4;
    void* f5;
    void* value;
};

void BSTScatterTableKernel_DestructEntry_CombatNavmeshSearchNode(Self* self)
{
    self->value = nullptr;
}

// @f4 0x141111df0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_BSTTuple_BGSWorldLocation_float_BSScrapArrayAllocator {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_BSTTuple_BGSWorldLocation_float_BSScrapArrayAllocator()
{
}
}   // namespace ns_BSTArray_DestructItems_BSTTuple_BGSWorldLocation_float_BSScrapArrayAllocator

// @f4 0x141111e00  bscore/BSTScatterTable.h:1340
namespace ns_BSTScatterTableBase_EndImpl_CombatNavmeshSearchNode {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x4];
	unsigned int u4;
	char pad08[0x18];
	unsigned __int64 u20;
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

Arg1* BSTScatterTableBase_EndImpl_CombatNavmeshSearchNode(Object* apThis, Arg1* apArg1)
{
	unsigned __int64 u202 = apThis->u20;
	if (u202)
	{
	unsigned __int64 v1 = ((unsigned __int64)apThis->u4 * 0x38) + u202;
	apArg1->u0 = v1;
	apArg1->u8 = v1;
	return apArg1;
	}
	apArg1->u0 = 0;
	apArg1->u8 = 0;
	return apArg1;
}
}   // namespace ns_BSTScatterTableBase_EndImpl_CombatNavmeshSearchNode

// @f4 0x141111f10  game/ai/combat/CombatBehaviorTreeNode.inl:119
namespace ns_CombatBehaviorTreeNodeObject2_Enter_CombatBehaviorSetBlackboardData {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorSetBlackboardData_ctor(void* dst, void* src, void* end);

struct CombatBehaviorThread {
    void* Stack_pBuffer;
    uint32_t Stack_uiBufferSize;
    uint32_t Stack_uiSize;
};

struct Cls_b {
    uint8_t unk00[0x28];
    void* ptr28;
    uint8_t unk30[0x10];
};

extern "C" void CombatBehaviorTreeNodeObject2_Enter_CombatBehaviorSetBlackboardData(Cls_b* self, CombatBehaviorThread* apThread)
{
    uint32_t oldSize = apThread->Stack_uiSize;
    uint32_t newSize = oldSize + 4;
    CombatBehaviorStack_CheckBuffer(apThread, newSize);
    uint32_t idx = apThread->Stack_uiSize;
    apThread->Stack_uiSize = newSize;
    uint8_t* dst = static_cast<uint8_t*>(apThread->Stack_pBuffer) + idx;
    if (dst != nullptr) {
        CombatBehaviorSetBlackboardData_ctor(dst, self->ptr28, reinterpret_cast<uint8_t*>(self) + 0x30);
    }
}
}   // namespace ns_CombatBehaviorTreeNodeObject2_Enter_CombatBehaviorSetBlackboardData

// @f4 0x141111f60  game/ai/combat/CombatBehaviorTreeNode.inl:95
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorFindAllyAttackLocation_Enter {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorFindAllyAttackLocation_Enter(void* self);

struct CombatBehaviorTreeNodeObject_CombatBehaviorFallbackToRanged_Enter_Struct
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10[0x22];
    uint32_t unk120;
};

extern "C" void CombatBehaviorTreeNodeObject_CombatBehaviorFindAllyAttackLocation_Enter(CombatBehaviorTreeNodeObject_CombatBehaviorFallbackToRanged_Enter_Struct* self, CombatBehaviorTreeNodeObject_CombatBehaviorFallbackToRanged_Enter_Struct* apThread)
{
    uint32_t newSize = apThread->unk0c + 0x10;
    CombatBehaviorStack_CheckBuffer(apThread, newSize);
    uint32_t oldSize = apThread->unk0c;
    apThread->unk0c = newSize;
    uint8_t* slot = reinterpret_cast<uint8_t*>(apThread->unk00) + oldSize;
    if (slot != nullptr)
    {
        *reinterpret_cast<uint64_t*>(slot) = 0;
        *reinterpret_cast<uint32_t*>(slot + 8) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(slot + 0xc) = 0xff7fffff;
    }
    uint32_t offset = apThread->unk120;
    void* target = reinterpret_cast<uint8_t*>(apThread->unk00) + offset;
    CombatBehaviorFindAllyAttackLocation_Enter(target);
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorFindAllyAttackLocation_Enter

// @f4 0x141111fc0  game/ai/combat/CombatBehaviorTreeNode.inl:95
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorFindAttackLocation_Enter {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorFindAttackLocation_Enter(void* self);

struct Container {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint8_t unk18[0x108];
    uint32_t unk120;
};

extern "C" void CombatBehaviorTreeNodeObject_CombatBehaviorFindAttackLocation_Enter(Container* self, Container* apThread)
{
    uint32_t newSize = apThread->unk0c + 0x18;
    CombatBehaviorStack_CheckBuffer(apThread, newSize);
    uint32_t oldSize = apThread->unk0c;
    apThread->unk0c = newSize;
    uint8_t* p = reinterpret_cast<uint8_t*>(apThread->unk00) + oldSize;
    if (p != nullptr) {
        *reinterpret_cast<uint32_t*>(p + 0x10) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 0x14) = 0xff7fffff;
        *reinterpret_cast<uint64_t*>(p) = 0;
        *reinterpret_cast<uint64_t*>(p + 8) = 0;
    }
    uint8_t* q = reinterpret_cast<uint8_t*>(apThread->unk00) + apThread->unk120;
    CombatBehaviorFindAttackLocation_Enter(q);
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorFindAttackLocation_Enter

// @f4 0x141112020  game/ai/combat/CombatBehaviorTreeNode.inl:95
namespace ns_CombatBehaviorTreeNodeObject_Enter_CombatBehaviorFindHoldPositionAttackLocation {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorFindHoldPositionAttackLocation_Enter(void* self);

struct CombatBehaviorTreeNodeObject_CombatBehaviorFallbackToRanged_Enter_Struct
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10[0x22];
    uint32_t unk120;
};

extern "C" void CombatBehaviorTreeNodeObject_Enter_CombatBehaviorFindHoldPositionAttackLocation(CombatBehaviorTreeNodeObject_CombatBehaviorFallbackToRanged_Enter_Struct* self, CombatBehaviorTreeNodeObject_CombatBehaviorFallbackToRanged_Enter_Struct* apThread)
{
    uint32_t newSize = apThread->unk0c + 0x10;
    CombatBehaviorStack_CheckBuffer(apThread, newSize);
    uint32_t oldSize = apThread->unk0c;
    apThread->unk0c = newSize;
    uint8_t* slot = reinterpret_cast<uint8_t*>(apThread->unk00) + oldSize;
    if (slot != nullptr)
    {
        *reinterpret_cast<uint64_t*>(slot) = 0;
        *reinterpret_cast<uint32_t*>(slot + 8) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(slot + 0xc) = 0xff7fffff;
    }
    uint32_t offset = apThread->unk120;
    void* target = reinterpret_cast<uint8_t*>(apThread->unk00) + offset;
    CombatBehaviorFindHoldPositionAttackLocation_Enter(target);
}
}   // namespace ns_CombatBehaviorTreeNodeObject_Enter_CombatBehaviorFindHoldPositionAttackLocation

// @f4 0x141112080  game/ai/combat/CombatBehaviorTreeNode.inl:95
namespace ns_CombatBehaviorTreeNodeObject_Enter_CombatBehaviorFindLateralAttackLocation {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorFindLateralAttackLocation_Enter(void* self);

struct Container_141111fc0 {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint8_t unk18[0x108];
    uint32_t unk120;
};

extern "C" void CombatBehaviorTreeNodeObject_Enter_CombatBehaviorFindLateralAttackLocation(Container_141111fc0* self, Container_141111fc0* apThread)
{
    uint32_t newSize = apThread->unk0c + 0x18;
    CombatBehaviorStack_CheckBuffer(apThread, newSize);
    uint32_t oldSize = apThread->unk0c;
    apThread->unk0c = newSize;
    uint8_t* p = reinterpret_cast<uint8_t*>(apThread->unk00) + oldSize;
    if (p != nullptr) {
        *reinterpret_cast<uint32_t*>(p + 0x10) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 0x14) = 0xff7fffff;
        *reinterpret_cast<uint64_t*>(p) = 0;
        *reinterpret_cast<uint64_t*>(p + 8) = 0;
    }
    uint8_t* q = reinterpret_cast<uint8_t*>(apThread->unk00) + apThread->unk120;
    CombatBehaviorFindLateralAttackLocation_Enter(q);
}
}   // namespace ns_CombatBehaviorTreeNodeObject_Enter_CombatBehaviorFindLateralAttackLocation

// @f4 0x1411120e0  game/ai/combat/CombatBehaviorTreeNode.inl:332
namespace ns_CombatBehaviorTreeCreateContextNode_EnterContext_CombatBehaviorContextFindAttackLocation {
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

// The context CombatBehaviorContextFindAttackLocation behaviors run in.  src: RTTI
class CombatBehaviorContextFindAttackLocation {
public:
    // CombatBehaviorContextFindAttackLocation::Enter(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorContextFindAttackLocation_Enter();
    void Enter() { CombatBehaviorContextFindAttackLocation_Enter(); }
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
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextFindAttackLocation>::EnterContext(CombatBehaviorThread* apThread, CombatBehaviorStack::ObjectPtr apContextPtr)
{
    apThread->stack.Push(apThread->context);
    CombatBehaviorStack::ObjectPtr newContext = { &apThread->stack, apThread->lastObjectOffset - 1 };
    apThread->context = newContext;
    void* node = apThread->activeNode;
    CombatBehaviorContextFindAttackLocation* context = apContextPtr.Get<CombatBehaviorContextFindAttackLocation>();
    context->Enter();
    if (node == apThread->activeNode) {
        context->Update();
        if (apThread->state != 1) {
            apThread->CombatBehaviorThread_Descend_uint(0);
        }
    }
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_EnterContext_CombatBehaviorContextFindAttackLocation

// @f4 0x1411121a0  game/ai/combat/CombatBehaviorTreeNode.inl:297
namespace ns_CombatBehaviorTreeCreateContextNode_Exit_CombatBehaviorContextFindAttackLocation {
struct CombatBehaviorThread {
    uint8_t* stackData;
    uint32_t stackCapacity;
    uint32_t stackSize;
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
    uint64_t unk118;
    uint64_t unk120;
    void* currentContext;
    void* currentContextType;
};

extern void CombatBehaviorStack_Deallocate_CombatBehaviorContextFindAttackLocation(CombatBehaviorThread* thread);


template <typename T>
class CombatBehaviorTreeCreateContextNode {
public:
    virtual void Exit(CombatBehaviorThread* thread);
};

// src: RTTI (CombatBehaviorTreeCreateContextNode<CombatBehaviorContextFindAttackLocation>, vtable slot 3) + CommonLibSSE CombatBehaviorTreeNode::Exit
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextFindAttackLocation>::Exit(CombatBehaviorThread* apThread) {
    void** saved = reinterpret_cast<void**>(apThread->stackData + (apThread->stackSize - static_cast<uint32_t>(sizeof(void*) * 2)));
    void* context = saved[0];
    void* contextType = saved[1];
    apThread->stackSize -= static_cast<uint32_t>(sizeof(void*) * 2);
    CombatBehaviorStack_Deallocate_CombatBehaviorContextFindAttackLocation(apThread);
    apThread->currentContext = context;
    apThread->currentContextType = contextType;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_Exit_CombatBehaviorContextFindAttackLocation

// @f4 0x1411121f0  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_Exit_CombatBehaviorFindAllyAttackLocation {
// src: reasoned layout from this function: a 16-byte stack element, a reference-counted pointer first
struct PopStackElement16 {
    PopStackObject* object;  // 00
    uint8_t unk08[8];

    ~PopStackElement16() throw()
    {
        PopStackObject* released = object;
        if (released && _InterlockedDecrement(&released->refCount) == 0) {
            released->DeleteThis();
        }
    }
};

// src: reasoned layout from this function: a byte stack (data, capacity, used size)
struct CombatBehaviorThread {
    uint8_t* Stack_pBuffer;       // 00
    uint32_t Stack_uiBufferSize;   // 08
    uint32_t Stack_uiSize;       // 0C
};

// src: the function's name is not known. Pops the stack's last 16-byte element: releases its pointer and shrinks the
// size.
void CombatBehaviorTreeNodeObjectBase_Exit_CombatBehaviorFindAllyAttackLocation(void* owner, CombatBehaviorThread* apThread)
{
    reinterpret_cast<PopStackElement16*>(apThread->Stack_pBuffer + static_cast<uint32_t>(apThread->Stack_uiSize - static_cast<uint32_t>(sizeof(PopStackElement16))))->~PopStackElement16();
    apThread->Stack_uiSize -= sizeof(PopStackElement16);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Exit_CombatBehaviorFindAllyAttackLocation

// @f4 0x141112290  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_Exit_CombatBehaviorFindHoldPositionAttackLocation {
// src: reasoned layout from this function: a 16-byte stack element, a reference-counted pointer first
struct PopStackElement16 {
    PopStackObject* object;  // 00
    uint8_t unk08[8];

    ~PopStackElement16() throw()
    {
        PopStackObject* released = object;
        if (released && _InterlockedDecrement(&released->refCount) == 0) {
            released->DeleteThis();
        }
    }
};

// src: reasoned layout from this function: a byte stack (data, capacity, used size)
struct CombatBehaviorThread {
    uint8_t* Stack_pBuffer;       // 00
    uint32_t Stack_uiBufferSize;   // 08
    uint32_t Stack_uiSize;       // 0C
};

// src: the function's name is not known. Pops the stack's last 16-byte element: releases its pointer and shrinks the
// size.
void CombatBehaviorTreeNodeObjectBase_Exit_CombatBehaviorFindHoldPositionAttackLocation(void* owner, CombatBehaviorThread* apThread)
{
    reinterpret_cast<PopStackElement16*>(apThread->Stack_pBuffer + static_cast<uint32_t>(apThread->Stack_uiSize - static_cast<uint32_t>(sizeof(PopStackElement16))))->~PopStackElement16();
    apThread->Stack_uiSize -= sizeof(PopStackElement16);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Exit_CombatBehaviorFindHoldPositionAttackLocation

// @f4 0x141112330  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSetBlackboardData_Exit {
class CombatBehaviorSetBlackboardData;

// Stand-in for the behavior tree node base template (RTTI); only virtual slot 3 is needed here.
template <typename T>
class CombatBehaviorTreeNodeObjectBase
{
public:
    virtual void slot00();
    virtual void slot01();
    virtual void slot02();
    virtual void AdjustChildCount(void* node);
};

// Node data adjusted by AdjustChildCount; the child counter sits at +0x0C.
struct CombatBehaviorNodeData
{
    int unk00;
    int unk04;
    int unk08;
    int childCount;
};

static_assert(offsetof(CombatBehaviorNodeData, childCount) == 0x0C, "child counter offset");

// src: RTTI
// Virtual slot 3 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorSetBlackboardData>:
// shrinks the child counter of the given node data by four.
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorSetBlackboardData>::AdjustChildCount(void* apThread)
{
    static_cast<CombatBehaviorNodeData*>(apThread)->childCount -= 4;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSetBlackboardData_Exit

// @f4 0x141112340  game/ai/combat/CombatBehaviorContext.inl:35
namespace ns_CombatBehaviorContext_CombatBehaviorContextFindAttackLocation_Fail {
// The block of a BSTSmallArray: up to N bytes stored inline, else on the heap.  src: RTTI (class key)
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    void* GetData() { return (capacity & 0x80000000) ? (void*)local : heap; }

    uint32_t capacity;          // 0x00: high bit set = stored inline
    union
    {
        void* heap;
        char local[N];
    };                          // 0x08
};

struct FrameEntry_141112340
{
    uint64_t key;               // 0x00
    uint32_t offset;            // 0x08
    uint32_t pad0C;
};

template <class T, uint32_t N>
class BSTSmallArray_141112340 : public BSTSmallArrayHeapAllocator<N * sizeof(T)>
{
public:
    T& back()
    {
        uint32_t index = base.size - 1;
        return ((T*)this->GetData())[index];
    }

    BSTArrayBase base;          // 0x108
};

// The thread's combat behavior-tree context: a byte stack plus its frames.
struct BehaviorContext_141112340
{
    char* data;                                             // 0x00
    char pad08[0x10 - 0x8];
    BSTSmallArray_141112340<FrameEntry_141112340, 0x10> frames;   // 0x10

    void CombatBehaviorThread_SetFailed(bool flag);
    void CombatBehaviorThread_Ascend();
    void CombatBehaviorThread_Abort();
};

extern __declspec(thread) BehaviorContext_141112340* CombatBehaviorController_pCurrentThread;

// If the behavior is the current (top) frame, finishes it (CombatBehaviorThread_SetFailed(true), CombatBehaviorThread_Ascend); otherwise CombatBehaviorThread_Abort.
void CombatBehaviorContext_CombatBehaviorContextFindAttackLocation_Fail(void* behavior)
{
    BehaviorContext_141112340* context = CombatBehaviorController_pCurrentThread;
    if (context->data + context->frames.back().offset == behavior)
    {
        context->CombatBehaviorThread_SetFailed(true);
        context->CombatBehaviorThread_Ascend();
    }
    else
    {
        context->CombatBehaviorThread_Abort();
    }
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextFindAttackLocation_Fail

// @f4 0x1411123b0  game/ai/combat/CombatBlackboard.inl:568
namespace ns_CombatStaticBlackboardMemberArray_FindMember_CombatBehaviorContextFindAttackLocation {
struct Item_1411123b0;
bool FindCombatBlackboardMember(Item_1411123b0* item, void* key);

struct List_1411123b0
{
    Item_1411123b0** data;   // 0x00
    uint32_t capacity;       // 0x08
    uint32_t pad0c;
    uint32_t size;           // 0x10
};

Item_1411123b0* CombatStaticBlackboardMemberArray_FindMember_CombatBehaviorContextFindAttackLocation(List_1411123b0* list, void* arName)
{
    uint32_t index = 0xffffffff;
    uint32_t count = list->size;
    for (uint32_t i = 0; i < count; ++i)
    {
        if (index != 0xffffffff)
            break;
        Item_1411123b0** items = list->data;
        if (FindCombatBlackboardMember(items[i], arName))
            index = i;
    }
    return index != 0xffffffff ? list->data[index] : 0;
}
}   // namespace ns_CombatStaticBlackboardMemberArray_FindMember_CombatBehaviorContextFindAttackLocation

// @f4 0x141112440  game/ai/combat/CombatPathBuilder.inl:378
namespace ns_CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyFindAttackLocation_CombatPathingSearchPolicyTunnel {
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

void CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyFindAttackLocation_CombatPathingSearchPolicyTunnel(State* self)
{
    if (!self->handler->Check(self))
        self->status = 2;
}
}   // namespace ns_CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyFindAttackLocation_CombatPathingSearchPolicyTunnel

// @f4 0x141112470  game/ai/combat/CombatPathBuilder.inl:378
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

void CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyFindAttackLocation_CombatPathingSearchPolicyStandard(char* apThis)
{
	if (!(*reinterpret_cast<Virtual11**>(apThis + 0x170))->F10(apThis))
		*reinterpret_cast<int*>(apThis + 0x1c8) = 2;
}

// @f4 0x1411124a0  game/ai/combat/combatpathingrequestgeneric.inl:50
namespace ns_CombatPathingRequestGeneric_FinishedBuilding_CombatPathingGoalPolicyFindAttackLocation {
void CombatPathingRequest_FinishedBuilding();

void CombatPathingRequestGeneric_FinishedBuilding_CombatPathingGoalPolicyFindAttackLocation(void)
{
    CombatPathingRequest_FinishedBuilding();
    return;
}
}   // namespace ns_CombatPathingRequestGeneric_FinishedBuilding_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x1411124b0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_CombatNavmeshSearchNode {
struct HashEntry1124b0_1411124b0 {
    uint32_t key;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    HashEntry1124b0_1411124b0* next;
};

struct HashTable1124b0_1411124b0 {
    uint32_t unk00;
    uint32_t bucketCount;
    uint32_t unk08;
    uint32_t unk0c;
    HashEntry1124b0_1411124b0* end;
};

HashEntry1124b0_1411124b0* BSTScatterTableKernel_GetAt_CombatNavmeshSearchNode(HashTable1124b0_1411124b0* table, HashEntry1124b0_1411124b0* apTable, uint32_t aHashValue, uint32_t* aKey)
{
    HashEntry1124b0_1411124b0* found = 0;
    if (apTable != 0) {
        HashEntry1124b0_1411124b0* entry = &apTable[(table->bucketCount - 1) & aHashValue];
        if (entry != 0 && entry->next != 0) {
            uint32_t wanted = *aKey;
            do {
                if (entry->key == wanted) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != 0 && entry != table->end);
        }
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_CombatNavmeshSearchNode

// @f4 0x141112500  game/ai/combat/CombatBlackboard.inl:714
// Returns the object it was given (src: reasoned name).
void* CombatBehaviorStaticBlackboardBase_GetBuffer_CombatBehaviorContextFindAttackLocation(void* object)
{
    return object;
}

// @f4 0x141112510  game/ai/combat/combatpathingrequestgeneric.h:62
void CombatPathBuilderUtilities_GetBuilderType_CombatPathingGoalPolicyFindAttackLocation();

void CombatPathingRequestGeneric_GetBuilderType_CombatPathingGoalPolicyFindAttackLocation(void)
{
    CombatPathBuilderUtilities_GetBuilderType_CombatPathingGoalPolicyFindAttackLocation();
    return;
}

// @f4 0x141112520  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorFindAllyAttackLocation {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindAllyAttackLocation;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindAllyAttackLocation[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindAllyAttackLocation();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorFindAllyAttackLocation()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindAllyAttackLocation & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindAllyAttackLocation = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindAllyAttackLocation | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindAllyAttackLocation, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindAllyAttackLocation);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindAllyAttackLocation;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorFindAllyAttackLocation

// @f4 0x141112580  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorFindAttackLocation {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindAttackLocation;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindAttackLocation[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindAttackLocation();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorFindAttackLocation()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindAttackLocation & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindAttackLocation = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindAttackLocation | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindAttackLocation, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindAttackLocation);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindAttackLocation;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorFindAttackLocation

// @f4 0x1411125e0  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorFindHoldPositionAttackLocation {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindHoldPositionAttackLocation;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindHoldPositionAttackLocation[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindHoldPositionAttackLocation();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorFindHoldPositionAttackLocation()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindHoldPositionAttackLocation & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindHoldPositionAttackLocation = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindHoldPositionAttackLocation | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindHoldPositionAttackLocation, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindHoldPositionAttackLocation);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindHoldPositionAttackLocation;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorFindHoldPositionAttackLocation

// @f4 0x141112640  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorFindLateralAttackLocation {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindLateralAttackLocation;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindLateralAttackLocation[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindLateralAttackLocation();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorFindLateralAttackLocation()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindLateralAttackLocation & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindLateralAttackLocation = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindLateralAttackLocation | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindLateralAttackLocation, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindLateralAttackLocation);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindLateralAttackLocation;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorFindLateralAttackLocation

// @f4 0x1411126a0  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorSetBlackboardData {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSetBlackboardData;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSetBlackboardData[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSetBlackboardData();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorSetBlackboardData()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSetBlackboardData & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSetBlackboardData = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSetBlackboardData | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSetBlackboardData, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSetBlackboardData);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSetBlackboardData;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorSetBlackboardData

// @f4 0x141112700  game/ai/combat/CombatPath.h:488
namespace ns_CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindAttackLocation {
void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* crc, const char* text, uint32_t length, uint32_t flags);
uint32_t CombatObjectBase_GenerateClassType(const char* name);

extern uint32_t CombatPathRequestGeneric_local_static_guard_CombatPathingGoalPolicyFindAttackLocation;
extern uint32_t CombatPathRequestGeneric_uiclassType_CombatPathingGoalPolicyFindAttackLocation;
extern uint32_t CombatPathingGoalPolicyFindAttackLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathingGoalPolicyFindAttackLocation_GetClassType_uiclassType;
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_uiclassType;

// CRC of a type name.
struct NameCRC
{
    uint32_t value;

    explicit NameCRC(const char* name) : value(0) { BSCRC32_GenerateCRC_char_ForceCaseMode(&value, name, BSCRC32::FORCE_CASE_NONE, 0); }
};

// Type ID of CombatPathingGoalPolicyFindAttackLocation, computed on first use.
inline uint32_t FindAttackLocationGoalTypeID()
{
    if (!(CombatPathingGoalPolicyFindAttackLocation_GetClassType_local_static_guard & 1))
    {
        CombatPathingGoalPolicyFindAttackLocation_GetClassType_local_static_guard |= 1;
        CombatPathingGoalPolicyFindAttackLocation_GetClassType_uiclassType = NameCRC("CombatPathingGoalPolicyFindAttackLocation").value;
    }
    return CombatPathingGoalPolicyFindAttackLocation_GetClassType_uiclassType;
}

// Type ID of CombatPathingSearchPolicyStandard, computed on first use.
inline uint32_t StandardSearchTypeID()
{
    if (!(CombatPathingSearchPolicyStandard_GetClassType_local_static_guard & 1))
    {
        CombatPathingSearchPolicyStandard_GetClassType_local_static_guard |= 1;
        CombatPathingSearchPolicyStandard_GetClassType_uiclassType = NameCRC("CombatPathingSearchPolicyStandard").value;
    }
    return CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
}

// Type ID of the generic path request specialised for the find-attack-location goal and standard search,
// computed on first use from the IDs of its parts.
uint32_t CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindAttackLocation()
{
    if (!(CombatPathRequestGeneric_local_static_guard_CombatPathingGoalPolicyFindAttackLocation & 1))
    {
        CombatPathRequestGeneric_local_static_guard_CombatPathingGoalPolicyFindAttackLocation |= 1;
        CombatPathRequestGeneric_uiclassType_CombatPathingGoalPolicyFindAttackLocation = CombatObjectBase_GenerateClassType("CombatPathRequestGeneric") ^ FindAttackLocationGoalTypeID() ^ StandardSearchTypeID();
    }
    return CombatPathRequestGeneric_uiclassType_CombatPathingGoalPolicyFindAttackLocation;
}
}   // namespace ns_CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x1411127e0  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatBehaviorFindAttackLocation {
extern uint32_t CombatPathT_local_static_guard_9;
extern uint32_t CombatPathT_uiclassType_2;
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;

uint32_t CombatObjectBase_GenerateClassType(const char* name);
uint32_t CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindAttackLocation();
uint32_t CombatSharedPathT_CombatCoveredPath_GetClassType();

// Lazily computes and caches a combined identifier.
uint32_t CombatPathT_GetClassType_CombatBehaviorFindAttackLocation()
{
    if ((CombatPathT_local_static_guard_9 & 1) == 0) {
        CombatPathT_local_static_guard_9 |= 1;
        if ((CombatPathDestinationLocation_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
            CombatPathDestinationLocation_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
        }
        uint32_t base = CombatPathDestinationLocation_GetClassType_uiclassType;
        uint32_t id = CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindAttackLocation() ^ CombatSharedPathT_CombatCoveredPath_GetClassType() ^ base;
        CombatPathT_uiclassType_2 = id;
        return id;
    }
    return CombatPathT_uiclassType_2;
}
}   // namespace ns_CombatPathT_GetClassType_CombatBehaviorFindAttackLocation

// @f4 0x141112870  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation {
extern uint32_t CombatPathT_local_static_guard_8;
extern uint32_t CombatPathT_uiclassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation;
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;

uint32_t CombatObjectBase_GenerateClassType(const char* name);
uint32_t CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindAttackLocation();
uint32_t CombatSharedPathT_CombatPath_GetClassType();

// Lazily computes and caches a combined identifier.
uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation()
{
    if ((CombatPathT_local_static_guard_8 & 1) == 0) {
        CombatPathT_local_static_guard_8 |= 1;
        if ((CombatPathDestinationLocation_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
            CombatPathDestinationLocation_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
        }
        uint32_t base = CombatPathDestinationLocation_GetClassType_uiclassType;
        uint32_t id = CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindAttackLocation() ^ CombatSharedPathT_CombatPath_GetClassType() ^ base;
        CombatPathT_uiclassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation = id;
        return id;
    }
    return CombatPathT_uiclassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation;
}
}   // namespace ns_CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x141112900  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation {
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatCoveredPath_GetClassType_uiclassType;
extern uint32_t CombatCoveredPath_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation;
extern uint32_t CombatPathT_local_static_guard_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation;

uint32_t CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindAttackLocation();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation()
{
    if ((CombatPathT_local_static_guard_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation & 1) == 0) {
        CombatPathT_local_static_guard_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation |= 1;
        if ((CombatCoveredPath_GetClassType_local_static_guard & 1) == 0) {
            CombatCoveredPath_GetClassType_local_static_guard |= 1;
            CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatCoveredPath");
        }
        uint32_t value = CombatCoveredPath_GetClassType_uiclassType;
        if ((CombatPathDestinationLocation_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
            CombatPathDestinationLocation_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
        }
        uint32_t value2 = CombatPathDestinationLocation_GetClassType_uiclassType;
        CombatPathT_uiclassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation = CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindAttackLocation() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation;
}
}   // namespace ns_CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x1411129b0  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation {
extern uint32_t CombatPathT_uiclassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation;
extern uint32_t CombatPathT_local_static_guard_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation;
extern uint32_t CombatPath_GetClassType_uiclassType;
extern uint32_t CombatPath_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;

uint32_t CombatObjectBase_GenerateClassType(const char* name);
uint32_t CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindAttackLocation();

inline uint32_t GetCombatPathId()
{
    if (!(CombatPath_GetClassType_local_static_guard & 1))
    {
        CombatPath_GetClassType_local_static_guard |= 1;
        return CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPath");
    }
    return CombatPath_GetClassType_uiclassType;
}

inline uint32_t GetDestinationId()
{
    if (!(CombatPathDestinationLocation_GetClassType_local_static_guard & 1))
    {
        CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
        return CombatPathDestinationLocation_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
    }
    return CombatPathDestinationLocation_GetClassType_uiclassType;
}

uint32_t CombatPathT_GetClassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation()
{
    if (!(CombatPathT_local_static_guard_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation & 1))
    {
        CombatPathT_local_static_guard_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation |= 1;
        const uint32_t pathId = GetCombatPathId();
        const uint32_t destinationId = GetDestinationId();
        return CombatPathT_uiclassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation = CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindAttackLocation() ^ destinationId ^ pathId;
    }
    return CombatPathT_uiclassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x141112a60  game/ai/combat/combatpathingrequestgeneric.h:72
namespace ns_CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFindAttackLocation {
void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* out, const void* src, uint32_t mode, uint32_t seed);
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);

extern uint32_t CombatPathingRequestGeneric_local_static_guard_CombatPathingGoalPolicyFindAttackLocation;
extern uint32_t CombatPathingRequestGeneric_uiclassType_CombatPathingGoalPolicyFindAttackLocation;
extern uint32_t CombatPathingGoalPolicyFindAttackLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathingGoalPolicyFindAttackLocation_GetClassType_uiclassType;
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
extern "C" const char str_CombatPathingGoalPolicyFindAttackLocatio[];
extern "C" const char str_CombatPathingSearchPolicyStandard[];
extern "C" const char str_CombatPathingRequestGeneric[];

inline uint32_t StringHash(const char* text)
{
    uint32_t hash = 0;
    BSCRC32_GenerateCRC_char_ForceCaseMode(&hash, text, BSCRC32::FORCE_CASE_NONE, 0);
    return hash;
}

inline uint32_t KeyHash(uint64_t key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, key, 0);
    return hash;
}

inline uint32_t GoalPolicy()
{
    if (!(CombatPathingGoalPolicyFindAttackLocation_GetClassType_local_static_guard & 1)) {
        CombatPathingGoalPolicyFindAttackLocation_GetClassType_local_static_guard |= 1;
        CombatPathingGoalPolicyFindAttackLocation_GetClassType_uiclassType = StringHash(str_CombatPathingGoalPolicyFindAttackLocatio);
    }
    return CombatPathingGoalPolicyFindAttackLocation_GetClassType_uiclassType;
}

inline uint32_t SearchPolicy()
{
    if (!(CombatPathingSearchPolicyStandard_GetClassType_local_static_guard & 1)) {
        CombatPathingSearchPolicyStandard_GetClassType_local_static_guard |= 1;
        CombatPathingSearchPolicyStandard_GetClassType_uiclassType = StringHash(str_CombatPathingSearchPolicyStandard);
    }
    return CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
}

uint32_t CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFindAttackLocation()
{
    if (!(CombatPathingRequestGeneric_local_static_guard_CombatPathingGoalPolicyFindAttackLocation & 1)) {
        CombatPathingRequestGeneric_local_static_guard_CombatPathingGoalPolicyFindAttackLocation |= 1;
        uint64_t key = ((uint64_t)GoalPolicy() << 32) | SearchPolicy();
        CombatPathingRequestGeneric_uiclassType_CombatPathingGoalPolicyFindAttackLocation = StringHash(str_CombatPathingRequestGeneric) ^ KeyHash(key);
    }
    return CombatPathingRequestGeneric_uiclassType_CombatPathingGoalPolicyFindAttackLocation;
}
}   // namespace ns_CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x141112b70  game/ai/combat/CombatBehaviorFindAttackLocation.h:75
extern unsigned int CombatPathingGoalPolicyFindAttackLocation_GetClassType_local_static_guard;
extern unsigned int CombatPathingGoalPolicyFindAttackLocation_GetClassType_uiclassType;
void BSCRC32_GenerateCRC_char_ForceCaseMode(unsigned int* crc, const char* text, int mode, unsigned int seed);

// src: string (CRC32 of "CombatPathingGoalPolicyFindAttackLocation", cached in a function-local static)
unsigned int GetTypeCRC_CombatPathingGoalPolicyFindAttackLocation()
{
    if (!(CombatPathingGoalPolicyFindAttackLocation_GetClassType_local_static_guard & 1))
    {
        CombatPathingGoalPolicyFindAttackLocation_GetClassType_local_static_guard |= 1;
        unsigned int crc = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&crc, "CombatPathingGoalPolicyFindAttackLocation", BSCRC32::FORCE_CASE_NONE, 0);
        CombatPathingGoalPolicyFindAttackLocation_GetClassType_uiclassType = crc;
    }
    return CombatPathingGoalPolicyFindAttackLocation_GetClassType_uiclassType;
}

// @f4 0x141112be0  game/ai/combat/CombatPathBuilder.inl:554
namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatPathingGoalPolicyFindAttackLocation_CombatPathingSearchPolicyTunnel {
extern "C" {
void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern const uint8_t str_CombatPathingGoalPolicyFindAttackLocatio[];
extern uint32_t CombatPathingGoalPolicyFindAttackLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathingGoalPolicyFindAttackLocation_GetClassType_uiclassType;
}

void* CombatNavmeshSearchT_GetGoalPolicy_CombatPathingGoalPolicyFindAttackLocation_CombatPathingSearchPolicyTunnel(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathingGoalPolicyFindAttackLocation_GetClassType_local_static_guard & 1)) {
        CombatPathingGoalPolicyFindAttackLocation_GetClassType_local_static_guard |= 1;
        uint32_t tmp = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&tmp, str_CombatPathingGoalPolicyFindAttackLocatio, BSCRC32::FORCE_CASE_NONE, 0);
        val = tmp;
        CombatPathingGoalPolicyFindAttackLocation_GetClassType_uiclassType = val;
    } else {
        val = CombatPathingGoalPolicyFindAttackLocation_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 464;
    }
    return nullptr;
}
}   // namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatPathingGoalPolicyFindAttackLocation_CombatPathingSearchPolicyTunnel

// @f4 0x141112c60  game/ai/combat/CombatPathBuilder.inl:554
namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatPathingGoalPolicyFindAttackLocation_CombatPathingSearchPolicyStandard {
// Lazily registered combat goal-policy identifier and its cached value.
extern "C" {
extern unsigned int CombatPathingGoalPolicyFindAttackLocation_GetClassType_local_static_guard;
extern unsigned int CombatPathingGoalPolicyFindAttackLocation_GetClassType_uiclassType;
void BSCRC32_GenerateCRC_char_ForceCaseMode(unsigned int* out, const char* name, unsigned int mode, unsigned int seed);
}

// Returns the goal-policy object at offset 0x1d0 when the requested policy id
// matches the FindAttackLocation goal policy, otherwise null.
void* CombatNavmeshSearchT_GetGoalPolicy_CombatPathingGoalPolicyFindAttackLocation_CombatPathingSearchPolicyStandard(void* self, unsigned int policyId)
{
    unsigned int id;
    if ((CombatPathingGoalPolicyFindAttackLocation_GetClassType_local_static_guard & 1u) == 0) {
        CombatPathingGoalPolicyFindAttackLocation_GetClassType_local_static_guard |= 1u;
        unsigned int registered = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&registered, "CombatPathingGoalPolicyFindAttackLocation", BSCRC32::FORCE_CASE_NONE, 0);
        id = registered;
        CombatPathingGoalPolicyFindAttackLocation_GetClassType_uiclassType = id;
    } else {
        id = CombatPathingGoalPolicyFindAttackLocation_GetClassType_uiclassType;
    }

    if (id == policyId && self)
        return (char*)self + 0x1d0;
    return nullptr;
}
}   // namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatPathingGoalPolicyFindAttackLocation_CombatPathingSearchPolicyStandard

// @f4 0x141112ce0  game/ai/combat/CombatBlackboard.inl:733
namespace ns_CombatBehaviorStaticBlackboardBase_GetMemberSize_CombatBehaviorContextFindAttackLocation {
struct Data141112ce0 {
    char pad00[0x18];
    uint32_t value;  // 18
};
// The object's data block.
Data141112ce0* BSTSingletonImplicit_QInstance_CombatBehaviorContextFindAttackLocation(void* object);

// The 32-bit value at +0x18 of the object's data block.
uint32_t CombatBehaviorStaticBlackboardBase_GetMemberSize_CombatBehaviorContextFindAttackLocation(void* object)
{
    return BSTSingletonImplicit_QInstance_CombatBehaviorContextFindAttackLocation(object)->value;
}
}   // namespace ns_CombatBehaviorStaticBlackboardBase_GetMemberSize_CombatBehaviorContextFindAttackLocation

// @f4 0x141112d00  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_CombatNavmeshSearchNode {
class ScatterTable
{
public:
    struct Entry
    {
        uint8_t unknown000[0x30];
        void* unknown030;
    };

    Entry* BSTScatterTableKernel_GetNewEntry_CombatNavmeshSearchNode(Entry* entries);

    uint8_t unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
};

ScatterTable::Entry* ScatterTable::BSTScatterTableKernel_GetNewEntry_CombatNavmeshSearchNode(Entry* apTable)
{
    Entry* entry = 0;
    if (freeCount != 0)
    {
        uint32_t mask = capacity - 1;
        do
        {
            freeIndex = (freeIndex - 1) & mask;
            Entry* candidate = &apTable[freeIndex];
            if (candidate->unknown030 == 0)
                entry = candidate;
        } while (entry == 0);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_CombatNavmeshSearchNode

// @f4 0x141113920  game/ai/combat/CombatBehaviorContext.inl:67
namespace ns_CombatBehaviorContext_GetObjectExtraSize_CombatBehaviorContextFindAttackLocation {
void *BSTSingletonImplicit_QInstance_CombatBehaviorContextFindAttackLocation();

int CombatBehaviorContext_GetObjectExtraSize_CombatBehaviorContextFindAttackLocation() {
  char *result = static_cast<char *>(BSTSingletonImplicit_QInstance_CombatBehaviorContextFindAttackLocation());
  uint32_t value = *reinterpret_cast<const uint32_t *>(result + 0x18);
  return (value + 3) & 0xfffffffc;
}
}   // namespace ns_CombatBehaviorContext_GetObjectExtraSize_CombatBehaviorContextFindAttackLocation

// @f4 0x141113940  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatCoveredPath_CombatBehaviorFindAttackLocation {
void CombatPathT_GetClassType_CombatBehaviorFindAttackLocation();

void CombatPathT_GetObjectType_CombatSharedPathT_CombatCoveredPath_CombatBehaviorFindAttackLocation(void)
{
    CombatPathT_GetClassType_CombatBehaviorFindAttackLocation();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatCoveredPath_CombatBehaviorFindAttackLocation

// @f4 0x141113950  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatPath_CombatBehaviorFindAttackLocation {
void CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation();

void CombatPathT_GetObjectType_CombatSharedPathT_CombatPath_CombatBehaviorFindAttackLocation(void)
{
    CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatPath_CombatBehaviorFindAttackLocation

// @f4 0x141113960  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation {
void CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation();

void CombatPathT_GetObjectType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation(void)
{
    CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x141113970  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation {
void CombatPathT_GetClassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation();

void CombatPathT_GetObjectType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation(void)
{
    CombatPathT_GetClassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x141113980  bscore/BSTScatterTable.h:171
namespace ns_BSTScatterTableKernel_GetOccupied_CombatNavmeshSearchNode {
// BSTScatterTableKernel_GetOccupied_CombatNavmeshSearchNode: the first entry in [a_begin, a_end) whose pointer at +0x30 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    void*    value;  // 30
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty(const Entry* a_it, const Entry* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry* BSTScatterTableKernel_GetOccupied_CombatNavmeshSearchNode(Entry* apStart, Entry* apEnd)
{
    while (IsEmpty(apStart, apEnd)) {
        ++apStart;
    }
    return apStart;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_CombatNavmeshSearchNode

// @f4 0x1411139a0  game/ai/combat/CombatPath.inl:45
namespace ns_CombatPathT_GetPathDestination_CombatSharedPathT_CombatCoveredPath_CombatBehaviorFindAttackLocation {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t str_CombatPathDestinationLocation[];
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;
}

void* CombatPathT_GetPathDestination_CombatSharedPathT_CombatCoveredPath_CombatBehaviorFindAttackLocation(uint8_t* obj, uint32_t auiType)
{
    uint32_t val;
    if (!(CombatPathDestinationLocation_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(str_CombatPathDestinationLocation);
        CombatPathDestinationLocation_GetClassType_uiclassType = val;
    } else {
        val = CombatPathDestinationLocation_GetClassType_uiclassType;
    }
    if (val == auiType && obj) {
        return obj + 392;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatSharedPathT_CombatCoveredPath_CombatBehaviorFindAttackLocation

// @f4 0x141113a10  game/ai/combat/CombatPath.inl:45
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t str_CombatPathDestinationLocation[];
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;
}

void* CombatPathT_GetPathDestination_CombatSharedPathT_CombatPath_CombatBehaviorFindAttackLocation(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathDestinationLocation_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(str_CombatPathDestinationLocation);
        CombatPathDestinationLocation_GetClassType_uiclassType = val;
    } else {
        val = CombatPathDestinationLocation_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 336;
    }
    return nullptr;
}

// @f4 0x141113a80  game/ai/combat/CombatPath.inl:45
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t str_CombatPathDestinationLocation[];
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;
}

void* CombatPathT_GetPathDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathDestinationLocation_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(str_CombatPathDestinationLocation);
        CombatPathDestinationLocation_GetClassType_uiclassType = val;
    } else {
        val = CombatPathDestinationLocation_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 304;
    }
    return nullptr;
}

// @f4 0x141113af0  game/ai/combat/CombatPath.inl:45
namespace ns_CombatPathT_GetPathDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t str_CombatPathDestinationLocation[];
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;
}

void* CombatPathT_GetPathDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation(uint8_t* obj, uint32_t auiType)
{
    uint32_t val;
    if (!(CombatPathDestinationLocation_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(str_CombatPathDestinationLocation);
        CombatPathDestinationLocation_GetClassType_uiclassType = val;
    } else {
        val = CombatPathDestinationLocation_GetClassType_uiclassType;
    }
    if (val == auiType && obj) {
        return obj + 248;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x141113b60  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatSharedPathT_CombatCoveredPath_CombatBehaviorFindAttackLocation {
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

uint32_t CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindAttackLocation(SomeObject* object);

// Hands out the sub-object when the object reports the wanted kind.
SubObject* CombatPathT_GetPathRequest_CombatSharedPathT_CombatCoveredPath_CombatBehaviorFindAttackLocation(SomeObject* object, uint32_t auiType)
{
    if (CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindAttackLocation(object) == auiType && object != 0)
        return &object->target;
    return 0;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatSharedPathT_CombatCoveredPath_CombatBehaviorFindAttackLocation

// @f4 0x141113ba0  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatSharedPathT_CombatPath_CombatBehaviorFindAttackLocation {
int CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindAttackLocation(void* a1);

void* CombatPathT_GetPathRequest_CombatSharedPathT_CombatPath_CombatBehaviorFindAttackLocation(void* self, int auiType)
{
    int result = CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindAttackLocation(self);
    if (result == auiType && self != nullptr)
    {
        return static_cast<char*>(self) + 0x98;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatSharedPathT_CombatPath_CombatBehaviorFindAttackLocation

// @f4 0x141113be0  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation {
int CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindAttackLocation(void* a1);

void* CombatPathT_GetPathRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation(void* self, int auiType)
{
    int result = CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindAttackLocation(self);
    if (result == auiType && self != nullptr)
    {
        return static_cast<char*>(self) + 0x78;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x141113c20  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation {
int CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindAttackLocation(void* a1);

void* CombatPathT_GetPathRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation(void* self, int auiType)
{
    int result = CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindAttackLocation(self);
    if (result == auiType && self != nullptr)
    {
        return static_cast<char*>(self) + 0x40;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x141113c60  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatBehaviorFindAttackLocation {
void CombatSharedPathT_CombatCoveredPath_GetClassType();

void CombatPathT_GetPathType_CombatBehaviorFindAttackLocation(void)
{
    CombatSharedPathT_CombatCoveredPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatBehaviorFindAttackLocation

// @f4 0x141113c70  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation {
void CombatSharedPathT_CombatPath_GetClassType();

void CombatPathT_GetPathType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation(void)
{
    CombatSharedPathT_CombatPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x141113c80  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation {
extern uint32_t CombatCoveredPath_GetClassType_local_static_guard, CombatCoveredPath_GetClassType_uiclassType;
extern const char str_CombatCoveredPath[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatCoveredPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation() {
    if (!(CombatCoveredPath_GetClassType_local_static_guard & 1)) {
        CombatCoveredPath_GetClassType_local_static_guard |= 1;
        return CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatCoveredPath);
    }
    return CombatCoveredPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x141113cc0  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation {
extern uint32_t CombatPath_GetClassType_local_static_guard, CombatPath_GetClassType_uiclassType;
extern const char str_CombatPath[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation() {
    if (!(CombatPath_GetClassType_local_static_guard & 1)) {
        CombatPath_GetClassType_local_static_guard |= 1;
        return CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPath);
    }
    return CombatPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x141113d10  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatSharedPathT_CombatCoveredPath_CombatBehaviorFindAttackLocation {
struct Object {
    uint8_t pad0[0xd0];
    void* field_d0;
};

void* CombatPathT_GetPathingRequest_CombatSharedPathT_CombatCoveredPath_CombatBehaviorFindAttackLocation(Object* obj)
{
    return obj->field_d0;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatSharedPathT_CombatCoveredPath_CombatBehaviorFindAttackLocation

// @f4 0x141113d20  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatSharedPathT_CombatPath_CombatBehaviorFindAttackLocation {
struct Object {
    uint8_t pad0[0x98];
    void* field;
};

void* CombatPathT_GetPathingRequest_CombatSharedPathT_CombatPath_CombatBehaviorFindAttackLocation(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatSharedPathT_CombatPath_CombatBehaviorFindAttackLocation

// @f4 0x141113d30  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation {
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

void* CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation(UnkObject* self) {
    return self->unk78;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x141113d40  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation {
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

void* CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation(UnkObject* self) {
    return self->unk40;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x141113d50  game/ai/combat/CombatPath.h:293
namespace ns_CombatPathRequest_GetRequest_CombatPathingGoalPolicyFindAttackLocation {
// Returns the pointer the given wait handle holds.
void* CombatPathRequest_GetRequest_CombatPathingGoalPolicyFindAttackLocation(void* const* handle)
{
    return *handle;
}
}   // namespace ns_CombatPathRequest_GetRequest_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x141113d60  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatBehaviorFindAttackLocation {
struct Object {
    uint8_t pad0[0xd0];
    void* field_d0;
};

void* CombatPathT_GetRequest_CombatBehaviorFindAttackLocation(Object* obj)
{
    return obj->field_d0;
}
}   // namespace ns_CombatPathT_GetRequest_CombatBehaviorFindAttackLocation

// @f4 0x141113d70  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation {
struct Object {
    uint8_t pad0[0x98];
    void* field;
};

void* CombatPathT_GetRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x141113d80  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation {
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

void* CombatPathT_GetRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation(UnkObject* self) {
    return self->unk78;
}
}   // namespace ns_CombatPathT_GetRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x141113d90  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation {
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

void* CombatPathT_GetRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation(UnkObject* self) {
    return self->unk40;
}
}   // namespace ns_CombatPathT_GetRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x141113da0  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatCoveredPath_CombatBehaviorFindAttackLocation {
void CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindAttackLocation();

void CombatPathT_GetRequestType_CombatSharedPathT_CombatCoveredPath_CombatBehaviorFindAttackLocation(void)
{
    CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindAttackLocation();
    return;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatCoveredPath_CombatBehaviorFindAttackLocation

// @f4 0x141113db0  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatPath_CombatBehaviorFindAttackLocation {
void CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindAttackLocation();

void CombatPathT_GetRequestType_CombatSharedPathT_CombatPath_CombatBehaviorFindAttackLocation(void)
{
    CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindAttackLocation();
    return;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatPath_CombatBehaviorFindAttackLocation

// @f4 0x141113dc0  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation {
void CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindAttackLocation();

void CombatPathT_GetRequestType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation(void)
{
    CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindAttackLocation();
    return;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x141113dd0  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation {
void CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindAttackLocation();

void CombatPathT_GetRequestType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation(void)
{
    CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindAttackLocation();
    return;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x141113de0  game/ai/combat/CombatPathBuilder.inl:563
extern "C" {
void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern const uint8_t str_CombatPathingSearchPolicyStandard[];
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
}

void* CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyFindAttackLocation_CombatPathingSearchPolicyTunnel(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathingSearchPolicyStandard_GetClassType_local_static_guard & 1)) {
        CombatPathingSearchPolicyStandard_GetClassType_local_static_guard |= 1;
        uint32_t tmp = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&tmp, str_CombatPathingSearchPolicyStandard, BSCRC32::FORCE_CASE_NONE, 0);
        val = tmp;
        CombatPathingSearchPolicyStandard_GetClassType_uiclassType = val;
    } else {
        val = CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 616;
    }
    return nullptr;
}

// @f4 0x141113e60  game/ai/combat/CombatPathBuilder.inl:563
namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyFindAttackLocation_CombatPathingSearchPolicyStandard {
extern "C" {
void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern const uint8_t str_CombatPathingSearchPolicyStandard[];
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
}

void* CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyFindAttackLocation_CombatPathingSearchPolicyStandard(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathingSearchPolicyStandard_GetClassType_local_static_guard & 1)) {
        CombatPathingSearchPolicyStandard_GetClassType_local_static_guard |= 1;
        uint32_t tmp = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&tmp, str_CombatPathingSearchPolicyStandard, BSCRC32::FORCE_CASE_NONE, 0);
        val = tmp;
        CombatPathingSearchPolicyStandard_GetClassType_uiclassType = val;
    } else {
        val = CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 616;
    }
    return nullptr;
}
}   // namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyFindAttackLocation_CombatPathingSearchPolicyStandard

// @f4 0x141113ee0  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorFindAllyAttackLocation {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindAllyAttackLocation;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindAllyAttackLocation[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindAllyAttackLocation();

void* CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorFindAllyAttackLocation()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindAllyAttackLocation & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindAllyAttackLocation = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindAllyAttackLocation | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindAllyAttackLocation, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindAllyAttackLocation);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindAllyAttackLocation;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorFindAllyAttackLocation

// @f4 0x141113f40  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorFindAttackLocation {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindAttackLocation;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindAttackLocation[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindAttackLocation();

void* CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorFindAttackLocation()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindAttackLocation & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindAttackLocation = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindAttackLocation | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindAttackLocation, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindAttackLocation);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindAttackLocation;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorFindAttackLocation

// @f4 0x141113fa0  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorFindHoldPositionAttackLocation {
struct FixedString;
void BSFixedString_ctor_char(FixedString* name, const char* text);
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindHoldPositionAttackLocation();
int atexit_atonexit(void (*cleanup)());

struct FixedString
{
    const char* text;
    explicit FixedString(const char* value)
    {
        BSFixedString_ctor_char(this, value);
    }
};

extern FixedString CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindHoldPositionAttackLocation;
extern uint32_t CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindHoldPositionAttackLocation;

const FixedString* CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorFindHoldPositionAttackLocation()
{
    if (!(CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindHoldPositionAttackLocation & 1))
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindHoldPositionAttackLocation |= 1;
        CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindHoldPositionAttackLocation.FixedString::FixedString("CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindHoldPositionAttackLocation);
    }
    return &CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindHoldPositionAttackLocation;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorFindHoldPositionAttackLocation

// @f4 0x141114000  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorFindLateralAttackLocation {
// The C runtime's exit-handler registration; used to destroy a static object.
extern "C" int atexit_atonexit(void (__cdecl* function)(void));

// Builds a fixed string from a literal.  src: reasoned name
extern "C" void BSFixedString_ctor_char(BSFixedString* self, const char* name);

// The one-time "CombatBehaviorTreeNodeObject" name, its construction flag and
// the destructor the exit handler runs.
extern "C" BSFixedString CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindLateralAttackLocation;
extern "C" uint32_t CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindLateralAttackLocation;
extern "C" char atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindLateralAttackLocation;

// Returns the shared name of a node object, building it on first use.  src: RTTI
BSFixedString* CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorFindLateralAttackLocation()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindLateralAttackLocation & 1) == 0) {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindLateralAttackLocation |= 1;
        BSFixedString_ctor_char(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindLateralAttackLocation, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(reinterpret_cast<void (__cdecl*)(void)>(&atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindLateralAttackLocation));
    }
    return &CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindLateralAttackLocation;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorFindLateralAttackLocation

// @f4 0x141114060  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSetBlackboardData_GetType {
extern uint32_t CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSetBlackboardData;
extern FixedString CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSetBlackboardData;

void BSFixedString_ctor_char(FixedString* string, const char* text);
int atexit_atonexit(void (*function)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSetBlackboardData();

// Combat behavior tree node object (CombatBehaviorTreeNodeObjectBase<CombatBehaviorSetBlackboardData...>).
struct CombatBehaviorNodeObject
{
    void* vtable;

    const FixedString* CombatBehaviorTreeNodeObjectBase_CombatBehaviorSetBlackboardData_GetType() const;
};

// The node type name, built on first use and released at exit.
const FixedString* CombatBehaviorNodeObject::CombatBehaviorTreeNodeObjectBase_CombatBehaviorSetBlackboardData_GetType() const
{
    if (!(CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSetBlackboardData & 1))
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSetBlackboardData |= 1;
        BSFixedString_ctor_char(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSetBlackboardData, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSetBlackboardData);
    }
    return &CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSetBlackboardData;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSetBlackboardData_GetType

// @f4 0x1411140c0  game/ai/combat/combatpathingrequestgeneric.h:71
namespace ns_CombatPathingRequestGeneric_GetType_CombatPathingGoalPolicyFindAttackLocation {
void CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFindAttackLocation();

void CombatPathingRequestGeneric_GetType_CombatPathingGoalPolicyFindAttackLocation(void)
{
    CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFindAttackLocation();
    return;
}
}   // namespace ns_CombatPathingRequestGeneric_GetType_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x1411140d0  bscore/BSTScatterTable.h:217
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_CombatBehaviorFindAttackLocation(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 0x4);
    uint64_t masked_idx = static_cast<uint64_t>(val - 1);

    masked_idx &= r8;
    masked_idx *= 0x38;

    return masked_idx + rdx;
}

// @f4 0x1411140f0  bscore/BSTScatterTable.h:215
namespace ns_BSTScatterTableKernel_HashToEntry_CombatBehaviorFindAttackLocation_2 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_CombatBehaviorFindAttackLocation_2(void* rcx, uint64_t apTable, uint32_t auiHashValue)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 0x4);
    uint64_t masked_idx = static_cast<uint64_t>(val - 1);

    masked_idx &= auiHashValue;
    masked_idx *= 0x38;

    return masked_idx + apTable;
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_CombatBehaviorFindAttackLocation_2

// @f4 0x141114110  bscore/BSTScatterTable.h:213
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_CombatNavmeshSearchNode(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}

// @f4 0x141114120  bscore/BSTScatterTable.h:701
namespace ns_BSTScatterTableKernel_InitializeTable_CombatNavmeshSearchNode {
struct EntryNode0120
{
    void* data;
};

void BSTScatterTableKernel_InitializeTable_CombatNavmeshSearchNode(uint32_t* bucketCount, void* apTable)
{
    if (!apTable)
        return;

    uint32_t count = *(uint32_t*)((uint8_t*)bucketCount + 4);
    if (!count)
        return;

    EntryNode0120* entry = (EntryNode0120*)((uint8_t*)apTable + 0x30);
    while (count--) {
        entry->data = 0;
        entry = (EntryNode0120*)((uint8_t*)entry + 0x38);
    }
}
}   // namespace ns_BSTScatterTableKernel_InitializeTable_CombatNavmeshSearchNode

// @f4 0x141114680  game/ai/combat/CombatPathBuilder.inl:465
namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyFindAttackLocation_CombatPathingSearchPolicyTunnel {
struct SoundManager;
struct SoundRequestData;

struct SoundRequest
{
    const SoundRequestData* Data() const
    {
        return reinterpret_cast<const SoundRequestData*>(reinterpret_cast<const uint8_t*>(this) + 8);
    }
};

struct ScheduledSound
{
    float startTime;
    float delay;

    uint8_t& Revision()
    {
        return *(reinterpret_cast<uint8_t*>(this) + 0x2e);
    }
};

struct SoundSchedule
{
    float duration;
    ScheduledSound* timeBuckets[20];
    ScheduledSound* last;
    ScheduledSound* current;
};

struct CombatPathingGoalPolicyFindAttackLocation
{
    SoundManager* pSearch;
};

struct SoundManager
{
    SoundSchedule& Schedule()
    {
        return *reinterpret_cast<SoundSchedule*>(reinterpret_cast<uint8_t*>(this) + 0x68);
    }

    const SoundRequest*& DeferredRequest()
    {
        return *reinterpret_cast<const SoundRequest**>(reinterpret_cast<uint8_t*>(this) + 0x1c0);
    }

    CombatPathingGoalPolicyFindAttackLocation& Transition()
    {
        return *reinterpret_cast<CombatPathingGoalPolicyFindAttackLocation*>(reinterpret_cast<uint8_t*>(this) + 0x1d0);
    }
};

uint32_t CombatPathingGoalPolicyFindAttackLocation_IsGoal(CombatPathingGoalPolicyFindAttackLocation* transition, const SoundRequestData* request);
void CombatNavmeshSearch_AddWaypoint(SoundManager* manager, const SoundRequest* request);
void AStarSearch_BuildPathStart_CombatNavmeshSearchNode(SoundManager* manager);
void AStarQueue_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_AddNode(SoundSchedule* schedule, ScheduledSound* sound);

inline void ApplyTransitionDelay(SoundSchedule& schedule, ScheduledSound* current, float delay)
{
    if (delay > 0.0f)
    {
        delay = delay * 2.0f + 1024.0f;
        if (delay >= FLT_MAX)
            return;
    }
    else
    {
        delay = 0.0f;
    }

    current->delay = delay;
    ++current->Revision();
    AStarQueue_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_AddNode(&schedule, current);
}

bool CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyFindAttackLocation(SoundManager* manager, const SoundRequest* apNode)
{
    const uint32_t status = CombatPathingGoalPolicyFindAttackLocation_IsGoal(&manager->Transition(), apNode->Data());
    if (status == 5)
    {
        CombatNavmeshSearch_AddWaypoint(manager, apNode);
        AStarSearch_BuildPathStart_CombatNavmeshSearchNode(manager);
    }
    else if (status == 2)
    {
        manager->DeferredRequest() = apNode;
    }
    else if (status == 3)
    {
        ScheduledSound* current = manager->Schedule().current;
        float delay = manager->Transition().pSearch->Schedule().current->delay;
        ApplyTransitionDelay(manager->Schedule(), current, delay);
    }
    return status == 1;
}
}   // namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyFindAttackLocation_CombatPathingSearchPolicyTunnel

// @f4 0x141114990  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorFindAttackLocation {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorFindAttackLocation_LoadGame(void* self, void* param);

struct Container {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

extern "C" void CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorFindAttackLocation(Container* self, Container* apThread, void* apLoadGameBuffer)
{
    uint32_t newSize = apThread->unk0c + 0x18;
    CombatBehaviorStack_CheckBuffer(apThread, newSize);
    uint32_t oldSize = apThread->unk0c;
    apThread->unk0c = newSize;
    uint8_t* entry = (uint8_t*)apThread->unk00 + oldSize;
    if (entry != nullptr) {
        *(uint32_t*)(entry + 0x10) = 0xff7fffff;
        *(uint32_t*)(entry + 0x14) = 0xff7fffff;
        *(uint64_t*)(entry + 0) = 0;
        *(uint64_t*)(entry + 8) = 0;
    }
    uint8_t* target = (uint8_t*)apThread->unk00 + apThread->unk120;
    CombatBehaviorFindAttackLocation_LoadGame(target, apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorFindAttackLocation

// @f4 0x141114aa0  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorFindLateralAttackLocation {
// Byte stack the behavior tree builds its contexts on.
struct CombatBehaviorStack
{
    uint8_t* data;        // 0x00
    uint32_t capacity;    // 0x08
    uint32_t top;         // 0x0c
    uint8_t pad10[0x110];
    uint32_t nodeOffset;  // 0x120

    uint32_t Allocate(uint32_t size);
};

void CombatBehaviorStack_CheckBuffer(CombatBehaviorStack* stack, uint32_t size);

// Reserves size bytes on top of the stack and returns their offset.
inline uint32_t CombatBehaviorStack::Allocate(uint32_t size)
{
    uint32_t newTop = top + size;
    CombatBehaviorStack_CheckBuffer(this, newTop);
    uint32_t offset = top;
    top = newTop;
    return offset;
}

// Lateral attack location search state: two references and two scores starting at the lowest float.
struct LateralAttackLocationData
{
    void* first;
    void* second;
    float bestScore;
    float secondScore;

    LateralAttackLocationData() : first(0), second(0), bestScore(-3.402823466e+38f), secondScore(-3.402823466e+38f) {}
};

void CombatBehaviorFindLateralAttackLocation_LoadGame(void* node, void* source);

struct FindLateralAttackLocationNode
{
    void CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorFindLateralAttackLocation(CombatBehaviorStack* stack, void* source);
};

// Pushes fresh search state onto the stack, then hands over to the node recorded on the stack.
void FindLateralAttackLocationNode::CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorFindLateralAttackLocation(CombatBehaviorStack* apThread, void* apLoadGameBuffer)
{
    uint32_t offset = apThread->Allocate(sizeof(LateralAttackLocationData));
    new (apThread->data + offset) LateralAttackLocationData();
    CombatBehaviorFindLateralAttackLocation_LoadGame(apThread->data + apThread->nodeOffset, apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorFindLateralAttackLocation

// @f4 0x141114b10  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorSetBlackboardData {
void CombatBehaviorStack_CheckBuffer(void*, int);

void CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorSetBlackboardData(void* apArg1, void* apThread)
{
    int offset = *(int *)&((fields::CombatBehaviorThread *)apThread)->Stack_uiSize;
    offset += 4;
    CombatBehaviorStack_CheckBuffer(apThread, offset);
    *(int *)&((fields::CombatBehaviorThread *)apThread)->Stack_uiSize = offset;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorSetBlackboardData

// @f4 0x141114be0  game/ai/combat/CombatPath.inl:207
namespace ns_CombatPathRequestGeneric_LoadGame_CombatPathingGoalPolicyFindAttackLocation {


struct LoadSource;


void CombatRange_LoadGame(CombatRange* a_record, LoadSource* a_source);
NiRefObject* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(LoadSource* a_source);

class CombatNavmeshSearch;

void CombatPathingSearchPolicyStandard_LoadGame(CombatPathingSearchPolicyStandard* a_record, LoadSource* a_source);

class LoadedObjectWithRecords;

void CombatPathRequest_LoadGame_CombatPathingGoalPolicyFindAttackLocation(LoadedObjectWithRecords* a_object, LoadSource* a_source);

// Loads the first part through CombatPathRequest_LoadGame_CombatPathingGoalPolicyFindAttackLocation, then the object pointer at +0x30, the records at +0x38 and +0x40 and
// the record at +0xa0 from the source.
class LoadedObjectWithRecords
{
public:
	void CombatPathRequestGeneric_LoadGame_CombatPathingGoalPolicyFindAttackLocation(LoadSource* a_source);

	void*                  unk00;     // 00
	void*                  unk08;     // 08
	void*                  unk10;     // 10
	void*                  unk18;     // 18
	void*                  unk20;     // 20
	void*                  unk28;     // 28
	NiPointer<NiRefObject> m_object;  // 30
	CombatRange           m_first;   // 38
	CombatRange           m_second;  // 40
	void*                  unk48;     // 48
	void*                  unk50;     // 50
	void*                  unk58;     // 58
	void*                  unk60;     // 60
	void*                  unk68;     // 68
	void*                  unk70;     // 70
	void*                  unk78;     // 78
	void*                  unk80;     // 80
	void*                  unk88;     // 88
	void*                  unk90;     // 90
	void*                  unk98;     // 98
	CombatPathingSearchPolicyStandard            m_third;   // A0
};

void LoadedObjectWithRecords::CombatPathRequestGeneric_LoadGame_CombatPathingGoalPolicyFindAttackLocation(LoadSource* apLoadGameBuffer)
{
	CombatPathRequest_LoadGame_CombatPathingGoalPolicyFindAttackLocation(this, apLoadGameBuffer);
	m_object = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
	CombatRange_LoadGame(&m_first, apLoadGameBuffer);
	CombatRange_LoadGame(&m_second, apLoadGameBuffer);
	CombatPathingSearchPolicyStandard_LoadGame(&m_third, apLoadGameBuffer);
}
}   // namespace ns_CombatPathRequestGeneric_LoadGame_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x141114c60  game/ai/combat/CombatPath.inl:73
namespace ns_CombatPathT_LoadGame_CombatBehaviorFindAttackLocation {
struct BSPathingRequest {
    virtual void Delete(int flags);
    long uiRefCount;
};

struct PathingStreamLoadGame {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(PathingStreamLoadGame*, long**);
    };
    Vtbl* vtbl;
    uint64_t apLoadGameBuffer;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void UpdatePath(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual BSPathingRequest* fn90();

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
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    int mode;
    uint32_t unkBC;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t subD0_00;
    uint64_t subD0_08;
    uint64_t subD0_10;
    uint64_t subD0_18;
    uint64_t subD0_20;
    uint64_t subD0_28;
    uint64_t subD0_30;
    uint64_t subD0_38;
    uint64_t subD0_40;
    uint64_t subD0_48;
    uint64_t subD0_50;
    uint64_t subD0_58;
    uint64_t subD0_60;
    uint64_t subD0_68;
    uint64_t subD0_70;
    uint64_t subD0_78;
    uint64_t subD0_80;
    uint64_t subD0_88;
    uint64_t subD0_90;
    uint64_t subD0_98;
    uint64_t subD0_a0;
    uint64_t subD0_a8;
    uint64_t subD0_b0;
    uint64_t sub188;
};

extern "C" {
void CombatSharedPathT_CombatCoveredPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequestGeneric_LoadGame_CombatPathingGoalPolicyFindAttackLocation(void* sub, void* arg);
void CombatPathDestinationLocation_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(PathingStreamLoadGame* obj, void* arg);
void PathingStreamLoadGame_dtor(PathingStreamLoadGame* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, BSPathingRequest** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, BSPathingRequest** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::UpdatePath(void* apLoadGameBuffer) {
    CombatSharedPathT_CombatCoveredPath_LoadGame(this, apLoadGameBuffer);
    CombatPathRequestGeneric_LoadGame_CombatPathingGoalPolicyFindAttackLocation(&subD0_00, apLoadGameBuffer);
    CombatPathDestinationLocation_LoadGame(&sub188, apLoadGameBuffer);
    if (mode == 8) {
        PathingStreamLoadGame stream;
        PathingStreamLoadGame_ctor(&stream, apLoadGameBuffer);
        long* sppath = 0;
        stream.vtbl->fn70(&stream, &sppath);
        BSPathingRequest* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->uiRefCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sp, &sppath);
        BSPathingRequest* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->uiRefCount) == 0) {
            tmp->Delete(1);
        }
        long* p = sppath;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&stream);
    } else if (mode == 7) {
        BSPathingRequest* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->uiRefCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sp);
        BSPathingRequest* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->uiRefCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatBehaviorFindAttackLocation

// @f4 0x141114dd0  game/ai/combat/CombatPath.inl:73
namespace ns_CombatPathT_LoadGame_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation {
struct BSPathingRequest {
    virtual void Delete(int flags);
    long uiRefCount;
};

struct PathingStreamLoadGame {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(PathingStreamLoadGame*, long**);
    };
    Vtbl* vtbl;
    uint64_t apLoadGameBuffer;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual BSPathingRequest* fn90();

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
    int mode;
    uint32_t unk84;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t sub1_00;
    uint64_t sub1_08;
    uint64_t sub1_10;
    uint64_t sub1_18;
    uint64_t sub1_20;
    uint64_t sub1_28;
    uint64_t sub1_30;
    uint64_t sub1_38;
    uint64_t sub1_40;
    uint64_t sub1_48;
    uint64_t sub1_50;
    uint64_t sub1_58;
    uint64_t sub1_60;
    uint64_t sub1_68;
    uint64_t sub1_70;
    uint64_t sub1_78;
    uint64_t sub1_80;
    uint64_t sub1_88;
    uint64_t sub1_90;
    uint64_t sub1_98;
    uint64_t sub1_a0;
    uint64_t sub1_a8;
    uint64_t sub1_b0;
    uint64_t sub2;
};

extern "C" {
void CombatSharedPathT_CombatPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequestGeneric_LoadGame_CombatPathingGoalPolicyFindAttackLocation(void* sub, void* arg);
void CombatPathDestinationLocation_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(PathingStreamLoadGame* obj, void* arg);
void PathingStreamLoadGame_dtor(PathingStreamLoadGame* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, BSPathingRequest** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, BSPathingRequest** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* apLoadGameBuffer) {
    CombatSharedPathT_CombatPath_LoadGame(this, apLoadGameBuffer);
    CombatPathRequestGeneric_LoadGame_CombatPathingGoalPolicyFindAttackLocation(&sub1_00, apLoadGameBuffer);
    CombatPathDestinationLocation_LoadGame(&sub2, apLoadGameBuffer);
    if (mode == 8) {
        PathingStreamLoadGame stream;
        PathingStreamLoadGame_ctor(&stream, apLoadGameBuffer);
        long* sppath = 0;
        stream.vtbl->fn70(&stream, &sppath);
        BSPathingRequest* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->uiRefCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sp, &sppath);
        BSPathingRequest* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->uiRefCount) == 0) {
            tmp->Delete(1);
        }
        long* p = sppath;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&stream);
    } else if (mode == 7) {
        BSPathingRequest* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->uiRefCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sp);
        BSPathingRequest* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->uiRefCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x141114f40  game/ai/combat/CombatPath.inl:73
namespace ns_CombatPathT_LoadGame_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation {
struct BSPathingRequest {
    virtual void Delete(int flags);
    long uiRefCount;
};

struct PathingStreamLoadGame {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(PathingStreamLoadGame*, long**);
    };
    Vtbl* vtbl;
    uint64_t apLoadGameBuffer;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual BSPathingRequest* fn90();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    int mode;
    uint32_t unk44;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t sub1;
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
    uint64_t unk128;
    uint64_t sub2;
};

extern "C" {
void CombatCoveredPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequestGeneric_LoadGame_CombatPathingGoalPolicyFindAttackLocation(void* sub, void* arg);
void CombatPathDestinationLocation_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(PathingStreamLoadGame* obj, void* arg);
void PathingStreamLoadGame_dtor(PathingStreamLoadGame* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, BSPathingRequest** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, BSPathingRequest** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* apLoadGameBuffer) {
    CombatCoveredPath_LoadGame(this, apLoadGameBuffer);
    CombatPathRequestGeneric_LoadGame_CombatPathingGoalPolicyFindAttackLocation(&sub1, apLoadGameBuffer);
    CombatPathDestinationLocation_LoadGame(&sub2, apLoadGameBuffer);
    if (mode == 8) {
        PathingStreamLoadGame stream;
        PathingStreamLoadGame_ctor(&stream, apLoadGameBuffer);
        long* sppath = 0;
        stream.vtbl->fn70(&stream, &sppath);
        BSPathingRequest* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->uiRefCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sp, &sppath);
        BSPathingRequest* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->uiRefCount) == 0) {
            tmp->Delete(1);
        }
        long* p = sppath;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&stream);
    } else if (mode == 7) {
        BSPathingRequest* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->uiRefCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sp);
        BSPathingRequest* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->uiRefCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x1411150b0  game/ai/combat/CombatPath.inl:73
namespace ns_CombatPathT_LoadGame_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation {
struct BSPathingRequest {
    virtual void Delete(int flags);
    long uiRefCount;
};

struct PathingStreamLoadGame {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(PathingStreamLoadGame*, long**);
    };
    Vtbl* vtbl;
    uint64_t apLoadGameBuffer;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual BSPathingRequest* fn90();

    uint64_t unk08;
    uint32_t unk10;
    int mode;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t sub1;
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
    uint64_t sub2;
};

extern "C" {
void CombatPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequestGeneric_LoadGame_CombatPathingGoalPolicyFindAttackLocation(void* sub, void* arg);
void CombatPathDestinationLocation_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(PathingStreamLoadGame* obj, void* arg);
void PathingStreamLoadGame_dtor(PathingStreamLoadGame* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, BSPathingRequest** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, BSPathingRequest** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* apLoadGameBuffer) {
    CombatPath_LoadGame(this, apLoadGameBuffer);
    CombatPathRequestGeneric_LoadGame_CombatPathingGoalPolicyFindAttackLocation(&sub1, apLoadGameBuffer);
    CombatPathDestinationLocation_LoadGame(&sub2, apLoadGameBuffer);
    if (mode == 8) {
        PathingStreamLoadGame stream;
        PathingStreamLoadGame_ctor(&stream, apLoadGameBuffer);
        long* sppath = 0;
        stream.vtbl->fn70(&stream, &sppath);
        BSPathingRequest* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->uiRefCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sp, &sppath);
        BSPathingRequest* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->uiRefCount) == 0) {
            tmp->Delete(1);
        }
        long* p = sppath;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&stream);
    } else if (mode == 7) {
        BSPathingRequest* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->uiRefCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sp);
        BSPathingRequest* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->uiRefCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x141115220  game/ai/combat/combatpathingrequestgeneric.inl:73
namespace ns_CombatPathingRequestGeneric_LoadGame_CombatPathingGoalPolicyFindAttackLocation {


struct LoadSource;


class CombatNavmeshSearch;

void CombatRange_LoadGame(CombatRange* a_record, LoadSource* a_source);
NiRefObject* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(LoadSource* a_source);

class LoadedObjectBase
{
public:
	void CombatPathingRequest_LoadGame(LoadSource* a_source);

	void* unk000;  // 000
	void* unk008;  // 008
	void* unk010;  // 010
	void* unk018;  // 018
	void* unk020;  // 020
	void* unk028;  // 028
	void* unk030;  // 030
	void* unk038;  // 038
	void* unk040;  // 040
	void* unk048;  // 048
	void* unk050;  // 050
	void* unk058;  // 058
	void* unk060;  // 060
	void* unk068;  // 068
	void* unk070;  // 070
	void* unk078;  // 078
	void* unk080;  // 080
	void* unk088;  // 088
	void* unk090;  // 090
	void* unk098;  // 098
	void* unk0A0;  // 0A0
	void* unk0A8;  // 0A8
	void* unk0B0;  // 0B0
	void* unk0B8;  // 0B8
	void* unk0C0;  // 0C0
	void* unk0C8;  // 0C8
	void* unk0D0;  // 0D0
	void* unk0D8;  // 0D8
	void* unk0E0;  // 0E0
	void* unk0E8;  // 0E8
	void* unk0F0;  // 0F0
	void* unk0F8;  // 0F8
	void* unk100;  // 100
	void* unk108;  // 108
	void* unk110;  // 110
	void* unk118;  // 118
	void* unk120;  // 120
	void* unk128;  // 128
	void* unk130;  // 130
	void* unk138;  // 138
	unsigned int unk140;  // 140
	unsigned int unk144;  // 144
	unsigned int unk148;  // 148
	unsigned int unk14C;  // 14C
	unsigned int unk150;  // 150
	unsigned int unk154;  // 154
	NiPointer<NiRefObject> unk158;  // 158
	void* unk160;  // 160
	void* unk168;  // 168
	void* unk170;  // 170
	void* unk178;  // 178
	void* unk180;  // 180
	void* unk188;  // 188
};

void CombatPathingSearchPolicyStandard_LoadGame(CombatPathingSearchPolicyStandard* a_record, LoadSource* a_source);

class LoadedObject : public LoadedObjectBase
{
public:
	void CombatPathingRequestGeneric_LoadGame_CombatPathingGoalPolicyFindAttackLocation(LoadSource* a_source);

	NiPointer<NiRefObject>  m_object;    // 190
	CombatRange            m_record198; // 198
	CombatRange            m_record1A0; // 1A0
	void*                   unk1A8;    // 1A8
	void*                   unk1B0;    // 1B0
	void*                   unk1B8;    // 1B8
	void*                   unk1C0;    // 1C0
	void*                   unk1C8;    // 1C8
	void*                   unk1D0;    // 1D0
	void*                   unk1D8;    // 1D8
	void*                   unk1E0;    // 1E0
	void*                   unk1E8;    // 1E8
	void*                   unk1F0;    // 1F0
	void*                   unk1F8;    // 1F8
	CombatPathingSearchPolicyStandard            m_record200; // 200
};

void LoadedObject::CombatPathingRequestGeneric_LoadGame_CombatPathingGoalPolicyFindAttackLocation(LoadSource* apLoadGameBuffer)
{
	LoadedObjectBase::CombatPathingRequest_LoadGame(apLoadGameBuffer);
	m_object = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
	CombatRange_LoadGame(&m_record198, apLoadGameBuffer);
	CombatRange_LoadGame(&m_record1A0, apLoadGameBuffer);
	CombatPathingSearchPolicyStandard_LoadGame(&m_record200, apLoadGameBuffer);
}
}   // namespace ns_CombatPathingRequestGeneric_LoadGame_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x1411152b0  game/ai/combat/CombatBlackboard.inl:644
namespace ns_CombatStaticBlackboard_LoadGame_CombatBehaviorContextFindAttackLocation {
// addr: 0x140886780
// src: reasoned name

extern "C" {
void* BSTSingletonImplicit_QInstance_CombatBehaviorContextFindAttackLocation(void*);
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
    void CombatStaticBlackboard_LoadGame_CombatBehaviorContextFindAttackLocation(void* arg2);
};

void Context::CombatStaticBlackboard_LoadGame_CombatBehaviorContextFindAttackLocation(void* apLoadGameBuffer)
{
    void* arg1 = this;
    uint64_t memberName;
    ShapeList* list = (ShapeList*)BSTSingletonImplicit_QInstance_CombatBehaviorContextFindAttackLocation(arg1);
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
}   // namespace ns_CombatStaticBlackboard_LoadGame_CombatBehaviorContextFindAttackLocation

// @f4 0x1411153c0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_CombatNavmeshSearchNode {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_CombatNavmeshSearchNode()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_CombatNavmeshSearchNode

// @f4 0x1411153d0  game/ai/combat/CombatSharedPath.h:26
namespace ns_CombatSharedPath_Parameters {
struct Flags {
    uint64_t value;
    void Set(uint64_t mask) { value |= mask; }
};

extern "C" uint64_t* CombatSharedPath_Parameters(uint64_t* self, Flags aParameters, float afDistance)
{
    uint64_t r8 = static_cast<uint64_t>(static_cast<uint32_t>(static_cast<int64_t>(afDistance)));
    aParameters.Set(0x8000ULL);
    uint64_t rdx = aParameters.value & 0xffffffffffffULL;
    r8 = (r8 << 0x30) | rdx;
    *self = r8;
    return self;
}
}   // namespace ns_CombatSharedPath_Parameters

// @f4 0x141115420  bscore/bsthashmap.h:216
namespace ns_BSTHashMapBase_QContainsKey_CombatNavmeshSearchNode {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_QContainsKeyImpl_CombatNavmeshSearchNode(void*);

void BSTHashMapBase_QContainsKey_CombatNavmeshSearchNode(Object* apArg1)
{
    BSTScatterTableBase_QContainsKeyImpl_CombatNavmeshSearchNode(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_QContainsKey_CombatNavmeshSearchNode

// @f4 0x141115430  bscore/BSTScatterTable.h:360
namespace ns_BSTScatterTableKernel_QContainsKey_CombatNavmeshSearchNode {
struct Entry { uint32_t key; char pad[0x2c]; Entry* next; };

struct Table {
    uint8_t pad0[4];
    uint32_t capacity;
    uint8_t pad8[8];
    Entry* sentinel;

    __forceinline Entry* find(const Entry* entries, uint32_t hash, const uint32_t& key) const
    {
        Entry* result = 0;
        if (entries) {
            Entry* entry = (Entry*)&entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) { result = entry; break; }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return result;
    }
};

bool BSTScatterTableKernel_QContainsKey_CombatNavmeshSearchNode(Table* table, const Entry* apTable, uint32_t auiHashValue, const uint32_t& aKey) { return table->find(apTable, auiHashValue, aKey) ? true : false; }
}   // namespace ns_BSTScatterTableKernel_QContainsKey_CombatNavmeshSearchNode

// @f4 0x141115480  bscore/BSTScatterTable.h:1138
namespace ns_BSTScatterTableBase_QContainsKeyImpl_CombatNavmeshSearchNode {
struct HashEntry
{
    uint32_t key;                     // 0x00
    char pad04[0x2c];
    HashEntry* next;        // 0x30: null when the slot is empty
};

struct HashTable
{
    uint32_t pad00;
    uint32_t capacity;                // 0x04: power of two
    char pad08[0x8];
    HashEntry* sentinel;    // 0x10: end of a chain
    char pad18[0x8];
    HashEntry* entries;     // 0x20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

static inline HashEntry* Find(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key)
{
    HashEntry* result = 0;
    if (entries)
    {
        HashEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == *key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}

// True when the table holds an entry for the key.
bool BSTScatterTableBase_QContainsKeyImpl_CombatNavmeshSearchNode(HashTable* table, const uint32_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    HashEntry* entry = Find(table, table->entries, hash, aKey);
    return entry ? true : false;
}
}   // namespace ns_BSTScatterTableBase_QContainsKeyImpl_CombatNavmeshSearchNode

// @f4 0x141115550  bscore/bstsingleton.h:412
namespace ns_BSTSingletonImplicit_QInstance_CombatBehaviorContextFindAttackLocation {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);
extern "C" int atexit_atonexit(void (*function)());
void atexit_BSTSingletonImplicit_instance_CombatBehaviorContextFindAttackLocation();

// BSTArray<T> with the heap allocator.  src: shared header layout
struct SingletonArray {
    SingletonArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// one-time initialization state: 0 = not started, 1 = in progress, 2 = done; shared between threads.  src: reasoned
extern volatile long BSTSingletonImplicit_initBarrier_CombatBehaviorContextFindAttackLocation;
extern uint32_t BSTSingletonImplicit_local_static_guard_CombatBehaviorContextFindAttackLocation;
extern SingletonArray BSTSingletonImplicit_instance_CombatBehaviorContextFindAttackLocation;

// src: reasoned name (thread-safe accessor of a function-static BSTArray singleton)
SingletonArray* GetSingletonArray()
{
    long state = BSTSingletonImplicit_initBarrier_CombatBehaviorContextFindAttackLocation;
    if (state != 2) {
        state = _InterlockedCompareExchange(&BSTSingletonImplicit_initBarrier_CombatBehaviorContextFindAttackLocation, 1, 0);
        if (state == 1) {
            uint32_t spins = 0;
            do {
                Sleep(spins < 10000 ? (++spins, 0) : 1);
                state = BSTSingletonImplicit_initBarrier_CombatBehaviorContextFindAttackLocation;
            } while (state == 1);
        }
    }
    if (!(BSTSingletonImplicit_local_static_guard_CombatBehaviorContextFindAttackLocation & 1)) {
        BSTSingletonImplicit_local_static_guard_CombatBehaviorContextFindAttackLocation |= 1;
        BSTSingletonImplicit_instance_CombatBehaviorContextFindAttackLocation.SingletonArray::SingletonArray();
        atexit_atonexit(atexit_BSTSingletonImplicit_instance_CombatBehaviorContextFindAttackLocation);
    }
    if (state == 0) {
        _mm_mfence();
        BSTSingletonImplicit_initBarrier_CombatBehaviorContextFindAttackLocation = 2;
    }
    return &BSTSingletonImplicit_instance_CombatBehaviorContextFindAttackLocation;
}
}   // namespace ns_BSTSingletonImplicit_QInstance_CombatBehaviorContextFindAttackLocation

// @f4 0x1411156d0  game/ai/combat/CombatPath.inl:112
namespace ns_CombatPathRequest_Queue_CombatPathingGoalPolicyFindAttackLocation {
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
bool CombatPathRequest_Queue_CombatPathingGoalPolicyFindAttackLocation(BSPathingRequest** self, void* apPath) {
    return CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, apPath, SmartPtr(*self));
}
}   // namespace ns_CombatPathRequest_Queue_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x141115720  game/ai/combat/CombatPath.h:272
namespace ns_CombatPathT_QueueRequest_CombatBehaviorFindAttackLocation {
extern "C" {
uint8_t CombatPathManager_QueuePath(void* mgr, void* self, void** out);
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
}

uint8_t CombatPathT_QueueRequest_CombatBehaviorFindAttackLocation(uint8_t* self)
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
}   // namespace ns_CombatPathT_QueueRequest_CombatBehaviorFindAttackLocation

// @f4 0x141115780  game/ai/combat/CombatPath.h:272
extern "C" {
uint8_t CombatPathManager_QueuePath(void* mgr, void* self, void** out);
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
}

uint8_t CombatPathT_QueueRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation(uint8_t* self)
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

// @f4 0x1411157e0  game/ai/combat/CombatPath.h:272
extern "C" {
uint8_t CombatPathManager_QueuePath(void* mgr, void* self, void** out);
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
}

uint8_t CombatPathT_QueueRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation(uint8_t* self)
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

// @f4 0x141115840  game/ai/combat/CombatPath.h:272
namespace ns_CombatPathT_QueueRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation {
extern "C" {
uint8_t CombatPathManager_QueuePath(void* mgr, void* self, void** out);
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
}

uint8_t CombatPathT_QueueRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation(uint8_t* self)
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
}   // namespace ns_CombatPathT_QueueRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x1411158a0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_CombatNavmeshSearchNode {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_BSTScatterTableBase_Rehash_CombatNavmeshSearchNode
{
    unsigned int key;
    unsigned int pad04;
    void* value[5];
    Entry_BSTScatterTableBase_Rehash_CombatNavmeshSearchNode* next;
};

struct Table_BSTScatterTableBase_Rehash_CombatNavmeshSearchNode
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_CombatNavmeshSearchNode* entries;
};

void BSTScatterTableKernel_SetAt_CombatNavmeshSearchNode_BSTScatterTableHeapAllocator(Table_BSTScatterTableBase_Rehash_CombatNavmeshSearchNode* table, Entry_BSTScatterTableBase_Rehash_CombatNavmeshSearchNode* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_CombatNavmeshSearchNode* source);

void BSTScatterTableBase_Rehash_CombatNavmeshSearchNode(Table_BSTScatterTableBase_Rehash_CombatNavmeshSearchNode* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_BSTScatterTableBase_Rehash_CombatNavmeshSearchNode* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_CombatNavmeshSearchNode* entries = (Entry_BSTScatterTableBase_Rehash_CombatNavmeshSearchNode*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_CombatNavmeshSearchNode), 0, false);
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
        Entry_BSTScatterTableBase_Rehash_CombatNavmeshSearchNode* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_2(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_CombatNavmeshSearchNode_BSTScatterTableHeapAllocator(table, table->entries, hash, e);
            }
            ++e;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_CombatNavmeshSearchNode

// @f4 0x141115a10  game/ai/combat/CombatBehaviorTreeNode.inl:357
namespace ns_CombatBehaviorTreeCreateContextNode_SaveGame_CombatBehaviorContextFindAttackLocation {
// Table that holds a base pointer and a 32-bit element index at 0x120.
struct CombatBehaviorThread
{
    void* Stack_pBuffer;   // 0x000
    void* unk008;   // 0x008
    void* unk010;   // 0x010
    void* StackFrameArray_ExtendedBuffer_Core_Buffer;   // 0x018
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
    uint32_t uiStackPosition;   // 0x120
};

// Consumes one element of the table together with the caller's argument.
void CombatStaticBlackboard_SaveGame_CombatBehaviorContextFindAttackLocation(void* element, void* arg);

// Resolves the source's element and forwards it.
void CombatBehaviorTreeCreateContextNode_SaveGame_CombatBehaviorContextFindAttackLocation(void* unused, CombatBehaviorThread* apThread, void* apSaveGameBuffer)
{
    CombatStaticBlackboard_SaveGame_CombatBehaviorContextFindAttackLocation(static_cast<char*>(apThread->Stack_pBuffer) + apThread->uiStackPosition, apSaveGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_SaveGame_CombatBehaviorContextFindAttackLocation

// @f4 0x141115a30  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorFindAllyAttackLocation {
// A save buffer for one form.  src: RTTI
class BGSSaveFormBuffer : public BGSSaveGameBuffer {
};

// src: RTTI (class key)

// class key unknown (no RTTI)
class AITimer {
public:
    // AITimer::SaveGame  // src: modding community (Buffout 4 PDB)
    void AITimer_SaveGame(BGSSaveGameBuffer* buffer);

    uint8_t data[0x8];  // src: reasoned (the gap to the next field)
};

// src: RTTI (class key)
class CombatObject;
// class key unknown (no RTTI)

// Saves and loads combat objects by id.  src: modding community (Buffout 4 PDB)
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT;

template <>
class CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {
public:
    // CombatObjectT<CombatObject,CombatObjectSaveLoadManager,BGSSaveGameBuffer,BGSLoadGameBuffer>::Save  // src: modding community (Buffout 4 PDB)
    static void CombatObjectT_Save_CombatObject(BGSSaveGameBuffer* buffer, CombatObject* object);
};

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
class CombatBehaviorFindAllyAttackLocation {
public:
    CombatObject* combatObject00;
    AITimer aiTimer08;
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void SaveGame(CombatBehaviorThread* thread, BGSSaveFormBuffer* buffer);
};

// Saves the current CombatBehaviorFindAllyAttackLocation's state.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindAllyAttackLocation>::SaveGame(CombatBehaviorThread* apThread, BGSSaveFormBuffer* apSaveGameBuffer)
{
    CombatBehaviorFindAllyAttackLocation* object = apThread->GetObject<CombatBehaviorFindAllyAttackLocation>();
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::CombatObjectT_Save_CombatObject(apSaveGameBuffer, object->combatObject00);
    object->aiTimer08.AITimer_SaveGame(apSaveGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorFindAllyAttackLocation

// @f4 0x141115a70  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorFindAttackLocation {
extern "C" void CombatObjectT_Save_CombatObject(void* self, void* value);
extern "C" void AITimer_SaveGame(void* self, void* value);

extern "C" void CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorFindAttackLocation(uint8_t* self, uint8_t* apThread, void* apSaveGameBuffer)
{
    uint64_t offset = *reinterpret_cast<uint32_t*>(apThread + 0x120);
    uint8_t* base = reinterpret_cast<uint8_t*>(offset + *reinterpret_cast<uint64_t*>(apThread));
    void* value = *reinterpret_cast<void**>(base);
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, value);
    void* value2 = *reinterpret_cast<void**>(base + 8);
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, value2);
    AITimer_SaveGame(base + 0x10, apSaveGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorFindAttackLocation

// @f4 0x141115ac0  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorFindHoldPositionAttackLocation {
// A save buffer for one form.  src: RTTI
class BGSSaveFormBuffer : public BGSSaveGameBuffer {
};

// src: RTTI (class key)

// class key unknown (no RTTI)
class AITimer {
public:
    // AITimer::SaveGame  // src: modding community (Buffout 4 PDB)
    void AITimer_SaveGame(BGSSaveGameBuffer* buffer);

    uint8_t data[0x8];  // src: reasoned (the gap to the next field)
};

// src: RTTI (class key)
class CombatObject;
// class key unknown (no RTTI)

// Saves and loads combat objects by id.  src: modding community (Buffout 4 PDB)
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT;

template <>
class CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {
public:
    // CombatObjectT<CombatObject,CombatObjectSaveLoadManager,BGSSaveGameBuffer,BGSLoadGameBuffer>::Save  // src: modding community (Buffout 4 PDB)
    static void CombatObjectT_Save_CombatObject(BGSSaveGameBuffer* buffer, CombatObject* object);
};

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
class CombatBehaviorFindHoldPositionAttackLocation {
public:
    CombatObject* combatObject00;
    AITimer aiTimer08;
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void SaveGame(CombatBehaviorThread* thread, BGSSaveFormBuffer* buffer);
};

// Saves the current CombatBehaviorFindHoldPositionAttackLocation's state.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindHoldPositionAttackLocation>::SaveGame(CombatBehaviorThread* apThread, BGSSaveFormBuffer* apSaveGameBuffer)
{
    CombatBehaviorFindHoldPositionAttackLocation* object = apThread->GetObject<CombatBehaviorFindHoldPositionAttackLocation>();
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::CombatObjectT_Save_CombatObject(apSaveGameBuffer, object->combatObject00);
    object->aiTimer08.AITimer_SaveGame(apSaveGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorFindHoldPositionAttackLocation

// @f4 0x141115b00  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorFindLateralAttackLocation {
// Serialization helpers used by combat behavior tree nodes.
void CombatObjectT_Save_CombatObject(void* writer, void* object);
void AITimer_SaveGame(float* value, void* writer);

// The three fields of a find-lateral-attack-location result that the tree reports.
struct LateralAttackLocationRecord {
    void* first;
    void* second;
    float lateral[2];
};

// A behavior node's data table: the base address of its records and the offset of
// the active record.
struct BehaviorNodeData {
    void* records;
    uint8_t padding[0x118];
    uint32_t activeOffset;
};

// src: RTTI (virtual slot 6 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindLateralAttackLocation>).
// Reports the two linked objects and the lateral offset of the chosen attack location.
void CombatBehaviorFindLateralAttackLocation_ReportLocation(void* self, BehaviorNodeData* apThread, void* apSaveGameBuffer)
{
    LateralAttackLocationRecord* record = (LateralAttackLocationRecord*)((char*)apThread->records + apThread->activeOffset);
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, record->first);
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, record->second);
    AITimer_SaveGame(record->lateral, apSaveGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorFindLateralAttackLocation

// @f4 0x141115b50  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorSetBlackboardData {
// Does nothing (an empty override or callback).
void CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorSetBlackboardData()
{
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorSetBlackboardData

// @f4 0x141115b60  game/ai/combat/CombatPath.inl:175
namespace ns_CombatPathRequest_SaveGame_CombatPathingGoalPolicyFindAttackLocation {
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
void CombatPathRequest_SaveGame_CombatPathingGoalPolicyFindAttackLocation(Holder* holder)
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
}   // namespace ns_CombatPathRequest_SaveGame_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x141115c60  game/ai/combat/CombatPath.inl:53
namespace ns_CombatPathT_SaveGame_CombatBehaviorFindAttackLocation {
// External engine routines, named by their addresses in the executable.
extern "C" {
void CombatSharedPathT_CombatCoveredPath_SaveGame(void* self, void* request);
void CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyFindAttackLocation(void* sharedPath, void* request);
void CombatPathDestinationLocation_SaveGame(void* coveredData, void* request);
void PathingStreamSaveGame_ctor(void* stream, void* request);
void PathingStreamSaveGame_dtor(void* stream);
bool CombatPathManager_GetPath(void* manager, void* path, void* out);
void BSPathingSolution_dtor(void* object);
void MemoryManager_UpdateInitState(void* tracker, void* node);
void MemoryManager_Deallocate(void* tracker, void* object, void* tag);
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern int MemoryManager_Instance_uiinitFence;
extern void* MemoryManager_Instance_cbuffer;
}

// A reference-counted path object. The counter lives in the object itself.
struct PathObject {
    volatile long refCount;
};

// A stream that serializes a path. The vtable is installed by PathingStreamSaveGame_ctor;
// slot 13 (offset 0x68) writes a path handle into the stream.
class BGSSaveGameBuffer;
struct PathingStreamSaveGame {
    virtual void slot00() = 0;
    virtual void slot01() = 0;
    virtual void slot02() = 0;
    virtual void slot03() = 0;
    virtual void slot04() = 0;
    virtual void slot05() = 0;
    virtual void slot06() = 0;
    virtual void slot07() = 0;
    virtual void slot08() = 0;
    virtual void slot09() = 0;
    virtual void slot10() = 0;
    virtual void DoWriteNumericID() = 0;
    virtual void DoWritePathingRequest() = 0;
    virtual void Write(void* out) = 0;

    BGSSaveGameBuffer* request;
};

struct StreamStorage {
    void* vtable;
    void* request;
};

// Combat path object (RTTI owner of this virtual slot). Stand-in fields keep
// the layout of the members this method touches.
struct CombatPath {
    int unk000;
    int unk004;
    int m_uiRefCount;
    int unk00C;
    int hActor_iBits;
    int eState;
    int eLastState;
    int eSpeed;
    int RetryTimer_fStartTime;
    int RetryTimer_fTargetTime;
    int WaitTimer_fStartTime;
    int WaitTimer_fTargetTime;
    int unk030;
    int unk034;
    int Flags_Flags;
    int unk03C;
    int unk040;
    int unk044;
    int unk048;
    int unk04C;
    int unk050;
    int unk054;
    int unk058;
    int unk05C;
    int unk060;
    int unk064;
    int unk068;
    int unk06C;
    int unk070;
    int unk074;
    int unk078;
    int unk07C;
    int unk080;
    int unk084;
    int unk088;
    int unk08C;
    int unk090;
    int unk094;
    int unk098;
    int unk09C;
    int unk0A0;
    int unk0A4;
    int unk0A8;
    int unk0AC;
    int unk0B0;
    int unk0B4;
    int m_state;                 // 0xb8
    int unk0BC;
    int unk0C0;
    int unk0C4;
    int unk0C8;
    int unk0CC;
    void* m_sharedPath;          // 0xd0
    int unk0D8;
    int unk0DC;
    int unk0E0;
    int unk0E4;
    int unk0E8;
    int unk0EC;
    int unk0F0;
    int unk0F4;
    int unk0F8;
    int unk0FC;
    int unk100;
    int unk104;
    int unk108;
    int unk10C;
    int unk110;
    int unk114;
    int unk118;
    int unk11C;
    int unk120;
    int unk124;
    int unk128;
    int unk12C;
    int unk130;
    int unk134;
    int unk138;
    int unk13C;
    int unk140;
    int unk144;
    int unk148;
    int unk14C;
    int unk150;
    int unk154;
    int unk158;
    int unk15C;
    int unk160;
    int unk164;
    int unk168;
    int unk16C;
    int unk170;
    int unk174;
    int unk178;
    int unk17C;
    int unk180;
    int unk184;
    void* m_coveredData;         // 0x188

    void WritePath(void* request);
};

// src: RTTI (CombatPathT owner, virtual slot 3); reasoned name.
void CombatPath::WritePath(void* apSaveGameBuffer) {
    CombatSharedPathT_CombatCoveredPath_SaveGame(this, apSaveGameBuffer);
    CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyFindAttackLocation(&m_sharedPath, apSaveGameBuffer);
    CombatPathDestinationLocation_SaveGame(&m_coveredData, apSaveGameBuffer);

    if (m_state == 8) {
        StreamStorage storage;
        PathingStreamSaveGame_ctor(&storage, apSaveGameBuffer);

        PathObject* sppath = 0;
        CombatPathManager_GetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sppath);

        PathingStreamSaveGame& stream = *reinterpret_cast<PathingStreamSaveGame*>(&storage);
        stream.Write(&sppath);

        PathObject* p = sppath;
        if (p != 0 && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, 0);
        }
        PathingStreamSaveGame_dtor(&storage);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatBehaviorFindAttackLocation

// @f4 0x141115d40  game/ai/combat/CombatPath.inl:53
namespace ns_CombatPathT_SaveGame_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation {
extern "C" {
void CombatSharedPathT_CombatPath_SaveGame(void* p, void* arg);
void CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyFindAttackLocation(void* p, void* arg);
void CombatPathDestinationLocation_SaveGame(void* p, void* arg);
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

void CombatPathT_SaveGame_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation(uint8_t* self, void* apSaveGameBuffer)
{
    CombatSharedPathT_CombatPath_SaveGame(self, apSaveGameBuffer);
    CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyFindAttackLocation(self + 152, apSaveGameBuffer);
    CombatPathDestinationLocation_SaveGame(self + 336, apSaveGameBuffer);
    if (*reinterpret_cast<uint32_t*>(self + 128) == 8) {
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
}   // namespace ns_CombatPathT_SaveGame_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x141115e20  game/ai/combat/CombatPath.inl:53
extern "C" {
void CombatCoveredPath_SaveGame(void* p, void* arg);
void CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyFindAttackLocation(void* p, void* arg);
void CombatPathDestinationLocation_SaveGame(void* p, void* arg);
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

void CombatPathT_SaveGame_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation(uint8_t* self, void* arg)
{
    CombatCoveredPath_SaveGame(self, arg);
    CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyFindAttackLocation(self + 120, arg);
    CombatPathDestinationLocation_SaveGame(self + 304, arg);
    if (*reinterpret_cast<uint32_t*>(self + 64) == 8) {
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

// @f4 0x141115ef0  game/ai/combat/CombatPath.inl:53
extern "C" {
void CombatPath_SaveGame(void* p, void* arg);
void CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyFindAttackLocation(void* p, void* arg);
void CombatPathDestinationLocation_SaveGame(void* p, void* arg);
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

void CombatPathT_SaveGame_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation(uint8_t* self, void* arg)
{
    CombatPath_SaveGame(self, arg);
    CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyFindAttackLocation(self + 64, arg);
    CombatPathDestinationLocation_SaveGame(self + 248, arg);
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

// @f4 0x141115fc0  game/ai/combat/combatpathingrequestgeneric.inl:62
namespace ns_CombatPathingRequestGeneric_SaveGame_CombatPathingGoalPolicyFindAttackLocation {
struct Object;


struct Member1a0_Object
{
	char data[0x60];
};


struct Object
{
	char pad00[0x190];
	unsigned __int64 u190;
	CombatRange k198;
	Member1a0_Object k1a0;
	CombatPathingSearchPolicyStandard k200;
};

void CombatPathingRequest_SaveGame();
void CombatObjectT_Save_CombatObject(unsigned __int64, unsigned __int64);
void CombatRange_SaveGame(void*, unsigned __int64);
void CombatPathingSearchPolicyStandard_SaveGame(void*, unsigned __int64);

void CombatPathingRequestGeneric_SaveGame_CombatPathingGoalPolicyFindAttackLocation(Object* apThis, unsigned __int64 apSaveGameBuffer)
{
	CombatPathingRequest_SaveGame();
	CombatObjectT_Save_CombatObject(apSaveGameBuffer, apThis->u190);
	CombatRange_SaveGame(&apThis->k198, apSaveGameBuffer);
	CombatRange_SaveGame(&apThis->k1a0, apSaveGameBuffer);
	CombatPathingSearchPolicyStandard_SaveGame(&apThis->k200, apSaveGameBuffer);
}
}   // namespace ns_CombatPathingRequestGeneric_SaveGame_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x141116020  game/ai/combat/CombatBlackboard.inl:623
namespace ns_CombatStaticBlackboard_SaveGame_CombatBehaviorContextFindAttackLocation {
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

EntryList* BSTSingletonImplicit_QInstance_CombatBehaviorContextFindAttackLocation(Owner* owner);
void* BSFixedString_QString(void* object);
void BGSSaveGameBuffer_SaveString(BGSSaveGameBuffer* stream, void* value, int flag);
uint32_t BGSSaveGameBuffer_StartVariableSizedValue(BGSSaveGameBuffer* stream);
void BGSSaveGameBuffer_SaveVariableSizedValue(BGSSaveGameBuffer* stream, uint32_t count);
void BGSSaveGameBuffer_SaveVariableSizedValue_2(BGSSaveGameBuffer* stream, uint32_t size, uint32_t mark);

// Writes every entry of the owner's list to a stream, bracketed by its element count.
void CombatStaticBlackboard_SaveGame_CombatBehaviorContextFindAttackLocation(Owner* owner, BGSSaveGameBuffer* apSaveGameBuffer)
{
    EntryList* list = BSTSingletonImplicit_QInstance_CombatBehaviorContextFindAttackLocation(owner);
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
}   // namespace ns_CombatStaticBlackboard_SaveGame_CombatBehaviorContextFindAttackLocation

// @f4 0x1411160e0  game/ai/combat/CombatPathBuilder.inl:305
namespace ns_CombatNavmeshSearchT_Search_CombatPathingGoalPolicyFindAttackLocation_CombatPathingSearchPolicyTunnel {
extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3& operator=(const NiPoint3& r)
    {
        x = r.x;
        y = r.y;
        z = r.z;
        return *this;
    }
};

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
    const T& operator[](uint32_t i) const { return static_cast<const T*>(data)[i]; }
    T& Back() { return static_cast<T*>(data)[size - 1]; }
    const T& Back() const { return data[size - 1]; }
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

extern int32_t BSTArray_ForEach_lambda_03c43929(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach_lambda_03c43929(Shapes, fn) == 1;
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
            if (BSTArray_ForEach_lambda_03c43929(spSearchArea->Shapes, fn) != 1) {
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

class CombatPathingGoalPolicyFindAttackLocation {
public:
    uint8_t unk00[0x5c];
    NiPoint3 GoalLocation;
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t unk00[0x20];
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

// src: PC_PDB_2019 0x1411160e0
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::Search()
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
                NiPoint3 goalLocation = this->GoalLocation;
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
        eState = state;
    }

    if (eState != STATE_SEARCHING && !spRequest->CheckSearchCompleted(this)) {
        eState = STATE_FAILED;
    }
    return eState;
}
}   // namespace ns_CombatNavmeshSearchT_Search_CombatPathingGoalPolicyFindAttackLocation_CombatPathingSearchPolicyTunnel

// @f4 0x141116390  game/ai/combat/CombatPathBuilder.inl:305
namespace ns_CombatNavmeshSearchT_Search_CombatPathingGoalPolicyFindAttackLocation_CombatPathingSearchPolicyStandard {
extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3& operator=(const NiPoint3& r)
    {
        x = r.x;
        y = r.y;
        z = r.z;
        return *this;
    }
};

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
    const T& operator[](uint32_t i) const { return static_cast<const T*>(data)[i]; }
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

extern int32_t BSTArray_ForEach_lambda_03c43929(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach_lambda_03c43929(Shapes, fn) == 1;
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
            if (BSTArray_ForEach_lambda_03c43929(spSearchArea->Shapes, fn) != 1) {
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

class CombatPathingGoalPolicyFindAttackLocation {
public:
    uint8_t unk00[0x5c];
    NiPoint3 GoalLocation;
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

// src: PC_PDB_2019 0x141116390
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >::Search()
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
                NiPoint3 goalLocation = this->GoalLocation;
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
        eState = state;
    }

    if (eState != STATE_SEARCHING && !spRequest->CheckSearchCompleted(this)) {
        eState = STATE_FAILED;
    }
    return eState;
}
}   // namespace ns_CombatNavmeshSearchT_Search_CombatPathingGoalPolicyFindAttackLocation_CombatPathingSearchPolicyStandard

// @f4 0x1411168b0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_CombatNavmeshSearchNode_BSTScatterTableHeapAllocator {
struct ScatterEntry {
    uint32_t key;
    uint8_t val[44];
    ScatterEntry* next;
};

struct ScatterTable;

extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    __forceinline ScatterEntry* GetNewEntry(ScatterEntry* entries) {
        ScatterEntry* freeEntry = 0;
        if (freeCount) {
            uint32_t mask = capacity - 1;
            do {
                lastFreeIndex = (lastFreeIndex - 1) & mask;
                ScatterEntry* cand = &entries[lastFreeIndex];
                if (!cand->next) {
                    freeEntry = cand;
                }
            } while (!freeEntry);
            --freeCount;
        }
        return freeEntry;
    }
    bool SetAt(ScatterEntry* entries, uint32_t hash, ScatterEntry* srcEntry);
};

// src: PC_PDB_2019 0x1411168b0
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, ScatterEntry* apEntry) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            memcpy_s(entry, sizeof(ScatterEntry), apEntry, sizeof(ScatterEntry));
            entry->next = sentinel;
            --freeCount;
            result = true;
        } else {
            ScatterEntry* freeEntry = GetNewEntry(entries);
            uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
            ScatterEntry* home = &entries[existingHash & (capacity - 1)];
            if (entry == home) {
                memcpy_s(freeEntry, sizeof(ScatterEntry), apEntry, sizeof(ScatterEntry));
                freeEntry->next = entry->next;
                entry->next = freeEntry;
            } else {
                while (home->next != entry) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                home->next = freeEntry;
                memcpy_s(entry, sizeof(ScatterEntry), apEntry, sizeof(ScatterEntry));
                entry->next = sentinel;
            }
            result = true;
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_CombatNavmeshSearchNode_BSTScatterTableHeapAllocator

// @f4 0x141116a40  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_uint_CombatNavmeshSearchNode_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_CombatNavmeshSearchNode_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_CombatNavmeshSearchNode(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_uint_CombatNavmeshSearchNode_BSTScatterTableHeapAllocator(HashMap* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_CombatNavmeshSearchNode_NoOpPreviousValueFunctor(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_CombatNavmeshSearchNode(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_CombatNavmeshSearchNode_BSTScatterTableHeapAllocator

// @f4 0x141116bd0  game/ai/combat/CombatPath.h:269
namespace ns_CombatPathT_SetupDestination_CombatSharedPathT_CombatCoveredPath_CombatBehaviorFindAttackLocation {
// CombatPathT_SetupDestination_CombatSharedPathT_CombatCoveredPath_CombatBehaviorFindAttackLocation: passes itself to CombatPathDestinationLocation_SetupRequest of its part at +0x188.
// src: reasoned (name unknown)
struct Object;

struct BGSWorldLocation {
    uint64_t unk00;  // 00

    void CombatPathDestinationLocation_SetupRequest(Object* a_owner);
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    BGSWorldLocation part;  // 188

    void CombatPathT_SetupDestination_CombatSharedPathT_CombatCoveredPath_CombatBehaviorFindAttackLocation();
};

void Object::CombatPathT_SetupDestination_CombatSharedPathT_CombatCoveredPath_CombatBehaviorFindAttackLocation()
{
    part.CombatPathDestinationLocation_SetupRequest(this);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatSharedPathT_CombatCoveredPath_CombatBehaviorFindAttackLocation

// @f4 0x141116be0  game/ai/combat/CombatPath.h:269
namespace ns_CombatPathT_SetupDestination_CombatSharedPathT_CombatPath_CombatBehaviorFindAttackLocation {
// CombatPathT_SetupDestination_CombatSharedPathT_CombatPath_CombatBehaviorFindAttackLocation: passes itself to CombatPathDestinationLocation_SetupRequest of its part at +0x150.
// src: reasoned (name unknown)
struct Object;

struct BGSWorldLocation {
    uint64_t unk00;  // 00

    void CombatPathDestinationLocation_SetupRequest(Object* a_owner);
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    BGSWorldLocation part;  // 150

    void CombatPathT_SetupDestination_CombatSharedPathT_CombatPath_CombatBehaviorFindAttackLocation();
};

void Object::CombatPathT_SetupDestination_CombatSharedPathT_CombatPath_CombatBehaviorFindAttackLocation()
{
    part.CombatPathDestinationLocation_SetupRequest(this);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatSharedPathT_CombatPath_CombatBehaviorFindAttackLocation

// @f4 0x141116bf0  game/ai/combat/CombatPath.h:269
namespace ns_CombatPathT_SetupDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation {
// src: reasoned name

void* CombatPathDestinationLocation_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation(char* rcx)
{
    return CombatPathDestinationLocation_SetupRequest(rcx + 304, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x141116c00  game/ai/combat/CombatPath.h:269
namespace ns_CombatPathT_SetupDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation {
// src: reasoned name

void* CombatPathDestinationLocation_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation(char* rcx)
{
    return CombatPathDestinationLocation_SetupRequest(rcx + 248, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x141116c10  game/ai/combat/CombatPath.h:302
namespace ns_CombatPathRequest_SetupRequest_CombatPathingGoalPolicyFindAttackLocation {
// Does nothing (an empty override or callback).
void CombatPathRequest_SetupRequest_CombatPathingGoalPolicyFindAttackLocation()
{
}
}   // namespace ns_CombatPathRequest_SetupRequest_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x141116c20  game/ai/combat/CombatPath.h:270
namespace ns_CombatPathT_SetupRequest_CombatBehaviorFindAttackLocation {
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatBehaviorFindAttackLocation()
{
}
}   // namespace ns_CombatPathT_SetupRequest_CombatBehaviorFindAttackLocation

// @f4 0x141116c30  game/ai/combat/CombatPath.h:270
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation()
{
}

// @f4 0x141116c40  game/ai/combat/CombatPath.h:270
namespace ns_CombatPathT_SetupRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation {
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation()
{
}
}   // namespace ns_CombatPathT_SetupRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x141116c50  game/ai/combat/CombatPath.h:270
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation()
{
}

// @f4 0x141116c60  game/ai/combat/combatpathingrequestgeneric.inl:30
namespace ns_CombatPathingRequestGeneric_SetupSearch_CombatPathingGoalPolicyFindAttackLocation {
extern "C" uint8_t CombatPathingRequest_SetupSearch(void* self, void* arg);
extern "C" void* CombatNavmeshSearch_GetGoalPolicy_CombatPathingGoalPolicyFindAttackLocation(void* self);
extern "C" void CombatPathingGoalPolicyFindAttackLocation_operator_assign(void* self, void* arg);
extern "C" void* CombatNavmeshSearch_GetSearchPolicy_CombatPathingSearchPolicyStandard(void* self);

struct Vec3 {
    uint64_t x;
    uint64_t y;
    uint64_t z;
};

extern "C" uint8_t CombatPathingRequestGeneric_SetupSearch_CombatPathingGoalPolicyFindAttackLocation(uint8_t* self, void* apSearch)
{
    uint8_t result = CombatPathingRequest_SetupSearch(self, apSearch);
    if (result) {
        void* obj = CombatNavmeshSearch_GetGoalPolicy_CombatPathingGoalPolicyFindAttackLocation(apSearch);
        if (obj != nullptr) {
            CombatPathingGoalPolicyFindAttackLocation_operator_assign(obj, self + 0x168);
        }
        Vec3* out = static_cast<Vec3*>(CombatNavmeshSearch_GetSearchPolicy_CombatPathingSearchPolicyStandard(apSearch));
        if (out != nullptr) {
            out->x = *reinterpret_cast<uint64_t*>(self + 0x200);
            out->y = *reinterpret_cast<uint64_t*>(self + 0x208);
            out->z = *reinterpret_cast<uint64_t*>(self + 0x210);
        }
    }
    return result;
}
}   // namespace ns_CombatPathingRequestGeneric_SetupSearch_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x141116dc0  game/ai/combat/CombatPath.h:271
namespace ns_CombatPathT_StartRequest_CombatBehaviorFindAttackLocation {
// src: reasoned name

void* CombatPathRequest_Start_CombatPathingGoalPolicyFindAttackLocation(void*, void*);

void* CombatPathT_StartRequest_CombatBehaviorFindAttackLocation(char* rcx)
{
    return CombatPathRequest_Start_CombatPathingGoalPolicyFindAttackLocation(rcx + 208, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatBehaviorFindAttackLocation

// @f4 0x141116dd0  game/ai/combat/CombatPath.h:271
namespace ns_CombatPathT_StartRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation {
void CombatPathRequest_Start_CombatPathingGoalPolicyFindAttackLocation(void *adjusted, void *original);

void CombatPathT_StartRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation(void *object) {
  CombatPathRequest_Start_CombatPathingGoalPolicyFindAttackLocation(static_cast<char *>(object) + 0x98, object);
}
}   // namespace ns_CombatPathT_StartRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x141116de0  game/ai/combat/CombatPath.h:271
namespace ns_CombatPathT_StartRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation {
// src: reasoned name

void* CombatPathRequest_Start_CombatPathingGoalPolicyFindAttackLocation(void*, void*);

void* CombatPathT_StartRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation(char* rcx)
{
    return CombatPathRequest_Start_CombatPathingGoalPolicyFindAttackLocation(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x141116df0  game/ai/combat/CombatPath.h:271
namespace ns_CombatPathT_StartRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation {
// src: reasoned name

void* CombatPathRequest_Start_CombatPathingGoalPolicyFindAttackLocation(void*, void*);

void* CombatPathT_StartRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation(char* rcx)
{
    return CombatPathRequest_Start_CombatPathingGoalPolicyFindAttackLocation(rcx + 64, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x141116e00  game/ai/combat/CombatPathBuilder.inl:361
namespace ns_CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyFindAttackLocation_CombatPathingSearchPolicyTunnel {
struct CombatPathingRequest {
    virtual void U0(); virtual void U1(); virtual void U2(); virtual void U3();
    virtual void U4(); virtual void U5(); virtual void U6(); virtual void U7();
    virtual void U8();
    virtual bool Check(void* parent);
};
struct Obj {
    uint64_t pad0[0x118 / 8];
    void* unk118;
    uint64_t pad1[(0x170 - 0x120) / 8];
    CombatPathingRequest* unk170;
};
bool CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyFindAttackLocation_CombatPathingSearchPolicyTunnel(Obj* self) {
    bool ok = (self->unk118 != 0);
    if (!ok && self->unk170->Check(self)) {
        ok = true;
    }
    return ok;
}
}   // namespace ns_CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyFindAttackLocation_CombatPathingSearchPolicyTunnel

// @f4 0x141116e50  game/ai/combat/CombatPathBuilder.inl:361
namespace ns_CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyFindAttackLocation_CombatPathingSearchPolicyStandard {
struct CombatPathingRequest {
    virtual void U0(); virtual void U1(); virtual void U2(); virtual void U3();
    virtual void U4(); virtual void U5(); virtual void U6(); virtual void U7();
    virtual void U8();
    virtual bool Check(void* parent);
};
struct Obj {
    uint64_t pad0[0x118 / 8];
    void* unk118;
    uint64_t pad1[(0x170 - 0x120) / 8];
    CombatPathingRequest* unk170;
};
bool CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyFindAttackLocation_CombatPathingSearchPolicyStandard(Obj* self) {
    bool ok = (self->unk118 != 0);
    if (!ok && self->unk170->Check(self)) {
        ok = true;
    }
    return ok;
}
}   // namespace ns_CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyFindAttackLocation_CombatPathingSearchPolicyStandard

// @f4 0x141116eb0  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorFindAllyAttackLocation {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorFindAllyAttackLocation_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorFindAllyAttackLocation(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorFindAllyAttackLocation(BehaviorThread* apThread)
{
    CombatBehaviorFindAllyAttackLocation_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorFindAllyAttackLocation

// @f4 0x141116ec0  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindAttackLocation_Update {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorFindAttackLocation_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindAttackLocation_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindAttackLocation_Update(BehaviorThread* apThread)
{
    CombatBehaviorFindAttackLocation_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindAttackLocation_Update

// @f4 0x141116ed0  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorFindHoldPositionAttackLocation {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorFindHoldPositionAttackLocation_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorFindHoldPositionAttackLocation(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorFindHoldPositionAttackLocation(BehaviorThread* apThread)
{
    CombatBehaviorFindHoldPositionAttackLocation_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorFindHoldPositionAttackLocation

// @f4 0x141116ee0  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorFindLateralAttackLocation {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorFindLateralAttackLocation_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorFindLateralAttackLocation(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorFindLateralAttackLocation(BehaviorThread* apThread)
{
    CombatBehaviorFindLateralAttackLocation_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorFindLateralAttackLocation

// @f4 0x141116ef0  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSetBlackboardData_Update {
struct CombatBehaviorThread;

class CombatBehaviorTreeNodeObjectBase;

// src: reasoned name. The behavior thread this OS thread is running, a thread
// local whose slot sits at 0x8f0.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// Moves a behavior thread to the current node's parent node.
void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

// Slot 5 of the node's vtable: the node is done, so the running behavior thread
// goes back to its parent node.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorSetBlackboardData_Update(CombatBehaviorTreeNodeObjectBase* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSetBlackboardData_Update

// @f4 0x141116f20  game/ai/combat/CombatBehaviorTreeNode.inl:271
namespace ns_CombatBehaviorTreeCreateContextNode_UpdateContext_CombatBehaviorContextFindAttackLocation {
extern __declspec(thread) void* volatile CombatBehaviorController_pCurrentThread;
void CreateContextNode_FindAttackLocation_SyncThreadSlot() { CombatBehaviorController_pCurrentThread = CombatBehaviorController_pCurrentThread; }
}   // namespace ns_CombatBehaviorTreeCreateContextNode_UpdateContext_CombatBehaviorContextFindAttackLocation

// @f4 0x141116f50  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatSharedPathT_CombatCoveredPath_CombatBehaviorFindAttackLocation {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_CombatSharedPathT_CombatCoveredPath_CombatBehaviorFindAttackLocation(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatSharedPathT_CombatCoveredPath_CombatBehaviorFindAttackLocation

// @f4 0x141116f80  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatSharedPathT_CombatPath_CombatBehaviorFindAttackLocation {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_CombatSharedPathT_CombatPath_CombatBehaviorFindAttackLocation(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatSharedPathT_CombatPath_CombatBehaviorFindAttackLocation

// @f4 0x141116fb0  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x141116fe0  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x141117010  game/ai/combat/CombatBehaviorTreeNode.inl:319
namespace ns_CombatBehaviorTreeCreateContextNode_Validate_CombatBehaviorContextFindAttackLocation {
// CombatBehaviorTreeCreateContextNode_Validate_CombatBehaviorContextFindAttackLocation: true if the dword at 0x20 of arg2 equals 1.
// src: reasoned â€” cmp immediate + sete bool test on second arg (L34, Q4).
bool CombatBehaviorTreeCreateContextNode_Validate_CombatBehaviorContextFindAttackLocation(void* self, void* apNode) { return *(int *)&((fields::CombatBehaviorTreeNode *)apNode)->uiChildCount == 1; }
}   // namespace ns_CombatBehaviorTreeCreateContextNode_Validate_CombatBehaviorContextFindAttackLocation

// @f4 0x141117020  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorFindAllyAttackLocation {
class CombatBehaviorFindAllyAttackLocation;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindAllyAttackLocation>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorFindAllyAttackLocation(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindAllyAttackLocation>* node, CombatBehaviorThread* apNode)
{
    return CombatBehaviorAction_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorFindAllyAttackLocation

// @f4 0x141117030  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorFindAttackLocation {
class CombatBehaviorFindAttackLocation;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindAttackLocation>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorFindAttackLocation(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindAttackLocation>* node, CombatBehaviorThread* apNode)
{
    return CombatBehaviorAction_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorFindAttackLocation

// @f4 0x141117040  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorFindHoldPositionAttackLocation {
class CombatBehaviorFindHoldPositionAttackLocation;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindHoldPositionAttackLocation>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorFindHoldPositionAttackLocation(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindHoldPositionAttackLocation>* node, CombatBehaviorThread* apNode)
{
    return CombatBehaviorAction_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorFindHoldPositionAttackLocation

// @f4 0x141117050  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorFindLateralAttackLocation {
class CombatBehaviorFindLateralAttackLocation;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindLateralAttackLocation>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorFindLateralAttackLocation(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindLateralAttackLocation>* node, CombatBehaviorThread* apNode)
{
    return CombatBehaviorAction_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorFindLateralAttackLocation

// @f4 0x141117060  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorSetBlackboardData {
class CombatBehaviorSetBlackboardData;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorSetBlackboardData>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorSetBlackboardData(CombatBehaviorTreeNodeObjectBase<CombatBehaviorSetBlackboardData>* node, CombatBehaviorThread* apNode)
{
    return CombatBehaviorAction_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorSetBlackboardData

// @f4 0x142abd2e0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorFindAttackLocation {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorFindAttackLocation();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorFindAttackLocation() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorFindAttackLocation);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorFindAttackLocation

// @f4 0x142abd310  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatBehaviorFindAttackLocation()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142abd320  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorFindAttackLocation {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorFindAttackLocation();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorFindAttackLocation()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorFindAttackLocation);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorFindAttackLocation

// @f4 0x142abd330  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorFindAttackLocation {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorFindAttackLocation();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorFindAttackLocation()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorFindAttackLocation);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorFindAttackLocation

// @f4 0x142abd340  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorFindAttackLocation {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorFindAttackLocation();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorFindAttackLocation()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorFindAttackLocation);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorFindAttackLocation

// @f4 0x142abd350  bscore/bscoremath.h:47
namespace ns_init_DEG_15_CombatBehaviorFindAttackLocation {
extern float DEG_1_CombatBehaviorFindAttackLocation;
extern float DEG_15_CombatBehaviorFindAttackLocation;

// Derives one global setting from another at startup.
void init_DEG_15_CombatBehaviorFindAttackLocation()
{
    DEG_15_CombatBehaviorFindAttackLocation = DEG_1_CombatBehaviorFindAttackLocation * 15.0f;
}
}   // namespace ns_init_DEG_15_CombatBehaviorFindAttackLocation

// @f4 0x142abd370  bscore/bscoremath.h:44
namespace ns_init_DEG_1_CombatBehaviorFindAttackLocation {
extern float DEG_TO_RAD_CombatBehaviorFindAttackLocation;
extern float DEG_1_CombatBehaviorFindAttackLocation;

void init_DEG_1_CombatBehaviorFindAttackLocation()
{
    DEG_1_CombatBehaviorFindAttackLocation = DEG_TO_RAD_CombatBehaviorFindAttackLocation;
}
}   // namespace ns_init_DEG_1_CombatBehaviorFindAttackLocation

// @f4 0x142abd390  bscore/bscoremath.h:50
extern float DEG_1_CombatBehaviorFindAttackLocation;
extern float DEG_60_CombatBehaviorFindAttackLocation;

// Derives one global setting from another at startup.
void init_DEG_60_CombatBehaviorFindAttackLocation()
{
    DEG_60_CombatBehaviorFindAttackLocation = DEG_1_CombatBehaviorFindAttackLocation * 60.0f;
}
