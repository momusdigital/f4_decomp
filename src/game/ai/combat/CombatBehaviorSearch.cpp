// Functions of game/ai/combat/CombatBehaviorSearch in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "AITimer.h"
#include <stdint.h>
#include "ActorState.h"
#include <intrin.h>
#include "BSTArray.h"
#include "NiObject.h"
#include <windows.h>
#include <emmintrin.h>
#include "NiPointer.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <new>
#include <float.h>
#include "BSPointerHandle.h"
#include <string.h>
#include <type_traits>
#include "shared/AutoRegisterPathBuilderFactory.h"
#include "shared/ChildLink.h"
#include "shared/CombatBehaviorFunc1.h"
#include "shared/CombatBehaviorStackFrame.h"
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
#include "shared/CombatPathRefOffset.h"
#include "shared/CombatPathRequestCovered.h"
#include "shared/CombatPathRequestFlight.h"
#include "shared/CombatPathRequestLanding.h"
#include "shared/CombatPathRequestOrbit.h"
#include "shared/CombatPathRequestRotatePath.h"
#include "shared/CombatPathRequestStandard.h"
#include "shared/CombatPathRequestStraightPath.h"
#include "shared/CombatPathSmartPointer.h"
#include "shared/CombatPathingGoalPolicyAvoidThreat.h"
#include "shared/CombatPathingGoalPolicyFindCover.h"
#include "shared/CombatPathingGoalPolicyFindFlankCover.h"
#include "shared/CombatPathingGoalPolicyFindValidLocation.h"
#include "shared/CombatPathingGoalPolicyFlee.h"
#include "shared/CombatPathingGoalPolicyRetreat.h"
#include "shared/CombatPathingGoalPolicySearch.h"
#include "shared/CombatPathingGoalPolicySearchWander.h"
#include "shared/CombatPathingSearchPolicy.h"
#include "shared/CombatPathingSearchPolicyStandard.h"
#include "shared/CombatSharedPathT.h"
#include "shared/ConstructedObject.h"
#include "shared/Factory.h"
#include "shared/FactoryManager.h"
#include "shared/FactoryRegistry.h"
#include "shared/FixedString.h"
#include "shared/LocationPoint.h"
#include "shared/ManagedObject.h"
#include "shared/Member28_Object.h"
#include "shared/Member38_Object.h"
#include "shared/Member40_Object.h"
#include "shared/NullPtr_.h"
#include "shared/ObjectRegistration.h"
#include "shared/OpGreaterThan.h"
#include "shared/Params.h"
#include "shared/PathSource.h"
#include "shared/Pointer.h"
#include "shared/PopStackObject.h"
#include "shared/Range2_.h"
#include "shared/Range2_b.h"
#include "shared/RefCounted.h"
#include "shared/Zero_.h"
#include "Actor.h"
#include "shared/BSTDerivedCreator.h"
#include "shared/CombatBehaviorStack.h"
#include "shared/BehaviorFrame.h"
#include "shared/BehaviorFrames.h"
#include "shared/RefObj.h"
#include "shared/SmartPtr.h"
#include "shared/CombatCoveredPath.h"
#include "shared/CombatPathRequestGeneric.h"
#include "shared/CombatPathT.h"
#include "shared/BSPathingRequest.h"
#include "shared/CombatPathingRequestBuilder.h"
#include "shared/CombatObjectBase.h"
#include "shared/BSPathingLockData.h"
#include "shared/HandleManager.h"
#include "shared/CombatBehaviorIdle.h"
#include "shared/CombatPathingGoalPolicy.h"
#include "BSHandleRefObject.h"
#include "Setting.h"
#include "shared/CombatBehaviorExpression.h"
#include "shared/CombatPathBuilder.h"
#include "shared/CombatPathingGoalPolicyFindAttackLocation.h"
#include "shared/CombatPathingGoalPolicyCharge.h"
#include "shared/CombatPathingSearchPolicyCharge.h"
#include "shared/CombatPathingSearchPolicyDistract.h"
#include "shared/CombatPathingSearchPolicyFlank.h"
#include "shared/CombatBehaviorContextBase.h"
#include "shared/CombatBehaviorStaticBlackboardBase.h"
#include "shared/CombatStaticBlackboard.h"
#include "fields/CombatBehaviorSearchTakeCover.h"
#include "types/CombatBehaviorTreeNode.h"
#include "types/CombatController.h"
#include "types/CombatBehaviorController.h"
#include "types/CombatGroup.h"
#include "types/BSPathingLOSGridMap.h"
#include "types/BSPathingLOSMap.h"
#include "types/CombatBehaviorContextSearch.h"
#include "types/CombatPathingGoalPolicyReturnToCombatArea.h"
#include "types/CombatPathingGoalPolicyInvestigateLocation.h"
#include "types/CombatPathingGoalPolicyDistract.h"
#include "types/CombatPathingGoalPolicyFindTargetLocation.h"
#include "types/CombatPathingGoalPolicyFlank.h"
#include "BSPathingLocation.h"
#include "shared/OwnedObject.h"
#include "types/BGSLoadFormBuffer.h"
#include "types/BGSWorldLocation.h"
#include "AITimeStamp.h"
#include "types/CombatSearchLocation.h"
#include "types/BGSSaveFormBuffer.h"
#include "enums/BSCRC32.h"
#include "enums/BSContainer.h"

// @f4 0x141195f20  bsmain/BSModelDB.h:365
namespace ns_CombatBehaviorSearch_lambda_3763db3e_ctor {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* CombatBehaviorSearch_lambda_3763db3e_ctor(PairB220* self, void* _ArHandle, void* _Pres)
{
    self->first = _ArHandle;
    self->second = _Pres;
    return self;
}
}   // namespace ns_CombatBehaviorSearch_lambda_3763db3e_ctor

// @f4 0x141195f40  bsmain/BSModelDB.h:365
void BSTSmartPointerPrivate_IfHelperDummy();

typedef void (*BoolType)();

static inline BoolType ToBool(void* const* handle)
{
    return *handle == 0 ? 0 : &BSTSmartPointerPrivate_IfHelperDummy;
}

bool CombatBehaviorSearch_lambda_3763db3e_operator_call(void*** self, void** other)
{
    if (ToBool(other) == ToBool(self[0])) {
        *self[1] = other;
    }
    return *self[1] == 0;
}

// @f4 0x141195f80  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatBehaviorSearch_lambda_3917b636_ctor {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* CombatBehaviorSearch_lambda_3917b636_ctor(unsigned int* self, const unsigned int* _AeNewPriority)
{
    *self = *_AeNewPriority;
    return self;
}
}   // namespace ns_CombatBehaviorSearch_lambda_3917b636_ctor

// @f4 0x141195f90  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatBehaviorSearch_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool CombatBehaviorSearch_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatBehaviorSearch_lambda_3917b636_operator_call

// @f4 0x141195fe0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorSearch_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatBehaviorSearch_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_CombatBehaviorSearch_lambda_4b841932_operator_call

// @f4 0x141196240  game/ai/combat/CombatBehaviorSearch.cpp:182
namespace ns_CombatBehaviorContextSearch_SetCoverLocation {
class CombatCoverLocation
{
public:
    virtual ~CombatCoverLocation();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount() { if (!_InterlockedDecrement(&refCount)) DeleteThis(); }

    volatile long refCount;     // 0x08
};

// Stores a counted object in the context of the search behavior.
void CombatBehaviorContextSearch_SetCoverLocation(NiPointer<CombatCoverLocation>& target, CombatCoverLocation* apCoverLocation)
{
    target = apCoverLocation;
}
}   // namespace ns_CombatBehaviorContextSearch_SetCoverLocation

// @f4 0x141196280  game/ai/combat/CombatBehaviorSearch.cpp:189
namespace ns_CombatBehaviorContextSearch_SaveGame {
uint64_t CombatStaticBlackboard_SaveGame_CombatBehaviorContextSearch();
uint64_t CombatObjectT_Save_CombatObject(uint64_t, uint64_t);
uint64_t BGSWorldLocation_SaveGame(uint64_t, uint64_t);
uint64_t AITimer_SaveGame(uint64_t, uint64_t);
uint64_t AITimeStamp_SaveGame(uint64_t, uint64_t);
uint64_t BGSSaveGameBuffer_ExpandBuffer(uint64_t, uint32_t);

uint64_t CombatBehaviorContextSearch_SaveGame(uint64_t self, uint64_t apSaveGameBuffer)
{
    CombatStaticBlackboard_SaveGame_CombatBehaviorContextSearch();
    const uint64_t value261 = *reinterpret_cast<const uint64_t*>(self);
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, value261);
    BGSWorldLocation_SaveGame(self + 0x8, apSaveGameBuffer);
    AITimer_SaveGame(self + 0x20, apSaveGameBuffer);
    AITimeStamp_SaveGame(self + 0x28, apSaveGameBuffer);
    const uint32_t value731 = *reinterpret_cast<const uint32_t*>(self + 0x2c);
    const uint32_t value761 = *reinterpret_cast<const uint32_t*>(apSaveGameBuffer + 0x14);
    const uint32_t value821 = *reinterpret_cast<const uint32_t*>(apSaveGameBuffer + 0x10);
    if (!((value761 + 4) <= value821)) {
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, (value761 + 4));
    }
    const uint32_t value971 = *reinterpret_cast<const uint32_t*>(apSaveGameBuffer + 0x14);
    const uint64_t value1001 = *reinterpret_cast<const uint64_t*>(apSaveGameBuffer + 0x8);
    *reinterpret_cast<uint32_t*>(static_cast<uint64_t>(value971) + value1001) = value731;
    *reinterpret_cast<uint32_t*>(apSaveGameBuffer + 0x14) = (value761 + 4);
    return value1001;
}
}   // namespace ns_CombatBehaviorContextSearch_SaveGame

// @f4 0x141196310  game/ai/combat/CombatBehaviorSearch.cpp:203
namespace ns_CombatBehaviorContextSearch_LoadGame {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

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


// The member at +8, read from a source by BGSWorldLocation_LoadGame (its contents are not used here).


struct CombatBehaviorContextSearch;

NiRefObject* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(void* a_source);
void CombatStaticBlackboard_LoadGame_CombatBehaviorContextSearch(CombatBehaviorContextSearch* a_object, void* a_source);
void BGSWorldLocation_LoadGame(BGSWorldLocation* a_member, void* a_source);
void AITimer_LoadGame(AITimer* a_pair, void* a_source);
void AITimeStamp_LoadGame(AITimeStamp* a_member, void* a_source);
void BGSLoadGameBuffer_LoadDataEndian(void* a_source, void* a_buffer, unsigned int a_size, unsigned int a_elementSize);

// An object loaded from a source: a reference-counted pointer at +0, a member at +8, a float pair at +0x20, a member
// at +0x28 and a four-byte value at +0x2c.
struct CombatBehaviorContextSearch
{
	NiPointer<NiRefObject>   m_pointer;   // 00
	BGSWorldLocation InvestigateLocation;  // 08
	AITimer                CheckInterruptTimer;      // 20
	AITimeStamp fCurrentSearchStartTimeStamp;  // 28
	unsigned int             uiCurrentSearchPriority;     // 2C

	void CombatBehaviorContextSearch_LoadGame(BGSLoadFormBuffer* a_source);
};

// Runs CombatStaticBlackboard_LoadGame_CombatBehaviorContextSearch on the object first, then assigns the pointer from the source (counted assignment written out)
// and reads every other member in order; the last read is the tail call.
void CombatBehaviorContextSearch::CombatBehaviorContextSearch_LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
	CombatStaticBlackboard_LoadGame_CombatBehaviorContextSearch(this, apLoadGameBuffer);
	NiRefObject* object = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
	NiRefObject* old = m_pointer.m_object;
	if (old != object) {
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_pointer.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
	BGSWorldLocation_LoadGame(&InvestigateLocation, apLoadGameBuffer);
	AITimer_LoadGame(&CheckInterruptTimer, apLoadGameBuffer);
	AITimeStamp_LoadGame(&fCurrentSearchStartTimeStamp, apLoadGameBuffer);
	BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &uiCurrentSearchPriority, 4, 4);
}
}   // namespace ns_CombatBehaviorContextSearch_LoadGame

// @f4 0x141196d10  game/ai/combat/CombatBehaviorSearch.cpp:463
namespace ns_CombatBehaviorSearch_SaveGame {
class BGSSaveFormBuffer;
class CombatBehaviorSearch;
void AITimer_SaveGame(void*, void*);
void CombatObjectT_Save_CombatObject(void*, void*);

void CombatBehaviorSearch_SaveGame(void* apArg1, void* apSaveGameBuffer)
{
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, *reinterpret_cast<void**>(apArg1));
    AITimer_SaveGame(reinterpret_cast<uint8_t*>(apArg1) + 8, apSaveGameBuffer);
}
}   // namespace ns_CombatBehaviorSearch_SaveGame

// @f4 0x141196d50  game/ai/combat/CombatBehaviorSearch.cpp:473
namespace ns_CombatBehaviorSearch_LoadGame {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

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


NiRefObject* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(void* a_source);
void AITimer_LoadGame(AITimer* a_member, void* a_source);

// A reference-counted pointer at +0 and a member at +8, both set from one source by CombatBehaviorSearch_LoadGame.
struct CombatBehaviorSearch
{
	NiPointer<NiRefObject> m_pointer;  // 00
	AITimer               CheckTimer;   // 08

	void CombatBehaviorSearch_LoadGame(BGSLoadFormBuffer* a_source);
};

void CombatBehaviorSearch::CombatBehaviorSearch_LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
	NiRefObject* object = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
	NiRefObject* old = m_pointer.m_object;
	if (old != object) {
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_pointer.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
	AITimer_LoadGame(&CheckTimer, apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorSearch_LoadGame

// @f4 0x1411970c0  game/ai/combat/CombatBehaviorSearch.cpp:606
namespace ns_CombatBehaviorSearchWander_Update {
// The per-thread combat context.  src: reasoned name
struct CombatContext;
extern __declspec(thread) CombatContext* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_SetFailed(CombatContext* context, bool flag);
void CombatBehaviorThread_Ascend(CombatContext* context);

// A combat state machine; state 6 ends it, 1..4 are running.  src: reasoned name
class CombatPath {
public:
    virtual void Unknown00();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void Update();

    char unknown008[0xc];
    int32_t eState;

    bool IsDone() const { return eState == 6; }
    bool IsRunning() const { return eState >= 1 && eState <= 4; }
};

// src: reasoned name
struct CombatBehaviorSearchWander {
    CombatPath* task;

    void CombatBehaviorSearchWander_Update();
};

// Updates the task, then refreshes the thread's combat context unless it is still running.
void CombatBehaviorSearchWander::CombatBehaviorSearchWander_Update()
{
    task->Update();
    if (task->IsDone()) {
        CombatContext* context = CombatBehaviorController_pCurrentThread;
        CombatBehaviorThread_SetFailed(context, true);
        CombatBehaviorThread_Ascend(context);
    } else if (!task->IsRunning()) {
        CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
    }
}
}   // namespace ns_CombatBehaviorSearchWander_Update

// @f4 0x141197170  game/ai/combat/CombatBehaviorSearch.cpp:627
namespace ns_CombatBehaviorSearchWander_LoadGame {
struct ObjectReader;

struct CombatObject
{
    virtual void Destroy();
    virtual void DeleteThis();
    long references;
};

struct CombatBehaviorSearchWander
{
    CombatObject* spPath;
    void LoadGame(ObjectReader* reader);
};

CombatObject* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(ObjectReader* reader);

void CombatBehaviorSearchWander::LoadGame(ObjectReader* apLoadGameBuffer)
{
    CombatObject* replacement = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
    CombatObject* previous = spPath;
    if (previous != replacement)
    {
        if (replacement)
            _InterlockedIncrement(&replacement->references);
        spPath = replacement;
        if (previous && !_InterlockedDecrement(&previous->references))
            return previous->DeleteThis();
    }
}
}   // namespace ns_CombatBehaviorSearchWander_LoadGame

// @f4 0x141198380  game/ai/combat/CombatBehaviorSearch.cpp:936
namespace ns_CombatBehaviorSearchLocation_SaveGame {
struct CombatBehaviorSearchLocation;
struct Localm18;



struct CombatBehaviorSearchLocation
{
	unsigned __int64 spPath;
	unsigned __int64 spCoverSearch;
	unsigned __int64 spCoverSearchResult;
	unsigned __int64 spCoverLocation;
	unsigned __int64 spAimController;
	Member28_Object k28;
	CombatSearchLocation SearchLocation;
	BSPathingLocation SearchPathingLocation;
    void SaveGame(unsigned __int64 auiArg1);
};

struct Localm18
{
	char pad00[0x10];
};

void CombatObjectT_Save_CombatObject(unsigned __int64, unsigned __int64);
void CombatSearchLocation_SaveGame(void*, unsigned __int64);
void AITimer_SaveGame(void*, unsigned __int64);
void PathingStreamSaveGame_ctor(void*, unsigned __int64);
void BSPathingLocation_Write(void*, void*);
void PathingStreamSaveGame_dtor(void*);

void CombatBehaviorSearchLocation::SaveGame(unsigned __int64 apSaveGameBuffer)
{
	Localm18 stream;
	CombatObjectT_Save_CombatObject(apSaveGameBuffer, spPath);
	CombatObjectT_Save_CombatObject(apSaveGameBuffer, spCoverSearch);
	CombatObjectT_Save_CombatObject(apSaveGameBuffer, spCoverSearchResult);
	CombatObjectT_Save_CombatObject(apSaveGameBuffer, spCoverLocation);
	CombatObjectT_Save_CombatObject(apSaveGameBuffer, spAimController);
	CombatSearchLocation_SaveGame(&SearchLocation, apSaveGameBuffer);
	AITimer_SaveGame(&k28, apSaveGameBuffer);
	PathingStreamSaveGame_ctor(&stream, apSaveGameBuffer);
	BSPathingLocation_Write(&SearchPathingLocation, &stream);
	PathingStreamSaveGame_dtor(&stream);
}
}   // namespace ns_CombatBehaviorSearchLocation_SaveGame

// @f4 0x141198870  game/ai/combat/CombatBehaviorSearch.cpp:1020
namespace ns_CombatBehaviorSearchCenter_Update {
// The per-thread combat context.  src: reasoned name
struct CombatContext;
extern __declspec(thread) CombatContext* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_SetFailed(CombatContext* context, bool flag);
void CombatBehaviorThread_Ascend(CombatContext* context);

// A combat state machine; state 6 ends it, 1..4 are running.  src: reasoned name
class CombatPath {
public:
    virtual void Unknown00();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void Update();

    char unknown008[0xc];
    int32_t eState;

    bool IsDone() const { return eState == 6; }
    bool IsRunning() const { return eState >= 1 && eState <= 4; }
};

// src: reasoned name
struct CombatBehaviorSearchCenter {
    CombatPath* task;

    void CombatBehaviorSearchCenter_Update();
};

// Updates the task, then refreshes the thread's combat context unless it is still running.
void CombatBehaviorSearchCenter::CombatBehaviorSearchCenter_Update()
{
    task->Update();
    if (task->IsDone()) {
        CombatContext* context = CombatBehaviorController_pCurrentThread;
        CombatBehaviorThread_SetFailed(context, true);
        CombatBehaviorThread_Ascend(context);
    } else if (!task->IsRunning()) {
        CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
    }
}
}   // namespace ns_CombatBehaviorSearchCenter_Update

// @f4 0x141198920  game/ai/combat/CombatBehaviorSearch.cpp:1041
namespace ns_CombatBehaviorSearchCenter_LoadGame {
class BGSLoadFormBuffer;
extern "C" long _InterlockedIncrement(long* addend);
extern "C" long _InterlockedDecrement(long* addend);

struct CombatPath
{
    virtual void unknown000();
    virtual void DeleteThis();
    long m_uiRefCount;
};

struct CombatBehaviorSearchCenter
{
    CombatPath* spPath;
    void LoadGame(BGSLoadFormBuffer* source);
};

CombatPath* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(void* source);

void CombatBehaviorSearchCenter::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    CombatPath* newObject = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
    CombatPath* oldObject = spPath;
    if (oldObject == newObject)
        return;
    if (newObject != NULL)
        _InterlockedIncrement(&newObject->m_uiRefCount);
    spPath = newObject;
    if (oldObject != NULL)
    {
        if (_InterlockedDecrement(&oldObject->m_uiRefCount) == 0)
            oldObject->DeleteThis();
    }
}
}   // namespace ns_CombatBehaviorSearchCenter_LoadGame

// @f4 0x1411990b0  game/ai/combat/CombatBehaviorSearch.cpp:1160
namespace ns_CombatBehaviorSearchInvestigateDoor_SaveGame {
extern "C" void CombatObjectT_Save_CombatObject(void* self, void* arg);
extern "C" void AITimer_SaveGame(void* self, void* arg);
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void* out, void* in);
extern "C" void BGSSaveGameBuffer_SaveFormID_TESForm(void* self, void* arg, uint32_t flags);

class CombatPath;
struct CombatBehaviorSearchInvestigateDoor {
    CombatPath* spPath;
    uint32_t hSearchDoor;
    uint8_t unk0c[0x14];
};

extern "C" void CombatBehaviorSearchInvestigateDoor_SaveGame(CombatBehaviorSearchInvestigateDoor* self, void* apSaveGameBuffer)
{
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, self->spPath);
    AITimer_SaveGame(&self->unk0c, apSaveGameBuffer);

    uint32_t val = self->hSearchDoor;
    void* out = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&val, &out);

    void* ptr = out;
    BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, ptr, 0);

    if (ptr != nullptr) {
        RefCounted* rc = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long v = old - 1;
        if ((v & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
}
}   // namespace ns_CombatBehaviorSearchInvestigateDoor_SaveGame

// @f4 0x141199140  game/ai/combat/CombatBehaviorSearch.cpp:1171
namespace ns_CombatBehaviorSearchInvestigateDoor_LoadGame {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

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


NiRefObject* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(void* a_source);
void AITimer_LoadGame(AITimer* a_pair, void* a_source);
void BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(void* a_source, unsigned int* a_value);

// A reference-counted pointer at +0, a four-byte value at +8 and a float pair at +0xc, all set from one source by
// CombatBehaviorSearchInvestigateDoor_LoadGame.
struct CombatBehaviorSearchInvestigateDoor
{
	NiPointer<NiRefObject> m_pointer;  // 00
	unsigned int           hSearchDoor;    // 08
	AITimer              FadeTimer;     // 0C

	void CombatBehaviorSearchInvestigateDoor_LoadGame(BGSLoadFormBuffer* a_source);
};

void CombatBehaviorSearchInvestigateDoor::CombatBehaviorSearchInvestigateDoor_LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
	NiRefObject* object = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
	NiRefObject* old = m_pointer.m_object;
	if (old != object) {
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_pointer.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
	AITimer_LoadGame(&FadeTimer, apLoadGameBuffer);
	BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(apLoadGameBuffer, &hSearchDoor);
}
}   // namespace ns_CombatBehaviorSearchInvestigateDoor_LoadGame

// @f4 0x1411991b0  game/ai/combat/CombatBehaviorSearch.cpp:1201
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatBehaviorSearchInvestigateFromCover_Enter {
#define NIPOINT3_SPECIAL_MEMBERS

class Actor;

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
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned iBits;
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;

struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> HandleType;
  static bool GetSmartPointer(const HandleType &aHandle,
                              NiPointer<T> &spSmartPointerOut) throw();
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const HandleType &aHandle, NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

struct ActorMovementState {
  struct Methods {
    void *movementQueries[16];
    float (*GetHeight)(const ActorMovementState *) throw();
  };
  Methods *methods;
};
class Actor : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0x128 - sizeof(TESForm) - sizeof(BSHandleRefObject)];
  ActorMovementState movementState;
  float GetLookingHeight() const {
    return movementState.methods->GetHeight(&movementState);
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
struct ActorSource {
  Actor *pDirect;
  ActorHandle hActor;
  ActorSource(Actor *apActor, const ActorHandle &ahActor) throw()
      : pDirect(apActor), hActor(apActor ? BSUntypedPointerHandle_21_5_hNull : ahActor) {}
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
  char behaviorState[0x68];
  ActorHandle hAttacker, hTarget;
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
};
struct CombatBehaviorController {
  char state[0x68];
  CombatController *pCombatController;
};
template <unsigned N> class BSTSmallArrayHeapAllocator {
public:
  void *GetBuffer() const { return bLocal ? (void *)&acLocal : pHeap; }
  unsigned uiCapacity : 31;
  unsigned bLocal : 1;
  union {
    void *pHeap;
    char acLocal[N];
  };
};
class CombatBehaviorStack {
public:
  struct ObjectEntry {
    unsigned __int64 uiTypeData;
    unsigned uiOffset;
  };
  class ObjectPtr {
  public:
    template <class T> T *GetObject() const {
      const ObjectEntry *pEntries =
          static_cast<const ObjectEntry *>(pStack->kObjects.GetBuffer());
      return reinterpret_cast<T *>(pStack->pBuffer +
                                   pEntries[uiIndex].uiOffset);
    }
    CombatBehaviorStack *pStack;
    unsigned uiIndex;
  };
  char *pBuffer;
  unsigned __int64 uiBufferSize;
  BSTSmallArrayHeapAllocator<0x100> kObjects;
};
class CombatBehaviorThread {
public:
  char aUnknown[0x128];
  CombatBehaviorStack::ObjectPtr kCurrentObject;
  char pad138[0x20];
  CombatBehaviorController *pController;
  void SetFailed(bool abFailed) throw();
  void Ascend() throw();
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;
static inline CombatController *GetCombatController() {
  return CombatBehaviorController_pCurrentThread->pController->pCombatController;
}

class CombatAimController : public NiRefObject {
public:
  CombatController *pCombatController;
  NiPoint3 AimLocation;
  unsigned hTarget, ePriority, eCurrentPriority, uiOwnerID, Flags;
  AITimer UpdateTimer;
  virtual void unresolved_vfunc_2();
  virtual void unresolved_vfunc_3();
  virtual void unresolved_vfunc_4();
  virtual void unresolved_vfunc_5();
  virtual void unresolved_vfunc_6();
  virtual void unresolved_vfunc_7();
  virtual void unresolved_vfunc_8();
  virtual void unresolved_vfunc_9();
  virtual void unresolved_vfunc_10();
  virtual void unresolved_vfunc_11();
  virtual void unresolved_vfunc_12();
  virtual void Update() throw();
  unsigned char IsFlagClear(unsigned bit) const {
    return ~(unsigned char)(Flags >> bit) & 1;
  }
  enum PRIORITY { kInvestigatePriority = 3 };
  CombatAimController(CombatController *, PRIORITY, const NiPoint3 &) throw();
  static void *operator new(size_t size) throw() {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
};
struct CombatBehaviorSearchData {
  void *behaviorData;
  NiPoint3 position;
};
class CombatBehaviorSearchInvestigateFromCover : public CombatBehaviorIdle {
public:
  NiPointer<CombatAimController> spAimController;
  void Enter() throw();
};
extern bool CombatCoverActorUtilities_StartAttackFromCover(Actor *) throw();
extern float AITimer_fTimer;

// src: PC_PDB_2019 0x1411991b0
void CombatBehaviorSearchInvestigateFromCover::Enter() throw() {
  CombatController *controller = GetCombatController();
  ActorRef spattacker(ActorSource(controller->spCachedAttacker,
                                  ActorHandle(controller->hAttacker)));
  if (CombatCoverActorUtilities_StartAttackFromCover(spattacker.pActor)) {
    const CombatBehaviorSearchData &context =
        *CombatBehaviorController_pCurrentThread->kCurrentObject.GetObject<CombatBehaviorSearchData>();
    spAimController = new CombatAimController(
        GetCombatController(), CombatAimController::kInvestigatePriority,
        NiPoint3(context.position.x, context.position.y,
                 spattacker->GetLookingHeight() + context.position.z));
    CombatAimController *aim = spAimController;
    if (AITimer_fTimer - aim->UpdateTimer.fStartTime >=
            aim->UpdateTimer.fTargetTime &&
        aim->IsFlagClear(1))
      aim->Update();
  } else {
    CombatBehaviorThread *thread = CombatBehaviorController_pCurrentThread;
    thread->SetFailed(true);
    thread->Ascend();
  }
}
}   // namespace ns_CombatBehaviorSearchInvestigateFromCover_Enter
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x141199430  game/ai/combat/CombatBehaviorSearch.cpp:1231
extern "C" {
    void CombatBehaviorIdle_SaveGame(void* param);
    void CombatObjectT_Save_CombatObject(void* param1, void* param2);
}

struct TargetObject {
    void* vtable;
    void* unk_field_8;
};

void CombatBehaviorSearchInvestigateFromCover_SaveGame(TargetObject* self, void* apSaveGameBuffer) {
    void* param_rdi = apSaveGameBuffer;
    TargetObject* param_rbx = self;

    CombatBehaviorIdle_SaveGame(self);

    void* arg_rdx = param_rbx->unk_field_8;
    CombatObjectT_Save_CombatObject(param_rdi, arg_rdx);
}

// @f4 0x141199470  game/ai/combat/CombatBehaviorSearch.cpp:1240
namespace ns_CombatBehaviorSearchInvestigateFromCover_LoadGame {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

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

struct LoadSource;

NiRefObject* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(LoadSource* a_source);

class CombatBehaviorSearchInvestigateFromCover;

void CombatBehaviorIdle_LoadGame(CombatBehaviorSearchInvestigateFromCover* a_object, LoadSource* a_source);

// Loads the first part through CombatBehaviorIdle_LoadGame, then the object pointer at +0x8 from the source.
class CombatBehaviorSearchInvestigateFromCover
{
public:
	void CombatBehaviorSearchInvestigateFromCover_LoadGame(LoadSource* a_source);

	void*                  Timer;     // 00
	NiPointer<NiRefObject> m_object;  // 08
};

void CombatBehaviorSearchInvestigateFromCover::CombatBehaviorSearchInvestigateFromCover_LoadGame(LoadSource* apLoadGameBuffer)
{
	CombatBehaviorIdle_LoadGame(this, apLoadGameBuffer);
	NiRefObject* object = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
	NiRefObject* old = m_object.m_object;
	if (old != object) {
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_object.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
}
}   // namespace ns_CombatBehaviorSearchInvestigateFromCover_LoadGame

// @f4 0x141199d90  game/ai/combat/CombatBehaviorSearch.cpp:1315
namespace ns_CombatBehaviorSearchTakeCover_Exit {
extern "C" void CombatPath_Fail(void* object);
extern "C" void CombatController_ClearStance(void* object);

// The per-thread manager slot at .tls offset 0x8f0.
// src: reasoned name
extern "C" __declspec(thread) void* CombatBehaviorController_pCurrentThread;

// The manager's active node.
// src: reasoned name
struct ManagerNode {
    char pad0[0x68];
    void* value;  // +0x68
};

// The per-thread manager.
// src: reasoned name
struct Manager {
    char pad0[0x158];
    ManagerNode* node;  // +0x158
};

// Releases the slot's object and forwards the manager's value.
// src: reasoned name
void ReleaseAndForward(void** slot)
{
    if (*slot != NULL)
        CombatPath_Fail(*slot);
    Manager* manager = static_cast<Manager*>(CombatBehaviorController_pCurrentThread);
    CombatController_ClearStance(manager->node->value);
}
}   // namespace ns_CombatBehaviorSearchTakeCover_Exit

// @f4 0x141199de0  game/ai/combat/CombatBehaviorSearch.cpp:1347
namespace ns_CombatBehaviorSearchTakeCover_SaveGame {
struct CombatBehaviorSearchTakeCover;

struct CombatBehaviorSearchTakeCover
{
	unsigned __int64 spPath;
	unsigned __int64 spCoverSearch;
	unsigned __int64 spCoverSearchResult;
	unsigned __int64 spCoverLocation;
	unsigned __int64 spAimController;
	Member28_Object k28;
    void SaveGame(unsigned __int64 auiArg1);
};

void CombatObjectT_Save_CombatObject(unsigned __int64, unsigned __int64);
void AITimer_SaveGame(void*, unsigned __int64);

void CombatBehaviorSearchTakeCover::SaveGame(unsigned __int64 apSaveGameBuffer)
{
	CombatObjectT_Save_CombatObject(apSaveGameBuffer, spPath);
	CombatObjectT_Save_CombatObject(apSaveGameBuffer, spCoverSearch);
	CombatObjectT_Save_CombatObject(apSaveGameBuffer, spCoverSearchResult);
	CombatObjectT_Save_CombatObject(apSaveGameBuffer, spCoverLocation);
	CombatObjectT_Save_CombatObject(apSaveGameBuffer, spAimController);
	AITimer_SaveGame(&k28, apSaveGameBuffer);
}
}   // namespace ns_CombatBehaviorSearchTakeCover_SaveGame

// @f4 0x141199e50  game/ai/combat/CombatBehaviorSearch.cpp:1362
namespace ns_CombatBehaviorSearchTakeCover_LoadGame {
// src: PC_PDB_2019 0x141199e50 (declaration types; members are read and written at byte offsets)

uint8_t* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(uint8_t*);
void AITimer_LoadGame(uint8_t*, uint8_t*);

void CombatBehaviorSearchTakeCover_LoadGame(uint8_t* self, uint8_t* apLoadGameBuffer)
{
    uint8_t* v0;
    uint8_t* v1;
    uint8_t* v2;
    uint8_t* v3;
    uint8_t* v4;
    uint8_t* combatObjectSaveLoadManager;
    uint64_t t1;
    int32_t interlockedDecrement;
    uint8_t* combatObjectSaveLoadManager2;
    uint64_t t4;
    int32_t interlockedDecrement2;
    uint8_t* combatObjectSaveLoadManager3;
    uint64_t t7;
    int32_t interlockedDecrement3;
    uint8_t* combatObjectSaveLoadManager4;
    uint64_t t10;
    int32_t interlockedDecrement4;
    uint8_t* combatObjectSaveLoadManager5;
    uint64_t t13;
    int32_t interlockedDecrement5;
    combatObjectSaveLoadManager = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
    t1 = *(uint64_t*)(self);
    if ((t1 != (uint64_t)combatObjectSaveLoadManager)) {
        if (((uint64_t)combatObjectSaveLoadManager != (uint64_t)0)) {
            _InterlockedIncrement((long*)(combatObjectSaveLoadManager + 0x8));
            v0 = combatObjectSaveLoadManager;
        } else {
            v0 = 0;
        }
        *(uint64_t*)(self) = (uint64_t)v0;
        if ((t1 != (uint64_t)0)) {
            interlockedDecrement = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t1 + 0x8));
            if ((interlockedDecrement == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t1) + 0x8))();
            }
        }
    }
    combatObjectSaveLoadManager2 = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
    t4 = *(uint64_t *)&((fields::CombatBehaviorSearchTakeCover *)self)->spCoverSearch_m_pObject;
    if ((t4 != (uint64_t)combatObjectSaveLoadManager2)) {
        if (((uint64_t)combatObjectSaveLoadManager2 != (uint64_t)0)) {
            _InterlockedIncrement((long*)(combatObjectSaveLoadManager2 + 0x8));
            v1 = combatObjectSaveLoadManager2;
        } else {
            v1 = 0;
        }
        *(uint64_t *)&((fields::CombatBehaviorSearchTakeCover *)self)->spCoverSearch_m_pObject = (uint64_t)v1;
        if ((t4 != (uint64_t)0)) {
            interlockedDecrement2 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t4 + 0x8));
            if ((interlockedDecrement2 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t4) + 0x8))();
            }
        }
    }
    combatObjectSaveLoadManager3 = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
    t7 = *(uint64_t *)&((fields::CombatBehaviorSearchTakeCover *)self)->spCoverSearchResult_m_pObject;
    if ((t7 != (uint64_t)combatObjectSaveLoadManager3)) {
        if (((uint64_t)combatObjectSaveLoadManager3 != (uint64_t)0)) {
            _InterlockedIncrement((long*)(combatObjectSaveLoadManager3 + 0x8));
            v2 = combatObjectSaveLoadManager3;
        } else {
            v2 = 0;
        }
        *(uint64_t *)&((fields::CombatBehaviorSearchTakeCover *)self)->spCoverSearchResult_m_pObject = (uint64_t)v2;
        if ((t7 != (uint64_t)0)) {
            interlockedDecrement3 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t7 + 0x8));
            if ((interlockedDecrement3 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t7) + 0x8))();
            }
        }
    }
    combatObjectSaveLoadManager4 = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
    t10 = *(uint64_t *)&((fields::CombatBehaviorSearchTakeCover *)self)->spCoverLocation_m_pObject;
    if ((t10 != (uint64_t)combatObjectSaveLoadManager4)) {
        if (((uint64_t)combatObjectSaveLoadManager4 != (uint64_t)0)) {
            _InterlockedIncrement((long*)(combatObjectSaveLoadManager4 + 0x8));
            v3 = combatObjectSaveLoadManager4;
        } else {
            v3 = 0;
        }
        *(uint64_t *)&((fields::CombatBehaviorSearchTakeCover *)self)->spCoverLocation_m_pObject = (uint64_t)v3;
        if ((t10 != (uint64_t)0)) {
            interlockedDecrement4 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t10 + 0x8));
            if ((interlockedDecrement4 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t10) + 0x8))();
            }
        }
    }
    combatObjectSaveLoadManager5 = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
    t13 = *(uint64_t *)&((fields::CombatBehaviorSearchTakeCover *)self)->spAimController_m_pObject;
    if ((t13 != (uint64_t)combatObjectSaveLoadManager5)) {
        if (((uint64_t)combatObjectSaveLoadManager5 != (uint64_t)0)) {
            _InterlockedIncrement((long*)(combatObjectSaveLoadManager5 + 0x8));
            v4 = combatObjectSaveLoadManager5;
        } else {
            v4 = 0;
        }
        *(uint64_t *)&((fields::CombatBehaviorSearchTakeCover *)self)->spAimController_m_pObject = (uint64_t)v4;
        if ((t13 != (uint64_t)0)) {
            interlockedDecrement5 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t13 + 0x8));
            if ((interlockedDecrement5 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t13) + 0x8))();
            }
        }
    }
    AITimer_LoadGame((self + 0x28), apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorSearchTakeCover_LoadGame

// @f4 0x141199f80  game/ai/combat/CombatPathingRequest.h:70
namespace ns_CombatBehaviorSearch_lambda_d3f4cbf0_operator_call {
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

uint32_t CombatBehaviorSearch_lambda_d3f4cbf0_operator_call(NodeRef* a_this, Node* arShape)
{
    if ((arShape->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[arShape->type][a_this->node->type](arShape, a_this->node) != (bool)(arShape->flags & 1))
    {
        return BSContainer::Continue;
    }
    return BSContainer::Stop;
}
}   // namespace ns_CombatBehaviorSearch_lambda_d3f4cbf0_operator_call

// @f4 0x141199ff0  game/ai/combat/CombatPathingRequest.h:71
namespace ns_CombatBehaviorSearch_lambda_e3f70b05_operator_call {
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

uint32_t CombatBehaviorSearch_lambda_e3f70b05_operator_call(NodeRef* a_this, Node* arShape)
{
    if ((arShape->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[arShape->type][a_this->node->type](arShape, a_this->node) != (bool)(arShape->flags & 1))
    {
        return BSContainer::Continue;
    }
    return BSContainer::Stop;
}
}   // namespace ns_CombatBehaviorSearch_lambda_e3f70b05_operator_call

// @f4 0x14119a060  game/ai/combat/CombatPathingRequest.h:72
namespace ns_CombatBehaviorSearch_lambda_98afc5d1_operator_call {
struct Node {
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*PredFn)(Node*, Node*);
extern PredFn** CombatMathUtilities_pCheckIntersectionFunctionArray;

// src: reasoned name (evaluate node predicate via 2D dispatch table)
int CombatBehaviorSearch_lambda_98afc5d1_operator_call(Node** a, Node* arShape) {
    if ((arShape->flags & 0x80) != 0) {
        Node* n = *a;
        if (CombatMathUtilities_pCheckIntersectionFunctionArray[arShape->type][n->type](arShape, n) != ((arShape->flags & 1) != 0)) {
            return false;
        }
    }
    return true;
}
}   // namespace ns_CombatBehaviorSearch_lambda_98afc5d1_operator_call

// @f4 0x14119a1f0  game/ai/combat/CombatBehaviorSearch.cpp:97
namespace ns_CombatBehaviorTreeSearch_Initialize {
struct BehaviorTree;
struct TreeNode {
    const void* dispatch;
    FixedString name;
    TreeNode* parent;
    TreeNode** children;
    uint32_t count, capacity;
};
struct SearchContext;
struct CoverLocation;
typedef bool (*BehaviorCallback)(SearchContext*);
struct GameSetting;
struct PredicateNode : TreeNode { BehaviorCallback predicate; };
struct ConditionNode : TreeNode { bool (*predicate)(const ActorState*); bool inverted; };
struct SettingExpression { float (*predicate)(GameSetting*); GameSetting* setting; };
struct SettingNode : TreeNode { SettingExpression expression; };
struct TimedNode : TreeNode { float duration; };
struct ActionExpression { void (*evaluate)(SearchContext*, CoverLocation*); decltype(nullptr) target; };
struct ActionNode : TreeNode { ActionExpression expression; };
struct FlagNode : TreeNode { uint32_t flags; };
struct SearchPriority { uint32_t (*evaluate)(const SearchContext*); };
struct ComparisonExpression { SearchPriority priority; uint32_t operand; };
struct ConditionalComparison : TreeNode { ComparisonExpression expression; bool inverted; };
struct Attacker {};
struct Target {};
struct ActorPair { Attacker attacker; Target target; };
struct ActorPairExpression { float (*evaluate)(Actor*, Actor*); ActorPair pair; };
struct TargetExpression { bool (*evaluate)(const CombatGroup*, Actor*); Target target; };
struct TargetCondition : TreeNode { TargetExpression expression; bool inverted; };
struct ActorPairNode : TreeNode { ActorPairExpression expression; };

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
TreeNode* CombatBehaviorTree_CreateLink(const char*);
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


extern const char CombatBehaviorTreeNodeUpdateFunction_vftable;
bool CombatBehaviorContextSearch_CheckForNewSearchLocation(SearchContext*);
void CombatBehaviorContextSearch_SetCoverLocation(SearchContext*, CoverLocation*);
extern const char CombatBehaviorTreeNodeExecuteFunction_vftable_CombatBehaviorContextSearch;
float GetGameSettingValue_float(GameSetting*);
extern GameSetting fCombatSearchLookTime;
extern const char CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorIdle_SettingT;
extern GameSetting fCombatSearchInvestigateTime;
uint32_t CombatBehaviorContextSearch_QCurrentSearchPriority(const SearchContext*);
extern const char CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorContextSearch;
extern const char CombatBehaviorTreeNodeObject_CombatBehaviorSearchInvestigateDoor_vftable;
extern const char CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorSearchInvestigateFromCover;
extern const char CombatBehaviorTreeConditionalNode_vftable_Actor_ActorState;
bool ActorState_IsInCover(const ActorState*);
extern const char CombatBehaviorTreeNodeObject_vftable_CombatBehaviorFallbackSelector_NextChildSelector;
extern const char CombatBehaviorTreeNodeObject_CombatBehaviorForceFail_vftable;
extern const char CombatBehaviorTreeNodeObject1_CombatBehaviorMovementIdle_float_vftable;
extern const char CombatBehaviorTreeNodeObject_CombatBehaviorSequence_vftable;
extern const char CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorSearchCenter;
extern const char CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorSearchWander;
extern const char CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorSearchLocation;
extern const char CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorSearch;
extern const char CombatBehaviorTreeNodeObject_CombatBehaviorParallel_vftable;
extern const char CombatBehaviorTreeNodeObject_CombatBehaviorRepeat_vftable;
extern const char CombatBehaviorTreeNodeObject_CombatBehaviorForceSuccess_vftable;
extern const char CombatBehaviorTreeNodeObject_CombatBehaviorSearchTakeCover_vftable;
bool CombatGroup_GetTargetIdentified(const CombatGroup*, Actor*);
extern const char CombatBehaviorTreeConditionalNode_vftable_CombatGroup;
float CombatAIFormulas_CalcSearchStartWaitTime(Actor*, Actor*);
extern const char CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorFunc2;
bool CombatGroup_GetTargetObserved(const CombatGroup*, Actor*);
extern const char CombatBehaviorTreeCreateContextNode_CombatBehaviorContextSearch_vftable;

void CombatBehaviorTreeSearch_Initialize(BehaviorTree* tree) {
    PredicateNode* findSearchLocationNode;
    if (PredicateNode* storage = AllocateNode<PredicateNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeNodeUpdateFunction_vftable;
        storage->predicate = CombatBehaviorContextSearch_CheckForNewSearchLocation;
        findSearchLocationNode = storage;
    } else {
        findSearchLocationNode = 0;
    }
    ActionExpression clearCoverLocationNodeExpression = { CombatBehaviorContextSearch_SetCoverLocation, nullptr };
    ActionNode* clearCoverLocationNode;
    if (ActionNode* storage = AllocateNode<ActionNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->expression = clearCoverLocationNodeExpression;
        storage->dispatch = &CombatBehaviorTreeNodeExecuteFunction_vftable_CombatBehaviorContextSearch;
        clearCoverLocationNode = storage;
    } else {
        clearCoverLocationNode = 0;
    }
    SettingExpression lookingNodeExpression = { GetGameSettingValue_float, &fCombatSearchLookTime };
    SettingNode* lookingNode;
    if (SettingNode* storage = AllocateNode<SettingNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->expression = lookingNodeExpression;
        storage->dispatch = &CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorIdle_SettingT;
        lookingNode = storage;
    } else {
        lookingNode = 0;
    }
    SettingExpression investigatingNodeExpression = { GetGameSettingValue_float, &fCombatSearchInvestigateTime };
    SettingNode* investigatingNode;
    if (SettingNode* storage = AllocateNode<SettingNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->expression = investigatingNodeExpression;
        storage->dispatch = &CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorIdle_SettingT;
        investigatingNode = storage;
    } else {
        investigatingNode = 0;
    }
    SearchPriority priority = { CombatBehaviorContextSearch_QCurrentSearchPriority };
    ComparisonExpression conditionNodeExpression = { priority, 2 };
    ConditionalComparison* conditionNode;
    if (ConditionalComparison* storage = AllocateNode<ConditionalComparison>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorContextSearch;
        storage->expression = conditionNodeExpression;
        storage->inverted = true;
        conditionNode = storage;
    } else {
        conditionNode = 0;
    }
    char investigatingName[260];
    FormatTextBuffer(investigatingName, sizeof(investigatingName), "ConditionalNode - %s", "Investigating");
    FixedString temporaryName;
    BSFixedString_operator_assign_2(&conditionNode->name, BSFixedString_ctor_char(&temporaryName, investigatingName));
    BSFixedString_dtor(&temporaryName);
    CombatBehaviorTreeNode_AddChild(conditionNode, investigatingNode);
    TreeBranch investigatingBranch;
    CombatBehaviorTree_AddNode(&investigatingBranch, "Investigating", investigatingNode);
    TreeNode* investigatingDoorNode;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeNodeObject_CombatBehaviorSearchInvestigateDoor_vftable;
        investigatingDoorNode = storage;
    } else {
        investigatingDoorNode = 0;
    }
    SettingExpression investigatingFromCoverNodeExpression = { GetGameSettingValue_float, &fCombatSearchInvestigateTime };
    SettingNode* investigatingFromCoverNode;
    if (SettingNode* storage = AllocateNode<SettingNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorSearchInvestigateFromCover;
        storage->expression = investigatingFromCoverNodeExpression;
        investigatingFromCoverNode = storage;
    } else {
        investigatingFromCoverNode = 0;
    }
    ConditionNode* conditionNode2;
    if (ConditionNode* storage = AllocateNode<ConditionNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->inverted = true;
        storage->dispatch = &CombatBehaviorTreeConditionalNode_vftable_Actor_ActorState;
        storage->predicate = ActorState_IsInCover;
        conditionNode2 = storage;
    } else {
        conditionNode2 = 0;
    }
    char investigatingFromCoverName[260];
    FormatTextBuffer(investigatingFromCoverName, sizeof(investigatingFromCoverName), "ConditionalNode - %s", "Investigating From Cover");
    FixedString temporaryName2;
    BSFixedString_operator_assign_2(&conditionNode2->name, BSFixedString_ctor_char(&temporaryName2, investigatingFromCoverName));
    BSFixedString_dtor(&temporaryName2);
    CombatBehaviorTreeNode_AddChild(conditionNode2, investigatingFromCoverNode);
    TreeBranch investigatingFromCoverBranch;
    CombatBehaviorTree_AddNode(&investigatingFromCoverBranch, "Investigating From Cover", investigatingFromCoverNode);
    TreeNode* investigateSelectorNode;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeNodeObject_vftable_CombatBehaviorFallbackSelector_NextChildSelector;
        investigateSelectorNode = storage;
    } else {
        investigateSelectorNode = 0;
    }
    TreeNode* failSearchNode;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeNodeObject_CombatBehaviorForceFail_vftable;
        failSearchNode = storage;
    } else {
        failSearchNode = 0;
    }
    TimedNode* searchIdleNode;
    if (TimedNode* storage = AllocateNode<TimedNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->duration = 0.25f;
        storage->dispatch = &CombatBehaviorTreeNodeObject1_CombatBehaviorMovementIdle_float_vftable;
        searchIdleNode = storage;
    } else {
        searchIdleNode = 0;
    }
    TreeNode* idleSequenceNode;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeNodeObject_CombatBehaviorSequence_vftable;
        idleSequenceNode = storage;
    } else {
        idleSequenceNode = 0;
    }
    FlagNode* searchCenterNode;
    if (FlagNode* storage = AllocateNode<FlagNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->flags = 1;
        storage->dispatch = &CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorSearchCenter;
        searchCenterNode = storage;
    } else {
        searchCenterNode = 0;
    }
    FlagNode* searchWanderNode;
    if (FlagNode* storage = AllocateNode<FlagNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->flags = 1;
        storage->dispatch = &CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorSearchWander;
        searchWanderNode = storage;
    } else {
        searchWanderNode = 0;
    }
    FlagNode* searchUnimportantLocationNode;
    if (FlagNode* storage = AllocateNode<FlagNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorSearchLocation;
        storage->flags = 1;
        searchUnimportantLocationNode = storage;
    } else {
        searchUnimportantLocationNode = 0;
    }
    FlagNode* searchNode;
    if (FlagNode* storage = AllocateNode<FlagNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->flags = 2;
        storage->dispatch = &CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorSearch;
        searchNode = storage;
    } else {
        searchNode = 0;
    }
    FlagNode* searchLocationNode;
    if (FlagNode* storage = AllocateNode<FlagNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorSearchLocation;
        storage->flags = 2;
        searchLocationNode = storage;
    } else {
        searchLocationNode = 0;
    }
    TreeNode* searchSelectorNode;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeNodeObject_vftable_CombatBehaviorFallbackSelector_NextChildSelector;
        searchSelectorNode = storage;
    } else {
        searchSelectorNode = 0;
    }
    TreeNode* searchSequenceNode;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeNodeObject_CombatBehaviorSequence_vftable;
        searchSequenceNode = storage;
    } else {
        searchSequenceNode = 0;
    }
    TreeNode* searchParallelNode;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeNodeObject_CombatBehaviorParallel_vftable;
        searchParallelNode = storage;
    } else {
        searchParallelNode = 0;
    }
    TreeNode* searchRepeatNode;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeNodeObject_CombatBehaviorRepeat_vftable;
        searchRepeatNode = storage;
    } else {
        searchRepeatNode = 0;
    }
    TreeNode* forceSuccessNode;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeNodeObject_CombatBehaviorForceSuccess_vftable;
        forceSuccessNode = storage;
    } else {
        forceSuccessNode = 0;
    }
    TreeNode* takeCoverNode;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeNodeObject_CombatBehaviorSearchTakeCover_vftable;
        takeCoverNode = storage;
    } else {
        takeCoverNode = 0;
    }
    TargetExpression conditionNode3Expression = { CombatGroup_GetTargetIdentified, Target() };
    TargetCondition* conditionNode3;
    if (TargetCondition* storage = AllocateNode<TargetCondition>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->inverted = true;
        storage->dispatch = &CombatBehaviorTreeConditionalNode_vftable_CombatGroup;
        storage->expression = conditionNode3Expression;
        conditionNode3 = storage;
    } else {
        conditionNode3 = 0;
    }
    char takeCoverName[260];
    FormatTextBuffer(takeCoverName, sizeof(takeCoverName), "ConditionalNode - %s", "Take Cover");
    FixedString temporaryName3;
    BSFixedString_operator_assign_2(&conditionNode3->name, BSFixedString_ctor_char(&temporaryName3, takeCoverName));
    BSFixedString_dtor(&temporaryName3);
    CombatBehaviorTreeNode_AddChild(conditionNode3, takeCoverNode);
    TreeBranch takeCoverBranch;
    CombatBehaviorTree_AddNode(&takeCoverBranch, "Take Cover", takeCoverNode);
    ActorPairExpression waitToStartSearchNodeExpression;
    waitToStartSearchNodeExpression.evaluate = CombatAIFormulas_CalcSearchStartWaitTime;
    ActorPairNode* waitToStartSearchNode;
    if (ActorPairNode* storage = AllocateNode<ActorPairNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorFunc2;
        storage->expression = waitToStartSearchNodeExpression;
        waitToStartSearchNode = storage;
    } else {
        waitToStartSearchNode = 0;
    }
    TargetExpression conditionNode4Expression = { CombatGroup_GetTargetObserved, Target() };
    TargetCondition* conditionNode4;
    if (TargetCondition* storage = AllocateNode<TargetCondition>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->inverted = true;
        storage->dispatch = &CombatBehaviorTreeConditionalNode_vftable_CombatGroup;
        storage->expression = conditionNode4Expression;
        conditionNode4 = storage;
    } else {
        conditionNode4 = 0;
    }
    char waitToStartSearchName[260];
    FormatTextBuffer(waitToStartSearchName, sizeof(waitToStartSearchName), "ConditionalNode - %s", "Wait to Start Search");
    FixedString temporaryName4;
    BSFixedString_operator_assign_2(&conditionNode4->name, BSFixedString_ctor_char(&temporaryName4, waitToStartSearchName));
    BSFixedString_dtor(&temporaryName4);
    CombatBehaviorTreeNode_AddChild(conditionNode4, waitToStartSearchNode);
    TreeBranch waitToStartSearchBranch;
    CombatBehaviorTree_AddNode(&waitToStartSearchBranch, "Wait to Start Search", waitToStartSearchNode);
    TreeNode* searchStartSelectorNode;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeNodeObject_vftable_CombatBehaviorFallbackSelector_NextChildSelector;
        searchStartSelectorNode = storage;
    } else {
        searchStartSelectorNode = 0;
    }
    TreeNode* searchSequenceNode2;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeNodeObject_CombatBehaviorSequence_vftable;
        searchSequenceNode2 = storage;
    } else {
        searchSequenceNode2 = 0;
    }
    TreeNode* searchContextNode;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeCreateContextNode_CombatBehaviorContextSearch_vftable;
        searchContextNode = storage;
    } else {
        searchContextNode = 0;
    }
    TreeBranch findSearchLocationBranch;
    TreeBranch* findSearchLocationBranchResult = CombatBehaviorTree_AddNode(&findSearchLocationBranch, "!Find Search Location", findSearchLocationNode);
    TreeBranch clearCoverLocationBranch;
    TreeBranch* clearCoverLocationBranchResult = CombatBehaviorTree_AddNode(&clearCoverLocationBranch, "!Clear Cover Location", clearCoverLocationNode);
    TreeBranch lookingBranch;
    TreeBranch* lookingBranchResult = CombatBehaviorTree_AddNode(&lookingBranch, "Looking", lookingNode);
    TreeBranch investigatingDoorBranch;
    TreeBranch* investigatingDoorBranchResult = CombatBehaviorTree_AddNode(&investigatingDoorBranch, "Investigating Door", investigatingDoorNode);
    TreeBranch* investigatingFromCoverBranchTree = CombatBehaviorTree_TreeBuilder_operator_comma(&investigatingFromCoverBranch, investigatingDoorBranchResult);
    investigatingFromCoverBranchTree = CombatBehaviorTree_TreeBuilder_operator_comma(investigatingFromCoverBranchTree, &investigatingBranch);
    investigatingFromCoverBranchTree = CombatBehaviorTree_TreeBuilder_operator_comma(investigatingFromCoverBranchTree, lookingBranchResult);
    TreeBranch investigateSelectorBranch;
    TreeBranch* investigateSelectorBranchResult = CombatBehaviorTree_AddNode(&investigateSelectorBranch, "Investigate Selector", investigateSelectorNode);
    TreeBranch* investigateSelectorBranchTree = CombatBehaviorTree_TreeBuilder_operator_index(investigateSelectorBranchResult, investigatingFromCoverBranchTree);
    TreeBranch failSearchBranch;
    TreeBranch* failSearchBranchResult = CombatBehaviorTree_AddNode(&failSearchBranch, "Fail Search", failSearchNode);
    TreeBranch searchIdleBranch;
    TreeBranch* searchIdleBranchResult = CombatBehaviorTree_AddNode(&searchIdleBranch, "Search Idle", searchIdleNode);
    TreeBranch* searchIdleBranchTree = CombatBehaviorTree_TreeBuilder_operator_comma(searchIdleBranchResult, failSearchBranchResult);
    TreeBranch idleSequenceBranch;
    TreeBranch* idleSequenceBranchResult = CombatBehaviorTree_AddNode(&idleSequenceBranch, "Idle Sequence", idleSequenceNode);
    TreeBranch* idleSequenceBranchTree = CombatBehaviorTree_TreeBuilder_operator_index(idleSequenceBranchResult, searchIdleBranchTree);
    TreeBranch searchCenterBranch;
    TreeBranch* searchCenterBranchResult = CombatBehaviorTree_AddNode(&searchCenterBranch, "Search Center", searchCenterNode);
    TreeBranch searchWanderBranch;
    TreeBranch* searchWanderBranchResult = CombatBehaviorTree_AddNode(&searchWanderBranch, "Search Wander", searchWanderNode);
    TreeBranch searchUnimportantLocationBranch;
    TreeBranch* searchUnimportantLocationBranchResult = CombatBehaviorTree_AddNode(&searchUnimportantLocationBranch, "Search Unimportant Location", searchUnimportantLocationNode);
    TreeBranch searchBranch;
    TreeBranch* searchBranchResult = CombatBehaviorTree_AddNode(&searchBranch, "Search", searchNode);
    TreeBranch searchLocationBranch;
    TreeBranch* searchLocationBranchResult = CombatBehaviorTree_AddNode(&searchLocationBranch, "Search Location", searchLocationNode);
    TreeBranch* searchLocationBranchTree = CombatBehaviorTree_TreeBuilder_operator_comma(searchLocationBranchResult, searchBranchResult);
    searchLocationBranchTree = CombatBehaviorTree_TreeBuilder_operator_comma(searchLocationBranchTree, searchUnimportantLocationBranchResult);
    searchLocationBranchTree = CombatBehaviorTree_TreeBuilder_operator_comma(searchLocationBranchTree, searchWanderBranchResult);
    searchLocationBranchTree = CombatBehaviorTree_TreeBuilder_operator_comma(searchLocationBranchTree, searchCenterBranchResult);
    searchLocationBranchTree = CombatBehaviorTree_TreeBuilder_operator_comma(searchLocationBranchTree, idleSequenceBranchTree);
    TreeBranch searchSelectorBranch;
    TreeBranch* searchSelectorBranchResult = CombatBehaviorTree_AddNode(&searchSelectorBranch, "Search Selector", searchSelectorNode);
    TreeBranch* searchSelectorBranchTree = CombatBehaviorTree_TreeBuilder_operator_index(searchSelectorBranchResult, searchLocationBranchTree);
    searchSelectorBranchTree = CombatBehaviorTree_TreeBuilder_operator_comma(searchSelectorBranchTree, investigateSelectorBranchTree);
    searchSelectorBranchTree = CombatBehaviorTree_TreeBuilder_operator_comma(searchSelectorBranchTree, clearCoverLocationBranchResult);
    TreeBranch searchSequenceBranch;
    TreeBranch* searchSequenceBranchResult = CombatBehaviorTree_AddNode(&searchSequenceBranch, "Search Sequence", searchSequenceNode);
    TreeBranch* searchSequenceBranchTree = CombatBehaviorTree_TreeBuilder_operator_index(searchSequenceBranchResult, searchSelectorBranchTree);
    searchSequenceBranchTree = CombatBehaviorTree_TreeBuilder_operator_comma(searchSequenceBranchTree, findSearchLocationBranchResult);
    TreeBranch searchParallelBranch;
    TreeBranch* searchParallelBranchResult = CombatBehaviorTree_AddNode(&searchParallelBranch, "Search Parallel", searchParallelNode);
    TreeBranch* searchParallelBranchTree = CombatBehaviorTree_TreeBuilder_operator_index(searchParallelBranchResult, searchSequenceBranchTree);
    TreeBranch searchRepeatBranch;
    TreeBranch* searchRepeatBranchResult = CombatBehaviorTree_AddNode(&searchRepeatBranch, "Search Repeat", searchRepeatNode);
    TreeBranch* searchRepeatBranchTree = CombatBehaviorTree_TreeBuilder_operator_index(searchRepeatBranchResult, searchParallelBranchTree);
    TreeBranch forceSuccessBranch;
    TreeBranch* forceSuccessBranchResult = CombatBehaviorTree_AddNode(&forceSuccessBranch, "Force Success", forceSuccessNode);
    TreeBranch* waitToStartSearchBranchTree = CombatBehaviorTree_TreeBuilder_operator_comma(&waitToStartSearchBranch, &takeCoverBranch);
    waitToStartSearchBranchTree = CombatBehaviorTree_TreeBuilder_operator_comma(waitToStartSearchBranchTree, forceSuccessBranchResult);
    TreeBranch searchStartSelectorBranch;
    TreeBranch* searchStartSelectorBranchResult = CombatBehaviorTree_AddNode(&searchStartSelectorBranch, "Search Start Selector", searchStartSelectorNode);
    TreeBranch* searchStartSelectorBranchTree = CombatBehaviorTree_TreeBuilder_operator_index(searchStartSelectorBranchResult, waitToStartSearchBranchTree);
    searchStartSelectorBranchTree = CombatBehaviorTree_TreeBuilder_operator_comma(searchStartSelectorBranchTree, searchRepeatBranchTree);
    TreeBranch searchSequenceBranch2;
    TreeBranch* searchSequenceBranch2Result = CombatBehaviorTree_AddNode(&searchSequenceBranch2, "Search Sequence", searchSequenceNode2);
    TreeBranch* searchSequenceBranch2Tree = CombatBehaviorTree_TreeBuilder_operator_index(searchSequenceBranch2Result, searchStartSelectorBranchTree);
    TreeBranch searchContextBranch;
    TreeBranch* searchContextBranchResult = CombatBehaviorTree_AddNode(&searchContextBranch, "Search Context", searchContextNode);
    TreeBranch* searchContextBranchTree = CombatBehaviorTree_TreeBuilder_operator_index(searchContextBranchResult, searchSequenceBranch2Tree);
    TreeNode* root = CombatBehaviorTree_TreeBuilder_GetNode(searchContextBranchTree);
    CombatBehaviorTree_CreateTree(tree, root);
    searchContextBranch.Release();
    searchSequenceBranch2.Release();
    searchStartSelectorBranch.Release();
    waitToStartSearchBranch.Release();
    takeCoverBranch.Release();
    forceSuccessBranch.Release();
    searchRepeatBranch.Release();
    searchParallelBranch.Release();
    searchSequenceBranch.Release();
    searchSelectorBranch.Release();
    searchLocationBranch.Release();
    searchBranch.Release();
    searchUnimportantLocationBranch.Release();
    searchWanderBranch.Release();
    searchCenterBranch.Release();
    idleSequenceBranch.Release();
    searchIdleBranch.Release();
    failSearchBranch.Release();
    investigateSelectorBranch.Release();
    investigatingFromCoverBranch.Release();
    investigatingDoorBranch.Release();
    investigatingBranch.Release();
    lookingBranch.Release();
    clearCoverLocationBranch.Release();
    findSearchLocationBranch.Release();
}
}   // namespace ns_CombatBehaviorTreeSearch_Initialize

// @f4 0x14119b900  game/ai/combat/CombatBehaviorSearch.cpp:332
namespace ns_CombatPathingGoalPolicySearch_LoadGame {

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool SetSize(uint32_t auiNewSize);
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    uint32_t uiHandle;
};



template <class T>
class BSTSmartPointerIntrusiveRefCount;

template <class T, template <class> class RefManager>
class BSTSmartPointer {
public:
    T* pObject;
};

class BGSLoadGameBuffer {
public:
    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& ahHandle);
    unsigned int LoadVariableSizedValue();
    void LoadDataEndian(void* apData, unsigned int auiSize, unsigned int auiElementSize);
};

// A global point in uninitialized data (set at run time); GoalLocation is reset to it after a load.
extern NiPoint3 NiPoint3_ZERO;


class CombatPathingGoalPolicySearch : public CombatPathingGoalPolicy {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    BSTSmartPointer<BSPathingLOSGridMap, BSTSmartPointerIntrusiveRefCount> spLOSGridMap;
    BSTArray<NiPoint3, BSTArrayHeapAllocator> IgnoreLocationArray;
    NiPoint3 SearchLocation;
    NiPoint3 GoalLocation;
    BSTSmartPointer<BSPathingLOSMap, BSTSmartPointerIntrusiveRefCount> spLOSMap;
};

// src: PC_PDB_2019 0x14119b900
void CombatPathingGoalPolicySearch::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer) {
    apLoadGameBuffer->LoadFormID(hActor);
    const unsigned int uiCount = apLoadGameBuffer->LoadVariableSizedValue();
    IgnoreLocationArray.SetSize(uiCount);
    for (unsigned int i = 0; i < uiCount; ++i) {
        apLoadGameBuffer->LoadDataEndian(&IgnoreLocationArray[i], sizeof(NiPoint3), sizeof(float));
    }
    apLoadGameBuffer->LoadDataEndian(&SearchLocation, sizeof(NiPoint3), sizeof(float));
    GoalLocation = NiPoint3_ZERO;
}
}   // namespace ns_CombatPathingGoalPolicySearch_LoadGame

// @f4 0x14119b9d0  game/ai/combat/CombatBehaviorSearch.cpp:312
namespace ns_CombatPathingGoalPolicySearch_operator_assign {
extern "C" void BSTArray_CopyTo_NiPoint3(void* dst, void* src);
extern "C" void BSTSmartPointer_operator_assign_CombatBehaviorSearch(void* dst, void* src);

struct Cls {
    uint8_t unk00[8];
    uint32_t unk08;
    uint8_t unk0c[4];
    void* unk10;
    uint8_t unk18[0x18];
    uint32_t unk30;
    uint32_t unk34;
    uint32_t unk38;
    uint8_t unk3c[0xc];
    uint8_t unk48[1];
};

struct RefCounted {
    uint8_t unk00[0x80];
    volatile long refCount;
};

extern "C" void CombatPathingGoalPolicySearch_operator_assign(Cls* self, Cls* arPolicy)
{
    self->unk08 = arPolicy->unk08;
    void* rax = arPolicy->unk10;
    void* rcx = self->unk10;
    if (rax != rcx) {
        if (rax != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<RefCounted*>(rax)->refCount);
        }
        self->unk10 = rax;
        if (rcx != nullptr) {
            if (_InterlockedDecrement(&reinterpret_cast<RefCounted*>(rcx)->refCount) == 0) {
                delete reinterpret_cast<BSPathingLOSGridMap*>(rcx);
            }
        }
    }
    BSTArray_CopyTo_NiPoint3(&arPolicy->unk18[0], &self->unk18[0]);
    self->unk30 = arPolicy->unk30;
    self->unk34 = arPolicy->unk34;
    self->unk38 = arPolicy->unk38;
    BSTSmartPointer_operator_assign_CombatBehaviorSearch(&self->unk48[0], &arPolicy->unk48[0]);
}
}   // namespace ns_CombatPathingGoalPolicySearch_operator_assign

// @f4 0x14119ba60  game/ai/combat/CombatBehaviorSearch.cpp:360
namespace ns_CombatSearchLockData_CanTraverse {
// src: PC_PDB_2019 0x14119ba60
// CombatSearchLockData::CanTraverse: a searching combatant only passes doors whose reference resolves to a door form
// without the 0x20 door flag; those are then judged by the plain pathing lock rules.



struct TESForm
{
    char pad00[0x1a];
    unsigned char formType;
};

struct TESObjectDOOR : TESForm
{
    char pad1b[0x130 - 0x1b];
    unsigned char cFlags;
};

class TESObjectREFR
{
public:
    char pad00[0x20];
    BSHandleRefObject handleRefObject;
    char pad30[0xe0 - 0x30];
    TESForm* pObjectReference;
};

struct SmartPtr
{
    TESObjectREFR* pObject;
};

bool ResolveHandle(const unsigned int* apHandle, SmartPtr& arSmartPtr);

template <class T, class U>
class BSPointerHandle
{
public:
    unsigned int uiHandle;
};

template <int A, int B>
class BSUntypedPointerHandle;

inline TESObjectREFR* GetRef(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arHandle)
{
    SmartPtr sp;
    sp.pObject = 0;
    ResolveHandle(&arHandle.uiHandle, sp);
    return sp.pObject;
}

class PathingDoor
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QDoor() const;
};

class BSPathingDoor : public PathingDoor
{
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class R>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }

    T* pPtr;
};

class PathingLockData
{
public:
    virtual bool CanTraverse(const BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>& arspDoor,
                             float& arfCost) const;
};

class CombatSearchLockData : public PathingLockData
{
public:
    virtual bool CanTraverse(const BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>& arspDoor,
                             float& arfCost) const;
};

bool CombatSearchLockData::CanTraverse(const BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>& arspDoor,
                                       float& arfCost) const
{
    bool bResult = false;
    TESObjectREFR* pDoorRef = GetRef(arspDoor->QDoor());
    if (pDoorRef)
    {
        const TESForm* pForm = pDoorRef->pObjectReference;
        if (pForm->formType == 0x20 && !(static_cast<const TESObjectDOOR*>(pForm)->cFlags & 0x20))
            bResult = PathingLockData::CanTraverse(arspDoor, arfCost);
        pDoorRef->handleRefObject.DecRefCount();
    }
    return bResult;
}
}   // namespace ns_CombatSearchLockData_CanTraverse

// @f4 0x14119bb10  game/ai/combat/CombatBehaviorSearch.cpp:523
namespace ns_CombatPathingGoalPolicySearchWander_IsGoal {
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int FreeListBits, int AgeShift>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : m_handle(other.m_handle) {}

    uint32_t m_handle;
};


// src: symbol map (BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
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
    T* get() const { return m_pointer; }

    T* m_pointer;
};

// src: PC_PDB_2019 (BSNavmesh)
class BSNavmesh
{
public:
    virtual ~BSNavmesh();
    // src: reasoned name (slot 1, the ID the LOS map is keyed by)
    virtual uint32_t GetNavmeshID() const = 0;
};

// src: PC_PDB_2019 (BSFastNavmeshTriLocation)
class BSFastNavmeshTriLocation
{
public:
    BSNavmesh* pNavmesh;            // 00 (reasoned name)
    uint16_t usTriangle;            // 08 (reasoned name)
    uint8_t pad0a[0x10 - 0x0a];
    NiPoint3 Location;              // 10 (reasoned name)
};

// src: PC_PDB_2019 (CombatNavmeshSearchNode)
class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation
{
public:
    float fDistance;                // 20
    uint16_t usUserData;            // 24
    uint8_t ucGoalIndex;            // 26
    uint8_t Flags;                  // 27
};



// src: symbol map (CombatThreatMap)
class CombatThreatMap
{
public:
    bool CheckLocationForThreats(BSPointerHandle<Actor> ahActor, const NiPoint3& arLocation, float afRadius,
                                 float afTime) const;
};

extern CombatThreatMap* BSTSingletonSDMBase_pinstanceS_CombatThreatMap;  // CombatThreatMap::pinstanceS

// src: symbol map (CombatPathingRequest)
class CombatPathingRequest
{
public:
    float GetSpeed() const;

    uint8_t pad00[0x10];
    NiPoint3 StartLocation;             // 10 (reasoned name)
    uint8_t pad1c[0xc0 - 0x1c];
    float fActorRadius;                 // c0 (reasoned name)
    uint8_t padc4[0x140 - 0xc4];
    BSPointerHandle<Actor> hActor;      // 140 (reasoned name)
};

// stand-in: the navmesh search a goal policy belongs to
class CombatNavmeshSearch
{
public:
    uint8_t pad000[0x170];
    CombatPathingRequest* pRequest;     // 170 (reasoned name)
    uint8_t pad178[0x1c0 - 0x178];
    void* pGoalNode;                    // 1c0 (reasoned name)
};

// src: PC_PDB_2019 (CombatPathingGoalPolicy)
class CombatPathingGoalPolicy
{
public:
    // src: reasoned names
    enum RESULT
    {
        RESULT_REJECT = 0,
        RESULT_CONTINUE = 1,
        RESULT_GOAL = 2,
    };

    CombatNavmeshSearch* pSearch;       // 00 (reasoned name)
};

extern float fCombatSearchWanderDistance_uValue_str;             // minimum wander distance

// src: PC_PDB_2019 (CombatPathingGoalPolicySearchWander)
class CombatPathingGoalPolicySearchWander : public CombatPathingGoalPolicy
{
public:
    RESULT IsGoal(const CombatNavmeshSearchNode& arNode);

    BSPointerHandle<Actor> hActor;                          // 08
    BSTSmartPointer<BSPathingLOSGridMap> spLOSGridMap;      // 10
    NiPoint3 WanderLocation;                                // 18
    BSTSmartPointer<BSPathingLOSMap> spLOSMap;              // 28
};

// src: PC_PDB_2019 0x14119bb10
CombatPathingGoalPolicy::RESULT CombatPathingGoalPolicySearchWander::IsGoal(const CombatNavmeshSearchNode& arNode)
{
    const CombatPathingRequest* request = pSearch->pRequest;
    const float dx = arNode.Location.x - request->StartLocation.x;
    const float dy = arNode.Location.y - request->StartLocation.y;
    const float dz = arNode.Location.z - request->StartLocation.z;
    if (dx * dx + dy * dy + dz * dz > fCombatSearchWanderDistance_uValue_str * fCombatSearchWanderDistance_uValue_str) {
        const float distance = arNode.fDistance;
        const CombatThreatMap* threatMap = BSTSingletonSDMBase_pinstanceS_CombatThreatMap;
        const float radius = request->fActorRadius;
        if (!threatMap->CheckLocationForThreats(request->hActor, arNode.Location, radius, distance / request->GetSpeed())) {
            if (spLOSMap.get() && spLOSMap.get()->GetAt(arNode.pNavmesh->GetNavmeshID(), arNode.usTriangle) == 0x7f) {
                if (!pSearch->pGoalNode)
                    return RESULT_GOAL;
            } else {
                return RESULT_CONTINUE;
            }
        }
        return RESULT_REJECT;
    }
    return RESULT_REJECT;
}
}   // namespace ns_CombatPathingGoalPolicySearchWander_IsGoal

// @f4 0x14119bf10  game/ai/combat/CombatBehaviorSearch.cpp:585
namespace ns_CombatPathingGoalPolicySearchWander_LoadGame {
uint64_t BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(uint64_t, uint64_t);
uint64_t BGSLoadGameBuffer_LoadDataEndian(uint64_t, uint64_t, uint32_t, uint32_t);

uint64_t CombatPathingGoalPolicySearchWander_LoadGame(uint64_t self, uint64_t apLoadGameBuffer)
{
    BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(apLoadGameBuffer, self + 0x8);
    return BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, self + 0x18, static_cast<uint32_t>(static_cast<uint64_t>(4) + 0x8), 4);
}
}   // namespace ns_CombatPathingGoalPolicySearchWander_LoadGame

// @f4 0x14119bf80  game/ai/combat/CombatBehaviorSearch.cpp:733
namespace ns_CombatPathingGoalPolicyInvestigateLocation_SaveGame {

struct BGSSaveGameBuffer
{
    uint8_t unknown000[0x8];
    uint8_t* Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
};

void CombatPathingGoalPolicyFindCover_SaveGame(CombatPathingGoalPolicyInvestigateLocation* object, BGSSaveGameBuffer* array);
void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer* array, uint32_t size);

void CombatPathingGoalPolicyInvestigateLocation_SaveGame(CombatPathingGoalPolicyInvestigateLocation* object, BGSSaveGameBuffer* apSaveGameBuffer)
{
    CombatPathingGoalPolicyFindCover_SaveGame(object, apSaveGameBuffer);
    float value = object->fLOSDistance;
    uint32_t newSize = apSaveGameBuffer->iBufferPosition + 4;
    if (newSize > apSaveGameBuffer->iBufferSize)
    {
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, newSize);
    }
    uint32_t offset = apSaveGameBuffer->iBufferPosition;
    float* destination = (float*)(apSaveGameBuffer->Buffer + offset);
    *destination = value;
    apSaveGameBuffer->iBufferPosition = newSize;
}
}   // namespace ns_CombatPathingGoalPolicyInvestigateLocation_SaveGame

// @f4 0x14119bfe0  game/ai/combat/CombatBehaviorSearch.cpp:743
namespace ns_CombatPathingGoalPolicyInvestigateLocation_LoadGame {
struct CombatPathingGoalPolicyInvestigateLocation;

struct CombatPathingGoalPolicyInvestigateLocation
{
	char pad00[0x38];
	Member38_Object k38;
    void LoadGame(unsigned __int64 auiArg1);
};

void CombatPathingGoalPolicyFindCover_LoadGame();
void BGSLoadGameBuffer_LoadDataEndian(unsigned __int64, void*, unsigned int, unsigned int);

void CombatPathingGoalPolicyInvestigateLocation::LoadGame(unsigned __int64 apLoadGameBuffer)
{
	CombatPathingGoalPolicyFindCover_LoadGame();
	BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &k38, 4, 4);
}
}   // namespace ns_CombatPathingGoalPolicyInvestigateLocation_LoadGame

// @f4 0x14119c030  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatBehaviorSearch_lambda_bb001de6_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool CombatBehaviorSearch_lambda_bb001de6_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatBehaviorSearch_lambda_bb001de6_operator_call

// @f4 0x14119c0b0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatBehaviorSearch_lambda_f6d1c6f8_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool CombatBehaviorSearch_lambda_f6d1c6f8_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatBehaviorSearch_lambda_f6d1c6f8_operator_call

// @f4 0x14119c140  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorSearch_lambda_cdf753d6_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool CombatBehaviorSearch_lambda_cdf753d6_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatBehaviorSearch_lambda_cdf753d6_operator_call

// @f4 0x14119c160  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorSearch_lambda_cdf753d6_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool CombatBehaviorSearch_lambda_cdf753d6_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatBehaviorSearch_lambda_cdf753d6_helper_func_cdecl

// @f4 0x14119c1b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorSearch_lambda_338c58db_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatBehaviorSearch_lambda_338c58db_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_CombatBehaviorSearch_lambda_338c58db_operator_call

// @f4 0x14119c200  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorSearch_lambda_338c58db_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatBehaviorSearch_lambda_338c58db_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_CombatBehaviorSearch_lambda_338c58db_helper_func_cdecl

// @f4 0x14119c290  game/ai/combat/CombatSharedPath.inl:260
namespace ns_CombatBehaviorSearch_lambda_68147b7c_operator_call {
struct Reference;

struct NiRefObject {
    virtual void unk00();
    virtual void DeleteThis();

    void Release()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;
};

struct LocalReference {
    uint64_t field00; uint64_t DeleteThis; uint64_t unk10; uint64_t unk18;
    NiRefObject handleRef;
};

struct Filter {
    Params* params;
};

struct __declspec(align(16)) ReferenceHolder {
    LocalReference* pointer;
};
void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(const uint32_t*,Reference**);
float CombatUtilities_CalculateDistanceSquared_NiPoint3(Reference*,const void*);

static inline const void* PointsOrNull(const PathSource* source)
{
    return source->pointCount == 0 ? 0 : source->points;
}

static inline bool IsBeyondRadius(const Filter* self, LocalReference* reference)
{
    float distance = CombatUtilities_CalculateDistanceSquared_NiPoint3((Reference*)reference, PointsOrNull(self->params->source));
    float radius = self->params->radius;
    return distance > radius * radius;
}

// src: PC_PDB_2019 0x14119c290
int CombatBehaviorSearch_lambda_68147b7c_operator_call(Filter* self, const uint32_t* ahPartner, uint8_t* arbRemove)
{
    uint32_t isOutside = 0;
    uint32_t target = *ahPartner;
    ReferenceHolder sppartner;
    sppartner.pointer = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&target, (Reference**)&sppartner.pointer);

    LocalReference* reference = sppartner.pointer;
    if (!reference || IsBeyondRadius(self, reference))
        isOutside = 1;
    *arbRemove = (uint8_t)isOutside;

    if (reference)
        reference->handleRef.Release();
    return BSContainer::Continue;
}
}   // namespace ns_CombatBehaviorSearch_lambda_68147b7c_operator_call

// @f4 0x14119c360  game/ai/combat/CombatSharedPath.inl:260
namespace ns_CombatBehaviorSearch_lambda_e79d1101_operator_call {
struct Reference;

struct NiRefObject {
    virtual void unk00();
    virtual void DeleteThis();

    void Release()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;
};

struct LocalReference {
    uint64_t field00; uint64_t DeleteThis; uint64_t unk10; uint64_t unk18;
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
    LocalReference* pointer;
};
void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(const uint32_t*,Reference**);
float CombatUtilities_CalculateDistanceSquared_NiPoint3(Reference*,const void*);

static inline const void* PointsOrNull(const PathSource* source)
{
    return source->pointCount == 0 ? 0 : source->points;
}

static inline bool IsBeyondRadius(const Filter* self, LocalReference* reference)
{
    float distance = CombatUtilities_CalculateDistanceSquared_NiPoint3((Reference*)reference, PointsOrNull(self->params->source));
    float radius = self->params->radius;
    return distance > radius * radius;
}

// src: PC_PDB_2019 0x14119c360
int CombatBehaviorSearch_lambda_e79d1101_operator_call(Filter* self, const uint32_t* ahPartner, uint8_t* arbRemove)
{
    uint32_t isOutside = 0;
    uint32_t target = *ahPartner;
    ReferenceHolder sppartner;
    sppartner.pointer = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&target, (Reference**)&sppartner.pointer);

    LocalReference* reference = sppartner.pointer;
    if (!reference || IsBeyondRadius(self, reference))
        isOutside = 1;
    *arbRemove = (uint8_t)isOutside;

    if (reference)
        reference->handleRef.Release();
    return BSContainer::Continue;
}
}   // namespace ns_CombatBehaviorSearch_lambda_e79d1101_operator_call

// @f4 0x14119c640  game/ai/combat/CombatBehaviorExpression.h:37
namespace ns_CombatBehaviorBinaryExpression_operator_cast_bool_bool_CombatBehaviorContextSearch {
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetBuffer() const { return bLocal ? (void*)&acLocal : pHeap; }

    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    union {
        void* pHeap;
        char acLocal[N];
    };
};

class CombatBehaviorStack {
public:
    struct ObjectEntry {
        uint64_t uiTypeData;
        uint32_t uiOffset;
    };

    class ObjectPtr {
    public:
        template <class T>
        T* GetObject() const {
            const ObjectEntry* pEntries = static_cast<const ObjectEntry*>(pStack->kObjects.GetBuffer());
            return reinterpret_cast<T*>(pStack->pBuffer + pEntries[uiIndex].uiOffset);
        }

        CombatBehaviorStack* pStack;
        uint32_t uiIndex;
    };

    char* pBuffer;
    uint64_t uiBufferSize;
    BSTSmallArrayHeapAllocator<0x100> kObjects;
};

class CombatBehaviorThread {
public:
    uint8_t aUnknown[0x128];
    CombatBehaviorStack::ObjectPtr kCurrentObject;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

template <class T, class F>
class CombatBehaviorMemberFunc {
public:
    F pFunction;
};

template <class M, class V, class Op>
class CombatBehaviorBinaryExpression {
public:
    operator bool() const;

    M kFunction;
    V uiValue;
};

typedef CombatBehaviorMemberFunc<CombatBehaviorContextSearch, unsigned int (CombatBehaviorContextSearch::*)() const> SearchFunc;

// src: PC_PDB_2019 0x14119c640
template <>
CombatBehaviorBinaryExpression<SearchFunc, unsigned int, OpGreaterThan>::operator bool() const {
    CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
    CombatBehaviorStack::ObjectPtr kObject = pThread->kCurrentObject;
    CombatBehaviorContextSearch* pContext = kObject.GetObject<CombatBehaviorContextSearch>();
    unsigned int uiResult = (pContext->*kFunction.pFunction)();
    return uiResult > uiValue;
}
}   // namespace ns_CombatBehaviorBinaryExpression_operator_cast_bool_bool_CombatBehaviorContextSearch

// @f4 0x14119c6a0  game/ai/combat/CombatBehaviorExpression.h:63
namespace ns_CombatBehaviorExpression_operator_cast_bool_bool_CombatBehaviorContextSearch_uint {
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetBuffer() const { return bLocal ? (void*)&acLocal : pHeap; }

    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    union {
        void* pHeap;
        char acLocal[N];
    };
};

class CombatBehaviorStack {
public:
    struct ObjectEntry {
        uint64_t uiTypeData;
        uint32_t uiOffset;
    };

    class ObjectPtr {
    public:
        template <class T>
        T* GetObject() const {
            const ObjectEntry* pEntries = static_cast<const ObjectEntry*>(pStack->kObjects.GetBuffer());
            return reinterpret_cast<T*>(pStack->pBuffer + pEntries[uiIndex].uiOffset);
        }

        CombatBehaviorStack* pStack;
        uint32_t uiIndex;
    };

    char* pBuffer;
    uint64_t uiBufferSize;
    BSTSmallArrayHeapAllocator<0x100> kObjects;
};

class CombatBehaviorThread {
public:
    uint8_t aUnknown[0x128];
    CombatBehaviorStack::ObjectPtr kCurrentObject;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatBehaviorContextSearch {
public:
    unsigned int GetValue() const;
};

typedef unsigned int (CombatBehaviorContextSearch::*SearchFunc)() const;

template <class T, class F>
class CombatBehaviorBinaryExpression {
public:
    F pFunction;
    unsigned int uiValue;
};

template <class E>
class CombatBehaviorExpression;

template <class T, class F>
class CombatBehaviorExpression<CombatBehaviorBinaryExpression<T, F> > {
public:
    template <class R>
    operator R() const {
        CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
        CombatBehaviorStack::ObjectPtr kObject = pThread->kCurrentObject;
        T* pContext = kObject.GetObject<T>();
        unsigned int uiResult = (pContext->*kFunction.pFunction)();
        return uiResult > kFunction.uiValue;
    }

    CombatBehaviorBinaryExpression<T, F> kFunction;
};

typedef CombatBehaviorBinaryExpression<CombatBehaviorContextSearch, SearchFunc> SearchExpr;

// src: PC_PDB_2019 0x14119c6a0
template <>
template <>
CombatBehaviorExpression<SearchExpr>::operator bool() const {
    CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
    CombatBehaviorStack::ObjectPtr kObject = pThread->kCurrentObject;
    CombatBehaviorContextSearch* pContext = kObject.GetObject<CombatBehaviorContextSearch>();
    unsigned int uiResult = (pContext->*kFunction.pFunction)();
    return uiResult > kFunction.uiValue;
}
}   // namespace ns_CombatBehaviorExpression_operator_cast_bool_bool_CombatBehaviorContextSearch_uint

// @f4 0x14119c700  game/ai/combat/CombatBehaviorExpression.h:63
namespace ns_CombatBehaviorExpression_operator_cast_bool_bool_Actor_ActorState {
struct Dispatcher
{
    uint8_t unknown000[0x128];
    uint8_t unknown128;
};

Dispatcher* CombatBehaviorController_GetCurrentAttacker();

struct Object
{
    void (*callback)(void* argument);
};

void CombatBehaviorExpression_operator_cast_bool_bool_Actor_ActorState(Object* object)
{
    Dispatcher* dispatcher = CombatBehaviorController_GetCurrentAttacker();
    if (dispatcher != NULL)
        object->callback(&dispatcher->unknown128);
    else
        object->callback(NULL);
}
}   // namespace ns_CombatBehaviorExpression_operator_cast_bool_bool_Actor_ActorState

// @f4 0x14119c740  game/ai/combat/CombatBehaviorExpression.h:63
namespace ns_CombatBehaviorExpression_operator_cast_bool_bool_CombatGroup {
class CallbackInput;
class CallbackOther;

// src: reasoned layout from this function: a two-argument test callback first, a part at +8
struct PairCallbackOwner {
    bool (*test)(CallbackInput* input, CallbackOther* other);   // 00
    uint8_t part[8];                                             // 08
};

CallbackInput* CombatBehaviorController_GetCurrentCombatGroup(PairCallbackOwner* owner);   // the first input
CallbackOther* CombatBehaviorTree_CombatBehaviorTarget_operator_cast_Actor(void* part);                 // the second input

// src: the function's name is not known. Says whether the owner's callback fails for CombatBehaviorController_GetCurrentCombatGroup(owner) and
// CombatBehaviorTree_CombatBehaviorTarget_operator_cast_Actor(owner + 8).
bool CombatBehaviorExpression_operator_cast_bool_bool_CombatGroup(PairCallbackOwner* owner)
{
    CallbackInput* input = CombatBehaviorController_GetCurrentCombatGroup(owner);
    CallbackOther* other = CombatBehaviorTree_CombatBehaviorTarget_operator_cast_Actor(owner->part);
    return !owner->test(input, other);
}
}   // namespace ns_CombatBehaviorExpression_operator_cast_bool_bool_CombatGroup

// @f4 0x14119c780  game/ai/combat/CombatBehaviorExpression.h:63
namespace ns_CombatBehaviorExpression_operator_cast_bool_bool_CombatBehaviorSearch {
class CombatBehaviorThread;

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatCoverLocation;
class CombatBehaviorContextSearch
{
public:
    CombatCoverLocation* pVtable;   // 0x00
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

typedef CombatBehaviorMemberFunc<CombatBehaviorContextSearch, bool (CombatBehaviorContextSearch::*)()> SearchMemberFunc;

// Negates the search context member function result.
// src: PC_PDB_2019 0x14119c780
template <>
template <>
CombatBehaviorExpression<CombatBehaviorUnaryExpression<SearchMemberFunc, OpNot> >::operator bool() const
{
    return !(CombatBehaviorThread::GetCurrentContext<CombatBehaviorContextSearch>()->*kExpression.kExpression.pFunc)();
}
}   // namespace ns_CombatBehaviorExpression_operator_cast_bool_bool_CombatBehaviorSearch

// @f4 0x14119c7e0  game/ai/combat/CombatBehaviorExpression.h:157
namespace ns_CombatBehaviorMemberFunc1_operator_cast_bool_bool_CombatGroup {
uint64_t CombatBehaviorController_GetCurrentCombatGroup();
uint64_t CombatBehaviorTree_CombatBehaviorTarget_operator_cast_Actor(uint64_t);
typedef uint64_t (*HelperCallback_31)(uint64_t, uint64_t);

void CombatBehaviorMemberFunc1_operator_cast_bool_bool_CombatGroup(uint64_t self)
{
    const uint64_t callResult1 = CombatBehaviorController_GetCurrentCombatGroup();
    const uint64_t callResult2 = CombatBehaviorTree_CombatBehaviorTarget_operator_cast_Actor(self + 0x8);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(self);
    reinterpret_cast<HelperCallback_31>(value3)(callResult1, callResult2);
    return;
}
}   // namespace ns_CombatBehaviorMemberFunc1_operator_cast_bool_bool_CombatGroup

// @f4 0x14119c820  game/ai/combat/CombatBehaviorExpression.h:144
namespace ns_CombatBehaviorMemberFunc_operator_cast_bool_bool_ActorState {
struct Dispatcher
{
    uint8_t unknown000[0x128];
    uint8_t unknown128;
};

Dispatcher* CombatBehaviorController_GetCurrentAttacker();

struct Object
{
    void (*callback)(void* argument);
};

void CombatBehaviorMemberFunc_operator_cast_bool_bool_ActorState(Object* object)
{
    Dispatcher* dispatcher = CombatBehaviorController_GetCurrentAttacker();
    if (dispatcher != NULL)
        object->callback(&dispatcher->unknown128);
    else
        object->callback(NULL);
}
}   // namespace ns_CombatBehaviorMemberFunc_operator_cast_bool_bool_ActorState

// @f4 0x14119c8b0  game/ai/combat/CombatBehaviorExpression.h:50
namespace ns_CombatBehaviorUnaryExpression_operator_cast_bool_bool_CombatBehaviorMemberFunc1 {
class CallbackInput;
class CallbackOther;

// src: reasoned layout from this function: a two-argument test callback first, a part at +8
struct PairCallbackOwner {
    bool (*test)(CallbackInput* input, CallbackOther* other);   // 00
    uint8_t part[8];                                             // 08
};

CallbackInput* CombatBehaviorController_GetCurrentCombatGroup(PairCallbackOwner* owner);   // the first input
CallbackOther* CombatBehaviorTree_CombatBehaviorTarget_operator_cast_Actor(void* part);                 // the second input

// src: the function's name is not known. Says whether the owner's callback fails for CombatBehaviorController_GetCurrentCombatGroup(owner) and
// CombatBehaviorTree_CombatBehaviorTarget_operator_cast_Actor(owner + 8).
bool CombatBehaviorUnaryExpression_operator_cast_bool_bool_CombatBehaviorMemberFunc1(PairCallbackOwner* owner)
{
    CallbackInput* input = CombatBehaviorController_GetCurrentCombatGroup(owner);
    CallbackOther* other = CombatBehaviorTree_CombatBehaviorTarget_operator_cast_Actor(owner->part);
    return !owner->test(input, other);
}
}   // namespace ns_CombatBehaviorUnaryExpression_operator_cast_bool_bool_CombatBehaviorMemberFunc1

// @f4 0x14119c8f0  game/ai/combat/CombatBehaviorExpression.h:50
namespace ns_CombatBehaviorUnaryExpression_operator_cast_bool_bool_CombatBehaviorContextSearch {
class CombatBehaviorThread;

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatCoverLocation;
class CombatBehaviorContextSearch
{
public:
    CombatCoverLocation* pVtable;   // 0x00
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

typedef CombatBehaviorMemberFunc<CombatBehaviorContextSearch, bool (CombatBehaviorContextSearch::*)()> SearchMemberFunc;

// Negates the search context member function's result.
// src: PC_PDB_2019 0x14119c8f0
template <>
template <>
CombatBehaviorUnaryExpression<SearchMemberFunc, OpNot>::operator bool() const
{
    return !(CombatBehaviorThread::GetCurrentContext<CombatBehaviorContextSearch>()->*kExpression.pFunc)();
}
}   // namespace ns_CombatBehaviorUnaryExpression_operator_cast_bool_bool_CombatBehaviorContextSearch

// @f4 0x14119c950  game/ai/combat/CombatBehaviorExpression.h:70
namespace ns_CombatBehaviorExpression_operator_gt_CombatBehaviorContextSearch {
class CombatBehaviorContextSearch {};
struct OpGreaterThan;

template <class Object, class Member>
class CombatBehaviorMemberFunc {
    Member function;
};

template <class Left, class Right, class Operation>
class CombatBehaviorBinaryExpression {
public:
    CombatBehaviorBinaryExpression(const Left& left, const Right& right) : left(left), right(right) {}

private:
    Left left;
    Right right;
};

template <class Value>
class CombatBehaviorExpression {
public:
    explicit CombatBehaviorExpression(const Value& value) : value(value) {}

    template <class Right>
    CombatBehaviorExpression<CombatBehaviorBinaryExpression<Value, Right, OpGreaterThan> >
    operator>(const Right& arValue1);

private:
    Value value;
};

typedef CombatBehaviorMemberFunc<CombatBehaviorContextSearch,
                                 unsigned (CombatBehaviorContextSearch::*)() const> SearchMember;
typedef CombatBehaviorBinaryExpression<SearchMember, unsigned, OpGreaterThan> SearchComparison;

// src: PC_PDB_2019 0x14119c950
template <>
template <>
CombatBehaviorExpression<SearchComparison>
CombatBehaviorExpression<SearchMember>::operator><unsigned>(const unsigned& arValue1)
{
    return CombatBehaviorExpression<SearchComparison>(SearchComparison(value, arValue1));
}
}   // namespace ns_CombatBehaviorExpression_operator_gt_CombatBehaviorContextSearch

// @f4 0x14119cd50  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorSearchCenter {
struct Elem8 { uint64_t unk00_64; };

struct Iter {
    void* arr;
    uint32_t off;
    Iter(void* a, uint32_t o) : arr(a), off(o) {}
};

struct CombatBehaviorStack {
    uint8_t* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;

    void CombatBehaviorStack_CheckBuffer(uint32_t newSize);
    Iter CombatBehaviorStack_Allocate_CombatBehaviorSearchCenter();
};

// src: reasoned name (reserve 8 bytes, append element, return iterator)
Iter CombatBehaviorStack::CombatBehaviorStack_Allocate_CombatBehaviorSearchCenter() {
    uint32_t newSize = uiSize + 8;
    CombatBehaviorStack_CheckBuffer(newSize);
    uint32_t oldSize = uiSize;
    Iter it(this, oldSize);
    uiSize = newSize;
    Elem8* p = reinterpret_cast<Elem8*>(pBuffer + oldSize);
    if (p) {
        p->unk00_64 = 0;
    }
    return it;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorSearchCenter

// @f4 0x14119cda0  game/ai/combat/CombatBehaviorStack.inl:86
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorSearchCenter_CombatSearchLocation {
struct CombatBehaviorStack;

struct BlockRef {
    CombatBehaviorStack* buffer;
    uint32_t offset;
};

void CombatBehaviorStack_CheckBuffer(CombatBehaviorStack* buffer, uint32_t size);
void CombatBehaviorSearchCenter_ctor_uint(void* slot, uint32_t value);

struct CombatBehaviorStack {
    BlockRef CombatBehaviorStack_Allocate_CombatBehaviorSearchCenter_CombatSearchLocation(const uint32_t* value);

    char* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;
};

// Appends an 8-byte entry built from value and returns a reference to it.
BlockRef CombatBehaviorStack::CombatBehaviorStack_Allocate_CombatBehaviorSearchCenter_CombatSearchLocation(const uint32_t* arData1) {
    uint32_t newUsed = uiSize + 8;
    CombatBehaviorStack_CheckBuffer(this, newUsed);
    BlockRef ref;
    ref.buffer = this;
    ref.offset = uiSize;
    uiSize = newUsed;
    void* slot = pBuffer + ref.offset;
    if (slot) {
        CombatBehaviorSearchCenter_ctor_uint(slot, *arData1);
    }
    return ref;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorSearchCenter_CombatSearchLocation

// @f4 0x14119ce00  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorSearchInvestigateDoor {
struct CombatBehaviorStack;
struct Arg1;
struct Blob2;

struct Arg1;

struct CombatBehaviorStack
{
	Arg1 CombatBehaviorStack_Allocate_CombatBehaviorSearchInvestigateDoor();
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

inline void* operator new(unsigned __int64, void* apWhere) { return apWhere; }
inline void operator delete(void*, void*) {}

struct Inner_Blob2
{
	Inner_Blob2() { u0 = 0; }
	unsigned __int64 u0;
};

struct Blob2
{
	Blob2() { u8 = 0; uc = 0xff7fffff; u10 = 0xff7fffff; }
	Inner_Blob2 kInner;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
};

Arg1 CombatBehaviorStack::CombatBehaviorStack_Allocate_CombatBehaviorSearchInvestigateDoor()
{
	unsigned int v0 = this->uiSize + 0x18;
	CombatBehaviorStack_CheckBuffer(this, v0);
	unsigned int v1 = this->uiSize;
	Arg1 kResult(this, v1);
	this->uiSize = (unsigned int)v0;
	Blob2* v2 = (Blob2*)(this->pBuffer + (unsigned __int64)v1);
	if (v2)
		new (v2) Blob2;
	return kResult;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorSearchInvestigateDoor

// @f4 0x14119ce60  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorSearchInvestigateFromCover {
// src: reasoned name (appends a value to the value array and returns a cursor).

extern "C" void CombatBehaviorStack_CheckBuffer(void* array, uint32_t capacity);
extern "C" void CombatBehaviorIdle_ctor(void* value, float range);
extern "C" float real_3e800000;

struct ValueRef
{
    void* m_pArray;  // 0x00
    int32_t m_index; // 0x08
    int32_t m_pad0c;
};

struct ValueArray
{
    uint8_t* m_pData;   // 0x00
    uint32_t m_capacity; // 0x08
    uint32_t m_count;    // 0x0c
};

struct Value
{
    float m_min;   // 0x00
    float m_max;   // 0x04
    void* m_pNext; // 0x08
};

ValueRef* CombatBehaviorStack_Allocate_CombatBehaviorSearchInvestigateFromCover(ValueArray* self, ValueRef* result)
{
    uint32_t capacity = self->m_count + 0x10;
    CombatBehaviorStack_CheckBuffer(self, capacity);
    uint32_t index = self->m_count;
    self->m_count = capacity;
    result->m_pArray = self;
    result->m_index = index;

    Value* value = (Value*)(self->m_pData + index);
    if (value)
    {
        CombatBehaviorIdle_ctor(value, real_3e800000);
        value->m_pNext = 0;
    }
    return result;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorSearchInvestigateFromCover

// @f4 0x14119cec0  game/ai/combat/CombatBehaviorStack.inl:86
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorSearchInvestigateFromCover_SettingT {
struct Pool
{
    uint8_t* data;
    uint32_t unk08;
    uint32_t used;
};

struct Result
{
    Pool* pool;
    uint32_t offset;
};

struct Allocator
{
    void* unk00;
    void* context;
};

void CombatBehaviorStack_CheckBuffer(Pool* pool, uint32_t newUsed);
void CombatBehaviorIdle_ctor(void* entry, float value);

Result* CombatBehaviorStack_Allocate_CombatBehaviorSearchInvestigateFromCover_CombatBehaviorFunc1(Pool* pool, Result* result, Allocator* arData1)
{
    uint32_t oldUsed = pool->used;
    uint32_t newUsed = oldUsed + 0x10;

    CombatBehaviorStack_CheckBuffer(pool, newUsed);

    uint32_t offset = pool->used;
    pool->used = newUsed;

    result->pool = pool;
    result->offset = offset;

    uint8_t* entry = pool->data + offset;
    if (entry != 0)
    {
        float value = ((float (*)(void*))arData1->unk00)(arData1->context);
        CombatBehaviorIdle_ctor(entry, value);
        *(uint64_t*)(entry + 8) = 0;
    }

    return result;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorSearchInvestigateFromCover_SettingT

// @f4 0x14119cf30  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorSearchLocation {
// Appends a 0x90-byte record to the byte buffer: makes room (CombatBehaviorStack_CheckBuffer), returns a reference (buffer, offset)
// to the new record and default-constructs it in place (CombatBehaviorSearchLocation_ctor, skipped for a null address like a placement
// new). Real names unknown.

struct Record
{
    void CombatBehaviorSearchLocation_ctor();   // constructor

    char data[0x90];
};

struct ByteBuffer;

struct RecordRef
{
    ByteBuffer* buffer;   // 00
    uint32_t offset;               // 08
};

struct ByteBuffer
{
    RecordRef Append();
    void CombatBehaviorStack_CheckBuffer(uint32_t size);   // reserves `size` bytes

    char* data;         // 00
    uint32_t unk08;     // 08
    uint32_t size;      // 0c
};

RecordRef ByteBuffer::Append()
{
    uint32_t newSize = size + sizeof(Record);
    CombatBehaviorStack_CheckBuffer(newSize);
    RecordRef ref;
    ref.buffer = this;
    ref.offset = size;
    size = newSize;
    Record* record = (Record*)(data + ref.offset);
    if (record)
        record->CombatBehaviorSearchLocation_ctor();
    return ref;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorSearchLocation

// @f4 0x14119cf80  game/ai/combat/CombatBehaviorStack.inl:86
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorSearchLocation_CombatSearchLocation {
// Appends a 0x90-byte record to the byte buffer: makes room (CombatBehaviorStack_CheckBuffer), returns a reference (buffer, offset)
// to the new record and constructs it in place from `value` (CombatBehaviorSearchLocation_ctor_uint, skipped for a null address like a
// placement new). Real names unknown.

struct Record
{
    void CombatBehaviorSearchLocation_ctor_uint(uint32_t value);   // constructor

    char data[0x90];
};

struct ByteBuffer;

struct RecordRef
{
    ByteBuffer* buffer;   // 00
    uint32_t offset;               // 08
};

struct ByteBuffer
{
    RecordRef Append(const uint32_t& value);
    void CombatBehaviorStack_CheckBuffer(uint32_t size);   // reserves `size` bytes

    char* data;         // 00
    uint32_t unk08;     // 08
    uint32_t size;      // 0c
};

RecordRef ByteBuffer::Append(const uint32_t& arData1)
{
    uint32_t newSize = size + sizeof(Record);
    CombatBehaviorStack_CheckBuffer(newSize);
    RecordRef ref;
    ref.buffer = this;
    ref.offset = size;
    size = newSize;
    Record* record = (Record*)(data + ref.offset);
    if (record)
        record->CombatBehaviorSearchLocation_ctor_uint(arData1);
    return ref;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorSearchLocation_CombatSearchLocation

// @f4 0x14119cff0  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorSearchTakeCover {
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
    T* GetObject() { return (stack.buffer + objectOffset); }

    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    uint32_t objectOffset;  // src: reasoned (where the running node's object starts)
};

// The behavior thread this game thread is running.  src: reasoned (thread-local)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// A behavior that takes cover while searching.  src: RTTI (name); layout src: reasoned
class CombatPath;
class CombatCoverSearch;
class CombatCoverSearchResult;
class CombatCoverLocation;
class CombatAimController;
class CombatBehaviorSearchTakeCover {
public:
    CombatBehaviorSearchTakeCover() : first(0), second(0), third(0), fourth(0), fifth(0), startTime(-FLT_MAX), endTime(-FLT_MAX) {}

    // Starts the behavior.  src: reasoned
    void Enter()
    {

    }

    CombatPath* first;
    CombatCoverSearch* second;
    CombatCoverSearchResult* third;
    CombatCoverLocation* fourth;
    CombatAimController* fifth;
    float startTime;
    float endTime;
};

// Makes room for a CombatBehaviorSearchTakeCover on top of the stack (rounded up to 4 bytes), constructs it there and returns where it is.
// src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorSearchTakeCover>()
{
    uint32_t newSize = size + ((sizeof(CombatBehaviorSearchTakeCover) + 3) & ~3u);
    CombatBehaviorStack_CheckBuffer(newSize);
    ObjectPtr object = { this, size };
    size = newSize;
    new (buffer + object.offset) CombatBehaviorSearchTakeCover;
    return object;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorSearchTakeCover

// @f4 0x14119d060  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorSearchWander {
struct Elem8 { uint64_t unk00_64; };

struct Iter {
    void* arr;
    uint32_t off;
    Iter(void* a, uint32_t o) : arr(a), off(o) {}
};

struct CombatBehaviorStack {
    uint8_t* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;

    void CombatBehaviorStack_CheckBuffer(uint32_t newSize);
    Iter CombatBehaviorStack_Allocate_CombatBehaviorSearchWander();
};

// src: reasoned name (reserve 8 bytes, append element, return iterator)
Iter CombatBehaviorStack::CombatBehaviorStack_Allocate_CombatBehaviorSearchWander() {
    uint32_t newSize = uiSize + 8;
    CombatBehaviorStack_CheckBuffer(newSize);
    uint32_t oldSize = uiSize;
    Iter it(this, oldSize);
    uiSize = newSize;
    Elem8* p = reinterpret_cast<Elem8*>(pBuffer + oldSize);
    if (p) {
        p->unk00_64 = 0;
    }
    return it;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorSearchWander

// @f4 0x14119d0b0  game/ai/combat/CombatBehaviorStack.inl:86
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorSearchWander_CombatSearchLocation {
extern "C" {
void CombatBehaviorStack_CheckBuffer(void* obj, uint32_t newSize);
void CombatBehaviorSearchWander_ctor_uint(void* dest, uint32_t value);
}

struct TargetArray {
    void* data;
    uint32_t capacity;
    uint32_t size;
};

struct AppendHandle {
    void* array;
    uint32_t startIndex;
};

AppendHandle* CombatBehaviorStack_Allocate_CombatBehaviorSearchWander_CombatSearchLocation(TargetArray* __restrict self, AppendHandle* out, uint32_t* arData1) {
    uint32_t newSize = self->size + 8;
    CombatBehaviorStack_CheckBuffer(self, newSize);
    uint32_t oldSize = self->size;
    out->array = self;
    out->startIndex = oldSize;
    self->size = newSize;
    uint8_t* dest = reinterpret_cast<uint8_t*>(self->data) + oldSize;
    if (dest)
        CombatBehaviorSearchWander_ctor_uint(dest, *arData1);
    return out;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorSearchWander_CombatSearchLocation

// @f4 0x14119d110  game/ai/combat/CombatBehaviorExpression.h:25
namespace ns_OpGreaterThan_Apply_CombatBehaviorContextSearch {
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
template<class Context> inline Context* CurrentBehaviorContext() {
    CombatBehaviorThread::ObjectPtr c = CombatBehaviorThread::Current()->ContextPtr;
    return reinterpret_cast<Context*>(c.pThread->Stack.pBuffer + c.pThread->StackFrameArray.data()[c.uiStackIndex].offset);
}
struct OpGreaterThan {
    template<class T, class E, class V> static bool Apply(const E& arValue1, const V& arValue2);
};
// src: PC_PDB_2019 0x14119d110
template<>
bool OpGreaterThan::Apply<bool, CombatBehaviorMemberFunc<CombatBehaviorContextSearch, unsigned int (CombatBehaviorContextSearch::*)() const>, unsigned int >(const CombatBehaviorMemberFunc<CombatBehaviorContextSearch, unsigned int (CombatBehaviorContextSearch::*)() const>& arValue1, const unsigned int& arValue2) {
    return (CurrentBehaviorContext<CombatBehaviorContextSearch>()->*arValue1.Function)() > arValue2;
}
}   // namespace ns_OpGreaterThan_Apply_CombatBehaviorContextSearch

// @f4 0x14119d190  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_68147b7c {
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
  char request[0x40];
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
void BSTArray_ConditionalRemove_lambda_68147b7c(HandleList &list, const ProximityVisitor &aFunctor,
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
}   // namespace ns_BSTArray_ConditionalRemove_lambda_68147b7c

// @f4 0x14119d3a0  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_e79d1101 {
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
void BSTArray_ConditionalRemove_lambda_e79d1101(HandleList &list, const ProximityVisitor<0x78> &aFunctor,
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
}   // namespace ns_BSTArray_ConditionalRemove_lambda_e79d1101

// @f4 0x14119dbb0  game/ai/combat/CombatPathUtilities.inl:69
namespace ns_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyInvestigateLocation {
// Factory: picks one of four object kinds from a type test and two flag bits,
// allocates it on the default heap, constructs it and runs its setup virtual.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct CombatPath;

struct Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyInvestigateLocation
{
	uint64_t bits;
};

struct MadeVtbl_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyInvestigateLocation
{
	void* slots[21];
	void (*Setup)(CombatPath* self, Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyInvestigateLocation flags); // 0xA8
};

struct CombatPath
{
	MadeVtbl_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyInvestigateLocation* vtbl;
};




bool CombatPathUtilities_CheckUseCoveredPath(Actor* source, Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyInvestigateLocation flags);
bool CombatPathUtilities_CheckUseSharedPath(Actor* source, Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyInvestigateLocation flags);
bool TESObjectREFR_IsCellAttached(Actor* source);
struct CombatPathGeneric;
CombatPathGeneric* CombatPath_InvestigateLocation_ctor(CombatPathGeneric* memory, void* source, void* target, const CombatPathDestinationLocation* destination, void* flags);
CombatPath* CombatPathT_ctor_CombatBehaviorSearch_9(void* memory, Actor* source, void* target, void* extra, Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyInvestigateLocation flags);
CombatPath* CombatPathT_ctor_CombatBehaviorSearch_5(void* memory, Actor* source, void* target, void* extra, Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyInvestigateLocation flags);
CombatPath* CombatPathT_ctor_CombatBehaviorSearch_15(void* memory, Actor* source, void* target, void* extra, Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyInvestigateLocation flags);

static void* HeapAllocate(unsigned int size)
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

CombatPath* CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyInvestigateLocation(Actor* apActor, void* arRequest, void* arDestination, Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyInvestigateLocation aParameters)
{
	CombatPath* made;
	if (CombatPathUtilities_CheckUseCoveredPath(apActor, aParameters))
	{
		if (CombatPathUtilities_CheckUseSharedPath(apActor, aParameters))
		{
			void* memory = HeapAllocate(0x150);
			made = memory ? (CombatPath*)CombatPath_InvestigateLocation_ctor((CombatPathGeneric*)memory, apActor, arRequest, (const CombatPathDestinationLocation*)arDestination, (void*)aParameters.bits) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0xF8);
			made = memory ? CombatPathT_ctor_CombatBehaviorSearch_9(memory, apActor, arRequest, arDestination, aParameters) : 0;
		}
	}
	else
	{
		if (CombatPathUtilities_CheckUseSharedPath(apActor, aParameters))
		{
			void* memory = HeapAllocate(0x118);
			made = memory ? CombatPathT_ctor_CombatBehaviorSearch_5(memory, apActor, arRequest, arDestination, aParameters) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0xC0);
			made = memory ? CombatPathT_ctor_CombatBehaviorSearch_15(memory, apActor, arRequest, arDestination, aParameters) : 0;
		}
	}
	made->vtbl->Setup(made, aParameters);
	return made;
}
}   // namespace ns_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyInvestigateLocation

// @f4 0x14119dd90  game/ai/combat/CombatPathUtilities.inl:69
namespace ns_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicySearch {
// Factory: picks one of four object kinds from a type test and two flag bits,
// allocates it on the default heap, constructs it and runs its setup virtual.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct CombatPath;

struct Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicySearch
{
	uint64_t bits;
};

struct MadeVtbl_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicySearch
{
	void* slots[21];
	void (*Setup)(CombatPath* self, Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicySearch flags); // 0xA8
};

struct CombatPath
{
	MadeVtbl_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicySearch* vtbl;
};




bool CombatPathUtilities_CheckUseCoveredPath(Actor* source, Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicySearch flags);
bool CombatPathUtilities_CheckUseSharedPath(Actor* source, Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicySearch flags);
bool TESObjectREFR_IsCellAttached(Actor* source);
CombatPath* CombatPathT_ctor_CombatBehaviorSearch(void* memory, Actor* source, void* target, void* extra, Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicySearch flags);
CombatPath* CombatPathT_ctor_CombatBehaviorSearch_11(void* memory, Actor* source, void* target, void* extra, Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicySearch flags);
CombatPath* CombatPathT_ctor_CombatBehaviorSearch_7(void* memory, Actor* source, void* target, void* extra, Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicySearch flags);
CombatPath* CombatPathT_ctor_CombatBehaviorSearch_17(void* memory, Actor* source, void* target, void* extra, Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicySearch flags);

static void* HeapAllocate(unsigned int size)
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

CombatPath* CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicySearch(Actor* apActor, void* arRequest, void* arDestination, Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicySearch aParameters)
{
	CombatPath* made;
	if (CombatPathUtilities_CheckUseCoveredPath(apActor, aParameters))
	{
		if (CombatPathUtilities_CheckUseSharedPath(apActor, aParameters))
		{
			void* memory = HeapAllocate(0x140);
			made = memory ? CombatPathT_ctor_CombatBehaviorSearch(memory, apActor, arRequest, arDestination, aParameters) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0xE8);
			made = memory ? CombatPathT_ctor_CombatBehaviorSearch_11(memory, apActor, arRequest, arDestination, aParameters) : 0;
		}
	}
	else
	{
		if (CombatPathUtilities_CheckUseSharedPath(apActor, aParameters))
		{
			void* memory = HeapAllocate(0x108);
			made = memory ? CombatPathT_ctor_CombatBehaviorSearch_7(memory, apActor, arRequest, arDestination, aParameters) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0xB0);
			made = memory ? CombatPathT_ctor_CombatBehaviorSearch_17(memory, apActor, arRequest, arDestination, aParameters) : 0;
		}
	}
	made->vtbl->Setup(made, aParameters);
	return made;
}
}   // namespace ns_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicySearch

// @f4 0x14119df70  game/ai/combat/CombatPathUtilities.inl:69
namespace ns_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicySearchWander {
// Factory for the search-wander combat paths: picks one of four path kinds from two
// type tests, allocates it on the default
// heap, constructs it and runs its setup virtual.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
// CombatPathT<..., CombatPathRequestGeneric<SearchWander, Standard>, CombatPathDestinationNone> vtables
extern char CombatPathT_vftable_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander; // CombatPath
extern char CombatPathT_vftable_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander; // CombatCoveredPath
extern char CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander; // CombatSharedPathT<CombatPath>
extern char CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander; // CombatSharedPathT<CombatCoveredPath>

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicySearchWander
{
	uint64_t bits;
};

struct CombatPath;

struct MadeVtbl_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicySearchWander
{
	void* slots[21];
	void (*Setup)(CombatPath* self, Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicySearchWander flags); // 0xA8
};

struct CombatPath
{
	MadeVtbl_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicySearchWander* vtbl;
};




template <unsigned int DestOffset>
struct Path_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicySearchWander
{
	void* vtbl;
	uint8_t pad08[DestOffset - 8];
	uint8_t request[0x10];
};

bool CombatPathUtilities_CheckUseCoveredPath(Actor* source, Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicySearchWander flags);
bool CombatPathUtilities_CheckUseSharedPath(Actor* source, Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicySearchWander flags);
void CombatSharedPathT_CombatCoveredPath_ctor_Actor(void* memory, Actor* source, Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicySearchWander flags);
void CombatCoveredPath_ctor_Actor(void* memory, Actor* source, Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicySearchWander flags);
void CombatSharedPathT_CombatPath_ctor_Actor(void* memory, Actor* source, Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicySearchWander flags);
void CombatPath_ctor(void* memory, Actor* source, Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicySearchWander flags);
void CombatPathRequestGeneric_ctor_CombatBehaviorSearch_6(void* request, const void* source);

static void* HeapAllocate(unsigned int size)
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

template <unsigned int DestOffset>
static CombatPath* FinishPath(Path_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicySearchWander<DestOffset>* path, const void* target, void* vtbl)
{
	CombatPathRequestGeneric_ctor_CombatBehaviorSearch_6(&path->request, target);
	path->vtbl = vtbl;
	return (CombatPath*)path;
}

CombatPath* CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicySearchWander(Actor* apActor, const void* arRequest, void* arDestination, Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicySearchWander aParameters)
{
	CombatPath* made;
	if (CombatPathUtilities_CheckUseCoveredPath(apActor, aParameters))
	{
		if (CombatPathUtilities_CheckUseSharedPath(apActor, aParameters))
		{
			Path_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicySearchWander<0xD0>* path = (Path_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicySearchWander<0xD0>*)HeapAllocate(0x120);
			if (path)
			{
				CombatSharedPathT_CombatCoveredPath_ctor_Actor(path, apActor, aParameters);
				made = FinishPath(path, arRequest, &CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander);
			}
			else
				made = 0;
		}
		else
		{
			Path_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicySearchWander<0x78>* path = (Path_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicySearchWander<0x78>*)HeapAllocate(0xC8);
			if (path)
			{
				CombatCoveredPath_ctor_Actor(path, apActor, aParameters);
				made = FinishPath(path, arRequest, &CombatPathT_vftable_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander);
			}
			else
				made = 0;
		}
	}
	else
	{
		if (CombatPathUtilities_CheckUseSharedPath(apActor, aParameters))
		{
			Path_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicySearchWander<0x98>* path = (Path_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicySearchWander<0x98>*)HeapAllocate(0xE8);
			if (path)
			{
				CombatSharedPathT_CombatPath_ctor_Actor(path, apActor, aParameters);
				made = FinishPath(path, arRequest, &CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander);
			}
			else
				made = 0;
		}
		else
		{
			Path_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicySearchWander<0x40>* path = (Path_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicySearchWander<0x40>*)HeapAllocate(0x90);
			if (path)
			{
				CombatPath_ctor(path, apActor, aParameters);
				made = FinishPath(path, arRequest, &CombatPathT_vftable_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander);
			}
			else
				made = 0;
		}
	}
	made->vtbl->Setup(made, aParameters);
	return made;
}
}   // namespace ns_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicySearchWander

// @f4 0x14119e180  game/ai/combat/CombatBehaviorTree.inl:178
namespace ns_CombatBehaviorTree_CreateConditionalNode_CombatBehaviorContextSearch {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// The condition a node tests: a function and its target.  src: reasoned name
struct NodeExpression {
    void* function;
    void* target;
};

// The behaviour tree's node base.  src: reasoned name
struct NodeBase {
    void** vtable;
    char unknown008[0x20];
};

void CombatBehaviorTreeNode_ctor(NodeBase* node) throw();

// The conditional node's vtable.  src: RTTI CombatBehaviorTreeConditionalNode
extern void* CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorContextSearch[];

// A node that runs when its expression holds (or fails, when negated).  src: RTTI CombatBehaviorTreeConditionalNode
struct ConditionalNode : NodeBase {
    ConditionalNode(const NodeExpression& condition, bool negated)
    {
        CombatBehaviorTreeNode_ctor(this);
        vtable = CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorContextSearch;
        expression = condition;
        negate = negated;
    }

    NodeExpression expression;
    bool negate;
};

// Creates a conditional node for the expression.
ConditionalNode* CombatBehaviorTree_CreateConditionalNode_CombatBehaviorContextSearch(const NodeExpression* arCondition, bool abFail)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(ConditionalNode), 0, false);
    return memory ? new (memory) ConditionalNode(*arCondition, abFail) : nullptr;
}
}   // namespace ns_CombatBehaviorTree_CreateConditionalNode_CombatBehaviorContextSearch

// @f4 0x14119e220  game/ai/combat/CombatBehaviorTree.inl:178
namespace ns_CombatBehaviorTree_CreateConditionalNode_Actor_ActorState {
// Heap that node allocations come from, and its initialisation flag.
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern char CombatBehaviorTreeConditionalNode_vftable_Actor_ActorState;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint32_t size, uint32_t alignment, bool clear);
void CombatBehaviorTreeNode_ctor(void* node);

// Node with a vtable, a 64-bit value and a flag byte, 0x38 bytes.
struct TreeNode {
    void* vtable;
    void* RefCount;
    void* pNative;
    void* pRenderer;
    void* pParent;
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
TreeNode* CombatBehaviorTree_CreateConditionalNode_Actor_ActorState(const uint64_t* arCondition, bool abFail)
{
    TreeNode* node = static_cast<TreeNode*>(AllocateFromHeap(0x38));
    if (node != 0) {
        CombatBehaviorTreeNode_ctor(node);
        node->vtable = &CombatBehaviorTreeConditionalNode_vftable_Actor_ActorState;
        node->value = *arCondition;
        node->flag = abFail;
        return node;
    }
    return 0;
}
}   // namespace ns_CombatBehaviorTree_CreateConditionalNode_Actor_ActorState

// @f4 0x14119e2b0  game/ai/combat/CombatBehaviorTree.inl:178
namespace ns_CombatBehaviorTree_CreateConditionalNode_CombatGroup {
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern "C" void MemoryManager_UpdateInitState(void* once, void* state);

// The base initialiser of a behaviour node.  src: reasoned name
extern "C" void CombatBehaviorTreeNode_ctor(void* node);

// The node's vtable.  src: symbol (?$CombatBehaviorTreeConditionalNode...@@6B@)
extern "C" char CombatBehaviorTreeConditionalNode_vftable_CombatGroup[];

// The target expression the node wraps: two pointers copied into the node.
struct CombatTarget {
    void* m_pFirst;   // +0x00
    void* m_pSecond;  // +0x08
};

// A negation node around one target expression.  src: RTTI
struct ConditionalNode {
    void* m_pVtable;          // +0x00
    unsigned char unknown08[0x20]; // +0x08
    void* m_pFirst;           // +0x28
    void* m_pSecond;          // +0x30
    unsigned char m_bNegate;  // +0x38
    unsigned char unknown39[7]; // +0x39
};

// Allocates and initialises a negation node for the target, or returns NULL.
// src: reasoned name
ConditionalNode* CombatBehaviorTree_CreateConditionalNode_CombatGroup(CombatTarget* arCondition, bool abFail)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ConditionalNode* node = (ConditionalNode*)MemoryManager_Instance_cbuffer.Allocate(0x40, 0, false);
    if (node) {
        CombatBehaviorTreeNode_ctor(node);
        node->m_pVtable = CombatBehaviorTreeConditionalNode_vftable_CombatGroup;
        node->m_pFirst = arCondition->m_pFirst;
        node->m_pSecond = arCondition->m_pSecond;
        node->m_bNegate = abFail;
        return node;
    }
    return 0;
}
}   // namespace ns_CombatBehaviorTree_CreateConditionalNode_CombatGroup

// @f4 0x14119e350  game/ai/combat/CombatBehaviorTree.inl:186
namespace ns_CombatBehaviorTree_CreateContext_CombatBehaviorContextSearch {
extern int  MemoryManager_Instance_uiinitFence;  // memory manager init state (2 = ready)
extern char MemoryManager_Instance_cbuffer;  // the global memory manager
void  MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

inline void* MemoryManagerAllocate(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

class CombatBehaviorTreeCreateContextNodeBase;
void CombatBehaviorTreeNode_ctor(CombatBehaviorTreeCreateContextNodeBase* node) throw();

// src: RTTI
class __declspec(novtable) CombatBehaviorTreeCreateContextNodeBase
{
public:
    CombatBehaviorTreeCreateContextNodeBase() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeCreateContextNodeBase();

    char pad08[0x20];
};

// src: RTTI
class CombatBehaviorContextSearch;

// src: RTTI
template <class Context>
class CombatBehaviorTreeCreateContextNode : public CombatBehaviorTreeCreateContextNodeBase
{
public:
    virtual ~CombatBehaviorTreeCreateContextNode();
};

// Factory for the search-context node of the combat behaviour tree.
// src: reasoned name (allocates and constructs CombatBehaviorTreeCreateContextNode<CombatBehaviorContextSearch>)
CombatBehaviorTreeCreateContextNode<CombatBehaviorContextSearch>* CreateCombatBehaviorContextSearchNode()
{
    void* memory = MemoryManagerAllocate(sizeof(CombatBehaviorTreeCreateContextNode<CombatBehaviorContextSearch>));
    if (memory)
        return new (memory) CombatBehaviorTreeCreateContextNode<CombatBehaviorContextSearch>();
    return 0;
}
}   // namespace ns_CombatBehaviorTree_CreateContext_CombatBehaviorContextSearch

// @f4 0x14119e3f0  game/ai/combat/CombatBehaviorTree.inl:235
struct Pair {
    void* first;
    uint64_t second;
};

// CombatBehaviorTree_CreateExpression_CombatGroup: returns a pair holding the given pointer, copied from a local.  src: reasoned name (placeholder kept)
Pair* CombatBehaviorTree_CreateExpression_CombatGroup(Pair* result, void* first)
{
    Pair local;
    local.first = first;
    *result = local;
    return result;
}

// @f4 0x14119e410  game/ai/combat/CombatPathUtilities.inl:19
namespace ns_CombatPathUtilities_CreateGenericPath_CombatPathingGoalPolicyInvestigateLocation {
class CombatCoverSearch
{
public:
    virtual void Dummy0();
    virtual void Destroy();
    volatile long refCount;
};

class CombatPathingRequest
{
public:
    virtual void* Delete(uint32_t flags);
    volatile long refCount;
};

class CombatNavmeshSearch;
struct CombatPathingGoalPolicyInvestigateLocation
{
    CombatNavmeshSearch* p0;                       // 0x00
    CombatCoverSearch* spCoverSearch;         // 0x08
    uint64_t p10;
    uint64_t p18;
    uint16_t w20;                   // 0x20
    char pad22[6];
    float f28, f2c, f30;            // 0x28
    float pad34;
    float fLOSDistance;                      // 0x38
};


struct Copy
{
    CombatPathingRequest* owned;         // 0x00
    void* p0;
    CombatCoverSearch* ref;
    uint64_t p10;
    uint64_t p18;
    uint16_t w20;
    char pad22[6];
    float f28, f2c;
    float f30;
    float pad34;
    float f38;
    float pad3c;
    CombatPathingSearchPolicyStandard t;
};

void* CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyInvestigateLocation(void* self, Copy* copy, uint64_t a, uint64_t b);

void* CombatPathUtilities_CreateGenericPath_CombatPathingGoalPolicyInvestigateLocation(void* apActor, CombatPathingGoalPolicyInvestigateLocation* arGoalPolicy, CombatPathingSearchPolicyStandard* arSearchPolicy, uint64_t arDestination, uint64_t aParameters)
{
    Copy c;
    c.owned = 0;
    c.p0 = arGoalPolicy->p0;
    CombatCoverSearch* r = arGoalPolicy->spCoverSearch;
    if (r)
        _InterlockedIncrement(&r->refCount);
    c.ref = r;
    c.p10 = arGoalPolicy->p10;
    c.p18 = arGoalPolicy->p18;
    c.w20 = arGoalPolicy->w20;
    c.f28 = arGoalPolicy->f28;
    c.f2c = arGoalPolicy->f2c;
    c.f30 = arGoalPolicy->f30;
    c.f38 = arGoalPolicy->fLOSDistance;
    c.t = *arSearchPolicy;
    void* result = CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyInvestigateLocation(apActor, &c, arDestination, aParameters);
    if (c.ref && _InterlockedDecrement(&c.ref->refCount) == 0)
        c.ref->Destroy();
    if (c.owned && _InterlockedDecrement(&c.owned->refCount) == 0)
        c.owned->Delete(1);
    return result;
}
}   // namespace ns_CombatPathUtilities_CreateGenericPath_CombatPathingGoalPolicyInvestigateLocation

// @f4 0x14119e5c0  game/ai/combat/CombatPathUtilities.h:59
namespace ns_CombatPathUtilities_CreateGenericPath_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyStandard {
struct Flags {
    int64_t val;
};



struct RefObj2 {
    virtual void V0();
    virtual void ReleaseThis();
    long refCount;
};

struct SmartPtr2 {
    RefObj2* ptr;
    SmartPtr2(const SmartPtr2& o) {
        RefObj2* p = o.ptr;
        if (p) {
            _InterlockedIncrement(&p->refCount);
        }
        ptr = p;
    }
    ~SmartPtr2() {
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0) {
            ptr->ReleaseThis();
        }
    }
};

struct SearchStdFlags {
    uint32_t f0;
    uint8_t f4;
    SearchStdFlags() : f0(0x10000), f4(0) {}
};

struct CombatPathingSearchPolicyStandard {
    uint64_t u00;
    uint64_t u08;
    SearchStdFlags flags;
    CombatPathingSearchPolicyStandard() : u00(0), u08(0), flags() {}
    CombatPathingSearchPolicyStandard(const CombatPathingSearchPolicyStandard& o) : u00(o.u00), u08(o.u08), flags(o.flags) {}
};

struct DestNone {
    DestNone() {}
};

struct CombatPathingGoalPolicySearch;
extern "C" void CombatPathingGoalPolicySearch_ctor(CombatPathingGoalPolicySearch* dst, const CombatPathingGoalPolicySearch& src);
extern "C" void CombatPathingGoalPolicySearch_dtor(CombatPathingGoalPolicySearch* self);
struct CombatPathingGoalPolicySearch {
    uint64_t data[10];
    CombatPathingGoalPolicySearch(const CombatPathingGoalPolicySearch& o) { CombatPathingGoalPolicySearch_ctor(this, o); }
    ~CombatPathingGoalPolicySearch() { CombatPathingGoalPolicySearch_dtor(this); }
};
struct Req {
    SmartPtr sp;
    CombatPathingGoalPolicySearch goal;
    CombatPathingSearchPolicyStandard search;
    Req(const CombatPathingGoalPolicySearch& g, const CombatPathingSearchPolicyStandard& s) : sp(), goal(g), search(s) {}
};
extern "C" void* CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicySearch(void* actor, const Req& req, const DestNone& dest, Flags flags);
// src: PC_PDB_2019 0x14119e5c0
void* CombatPathUtilities_CreateGenericPath_CombatPathingGoalPolicySearch(void* apActor, const CombatPathingGoalPolicySearch& arGoalPolicy, const CombatPathingSearchPolicyStandard& arSearchPolicy, Flags aParameters) {
    Req req(arGoalPolicy, arSearchPolicy);
    return CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicySearch(apActor, req, DestNone(), aParameters);
}
}   // namespace ns_CombatPathUtilities_CreateGenericPath_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyStandard

// @f4 0x14119e670  game/ai/combat/CombatPathUtilities.inl:19
namespace ns_CombatPathUtilities_CreateGenericPath_CombatPathingGoalPolicySearch_CombatPathDestinationNone {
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
void CombatPathingGoalPolicySearch_ctor(Request* request) throw();
void CombatPathingGoalPolicySearch_dtor(Request* request) throw();

// A request object built around the caller's triple.  src: reasoned name
struct Request {
    char unknown00[0x50];
    CombatPathingSearchPolicyStandard triple;

    Request(const CombatPathingSearchPolicyStandard& t) { CombatPathingGoalPolicySearch_ctor(this); triple.pSearch = t.pSearch; triple.pRequest = t.pRequest; triple.c = t.c; }
    ~Request() { CombatPathingGoalPolicySearch_dtor(this); }
};

// The result pointer and the request it is filled from.  src: reasoned name
struct PendingCall {
    RefPtr result;
    Request request;
    PendingCall(const CombatPathingSearchPolicyStandard& t) : request(t) {}
};

// src: reasoned name
struct Actor;
void* CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicySearch(Actor* owner, RefPtr* out, void* arg, void* extra) throw();

// src: reasoned name
struct Actor {
    void* CombatPathUtilities_CreateGenericPath_CombatPathingGoalPolicySearch_CombatPathDestinationNone(void* unused, const CombatPathingSearchPolicyStandard* triple, void* arg, void* extra);
};

// Runs the request with a fresh result pointer.
void* Actor::CombatPathUtilities_CreateGenericPath_CombatPathingGoalPolicySearch_CombatPathDestinationNone(void* arGoalPolicy, const CombatPathingSearchPolicyStandard* arSearchPolicy, void* arDestination, void* aParameters)
{
    PendingCall call(*arSearchPolicy);
    return CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicySearch(this, &call.result, arDestination, aParameters);
}
}   // namespace ns_CombatPathUtilities_CreateGenericPath_CombatPathingGoalPolicySearch_CombatPathDestinationNone

// @f4 0x14119e720  game/ai/combat/CombatPathUtilities.h:56
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_CombatPathUtilities_CreateGenericPath_CombatBehaviorSearch {
#define NIPOINT3COPY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x14119e720 (function name, parameter names)
// src: PDB 1.10.155 (class, member, method and parameter names, bases, layouts and template arguments of the stand-in types; template parameter names are ours)

class CombatPath;
class CombatPathingRequest;

// src: PDB 1.10.155 (the size, 0x4, the member, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    unsigned int DecRef() { return _InterlockedDecrement(&uiRefCount); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (the class template, Acquire and Release with their parameter)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) apPtr->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && apPtr->DecRef() == 0) delete apPtr;
    }
};

// src: reasoned (slot 0 of the pointee: its scalar deleting destructor)
struct VDeletable { virtual void* ScalarDelete(unsigned int auiFlags); };

// src: PDB 1.10.155 (the class template, the member, the constructors and the destructor)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr) { RefCountPolicy<T>::Acquire(pPtr); }
    ~BSTSmartPointer() { T* p = pPtr; if (p && p->DecRef() == 0) reinterpret_cast<VDeletable*>(pPtr)->ScalarDelete(1); }

    T* pPtr;
};

class BSPathingLOSGridMap;
class BSPathingLOSMap;

// src: PDB 1.10.155 (the virtual destructor, the member at its offset, IncRef and DecRef; the size, 0x88)
class BSPathingLOSGridMap
{
public:
    virtual ~BSPathingLOSGridMap();

    void IncRef() { _InterlockedIncrement(&iRefCount); }
    unsigned int DecRef() { return _InterlockedDecrement(&iRefCount); }

    uint8_t unknown008[0x78];
    unsigned int iRefCount;
    uint8_t unknown084[0x4];
};

// src: PDB 1.10.155 (the member at its offset, IncRef and DecRef; the size, 0x78)
class BSPathingLOSMap
{
public:
    BSPathingLOSMap(NiPoint3 aCenter, float afRadius);
    ~BSPathingLOSMap();

    void IncRef() { _InterlockedIncrement(&iRefCount); }
    unsigned int DecRef() { return _InterlockedDecrement(&iRefCount); }

    uint8_t unknown000[0x70];
    unsigned int iRefCount;
    uint8_t unknown074[0x4];
};


// src: PDB 1.10.155 (base, members, the destructor; the size, 0x30)
class CombatPathingGoalPolicySearchWander : public CombatPathingGoalPolicy
{
public:
    ~CombatPathingGoalPolicySearchWander() throw();

private:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    BSTSmartPointer<BSPathingLOSGridMap, BSTSmartPointerIntrusiveRefCount> spLOSGridMap;
    NiPoint3 WanderLocation;
    BSTSmartPointer<BSPathingLOSMap, BSTSmartPointerIntrusiveRefCount> spLOSMap;
};

// src: PDB 1.10.155 (base, members, the constructor; the size, 0x18)
class CombatPathingSearchPolicyStandard : public CombatPathingSearchPolicy
{
public:
    CombatPathingSearchPolicyStandard() : pRequest(0), bBackwardSearch(false), bLargeActor(false), bCanWalk(true), bCanSwim(false), bCanFloat(false) { pSearch = 0; }

    CombatPathingRequest* pRequest;
    bool bBackwardSearch;
    bool bLargeActor;
    bool bCanWalk;
    bool bCanSwim;
    bool bCanFloat;
};

// src: PDB 1.10.155 (the virtual destructor and the refcounted base at its offset; the size, 0x140)
class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();
};

// src: PDB 1.10.155 (base, the virtual destructor; the size, 0x168)
class CombatPathingRequest : public BSPathingRequest
{
public:
    virtual ~CombatPathingRequest();

    uint8_t unknown140[0x28];
};

template <class TGoalPolicy, class TSearchPolicy> class CombatPathingRequestGeneric;

// src: PDB 1.10.155 (the class template, the member, the constructor; the size, 0x8)
template <class TRequest>
class CombatPathRequest
{
public:
    CombatPathRequest() : spRequest() {}

    BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;
};

// src: PDB 1.10.155 (the class template, base, members and the constructor with its parameters; the size, 0x50)
template <class TGoalPolicy, class TSearchPolicy>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<TGoalPolicy, TSearchPolicy> >
{
public:
    CombatPathRequestGeneric(const TGoalPolicy& arGoalPolicy, const TSearchPolicy& arSearchPolicy) : GoalData(arGoalPolicy), SearchData(arSearchPolicy) {}

    TGoalPolicy GoalData;
    TSearchPolicy SearchData;
};

// src: PDB 1.10.155 (class)
class CombatPathDestination
{
};

// src: PDB 1.10.155 (base, class; the size, 0x1)
class CombatPathDestinationNone : public CombatPathDestination
{
};

// src: PDB 1.10.155 (the class template, the member; the size, 0x8)
template <class T>
class CombatFlagsT
{
public:
    T Flags;
};

// src: PDB 1.10.155 (class)
class CombatPathUtilities
{
protected:
    template <class TRequest, class TDestination>
    static CombatPath* CreateCombatPath(Actor* apActor, const TRequest& arRequest, const TDestination& arDestination, CombatFlagsT<__int64> aParameters) throw();

public:

    template <class TGoalPolicy>
    static CombatPath* CreateGenericPath(Actor* apActor, const TGoalPolicy& arGoalPolicy, CombatFlagsT<__int64> aParameters);
};

// src: PC_PDB_2019 0x14119e720
template <>
CombatPath* CombatPathUtilities::CreateGenericPath<CombatPathingGoalPolicySearchWander>(Actor* apActor, const CombatPathingGoalPolicySearchWander& arGoalPolicy, CombatFlagsT<__int64> aParameters)
{
    return CreateCombatPath<CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>(
        apActor,
        CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>(arGoalPolicy, CombatPathingSearchPolicyStandard()),
        CombatPathDestinationNone(),
        aParameters);
}
}   // namespace ns_CombatPathUtilities_CreateGenericPath_CombatBehaviorSearch
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x14119e800  game/ai/combat/CombatPathUtilities.h:59
namespace ns_CombatPathUtilities_CreateGenericPath_CombatPathingGoalPolicySearchWander_CombatPathingSearchPolicyStandard {
uint64_t CombatPathUtilities_CreateGenericPath_CombatPathingGoalPolicySearchWander_CombatPathDestinationNone(uint64_t object, uint64_t source, uint64_t count, __m128* result, uint64_t value);

uint64_t CombatPathUtilities_CreateGenericPath_CombatPathingGoalPolicySearchWander(uint64_t apActor, uint64_t arGoalPolicy, uint64_t arSearchPolicy, uint64_t aParameters)
{
    __m128 result;
    return CombatPathUtilities_CreateGenericPath_CombatPathingGoalPolicySearchWander_CombatPathDestinationNone(apActor, arGoalPolicy, arSearchPolicy, &result, aParameters);
}
}   // namespace ns_CombatPathUtilities_CreateGenericPath_CombatPathingGoalPolicySearchWander_CombatPathingSearchPolicyStandard

// @f4 0x14119e820  game/ai/combat/CombatPathUtilities.inl:19
namespace ns_CombatPathUtilities_CreateGenericPath_CombatPathingGoalPolicySearchWander_CombatPathDestinationNone {
struct Flags {
    int64_t val;
};

struct CombatPathingRequest {
    virtual void Destroy(uint32_t flags);
    long uiRefCount;
};

struct SmartPtr {
    CombatPathingRequest* ptr;
    SmartPtr() : ptr(0) {}
    ~SmartPtr() {
        if (ptr && _InterlockedDecrement(&ptr->uiRefCount) == 0) {
            ptr->Destroy(1);
        }
    }
};

struct RefObj2 {
    virtual void V0();
    virtual void ReleaseThis();
    long refCount;
};

struct SmartPtr2 {
    RefObj2* ptr;
    SmartPtr2(const SmartPtr2& o) : ptr(o.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }
    ~SmartPtr2() {
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0) {
            ptr->ReleaseThis();
        }
    }
};

struct RawSmartPtr2 {
    RefObj2* ptr;
    RawSmartPtr2() {}
    ~RawSmartPtr2() {
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0) {
            ptr->ReleaseThis();
        }
    }
};

struct SearchStdFlags {
    uint32_t f0;
    uint8_t f4;
    SearchStdFlags() : f0(0x10000), f4(0) {}
};

struct CombatPathingSearchPolicyStandard {
    uint64_t u00;
    uint64_t u08;
    SearchStdFlags flags;
    CombatPathingSearchPolicyStandard() : u00(0), u08(0), flags() {}
    CombatPathingSearchPolicyStandard(const CombatPathingSearchPolicyStandard& o) : u00(o.u00), u08(o.u08), flags(o.flags) {}
};


struct BSPathingLOSGridMap { uint64_t d[16]; long rc; };
struct BSPathingLOSMap { uint64_t d[14]; long rc; };
struct SP80 {
    BSPathingLOSGridMap* p;
    SP80(const SP80& o) : p(o.p) { if (p) _InterlockedIncrement(&p->rc); }
};
struct SP70 {
    BSPathingLOSMap* p;
    SP70(const SP70& o) : p(o.p) { if (p) _InterlockedIncrement(&p->rc); }
};
struct CombatPathingGoalPolicySearchWander;
extern "C" void CombatPathingGoalPolicySearchWander_dtor(CombatPathingGoalPolicySearchWander* self);
struct CombatPathingGoalPolicySearchWander {
    uint64_t u00;
    uint32_t u08;
    SP80 p10;
    float f18, f1c, f20;
    SP70 p28;
    CombatPathingGoalPolicySearchWander(const CombatPathingGoalPolicySearchWander& o) : u00(o.u00), u08(o.u08), p10(o.p10), f18(o.f18), f1c(o.f1c), f20(o.f20), p28(o.p28) {}
    ~CombatPathingGoalPolicySearchWander() { CombatPathingGoalPolicySearchWander_dtor(this); }
};
struct Req {
    SmartPtr sp;
    CombatPathingGoalPolicySearchWander goal;
    CombatPathingSearchPolicyStandard search;
    Req(const CombatPathingGoalPolicySearchWander& g, const CombatPathingSearchPolicyStandard& s) : sp(), goal(g), search(s) {}
};
extern "C" void* CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicySearchWander(void* actor, const Req& req, const CombatPathDestinationNone& dest, Flags flags);
// src: PC_PDB_2019 0x14119e820
void* CombatPathUtilities_CreateGenericPath_CombatPathingGoalPolicySearchWander_CombatPathDestinationNone(void* apActor, const CombatPathingGoalPolicySearchWander& arGoalPolicy, const CombatPathingSearchPolicyStandard& arSearchPolicy, const CombatPathDestinationNone& arDestination, Flags aParameters) {
    Req req(arGoalPolicy, arSearchPolicy);
    return CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicySearchWander(apActor, req, arDestination, aParameters);
}
}   // namespace ns_CombatPathUtilities_CreateGenericPath_CombatPathingGoalPolicySearchWander_CombatPathDestinationNone

// @f4 0x14119e8f0  game/ai/combat/CombatBehaviorTree.inl:109
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorFunc2 {
extern "C" {
    extern uint32_t MemoryManager_Instance_uiinitFence;
    extern uint8_t MemoryManager_Instance_cbuffer[];
    extern const void* const CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorFunc2[];
    void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
    void* MemoryManager_Allocate(void* mm, size_t size, uint32_t align, bool aligned);
    void CombatBehaviorTreeNode_ctor(void* p);
}

struct NewObj {
    const void* vtbl;
    uint64_t pad08[4];
    uint64_t a;
    uint64_t b;
};


struct Src {
    uint64_t a;
    uint64_t b;

    // src: reasoned name
    void* CreateClone();
};


// Allocates a 0x38-byte object, runs base ctor, sets vtable, and copies pair fields.
void* Src::CreateClone()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    NewObj* obj = (NewObj*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x38, 0, false);
    if (obj) {
        CombatBehaviorTreeNode_ctor(obj);
        obj->vtbl = CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorFunc2;
        obj->a = a;
        obj->b = b;
        return obj;
    }
    return NULL;
}
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorFunc2

// @f4 0x14119e980  game/ai/combat/CombatBehaviorTree.inl:109
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorSearch {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

// Stand-in for CombatBehaviorTreeCreateContextNodeBase (src: RTTI); its default constructor is CombatBehaviorTreeNode_ctor.
class CombatBehaviorTreeCreateContextNodeBase_CombatBehaviorTreeNode_ctor
{
public:
    CombatBehaviorTreeCreateContextNodeBase_CombatBehaviorTreeNode_ctor() throw();
    virtual ~CombatBehaviorTreeCreateContextNodeBase_CombatBehaviorTreeNode_ctor();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* memory);

    char pad08[0x28 - 0x8];
};


class CombatBehaviorSearch;
class CombatSearchLocation { public: enum PRIORITY { P0 }; };

template <class Search, class Expression>
class CombatBehaviorTreeNodeObject1 : public CombatBehaviorTreeCreateContextNodeBase_CombatBehaviorTreeNode_ctor
{
public:
    CombatBehaviorTreeNodeObject1(const Expression& e) : expression(e) {}
    virtual ~CombatBehaviorTreeNodeObject1();
    Expression expression;
};

typedef CombatBehaviorTreeNodeObject1<CombatBehaviorSearch, CombatSearchLocation::PRIORITY> Node;

Node* CombatBehaviorTree_CreateObject_CombatBehaviorSearch(const CombatSearchLocation::PRIORITY* arData1)
{
    return new Node(*arData1);
}
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorSearch

// @f4 0x14119ea00  game/ai/combat/CombatBehaviorTree.inl:109
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorSearchCenter {
// A behavior-tree node allocated from the combat behavior pool.  The base
// constructor and the pool helpers live in the game's own code.
extern "C" {
void CombatBehaviorTreeNode_ctor(void* object);
void* MemoryManager_Allocate(void* pool, uint32_t size, uint32_t flags, uint32_t align);
void MemoryManager_UpdateInitState(void* pool, void* state);
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorSearchCenter;
}

struct CombatNode {
    void* vtable;      // +0x00
    uint64_t unk08;    // +0x08
    uint64_t unk10;    // +0x10
    uint64_t unk18;    // +0x18
    uint64_t unk20;    // +0x20
    uint32_t priority; // +0x28
    uint32_t unk2C;    // +0x2c
};

// Builds a search-center behavior-tree node for the given priority source.
CombatNode* CombatBehaviorTree_CreateObject_CombatBehaviorSearchCenter(const uint32_t* arData1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    CombatNode* node = (CombatNode*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(CombatNode), 0, 0);
    if (node) {
        CombatBehaviorTreeNode_ctor(node);
        node->vtable = &CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorSearchCenter;
        node->priority = *arData1;
        return node;
    }
    return nullptr;
}
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorSearchCenter

// @f4 0x14119ea80  game/ai/combat/CombatBehaviorTree.inl:100
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorSearchInvestigateDoor {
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

class CombatBehaviorSearchInvestigateDoor;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorSearchInvestigateDoor>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorSearchInvestigateDoor

// @f4 0x14119eaf0  game/ai/combat/CombatBehaviorTree.inl:109
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorSearchInvestigateFromCover {
extern "C" {
    extern uint32_t MemoryManager_Instance_uiinitFence;
    extern uint8_t MemoryManager_Instance_cbuffer[];
    extern const void* const CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorSearchInvestigateFromCover[];
    void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
    void* MemoryManager_Allocate(void* mm, size_t size, uint32_t align, bool aligned);
    void CombatBehaviorTreeNode_ctor(void* p);
}

struct NewObj {
    const void* vtbl;
    uint64_t pad08[4];
    uint64_t a;
    uint64_t b;
};


struct Src {
    uint64_t a;
    uint64_t b;

    // src: reasoned name
    void* CreateClone();
};


// Allocates a 0x38-byte object, runs base ctor, sets vtable, and copies pair fields.
void* Src::CreateClone()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    NewObj* obj = (NewObj*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x38, 0, false);
    if (obj) {
        CombatBehaviorTreeNode_ctor(obj);
        obj->vtbl = CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorSearchInvestigateFromCover;
        obj->a = a;
        obj->b = b;
        return obj;
    }
    return NULL;
}
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorSearchInvestigateFromCover

// @f4 0x14119eb80  game/ai/combat/CombatBehaviorTree.inl:109
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorSearchLocation {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
// Vtable of CombatBehaviorTreeNodeObject1<CombatBehaviorIdle, float>.
extern char CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorSearchLocation;

// A behaviour-tree node: its vtable and the value copied from the caller.
struct CombatBehaviorTreeNode {
    const void* vtable;
    uint8_t gap_08[0x20];
    uint32_t value;
};

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint32_t size, uint32_t alignment, bool aligned);
void CombatBehaviorTreeNode_ctor(CombatBehaviorTreeNode* node);

// Allocates a 0x30-byte node, runs the base initialiser on it, installs the node's vtable and copies a value.
CombatBehaviorTreeNode* CombatBehaviorTree_CreateObject_CombatBehaviorSearchLocation(const uint32_t* arData1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    CombatBehaviorTreeNode* node = static_cast<CombatBehaviorTreeNode*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x30, 0, false));
    if (node != 0)
    {
        CombatBehaviorTreeNode_ctor(node);
        node->vtable = &CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorSearchLocation;
        node->value = *arData1;
        return node;
    }

    return 0;
}
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorSearchLocation

// @f4 0x14119ec00  game/ai/combat/CombatBehaviorTree.inl:100
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorSearchTakeCover {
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

class CombatBehaviorSearchTakeCover;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorSearchTakeCover>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorSearchTakeCover

// @f4 0x14119ec70  game/ai/combat/CombatBehaviorTree.inl:109
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorSearchWander {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
// Vtable of CombatBehaviorTreeNodeObject1<CombatBehaviorIdle, float>.
extern char CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorSearchWander;

// A behaviour-tree node: its vtable and the value copied from the caller.
struct CombatBehaviorTreeNode {
    const void* vtable;
    uint8_t gap_08[0x20];
    uint32_t value;
};

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint32_t size, uint32_t alignment, bool aligned);
void CombatBehaviorTreeNode_ctor(CombatBehaviorTreeNode* node);

// Allocates a 0x30-byte node, runs the base initialiser on it, installs the node's vtable and copies a value.
CombatBehaviorTreeNode* CombatBehaviorTree_CreateObject_CombatBehaviorSearchWander(const uint32_t* arData1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    CombatBehaviorTreeNode* node = static_cast<CombatBehaviorTreeNode*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x30, 0, false));
    if (node != 0)
    {
        CombatBehaviorTreeNode_ctor(node);
        node->vtable = &CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorSearchWander;
        node->value = *arData1;
        return node;
    }

    return 0;
}
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorSearchWander

// @f4 0x14119ecf0  game/ai/combat/CombatBehaviorStack.inl:138
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorContextSearch {
// Size field at +0x18. src: reasoned from the dword load after the first call.
struct AlignedInfo {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t size;
};

// data at +0x00, cursor at +0x0C. src: reasoned from the pointer add and the dword subtract.
class CombatBehaviorStack {
public:
    uint8_t* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;

    void CombatBehaviorStack_Deallocate_CombatBehaviorContextSearch();
};

AlignedInfo* BSTSingletonImplicit_QInstance_CombatBehaviorContextSearch(CombatBehaviorStack* self);
void CombatBehaviorContextSearch_dtor(uint8_t* ptr);

// Reserves a 4-byte-aligned block plus a 0x30 header, then shrinks the cursor.
// src: reasoned from the align-up, the +0x30, and the cursor subtract.
void CombatBehaviorStack::CombatBehaviorStack_Deallocate_CombatBehaviorContextSearch() {
    AlignedInfo* info = BSTSingletonImplicit_QInstance_CombatBehaviorContextSearch(this);
    uint32_t block = ((info->size + 3u) & ~3u) + 0x30u;
    CombatBehaviorContextSearch_dtor(pBuffer + (uiSize - block));
    uiSize -= (block + 3u) & ~3u;
}
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorContextSearch

// @f4 0x14119ed30  game/ai/combat/CombatBehaviorStack.inl:138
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
struct PopStack16 {
    uint8_t* data;       // 00
    uint32_t capacity;   // 08
    uint32_t size;       // 0C
};

// src: the function's name is not known. Pops the stack's last 16-byte element: releases its pointer and shrinks the
// size.
void CombatBehaviorStack_Deallocate_CombatBehaviorSearch(PopStack16* stack)
{
    reinterpret_cast<PopStackElement16*>(stack->data + static_cast<uint32_t>(stack->size - static_cast<uint32_t>(sizeof(PopStackElement16))))->~PopStackElement16();
    stack->size -= sizeof(PopStackElement16);
}

// @f4 0x14119ed60  game/ai/combat/CombatBehaviorStack.inl:138
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorSearchCenter {
class NiRefObject
{
public:
    virtual void v0();
    virtual void Destroy();

    volatile long refCount;
};

struct Ptr
{
    ~Ptr()
    {
        NiRefObject* p = object;
        if (p && _InterlockedDecrement(&p->refCount) == 0)
            p->Destroy();
    }
    NiRefObject* object;
};

struct CombatBehaviorStack
{
    char* pBuffer;                 // 0x00
    uint32_t uiBufferSize;
    uint32_t uiSize;              // 0x0c

    void CombatBehaviorStack_Deallocate_CombatBehaviorSearchCenter();
};

void CombatBehaviorStack::CombatBehaviorStack_Deallocate_CombatBehaviorSearchCenter()
{
    Ptr* top = (Ptr*)(pBuffer + (uiSize - 8));
    top->~Ptr();
    uiSize -= 8;
}
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorSearchCenter

// @f4 0x14119ed90  game/ai/combat/CombatBehaviorStack.inl:138
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorSearchInvestigateDoor {
// src: reasoned name. A reference-counted object (NiRefObject-style: count at +8, vtable slot 1 frees it).
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;  // 08
};

// src: reasoned name. A byte stack of fixed-size entries: the block and the byte offset past the top entry.
struct CombatBehaviorStack {
    char* pBuffer;      // 00
    uint32_t uiBufferSize;  // 08
    uint32_t uiSize;    // 0C  byte offset past the top entry
    void Deallocate();
};

// src: reasoned name. A stack entry whose first field holds a reference to an object; destroying it releases that
// reference.
struct ObjectStackEntry {
    ~ObjectStackEntry()
    {
        NiRefObject* held = object;
        if (held && _InterlockedDecrement(&held->m_uiRefCount) == 0) {
            held->DeleteThis();
        }
    }

    NiRefObject* object;  // 00
};

// src: reasoned name (one instance of a template). Destroys the top 0x18-byte entry, which releases the object it
// holds, then pops it.
void CombatBehaviorStack::Deallocate()
{
    reinterpret_cast<ObjectStackEntry*>(pBuffer + (uiSize - 0x18))->~ObjectStackEntry();
    uiSize -= 0x18;
}
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorSearchInvestigateDoor

// @f4 0x14119edc0  game/ai/combat/CombatBehaviorStack.inl:138
// src: reasoned layout from this function: a 16-byte stack element, a reference-counted pointer at +8
struct PopStackElementTail16 {
    uint8_t unk00[8];
    PopStackObject* object;  // 08

    ~PopStackElementTail16() throw()
    {
        PopStackObject* released = object;
        if (released && _InterlockedDecrement(&released->refCount) == 0) {
            released->DeleteThis();
        }
    }
};

// src: reasoned layout from this function: a byte stack (data, capacity, used size)
struct PopStackTail16 {
    uint8_t* data;       // 00
    uint32_t capacity;   // 08
    uint32_t size;       // 0C
};

// src: the function's name is not known. Pops the stack's last 16-byte element: releases its +8 pointer and shrinks
// the size.
void CombatBehaviorStack_Deallocate_CombatBehaviorSearchInvestigateFromCover(PopStackTail16* stack)
{
    reinterpret_cast<PopStackElementTail16*>(stack->data + static_cast<uint32_t>(stack->size - static_cast<uint32_t>(sizeof(PopStackElementTail16))))->~PopStackElementTail16();
    stack->size -= sizeof(PopStackElementTail16);
}

// @f4 0x14119ee00  game/ai/combat/CombatBehaviorStack.inl:138
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorSearchLocation {
uint64_t CombatBehaviorSearchLocation_dtor(uint64_t);

void CombatBehaviorStack_Deallocate_CombatBehaviorSearchLocation(uint64_t self)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(self + 0xc);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self);
    CombatBehaviorSearchLocation_dtor((static_cast<uint64_t>((value1 - 0x90)) + value2));
    *reinterpret_cast<uint32_t*>(self + 0xc) = (*reinterpret_cast<const uint32_t*>(self + 0xc) + 0xffffff70u);
}
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorSearchLocation

// @f4 0x14119ee30  game/ai/combat/CombatBehaviorStack.inl:138
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorSearchTakeCover {
struct CombatBehaviorStack
{
    uint8_t* pBuffer;
    uint8_t unknown008[0x4];
    uint32_t uiSize;
    void Deallocate();
};

void CombatBehaviorSearchTakeCover_dtor(uint8_t* data);

void CombatBehaviorStack::Deallocate()
{
    CombatBehaviorSearchTakeCover_dtor(pBuffer + (uiSize - 0x30));
    uiSize += -0x30;
}
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorSearchTakeCover

// @f4 0x14119ee60  game/ai/combat/CombatBehaviorStack.inl:138
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorSearchWander {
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
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorSearchWander

// @f4 0x14119ee90  game/ai/combat/CombatBehaviorTree.inl:169
namespace ns_CombatBehaviorTree_ExecuteFunction_CombatBehaviorContextSearch {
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

// ??_7?$CombatBehaviorTreeNodeExecuteFunction@V?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc1@
// VCombatBehaviorContextSearch@@P81@EAAXPEAVCombatCoverLocation@@@Z$$T@@@@@@6B@
extern void* CombatBehaviorTreeNodeExecuteFunction_vftable_CombatBehaviorContextSearch[];

// src: reasoned (the bound member function: 16 bytes)
struct MemberFunc
{
    uint64_t function;
    uint64_t adjustor;
};

// src: RTTI (CombatBehaviorTreeNodeExecuteFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc1<...>>>)
struct ExecuteFunctionNode
{
    void**               vtable;
    uint8_t              base[0x20]; // 0x08, the CombatBehaviorTreeNode part
    MemberFunc function;   // 0x28
};

void CombatBehaviorTreeNode_ctor(ExecuteFunctionNode* node) throw(); // base class constructor

// src: reasoned (the expression the node is built from)
struct Expression
{
    ExecuteFunctionNode* CombatBehaviorTree_ExecuteFunction_CombatBehaviorContextSearch() const;

    MemberFunc function; // 0x00
};

// Creates the tree node that executes this expression.
ExecuteFunctionNode* Expression::CombatBehaviorTree_ExecuteFunction_CombatBehaviorContextSearch() const
{
    ExecuteFunctionNode* node =
        static_cast<ExecuteFunctionNode*>(MemoryManager_Allocate(&MemoryManager::GetSingleton(), sizeof(ExecuteFunctionNode), 0, false));
    if (node)
    {
        CombatBehaviorTreeNode_ctor(node);
        node->vtable = CombatBehaviorTreeNodeExecuteFunction_vftable_CombatBehaviorContextSearch;
        node->function = function;
        return node;
    }
    return NULL;
}
}   // namespace ns_CombatBehaviorTree_ExecuteFunction_CombatBehaviorContextSearch

// @f4 0x14119ef20  bscore/bstarrayalg.h:197
namespace ns_Find_lambda_306f2e71 {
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
}   // namespace ns_Find_lambda_306f2e71

// @f4 0x14119ef70  bscore/bstarrayalg.h:197
namespace ns_Find_lambda_3bbb0386 {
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
}   // namespace ns_Find_lambda_3bbb0386

// @f4 0x14119efc0  bscore/bstarrayalg.h:197
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t Find_lambda_5da91ae4(const BSTArrayHeapAllocator* entries, const uint16_t* key, uint32_t start) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = start; i < base->size && result == UINT32_MAX; ++i) {
        const uint16_t* data = static_cast<const uint16_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 12 + 4] == *key) {
            result = i;
        }
    }
    return result;
}

// @f4 0x14119f010  bscore/bstarrayalg.h:197
namespace ns_Find_lambda_5ee8cf35 {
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
}   // namespace ns_Find_lambda_5ee8cf35

// @f4 0x14119f060  bscore/bstarrayalg.h:197
namespace ns_Find_lambda_c884619e {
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
}   // namespace ns_Find_lambda_c884619e

// @f4 0x14119f0b0  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_98afc5d1 {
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

// _lambda_98afc5d1b34569384a0354a505456194_: stops at the first flagged shape whose test result differs from its inverted bit (its type has no name in C++).
struct ShapeTest98afc5d1b34569384a0354a505456194 {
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

    // BSTArray<GenericShape, BSTSmallArrayHeapAllocator<320>>::ForEach<_lambda_98afc5d1b34569384a0354a505456194_>
    // src: modding community (Buffout 4 PDB)
    template <class Functor>
    BSContainer::ForEachResult BSTArray_ForEach_lambda_98afc5d1(Functor& functor);

    uint32_t size;
};

// Calls functor on each shape until it asks to stop.
template <>
BSContainer::ForEachResult BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> >::BSTArray_ForEach_lambda_98afc5d1<ShapeTest98afc5d1b34569384a0354a505456194>(ShapeTest98afc5d1b34569384a0354a505456194& functor)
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
}   // namespace ns_BSTArray_ForEach_lambda_98afc5d1

// @f4 0x14119f180  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_e3f70b05 {
struct MatchTarget {
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
};

struct MatchRule;
typedef bool (*MatchFunction)(const MatchRule* rule, const MatchTarget* target);
extern MatchFunction** CombatMathUtilities_pCheckIntersectionFunctionArray;

// One 0xA0-byte match rule: bit 7 of flags disables it, bit 0 says which result fails the match.
struct MatchRule {
    bool IsDisabled() const { return (flags & 0x80) != 0; }
    bool FailsOn() const { return (flags & 1) != 0; }
    bool Test(const MatchTarget* target) const { return CombatMathUtilities_pCheckIntersectionFunctionArray[type][target->type](this, target); }

    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
    uint32_t unk04;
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
    void* unk90;
    void* unk98;
};

// Rules with two in-place entries; bit 31 of capacity marks the in-place storage.
struct MatchRuleArray {
    MatchRule* GetData() { return (capacity & 0x80000000) ? local : heap; }
    MatchRule* begin() { return size == 0 ? 0 : GetData(); }
    MatchRule* end() { return size == 0 ? 0 : GetData() + size; }

    int BSTArray_ForEach_lambda_e3f70b05(MatchTarget* const* target);

    uint32_t capacity;
    union {
        MatchRule local[2];
        MatchRule* heap;
    };
    uint32_t size;
};

// Returns 1 when every enabled rule accepts the target, 0 at the first rule that rejects it.
int MatchRuleArray::BSTArray_ForEach_lambda_e3f70b05(MatchTarget* const* functor)
{
    int result = 1;
    for (MatchRule& rule : *this) {
        if (!rule.IsDisabled()) {
            bool matched = rule.Test(*functor);
            if (matched == rule.FailsOn()) {
                result = 0;
                break;
            }
        }
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_e3f70b05

// @f4 0x14119f270  game/ai/combat/CombatPathBuilder.inl:82
namespace ns_CombatPathBuilderUtilities_GetBuilderType_CombatPathingRequestGeneric_CombatPathingGoalPolicyInvestigateLocation {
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
}   // namespace ns_CombatPathBuilderUtilities_GetBuilderType_CombatPathingRequestGeneric_CombatPathingGoalPolicyInvestigateLocation

// @f4 0x14119f320  game/ai/combat/CombatPathBuilder.inl:82
namespace ns_CombatPathBuilderUtilities_GetBuilderType_CombatPathingRequestGeneric_CombatPathingGoalPolicySearch {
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
}   // namespace ns_CombatPathBuilderUtilities_GetBuilderType_CombatPathingRequestGeneric_CombatPathingGoalPolicySearch

// @f4 0x14119f3d0  game/ai/combat/CombatPathBuilder.inl:82
namespace ns_CombatPathBuilderUtilities_GetBuilderType_CombatPathingRequestGeneric_CombatPathingGoalPolicySearchWander {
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
}   // namespace ns_CombatPathBuilderUtilities_GetBuilderType_CombatPathingRequestGeneric_CombatPathingGoalPolicySearchWander

// @f4 0x14119f480  game/ai/combat/CombatPathBuilder.inl:78
namespace ns_CombatPathBuilderUtilities_GetBuilderType_CombatPathingGoalPolicyInvestigateLocation {
extern uint32_t CombatPathBuilderOpen_GetClassType_local_static_guard;
extern uint32_t CombatPathBuilderOpen_GetClassType_uiclassType;

void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* hash, const char* name, uint32_t seed, uint32_t flags);

uint32_t CombatPathBuilderUtilities_GetBuilderType_CombatPathingGoalPolicyInvestigateLocation()
{
    if (!(CombatPathBuilderOpen_GetClassType_local_static_guard & 1))
    {
        CombatPathBuilderOpen_GetClassType_local_static_guard |= 1;
        uint32_t hash;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&hash, "CombatPathBuilderOpen", BSCRC32::FORCE_CASE_NONE, 0);
        CombatPathBuilderOpen_GetClassType_uiclassType = hash;
        return hash;
    }
    return CombatPathBuilderOpen_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathBuilderUtilities_GetBuilderType_CombatPathingGoalPolicyInvestigateLocation

// @f4 0x14119f4d0  game/ai/combat/CombatPathBuilder.inl:78
namespace ns_CombatPathBuilderUtilities_GetBuilderType_CombatPathingGoalPolicySearch {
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
}   // namespace ns_CombatPathBuilderUtilities_GetBuilderType_CombatPathingGoalPolicySearch

// @f4 0x14119f520  game/ai/combat/CombatPathBuilder.inl:78
namespace ns_CombatPathBuilderUtilities_GetBuilderType_CombatPathingGoalPolicySearchWander {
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
}   // namespace ns_CombatPathBuilderUtilities_GetBuilderType_CombatPathingGoalPolicySearchWander

// @f4 0x14119f5c0  game/ai/combat/CombatPathBuilder.h:325
namespace ns_CombatNavmeshSearch_GetGoalPolicy_CombatPathingGoalPolicyInvestigateLocation {
// CombatNavmeshSearch_GetGoalPolicy_CombatPathingGoalPolicyInvestigateLocation: writes the CombatPathingGoalPolicyInvestigateLocation type id to the
// serializer, registering the id on first use.

struct TypeId
{
    unsigned int value;
};

void BSCRC32_GenerateCRC_char_ForceCaseMode(TypeId* a_id, const char* a_name, int a_unk1, int a_unk2);

extern unsigned int CombatPathingGoalPolicyInvestigateLocation_GetClassType_local_static_guard;
extern TypeId CombatPathingGoalPolicyInvestigateLocation_GetClassType_uiclassType;

class CombatNavmeshSearch
{
public:
    virtual void Unk_00();
    virtual void GetNodeConnections();
    virtual void IsGoalNode();
    virtual void AddStartNode();
    virtual void AddStartNodes();
    virtual void AddNode();
    virtual void AddGoalNode();
    virtual void Search();
    virtual void WriteTypeId(TypeId a_id);

    void CombatNavmeshSearch_GetGoalPolicy_CombatPathingGoalPolicyInvestigateLocation();
};

void CombatNavmeshSearch::CombatNavmeshSearch_GetGoalPolicy_CombatPathingGoalPolicyInvestigateLocation()
{
    TypeId id;
    if (!(CombatPathingGoalPolicyInvestigateLocation_GetClassType_local_static_guard & 1)) {
        CombatPathingGoalPolicyInvestigateLocation_GetClassType_local_static_guard |= 1;
        id.value = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&id, "CombatPathingGoalPolicyInvestigateLocation", BSCRC32::FORCE_CASE_NONE, 0);
        CombatPathingGoalPolicyInvestigateLocation_GetClassType_uiclassType = id;
    }
    WriteTypeId(CombatPathingGoalPolicyInvestigateLocation_GetClassType_uiclassType);
}
}   // namespace ns_CombatNavmeshSearch_GetGoalPolicy_CombatPathingGoalPolicyInvestigateLocation

// @f4 0x14119f630  game/ai/combat/CombatPathBuilder.h:325
namespace ns_CombatNavmeshSearch_GetGoalPolicy_CombatPathingGoalPolicySearch {
class CombatNavmeshSearch
{
public:
    virtual void Unknown00();
    virtual void GetNodeConnections();
    virtual void IsGoalNode();
    virtual void AddStartNode();
    virtual void AddStartNodes();
    virtual void AddNode();
    virtual void AddGoalNode();
    virtual void Search();
    virtual bool WriteTypeID(uint32_t typeID);
};

extern uint32_t CombatPathingGoalPolicySearch_GetClassType_local_static_guard;
extern uint32_t CombatPathingGoalPolicySearch_GetClassType_uiclassType;
void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* typeID, const char* name, void* arg3, void* arg4);

// src: STRING "CombatPathingGoalPolicySearch": hands the class's lazily registered type id to the sink
void WriteCombatPathingGoalPolicySearchType(CombatNavmeshSearch* sink)
{
    uint32_t typeID;
    if (!(CombatPathingGoalPolicySearch_GetClassType_local_static_guard & 1)) {
        CombatPathingGoalPolicySearch_GetClassType_local_static_guard |= 1;
        typeID = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&typeID, "CombatPathingGoalPolicySearch", nullptr, nullptr);
        CombatPathingGoalPolicySearch_GetClassType_uiclassType = typeID;
    }
    sink->WriteTypeID(CombatPathingGoalPolicySearch_GetClassType_uiclassType);
}
}   // namespace ns_CombatNavmeshSearch_GetGoalPolicy_CombatPathingGoalPolicySearch

// @f4 0x14119f6a0  game/ai/combat/CombatPathBuilder.h:325
namespace ns_CombatNavmeshSearch_GetGoalPolicy_CombatPathingGoalPolicySearchWander {
class CombatNavmeshSearch
{
public:
    virtual void Unknown00();
    virtual void GetNodeConnections();
    virtual void IsGoalNode();
    virtual void AddStartNode();
    virtual void AddStartNodes();
    virtual void AddNode();
    virtual void AddGoalNode();
    virtual void Search();
    virtual bool WriteTypeID(uint32_t typeID);
};

extern uint32_t CombatPathingGoalPolicySearchWander_GetClassType_local_static_guard;
extern uint32_t CombatPathingGoalPolicySearchWander_GetClassType_uiclassType;
void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* typeID, const char* name, void* arg3, void* arg4);

// src: STRING "CombatPathingGoalPolicySearchWander": hands the class's lazily registered type id to the sink
void WriteCombatPathingGoalPolicySearchWanderType(CombatNavmeshSearch* sink)
{
    uint32_t typeID;
    if (!(CombatPathingGoalPolicySearchWander_GetClassType_local_static_guard & 1)) {
        CombatPathingGoalPolicySearchWander_GetClassType_local_static_guard |= 1;
        typeID = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&typeID, "CombatPathingGoalPolicySearchWander", nullptr, nullptr);
        CombatPathingGoalPolicySearchWander_GetClassType_uiclassType = typeID;
    }
    sink->WriteTypeID(CombatPathingGoalPolicySearchWander_GetClassType_uiclassType);
}
}   // namespace ns_CombatNavmeshSearch_GetGoalPolicy_CombatPathingGoalPolicySearchWander

// @f4 0x14119f7e0  game/ai/combat/CombatBehaviorStack.h:97
namespace ns_CombatBehaviorStack_GetObjectSize_CombatBehaviorContextSearch {
struct UnkStruct {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct* BSTSingletonImplicit_QInstance_CombatBehaviorContextSearch();

uint32_t CombatBehaviorStack_GetObjectSize_CombatBehaviorContextSearch()
{
    UnkStruct* ptr = BSTSingletonImplicit_QInstance_CombatBehaviorContextSearch();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    val += 0x30;
    return val;
}
}   // namespace ns_CombatBehaviorStack_GetObjectSize_CombatBehaviorContextSearch

// @f4 0x14119f800  game/ai/combat/CombatBehaviorStack.h:50
namespace ns_CombatBehaviorStackUtilities_GetObjectSize_CombatBehaviorContextSearch {
struct UnkStruct {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct* BSTSingletonImplicit_QInstance_CombatBehaviorContextSearch();

uint32_t CombatBehaviorStackUtilities_GetObjectSize_CombatBehaviorContextSearch()
{
    UnkStruct* ptr = BSTSingletonImplicit_QInstance_CombatBehaviorContextSearch();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    val += 0x30;
    return val;
}
}   // namespace ns_CombatBehaviorStackUtilities_GetObjectSize_CombatBehaviorContextSearch

// @f4 0x14119f900  game/ai/combat/CombatPath.h:153
namespace ns_CombatPath_GetPathController_CombatEnterCoverPathController {
// The one-time guard for the controller path id.  src: reasoned name
extern "C" uint32_t CombatEnterCoverPathController_GetClassType_local_static_guard;

// The cached controller path id.  src: reasoned name
extern "C" int32_t CombatEnterCoverPathController_GetClassType_uiclassType;

// Resolves a path id by name.  src: traced callee
extern "C" int32_t CombatObjectBase_GenerateClassType(const char* name);

// Assigns the path id to the controller.  src: traced callee
extern "C" void CombatPath_GetPathController(void* self, int32_t id);

// Sets the combat cover path id on the controller, resolving it once.
// src: reasoned name
void CombatPath_GetPathController_CombatEnterCoverPathController(void* self)
{
    if ((CombatEnterCoverPathController_GetClassType_local_static_guard & 1) == 0) {
        CombatEnterCoverPathController_GetClassType_local_static_guard |= 1;
        CombatEnterCoverPathController_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatEnterCoverPathController");
    }

    CombatPath_GetPathController(self, CombatEnterCoverPathController_GetClassType_uiclassType);
}
}   // namespace ns_CombatPath_GetPathController_CombatEnterCoverPathController

// @f4 0x14119f960  game/ai/combat/CombatPath.h:177
namespace ns_CombatPath_GetPathDestination_CombatPathDestinationLocation {
extern const char str_CombatPathDestinationLocation[];
extern unsigned CombatPathDestinationLocation_GetClassType_uiclassType;
extern unsigned CombatPathDestinationLocation_GetClassType_local_static_guard;

extern "C" unsigned CombatObjectBase_GenerateClassType(const char* className);

struct CombatPathDestinationLocation;

// src: PDB 1.10.155 CombatPath
struct CombatPath {
  virtual void vf0() = 0;
  virtual void DeleteThis() = 0;
  virtual void GetObjectType() = 0;
  virtual void SaveGame() = 0;
  virtual void LoadGame() = 0;
  virtual void Update() = 0;
  virtual void Queue() = 0;
  virtual void Start() = 0;
  virtual CombatPathDestinationLocation* GetPathDestination(unsigned classType) = 0;
};

// src: PDB 1.10.155 CombatPath::GetPathDestination<CombatPathDestinationLocation>
CombatPathDestinationLocation* CombatPath_GetPathDestination_CombatPathDestinationLocation(CombatPath* self) {
  unsigned guard = CombatPathDestinationLocation_GetClassType_local_static_guard;
  unsigned classType;
  if ((guard & 1) == 0) {
    CombatPathDestinationLocation_GetClassType_local_static_guard = guard | 1;
    classType = CombatObjectBase_GenerateClassType(str_CombatPathDestinationLocation);
    CombatPathDestinationLocation_GetClassType_uiclassType = classType;
  } else {
    classType = CombatPathDestinationLocation_GetClassType_uiclassType;
  }
  return self->GetPathDestination(classType);
}
}   // namespace ns_CombatPath_GetPathDestination_CombatPathDestinationLocation

// @f4 0x14119f9c0  game/ai/combat/CombatPath.h:176
namespace ns_CombatPath_GetPathRequest {
uint64_t CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyInvestigateLocation();
typedef uint64_t (*HelperCallback_2b)(uint64_t, uint32_t);

void CombatPath_GetPathRequest(uint64_t self)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self);
    const uint64_t callResult1 = CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyInvestigateLocation();
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value1 + 0x80);
    reinterpret_cast<HelperCallback_2b>(value3)(self, static_cast<uint32_t>(callResult1));
    return;
}
}   // namespace ns_CombatPath_GetPathRequest

// @f4 0x14119f9f0  game/ai/combat/CombatBehaviorTree.inl:151
namespace ns_CombatBehaviorTree_UpdateFunction {
struct Node {
    void* vtable;
    uint8_t field_08[0x20];
    uint64_t field_28;
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern char CombatBehaviorTreeNodeUpdateFunction_vftable;

extern void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool flag);
extern void MemoryManager_UpdateInitState(void* heap, void* state);
extern void CombatBehaviorTreeNode_ctor(Node* node);

// Allocates and constructs a node holding a copy of the source value.
Node* CombatBehaviorTree_UpdateFunction(uint64_t* arFunction)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Node* node = static_cast<Node*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x30, 0, false));
    if (node != 0) {
        CombatBehaviorTreeNode_ctor(node);
        node->vtable = &CombatBehaviorTreeNodeUpdateFunction_vftable;
        node->field_28 = *arFunction;
        return node;
    }
    return 0;
}
}   // namespace ns_CombatBehaviorTree_UpdateFunction

// @f4 0x14119fa70  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorSearch {
extern char AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_30;
extern char AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatCoveredPath_15;

uint32_t CombatPathT_GetClassType_CombatBehaviorSearch();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorSearch(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatBehaviorSearch();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_30;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatCoveredPath_15;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorSearch

// @f4 0x14119fb30  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorSearch_2 {
extern char AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_26;
extern char AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatCoveredPath_13;

uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorSearch_2(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_26;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatCoveredPath_13;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorSearch_2

// @f4 0x14119fbf0  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorSearch_3 {
extern char AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_28;
extern char AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatCoveredPath_14;

uint32_t CombatPathT_GetClassType_CombatBehaviorSearch_2();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorSearch_3(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatBehaviorSearch_2();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_28;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatCoveredPath_14;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorSearch_3

// @f4 0x14119fcb0  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorSearch {
extern char AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_29;
extern char AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatPath_15;

uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatBehaviorSearch();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorSearch(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatBehaviorSearch();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_29;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatPath_15;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorSearch

// @f4 0x14119fd70  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorSearch_2 {
extern char AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_25;
extern char AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatPath_13;

uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorSearch_2(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_25;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatPath_13;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorSearch_2

// @f4 0x14119fe30  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorSearch_3 {
extern char AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_27;
extern char AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatPath_14;

uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorSearch_3(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_27;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatPath_14;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorSearch_3

// @f4 0x14119fef0  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatBehaviorSearch {
extern char AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatCoveredPath_14;
extern char AutoRegisterCombatObject_vftable_8;

uint32_t CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyInvestigateLocation();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatBehaviorSearch(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyInvestigateLocation();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatCoveredPath_14;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_8;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatBehaviorSearch

// @f4 0x14119ffb0  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch {
extern char AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatCoveredPath_12;
extern char AutoRegisterCombatObject_vftable_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch;

uint32_t CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatCoveredPath_12;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch

// @f4 0x1411a0070  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander {
extern char AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatCoveredPath_13;
extern char AutoRegisterCombatObject_vftable_7;

uint32_t CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatCoveredPath_13;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_7;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander

// @f4 0x1411a0130  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyInvestigateLocation {
extern char AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatPath_10;
extern char AutoRegisterCombatObject_vftable_CombatPathT_CombatPath_CombatPathRequestGeneric_5;

uint32_t CombatPathT_GetClassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyInvestigateLocation();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyInvestigateLocation(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyInvestigateLocation();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatPath_10;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPathT_CombatPath_CombatPathRequestGeneric_5;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyInvestigateLocation

// @f4 0x1411a01f0  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch {
extern char AutoRegisterFactory_vftable_CombatPath_CombatPathingGoalPolicySearch_CombatPathDestinationNone;
extern char AutoRegisterCombatObject_vftable_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch;

uint32_t CombatPathT_GetClassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_CombatPath_CombatPathingGoalPolicySearch_CombatPathDestinationNone;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch

// @f4 0x1411a02b0  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander {
extern char AutoRegisterFactory_vftable_CombatPath_CombatPathingGoalPolicySearchWander_CombatPathDestinationNone;
extern char AutoRegisterCombatObject_vftable_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander;

uint32_t CombatPathT_GetClassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_CombatPath_CombatPathingGoalPolicySearchWander_CombatPathDestinationNone;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander

// @f4 0x1411a0370  game/ai/combat/combatpathingrequestgeneric.h:98
namespace ns_AutoRegisterCombatPathingRequestGeneric_ctor_CombatPathingGoalPolicyInvestigateLocation {
extern int CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyInvestigateLocation();
extern void AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyInvestigateLocation(void* subobject, int value);
extern void AutoRegisterPathBuilderFactory_ctor_CombatPathingGoalPolicyInvestigateLocation(void* subobject, int value);
extern void AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyInvestigateLocation(void* subobject);

extern char AutoRegisterCombatPathingRequestGeneric_vftable_75;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_76;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_77;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_78;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_79;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_80;

struct MultiBaseObject {
    void* vtable0;
    void* vtable1;
    void* vtable2;
    void* vtable3;
    void* vtable4;
    void* vtable5;
};

// Constructor of an object with several base sub-objects, each with its own vtable.
MultiBaseObject* AutoRegisterCombatPathingRequestGeneric_ctor_CombatPathingGoalPolicyInvestigateLocation(MultiBaseObject* object)
{
    AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyInvestigateLocation(&object->vtable0, CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyInvestigateLocation());
    AutoRegisterPathBuilderFactory_ctor_CombatPathingGoalPolicyInvestigateLocation(&object->vtable1, CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyInvestigateLocation());
    AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyInvestigateLocation(&object->vtable2);
    object->vtable0 = &AutoRegisterCombatPathingRequestGeneric_vftable_75;
    object->vtable1 = &AutoRegisterCombatPathingRequestGeneric_vftable_76;
    object->vtable2 = &AutoRegisterCombatPathingRequestGeneric_vftable_77;
    object->vtable3 = &AutoRegisterCombatPathingRequestGeneric_vftable_78;
    object->vtable4 = &AutoRegisterCombatPathingRequestGeneric_vftable_79;
    object->vtable5 = &AutoRegisterCombatPathingRequestGeneric_vftable_80;
    return object;
}
}   // namespace ns_AutoRegisterCombatPathingRequestGeneric_ctor_CombatPathingGoalPolicyInvestigateLocation

// @f4 0x1411a0400  game/ai/combat/combatpathingrequestgeneric.h:98
namespace ns_AutoRegisterCombatPathingRequestGeneric_ctor_CombatPathingGoalPolicySearch {
extern int CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicySearch();
extern void AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicySearch(void* subobject, int value);
extern void AutoRegisterPathBuilderFactory_ctor_CombatPathingGoalPolicySearch(void* subobject, int value);
extern void AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicySearch(void* subobject);

extern char AutoRegisterCombatPathingRequestGeneric_vftable_66;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_67;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_CombatPathingGoalPolicySearch_CombatPath;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_CombatPathingGoalPolicySearch_CombatCoveredPath;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_68;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_69;

struct MultiBaseObject {
    void* vtable0;
    void* vtable1;
    void* vtable2;
    void* vtable3;
    void* vtable4;
    void* vtable5;
};

// Constructor of an object with several base sub-objects, each with its own vtable.
MultiBaseObject* AutoRegisterCombatPathingRequestGeneric_ctor_CombatPathingGoalPolicySearch(MultiBaseObject* object)
{
    AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicySearch(&object->vtable0, CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicySearch());
    AutoRegisterPathBuilderFactory_ctor_CombatPathingGoalPolicySearch(&object->vtable1, CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicySearch());
    AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicySearch(&object->vtable2);
    object->vtable0 = &AutoRegisterCombatPathingRequestGeneric_vftable_66;
    object->vtable1 = &AutoRegisterCombatPathingRequestGeneric_vftable_67;
    object->vtable2 = &AutoRegisterCombatPathingRequestGeneric_vftable_CombatPathingGoalPolicySearch_CombatPath;
    object->vtable3 = &AutoRegisterCombatPathingRequestGeneric_vftable_CombatPathingGoalPolicySearch_CombatCoveredPath;
    object->vtable4 = &AutoRegisterCombatPathingRequestGeneric_vftable_68;
    object->vtable5 = &AutoRegisterCombatPathingRequestGeneric_vftable_69;
    return object;
}
}   // namespace ns_AutoRegisterCombatPathingRequestGeneric_ctor_CombatPathingGoalPolicySearch

// @f4 0x1411a0490  game/ai/combat/combatpathingrequestgeneric.h:98
namespace ns_AutoRegisterCombatPathingRequestGeneric_ctor_CombatPathingGoalPolicySearchWander {
extern int CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicySearchWander();
extern void AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicySearchWander(void* subobject, int value);
extern void AutoRegisterPathBuilderFactory_ctor_CombatPathingGoalPolicySearchWander(void* subobject, int value);
extern void AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicySearchWander(void* subobject);

extern char AutoRegisterCombatPathingRequestGeneric_vftable_70;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_71;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_CombatPathingGoalPolicySearchWander_CombatPath;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_72;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_73;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_74;

struct MultiBaseObject {
    void* vtable0;
    void* vtable1;
    void* vtable2;
    void* vtable3;
    void* vtable4;
    void* vtable5;
};

// Constructor of an object with several base sub-objects, each with its own vtable.
MultiBaseObject* AutoRegisterCombatPathingRequestGeneric_ctor_CombatPathingGoalPolicySearchWander(MultiBaseObject* object)
{
    AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicySearchWander(&object->vtable0, CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicySearchWander());
    AutoRegisterPathBuilderFactory_ctor_CombatPathingGoalPolicySearchWander(&object->vtable1, CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicySearchWander());
    AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicySearchWander(&object->vtable2);
    object->vtable0 = &AutoRegisterCombatPathingRequestGeneric_vftable_70;
    object->vtable1 = &AutoRegisterCombatPathingRequestGeneric_vftable_71;
    object->vtable2 = &AutoRegisterCombatPathingRequestGeneric_vftable_CombatPathingGoalPolicySearchWander_CombatPath;
    object->vtable3 = &AutoRegisterCombatPathingRequestGeneric_vftable_72;
    object->vtable4 = &AutoRegisterCombatPathingRequestGeneric_vftable_73;
    object->vtable5 = &AutoRegisterCombatPathingRequestGeneric_vftable_74;
    return object;
}
}   // namespace ns_AutoRegisterCombatPathingRequestGeneric_ctor_CombatPathingGoalPolicySearchWander

// @f4 0x1411a0520
namespace ns_AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyInvestigateLocation {

struct Part {
    void* vtable;
};

struct Request {
    Part part_00;
    Part part_08;
    Part part_10;
    Part part_18;
};

extern char AutoRegisterCombatPathingRequestGenericPath_vftable_57;
extern char AutoRegisterCombatPathingRequestGenericPath_vftable_58;
extern char AutoRegisterCombatPathingRequestGenericPath_vftable_59;
extern char AutoRegisterCombatPathingRequestGenericPath_vftable_60;

void AutoRegisterCombatObject_ctor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyInvestigateLocation(Part* part);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatBehaviorSearch(Part* part);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorSearch(Part* part);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorSearch(Part* part);

// Constructs the four sub-objects, then installs their vtables.
Request* AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyInvestigateLocation(Request* object)
{
    AutoRegisterCombatObject_ctor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyInvestigateLocation(&object->part_00);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatBehaviorSearch(&object->part_08);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorSearch(&object->part_10);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorSearch(&object->part_18);
    object->part_00.vtable = &AutoRegisterCombatPathingRequestGenericPath_vftable_57;
    object->part_08.vtable = &AutoRegisterCombatPathingRequestGenericPath_vftable_58;
    object->part_10.vtable = &AutoRegisterCombatPathingRequestGenericPath_vftable_59;
    object->part_18.vtable = &AutoRegisterCombatPathingRequestGenericPath_vftable_60;
    return object;
}
}   // namespace ns_AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyInvestigateLocation

// @f4 0x1411a05a0
namespace ns_AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicySearch {
struct AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicySearch_Object {
    void** vtable;
    void** firstBase;
    void** secondBase;
    void** thirdBase;
};

void AutoRegisterCombatObject_ctor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch(AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicySearch_Object* object);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch(void*** base);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorSearch_2(void*** base);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorSearch_2(void*** base);

extern void* AutoRegisterCombatPathingRequestGenericPath_vftable_49[];
extern void* AutoRegisterCombatPathingRequestGenericPath_vftable_50[];
extern void* AutoRegisterCombatPathingRequestGenericPath_vftable_51[];
extern void* AutoRegisterCombatPathingRequestGenericPath_vftable_52[];

// Constructor: runs the base constructors in order, then installs the final vtables.
AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicySearch_Object* AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicySearch(AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicySearch_Object* object)
{
    AutoRegisterCombatObject_ctor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch(object);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch(&object->firstBase);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorSearch_2(&object->secondBase);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorSearch_2(&object->thirdBase);
    object->vtable = AutoRegisterCombatPathingRequestGenericPath_vftable_49;
    object->firstBase = AutoRegisterCombatPathingRequestGenericPath_vftable_50;
    object->secondBase = AutoRegisterCombatPathingRequestGenericPath_vftable_51;
    object->thirdBase = AutoRegisterCombatPathingRequestGenericPath_vftable_52;
    return object;
}
}   // namespace ns_AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicySearch

// @f4 0x1411a0620
namespace ns_AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicySearchWander {

struct Part {
    void* vtable;
};

struct Request {
    Part part_00;
    Part part_08;
    Part part_10;
    Part part_18;
};

extern char AutoRegisterCombatPathingRequestGenericPath_vftable_53;
extern char AutoRegisterCombatPathingRequestGenericPath_vftable_54;
extern char AutoRegisterCombatPathingRequestGenericPath_vftable_55;
extern char AutoRegisterCombatPathingRequestGenericPath_vftable_56;

void AutoRegisterCombatObject_ctor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander(Part* part);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander(Part* part);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorSearch_3(Part* part);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorSearch_3(Part* part);

// Constructs the four sub-objects, then installs their vtables.
Request* AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicySearchWander(Request* object)
{
    AutoRegisterCombatObject_ctor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander(&object->part_00);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander(&object->part_08);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorSearch_3(&object->part_10);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorSearch_3(&object->part_18);
    object->part_00.vtable = &AutoRegisterCombatPathingRequestGenericPath_vftable_53;
    object->part_08.vtable = &AutoRegisterCombatPathingRequestGenericPath_vftable_54;
    object->part_10.vtable = &AutoRegisterCombatPathingRequestGenericPath_vftable_55;
    object->part_18.vtable = &AutoRegisterCombatPathingRequestGenericPath_vftable_56;
    return object;
}
}   // namespace ns_AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicySearchWander

// @f4 0x1411a06a0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorSearch {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationLocation;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyInvestigateLocation;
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
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, CombatObjectBase > {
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
class AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorSearch

// @f4 0x1411a06f0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorSearch_2 {
// AutoRegisterCreator<CombatPathT<...Search...>, ...>'s constructor: the AutoRegisterFactory base registers the
// object under its key in the combat object factory manager's creator map, then the derived vtable is installed.
// src: RTTI (??_7?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicySearch@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@6B@)

class CombatObjectBase;
class CombatCoveredPath;
class CombatPathingGoalPolicySearch;
class CombatPathingSearchPolicyStandard;
class CombatPathDestinationNone;

template <class T>
class CombatSharedPathT;

template <class Goal, class Search>
class CombatPathRequestGeneric;

template <class Path, class Request, class Destination>
class CombatPathT;

template <class Key, class Product, unsigned int Size>
class BSTCreateFactoryManager;


void* BSTSingletonImplicit_QInstance_CombatObjectBase();   // the factory manager singleton
void BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(void* map, const uint32_t& key, const void* const& creator);   // map insert

template <class Creator, class Manager>
class AutoRegisterFactory {
public:
    AutoRegisterFactory(const uint32_t& key)
    {
        BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(static_cast<char*>(BSTSingletonImplicit_QInstance_CombatObjectBase()) + 8, key, this);
    }
    virtual ~AutoRegisterFactory();
    virtual void* Create();
};

template <class T, class Manager>
struct AutoRegisterCreator : public AutoRegisterFactory<BSTDerivedCreator<T, CombatObjectBase>, Manager> {
    AutoRegisterCreator(const uint32_t& key) : AutoRegisterFactory<BSTDerivedCreator<T, CombatObjectBase>, Manager>(key)
    {
    }
    virtual ~AutoRegisterCreator();
};

template AutoRegisterCreator<
    CombatPathT<CombatSharedPathT<CombatCoveredPath>,
                CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>,
                CombatPathDestinationNone>,
    BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512> >::AutoRegisterCreator(const uint32_t& key);
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorSearch_2

// @f4 0x1411a0740  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorSearch_3 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationNone;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicySearchWander;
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
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase > {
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
class AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorSearch_3

// @f4 0x1411a0790  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorSearch {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationLocation;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyInvestigateLocation;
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
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, CombatObjectBase > {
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
class AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorSearch

// @f4 0x1411a07e0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationNone;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicySearch;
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
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase > {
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
class AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch

// @f4 0x1411a0830  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorSearch_2 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationNone;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicySearchWander;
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
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase > {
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
class AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorSearch_2

// @f4 0x1411a0880  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatCoveredPath_CombatBehaviorSearch {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationLocation;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyInvestigateLocation;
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
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, CombatObjectBase > {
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
class AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatCoveredPath_CombatBehaviorSearch

// @f4 0x1411a08d0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatCoveredPath_CombatPathingGoalPolicySearch_CombatPathDestinationNone {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationNone;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicySearch;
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
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase > {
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
class AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatCoveredPath_CombatPathingGoalPolicySearch_CombatPathDestinationNone

// @f4 0x1411a0920  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatCoveredPath_13[];
extern const void* const AutoRegisterCreator_vftable_CombatPathingGoalPolicySearchWander[];

struct FactoryManager {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();
// Register a creator under a name.
void BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(void* factories, const FixedString& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct LocalAutoRegisterCreator {
    const void* const* vftable;

    LocalAutoRegisterCreator* AutoRegisterCreator_ctor_CombatPathingGoalPolicySearchWander(const FixedString& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
LocalAutoRegisterCreator* LocalAutoRegisterCreator::AutoRegisterCreator_ctor_CombatPathingGoalPolicySearchWander(const FixedString& arIdentifier)
{
    vftable = AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatCoveredPath_13;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(BSTSingletonImplicit_QInstance_CombatObjectBase()->factories, arIdentifier, self);
    vftable = AutoRegisterCreator_vftable_CombatPathingGoalPolicySearchWander;
    return this;
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander

// @f4 0x1411a0970  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyInvestigateLocation {
struct AutoRegisterCreator_ctor_CombatPathingGoalPolicyInvestigateLocation_Registrar {
    void** vtable;
};

struct AutoRegisterCreator_ctor_CombatPathingGoalPolicyInvestigateLocation_Manager {
    uint8_t base[8];
    uint8_t factories[1];
};

AutoRegisterCreator_ctor_CombatPathingGoalPolicyInvestigateLocation_Manager* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(void* factories, uint64_t id, AutoRegisterCreator_ctor_CombatPathingGoalPolicyInvestigateLocation_Registrar** creator);

extern void* AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatPath_10[];
extern void* AutoRegisterCreator_vftable_CombatPathingGoalPolicyInvestigateLocation[];

// Constructor: registers this creator with the factory manager under the given id, then installs the final vtable.
AutoRegisterCreator_ctor_CombatPathingGoalPolicyInvestigateLocation_Registrar* AutoRegisterCreator_ctor_CombatPathingGoalPolicyInvestigateLocation(AutoRegisterCreator_ctor_CombatPathingGoalPolicyInvestigateLocation_Registrar* self, uint64_t arIdentifier)
{
    AutoRegisterCreator_ctor_CombatPathingGoalPolicyInvestigateLocation_Registrar* creator = self;
    self->vtable = AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatPath_10;
    BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(BSTSingletonImplicit_QInstance_CombatObjectBase()->factories, arIdentifier, &creator);
    self->vtable = AutoRegisterCreator_vftable_CombatPathingGoalPolicyInvestigateLocation;
    return self;
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyInvestigateLocation

// @f4 0x1411a09c0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatPath_CombatPathingGoalPolicySearch_CombatPathDestinationNone {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationNone;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicySearch;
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
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase > {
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
class AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPath_CombatPathingGoalPolicySearch_CombatPathDestinationNone

// @f4 0x1411a0a10  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatPath_CombatPathingGoalPolicySearchWander_CombatPathDestinationNone {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
template <class T0, class T1, class T2>
class CombatPathT;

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
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase > {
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
class AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPath_CombatPathingGoalPolicySearchWander_CombatPathDestinationNone

// @f4 0x1411a0a60  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatPathingRequestGeneric_CombatPathingGoalPolicyInvestigateLocation {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class CombatPathingGoalPolicyInvestigateLocation;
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
class AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard >, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > : public BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard >, BSPathingRequest > {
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
class AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard >, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard >, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathingRequestGeneric_CombatPathingGoalPolicyInvestigateLocation

// @f4 0x1411a0ab0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatPathingRequestGeneric_CombatPathingGoalPolicySearch {
// Vtable pointers in .rdata (AutoRegisterFactory temp, AutoRegisterCreator final) // src: PDB 1.10.155
extern void* AutoRegisterFactory_vftable_CombatPathingRequestGeneric_CombatPathingGoalPolicySearch;
extern void* AutoRegisterCreator_vftable_CombatPathingGoalPolicySearch;

// BSTSingletonImplicit QInstance // src: PDB 1.10.155
void* BSTSingletonImplicit_QInstance_BSPathingRequest();

// BSTScatterTableBase SetAtImpl // src: PDB 1.10.155
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(void* scatterTable, uint32_t* key, void** value);

// AutoRegisterCreator constructor // src: PDB 1.10.155
void* __fastcall AutoRegisterCreator_ctor_CombatPathingGoalPolicySearch(void* _this, uint32_t* arIdentifier)
{
    *(void**)_this = &AutoRegisterFactory_vftable_CombatPathingRequestGeneric_CombatPathingGoalPolicySearch;
    void* pThisLocal = _this;
    void* pFactory = BSTSingletonImplicit_QInstance_BSPathingRequest();
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2((char*)pFactory + 8, arIdentifier, &pThisLocal);
    *(void**)_this = &AutoRegisterCreator_vftable_CombatPathingGoalPolicySearch;
    return _this;
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathingRequestGeneric_CombatPathingGoalPolicySearch

// @f4 0x1411a0b00  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatPathingRequestGeneric_CombatPathingGoalPolicySearchWander {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class CombatPathingGoalPolicySearchWander;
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
class AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard >, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > : public BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard >, BSPathingRequest > {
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
class AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard >, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard >, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathingRequestGeneric_CombatPathingGoalPolicySearchWander

// @f4 0x1411a0b50  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatSearchLockData {
class BSPathingLockData;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class CombatSearchLockData;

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
    bool BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_PathingLockData_2(uint32_t& key, IBSTCreator<BSPathingLockData>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_BSPathingLockData();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatSearchLockData, BSPathingLockData >, BSTSmartPointerPathingFactoryManager<BSPathingLockData, 64 > > : public BSTDerivedCreator<CombatSearchLockData, BSPathingLockData > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<BSPathingLockData>* creator = this;
        BSTSingletonImplicit_QInstance_BSPathingLockData()->creators.BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_PathingLockData_2(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatSearchLockData, BSTSmartPointerPathingFactoryManager<BSPathingLockData, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatSearchLockData, BSPathingLockData >, BSTSmartPointerPathingFactoryManager<BSPathingLockData, 64 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatSearchLockData, BSTSmartPointerPathingFactoryManager<BSPathingLockData, 64 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatSearchLockData, BSPathingLockData >, BSTSmartPointerPathingFactoryManager<BSPathingLockData, 64 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatSearchLockData

// @f4 0x1411a0ba0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatBehaviorSearch {


template<class Key, class Base, unsigned Capacity> class BSTCreateFactoryManager;

typedef CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation,
                                 CombatPathingSearchPolicyStandard> InvestigateRequest;
typedef CombatPathT<CombatSharedPathT<CombatCoveredPath>, InvestigateRequest,
                    CombatPathDestinationLocation> InvestigatePath;
typedef BSTDerivedCreator<InvestigatePath, CombatObjectBase> InvestigateCreator;
typedef BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512> CombatPathFactory;

struct FactoryRegistry
{
    void* state;
    void* entries;
};

FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(void* entries, const uint32_t& key, void* const& creator);

template<class Creator, class Factory>
class AutoRegisterFactory
{
public:
    AutoRegisterFactory() {}
    virtual ~AutoRegisterFactory();

    AutoRegisterFactory* AutoRegisterFactory_ctor_CombatPathingGoalPolicyInvestigateLocation(const uint32_t& key);
};

template<>
AutoRegisterFactory<InvestigateCreator, CombatPathFactory>*
AutoRegisterFactory<InvestigateCreator, CombatPathFactory>::AutoRegisterFactory_ctor_CombatPathingGoalPolicyInvestigateLocation(const uint32_t& aIdentifier)
{
    this->AutoRegisterFactory::AutoRegisterFactory();
    void* creator = this;
    FactoryRegistry* registry = BSTSingletonImplicit_QInstance_CombatObjectBase();
    BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(&registry->entries, aIdentifier, creator);
    return this;
}
}   // namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatBehaviorSearch

// @f4 0x1411a0bf0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatBehaviorSearch_2 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationNone;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicySearch;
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
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatBehaviorSearch_2

// @f4 0x1411a0c40  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatBehaviorSearch_3 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationNone;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicySearchWander;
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
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatBehaviorSearch_3

// @f4 0x1411a0c90  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatBehaviorSearch_4 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationLocation;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyInvestigateLocation;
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
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatBehaviorSearch_4

// @f4 0x1411a0ce0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatBehaviorSearch_5 {
class CombatPath;


template<class Path> class CombatSharedPathT;
template<class Key, class Base, unsigned Capacity> class BSTCreateFactoryManager;

typedef CombatPathRequestGeneric<CombatPathingGoalPolicySearch,
                                 CombatPathingSearchPolicyStandard> SearchRequest;
typedef CombatPathT<CombatSharedPathT<CombatPath>, SearchRequest,
                    CombatPathDestinationNone> SearchPath;
typedef BSTDerivedCreator<SearchPath, CombatObjectBase> SearchCreator;
typedef BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512> CombatPathFactory;

struct FactoryRegistry
{
    void* state;
    void* entries;
};

FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(void* entries, const uint32_t& key, void* const& creator);

template<class Creator, class Factory>
class AutoRegisterFactory
{
public:
    AutoRegisterFactory() {}
    virtual ~AutoRegisterFactory();

    AutoRegisterFactory* AutoRegisterFactory_ctor_CombatPathingGoalPolicySearch(const uint32_t& key);
};

template<>
AutoRegisterFactory<SearchCreator, CombatPathFactory>*
AutoRegisterFactory<SearchCreator, CombatPathFactory>::AutoRegisterFactory_ctor_CombatPathingGoalPolicySearch(const uint32_t& aIdentifier)
{
    this->AutoRegisterFactory::AutoRegisterFactory();
    void* creator = this;
    FactoryRegistry* registry = BSTSingletonImplicit_QInstance_CombatObjectBase();
    BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(&registry->entries, aIdentifier, creator);
    return this;
}
}   // namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatBehaviorSearch_5

// @f4 0x1411a0d30  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatBehaviorSearch_6 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationNone;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicySearchWander;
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
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatBehaviorSearch_6

// @f4 0x1411a0d80  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatBehaviorSearch {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationLocation;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyInvestigateLocation;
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
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatBehaviorSearch

// @f4 0x1411a0dd0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatCoveredPath_CombatPathingGoalPolicySearch_CombatPathDestinationNone {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationNone;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicySearch;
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
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatCoveredPath_CombatPathingGoalPolicySearch_CombatPathDestinationNone

// @f4 0x1411a0e20  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatBehaviorSearch_2 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationNone;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicySearchWander;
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
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatBehaviorSearch_2

// @f4 0x1411a0e70  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatPath_CombatBehaviorSearch {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationLocation;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyInvestigateLocation;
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
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatPath_CombatBehaviorSearch

// @f4 0x1411a0ec0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatPath_CombatPathingGoalPolicySearch_CombatPathDestinationNone {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationNone;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicySearch;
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
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatPath_CombatPathingGoalPolicySearch_CombatPathDestinationNone

// @f4 0x1411a0f10  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatPath_CombatPathingGoalPolicySearchWander_CombatPathDestinationNone {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationNone;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicySearchWander;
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
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatPath_CombatPathingGoalPolicySearchWander_CombatPathDestinationNone

// @f4 0x1411a0f60  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatPathingRequestGeneric_CombatPathingGoalPolicyInvestigateLocation {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class CombatPathingGoalPolicyInvestigateLocation;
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
AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard >, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<BSPathingRequest>* creator = this;
    BSTSingletonImplicit_QInstance_BSPathingRequest()->creators.BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatPathingRequestGeneric_CombatPathingGoalPolicyInvestigateLocation

// @f4 0x1411a0fb0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatPathingRequestGeneric_CombatPathingGoalPolicySearch {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class CombatPathingGoalPolicySearch;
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
AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard >, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<BSPathingRequest>* creator = this;
    BSTSingletonImplicit_QInstance_BSPathingRequest()->creators.BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatPathingRequestGeneric_CombatPathingGoalPolicySearch

// @f4 0x1411a1000  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatPathingRequestGeneric_CombatPathingGoalPolicySearchWander {
struct WanderRequestFactory;
struct PathingFactoryTable;

struct PathingFactoryManager
{
    void* dispatch;
    PathingFactoryTable& GetTable();
};

extern const char AutoRegisterFactory_vftable_CombatPathingRequestGeneric_CombatPathingGoalPolicySearchWander;
PathingFactoryManager* BSTSingletonImplicit_QInstance_BSPathingRequest();
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(PathingFactoryTable* table, const uint32_t* requestType,
                   WanderRequestFactory* const* factory);

struct WanderRequestFactory
{
    const void* dispatch;
};

WanderRequestFactory* AutoRegisterFactory_ctor_CombatPathingGoalPolicySearchWander(WanderRequestFactory* factory,
                                   const uint32_t* aIdentifier)
{
    factory->dispatch = &AutoRegisterFactory_vftable_CombatPathingRequestGeneric_CombatPathingGoalPolicySearchWander;
    WanderRequestFactory* registeredFactory = factory;
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(&BSTSingletonImplicit_QInstance_BSPathingRequest()->GetTable(), aIdentifier, &registeredFactory);
    return factory;
}

inline PathingFactoryTable& PathingFactoryManager::GetTable()
{
    return *reinterpret_cast<PathingFactoryTable*>(this + 1);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatPathingRequestGeneric_CombatPathingGoalPolicySearchWander

// @f4 0x1411a1050  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatSearchLockData {
class BSPathingLockData;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class CombatSearchLockData;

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
    bool BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_PathingLockData_2(uint32_t& key, IBSTCreator<BSPathingLockData>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_BSPathingLockData();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatSearchLockData, BSPathingLockData >, BSTSmartPointerPathingFactoryManager<BSPathingLockData, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<BSPathingLockData>* creator = this;
    BSTSingletonImplicit_QInstance_BSPathingLockData()->creators.BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_PathingLockData_2(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatSearchLockData

// @f4 0x1411a10a0  bspathfinding/BSPathfind.h:553
namespace ns_AutoRegisterPathBuilderFactory_ctor_CombatPathingGoalPolicyInvestigateLocation {
// Template arguments of the factory (names from the RTTI of its vtable).
class CombatPathingGoalPolicyInvestigateLocation;
class CombatPathingSearchPolicyStandard;
class CombatPathingRequestBuilder;
template <class G, class S> class CombatPathingRequestGeneric;

// The key -> builder map of the path builder factory manager (a scatter table with inline storage).  src: reasoned name
struct PathBuilderFactoryMap
{
    uint32_t pad00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t grow;        // 0C
    void*    sentinel;    // 10

    void* GetEntries() { return *(void**)((char*)this + 0x618); }
};

// The path builder factory manager: the map sits at +8.  src: reasoned name
struct PathBuilderFactoryManager
{
    uint64_t              lock;  // 00
    PathBuilderFactoryMap map;   // 08
};

// An empty functor passed along to the insert.
struct PathBuilderFactoryMapInsertTag
{
};

PathBuilderFactoryManager* BSTSingletonImplicit_QInstance_IPathBuilderFactoryBase();                              // the manager singleton
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);        // BSCRC32 of a 32-bit key

inline uint32_t CalculatePathBuilderKeyHash(uint32_t key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}
bool BSTScatterTableKernel_SetAt_QuestPathingRequest_2(PathBuilderFactoryMap* map, void* entries, uint32_t hash, const uint32_t* key,
                   const void* const* factory, PathBuilderFactoryMapInsertTag* tag);  // tries to insert, false when full
void BSTScatterTableBase_Rehash_IPathBuilderFactoryBase(PathBuilderFactoryMap* map);                          // grows the table

// A path builder factory that adds itself to the factory manager when it is built.  src: RTTI
template <class Request, class Builder>
class AutoRegisterPathBuilderFactory
{
public:
    AutoRegisterPathBuilderFactory(uint32_t key);
    virtual ~AutoRegisterPathBuilderFactory();
};

template <class Request, class Builder>
AutoRegisterPathBuilderFactory<Request, Builder>::AutoRegisterPathBuilderFactory(uint32_t key)
{
    const void* factory = this;
    uint32_t id = key;
    PathBuilderFactoryMap* map = &BSTSingletonImplicit_QInstance_IPathBuilderFactoryBase()->map;
    uint32_t hash = CalculatePathBuilderKeyHash(id);
    PathBuilderFactoryMapInsertTag tag;
    while (!BSTScatterTableKernel_SetAt_QuestPathingRequest_2(map, map->GetEntries(), hash, &key, &factory, &tag))
        BSTScatterTableBase_Rehash_IPathBuilderFactoryBase(map);
}

// src: RTTI (vtable of AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<InvestigateLocation, Standard>, CombatPathingRequestBuilder>)
template AutoRegisterPathBuilderFactory<
    CombatPathingRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>,
    CombatPathingRequestBuilder>::AutoRegisterPathBuilderFactory(uint32_t key);
}   // namespace ns_AutoRegisterPathBuilderFactory_ctor_CombatPathingGoalPolicyInvestigateLocation

// @f4 0x1411a1160  bspathfinding/BSPathfind.h:553
namespace ns_AutoRegisterPathBuilderFactory_ctor_CombatPathingGoalPolicySearch {
class CombatPathingGoalPolicySearch;
class CombatPathingSearchPolicyStandard;
template <class T0, class T1>
class CombatPathingRequestGeneric;
class CombatPathingRequestBuilder;

char* BSTSingletonImplicit_QInstance_IPathBuilderFactoryBase();
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);
bool BSTScatterTableKernel_SetAt_QuestPathingRequest_2(char* registry, void* entries, unsigned int hash, unsigned int* key, void** factory, bool* inserted);
void BSTScatterTableBase_Rehash_IPathBuilderFactoryBase(char* registry);

// src: RTTI (AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, CombatPathingRequestBuilder>)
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

template AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, CombatPathingRequestBuilder>::AutoRegisterPathBuilderFactory(unsigned int);
}   // namespace ns_AutoRegisterPathBuilderFactory_ctor_CombatPathingGoalPolicySearch

// @f4 0x1411a1220  bspathfinding/BSPathfind.h:553
namespace ns_AutoRegisterPathBuilderFactory_ctor_CombatPathingGoalPolicySearchWander {
class CombatPathingGoalPolicySearchWander;
class CombatPathingSearchPolicyStandard;
template <class T0, class T1>
class CombatPathingRequestGeneric;
class CombatPathingRequestBuilder;

char* BSTSingletonImplicit_QInstance_IPathBuilderFactoryBase();
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);
bool BSTScatterTableKernel_SetAt_QuestPathingRequest_2(char* registry, void* entries, unsigned int hash, unsigned int* key, void** factory, bool* inserted);
void BSTScatterTableBase_Rehash_IPathBuilderFactoryBase(char* registry);

// src: RTTI (AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>, CombatPathingRequestBuilder>)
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

template AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>, CombatPathingRequestBuilder>::AutoRegisterPathBuilderFactory(unsigned int);
}   // namespace ns_AutoRegisterPathBuilderFactory_ctor_CombatPathingGoalPolicySearchWander

// @f4 0x1411a12e0  bspathfinding/bstpathingfactory.h:127
namespace ns_AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyInvestigateLocation {
extern const uint8_t AutoRegisterFactory_vftable_CombatPathingRequestGeneric_CombatPathingGoalPolicyInvestigateLocation;
extern const uint8_t AutoRegisterSmartPtrDerivedPathingType_vftable_CombatPathingGoalPolicyInvestigateLocation;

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
Factory* AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyInvestigateLocation(Factory* factory, uint32_t aiIdentifier)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = aiIdentifier;
    factory->vtable = &AutoRegisterFactory_vftable_CombatPathingRequestGeneric_CombatPathingGoalPolicyInvestigateLocation;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_BSPathingRequest()->manager;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_QuestPathingRequest(manager, manager->registry, bucket, &aiIdentifier, &owner, &inserted)) {
        BSTScatterTableBase_Rehash_BSPathingRequest_64(manager);
    }
    factory->vtable = &AutoRegisterSmartPtrDerivedPathingType_vftable_CombatPathingGoalPolicyInvestigateLocation;
    return factory;
}
}   // namespace ns_AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyInvestigateLocation

// @f4 0x1411a13a0  bspathfinding/bstpathingfactory.h:127
namespace ns_AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicySearch {
extern const uint8_t AutoRegisterFactory_vftable_CombatPathingRequestGeneric_CombatPathingGoalPolicySearch;
extern const uint8_t AutoRegisterSmartPtrDerivedPathingType_vftable_CombatPathingGoalPolicySearch;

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
Factory* AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicySearch(Factory* factory, uint32_t aiIdentifier)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = aiIdentifier;
    factory->vtable = &AutoRegisterFactory_vftable_CombatPathingRequestGeneric_CombatPathingGoalPolicySearch;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_BSPathingRequest()->manager;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_QuestPathingRequest(manager, manager->registry, bucket, &aiIdentifier, &owner, &inserted)) {
        BSTScatterTableBase_Rehash_BSPathingRequest_64(manager);
    }
    factory->vtable = &AutoRegisterSmartPtrDerivedPathingType_vftable_CombatPathingGoalPolicySearch;
    return factory;
}
}   // namespace ns_AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicySearch

// @f4 0x1411a1460  bspathfinding/bstpathingfactory.h:127
namespace ns_AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicySearchWander {
extern const uint8_t AutoRegisterFactory_vftable_CombatPathingRequestGeneric_CombatPathingGoalPolicySearchWander;
extern const uint8_t AutoRegisterSmartPtrDerivedPathingType_vftable_CombatPathingGoalPolicySearchWander;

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
Factory* AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicySearchWander(Factory* factory, uint32_t aiIdentifier)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = aiIdentifier;
    factory->vtable = &AutoRegisterFactory_vftable_CombatPathingRequestGeneric_CombatPathingGoalPolicySearchWander;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_BSPathingRequest()->manager;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_QuestPathingRequest(manager, manager->registry, bucket, &aiIdentifier, &owner, &inserted)) {
        BSTScatterTableBase_Rehash_BSPathingRequest_64(manager);
    }
    factory->vtable = &AutoRegisterSmartPtrDerivedPathingType_vftable_CombatPathingGoalPolicySearchWander;
    return factory;
}
}   // namespace ns_AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicySearchWander

// @f4 0x1411a16c0
namespace ns_CombatBehaviorContext_CombatBehaviorContextSearch_ctor {
void CombatStaticBlackboard_ctor_CombatBehaviorContextSearch(void* apThis);

void* CombatBehaviorContext_CombatBehaviorContextSearch_ctor(void* apThis)
{
	CombatStaticBlackboard_ctor_CombatBehaviorContextSearch(apThis);
	return apThis;
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextSearch_ctor

// @f4 0x1411a17d0
namespace ns_CombatBehaviorStaticBlackboard_ctor_CombatBehaviorContextSearch {
void CombatStaticBlackboard_ctor_CombatBehaviorContextSearch(void* apThis);

void* CombatBehaviorStaticBlackboard_ctor_CombatBehaviorContextSearch(void* apThis)
{
	CombatStaticBlackboard_ctor_CombatBehaviorContextSearch(apThis);
	return apThis;
}
}   // namespace ns_CombatBehaviorStaticBlackboard_ctor_CombatBehaviorContextSearch

// @f4 0x1411a17f0  game/ai/combat/CombatBehaviorTreeNode.h:224
namespace ns_CombatBehaviorTreeConditionalNode_ctor_CombatBehaviorContextSearch {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x20];
	unsigned __int64 u28;
	unsigned __int64 u30;
	unsigned char u38;
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

extern void* CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorContextSearch[];
void CombatBehaviorTreeNode_ctor();

Object* CombatBehaviorTreeConditionalNode_ctor_CombatBehaviorContextSearch(Object* apThis, Arg1* arCondition, unsigned char abFail)
{
	CombatBehaviorTreeNode_ctor();
	apThis->pVtable = CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorContextSearch;
	apThis->u28 = arCondition->u0;
	apThis->u30 = arCondition->u8;
	apThis->u38 = (unsigned char)((unsigned char)abFail);
	return apThis;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_ctor_CombatBehaviorContextSearch

// @f4 0x1411a1840  game/ai/combat/CombatBehaviorTreeNode.h:224
namespace ns_CombatBehaviorTreeConditionalNode_ctor_Actor_ActorState {
// Vtable of the conditional behaviour node.  src: reasoned name
extern "C" char CombatBehaviorTreeConditionalNode_vftable_Actor_ActorState[];

// Base constructor of the behaviour node.  src: reasoned name
void CombatBehaviorTreeNode_ctor(void* self);

// Conditional node in a combat behaviour tree.  src: reasoned name
struct CombatBehaviorTreeConditionalNode {
    void** vtable;      // +0
    char pad008[0x20];
    void* expression;   // +0x28
    uint8_t negate;     // +0x30
};

// Builds a conditional node from the given expression.  src: reasoned name
CombatBehaviorTreeConditionalNode* CombatBehaviorTreeConditionalNode_ctor_Actor_ActorState(CombatBehaviorTreeConditionalNode* self,
                                                 void** arCondition, bool abFail)
{
    CombatBehaviorTreeNode_ctor(self);
    self->vtable = (void**)CombatBehaviorTreeConditionalNode_vftable_Actor_ActorState;
    self->expression = *arCondition;
    self->negate = abFail;
    return self;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_ctor_Actor_ActorState

// @f4 0x1411a1890  game/ai/combat/CombatBehaviorTreeNode.h:224
namespace ns_CombatBehaviorTreeConditionalNode_ctor_CombatGroup {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x20];
	unsigned __int64 u28;
	unsigned __int64 u30;
	unsigned char u38;
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

extern void* CombatBehaviorTreeConditionalNode_vftable_CombatGroup[];
void CombatBehaviorTreeNode_ctor();

Object* CombatBehaviorTreeConditionalNode_ctor_CombatGroup(Object* apThis, Arg1* arCondition, unsigned char abFail)
{
	CombatBehaviorTreeNode_ctor();
	apThis->pVtable = CombatBehaviorTreeConditionalNode_vftable_CombatGroup;
	apThis->u28 = arCondition->u0;
	apThis->u30 = arCondition->u8;
	apThis->u38 = (unsigned char)((unsigned char)abFail);
	return apThis;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_ctor_CombatGroup

// @f4 0x1411a18e0
namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextSearch_ctor {
// Base constructor of the object.
void CombatBehaviorTreeNode_ctor(ConstructedObject* object);

extern const char CombatBehaviorTreeCreateContextNode_CombatBehaviorContextSearch_vftable;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* CombatBehaviorTreeCreateContextNode_CombatBehaviorContextSearch_ctor(ConstructedObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &CombatBehaviorTreeCreateContextNode_CombatBehaviorContextSearch_vftable;
    return object;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextSearch_ctor

// @f4 0x1411a1910  game/ai/combat/CombatBehaviorTreeNode.h:209
namespace ns_CombatBehaviorTreeNodeExecuteFunction_ctor_CombatBehaviorContextSearch {
struct Object
{
	void** pVtable;
	char pad08[0x20];
	unsigned __int64 u28;
	unsigned __int64 u30;
};

struct Source
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

void CombatBehaviorTreeNode_ctor(Object* apThis, Source* apOther);
extern void* CombatBehaviorTreeNodeExecuteFunction_vftable_CombatBehaviorContextSearch[];

Object* CombatBehaviorTreeNodeExecuteFunction_ctor_CombatBehaviorContextSearch(Object* apThis, Source* arFunc)
{
	CombatBehaviorTreeNode_ctor(apThis, arFunc);
	apThis->pVtable = CombatBehaviorTreeNodeExecuteFunction_vftable_CombatBehaviorContextSearch;
	apThis->u28 = arFunc->u0;
	apThis->u30 = arFunc->u8;
	return apThis;
}
}   // namespace ns_CombatBehaviorTreeNodeExecuteFunction_ctor_CombatBehaviorContextSearch

// @f4 0x1411a1950  game/ai/combat/CombatBehaviorTreeNode.h:110
namespace ns_CombatBehaviorTreeNodeObject1_ctor_CombatBehaviorFunc2 {
struct Object
{
	void** pVtable;
	char pad08[0x20];
	unsigned __int64 u28;
	unsigned __int64 u30;
};

struct Source
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

void CombatBehaviorTreeNode_ctor(Object* apThis, Source* apOther);
extern void* CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorFunc2[];

Object* CombatBehaviorTreeNodeObject1_ctor_CombatBehaviorFunc2(Object* apThis, Source* arData1)
{
	CombatBehaviorTreeNode_ctor(apThis, arData1);
	apThis->pVtable = CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorFunc2;
	apThis->u28 = arData1->u0;
	apThis->u30 = arData1->u8;
	return apThis;
}
}   // namespace ns_CombatBehaviorTreeNodeObject1_ctor_CombatBehaviorFunc2

// @f4 0x1411a1990  game/ai/combat/CombatBehaviorTreeNode.h:110
namespace ns_CombatBehaviorTreeNodeObject1_ctor_CombatBehaviorSearch {
// CombatBehaviorTreeNodeObject1<T, float>: a behavior tree node object holding one float argument.  src: RTTI CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float>
struct CombatBehaviorTreeNodeObject1_CombatBehaviorSearch_CombatSearchLocationPRIORITY {
    const void* const* vtable;
    uint8_t node[0x20];
    float arg1;
};

// vtable of CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float> (src: RTTI)
extern const void* const CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorSearch[];
// CombatBehaviorTreeNode base constructor
void CombatBehaviorTreeNode_ctor(void* node);

// src: RTTI: constructor of CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float> (base node, own vtable, the float argument)
CombatBehaviorTreeNodeObject1_CombatBehaviorSearch_CombatSearchLocationPRIORITY* ConstructCombatBehaviorTreeNodeObject1_CombatBehaviorSearch_CombatSearchLocationPRIORITY(CombatBehaviorTreeNodeObject1_CombatBehaviorSearch_CombatSearchLocationPRIORITY* object, const float& arData1)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorSearch;
    object->arg1 = arData1;
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject1_ctor_CombatBehaviorSearch

// @f4 0x1411a19d0  game/ai/combat/CombatBehaviorTreeNode.h:110
namespace ns_CombatBehaviorTreeNodeObject1_ctor_CombatBehaviorSearchCenter {
// CombatBehaviorTreeNodeObject1<T, float>: a behavior tree node object holding one float argument.  src: RTTI CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float>
struct CombatBehaviorTreeNodeObject1_CombatBehaviorSearchCenter_CombatSearchLocationPRIORITY {
    const void* const* vtable;
    uint8_t node[0x20];
    float arg1;
};

// vtable of CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float> (src: RTTI)
extern const void* const CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorSearchCenter[];
// CombatBehaviorTreeNode base constructor
void CombatBehaviorTreeNode_ctor(void* node);

// src: RTTI: constructor of CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float> (base node, own vtable, the float argument)
CombatBehaviorTreeNodeObject1_CombatBehaviorSearchCenter_CombatSearchLocationPRIORITY* ConstructCombatBehaviorTreeNodeObject1_CombatBehaviorSearchCenter_CombatSearchLocationPRIORITY(CombatBehaviorTreeNodeObject1_CombatBehaviorSearchCenter_CombatSearchLocationPRIORITY* object, const float& arData1)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorSearchCenter;
    object->arg1 = arData1;
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject1_ctor_CombatBehaviorSearchCenter

// @f4 0x1411a1a10  game/ai/combat/CombatBehaviorTreeNode.h:110
namespace ns_CombatBehaviorTreeNodeObject1_ctor_CombatBehaviorSearchInvestigateFromCover {
class CombatBehaviorSearchInvestigateFromCover;

// src: RTTI


typedef CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(SettingT<GameSettingCollection>*), SettingT<GameSettingCollection>*> >
    LocalExpression;

// src: RTTI
template <class Behavior, class Expression>
class CombatBehaviorTreeNodeObject1
{
public:
    CombatBehaviorTreeNodeObject1() {}
    virtual ~CombatBehaviorTreeNodeObject1() {}

    CombatBehaviorTreeNodeObject1* CombatBehaviorTreeNodeObject1_ctor_CombatBehaviorSearchInvestigateFromCover(const Expression& expression);

    uint8_t    unk08[0x20];
    Expression expression; // 0x28
};

typedef CombatBehaviorTreeNodeObject1<CombatBehaviorSearchInvestigateFromCover, LocalExpression> Node;

void CombatBehaviorTreeNode_ctor(Node* node); // base class constructor

// Constructor: builds the base, then copies the expression.
template <>
Node* Node::CombatBehaviorTreeNodeObject1_ctor_CombatBehaviorSearchInvestigateFromCover(const LocalExpression& arData1)
{
    CombatBehaviorTreeNode_ctor(this);
    this->Node::CombatBehaviorTreeNodeObject1();
    this->expression = arData1;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObject1_ctor_CombatBehaviorSearchInvestigateFromCover

// @f4 0x1411a1a50  game/ai/combat/CombatBehaviorTreeNode.h:110
namespace ns_CombatBehaviorTreeNodeObject1_ctor_CombatBehaviorSearchLocation {
// CombatBehaviorTreeNodeObject1<T, float>: a behavior tree node object holding one float argument.  src: RTTI CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float>
struct CombatBehaviorTreeNodeObject1_CombatBehaviorSearchLocation_CombatSearchLocationPRIORITY {
    const void* const* vtable;
    uint8_t node[0x20];
    float arg1;
};

// vtable of CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float> (src: RTTI)
extern const void* const CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorSearchLocation[];
// CombatBehaviorTreeNode base constructor
void CombatBehaviorTreeNode_ctor(void* node);

// src: RTTI: constructor of CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float> (base node, own vtable, the float argument)
CombatBehaviorTreeNodeObject1_CombatBehaviorSearchLocation_CombatSearchLocationPRIORITY* ConstructCombatBehaviorTreeNodeObject1_CombatBehaviorSearchLocation_CombatSearchLocationPRIORITY(CombatBehaviorTreeNodeObject1_CombatBehaviorSearchLocation_CombatSearchLocationPRIORITY* object, const float& arData1)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorSearchLocation;
    object->arg1 = arData1;
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject1_ctor_CombatBehaviorSearchLocation

// @f4 0x1411a1a90  game/ai/combat/CombatBehaviorTreeNode.h:110
namespace ns_CombatBehaviorTreeNodeObject1_ctor_CombatBehaviorSearchWander {
// CombatBehaviorTreeNodeObject1<T, float>: a behavior tree node object holding one float argument.  src: RTTI CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float>
struct CombatBehaviorTreeNodeObject1_CombatBehaviorSearchWander_CombatSearchLocationPRIORITY {
    const void* const* vtable;
    uint8_t node[0x20];
    float arg1;
};

// vtable of CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float> (src: RTTI)
extern const void* const CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorSearchWander[];
// CombatBehaviorTreeNode base constructor
void CombatBehaviorTreeNode_ctor(void* node);

// src: RTTI: constructor of CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float> (base node, own vtable, the float argument)
CombatBehaviorTreeNodeObject1_CombatBehaviorSearchWander_CombatSearchLocationPRIORITY* ConstructCombatBehaviorTreeNodeObject1_CombatBehaviorSearchWander_CombatSearchLocationPRIORITY(CombatBehaviorTreeNodeObject1_CombatBehaviorSearchWander_CombatSearchLocationPRIORITY* object, const float& arData1)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorSearchWander;
    object->arg1 = arData1;
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject1_ctor_CombatBehaviorSearchWander

// @f4 0x1411a1ad0
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorSearchInvestigateDoor_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObject_CombatBehaviorSearchInvestigateDoor_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObject_CombatBehaviorSearchInvestigateDoor_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObject_CombatBehaviorSearchInvestigateDoor_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObject_CombatBehaviorSearchInvestigateDoor_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorSearchInvestigateDoor_ctor

// @f4 0x1411a1b00
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorSearchTakeCover_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObject_CombatBehaviorSearchTakeCover_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObject_CombatBehaviorSearchTakeCover_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObject_CombatBehaviorSearchTakeCover_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObject_CombatBehaviorSearchTakeCover_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorSearchTakeCover_ctor

// @f4 0x1411a1b30
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearch_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearch_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearch_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearch_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearch_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearch_ctor

// @f4 0x1411a1b60
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchCenter_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchCenter_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchCenter_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchCenter_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchCenter_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchCenter_ctor

// @f4 0x1411a1b90
namespace ns_CombatBehaviorTreeNodeObjectBase_ctor_CombatBehaviorSearchInvestigateDoor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObjectBase_vftable_CombatBehaviorSearchInvestigateDoor[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_ctor_CombatBehaviorSearchInvestigateDoor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_ctor_CombatBehaviorSearchInvestigateDoor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObjectBase_vftable_CombatBehaviorSearchInvestigateDoor;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_ctor_CombatBehaviorSearchInvestigateDoor

// @f4 0x1411a1bc0
namespace ns_CombatBehaviorTreeNodeObjectBase_ctor_CombatBehaviorSearchInvestigateFromCover {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObjectBase_vftable_CombatBehaviorSearchInvestigateFromCover[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_ctor_CombatBehaviorSearchInvestigateFromCover();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_ctor_CombatBehaviorSearchInvestigateFromCover()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObjectBase_vftable_CombatBehaviorSearchInvestigateFromCover;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_ctor_CombatBehaviorSearchInvestigateFromCover

// @f4 0x1411a1bf0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchLocation_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchLocation_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchLocation_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchLocation_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchLocation_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchLocation_ctor

// @f4 0x1411a1c20
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchTakeCover_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchTakeCover_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchTakeCover_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchTakeCover_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchTakeCover_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchTakeCover_ctor

// @f4 0x1411a1c50
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchWander_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchWander_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchWander_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchWander_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchWander_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchWander_ctor

// @f4 0x1411a1c80  game/ai/combat/CombatBehaviorTreeNode.h:179
namespace ns_CombatBehaviorTreeNodeUpdateFunction_ctor {
extern void* CombatBehaviorTreeNodeUpdateFunction_vftable[];
void CombatBehaviorTreeNode_ctor(void* apThis);

void** CombatBehaviorTreeNodeUpdateFunction_ctor(void** apThis, void* const* arFunc)
{
	CombatBehaviorTreeNode_ctor(apThis);
	*apThis = CombatBehaviorTreeNodeUpdateFunction_vftable;
	apThis[5] = *arFunc;
	return apThis;
}
}   // namespace ns_CombatBehaviorTreeNodeUpdateFunction_ctor

// @f4 0x1411a1cf0  game/ai/combat/CombatPathBuilder.inl:203
namespace ns_CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyInvestigateLocation_CombatPathingSearchPolicyTunnel {
struct Object;
struct Object2;
struct CombatPathingRequest;
struct CombatNavmeshSearch;
struct Object5;

struct Object
{
    void* m0;
    uint8_t pad8[0x168];
    CombatPathingRequest* m170;
    uint8_t pad178[0x50];
    int m1c8;
    uint8_t pad1cc[0x4u];
    CombatNavmeshSearch* m1d0;
    void* m1d8;
    void* m1e0;
    uint8_t pad1e8[0x28];
    unsigned char m210;
};

struct Object2
{
    Object5* m0;
    void* m8;
    int m10;
    unsigned char m14;
    uint8_t pad15[0x3];
    float m18;
    unsigned char m1c;
};

struct CombatPathingRequest
{
    virtual void vf0();
    virtual void GetType();
    virtual void CopyTo();
    virtual void Write();
    virtual void Read();
    virtual void CheckValid();
    virtual void PrintDebugText();
    virtual void UpdateRequest();
    virtual unsigned char SetupSearch(void*);
};

struct CombatNavmeshSearch
{
    char pad0[0x170];
    CombatPathingRequest* spRequest;
};

struct Object5
{
    uint8_t pad0[0x170];
    void* m170;
};

extern "C" unsigned char CombatNavmeshSearchT_vftable_CombatPathingGoalPolicyInvestigateLocation[];
float CombatTunnelPathController_CalculateTunnelCost(void*);
void* CombatCoverSearch_SetRequest(void*, void*);
void* CombatNavmeshSearch_ctor(void*);
void* CombatPathingGoalPolicyLocation_SetupGoal(void*, void*);
void* CombatPathingSearchPolicyStandard_Setup_CombatNavmeshSearch(Object2*, void*);

void* CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyInvestigateLocation_CombatPathingSearchPolicyTunnel(Object* apArg1)
{
    CombatNavmeshSearch_ctor(apArg1);
    apArg1->m1d0 = 0;
    apArg1->m1d8 = 0;
    apArg1->m1e0 = 0;
    Object2* sub = (Object2*)&apArg1->m210;
    sub->m0 = 0;
    sub->m8 = 0;
    sub->m14 = 0;
    sub->m18 = 0.0f;
    sub->m1c = 0;
    sub->m10 = 0x10000;
    CombatPathingRequest* value3 = apArg1->m170;
    apArg1->m0 = CombatNavmeshSearchT_vftable_CombatPathingGoalPolicyInvestigateLocation;
    unsigned char result2 = value3->SetupSearch(apArg1);
    if (!result2)
    {
        apArg1->m1c8 = 2;
    }
    void* value5 = apArg1->m1d8;
    (&apArg1->m1d0)[0] = (CombatNavmeshSearch *)(apArg1);
    CombatCoverSearch_SetRequest(value5, apArg1->m170);
    CombatNavmeshSearch* value7 = apArg1->m1d0;
    (&apArg1->m1e0)[0] = apArg1;
    CombatPathingGoalPolicyLocation_SetupGoal(&apArg1->m1e0, value7->spRequest);
    CombatPathingSearchPolicyStandard_Setup_CombatNavmeshSearch(sub, apArg1);
    float result6;
    auto t1 = sub->m0->m170;
    result6 = CombatTunnelPathController_CalculateTunnelCost(t1);
    (&sub->m1c)[0] = 0;
    (&sub->m18)[0] = result6;
    return apArg1;
}
}   // namespace ns_CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyInvestigateLocation_CombatPathingSearchPolicyTunnel

// @f4 0x1411a1f90  game/ai/combat/CombatPathBuilder.inl:203
namespace ns_CombatNavmeshSearchT_ctor_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyStandard {
class CombatPathingRequest;
class CombatNavmeshSearch;

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};

class CombatPathingRequest
{
public:
    virtual void V00() {}
    virtual void V01() {}
    virtual void V02() {}
    virtual void V03() {}
    virtual void V04() {}
    virtual void V05() {}
    virtual void V06() {}
    virtual void V07() {}
    virtual bool V08(CombatNavmeshSearch* search) { return false; }
};

class CombatNavmeshSearch
{
public:
    CombatNavmeshSearch(
        CombatPathBuilder* apBuilder,
        const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest);
    virtual void V00() {}

    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    CombatPathingRequest* unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint32_t unk1c8;
    uint32_t unk1cc;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* arrayBase);

struct CombatGoalNodeArray
{
    CombatGoalNodeArray()
    {
        BSTArrayHeapAllocator_ctor(&alloc);
        BSTArrayBase_ctor(&base);
    }
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

class CombatPathingGoalPolicySearch
{
public:
    CombatPathingGoalPolicySearch()
        : unk00(0)
        , unk08(0)
        , unk10(0)
        , arr()
        , unk48(0)
    {
    }

    void Setup(CombatNavmeshSearch* search);

    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    CombatGoalNodeArray arr;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
};

class CombatPathingSearchPolicyStandard
{
public:
    CombatPathingSearchPolicyStandard()
        : unk00(0)
        , unk08(0)
        , unk10(0)
        , unk12(1)
        , unk14(false)
    {
    }

    void Setup(CombatNavmeshSearch* search);

    uint64_t unk00;
    uint64_t unk08;
    uint16_t unk10;
    uint16_t unk12;
    bool unk14;
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT
    : public CombatNavmeshSearch
    , public GoalPolicy
    , public SearchPolicy
{
public:
    CombatNavmeshSearchT(
        CombatPathBuilder* apBuilder,
        const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest);
};

// src: PC_PDB_2019 0x1411a1f90
template <class GoalPolicy, class SearchPolicy>
CombatNavmeshSearchT<GoalPolicy, SearchPolicy>::CombatNavmeshSearchT(
    CombatPathBuilder* apBuilder,
    const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest)
    : CombatNavmeshSearch(apBuilder, arspRequest)
{
    if (!this->unk170->V08(this))
    {
        this->unk1c8 = 2;
    }
    GoalPolicy::Setup(this);
    SearchPolicy::Setup(this);
}

template class CombatNavmeshSearchT<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>;
}   // namespace ns_CombatNavmeshSearchT_ctor_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyStandard

// @f4 0x1411a2110  game/ai/combat/CombatPathBuilder.inl:203
namespace ns_CombatNavmeshSearchT_ctor_CombatPathingGoalPolicySearchWander_CombatPathingSearchPolicyStandard {
// CombatNavmeshSearchT<CombatPathingGoalPolicySearchWander,
// CombatPathingSearchPolicyStandard>::CombatNavmeshSearchT  // src: PDB 1.10.155
// Constructor: builds the base search, resets both policies and lets the
// request set the search up.

extern const unsigned char CombatNavmeshSearchT_vftable_CombatPathingGoalPolicySearchWander[];  // vtable of the search
extern void CombatNavmeshSearch_ctor(void* apSearch, void* apBuilder, const void* arspRequest);
extern void CombatPathingGoalPolicySearchWander_Setup(void* apPolicy, void* apSearch);
extern void CombatPathingSearchPolicyStandard_Setup_CombatNavmeshSearch(void* apPolicy, void* apSearch);

struct CombatNavmeshSearchT;
struct CombatPathingRequest;   // src: PDB 1.10.155

struct CombatPathingRequest  // src: PDB 1.10.155
{
  virtual ~CombatPathingRequest();
  virtual unsigned int GetType();
  virtual void CopyTo(void* apTarget);
  virtual void Write(void* apWriter);
  virtual void Read(void* apReader);
  virtual void CheckValid();
  virtual void PrintDebugText(void* apText);
  virtual bool UpdateRequest();
  virtual bool SetupSearch(CombatNavmeshSearchT* apSearch);
};

struct NodeArrayT : BSTArrayHeapAllocator, BSTArrayBase
{
};

struct EdgeArrayT : BSTArrayHeapAllocator, BSTArrayBase
{
};

struct AStarSearchBase
{
  const void* __vftable;  // 00
  char unk008[0x160];     // 08
};

struct CombatNavmeshSearch : AStarSearchBase  // src: PDB 1.10.155
{
  CombatPathBuilder* pBuilder;      // 168
  CombatPathingRequest* spRequest;  // 170
  NodeArrayT NodeArray;             // 178
  EdgeArrayT LinkArray;             // 190
  NodeArrayT WaypointArray;         // 1a8
  const void* pAlternateGoalNode;   // 1c0
  int eState;                       // 1c8
};


struct CombatPathingGoalPolicySearchWander : CombatPathingGoalPolicy  // src: PDB 1.10.155
{
  unsigned int hActor;         // 08
  BSPathingLOSGridMap* spLOSGridMap;          // 10
  float WanderLocation[3];     // 18
  int unk24;                   // 24
  BSPathingLOSMap* spLOSMap;              // 28
};


struct CombatPathingSearchPolicyStandard : CombatPathingSearchPolicy  // src: PDB 1.10.155
{
  CombatPathingRequest* pRequest;         // 08
  bool bBackwardSearch;   // 10
  bool bLargeActor;       // 11
  bool bCanWalk;          // 12
  bool bCanSwim;          // 13
  bool bCanFloat;         // 14
};

struct CombatNavmeshSearchT : CombatNavmeshSearch
{
  CombatPathingGoalPolicySearchWander GoalPolicy;  // 1d0
  CombatPathingSearchPolicyStandard SearchPolicy;  // 200

  CombatNavmeshSearchT* CombatNavmeshSearchT_ctor_CombatPathingGoalPolicySearchWander_CombatPathingSearchPolicyStandard(CombatPathBuilder* apBuilder, const void* arspRequest);
};

CombatNavmeshSearchT* CombatNavmeshSearchT::CombatNavmeshSearchT_ctor_CombatPathingGoalPolicySearchWander_CombatPathingSearchPolicyStandard(CombatPathBuilder* apBuilder,
                                                          const void* arspRequest)
{
  CombatNavmeshSearch_ctor(this, apBuilder, arspRequest);

  CombatPathingSearchPolicyStandard* pPolicy = &this->SearchPolicy;

  this->GoalPolicy.pSearch = nullptr;
  this->GoalPolicy.hActor = 0;
  this->GoalPolicy.spLOSGridMap = nullptr;
  this->GoalPolicy.spLOSMap = nullptr;

  pPolicy->pSearch = nullptr;
  pPolicy->pRequest = nullptr;
  pPolicy->bBackwardSearch = false;
  pPolicy->bLargeActor = false;
  pPolicy->bCanWalk = true;
  pPolicy->bCanSwim = false;
  pPolicy->bCanFloat = false;

  CombatPathingRequest* pPtr = this->spRequest;
  this->__vftable = CombatNavmeshSearchT_vftable_CombatPathingGoalPolicySearchWander;
  if (!pPtr->SetupSearch(this))
    this->eState = 2;

  CombatPathingGoalPolicySearchWander_Setup(&this->GoalPolicy, this);
  CombatPathingSearchPolicyStandard_Setup_CombatNavmeshSearch(pPolicy, this);
  return this;
}
}   // namespace ns_CombatNavmeshSearchT_ctor_CombatPathingGoalPolicySearchWander_CombatPathingSearchPolicyStandard

// @f4 0x1411a21c0  game/ai/combat/CombatTunnelPath.inl:96
namespace ns_CombatNavmeshSearchTunnel_ctor_CombatPathingGoalPolicyInvestigateLocation {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatNavmeshSearchTunnel_vftable_CombatPathingGoalPolicyInvestigateLocation[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatNavmeshSearchTunnel_ctor_CombatPathingGoalPolicyInvestigateLocation();
};
// Base class constructor.
void CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyInvestigateLocation_CombatPathingSearchPolicyTunnel(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatNavmeshSearchTunnel_ctor_CombatPathingGoalPolicyInvestigateLocation()
{
    CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyInvestigateLocation_CombatPathingSearchPolicyTunnel(this);
    vftable = CombatNavmeshSearchTunnel_vftable_CombatPathingGoalPolicyInvestigateLocation;
    return this;
}
}   // namespace ns_CombatNavmeshSearchTunnel_ctor_CombatPathingGoalPolicyInvestigateLocation

// @f4 0x1411a21f0  game/ai/combat/CombatTunnelPath.inl:96
namespace ns_CombatNavmeshSearchTunnel_ctor_CombatPathingGoalPolicySearch {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatNavmeshSearchTunnel_vftable_CombatPathingGoalPolicySearch[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatNavmeshSearchTunnel_ctor_CombatPathingGoalPolicySearch();
};
// Base class constructor.
void CombatNavmeshSearchT_ctor_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyTunnel(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatNavmeshSearchTunnel_ctor_CombatPathingGoalPolicySearch()
{
    CombatNavmeshSearchT_ctor_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyTunnel(this);
    vftable = CombatNavmeshSearchTunnel_vftable_CombatPathingGoalPolicySearch;
    return this;
}
}   // namespace ns_CombatNavmeshSearchTunnel_ctor_CombatPathingGoalPolicySearch

// @f4 0x1411a2220  game/ai/combat/CombatTunnelPath.inl:96
namespace ns_CombatNavmeshSearchTunnel_ctor_CombatPathingGoalPolicySearchWander {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatNavmeshSearchTunnel_vftable_CombatPathingGoalPolicySearchWander[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatNavmeshSearchTunnel_ctor_CombatPathingGoalPolicySearchWander();
};
// Base class constructor.
void CombatNavmeshSearchT_ctor_CombatPathingGoalPolicySearchWander_CombatPathingSearchPolicyTunnel(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatNavmeshSearchTunnel_ctor_CombatPathingGoalPolicySearchWander()
{
    CombatNavmeshSearchT_ctor_CombatPathingGoalPolicySearchWander_CombatPathingSearchPolicyTunnel(this);
    vftable = CombatNavmeshSearchTunnel_vftable_CombatPathingGoalPolicySearchWander;
    return this;
}
}   // namespace ns_CombatNavmeshSearchTunnel_ctor_CombatPathingGoalPolicySearchWander

// @f4 0x1411a2250  game/ai/combat/CombatPathBuilder.h:175
namespace ns_CombatPathBuilderT_ctor_CombatPathingGoalPolicyInvestigateLocation {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatPathBuilderT_vftable_CombatPathingGoalPolicyInvestigateLocation[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatPathBuilderT_ctor_CombatPathingGoalPolicyInvestigateLocation();
};
// Base class constructor.
void CombatPathBuilderOpen_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatPathBuilderT_ctor_CombatPathingGoalPolicyInvestigateLocation()
{
    CombatPathBuilderOpen_ctor(this);
    vftable = CombatPathBuilderT_vftable_CombatPathingGoalPolicyInvestigateLocation;
    return this;
}
}   // namespace ns_CombatPathBuilderT_ctor_CombatPathingGoalPolicyInvestigateLocation

// @f4 0x1411a2280  game/ai/combat/CombatPathBuilder.h:175
namespace ns_CombatPathBuilderT_ctor_CombatPathingGoalPolicySearch {
// The vftable installed into the object at construction.  src: RTTI -
// ??_7?$CombatPathBuilderT@VCombatPathBuilderOpen@@VCombatPathingGoalPolicySearch@@VCombatPathingSearchPolicyStandard@@@@6B@
// (the executable's symbol map binds that vftable to 0x142d77268).
extern "C" char CombatPathBuilderT_vftable_CombatPathingGoalPolicySearch[];

// Base constructor, bound by its address in the executable's symbol map.
extern "C" void CombatPathBuilderOpen_ctor(void* self);

// Constructor of the CombatPathBuilderT specialization: run the engine base
// constructor, then install this specialization's own vftable.
void* CombatPathBuilderT_ctor_CombatPathingGoalPolicySearch(void* self)
{
    CombatPathBuilderOpen_ctor(self);
    *(void**)self = &CombatPathBuilderT_vftable_CombatPathingGoalPolicySearch;
    return self;
}
}   // namespace ns_CombatPathBuilderT_ctor_CombatPathingGoalPolicySearch

// @f4 0x1411a22b0  game/ai/combat/CombatPathBuilder.h:175
namespace ns_CombatPathBuilderT_ctor_CombatPathingGoalPolicySearchWander {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatPathBuilderT_vftable_CombatPathingGoalPolicySearchWander[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatPathBuilderT_ctor_CombatPathingGoalPolicySearchWander();
};
// Base class constructor.
void CombatPathBuilderOpen_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatPathBuilderT_ctor_CombatPathingGoalPolicySearchWander()
{
    CombatPathBuilderOpen_ctor(this);
    vftable = CombatPathBuilderT_vftable_CombatPathingGoalPolicySearchWander;
    return this;
}
}   // namespace ns_CombatPathBuilderT_ctor_CombatPathingGoalPolicySearchWander

// @f4 0x1411a2370
namespace ns_CombatPathRequestGeneric_ctor_CombatBehaviorSearch {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};

uint64_t CombatPathRequestGeneric_ctor_CombatBehaviorSearch(uint64_t self, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    *reinterpret_cast<uint64_t*>(self) = value1;
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arg2);
    if (!(value61 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value61)->value);
    }
    const uint64_t value181 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    *reinterpret_cast<uint64_t*>(self + 0x8) = value181;
    const uint64_t value261 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
    *reinterpret_cast<uint64_t*>(self + 0x10) = value261;
    const uint64_t value341 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
    if (!(value341 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value341)->value);
    }
    *reinterpret_cast<uint64_t*>(self + 0x10) = value341;
    const uint64_t value511 = *reinterpret_cast<const uint64_t*>(arg2 + 0x18);
    *reinterpret_cast<uint64_t*>(self + 0x18) = value511;
    const uint64_t value591 = *reinterpret_cast<const uint64_t*>(arg2 + 0x20);
    *reinterpret_cast<uint64_t*>(self + 0x20) = value591;
    const uint16_t value671 = *reinterpret_cast<const uint16_t*>(arg2 + 0x28);
    *reinterpret_cast<uint16_t*>(self + 0x28) = static_cast<uint16_t>(static_cast<uint32_t>(value671));
    const uint32_t value751 = *reinterpret_cast<const uint32_t*>(arg2 + 0x30);
    *reinterpret_cast<uint32_t*>(self + 0x30) = value751;
    const uint32_t value811 = *reinterpret_cast<const uint32_t*>(arg2 + 0x34);
    *reinterpret_cast<uint32_t*>(self + 0x34) = value811;
    const uint32_t value871 = *reinterpret_cast<const uint32_t*>(arg2 + 0x38);
    *reinterpret_cast<uint32_t*>(self + 0x38) = value871;
    const uint32_t value931 = *reinterpret_cast<const uint32_t*>(arg2 + 0x40);
    *reinterpret_cast<uint32_t*>(self + 0x40) = value931;
    const uint64_t value991 = *reinterpret_cast<const uint64_t*>(arg2 + 0x48);
    *reinterpret_cast<uint64_t*>(self + 0x48) = value991;
    const uint64_t value1071 = *reinterpret_cast<const uint64_t*>(arg2 + 0x50);
    *reinterpret_cast<uint64_t*>(self + 0x50) = value1071;
    const uint64_t value1151 = *reinterpret_cast<const uint64_t*>(arg2 + 0x58);
    *reinterpret_cast<uint64_t*>(self + 0x58) = value1151;
    return self;
}
}   // namespace ns_CombatPathRequestGeneric_ctor_CombatBehaviorSearch

// @f4 0x1411a23f0  game/ai/combat/CombatPath.h:476
namespace ns_CombatPathRequestGeneric_ctor_CombatBehaviorSearch_2 {
struct CombatCoverSearch
{
    void* m_vtable;
    long m_uiRefCount;
};

struct Source
{
    uint64_t unk00;
    CombatCoverSearch* ref;
    uint64_t unk10;
    uint64_t unk18;
    uint16_t unk20;
    uint16_t unk22_pad;
    uint32_t unk24_pad;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t unk30;
    uint32_t unk34;
    uint32_t unk38;
    uint32_t unk3c;
    uint32_t unk40;
};

struct CombatPathingSearchPolicyStandard
{
    uint64_t pSearch;
    uint64_t pRequest;
    uint64_t unk10;
};

struct Dest
{
    uint64_t unk00;
    uint64_t unk08;
    CombatCoverSearch* ref;
    uint64_t unk18;
    uint64_t unk20;
    uint16_t unk28;
    uint16_t unk2a_pad;
    uint32_t unk2c_pad;
    uint32_t unk30;
    uint32_t unk34;
    uint32_t unk38;
    uint32_t unk3c;
    uint32_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
};

Dest* CombatPathRequestGeneric_ctor_CombatBehaviorSearch_2(Dest* dest, const Source* arGoalPolicy, const CombatPathingSearchPolicyStandard* arSearchPolicy)
{
    dest->unk00 = 0;
    dest->unk08 = arGoalPolicy->unk00;
    dest->ref = arGoalPolicy->ref;

    CombatCoverSearch* ref = arGoalPolicy->ref;
    if (ref != 0)
        _InterlockedIncrement(&ref->m_uiRefCount);
    dest->ref = ref;

    dest->unk18 = arGoalPolicy->unk10;
    dest->unk20 = arGoalPolicy->unk18;
    dest->unk28 = arGoalPolicy->unk20;
    dest->unk30 = arGoalPolicy->unk28;
    dest->unk34 = arGoalPolicy->unk2c;
    dest->unk38 = arGoalPolicy->unk30;
    dest->unk40 = arGoalPolicy->unk38;

    dest->unk48 = arSearchPolicy->pSearch;
    dest->unk50 = arSearchPolicy->pRequest;
    dest->unk58 = arSearchPolicy->unk10;
    return dest;
}
}   // namespace ns_CombatPathRequestGeneric_ctor_CombatBehaviorSearch_2

// @f4 0x1411a2470  game/ai/combat/CombatPath.h:475
namespace ns_CombatPathRequestGeneric_ctor_CombatBehaviorSearch_3 {
struct Object
{
	volatile unsigned __int64 u0;
	volatile unsigned __int64 u8;
	volatile unsigned __int64 u10;
	volatile unsigned __int64 u18;
	char pad20[0x28];
	volatile unsigned __int64 u48;
	volatile unsigned __int64 u50;
	volatile unsigned int u58;
	volatile unsigned char u5c;
};


Object* CombatPathRequestGeneric_ctor_CombatBehaviorSearch_3(Object* apThis)
{
	apThis->u0 = 0;
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u48 = 0;
	apThis->u50 = 0;
	apThis->u5c = 0;
	apThis->u58 = 0x10000;
	return apThis;
}
}   // namespace ns_CombatPathRequestGeneric_ctor_CombatBehaviorSearch_3

// @f4 0x1411a24a0
namespace ns_CombatPathRequestGeneric_ctor_CombatBehaviorSearch_4 {
// Refcounted pointee: its intrusive refcount sits at offset +8.
struct CombatPathingRequest {
    void* unk00;
    volatile long refCount;
};

// The sub-object at +0x08, copied by its own constructor.  // src: layout from the call at +0x2a
struct CombatPathingGoalPolicySearch {
    uint8_t opaque[0x50];
};

// src: layout recovered from the field offsets in the constructor
struct Owner {
    CombatPathingRequest* first;      // +0x00
    CombatPathingGoalPolicySearch sub;          // +0x08 .. +0x57
    uint64_t field58;       // +0x58
    uint64_t field60;       // +0x60
    uint64_t field68;       // +0x68
};

extern "C" void CombatPathingGoalPolicySearch_ctor(CombatPathingGoalPolicySearch* dst, const CombatPathingGoalPolicySearch* src);

extern "C" Owner* CombatPathRequestGeneric_ctor_CombatBehaviorSearch_4(Owner* self, const Owner* other)
{
    CombatPathingRequest* first = other->first;
    self->first = first;
    first = other->first;
    if (first)
        _InterlockedIncrement(&first->refCount);

    CombatPathingGoalPolicySearch_ctor(&self->sub, &other->sub);

    self->field58 = other->field58;
    self->field60 = other->field60;
    self->field68 = other->field68;
    return self;
}
}   // namespace ns_CombatPathRequestGeneric_ctor_CombatBehaviorSearch_4

// @f4 0x1411a2500  game/ai/combat/CombatPath.h:476
namespace ns_CombatPathRequestGeneric_ctor_CombatBehaviorSearch_5 {
struct Object;
struct Arg2;

struct Member8_Object
{
	char data[0x50];
};

struct Object
{
	unsigned __int64 u0;
	Member8_Object k8;
	unsigned __int64 u58;
	unsigned __int64 u60;
	unsigned __int64 u68;
};

struct Arg2
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
};

void CombatPathingGoalPolicySearch_ctor(void*);

Object* CombatPathRequestGeneric_ctor_CombatBehaviorSearch_5(Object* apThis, void*, Arg2* arSearchPolicy)
{
	apThis->u0 = 0;
	CombatPathingGoalPolicySearch_ctor(&apThis->k8);
	apThis->u58 = arSearchPolicy->u0;
	apThis->u60 = arSearchPolicy->u8;
	apThis->u68 = arSearchPolicy->u10;
	return apThis;
}
}   // namespace ns_CombatPathRequestGeneric_ctor_CombatBehaviorSearch_5

// @f4 0x1411a2550  game/ai/combat/CombatPath.h:475
namespace ns_CombatPathRequestGeneric_ctor_CombatBehaviorSearch_6 {
class BSTArrayHeapAllocator_ctor_ : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_ctor_() throw();
};

struct BSTArrayBase_ctor_ : public BSTArrayBase
{
    BSTArrayBase_ctor_() throw();
};

template <class T>
class LocalBSTArray : public BSTArrayHeapAllocator_ctor_, public BSTArrayBase_ctor_
{
public:
    LocalBSTArray() throw() {}
};

class Object
{
public:
    Object() throw();

    uint64_t first;             // 0x00
    uint64_t second;            // 0x08
    uint32_t third;             // 0x10
    uint64_t fourth;            // 0x18
    LocalBSTArray<void*> items;    // 0x20
    char pad38[0x50 - 0x38];
    uint64_t a;                 // 0x50
    uint64_t b;                 // 0x58
    uint64_t c;                 // 0x60
    uint16_t low;               // 0x68
    uint16_t high;              // 0x6a
    uint8_t flag;               // 0x6c
};

Object::Object()
    : first(0), second(0), third(0), fourth(0), a(0), b(0), c(0), low(0), high(1), flag(0)
{
}
}   // namespace ns_CombatPathRequestGeneric_ctor_CombatBehaviorSearch_6

// @f4 0x1411a25b0
namespace ns_CombatPathRequestGeneric_ctor_CombatBehaviorSearch_7 {
// A reference-counted object whose counter follows the vftable.
struct CombatPathingRequest {
    void* vftable;          // +0x00
    long uiRefCount;          // +0x08
};



// The record this routine copies.  The three owned pointers each carry a
// separate reference that has to be retained by the destination.
struct CopyRecord {
    CombatPathingRequest* first;      // +0x00
    void* auxiliary;        // +0x08
    uint32_t flags;         // +0x10
    BSPathingLOSGridMap* second;    // +0x18
    uint32_t field20;       // +0x20
    uint32_t field24;       // +0x24
    uint32_t field28;       // +0x28
    BSPathingLOSMap* third;     // +0x30
    uint64_t field38;       // +0x38
    uint64_t field40;       // +0x40
    uint64_t field48;       // +0x48
};

// Copy-assigns a record, retaining each of the referenced objects.
CopyRecord* CombatPathRequestGeneric_ctor_CombatBehaviorSearch_6(CopyRecord* self, const CopyRecord* source)
{
    self->first = source->first;
    CombatPathingRequest* firstRef = source->first;
    if (firstRef)
        _InterlockedIncrement(&firstRef->uiRefCount);

    self->auxiliary = source->auxiliary;
    self->flags = source->flags;

    self->second = source->second;
    BSPathingLOSGridMap* secondRef = source->second;
    if (secondRef)
        _InterlockedIncrement(&secondRef->iRefCount);

    self->field20 = source->field20;
    self->field24 = source->field24;
    self->field28 = source->field28;

    self->third = source->third;
    BSPathingLOSMap* thirdRef = source->third;
    if (thirdRef)
        _InterlockedIncrement(&thirdRef->iRefCount);

    self->field38 = source->field38;
    self->field40 = source->field40;
    self->field48 = source->field48;

    return self;
}
}   // namespace ns_CombatPathRequestGeneric_ctor_CombatBehaviorSearch_7

// @f4 0x1411a2630  game/ai/combat/CombatPath.h:476
namespace ns_CombatPathRequestGeneric_ctor_CombatBehaviorSearch_8 {
// Objects counted at +0x80 and +0x70.
struct CountedA {
    char pad00[0x80];
    long refCount;  // 80
};
struct CountedB {
    char pad00[0x70];
    long refCount;  // 70
};

// Smart pointers (copying takes a reference).
struct PointerA {
    PointerA(const PointerA& other) : object(other.object)
    {
        if (other.object)
        {
            _InterlockedIncrement(&other.object->refCount);
        }
    }
    CountedA* object;
};
struct PointerB {
    PointerB(const PointerB& other) : object(other.object)
    {
        if (other.object)
        {
            _InterlockedIncrement(&other.object->refCount);
        }
    }
    CountedB* object;
};

struct Record {
    uint64_t id;          // 00
    uint32_t kind;        // 08
    PointerA a;  // 10
    uint32_t values[3];   // 18
    PointerB b;  // 28
};

struct Extra {
    uint64_t data[3];
};

// A queued node: link, record, extra data.
struct Node {
    Node(const Record& record, const Extra& extra);

    Node* next;     // 00
    Record record;  // 08
    Extra extra;    // 38
};

// CombatPathRequestGeneric_ctor_CombatBehaviorSearch_7 - constructor: an unlinked node holding copies of `record` and `extra`.
Node::Node(const Record& record, const Extra& extra)
    : next(NULL), record(record), extra(extra)
{
}
}   // namespace ns_CombatPathRequestGeneric_ctor_CombatBehaviorSearch_8

// @f4 0x1411a26a0  game/ai/combat/CombatPath.h:475
namespace ns_CombatPathRequestGeneric_ctor_CombatBehaviorSearch_9 {
struct Object
{
	volatile unsigned __int64 u0;
	volatile unsigned __int64 u8;
	volatile unsigned int u10;
	char pad14[0x4];
	volatile unsigned __int64 u18;
	char pad20[0x10];
	volatile unsigned __int64 u30;
	volatile unsigned __int64 u38;
	volatile unsigned __int64 u40;
	volatile unsigned int u48;
	volatile unsigned char u4c;
};


Object* CombatPathRequestGeneric_ctor_CombatBehaviorSearch_8(Object* apThis)
{
	apThis->u0 = 0;
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u30 = 0;
	apThis->u38 = 0;
	apThis->u40 = 0;
	apThis->u4c = 0;
	apThis->u48 = 0x10000;
	return apThis;
}
}   // namespace ns_CombatPathRequestGeneric_ctor_CombatBehaviorSearch_9

// @f4 0x1411a26d0  game/ai/combat/CombatPath.h:256
namespace ns_CombatPathT_ctor_CombatBehaviorSearch {
// The destination point a path request is built from.  src: reasoned name
struct CombatPathDestinationLocation {
    int32_t x;          // 0x00
    int32_t y;          // 0x04
    int32_t z;          // 0x08
    int32_t unknown0c;  // 0x0c
    uint64_t target;    // 0x10
    int32_t radius;     // 0x18
};

// A combat path object up to its destination fields.  src: RTTI
// (??_7?$CombatPathT@...CombatPathingGoalPolicyInvestigateLocation...@@6B@)
struct CombatPathGeneric {
    void* vtable;                  // 0x000
    unsigned char base[0xc8];      // 0x008  engine base classes, not modelled yet
    unsigned char sharedPath[0x60];// 0x0d0  CombatSharedPathT<CombatCoveredPath>
    int32_t destinationX;          // 0x130
    int32_t destinationY;          // 0x134
    int32_t destinationZ;          // 0x138
    int32_t destinationPad;        // 0x13c
    uint64_t destinationTarget;    // 0x140
    int32_t destinationRadius;     // 0x148
};

extern "C" unsigned char CombatPathT_vftable_36[];
extern "C" void CombatSharedPathT_CombatCoveredPath_ctor_Actor(CombatPathGeneric* path, void* request, void* start, const CombatPathDestinationLocation* destination);
extern "C" void CombatPathRequestGeneric_ctor_CombatBehaviorSearch(void* sharedPath, void* goal);

// Builds a combat path towards an investigated location.  src: RTTI
CombatPathGeneric* CombatPath_InvestigateLocation_ctor(CombatPathGeneric* path, void* apActor,
                                                       void* arRequest, const CombatPathDestinationLocation* arDestination,
                                                       void* aParameters)
{
    CombatSharedPathT_CombatCoveredPath_ctor_Actor(path, apActor, aParameters, arDestination);
    CombatPathRequestGeneric_ctor_CombatBehaviorSearch(path->sharedPath, arRequest);
    path->destinationX = arDestination->x;
    path->destinationY = arDestination->y;
    path->destinationZ = arDestination->z;
    path->destinationTarget = arDestination->target;
    path->destinationRadius = arDestination->radius;
    path->vtable = CombatPathT_vftable_36;
    return path;
}
}   // namespace ns_CombatPathT_ctor_CombatBehaviorSearch

// @f4 0x1411a2750  game/ai/combat/CombatPath.h:252
namespace ns_CombatPathT_ctor_CombatBehaviorSearch_2 {
struct Object;

struct Object
{
    void* m0;
    uint8_t pad8[0xc8];
    void* __restrict md0;
    void* __restrict md8;
    void* __restrict me0;
    void* me8;
    uint8_t padf0[0x28];
    void* m118;
    void* __restrict m120;
    int m128;
    unsigned char m12c;
    uint8_t pad12d[0x3];
    float m130;
    float m134;
    float m138;
    uint8_t pad13c[0x4];
    void* m140;
    float m148;
    void* CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyInvestigateLocation();
};

extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern float CombatPath_DEFAULT_RADIUS;
extern unsigned char CombatPathT_vftable_36[];
void CombatSharedPathT_CombatCoveredPath_ctor_CombatBehaviorChargingMovement(void*);

void* Object::CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyInvestigateLocation()
{
    CombatSharedPathT_CombatCoveredPath_ctor_CombatBehaviorChargingMovement(this);
    this->md0 = 0;
    this->md8 = 0;
    this->me0 = 0;
    this->me8 = 0;
    this->m118 = 0;
    this->m120 = 0;
    this->m12c = 0;
    this->m128 = 0x10000;
    (&this->m130)[0] = NiPoint3_ZERO;
    this->m134 = NiPoint3_ZERO_y;
    this->m138 = NiPoint3_ZERO_z;
    this->m140 = 0;
    (&this->m148)[0] = CombatPath_DEFAULT_RADIUS;
    this->m0 = CombatPathT_vftable_36;
    return this;
}
}   // namespace ns_CombatPathT_ctor_CombatBehaviorSearch_2

// @f4 0x1411a2800  game/ai/combat/CombatPath.h:256
namespace ns_CombatPathT_ctor_CombatBehaviorSearch_3 {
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

// src: RTTI (CombatPathingGoalPolicySearch)
class CombatPathingGoalPolicySearch {
public:
    CombatPathSearchGoalData search;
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
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CombatPathT(void*, const CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>*, const CombatPathDestinationNone*, void*);
}   // namespace ns_CombatPathT_ctor_CombatBehaviorSearch_3

// @f4 0x1411a2910  game/ai/combat/CombatPath.h:256
namespace ns_CombatPathT_ctor_CombatBehaviorSearch_5 {
struct Object;

struct Memberd0_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0xc8];
	Memberd0_Object kd0;
};

extern void* CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander[];
void CombatSharedPathT_CombatCoveredPath_ctor_Actor(Object*, unsigned __int64, unsigned __int64);
void CombatPathRequestGeneric_ctor_CombatBehaviorSearch_6(void*, unsigned __int64);

Object* CombatPathT_ctor_CombatBehaviorSearch_3(Object* apThis, unsigned __int64 apActor, unsigned __int64 arRequest, void*, unsigned __int64 aParameters)
{
	CombatSharedPathT_CombatCoveredPath_ctor_Actor(apThis, apActor, aParameters);
	CombatPathRequestGeneric_ctor_CombatBehaviorSearch_6(&apThis->kd0, arRequest);
	apThis->pVtable = CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander;
	return apThis;
}
}   // namespace ns_CombatPathT_ctor_CombatBehaviorSearch_5

// @f4 0x1411a2960  game/ai/combat/CombatPath.h:252
namespace ns_CombatPathT_ctor_CombatBehaviorSearch_6 {
// The combined path's vtable.  src: RTTI
extern void* CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander[];

// The path base class.  src: RTTI (CombatPathT first argument)
struct PathBase;
void CombatSharedPathT_CombatCoveredPath_ctor_CombatBehaviorChargingMovement(PathBase* path) throw();

struct PathBase {
    void** vtable;
    char unknown008[0xc8];

    PathBase() { CombatSharedPathT_CombatCoveredPath_ctor_CombatBehaviorChargingMovement(this); }
};

// A list header of the request.  src: reasoned name
struct RequestList {
    void* unknown000;
    void* unknown008;
    uint32_t unknown010;
    uint32_t unknown014;
    void* unknown018;

    RequestList() : unknown000(0), unknown008(0), unknown010(0), unknown018(0) {}
};

// The search state of the request.  src: reasoned name
struct RequestSearch {
    void* unknown000;
    void* unknown008;
    void* unknown010;
    uint32_t unknown018;
    bool unknown01c;

    RequestSearch() : unknown000(0), unknown008(0), unknown010(0), unknown018(0x10000), unknown01c(false) {}
};

// The path request half of the combined path.  src: RTTI CombatPathRequestGeneric
struct CombatPathRequestPart {
    RequestList list;
    char unknown020[0x10];
    RequestSearch search;
};

// src: RTTI CombatPathT<...>
struct CombatPath : PathBase {
    CombatPathRequestPart request;

    CombatPath();
};

// Constructs the path: the base, then a cleared request.
CombatPath::CombatPath()
{
    vtable = CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander;
}
}   // namespace ns_CombatPathT_ctor_CombatBehaviorSearch_6

// @f4 0x1411a29d0  game/ai/combat/CombatPath.h:256
namespace ns_CombatPathT_ctor_CombatBehaviorSearch_7 {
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


// Attack-location goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathAttackGoalData {
    CombatPathAttackGoalData(const CombatPathAttackGoalData& other) { CombatPathingGoalPolicyFindAttackLocation_ctor(this, &other); }
    void* data[19];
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
class CombatPathingGoalPolicyReturnToCombatArea;
class CombatPathingGoalPolicyInvestigateLocation;
class CombatPathingGoalPolicyDistract;
class CombatPathingGoalPolicyFindTargetLocation;
class CombatPathingGoalPolicyFlank;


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
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::CombatPathT(void*, const CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>*, const CombatPathDestinationLocation*, void*);
}   // namespace ns_CombatPathT_ctor_CombatBehaviorSearch_7

// @f4 0x1411a2a50  game/ai/combat/CombatPath.h:252
namespace ns_CombatPathT_ctor_CombatBehaviorSearch_8 {
extern "C" void CombatSharedPathT_CombatPath_ctor_CombatBehaviorChargingMovement(void* self);
extern "C" float NiPoint3_ZERO;
extern "C" float NiPoint3_ZERO_y;
extern "C" float NiPoint3_ZERO_z;
extern "C" float CombatPath_DEFAULT_RADIUS;
extern "C" void* CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyInvestigateLocation;

struct Cls {
    void* vftable;
    uint8_t unk08[0x90];
    void* unk98;
    void* unk_a0;
    void* unk_a8;
    void* unk_b0;
    uint8_t unk_b8[0x28];
    void* unk_e0;
    void* unk_e8;
    uint32_t unk_f0;
    uint8_t unk_f4;
    uint8_t unk_f5[3];
    float unk_f8;
    float unk_fc;
    float unk_100;
    uint8_t unk_104[4];
    void* unk_108;
    float unk_110;
};

extern "C" Cls* CombatPathT_ctor_CombatBehaviorSearch_6(Cls* self)
{
    CombatSharedPathT_CombatPath_ctor_CombatBehaviorChargingMovement(self);
    self->unk98 = nullptr;
    self->unk_a0 = nullptr;
    self->unk_a8 = nullptr;
    self->unk_b0 = nullptr;
    self->unk_e0 = nullptr;
    self->unk_e8 = nullptr;
    self->unk_f4 = 0;
    self->unk_f0 = 0x10000;
    self->unk_f8 = NiPoint3_ZERO;
    self->unk_fc = NiPoint3_ZERO_y;
    self->unk_100 = NiPoint3_ZERO_z;
    self->unk_108 = nullptr;
    self->unk_110 = CombatPath_DEFAULT_RADIUS;
    (&self->vftable)[0] = &CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyInvestigateLocation;
    return self;
}
}   // namespace ns_CombatPathT_ctor_CombatBehaviorSearch_8

// @f4 0x1411a2b00  game/ai/combat/CombatPath.h:256
namespace ns_CombatPathT_ctor_CombatBehaviorSearch_9 {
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

// src: RTTI (CombatPathingGoalPolicySearch)
class CombatPathingGoalPolicySearch {
public:
    CombatPathSearchGoalData search;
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
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CombatPathT(void*, const CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>*, const CombatPathDestinationNone*, void*);
}   // namespace ns_CombatPathT_ctor_CombatBehaviorSearch_9

// @f4 0x1411a2c10  game/ai/combat/CombatPath.h:256
namespace ns_CombatPathT_ctor_CombatBehaviorSearch_11 {
// Class and template names from RTTI (the vtable this constructor stores).
class CombatPath
{
};




class CombatPathBase_CombatSharedPathT_CombatPath_ctor_Actor
{
public:
	CombatPathBase_CombatSharedPathT_CombatPath_ctor_Actor(void* a, void* d) throw();
	virtual void v0();
	char pad08[0x98 - 8];
};

struct CombatPathMember_CombatPathRequestGeneric_ctor_CombatBehaviorSearch_6
{
	CombatPathMember_CombatPathRequestGeneric_ctor_CombatBehaviorSearch_6(void* b) throw();
	char data[0x10];
};

template <class Path, class Request, class Destination>
class CombatPathT : public CombatPathBase_CombatSharedPathT_CombatPath_ctor_Actor, public CombatPathMember_CombatPathRequestGeneric_ctor_CombatBehaviorSearch_6
{
public:
	CombatPathT(void* a, void* b, void* c, void* d);
	virtual void v0();
};

typedef CombatPathT<CombatSharedPathT<CombatPath>,
                    CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>,
                    CombatPathDestinationNone> WanderPath;

template <>
WanderPath::CombatPathT(void* a, void* b, void* c, void* d)
    : CombatPathBase_CombatSharedPathT_CombatPath_ctor_Actor(a, d), CombatPathMember_CombatPathRequestGeneric_ctor_CombatBehaviorSearch_6(b)
{
}
}   // namespace ns_CombatPathT_ctor_CombatBehaviorSearch_11

// @f4 0x1411a2c60  game/ai/combat/CombatPath.h:252
namespace ns_CombatPathT_ctor_CombatBehaviorSearch_12 {
// The combined path's vtable.  src: RTTI
extern void* CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander[];

// The path base class.  src: RTTI (CombatPathT first argument)
struct PathBase;
void CombatSharedPathT_CombatPath_ctor_CombatBehaviorChargingMovement(PathBase* path) throw();

struct PathBase {
    void** vtable;
    char unknown008[0x90];

    PathBase() { CombatSharedPathT_CombatPath_ctor_CombatBehaviorChargingMovement(this); }
};

// A list header of the request.  src: reasoned name
struct RequestList {
    void* unknown000;
    void* unknown008;
    uint32_t unknown010;
    uint32_t unknown014;
    void* unknown018;

    RequestList() : unknown000(0), unknown008(0), unknown010(0), unknown018(0) {}
};

// The search state of the request.  src: reasoned name
struct RequestSearch {
    void* unknown000;
    void* unknown008;
    void* unknown010;
    uint32_t unknown018;
    bool unknown01c;

    RequestSearch() : unknown000(0), unknown008(0), unknown010(0), unknown018(0x10000), unknown01c(false) {}
};

// The path request half of the combined path.  src: RTTI CombatPathRequestGeneric
struct CombatPathRequestPart {
    RequestList list;
    char unknown020[0x10];
    RequestSearch search;
};

// src: RTTI CombatPathT<...>
struct CombatPath : PathBase {
    CombatPathRequestPart request;

    CombatPath();
};

// Constructs the path: the base, then a cleared request.
CombatPath::CombatPath()
{
    vtable = CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander;
}
}   // namespace ns_CombatPathT_ctor_CombatBehaviorSearch_12

// @f4 0x1411a2cd0  game/ai/combat/CombatPath.h:256
namespace ns_CombatPathT_ctor_CombatBehaviorSearch_13 {
// Where a path should end.
class CombatPathDestinationLocation
{
public:
    int32_t Destination_Point_x;
    int32_t Destination_Point_y;
    int32_t Destination_Point_z;
    uint64_t Destination_pSpace;
    int32_t fRadius;
};

// The request object the path owns.
struct PathRequest
{
    uint8_t storage[0x60];
};

// A path object: the shared part, the request it owns and a copy of the destination.
struct PathObject
{
    void* vtable;
    uint8_t shared[0x70];
    PathRequest request;
    CombatPathDestinationLocation destination;
};

void CombatCoveredPath_ctor_Actor(PathObject* path, void* source, void* context, const CombatPathDestinationLocation& destination);
void CombatPathRequestGeneric_ctor_CombatBehaviorSearch(PathRequest* request, void* owner);

// Vtable of the derived path class.
extern char CombatPathT_vftable_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyInvestigateLocation;

PathObject* CombatPathT_ctor_CombatBehaviorSearch_9(PathObject* path, void* apActor, void* arRequest, const CombatPathDestinationLocation& arDestination,
                          void* aParameters)
{
    CombatCoveredPath_ctor_Actor(path, apActor, aParameters, arDestination);
    CombatPathRequestGeneric_ctor_CombatBehaviorSearch(&path->request, arRequest);
    path->destination.Destination_Point_x = arDestination.Destination_Point_x;
    path->destination.Destination_Point_y = arDestination.Destination_Point_y;
    path->destination.Destination_Point_z = arDestination.Destination_Point_z;
    path->destination.Destination_pSpace = arDestination.Destination_pSpace;
    path->destination.fRadius = arDestination.fRadius;
    path->vtable = &CombatPathT_vftable_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyInvestigateLocation;
    return path;
}
}   // namespace ns_CombatPathT_ctor_CombatBehaviorSearch_13

// @f4 0x1411a2d50  game/ai/combat/CombatPath.h:252
namespace ns_CombatPathT_ctor_CombatBehaviorSearch_14 {
extern "C" NiPoint3 NiPoint3_ZERO;
extern "C" float CombatPath_DEFAULT_RADIUS;


class CombatPath : public NiRefObject {
public:
    CombatPath() : field30(0) { f28 = -3.402823466e+38f; f2c = -3.402823466e+38f; field38 = 0; }
    virtual ~CombatPath();
    Zero_ field10; char pad14[0x0C]; Range2_b r20; float f28; float f2c; void* field30; int field38;
};

class CombatCoveredPath : public CombatPath {
public:
    CombatCoveredPath();
    virtual ~CombatCoveredPath();
    char padCovered[0x38];
};


class CombatNavmeshSearch;
class CombatCoverSearch;
class CombatPathingGoalPolicyInvestigateLocation {
public:
    CombatPathingGoalPolicyInvestigateLocation() : pSearch(0), spCoverSearch_m_pObject(0) {}
    CombatNavmeshSearch* pSearch;
    CombatCoverSearch* spCoverSearch_m_pObject;
    char pad10[0x28];
};
template <class Goal, class Search>
class CombatPathRequestGeneric {
public:
    CombatPathRequestGeneric() : unk00(0), unk08(0), unkA(0), unkB(0) {}
    void* unk00;
    void* unk08;
    Goal goal;
    void* unkA;
    void* unkB;
    struct Flags_ { uint32_t v; bool b; Flags_() : v(0x10000), b(false) {} } flags;
};

struct Radius_ { float r; Radius_() : r(CombatPath_DEFAULT_RADIUS) {} };
class CombatPathDestinationLocation {
public:
    CombatPathDestinationLocation() : location(NiPoint3_ZERO), radius(CombatPath_DEFAULT_RADIUS) {}
    NiPoint3 location;
    NullPtr_ target;
    float radius;
};



template <class Base, class Request, class Destination>
class CombatPathT : public Base, public Request, public Destination {
public:
    CombatPathT();
    virtual ~CombatPathT();
};

// src: PC_PDB_2019 0x1411a2d50
template <>
CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::CombatPathT()
{
}
}   // namespace ns_CombatPathT_ctor_CombatBehaviorSearch_14

// @f4 0x1411a2e00  game/ai/combat/CombatPath.h:256
namespace ns_CombatPathT_ctor_CombatBehaviorSearch_15 {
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

// src: RTTI (CombatPathingGoalPolicySearch)
class CombatPathingGoalPolicySearch {
public:
    CombatPathSearchGoalData search;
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
template CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CombatPathT(void*, const CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>*, const CombatPathDestinationNone*, void*);
}   // namespace ns_CombatPathT_ctor_CombatBehaviorSearch_15

// @f4 0x1411a2f10  game/ai/combat/CombatPath.h:256
namespace ns_CombatPathT_ctor_CombatBehaviorSearch_17 {
struct Object;

struct Member78_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x70];
	Member78_Object k78;
};

extern void* CombatPathT_vftable_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander[];
void CombatCoveredPath_ctor_Actor(Object*, unsigned __int64, unsigned __int64);
void CombatPathRequestGeneric_ctor_CombatBehaviorSearch_6(void*, unsigned __int64);

Object* CombatPathT_ctor_CombatBehaviorSearch_13(Object* apThis, unsigned __int64 apActor, unsigned __int64 arRequest, void*, unsigned __int64 aParameters)
{
	CombatCoveredPath_ctor_Actor(apThis, apActor, aParameters);
	CombatPathRequestGeneric_ctor_CombatBehaviorSearch_6(&apThis->k78, arRequest);
	apThis->pVtable = CombatPathT_vftable_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander;
	return apThis;
}
}   // namespace ns_CombatPathT_ctor_CombatBehaviorSearch_17

// @f4 0x1411a2f50  game/ai/combat/CombatPath.h:252
namespace ns_CombatPathT_ctor_CombatBehaviorSearch_18 {
// CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander,
// CombatPathingSearchPolicyStandard>, CombatPathDestinationNone> vtable.  src: RTTI
extern void* CombatPathT_vftable_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander[];

// src: RTTI CombatCoveredPath
struct CombatCoveredPathBase;
void CombatCoveredPath_ctor(CombatCoveredPathBase* path) throw();

struct CombatCoveredPathBase {
    void** vtable;
    char unknown008[0x70];

    CombatCoveredPathBase() { CombatCoveredPath_ctor(this); }
};

// A list header of the request.  src: reasoned name
struct RequestList {
    void* unknown000;
    void* unknown008;
    uint32_t unknown010;
    uint32_t unknown014;
    void* unknown018;

    RequestList() : unknown000(0), unknown008(0), unknown010(0), unknown018(0) {}
};

// The search state of the request.  src: reasoned name
struct RequestSearch {
    void* unknown000;
    void* unknown008;
    void* unknown010;
    uint32_t unknown018;
    bool unknown01c;

    RequestSearch() : unknown000(0), unknown008(0), unknown010(0), unknown018(0x10000), unknown01c(false) {}
};

// The path request half of the combined path.  src: RTTI CombatPathRequestGeneric
struct CombatPathRequestPart {
    RequestList list;
    char unknown098[0x10];
    RequestSearch search;
};

// src: RTTI CombatPathT<CombatCoveredPath, ..., CombatPathDestinationNone>
struct CombatCoveredWanderPath : CombatCoveredPathBase {
    CombatPathRequestPart request;

    CombatCoveredWanderPath();
};

// Constructs the path: the covered-path base, then a cleared request.
CombatCoveredWanderPath::CombatCoveredWanderPath()
{
    vtable = CombatPathT_vftable_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander;
}
}   // namespace ns_CombatPathT_ctor_CombatBehaviorSearch_18

// @f4 0x1411a2fb0  game/ai/combat/CombatPath.h:256
namespace ns_CombatPathT_ctor_CombatBehaviorSearch_19 {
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




// Search goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathSearchGoalData {
    CombatPathSearchGoalData(const CombatPathSearchGoalData& other) { CombatPathingGoalPolicySearch_ctor(this, &other); }
    char data[0x50];
};


// Attack-location goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathAttackGoalData {
    CombatPathAttackGoalData(const CombatPathAttackGoalData& other) { CombatPathingGoalPolicyFindAttackLocation_ctor(this, &other); }
    void* data[19];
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
template CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::CombatPathT(void*, const CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>*, const CombatPathDestinationLocation*, void*);
}   // namespace ns_CombatPathT_ctor_CombatBehaviorSearch_19

// @f4 0x1411a3030  game/ai/combat/CombatPath.h:252
namespace ns_CombatPathT_ctor_CombatBehaviorSearch_20 {
extern "C" long NiRefObject_ms_uiObjects;

extern "C" NiPoint3 NiPoint3_ZERO;
extern "C" float CombatPath_DEFAULT_RADIUS;

class NiRefObject {
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();
    volatile long m_uiRefCount;
};

class CombatPath : public NiRefObject {
public:
    CombatPath() : field30(0) { f28 = -3.402823466e+38f; f2c = -3.402823466e+38f; field38 = 0; }
    virtual ~CombatPath();
    Zero_ field10; char pad14[0x0C]; Range2_b r20; float f28; float f2c; void* field30; int field38;
};



class CombatNavmeshSearch;
class CombatCoverSearch;
class CombatPathingGoalPolicyInvestigateLocation {
public:
    CombatPathingGoalPolicyInvestigateLocation() : pSearch(0), spCoverSearch_m_pObject(0) {}
    CombatNavmeshSearch* pSearch;
    CombatCoverSearch* spCoverSearch_m_pObject;
    char pad10[0x28];
};
template <class Goal, class Search>
class CombatPathRequestGeneric {
public:
    CombatPathRequestGeneric() : unk00(0), unk08(0), unkA(0), unkB(0) {}
    void* unk00;
    void* unk08;
    Goal goal;
    void* unkA;
    void* unkB;
    struct Flags_ { uint32_t v; bool b; Flags_() : v(0x10000), b(false) {} } flags;
};

struct Radius_ { float r; Radius_() : r(CombatPath_DEFAULT_RADIUS) {} };
class CombatPathDestinationLocation {
public:
    CombatPathDestinationLocation() : location(NiPoint3_ZERO), radius(CombatPath_DEFAULT_RADIUS) {}
    NiPoint3 location;
    NullPtr_ target;
    float radius;
};



template <class Base, class Request, class Destination>
class CombatPathT : public Base, public Request, public Destination {
public:
    CombatPathT();
    virtual ~CombatPathT();
};

// src: PC_PDB_2019 0x1411a3030
template <>
CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::CombatPathT()
{
}
}   // namespace ns_CombatPathT_ctor_CombatBehaviorSearch_20

// @f4 0x1411a3100  game/ai/combat/CombatPath.h:256
namespace ns_CombatPathT_ctor_CombatBehaviorSearch_21 {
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

// src: RTTI (CombatPathingGoalPolicySearch)
class CombatPathingGoalPolicySearch {
public:
    CombatPathSearchGoalData search;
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
template CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CombatPathT(void*, const CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>*, const CombatPathDestinationNone*, void*);
}   // namespace ns_CombatPathT_ctor_CombatBehaviorSearch_21

// @f4 0x1411a3240  game/ai/combat/CombatPath.h:256
namespace ns_CombatPathT_ctor_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x38];
	Member40_Object k40;
};

extern void* CombatPathT_vftable_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander[];
void CombatPath_ctor(Object*, unsigned __int64, unsigned __int64);
void CombatPathRequestGeneric_ctor_CombatBehaviorSearch_6(void*, unsigned __int64);

Object* CombatPathT_ctor_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander(Object* apThis, unsigned __int64 apActor, unsigned __int64 arRequest, void*, unsigned __int64 aParameters)
{
	CombatPath_ctor(apThis, apActor, aParameters);
	CombatPathRequestGeneric_ctor_CombatBehaviorSearch_6(&apThis->k40, arRequest);
	apThis->pVtable = CombatPathT_vftable_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander;
	return apThis;
}
}   // namespace ns_CombatPathT_ctor_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander

// @f4 0x1411a3300  game/ai/combat/combatpathingrequestgeneric.h:59
namespace ns_CombatPathingRequestGeneric_ctor_CombatBehaviorSearch {
struct CombatCoverSearch
{
    void* vtable;
    long m_uiRefCount;
};

struct CombatPathingGoalPolicyInvestigateLocation
{
    uint64_t pSearch;
    CombatCoverSearch* spCoverSearch;
    uint64_t GoalLocation_pSearch;
    uint64_t GoalLocation_Goal_pNavMesh;
    uint16_t GoalLocation_Goal_usTriangle;
    uint32_t meshGeneration;
    int32_t GoalLocation_Goal_Location_x;
    int32_t GoalLocation_Goal_Location_y;
    int32_t GoalLocation_Goal_Location_z;
    uint32_t visitationState;
    uint32_t fLOSDistance;

    void CopyFrom(const CombatPathingGoalPolicyInvestigateLocation& source)
    {
        pSearch = source.pSearch;
        spCoverSearch = source.spCoverSearch;
        CombatCoverSearch* retainedMesh = source.spCoverSearch;
        if (retainedMesh)
        {
            _InterlockedIncrement(&retainedMesh->m_uiRefCount);
        }
        spCoverSearch = retainedMesh;
        GoalLocation_pSearch = source.GoalLocation_pSearch;
        GoalLocation_Goal_pNavMesh = source.GoalLocation_Goal_pNavMesh;
        GoalLocation_Goal_usTriangle = source.GoalLocation_Goal_usTriangle;
        GoalLocation_Goal_Location_x = source.GoalLocation_Goal_Location_x;
        GoalLocation_Goal_Location_y = source.GoalLocation_Goal_Location_y;
        GoalLocation_Goal_Location_z = source.GoalLocation_Goal_Location_z;
        fLOSDistance = source.fLOSDistance;
    }
};

class CombatNavmeshSearch;
class CombatPathingRequest;
struct CombatPathingSearchPolicyStandard
{
    CombatNavmeshSearch* pSearch;
    CombatPathingRequest* pRequest;
    void* context;
};

struct InvestigationPathingRequest
{
    const void* vtable;
    uint8_t pathingState[0x138];
    void* path;
    uint32_t status;
    float distanceLimit;
    float costLimit;
    void* requester;
    void* result;
    CombatPathingGoalPolicyInvestigateLocation goal;
    CombatPathingSearchPolicyStandard search;
};

extern const void* CombatPathingRequestGeneric_vftable_CombatPathingGoalPolicyInvestigateLocation[];

void CombatPathingRequest_ctor(InvestigationPathingRequest* request);

InvestigationPathingRequest* CombatPathingRequestGeneric_ctor_CombatBehaviorSearch(InvestigationPathingRequest* request,
                                          const CombatPathingGoalPolicyInvestigateLocation& arGoalPolicy,
                                          const CombatPathingSearchPolicyStandard& arSearchPolicy)
{
    CombatPathingRequest_ctor(request);
    request->vtable = CombatPathingRequestGeneric_vftable_CombatPathingGoalPolicyInvestigateLocation;
    request->goal.CopyFrom(arGoalPolicy);
    request->search.pSearch = arSearchPolicy.pSearch;
    request->search.pRequest = arSearchPolicy.pRequest;
    request->search.context = arSearchPolicy.context;
    return request;
}
}   // namespace ns_CombatPathingRequestGeneric_ctor_CombatBehaviorSearch

// @f4 0x1411a33d0  game/ai/combat/combatpathingrequestgeneric.h:58
namespace ns_CombatPathingRequestGeneric_ctor_CombatBehaviorSearch_2 {
extern uint8_t CombatPathingRequestGeneric_vftable_CombatPathingGoalPolicyInvestigateLocation[];
void CombatPathingRequest_ctor();

uint64_t * CombatPathingRequestGeneric_ctor_CombatBehaviorSearch_2(uint64_t *self)

{
  CombatPathingRequest_ctor();
  *self = (uint64_t)CombatPathingRequestGeneric_vftable_CombatPathingGoalPolicyInvestigateLocation;
  self[0x2d] = 0;
  self[0x2e] = 0;
  self[0x2f] = 0;
  self[0x35] = 0;
  self[0x36] = 0;
  *(uint8_t *)((int64_t)self + 0x1bc) = 0;
  *(uint32_t *)(self + 0x37) = 0x10000;
  return self;
}
}   // namespace ns_CombatPathingRequestGeneric_ctor_CombatBehaviorSearch_2

// @f4 0x1411a3430  game/ai/combat/combatpathingrequestgeneric.h:59
namespace ns_CombatPathingRequestGeneric_ctor_CombatBehaviorSearch_3 {
struct Object;
struct CombatPathingSearchPolicyStandard;

struct CombatPathingGoalPolicySearch
{
	char data[0x50];
};

struct Object
{
	void** pVtable;
	char pad08[0x160];
	CombatPathingGoalPolicySearch k168;
	unsigned __int64 u1b8;
	unsigned __int64 u1c0;
	unsigned __int64 u1c8;
};

struct CombatPathingSearchPolicyStandard
{
	unsigned __int64 pSearch;
	unsigned __int64 pRequest;
	unsigned __int64 u10;
};

extern void* CombatPathingRequestGeneric_vftable_CombatPathingGoalPolicySearch[];
void CombatPathingRequest_ctor();
void CombatPathingGoalPolicySearch_ctor(void*, unsigned __int64);

Object* CombatPathingRequestGeneric_ctor_CombatBehaviorSearch_3(Object* apThis, unsigned __int64 arGoalPolicy, CombatPathingSearchPolicyStandard* arSearchPolicy)
{
	CombatPathingRequest_ctor();
	apThis->pVtable = CombatPathingRequestGeneric_vftable_CombatPathingGoalPolicySearch;
	CombatPathingGoalPolicySearch_ctor(&apThis->k168, arGoalPolicy);
	apThis->u1b8 = arSearchPolicy->pSearch;
	apThis->u1c0 = arSearchPolicy->pRequest;
	apThis->u1c8 = arSearchPolicy->u10;
	return apThis;
}
}   // namespace ns_CombatPathingRequestGeneric_ctor_CombatBehaviorSearch_3

// @f4 0x1411a34a0  game/ai/combat/combatpathingrequestgeneric.h:58
namespace ns_CombatPathingRequestGeneric_ctor_CombatBehaviorSearch_4 {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

class CombatPathingRequest;
void CombatPathingRequest_ctor(CombatPathingRequest* request);

// The base of the combat pathing requests.  src: RTTI (base class name)
// Its own constructor is out of line in the game; here it is the one call.
class __declspec(novtable) CombatPathingRequest {
public:
    CombatPathingRequest() { CombatPathingRequest_ctor(this); }

    virtual void Unknown0();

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
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
};

// The array storage with its shared constructor, which the header does not declare yet.
struct PolicyArrayAllocator : BSTArrayHeapAllocator {
    PolicyArrayAllocator() { BSTArrayHeapAllocator_ctor(this); }
};

// The array base with its shared constructor, which the header does not declare yet.
struct PolicyArrayBase : BSTArrayBase {
    PolicyArrayBase() { BSTArrayBase_ctor(this); }
};

// An array laid out as the engine's dynamic array.
struct PolicyArray : PolicyArrayAllocator, PolicyArrayBase {
};

// The goal policy of a search request.  src: RTTI
class CombatNavmeshSearch;
class BSPathingLOSGridMap;
class CombatPathingGoalPolicySearch {
public:
    CombatPathingGoalPolicySearch() : unk00(0), unk08(0), unk10(0) {}

    CombatNavmeshSearch* unk00;
    uint32_t unk08;
    BSPathingLOSGridMap* unk10;
    PolicyArray unk18;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
};

// A set of path flags, assigned as a whole.
struct PathFlags {
    PathFlags& operator=(uint32_t flags)
    {
        value = flags;
        return *this;
    }

    uint32_t value;
};

// The standard search policy.  src: RTTI
class CombatPathingSearchPolicyStandard {
public:
    CombatPathingSearchPolicyStandard() : unk00(0), unk08(0), unk10(0), unk1C(false) { flags = 0x10000; }

    CombatNavmeshSearch* unk00;
    CombatPathingRequest* unk08;
    void* unk10;
    PathFlags flags;
    bool unk1C;
};

// A pathing request made of a goal policy and a search policy.  src: RTTI
template <class Goal, class Search>
class CombatPathingRequestGeneric : public CombatPathingRequest {
public:
    CombatPathingRequestGeneric();

    virtual void Unknown0();

    Goal goal;
    Search search;
};

// src: RTTI (the vtable this constructor installs)
template <class Goal, class Search>
CombatPathingRequestGeneric<Goal, Search>::CombatPathingRequestGeneric()
{
}

template CombatPathingRequestGeneric<CombatPathingGoalPolicySearch,
                                     CombatPathingSearchPolicyStandard>::CombatPathingRequestGeneric();
}   // namespace ns_CombatPathingRequestGeneric_ctor_CombatBehaviorSearch_4

// @f4 0x1411a3530  game/ai/combat/combatpathingrequestgeneric.h:59
namespace ns_CombatPathingRequestGeneric_ctor_CombatBehaviorSearch_5 {
uint64_t CombatPathingRequest_ctor();
struct InterlockedWord4At70 {
    uint8_t precedingFields[112];
    volatile long value;
};
struct InterlockedWord4At80 {
    uint8_t precedingFields[128];
    volatile long value;
};

extern unsigned char CombatPathingRequestGeneric_vftable_CombatPathingGoalPolicySearchWander[];

uint64_t CombatPathingRequestGeneric_ctor_CombatBehaviorSearch_5(uint64_t self, uint64_t arGoalPolicy, uint64_t arSearchPolicy)
{
    CombatPathingRequest_ctor();
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(CombatPathingRequestGeneric_vftable_CombatPathingGoalPolicySearchWander);
    const uint64_t value391 = *reinterpret_cast<const uint64_t*>(arGoalPolicy);
    *reinterpret_cast<uint64_t*>(self + 0x168) = value391;
    const uint32_t value491 = *reinterpret_cast<const uint32_t*>(arGoalPolicy + 0x8);
    *reinterpret_cast<uint32_t*>(self + 0x170) = value491;
    const uint64_t value581 = *reinterpret_cast<const uint64_t*>(arGoalPolicy + 0x10);
    *reinterpret_cast<uint64_t*>(self + 0x178) = value581;
    const uint64_t value691 = *reinterpret_cast<const uint64_t*>(arGoalPolicy + 0x10);
    if (!(value691 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At80*>(value691)->value);
    }
    const uint32_t value851 = *reinterpret_cast<const uint32_t*>(arGoalPolicy + 0x18);
    *reinterpret_cast<uint32_t*>(self + 0x180) = value851;
    const uint32_t value941 = *reinterpret_cast<const uint32_t*>(arGoalPolicy + 0x1c);
    *reinterpret_cast<uint32_t*>(self + 0x184) = value941;
    const uint32_t value1031 = *reinterpret_cast<const uint32_t*>(arGoalPolicy + 0x20);
    *reinterpret_cast<uint32_t*>(self + 0x188) = value1031;
    const uint64_t value1121 = *reinterpret_cast<const uint64_t*>(arGoalPolicy + 0x28);
    *reinterpret_cast<uint64_t*>(self + 0x190) = value1121;
    const uint64_t value1231 = *reinterpret_cast<const uint64_t*>(arGoalPolicy + 0x28);
    if (!(value1231 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At70*>(value1231)->value);
    }
    const uint64_t value1361 = *reinterpret_cast<const uint64_t*>(arSearchPolicy);
    *reinterpret_cast<uint64_t*>(self + 0x198) = value1361;
    const uint64_t value1461 = *reinterpret_cast<const uint64_t*>(arSearchPolicy + 0x8);
    *reinterpret_cast<uint64_t*>(self + 0x1a0) = value1461;
    const uint64_t value1571 = *reinterpret_cast<const uint64_t*>(arSearchPolicy + 0x10);
    *reinterpret_cast<uint64_t*>(self + 0x1a8) = value1571;
    return self;
}
}   // namespace ns_CombatPathingRequestGeneric_ctor_CombatBehaviorSearch_5

// @f4 0x1411a35f0  game/ai/combat/combatpathingrequestgeneric.h:58
namespace ns_CombatPathingRequestGeneric_ctor_CombatBehaviorSearch_6 {
struct Object
{
	void** pVtable;
	char pad08[0x160];
	volatile unsigned __int64 u168;
	volatile unsigned int u170;
	char pad174[0x4];
	volatile unsigned __int64 u178;
	char pad180[0x10];
	volatile unsigned __int64 u190;
	volatile unsigned __int64 u198;
	volatile unsigned __int64 u1a0;
	volatile unsigned int u1a8;
	volatile unsigned char u1ac;
};
extern void* CombatPathingRequestGeneric_vftable_CombatPathingGoalPolicySearchWander[];
void CombatPathingRequest_ctor(Object* apThis);

Object* CombatPathingRequestGeneric_ctor_CombatBehaviorSearch_6(Object* apThis)
{
	CombatPathingRequest_ctor(apThis);
	apThis->pVtable = CombatPathingRequestGeneric_vftable_CombatPathingGoalPolicySearchWander;
	apThis->u168 = 0;
	apThis->u170 = 0;
	apThis->u178 = 0;
	apThis->u190 = 0;
	apThis->u198 = 0;
	apThis->u1a0 = 0;
	apThis->u1ac = 0;
	apThis->u1a8 = 0x10000;
	return apThis;
}
}   // namespace ns_CombatPathingRequestGeneric_ctor_CombatBehaviorSearch_6

// @f4 0x1411a3650  game/ai/combat/CombatBlackboard.inl:580
namespace ns_CombatStaticBlackboard_ctor_CombatBehaviorContextSearch {
struct FieldInitializer
{
    typedef void (*InitializeMethod)(const FieldInitializer*, void*);
    const void* const* methods;
    const char* name;
    uint32_t offset;

    void Initialize(void* field) const
    {
        reinterpret_cast<InitializeMethod>(methods[3])(this, field);
    }
};

struct InitializationRegistry
{
    FieldInitializer** entries;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t count;
    uint32_t payloadAlignment;
    uint32_t payloadSize;
};

struct InitializableObject
{
    void* methods;
    void* owner;
    void* state;
    void* context;
    void* metadata;
    void* storage;
};

const InitializationRegistry* BSTSingletonImplicit_QInstance_CombatBehaviorContextSearch();

InitializableObject* CombatStaticBlackboard_ctor_CombatBehaviorContextSearch(InitializableObject* object)
{
    const InitializationRegistry* registry = BSTSingletonImplicit_QInstance_CombatBehaviorContextSearch();
    if (registry->count)
    {
        memset(object + 1, 0, registry->payloadSize);
        for (uint32_t index = 0; index < registry->count; ++index)
        {
            const FieldInitializer* initializer = registry->entries[index];
            initializer->Initialize(reinterpret_cast<uint8_t*>(object) + initializer->offset);
        }
    }
    return object;
}
}   // namespace ns_CombatStaticBlackboard_ctor_CombatBehaviorContextSearch

// @f4 0x1411a36d0
namespace ns_CombatStaticBlackboardMemberArray_ctor_CombatBehaviorContextSearch {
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
RecordArray* CombatStaticBlackboardMemberArray_ctor_CombatBehaviorContextSearch(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace ns_CombatStaticBlackboardMemberArray_ctor_CombatBehaviorContextSearch

// @f4 0x1411a36f0  game/ai/combat/CombatBehaviorSearch.h:43
namespace ns_CombatBehaviorContextSearch_ctor {
// src: PC_PDB_2019 0x1411a36f0
// CombatBehaviorContextSearch::CombatBehaviorContextSearch(): the static blackboard base, then no cover location,
// the investigate location at the default point, and the interrupt timer / search timestamp cleared to -FLT_MAX.

struct NiPoint3
{
    NiPoint3(const NiPoint3& rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
    float x, y, z;
};

extern const NiPoint3 NiPoint3_ZERO;   // default point

class TESWorldSpace;
class CombatCoverLocation;

// src: PC_PDB_2019 (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    T* m_pObject;
};

// src: PC_PDB_2019 (BGSWorldLocation)
class BGSWorldLocation
{
public:
    BGSWorldLocation() : Location(NiPoint3_ZERO), pWorldSpace(0) {}
    NiPoint3 Location;              // +00
    TESWorldSpace* pWorldSpace;     // +10
};

// src: PC_PDB_2019 (AITimer)
class AITimer
{
public:
    AITimer() : fStartTime(-FLT_MAX), fTargetTime(-FLT_MAX) {}
    float fStartTime;   // +00
    float fTargetTime;  // +04
};

// src: PC_PDB_2019 (AITimeStamp)
class AITimeStamp
{
public:
    AITimeStamp() : fTimeStamp(-FLT_MAX) {}
    float fTimeStamp;   // +00
};



// src: PC_PDB_2019 (CombatBehaviorContext<T>)
template <class T>
class CombatBehaviorContext
    : public CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<T, CombatBehaviorContextBase> >
{
};

// src: PC_PDB_2019 (CombatBehaviorContextSearch)
class CombatBehaviorContextSearch : public CombatBehaviorContext<CombatBehaviorContextSearch>
{
public:
    CombatBehaviorContextSearch();

    NiPointer<CombatCoverLocation> spCoverLocation;     // +00
    BGSWorldLocation InvestigateLocation;               // +08
    AITimer CheckInterruptTimer;                        // +20
    AITimeStamp fCurrentSearchStartTimeStamp;           // +28
    unsigned int uiCurrentSearchPriority;               // +2c
};

CombatBehaviorContextSearch::CombatBehaviorContextSearch() : uiCurrentSearchPriority(0)
{
}
}   // namespace ns_CombatBehaviorContextSearch_ctor

// @f4 0x1411a3750  game/ai/combat/CombatBehaviorSearch.h:85
namespace ns_CombatBehaviorSearch_ctor_uint {
struct CombatBehaviorStack
{
    char* pDataBuffer;
    uint64_t unk08;
    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    uint32_t unk14;
    union
    {
        CombatBehaviorStackFrame* pHeap;
        CombatBehaviorStackFrame kLocal[1];
    };

    CombatBehaviorStackFrame* GetFrames() { return bLocal ? kLocal : pHeap; }
    template <class T> T* GetData(uint32_t uiFrame) { return (T*)(pDataBuffer + GetFrames()[uiFrame].uiDataOffset); }
};

struct ObjectPtr
{
    CombatBehaviorStack* pStack;
    uint32_t uiIndex;

    template <class T> T* Get() const { return pStack->GetData<T>(uiIndex); }
};

class CombatBehaviorThread
{
public:
    ObjectPtr GetCurrentObject() const { return kCurrentObject; }

    uint8_t pad00[0x128];
    ObjectPtr kCurrentObject;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

extern float AITimer_fTimer;

class AITimeStamp
{
public:
    AITimeStamp() {}
    AITimeStamp(float af) : fTime(af) {}
    static AITimeStamp GetCurrent() { return AITimeStamp(AITimer_fTimer); }
    float fTime;
};

struct CombatBehaviorContextSearch
{
    uint8_t pad00[0x28];
    AITimeStamp kTime;
    uint32_t uiPriority;
};

template <class T>
class CombatBehaviorContextAction
{
};

class CombatBehaviorSearchAction : public CombatBehaviorContextAction<CombatBehaviorContextSearch>
{
public:
    CombatBehaviorSearchAction(uint32_t auiPriority);
};

inline CombatBehaviorSearchAction::CombatBehaviorSearchAction(uint32_t auiPriority)
{
    CombatBehaviorContextSearch* pContext = CombatBehaviorController_pCurrentThread->GetCurrentObject().Get<CombatBehaviorContextSearch>();
    pContext->uiPriority = auiPriority;
    pContext->kTime = AITimeStamp::GetCurrent();
}

class CombatPath;

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    T* m_pObject;
};

class AITimer
{
public:
    AITimer() : fStartTime(-3.402823466e+38F), fTargetTime(-3.402823466e+38F) {}
    float fStartTime;
    float fTargetTime;
};

class CombatBehaviorSearch : public CombatBehaviorSearchAction
{
public:
    CombatBehaviorSearch(uint32_t auiPriority);

    NiPointer<CombatPath> spPath;
    AITimer CheckTimer;
};

// src: PC_PDB_2019 0x1411a3750
CombatBehaviorSearch::CombatBehaviorSearch(uint32_t auiPriority) :
    CombatBehaviorSearchAction(auiPriority)
{
}
}   // namespace ns_CombatBehaviorSearch_ctor_uint

// @f4 0x1411a37d0  game/ai/combat/CombatBehaviorSearch.h:84
namespace ns_CombatBehaviorSearch_ctor {
struct CombatBehaviorSearch
{
	unsigned __int64 spPath;
	unsigned int CheckTimer_fStartTime;
	unsigned int CheckTimer_fTargetTime;
};


CombatBehaviorSearch* CombatBehaviorSearch_ctor(CombatBehaviorSearch* apThis)
{
	apThis->spPath = 0;
	apThis->CheckTimer_fStartTime = 0xff7fffff;
	apThis->CheckTimer_fTargetTime = 0xff7fffff;
	return apThis;
}
}   // namespace ns_CombatBehaviorSearch_ctor

// @f4 0x1411a37f0  game/ai/combat/CombatBehaviorSearch.h:74
namespace ns_CombatBehaviorSearchAction_ctor_uint {
struct CombatBehaviorStack
{
    char* pDataBuffer;
    uint64_t unk08;
    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    uint32_t unk14;
    union
    {
        CombatBehaviorStackFrame* pHeap;
        CombatBehaviorStackFrame kLocal[1];
    };

    CombatBehaviorStackFrame* GetFrames() { return bLocal ? kLocal : pHeap; }
    template <class T> T* GetData(uint32_t uiFrame) { return (T*)(pDataBuffer + GetFrames()[uiFrame].uiDataOffset); }
};

struct ObjectPtr
{
    CombatBehaviorStack* pStack;
    uint32_t uiIndex;

    template <class T> T* Get() const { return pStack->GetData<T>(uiIndex); }
};

class CombatBehaviorThread
{
public:
    ObjectPtr GetCurrentObject() const { return kCurrentObject; }

    uint8_t pad00[0x128];
    ObjectPtr kCurrentObject;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

extern float AITimer_fTimer;

class AITimeStamp
{
public:
    AITimeStamp() {}
    AITimeStamp(float af) : fTime(af) {}
    static AITimeStamp GetCurrent() { return AITimeStamp(AITimer_fTimer); }
    float fTime;
};

struct CombatBehaviorContextSearch
{
    uint8_t pad00[0x28];
    AITimeStamp kTime;
    uint32_t uiPriority;
};

template <class T>
class CombatBehaviorContextAction
{
};

class CombatBehaviorSearchAction : public CombatBehaviorContextAction<CombatBehaviorContextSearch>
{
public:
    CombatBehaviorSearchAction(uint32_t auiPriority);
};

// src: PC_PDB_2019 0x1411a37f0
CombatBehaviorSearchAction::CombatBehaviorSearchAction(uint32_t auiPriority)
{
    CombatBehaviorContextSearch* pContext = CombatBehaviorController_pCurrentThread->GetCurrentObject().Get<CombatBehaviorContextSearch>();
    pContext->uiPriority = auiPriority;
    pContext->kTime = AITimeStamp::GetCurrent();
}
}   // namespace ns_CombatBehaviorSearchAction_ctor_uint

// @f4 0x1411a3860  game/ai/combat/CombatBehaviorSearch.h:73
namespace ns_CombatBehaviorSearchAction_ctor {
class CombatBehaviorSearchAction;
void* CombatBehaviorSearchAction_ctor(CombatBehaviorSearchAction* value)
{
    return value;
}
}   // namespace ns_CombatBehaviorSearchAction_ctor

// @f4 0x1411a3870  game/ai/combat/CombatBehaviorSearch.h:149
namespace ns_CombatBehaviorSearchCenter_ctor_uint {

template <class T>
class NiPointer {
public:
    NiPointer& operator=(const NiPointer& ptr) { return operator=(ptr.m_pObject); }

    NiPointer& operator=(T* pNew) {
        T* pOld = m_pObject;
        if (pOld != pNew) {
            if (pNew) {
                pNew->IncRefCount();
            }
            m_pObject = pNew;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

// Array storage that lives in the owner while it fits (bit 31 of the capacity word set), else on the heap.
template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator {
public:
    void* GetBuffer() { return (uiCapacity & 0x80000000) ? cLocal : pHeap; }

    uint32_t uiCapacity;    // +0x00
    union {
        void* pHeap;
        char cLocal[SIZE];
    };                      // +0x08
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->GetBuffer())[auiIndex]; }
};


// The behavior stack: object storage plus the (node, storage offset) entry of each running node.
class CombatBehaviorStack {
public:
    char* pBuffer;              // +0x00
    uint32_t uiUnknown08;
    uint32_t uiTop;             // +0x0c, end of the used storage
    BSTArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, BSTSmallArrayHeapAllocator<0x100> > Entries;    // +0x10
};

// A node's object on a behavior stack, by entry index.
template <class T>
class CombatBehaviorStackEntryPtr {
public:
    T* Get() const { return reinterpret_cast<T*>(pStack->pBuffer + pStack->Entries[uiIndex].second); }

    CombatBehaviorStack* pStack;    // +0x00
    uint32_t uiIndex;               // +0x08
};




class CombatBehaviorThread : public CombatBehaviorStack {
public:
    void* pUnknown120;
    CombatBehaviorStackEntryPtr<CombatBehaviorContextBase> CurrentContext;    // +0x128
    CombatBehaviorTreeNode* pUnknown138;
    CombatBehaviorTreeNode* pUnknown140;
    uint32_t uiResult;          // +0x148, 0 = not failed, 1 = failed (SetFailed)
    uint32_t uiUnknown14C;
    void* pUnknown150;
    CombatBehaviorController* pController;    // +0x158
    CombatBehaviorThread* pParent;            // +0x160
};

// The behavior thread running on this thread (TLS).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatPath : public NiRefObject {
};

// The AI clock the timers measure against (bss, runtime-updated).
extern float AITimer_fTimer;

class AITimeStamp {
public:
    AITimeStamp(float afTime) : fTime(afTime) {}
    static AITimeStamp Now() { return AITimeStamp(AITimer_fTimer); }
    float fTime;
};

class CombatCoverLocation;
class CombatBehaviorContextSearch {
public:
    CombatCoverLocation* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    TESForm* pUnknown18;
    void* pUnknown20;
    AITimeStamp SearchTimeStamp;      // +0x28
    unsigned int uiSearchPriority;    // +0x2c
};

template <class T>
class CombatBehaviorContextAction {
public:
    static T* GetContext()
    {
        CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
        CombatBehaviorStackEntryPtr<CombatBehaviorContextBase> Context = pThread->CurrentContext;
        return reinterpret_cast<T*>(Context.Get());
    }
};

class CombatBehaviorSearchAction : public CombatBehaviorContextAction<CombatBehaviorContextSearch> {
public:
    CombatBehaviorSearchAction(unsigned int auiPriority)
    {
        CombatBehaviorContextSearch* pContext = GetContext();
        pContext->uiSearchPriority = auiPriority;
        pContext->SearchTimeStamp = AITimeStamp::Now();
    }
};

class CombatBehaviorSearchCenter : public CombatBehaviorSearchAction {
public:
    CombatBehaviorSearchCenter(unsigned int auiPriority);
    NiPointer<CombatPath> spPath;
};

// src: PC_PDB_2019 0x1411a3870
CombatBehaviorSearchCenter::CombatBehaviorSearchCenter(unsigned int auiPriority) :
    CombatBehaviorSearchAction(auiPriority)
{
    spPath.m_pObject = 0;
}
}   // namespace ns_CombatBehaviorSearchCenter_ctor_uint

// @f4 0x1411a38e0  game/ai/combat/CombatBehaviorSearch.h:148
Pointer* CombatBehaviorSearchCenter_ctor(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}

// @f4 0x1411a38f0
namespace ns_CombatBehaviorSearchInvestigateDoor_ctor {
struct CombatBehaviorSearchInvestigateDoor
{
	volatile unsigned __int64 u0;
	volatile unsigned int u8;
	volatile unsigned int uc;
	volatile unsigned int u10;
};


CombatBehaviorSearchInvestigateDoor* CombatBehaviorSearchInvestigateDoor_ctor(CombatBehaviorSearchInvestigateDoor* apThis)
{
	apThis->u0 = 0;
	apThis->u8 = 0;
	apThis->uc = 0xff7fffff;
	apThis->u10 = 0xff7fffff;
	return apThis;
}
}   // namespace ns_CombatBehaviorSearchInvestigateDoor_ctor

// @f4 0x1411a3910  game/ai/combat/CombatBehaviorSearch.h:185
namespace ns_CombatBehaviorSearchInvestigateFromCover_ctor {
void CombatBehaviorIdle_ctor(void*);

void* CombatBehaviorSearchInvestigateFromCover_ctor(void* apArg1)
{
    CombatBehaviorIdle_ctor(apArg1);
    *reinterpret_cast<uintptr_t*>(reinterpret_cast<uint8_t*>(apArg1) + 8) = 0;
    return apArg1;
}
}   // namespace ns_CombatBehaviorSearchInvestigateFromCover_ctor

// @f4 0x1411a3930  game/ai/combat/CombatBehaviorSearch.h:122
namespace ns_CombatBehaviorSearchLocation_ctor_uint {
struct ScrapStackEntry
{
    void* data;            // 00
    unsigned int offset;   // 08
    unsigned int pad0C;    // 0C
};

struct ScrapStackEntryArray
{
    unsigned int capacity;        // 00, high bit set while the entries are stored locally
    unsigned int pad04;           // 04
    union
    {
        ScrapStackEntry* heap;
        ScrapStackEntry local[16];
    } storage;                    // 08
    unsigned int size;            // 108

    ScrapStackEntry* GetData() { return (capacity & 0x80000000) ? storage.local : storage.heap; }
    ScrapStackEntry& operator[](unsigned int i) { return GetData()[i]; }
};

struct ScrapStack
{
    char* base;                   // 000
    unsigned long long unk08;     // 008
    ScrapStackEntryArray entries; // 010
};

struct FrameValue
{
    FrameValue(float v) : value(v) {}
    float value;
};

struct ScrapFrame
{
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    unsigned long long unk20;
    FrameValue value;             // 28
    unsigned int id;              // 2C
};

struct ScrapContext
{
    unsigned long long unk000;
    unsigned long long unk008;
    unsigned long long unk010;
    unsigned long long unk018;
    unsigned long long unk020;
    unsigned long long unk028;
    unsigned long long unk030;
    unsigned long long unk038;
    unsigned long long unk040;
    unsigned long long unk048;
    unsigned long long unk050;
    unsigned long long unk058;
    unsigned long long unk060;
    unsigned long long unk068;
    unsigned long long unk070;
    unsigned long long unk078;
    unsigned long long unk080;
    unsigned long long unk088;
    unsigned long long unk090;
    unsigned long long unk098;
    unsigned long long unk0A0;
    unsigned long long unk0A8;
    unsigned long long unk0B0;
    unsigned long long unk0B8;
    unsigned long long unk0C0;
    unsigned long long unk0C8;
    unsigned long long unk0D0;
    unsigned long long unk0D8;
    unsigned long long unk0E0;
    unsigned long long unk0E8;
    unsigned long long unk0F0;
    unsigned long long unk0F8;
    unsigned long long unk100;
    unsigned long long unk108;
    unsigned long long unk110;
    unsigned long long unk118;
    unsigned long long unk120;
    ScrapStack* stack;            // 128
    unsigned int current;         // 130
};

__declspec(thread) extern ScrapContext* CombatBehaviorController_pCurrentThread;

extern float AITimer_fTimer;

// A 3-float point with member-wise copy.
struct BGSWorldLocation
{
    BGSWorldLocation(const BGSWorldLocation& other) : x(other.x), y(other.y), z(other.z) {}
    float x;
    float y;
    float z;
};

extern BGSWorldLocation NiPoint3_ZERO;

// src: PC_PDB_2019 0x1411a3930
template <class T>
struct NiPointer
{
    NiPointer() : object(0) {}
    T* object;
};

class CombatPath;
class CombatCoverSearch;
class CombatCoverSearchResult;
class CombatCoverLocation;
class CombatAimController;
class Unknown_Object;

// src: PC_PDB_2019 0x1411a3930
struct AITimer
{
    AITimer() : start(-3.402823466e+38f), end(-3.402823466e+38f) {}
    float start;
    float end;
};

// src: PC_PDB_2019 0x1411a3930
struct CombatSearchLocation
{
    CombatSearchLocation() : location(NiPoint3_ZERO), hActor_iBits(0), fTimeStamp_fTimeStamp(-3.402823466e+38f), Flags_Flags(0) {}
    BGSWorldLocation location;     // 30
    unsigned int unk3C;           // 3C
    NiPointer<Unknown_Object> unk40; // 40
    unsigned int hActor_iBits;           // 48
    unsigned int eType;           // 4C
    float fTimeStamp_fTimeStamp;                  // 50
    unsigned int fRadius;           // 54
    unsigned int Flags_Flags;           // 58
    unsigned int unk5C;           // 5C
};

// src: PC_PDB_2019 0x1411a3930
struct BSPathingLocation
{
    BSPathingLocation();
    char unk00;
};

// src: PC_PDB_2019 0x1411a3930
struct CombatBehaviorSearchAction
{
    CombatBehaviorSearchAction(unsigned int auiPriority)
    {
        ScrapContext* context = CombatBehaviorController_pCurrentThread;
        unsigned int index = context->current;
        ScrapStack* stack = context->stack;
        ScrapFrame* frame = (ScrapFrame*)(stack->base + stack->entries[index].offset);
        frame->id = auiPriority;
        frame->value = FrameValue(AITimer_fTimer);
    }
};

// src: PC_PDB_2019 0x1411a3930
class CombatBehaviorSearchLocation : public CombatBehaviorSearchAction
{
public:
    CombatBehaviorSearchLocation(unsigned int auiPriority);

    NiPointer<CombatPath> spPath;                           // 00
    NiPointer<CombatCoverSearch> spCoverSearch;             // 08
    NiPointer<CombatCoverSearchResult> spCoverSearchResult; // 10
    NiPointer<CombatCoverLocation> spCoverLocation;         // 18
    NiPointer<CombatAimController> spAimController;         // 20
    AITimer CheckTimer;                                     // 28
    CombatSearchLocation SearchLocation;                    // 30
    BSPathingLocation SearchPathingLocation;                // 60
};

CombatBehaviorSearchLocation::CombatBehaviorSearchLocation(unsigned int auiPriority) : CombatBehaviorSearchAction(auiPriority)
{
}
}   // namespace ns_CombatBehaviorSearchLocation_ctor_uint

// @f4 0x1411a3a10  game/ai/combat/CombatBehaviorSearch.h:121
namespace ns_CombatBehaviorSearchLocation_ctor {
extern "C" {
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
}


struct CombatBehaviorSearchLocation {
    uint64_t spPath;
    uint64_t spCoverSearch;
    uint64_t spCoverSearchResult;
    uint64_t spCoverLocation;
    uint64_t spAimController;
    uint32_t CheckTimer_fStartTime;
    uint32_t CheckTimer_fTargetTime;
    float SearchLocation_WorldLoc_Point_x;
    float SearchLocation_WorldLoc_Point_y;
    float SearchLocation_WorldLoc_Point_z;
    uint64_t SearchLocation_WorldLoc_pSpace;
    uint32_t SearchLocation_hActor;
    uint32_t SearchLocation_eType;
    uint32_t SearchLocation_fTimeStamp;
    uint32_t SearchLocation_fRadius;
    uint32_t SearchLocation_Flags;
    BSPathingLocation SearchPathingLocation;
};

extern "C" void BSPathingLocation_ctor(BSPathingLocation* part);

CombatBehaviorSearchLocation* CombatBehaviorSearchLocation_ctor(CombatBehaviorSearchLocation* target)
{
    target->CheckTimer_fStartTime = 0xff7fffff;
    target->CheckTimer_fTargetTime = 0xff7fffff;
    memset(&target->spPath, 0, 0x28);
    target->SearchLocation_WorldLoc_Point_x = NiPoint3_ZERO;
    target->SearchLocation_WorldLoc_Point_y = NiPoint3_ZERO_y;
    __m128 third = _mm_load_ss(&NiPoint3_ZERO_z);
    target->SearchLocation_WorldLoc_pSpace = 0;
    _mm_store_ss(&target->SearchLocation_WorldLoc_Point_z, third);
    target->SearchLocation_hActor = 0;
    target->SearchLocation_fTimeStamp = 0xff7fffff;
    target->SearchLocation_Flags = 0;
    BSPathingLocation_ctor(&target->SearchPathingLocation);
    return target;
}
}   // namespace ns_CombatBehaviorSearchLocation_ctor

// @f4 0x1411a3ac0  game/ai/combat/CombatBehaviorSearch.h:104
namespace ns_CombatBehaviorSearchWander_ctor_uint {

template <class T>
class NiPointer {
public:
    NiPointer& operator=(const NiPointer& ptr) { return operator=(ptr.m_pObject); }

    NiPointer& operator=(T* pNew) {
        T* pOld = m_pObject;
        if (pOld != pNew) {
            if (pNew) {
                pNew->IncRefCount();
            }
            m_pObject = pNew;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

// Array storage that lives in the owner while it fits (bit 31 of the capacity word set), else on the heap.
template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator {
public:
    void* GetBuffer() { return (uiCapacity & 0x80000000) ? cLocal : pHeap; }

    uint32_t uiCapacity;    // +0x00
    union {
        void* pHeap;
        char cLocal[SIZE];
    };                      // +0x08
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->GetBuffer())[auiIndex]; }
};


// The behavior stack: object storage plus the (node, storage offset) entry of each running node.
class CombatBehaviorStack {
public:
    char* pBuffer;              // +0x00
    uint32_t uiUnknown08;
    uint32_t uiTop;             // +0x0c, end of the used storage
    BSTArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, BSTSmallArrayHeapAllocator<0x100> > Entries;    // +0x10
};

// A node's object on a behavior stack, by entry index.
template <class T>
class CombatBehaviorStackEntryPtr {
public:
    T* Get() const { return reinterpret_cast<T*>(pStack->pBuffer + pStack->Entries[uiIndex].second); }

    CombatBehaviorStack* pStack;    // +0x00
    uint32_t uiIndex;               // +0x08
};




class CombatBehaviorThread : public CombatBehaviorStack {
public:
    void* pUnknown120;
    CombatBehaviorStackEntryPtr<CombatBehaviorContextBase> CurrentContext;    // +0x128
    CombatBehaviorTreeNode* pUnknown138;
    CombatBehaviorTreeNode* pUnknown140;
    uint32_t uiResult;          // +0x148, 0 = not failed, 1 = failed (SetFailed)
    uint32_t uiUnknown14C;
    void* pUnknown150;
    CombatBehaviorController* pController;    // +0x158
    CombatBehaviorThread* pParent;            // +0x160
};

// The behavior thread running on this thread (TLS).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatPath : public NiRefObject {
};

// The AI clock the timers measure against (bss, runtime-updated).
extern float AITimer_fTimer;

class AITimeStamp {
public:
    AITimeStamp(float afTime) : fTime(afTime) {}
    static AITimeStamp Now() { return AITimeStamp(AITimer_fTimer); }
    float fTime;
};

class CombatCoverLocation;
class CombatBehaviorContextSearch {
public:
    CombatCoverLocation* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    TESForm* pUnknown18;
    void* pUnknown20;
    AITimeStamp SearchTimeStamp;      // +0x28
    unsigned int uiSearchPriority;    // +0x2c
};

template <class T>
class CombatBehaviorContextAction {
public:
    static T* GetContext()
    {
        CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
        CombatBehaviorStackEntryPtr<CombatBehaviorContextBase> Context = pThread->CurrentContext;
        return reinterpret_cast<T*>(Context.Get());
    }
};

class CombatBehaviorSearchAction : public CombatBehaviorContextAction<CombatBehaviorContextSearch> {
public:
    CombatBehaviorSearchAction(unsigned int auiPriority)
    {
        CombatBehaviorContextSearch* pContext = GetContext();
        pContext->uiSearchPriority = auiPriority;
        pContext->SearchTimeStamp = AITimeStamp::Now();
    }
};

class CombatBehaviorSearchWander : public CombatBehaviorSearchAction {
public:
    CombatBehaviorSearchWander(unsigned int auiPriority);
    NiPointer<CombatPath> spPath;
};

// src: PC_PDB_2019 0x1411a3ac0
CombatBehaviorSearchWander::CombatBehaviorSearchWander(unsigned int auiPriority) :
    CombatBehaviorSearchAction(auiPriority)
{
    spPath.m_pObject = 0;
}
}   // namespace ns_CombatBehaviorSearchWander_ctor_uint

// @f4 0x1411a3b30  game/ai/combat/CombatBehaviorSearch.h:103
namespace ns_CombatBehaviorSearchWander_ctor {
Pointer* CombatBehaviorSearchWander_ctor(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace ns_CombatBehaviorSearchWander_ctor

// @f4 0x1411a3b40  game/ai/combat/CombatBehaviorSearch.cpp:91
// The behavior tree object constructed here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeSearch {
    const void* const* vtable;
};

// vtable of CombatBehaviorTreeSearch (src: RTTI)
extern const void* const CombatBehaviorTreeSearch_vftable[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);

// src: RTTI + STRING "Search": constructor of CombatBehaviorTreeSearch
CombatBehaviorTreeSearch* ConstructCombatBehaviorTreeSearch(CombatBehaviorTreeSearch* tree)
{
    CombatBehaviorTree_ctor(tree, "Search");
    tree->vtable = CombatBehaviorTreeSearch_vftable;
    return tree;
}

// @f4 0x1411a3c10
namespace ns_CombatPathingGoalPolicySearch_ctor_CombatBehaviorSearch {
uint64_t BSTArray_NiPoint3_BSTArrayHeapAllocator_ctor_CombatCoverUtilities(uint64_t, uint64_t);
struct InterlockedWord4At70 {
    uint8_t precedingFields[112];
    volatile long value;
};
struct InterlockedWord4At80 {
    uint8_t precedingFields[128];
    volatile long value;
};

uint64_t CombatPathingGoalPolicySearch_ctor(uint64_t self, uint64_t arg2)
{
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(arg2);
    *reinterpret_cast<uint64_t*>(self) = value101;
    const uint32_t value221 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
    *reinterpret_cast<uint32_t*>(self + 0x8) = value221;
    const uint64_t value281 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
    *reinterpret_cast<uint64_t*>(self + 0x10) = value281;
    const uint64_t value361 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
    if (!(value361 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At80*>(value361)->value);
    }
    BSTArray_NiPoint3_BSTArrayHeapAllocator_ctor_CombatCoverUtilities((self + 0x18), (arg2 + 0x18));
    const uint32_t value651 = *reinterpret_cast<const uint32_t*>(arg2 + 0x30);
    *reinterpret_cast<uint32_t*>(self + 0x30) = value651;
    const uint32_t value711 = *reinterpret_cast<const uint32_t*>(arg2 + 0x34);
    *reinterpret_cast<uint32_t*>(self + 0x34) = value711;
    const uint32_t value771 = *reinterpret_cast<const uint32_t*>(arg2 + 0x38);
    *reinterpret_cast<uint32_t*>(self + 0x38) = value771;
    const uint32_t value831 = *reinterpret_cast<const uint32_t*>(arg2 + 0x3c);
    *reinterpret_cast<uint32_t*>(self + 0x3c) = value831;
    const uint32_t value891 = *reinterpret_cast<const uint32_t*>(arg2 + 0x40);
    *reinterpret_cast<uint32_t*>(self + 0x40) = value891;
    const uint32_t value951 = *reinterpret_cast<const uint32_t*>(arg2 + 0x44);
    *reinterpret_cast<uint32_t*>(self + 0x44) = value951;
    const uint64_t value1011 = *reinterpret_cast<const uint64_t*>(arg2 + 0x48);
    *reinterpret_cast<uint64_t*>(self + 0x48) = value1011;
    const uint64_t value1091 = *reinterpret_cast<const uint64_t*>(arg2 + 0x48);
    if (!(value1091 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At70*>(value1091)->value);
    }
    return self;
}
}   // namespace ns_CombatPathingGoalPolicySearch_ctor_CombatBehaviorSearch

// @f4 0x1411a3d40  game/ai/combat/CombatBehaviorSearch.cpp:220
namespace ns_CombatPathingGoalPolicySearch_ctor_CombatBehaviorSearch_2 {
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

// Where a combat actor searching for a target goes.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class CombatNavmeshSearch;
class BSPathingLOSGridMap;
class BSPathingLOSMap;
class CombatPathingGoalPolicySearch {
public:
    CombatPathingGoalPolicySearch();

    CombatNavmeshSearch* target;
    uint32_t flags;
    BSPathingLOSGridMap* area;
    BSTArray locations;
    uint8_t unknown30[0x18];
    BSPathingLOSMap* best;
};

// src: modding community (Buffout 4 PDB)
CombatPathingGoalPolicySearch::CombatPathingGoalPolicySearch() : target(0), flags(0), area(0), best(0)
{
}
}   // namespace ns_CombatPathingGoalPolicySearch_ctor_CombatBehaviorSearch_2

// @f4 0x1411a3e30  game/ai/combat/CombatBehaviorSearch.cpp:344
namespace ns_CombatSearchLockData_ctor_BSPointerHandle {
uint64_t PathingLockData_ctor_BSPointerHandle(uint64_t, uint64_t, uint8_t);

extern unsigned char CombatSearchLockData_vftable[];

uint64_t CombatSearchLockData_ctor_BSPointerHandle(uint64_t self, uint64_t ahActor)
{
    uint32_t outputValue1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(ahActor);
    outputValue1 = value1;
    PathingLockData_ctor_BSPointerHandle(self, reinterpret_cast<uintptr_t>(&outputValue1), 1);
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(CombatSearchLockData_vftable);
    return self;
}
}   // namespace ns_CombatSearchLockData_ctor_BSPointerHandle

// @f4 0x1411a3e60  game/ai/combat/CombatBehaviorSearch.cpp:343
namespace ns_CombatSearchLockData_ctor_CombatBehaviorSearch {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatSearchLockData_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatSearchLockData_ctor_CombatBehaviorSearch();
};
// Base class constructor.
void PathingLockData_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatSearchLockData_ctor_CombatBehaviorSearch()
{
    PathingLockData_ctor(this);
    vftable = CombatSearchLockData_vftable;
    return this;
}
}   // namespace ns_CombatSearchLockData_ctor_CombatBehaviorSearch

// @f4 0x1411a4410
namespace ns_CombatBehaviorContext_CombatBehaviorContextSearch_dtor {
// Array of pointers: the heap block and the element count, in the order the engine lays them out.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

PointerArray* BSTSingletonImplicit_QInstance_CombatBehaviorContextSearch(void* object);

void CombatBehaviorContext_CombatBehaviorContextSearch_dtor(void* object) {
    PointerArray* children = BSTSingletonImplicit_QInstance_CombatBehaviorContextSearch(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextSearch_dtor

// @f4 0x1411a4470
namespace ns_CombatBehaviorStaticBlackboard_dtor_CombatBehaviorContextSearch {
struct FieldHandler
{
    virtual void Unknown00();
    virtual void GetObjectSize();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Apply(void* field);   // 0x20

    char pad08[0x8];
    uint32_t offset;                   // 0x10: field offset inside the owning object
};

struct HandlerList
{
    FieldHandler** data;     // 0x00
    uint32_t capacity;                 // 0x08
    uint32_t pad0C;
    uint32_t size;                     // 0x10
};

HandlerList* BSTSingletonImplicit_QInstance_CombatBehaviorContextSearch(void* object);

// Runs every handler in the object's list on the field it describes.
void CombatBehaviorStaticBlackboard_dtor_CombatBehaviorContextSearch(char* object)
{
    HandlerList* handlers = BSTSingletonImplicit_QInstance_CombatBehaviorContextSearch(object);
    if (handlers->size)
    {
        for (uint32_t i = 0; i < handlers->size; ++i)
        {
            FieldHandler* handler = handlers->data[i];
            handler->Apply(object + handler->offset);
        }
    }
}
}   // namespace ns_CombatBehaviorStaticBlackboard_dtor_CombatBehaviorContextSearch

// @f4 0x1411a4620
namespace ns_CombatNavmeshSearchT_dtor_CombatPathingGoalPolicyInvestigateLocation_CombatPathingSearchPolicyTunnel {
struct NiRefObject
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long m_uiRefCount;
};

void CombatNavmeshSearch_dtor(void* apThis);

void CombatNavmeshSearchT_dtor_CombatPathingGoalPolicyInvestigateLocation_CombatPathingSearchPolicyTunnel(char* apThis)
{
	NiRefObject* pObject = *reinterpret_cast<NiRefObject**>(apThis + 0x1d8);
	if (pObject && _InterlockedDecrement(&pObject->m_uiRefCount) == 0)
		pObject->DeleteThis();
	CombatNavmeshSearch_dtor(apThis);
}
}   // namespace ns_CombatNavmeshSearchT_dtor_CombatPathingGoalPolicyInvestigateLocation_CombatPathingSearchPolicyTunnel

// @f4 0x1411a4650
namespace ns_CombatNavmeshSearchT_dtor_CombatPathingGoalPolicyInvestigateLocation {
struct NiRefObject
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long m_uiRefCount;
};

void CombatNavmeshSearch_dtor(void* apThis);

void CombatNavmeshSearchT_dtor_CombatPathingGoalPolicyInvestigateLocation(char* apThis)
{
	NiRefObject* pObject = *reinterpret_cast<NiRefObject**>(apThis + 0x1d8);
	if (pObject && _InterlockedDecrement(&pObject->m_uiRefCount) == 0)
		pObject->DeleteThis();
	CombatNavmeshSearch_dtor(apThis);
}
}   // namespace ns_CombatNavmeshSearchT_dtor_CombatPathingGoalPolicyInvestigateLocation

// @f4 0x1411a4680
namespace ns_CombatNavmeshSearchT_dtor_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyTunnel {
extern uint64_t BSTSingletonExplicit_pInstanceS_ActiveSetForAnimationDrivenAllowControlsRotationActorDescription;

void CombatPathingGoalPolicySearch_dtor(void*);
void CombatNavmeshSearch_dtor(void*);

void CombatNavmeshSearchT_dtor_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyTunnel(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x1d0;
    CombatPathingGoalPolicySearch_dtor(adjustedPtr);
    CombatNavmeshSearch_dtor(apArg1);
}
}   // namespace ns_CombatNavmeshSearchT_dtor_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyTunnel

// @f4 0x1411a46b0
namespace ns_CombatNavmeshSearchT_dtor_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyStandard {
extern uint64_t BSTSingletonExplicit_pInstanceS_ActiveSetForAnimationDrivenAllowControlsRotationActorDescription;

void CombatPathingGoalPolicySearch_dtor(void*);
void CombatNavmeshSearch_dtor(void*);

void CombatNavmeshSearchT_dtor_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyStandard(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x1d0;
    CombatPathingGoalPolicySearch_dtor(adjustedPtr);
    CombatNavmeshSearch_dtor(apArg1);
}
}   // namespace ns_CombatNavmeshSearchT_dtor_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyStandard

// @f4 0x1411a46e0
namespace ns_CombatNavmeshSearchT_dtor_CombatPathingGoalPolicySearchWander_CombatPathingSearchPolicyTunnel {
extern uint64_t BSTSingletonExplicit_pInstanceS_ActiveSetForAnimationDrivenAllowControlsRotationActorDescription;

void CombatPathingGoalPolicySearchWander_dtor(void*);
void CombatNavmeshSearch_dtor(void*);

void CombatNavmeshSearchT_dtor_CombatPathingGoalPolicySearchWander_CombatPathingSearchPolicyTunnel(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x1d0;
    CombatPathingGoalPolicySearchWander_dtor(adjustedPtr);
    CombatNavmeshSearch_dtor(apArg1);
}
}   // namespace ns_CombatNavmeshSearchT_dtor_CombatPathingGoalPolicySearchWander_CombatPathingSearchPolicyTunnel

// @f4 0x1411a4710
namespace ns_CombatNavmeshSearchT_dtor_CombatPathingGoalPolicySearchWander_CombatPathingSearchPolicyStandard {
extern uint64_t BSTSingletonExplicit_pInstanceS_ActiveSetForAnimationDrivenAllowControlsRotationActorDescription;

void CombatPathingGoalPolicySearchWander_dtor(void*);
void CombatNavmeshSearch_dtor(void*);

void CombatNavmeshSearchT_dtor_CombatPathingGoalPolicySearchWander_CombatPathingSearchPolicyStandard(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x1d0;
    CombatPathingGoalPolicySearchWander_dtor(adjustedPtr);
    CombatNavmeshSearch_dtor(apArg1);
}
}   // namespace ns_CombatNavmeshSearchT_dtor_CombatPathingGoalPolicySearchWander_CombatPathingSearchPolicyStandard

// @f4 0x1411a4740
namespace ns_CombatNavmeshSearchTunnel_dtor_CombatPathingGoalPolicyInvestigateLocation {
struct NiRefObject
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long m_uiRefCount;
};

void CombatNavmeshSearch_dtor(void* apThis);

void CombatNavmeshSearchTunnel_dtor_CombatPathingGoalPolicyInvestigateLocation(char* apThis)
{
	NiRefObject* pObject = *reinterpret_cast<NiRefObject**>(apThis + 0x1d8);
	if (pObject && _InterlockedDecrement(&pObject->m_uiRefCount) == 0)
		pObject->DeleteThis();
	CombatNavmeshSearch_dtor(apThis);
}
}   // namespace ns_CombatNavmeshSearchTunnel_dtor_CombatPathingGoalPolicyInvestigateLocation

// @f4 0x1411a4770
namespace ns_CombatNavmeshSearchTunnel_dtor_CombatPathingGoalPolicySearch {
extern uint64_t BSTSingletonExplicit_pInstanceS_ActiveSetForAnimationDrivenAllowControlsRotationActorDescription;

void CombatPathingGoalPolicySearch_dtor(void*);
void CombatNavmeshSearch_dtor(void*);

void CombatNavmeshSearchTunnel_dtor_CombatPathingGoalPolicySearch(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x1d0;
    CombatPathingGoalPolicySearch_dtor(adjustedPtr);
    CombatNavmeshSearch_dtor(apArg1);
}
}   // namespace ns_CombatNavmeshSearchTunnel_dtor_CombatPathingGoalPolicySearch

// @f4 0x1411a47a0
namespace ns_CombatNavmeshSearchTunnel_dtor_CombatPathingGoalPolicySearchWander {
extern uint64_t BSTSingletonExplicit_pInstanceS_ActiveSetForAnimationDrivenAllowControlsRotationActorDescription;

void CombatPathingGoalPolicySearchWander_dtor(void*);
void CombatNavmeshSearch_dtor(void*);

void CombatNavmeshSearchTunnel_dtor_CombatPathingGoalPolicySearchWander(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x1d0;
    CombatPathingGoalPolicySearchWander_dtor(adjustedPtr);
    CombatNavmeshSearch_dtor(apArg1);
}
}   // namespace ns_CombatNavmeshSearchTunnel_dtor_CombatPathingGoalPolicySearchWander

// @f4 0x1411a47d0
namespace ns_CombatPathBuilderT_dtor_CombatPathingGoalPolicyInvestigateLocation {
void CombatRayCastPath_dtor(void*);
void CombatPathBuilder_dtor(void*);

void CombatPathBuilderT_dtor_CombatPathingGoalPolicyInvestigateLocation(void* apArg1)
{
    CombatRayCastPath_dtor(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x80));
    CombatPathBuilder_dtor(apArg1);
}
}   // namespace ns_CombatPathBuilderT_dtor_CombatPathingGoalPolicyInvestigateLocation

// @f4 0x1411a47f0
namespace ns_CombatPathBuilderT_dtor_CombatPathingGoalPolicySearch {
void CombatRayCastPath_dtor(void*);
void CombatPathBuilder_dtor(void*);

void CombatPathBuilderT_dtor_CombatPathingGoalPolicySearch(void* apArg1)
{
    CombatRayCastPath_dtor(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x80));
    CombatPathBuilder_dtor(apArg1);
}
}   // namespace ns_CombatPathBuilderT_dtor_CombatPathingGoalPolicySearch

// @f4 0x1411a4810
namespace ns_CombatPathBuilderT_dtor_CombatPathingGoalPolicySearchWander {
void CombatRayCastPath_dtor(void*);
void CombatPathBuilder_dtor(void*);

void CombatPathBuilderT_dtor_CombatPathingGoalPolicySearchWander(void* apArg1)
{
    CombatRayCastPath_dtor(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x80));
    CombatPathBuilder_dtor(apArg1);
}
}   // namespace ns_CombatPathBuilderT_dtor_CombatPathingGoalPolicySearchWander

// @f4 0x1411a4890
namespace ns_CombatPathRequestGeneric_dtor_CombatPathingGoalPolicyInvestigateLocation {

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

// The part of a combat path request generic over the InvestigateLocation goal policy that this teardown touches: the
// reference-counted pointer at +0 and the goal's at +0x10.
struct CombatPathRequestInvestigateLocationa4890
{
	NiPointer<CombatPathingRequest> m_request;  // 0
	uint64_t unk8;  // 8
	NiPointer<NiRefObject>      m_goal;     // 10

	void CombatPathRequestGeneric_dtor_CombatPathingGoalPolicyInvestigateLocation();
};

// The teardown written out: the goal pointer is released first, then the request's pointer (members in reverse order).
void CombatPathRequestInvestigateLocationa4890::CombatPathRequestGeneric_dtor_CombatPathingGoalPolicyInvestigateLocation()
{
	m_goal.Release();
	m_request.Release();
}
}   // namespace ns_CombatPathRequestGeneric_dtor_CombatPathingGoalPolicyInvestigateLocation

// @f4 0x1411a48e0
namespace ns_CombatPathRequestGeneric_dtor_CombatPathingGoalPolicySearch {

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

// The part of a combat path request generic over the Search goal policy that this teardown touches: its
// reference-counted pointer, then the goal policy.
struct CombatPathRequestSearcha48e0
{
	NiPointer<CombatPathingRequest> m_request;  // 0
	CombatPathingGoalPolicySearch m_goalPolicy;  // 8

	void CombatPathRequestGeneric_dtor_CombatPathingGoalPolicySearch();
};

// The teardown written out: the goal policy first, then the pointer is released (members in reverse order).
void CombatPathRequestSearcha48e0::CombatPathRequestGeneric_dtor_CombatPathingGoalPolicySearch()
{
	m_goalPolicy.CombatPathingGoalPolicySearch_dtor();
	m_request.Release();
}
}   // namespace ns_CombatPathRequestGeneric_dtor_CombatPathingGoalPolicySearch

// @f4 0x1411a4920
namespace ns_CombatPathRequestGeneric_dtor_CombatPathingGoalPolicySearchWander {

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

// The part of a combat path request generic over the SearchWander goal policy that this teardown touches: its
// reference-counted pointer, then the goal policy.
struct CombatPathRequestSearchWandera4920
{
	NiPointer<CombatPathingRequest> m_request;  // 0
	CombatPathingGoalPolicySearchWander m_goalPolicy;  // 8

	void CombatPathRequestGeneric_dtor_CombatPathingGoalPolicySearchWander();
};

// The teardown written out: the goal policy first, then the pointer is released (members in reverse order).
void CombatPathRequestSearchWandera4920::CombatPathRequestGeneric_dtor_CombatPathingGoalPolicySearchWander()
{
	m_goalPolicy.CombatPathingGoalPolicySearchWander_dtor();
	m_request.Release();
}
}   // namespace ns_CombatPathRequestGeneric_dtor_CombatPathingGoalPolicySearchWander

// @f4 0x1411a4960  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyInvestigateLocation {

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

// The class's vtable. src: RTTI (??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyInvestigateLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@6B@
// at CombatPathT_vftable_36, the vtable this teardown installs).
extern const void* CombatPathT_vftable_36;

// A combat path (shared covered path, InvestigateLocation request, Location destination): the shared-path base part (torn down by CombatSharedPathT_CombatCoveredPath_dtor)
// up to +0xd0, then two reference-counted pointers of the request.
struct CombatPathInvestigateLocationa4960
{
	const void*  m_vtable;  // 00
	uint64_t     unk08;     // 08
	unsigned int unk10;     // 10
	unsigned int m_state;   // 14
	uint64_t unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;  // 18-57
	uint64_t unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90;  // 58-97
	uint64_t unk98, unkA0, unkA8, unkB0, unkB8, unkC0, unkC8;  // 98-CF
	NiPointer<CombatPathingRequest> m_request;  // D0
	uint64_t unkD8;  // D8-DF
	NiPointer<NiRefObject>      m_goal;     // E0

	void CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyInvestigateLocation();
	void CombatPath_Fail();
	void CombatSharedPathT_CombatCoveredPath_dtor();
};

// The destructor written out: installs the class's vtable, finishes the path when its state is 1 to 4, releases the
// pointers at +0xe0 and +0xd0, then the base part's teardown.
void CombatPathInvestigateLocationa4960::CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyInvestigateLocation()
{
	m_vtable = &CombatPathT_vftable_36;
	if (m_state - 1 <= 3) {
		CombatPath_Fail();
	}
	m_goal.Release();
	m_request.Release();
	CombatSharedPathT_CombatCoveredPath_dtor();
}
}   // namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyInvestigateLocation

// @f4 0x1411a49d0  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch {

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

// The class's vtable. src: RTTI (??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicySearch@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@6B@
// at CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch, the vtable this teardown installs).
extern const void* CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch;

// A combat path (shared covered path, Search request, None destination): the shared-path base part (torn down by CombatSharedPathT_CombatCoveredPath_dtor)
// up to +0xd0, then the request: its reference-counted pointer and its goal policy.
struct CombatPathSearcha49d0
{
	const void*  m_vtable;  // 00
	uint64_t     unk08;     // 08
	unsigned int unk10;     // 10
	unsigned int m_state;   // 14
	uint64_t unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;  // 18-57
	uint64_t unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90;  // 58-97
	uint64_t unk98, unkA0, unkA8, unkB0, unkB8, unkC0, unkC8;  // 98-CF
	NiPointer<CombatPathingRequest> m_request;  // D0
	CombatPathingGoalPolicySearch m_goalPolicy;  // D8

	void CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch();
	void CombatPath_Fail();
	void CombatSharedPathT_CombatCoveredPath_dtor();
};

// The destructor written out: installs the class's vtable, finishes the path when its state is 1 to 4, tears down the
// goal policy at +0xd8, releases the pointer at +0xd0, then the base part's teardown.
void CombatPathSearcha49d0::CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch()
{
	m_vtable = &CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch;
	if (m_state - 1 <= 3) {
		CombatPath_Fail();
	}
	m_goalPolicy.CombatPathingGoalPolicySearch_dtor();
	m_request.Release();
	CombatSharedPathT_CombatCoveredPath_dtor();
}
}   // namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch

// @f4 0x1411a4a30  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander {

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

// The class's vtable. src: RTTI (??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicySearchWander@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@6B@
// at CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander, the vtable this teardown installs).
extern const void* CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander;

// A combat path (shared covered path, SearchWander request, None destination): the shared-path base part (torn down by CombatSharedPathT_CombatCoveredPath_dtor)
// up to +0xd0, then the request: its reference-counted pointer and its goal policy.
struct CombatPathSearchWandera4a30
{
	const void*  m_vtable;  // 00
	uint64_t     unk08;     // 08
	unsigned int unk10;     // 10
	unsigned int m_state;   // 14
	uint64_t unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;  // 18-57
	uint64_t unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90;  // 58-97
	uint64_t unk98, unkA0, unkA8, unkB0, unkB8, unkC0, unkC8;  // 98-CF
	NiPointer<CombatPathingRequest> m_request;  // D0
	CombatPathingGoalPolicySearchWander m_goalPolicy;  // D8

	void CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander();
	void CombatPath_Fail();
	void CombatSharedPathT_CombatCoveredPath_dtor();
};

// The destructor written out: installs the class's vtable, finishes the path when its state is 1 to 4, tears down the
// goal policy at +0xd8, releases the pointer at +0xd0, then the base part's teardown.
void CombatPathSearchWandera4a30::CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander()
{
	m_vtable = &CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander;
	if (m_state - 1 <= 3) {
		CombatPath_Fail();
	}
	m_goalPolicy.CombatPathingGoalPolicySearchWander_dtor();
	m_request.Release();
	CombatSharedPathT_CombatCoveredPath_dtor();
}
}   // namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander

// @f4 0x1411a4a90  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyInvestigateLocation {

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

// The class's vtable. src: RTTI (??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyInvestigateLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@6B@
// at CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyInvestigateLocation, the vtable this teardown installs).
extern const void* CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyInvestigateLocation;

// A combat path (shared path, InvestigateLocation request, Location destination): the shared-path base part (torn down by CombatSharedPathT_CombatPath_dtor_CombatPath)
// up to +0x98, then two reference-counted pointers of the request.
struct CombatPathInvestigateLocationa4a90
{
	const void*  m_vtable;  // 00
	uint64_t     unk08;     // 08
	unsigned int unk10;     // 10
	unsigned int m_state;   // 14
	uint64_t unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;  // 18-57
	uint64_t unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90;  // 58-97
	NiPointer<CombatPathingRequest> m_request;  // 98
	uint64_t unkA0;  // A0-A7
	NiPointer<NiRefObject>      m_goal;     // A8

	void CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyInvestigateLocation();
	void CombatPath_Fail();
	void CombatSharedPathT_CombatPath_dtor_CombatPath();
};

// The destructor written out: installs the class's vtable, finishes the path when its state is 1 to 4, releases the
// pointers at +0xa8 and +0x98, then the base part's teardown.
void CombatPathInvestigateLocationa4a90::CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyInvestigateLocation()
{
	m_vtable = &CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyInvestigateLocation;
	if (m_state - 1 <= 3) {
		CombatPath_Fail();
	}
	m_goal.Release();
	m_request.Release();
	CombatSharedPathT_CombatPath_dtor_CombatPath();
}
}   // namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyInvestigateLocation

// @f4 0x1411a4b00  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch {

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

// The class's vtable. src: RTTI (??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicySearch@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@6B@
// at CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch, the vtable this teardown installs).
extern const void* CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch;

// A combat path (shared path, Search request, None destination): the shared-path base part (torn down by CombatSharedPathT_CombatPath_dtor_CombatPath)
// up to +0x98, then the request: its reference-counted pointer and its goal policy.
struct CombatPathSearcha4b00
{
	const void*  m_vtable;  // 00
	uint64_t     unk08;     // 08
	unsigned int unk10;     // 10
	unsigned int m_state;   // 14
	uint64_t unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;  // 18-57
	uint64_t unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90;  // 58-97
	NiPointer<CombatPathingRequest> m_request;  // 98
	CombatPathingGoalPolicySearch m_goalPolicy;  // A0

	void CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch();
	void CombatPath_Fail();
	void CombatSharedPathT_CombatPath_dtor_CombatPath();
};

// The destructor written out: installs the class's vtable, finishes the path when its state is 1 to 4, tears down the
// goal policy at +0xa0, releases the pointer at +0x98, then the base part's teardown.
void CombatPathSearcha4b00::CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch()
{
	m_vtable = &CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch;
	if (m_state - 1 <= 3) {
		CombatPath_Fail();
	}
	m_goalPolicy.CombatPathingGoalPolicySearch_dtor();
	m_request.Release();
	CombatSharedPathT_CombatPath_dtor_CombatPath();
}
}   // namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch

// @f4 0x1411a4b60  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander {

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

// The class's vtable. src: RTTI (??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicySearchWander@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@6B@
// at CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander, the vtable this teardown installs).
extern const void* CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander;

// A combat path (shared path, SearchWander request, None destination): the shared-path base part (torn down by CombatSharedPathT_CombatPath_dtor_CombatPath)
// up to +0x98, then the request: its reference-counted pointer and its goal policy.
struct CombatPathSearchWandera4b60
{
	const void*  m_vtable;  // 00
	uint64_t     unk08;     // 08
	unsigned int unk10;     // 10
	unsigned int m_state;   // 14
	uint64_t unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;  // 18-57
	uint64_t unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90;  // 58-97
	NiPointer<CombatPathingRequest> m_request;  // 98
	CombatPathingGoalPolicySearchWander m_goalPolicy;  // A0

	void CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander();
	void CombatPath_Fail();
	void CombatSharedPathT_CombatPath_dtor_CombatPath();
};

// The destructor written out: installs the class's vtable, finishes the path when its state is 1 to 4, tears down the
// goal policy at +0xa0, releases the pointer at +0x98, then the base part's teardown.
void CombatPathSearchWandera4b60::CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander()
{
	m_vtable = &CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander;
	if (m_state - 1 <= 3) {
		CombatPath_Fail();
	}
	m_goalPolicy.CombatPathingGoalPolicySearchWander_dtor();
	m_request.Release();
	CombatSharedPathT_CombatPath_dtor_CombatPath();
}
}   // namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander

// @f4 0x1411a4bc0  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyInvestigateLocation {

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

// The class's vtable. src: RTTI (??_7?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyInvestigateLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@6B@
// at CombatPathT_vftable_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyInvestigateLocation, the vtable this teardown installs).
extern const void* CombatPathT_vftable_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyInvestigateLocation;

// A combat path (covered path, InvestigateLocation request, Location destination): the CombatCoveredPath base part (destroyed by ~CombatCoveredPath)
// up to +0x78, then two reference-counted pointers of the request.
struct CombatPathInvestigateLocationa4bc0
{
	const void*  m_vtable;  // 00
	uint64_t     unk08;     // 08
	unsigned int unk10;     // 10
	unsigned int m_state;   // 14
	uint64_t unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;  // 18-57
	uint64_t unk58, unk60, unk68, unk70;  // 58-77
	NiPointer<CombatPathingRequest> m_request;  // 78
	uint64_t unk80;  // 80-87
	NiPointer<NiRefObject>      m_goal;     // 88

	void CombatPathT_dtor_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyInvestigateLocation();
	void CombatPath_Fail();
};

// The destructor written out: installs the class's vtable, finishes the path when its state is 1 to 4, releases the
// pointers at +0x88 and +0x78, then the base part's teardown.
void CombatPathInvestigateLocationa4bc0::CombatPathT_dtor_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyInvestigateLocation()
{
	m_vtable = &CombatPathT_vftable_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyInvestigateLocation;
	if (m_state - 1 <= 3) {
		CombatPath_Fail();
	}
	m_goal.Release();
	m_request.Release();
	reinterpret_cast<CombatCoveredPath*>(this)->CombatCoveredPath::~CombatCoveredPath();
}
}   // namespace ns_CombatPathT_dtor_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyInvestigateLocation

// @f4 0x1411a4c30  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch {
struct PathResource;

struct PathResourceDispatch
{
    void (*destroy)(PathResource* resource, uint32_t flags);
};

struct PathResource
{
    const PathResourceDispatch* dispatch;
    long referenceCount;
};

struct CoveredPath
{
    const void* dispatch;
    uint32_t referenceCount;
    uint32_t pathFlags;
    uint32_t requestId;
    uint32_t state;
    std::aligned_storage<0x60, 8>::type coveredPathState;
};

struct PathRequestStorage
{
    void* queue;
};

struct CombatPath
{
    CoveredPath path;
    PathResource* resource;
    PathRequestStorage request;
};

extern const void* const CombatPathT_vftable_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch[];

void CombatPath_Fail(CoveredPath* path);
void CombatPathingGoalPolicySearch_dtor(PathRequestStorage* request);
void CombatCoveredPath_dtor(CoveredPath* path);

void CombatPathT_dtor_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch(CombatPath* path)
{
    path->path.dispatch = CombatPathT_vftable_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch;
    if (path->path.state - 1 <= 3)
    {
        CombatPath_Fail(&path->path);
    }
    CombatPathingGoalPolicySearch_dtor(&path->request);
    PathResource* resource = path->resource;
    if (resource && !_InterlockedDecrement(&resource->referenceCount))
    {
        resource->dispatch->destroy(resource, 1);
    }
    return CombatCoveredPath_dtor(&path->path);
}
}   // namespace ns_CombatPathT_dtor_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch

// @f4 0x1411a4c90  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander {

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

// The class's vtable. src: RTTI (??_7?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicySearchWander@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@6B@
// at CombatPathT_vftable_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander, the vtable this teardown installs).
extern const void* CombatPathT_vftable_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander;

// A combat path (covered path, SearchWander request, None destination): the CombatCoveredPath base part (destroyed by ~CombatCoveredPath)
// up to +0x78, then the request: its reference-counted pointer and its goal policy.
struct CombatPathSearchWandera4c90
{
	const void*  m_vtable;  // 00
	uint64_t     unk08;     // 08
	unsigned int unk10;     // 10
	unsigned int m_state;   // 14
	uint64_t unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;  // 18-57
	uint64_t unk58, unk60, unk68, unk70;  // 58-77
	NiPointer<CombatPathingRequest> m_request;  // 78
	CombatPathingGoalPolicySearchWander m_goalPolicy;  // 80

	void CombatPathT_dtor_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander();
	void CombatPath_Fail();
};

// The destructor written out: installs the class's vtable, finishes the path when its state is 1 to 4, tears down the
// goal policy at +0x80, releases the pointer at +0x78, then the base part's teardown.
void CombatPathSearchWandera4c90::CombatPathT_dtor_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander()
{
	m_vtable = &CombatPathT_vftable_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander;
	if (m_state - 1 <= 3) {
		CombatPath_Fail();
	}
	m_goalPolicy.CombatPathingGoalPolicySearchWander_dtor();
	m_request.Release();
	reinterpret_cast<CombatCoveredPath*>(this)->CombatCoveredPath::~CombatCoveredPath();
}
}   // namespace ns_CombatPathT_dtor_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander

// @f4 0x1411a4cf0  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyInvestigateLocation {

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

// The class's vtable. src: RTTI (??_7?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyInvestigateLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@6B@
// at CombatPathT_vftable_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyInvestigateLocation, the vtable this teardown installs).
extern const void* CombatPathT_vftable_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyInvestigateLocation;

// A combat path (plain path, InvestigateLocation request, Location destination): the path base part (torn down by CombatPath_dtor)
// up to +0x40, then two reference-counted pointers of the request.
struct CombatPathInvestigateLocationa4cf0
{
	const void*  m_vtable;  // 00
	uint64_t     unk08;     // 08
	unsigned int unk10;     // 10
	unsigned int m_state;   // 14
	uint64_t unk18, unk20, unk28, unk30, unk38;  // 18-3F
	NiPointer<CombatPathingRequest> m_request;  // 40
	uint64_t unk48;  // 48-4F
	NiPointer<NiRefObject>      m_goal;     // 50

	void CombatPathT_dtor_CombatPath_CombatPathingGoalPolicyInvestigateLocation_CombatPathDestinationLocation();
	void CombatPath_Fail();
	void CombatPath_dtor();
};

// The destructor written out: installs the class's vtable, finishes the path when its state is 1 to 4, releases the
// pointers at +0x50 and +0x40, then the base part's teardown.
void CombatPathInvestigateLocationa4cf0::CombatPathT_dtor_CombatPath_CombatPathingGoalPolicyInvestigateLocation_CombatPathDestinationLocation()
{
	m_vtable = &CombatPathT_vftable_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyInvestigateLocation;
	if (m_state - 1 <= 3) {
		CombatPath_Fail();
	}
	m_goal.Release();
	m_request.Release();
	CombatPath_dtor();
}
}   // namespace ns_CombatPathT_dtor_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyInvestigateLocation

// @f4 0x1411a4d60  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch {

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

// The class's vtable. src: RTTI (??_7?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicySearch@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@6B@
// at CombatPathT_vftable_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch, the vtable this teardown installs).
extern const void* CombatPathT_vftable_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch;

// A combat path (plain path, Search request, None destination): the path base part (torn down by CombatPath_dtor)
// up to +0x40, then the request: its reference-counted pointer and its goal policy.
struct CombatPathSearcha4d60
{
	const void*  m_vtable;  // 00
	uint64_t     unk08;     // 08
	unsigned int unk10;     // 10
	unsigned int m_state;   // 14
	uint64_t unk18, unk20, unk28, unk30, unk38;  // 18-3F
	NiPointer<CombatPathingRequest> m_request;  // 40
	CombatPathingGoalPolicySearch m_goalPolicy;  // 48

	void CombatPathT_dtor_CombatPath_CombatPathingGoalPolicySearch_CombatPathDestinationNone();
	void CombatPath_Fail();
	void CombatPath_dtor();
};

// The destructor written out: installs the class's vtable, finishes the path when its state is 1 to 4, tears down the
// goal policy at +0x48, releases the pointer at +0x40, then the base part's teardown.
void CombatPathSearcha4d60::CombatPathT_dtor_CombatPath_CombatPathingGoalPolicySearch_CombatPathDestinationNone()
{
	m_vtable = &CombatPathT_vftable_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch;
	if (m_state - 1 <= 3) {
		CombatPath_Fail();
	}
	m_goalPolicy.CombatPathingGoalPolicySearch_dtor();
	m_request.Release();
	CombatPath_dtor();
}
}   // namespace ns_CombatPathT_dtor_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch

// @f4 0x1411a4dc0  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander {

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

// The class's vtable. src: RTTI (??_7?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicySearchWander@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@6B@
// at CombatPathT_vftable_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander, the vtable this teardown installs).
extern const void* CombatPathT_vftable_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander;

// A combat path (plain path, SearchWander request, None destination): the path base part (torn down by CombatPath_dtor)
// up to +0x40, then the request: its reference-counted pointer and its goal policy.
struct CombatPathSearchWandera4dc0
{
	const void*  m_vtable;  // 00
	uint64_t     unk08;     // 08
	unsigned int unk10;     // 10
	unsigned int m_state;   // 14
	uint64_t unk18, unk20, unk28, unk30, unk38;  // 18-3F
	NiPointer<CombatPathingRequest> m_request;  // 40
	CombatPathingGoalPolicySearchWander m_goalPolicy;  // 48

	void CombatPathT_dtor_CombatPath_CombatPathingGoalPolicySearchWander_CombatPathDestinationNone();
	void CombatPath_Fail();
	void CombatPath_dtor();
};

// The destructor written out: installs the class's vtable, finishes the path when its state is 1 to 4, tears down the
// goal policy at +0x48, releases the pointer at +0x40, then the base part's teardown.
void CombatPathSearchWandera4dc0::CombatPathT_dtor_CombatPath_CombatPathingGoalPolicySearchWander_CombatPathDestinationNone()
{
	m_vtable = &CombatPathT_vftable_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander;
	if (m_state - 1 <= 3) {
		CombatPath_Fail();
	}
	m_goalPolicy.CombatPathingGoalPolicySearchWander_dtor();
	m_request.Release();
	CombatPath_dtor();
}
}   // namespace ns_CombatPathT_dtor_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander

// @f4 0x1411a4e20
namespace ns_CombatPathingRequestGeneric_dtor_CombatPathingGoalPolicyInvestigateLocation {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};
struct Object
{
	char pad00[0x170];
	NiRefObject* p170;
};
void CombatPathingRequest_dtor(Object* apThis);

void CombatPathingRequestGeneric_dtor_CombatPathingGoalPolicyInvestigateLocation(Object* apThis)
{
	if (NiRefObject* p170 = apThis->p170)
	{
		if (_InterlockedDecrement(&p170->m_uiRefCount) == 0)
			p170->DeleteThis();
	}
	CombatPathingRequest_dtor(apThis);
}
}   // namespace ns_CombatPathingRequestGeneric_dtor_CombatPathingGoalPolicyInvestigateLocation

// @f4 0x1411a4e50
namespace ns_CombatPathingRequestGeneric_dtor_CombatPathingGoalPolicySearch {
// CombatPathingRequestGeneric_dtor_CombatPathingGoalPolicySearch: runs CombatPathingGoalPolicySearch_dtor on its part at +0x168, then CombatPathingRequest_dtor on itself.
// src: reasoned (name unknown)
struct CombatPathingGoalPolicySearch {
    uint64_t pSearch;  // 00

    void CombatPathingGoalPolicySearch_dtor();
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
    CombatPathingGoalPolicySearch part;  // 168

    void CombatPathingRequest_dtor();
    void CombatPathingRequestGeneric_dtor_CombatPathingGoalPolicySearch();
};

void Object::CombatPathingRequestGeneric_dtor_CombatPathingGoalPolicySearch()
{
    part.CombatPathingGoalPolicySearch_dtor();
    CombatPathingRequest_dtor();
}
}   // namespace ns_CombatPathingRequestGeneric_dtor_CombatPathingGoalPolicySearch

// @f4 0x1411a4e80
namespace ns_CombatPathingRequestGeneric_dtor_CombatPathingGoalPolicySearchWander {
// CombatPathingRequestGeneric_dtor_CombatPathingGoalPolicySearchWander: runs CombatPathingGoalPolicySearchWander_dtor on its part at +0x168, then CombatPathingRequest_dtor on itself.
// src: reasoned (name unknown)
struct CombatPathingGoalPolicySearchWander {
    uint64_t pSearch;  // 00

    void CombatPathingGoalPolicySearchWander_dtor();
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
    CombatPathingGoalPolicySearchWander part;  // 168

    void CombatPathingRequest_dtor();
    void CombatPathingRequestGeneric_dtor_CombatPathingGoalPolicySearchWander();
};

void Object::CombatPathingRequestGeneric_dtor_CombatPathingGoalPolicySearchWander()
{
    part.CombatPathingGoalPolicySearchWander_dtor();
    CombatPathingRequest_dtor();
}
}   // namespace ns_CombatPathingRequestGeneric_dtor_CombatPathingGoalPolicySearchWander

// @f4 0x1411a4eb0  game/ai/combat/CombatBlackboard.inl:601
namespace ns_CombatStaticBlackboard_dtor_CombatBehaviorContextSearch {
// Array of pointers: the heap block and the element count, in the order the engine lays them out.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// An object that can be visited through a virtual slot, placed at an offset inside its owner.
struct ChildLink {
    virtual void Slot0() = 0;
    virtual void GetObjectSize() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Visit(void* target) = 0;

    uint64_t Name_pData;
    uint32_t offset;
};

PointerArray* BSTSingletonImplicit_QInstance_CombatBehaviorContextSearch(void* object);

void CombatStaticBlackboard_dtor_CombatBehaviorContextSearch(void* object) {
    PointerArray* children = BSTSingletonImplicit_QInstance_CombatBehaviorContextSearch(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Visit(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace ns_CombatStaticBlackboard_dtor_CombatBehaviorContextSearch

// @f4 0x1411a4f10
namespace ns_CombatStaticBlackboardMemberArray_dtor_CombatBehaviorContextSearch {
void BSTArrayBase_dtor(BSTArrayBase* p);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* p);

struct Arr {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase          base;
};

void CombatStaticBlackboardMemberArray_dtor_CombatBehaviorContextSearch(Arr* self) {
    if (self->alloc.data) {
        self->alloc.Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(&self->alloc);
}
}   // namespace ns_CombatStaticBlackboardMemberArray_dtor_CombatBehaviorContextSearch

// @f4 0x1411a4f50
namespace ns_CombatBehaviorContextSearch_dtor {
// src: PDB 1.10.155
struct CombatCoverLocation
{
    virtual ~CombatCoverLocation();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

// src: PDB 1.10.155
struct StaticBlackboardMember
{
    typedef void (*DestroyField)(const StaticBlackboardMember*, void*);
    const void* const* methods;
    const char* name;
    unsigned int offset;

    void Destroy(void* field) const
    {
        enum { DestroySlot = 4 };
        reinterpret_cast<DestroyField>(methods[DestroySlot])(this, field);
    }
};

// src: PDB 1.10.155
struct StaticBlackboardMemberArray
{
    StaticBlackboardMember** entries;
    unsigned int capacity;
    unsigned int allocatorState;
    unsigned int count;
};

// src: PDB 1.10.155
StaticBlackboardMemberArray* BSTSingletonImplicit_QInstance_CombatBehaviorContextSearch();

// src: PDB 1.10.155
struct CombatBehaviorContextSearch
{
    CombatCoverLocation* spCoverLocation;
    ~CombatBehaviorContextSearch(); // src: PC_PDB_2019 0x1411a4f50
};

CombatBehaviorContextSearch::~CombatBehaviorContextSearch()
{
    CombatCoverLocation* cover = spCoverLocation;
    if (cover)
    {
        unsigned int newRefCount = _InterlockedDecrement(&cover->m_uiRefCount);
        if (newRefCount == 0)
            cover->DeleteThis();
    }

    StaticBlackboardMemberArray* registry = BSTSingletonImplicit_QInstance_CombatBehaviorContextSearch();
    if (registry->count)
    {
        for (unsigned int index = 0; index < registry->count; ++index)
        {
            const StaticBlackboardMember* member = registry->entries[index];
            member->Destroy(reinterpret_cast<uint8_t*>(this) + member->offset);
        }
    }
}
}   // namespace ns_CombatBehaviorContextSearch_dtor

// @f4 0x1411a5040
namespace ns_CombatBehaviorSearchLocation_dtor {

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

void BSPathingLocation_dtor(BSPathingLocation* a_member);

// An object with five reference-counted pointers at +0..+0x20 and a member at +0x60 with its own teardown.
struct CombatBehaviorSearchLocation
{
	NiPointer<NiRefObject>    m_object00;  // 00
	NiPointer<NiRefObject>    m_object08;  // 08
	NiPointer<NiRefObject>    m_object10;  // 10
	NiPointer<NiRefObject>    m_object18;  // 18
	NiPointer<NiRefObject>    m_object20;  // 20
	uint64_t                  CheckTimer;       // 28
	uint64_t                  unk30;       // 30
	uint64_t                  unk38;       // 38
	uint64_t                  SearchLocation_WorldLoc_pSpace;       // 40
	uint64_t                  unk48;       // 48
	uint64_t                  unk50;       // 50
	uint64_t                  unk58;       // 58
	BSPathingLocation  SearchPathingLocation;    // 60

	void CombatBehaviorSearchLocation_dtor();
};

// The teardown written out in destructor order: the member at +0x60 first, then the pointers from +0x20 down to +0.
void CombatBehaviorSearchLocation::CombatBehaviorSearchLocation_dtor()
{
	BSPathingLocation_dtor(&SearchPathingLocation);
	m_object20.Release();
	m_object18.Release();
	m_object10.Release();
	m_object08.Release();
	m_object00.Release();
}
}   // namespace ns_CombatBehaviorSearchLocation_dtor

// @f4 0x1411a50d0
namespace ns_CombatBehaviorSearchTakeCover_dtor {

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

// Five reference-counted pointers; CombatBehaviorSearchTakeCover_dtor releases them last to first.
struct CombatBehaviorSearchTakeCover
{
	NiPointer<NiRefObject> m_first;  // 00
	NiPointer<NiRefObject> m_second;  // 08
	NiPointer<NiRefObject> m_third;  // 10
	NiPointer<NiRefObject> m_fourth;  // 18
	NiPointer<NiRefObject> m_fifth;  // 20

	void CombatBehaviorSearchTakeCover_dtor();
};

void CombatBehaviorSearchTakeCover::CombatBehaviorSearchTakeCover_dtor()
{
	m_fifth.Release();
	m_fourth.Release();
	m_third.Release();
	m_second.Release();
	m_first.Release();
}
}   // namespace ns_CombatBehaviorSearchTakeCover_dtor

// @f4 0x1411a51a0
namespace ns_CombatPathingGoalPolicySearch_dtor {

extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t*,OwnedObject*,int);
void BSPathingLOSMap_dtor(void* object);
void BSTArrayBase_dtor(void* array);
void BSTArrayHeapAllocator_dtor(void* array);

struct BSPathingLOSGridMap
{
    virtual void unk00(int flags);
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t NavMeshToLOSGridMap_pTerminator;
    uint64_t unk28;
    uint64_t NavMeshToLOSGridMap_pTable;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t Center_pNavMesh;
    uint64_t Center_pNavMeshes;
    uint64_t Center_spCell;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t Lock;
    long iRefCount;
};


struct CombatPathingGoalPolicySearch
{
    uint64_t pSearch;
    uint64_t unk08;
    BSPathingLOSGridMap* spLOSGridMap;
    BSTArrayHeapAllocator allocator;
    BSTArrayBase arrayBase;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    BSPathingLOSMap* spLOSMap;
};

void CombatPathingGoalPolicySearch_dtor(CombatPathingGoalPolicySearch* holder)
{
    BSPathingLOSMap* ref70 = holder->spLOSMap;
    if (ref70 != 0)
    {
        if (_InterlockedDecrement(&ref70->iRefCount) == 0)
        {
            BSPathingLOSMap_dtor(ref70);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, (OwnedObject*)ref70, 0);
        }
    }

    if (holder->allocator.data != 0)
    {
        holder->allocator.Deallocate();
        holder->arrayBase.size = 0;
    }

    BSTArrayBase_dtor(&holder->arrayBase);
    BSTArrayHeapAllocator_dtor(&holder->allocator);

    BSPathingLOSGridMap* ref80 = holder->spLOSGridMap;
    if (ref80 != 0)
    {
        if (_InterlockedDecrement(&ref80->iRefCount) == 0)
            ref80->unk00(1);
    }
}
}   // namespace ns_CombatPathingGoalPolicySearch_dtor

// @f4 0x1411a5250
namespace ns_CombatPathingGoalPolicySearchWander_dtor {
extern "C" void BSPathingLOSMap_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool a);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct CombatPathingGoalPolicySearchWander {
    uint8_t unk00[0x10];
    BSPathingLOSGridMap* spLOSGridMap;
    uint8_t unk18[0x10];
    BSPathingLOSMap* spLOSMap;
};

struct RefCounted {
    uint8_t unk00[0x70];
    volatile long refCount;
};

struct RefCounted2 {
    uint8_t unk00[0x80];
    volatile long refCount;
};

extern "C" void CombatPathingGoalPolicySearchWander_dtor(CombatPathingGoalPolicySearchWander* self)
{
    void* rdi = self->spLOSMap;
    if (rdi != nullptr) {
        RefCounted* rc = reinterpret_cast<RefCounted*>(rdi);
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            BSPathingLOSMap_dtor(rdi);
            if (MemoryManager_Instance_uiinitFence != 2U) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, rdi, false);
        }
    }
    void* rcx = self->spLOSGridMap;
    if (rcx != nullptr) {
        RefCounted2* rc2 = reinterpret_cast<RefCounted2*>(rcx);
        if (_InterlockedDecrement(&rc2->refCount) == 0) {
            delete reinterpret_cast<BSPathingLOSGridMap*>(rcx);
        }
    }
}
}   // namespace ns_CombatPathingGoalPolicySearchWander_dtor

// @f4 0x1411a52f0  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_operator_assign_CombatBehaviorSearch {
extern "C" void BSPathingLOSMap_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct RefCounted {
    uint8_t unk00[0x70];
    volatile long refCount;
};

struct Cls {
    RefCounted* ptr;
};

extern "C" Cls* BSTSmartPointer_operator_assign_CombatBehaviorSearch(Cls* self, Cls* aRhs)
{
    RefCounted* rax = aRhs->ptr;
    RefCounted* rdi = self->ptr;
    if (rax != rdi) {
        if (rax != nullptr) {
            _InterlockedIncrement(&rax->refCount);
        }
        self->ptr = rax;
        if (rdi != nullptr) {
            if (_InterlockedDecrement(&rdi->refCount) == 0) {
                BSPathingLOSMap_dtor(rdi);
                if (MemoryManager_Instance_uiinitFence != 2U) {
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, rdi, false);
            }
        }
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_operator_assign_CombatBehaviorSearch

// @f4 0x1411a5370
namespace ns_CombatPathingGoalPolicyInvestigateLocation_operator_assign {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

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

// A record assigned field by field: an 8-byte value, a reference-counted pointer at +8, two 8-byte values, a 16-bit
// value, three 32-bit values from +0x28 and one at +0x38 (the 16-bit and 32-bit values at +0x22, +0x24 and +0x34 are
// not copied by this function).
struct CopiedRecord
{
	uint64_t               unk00;     // 00
	NiPointer<NiRefObject> m_object;  // 08
	uint64_t               unk10;     // 10
	uint64_t               unk18;     // 18
	uint16_t               unk20;     // 20
	uint16_t               unk22;     // 22 (not copied)
	uint32_t               unk24;     // 24 (not copied)
	uint32_t               unk28;     // 28
	uint32_t               unk2C;     // 2C
	uint32_t               unk30;     // 30
	uint32_t               unk34;     // 34 (not copied)
	uint32_t               unk38;     // 38

	CopiedRecord& CombatPathingGoalPolicyInvestigateLocation_operator_assign(const CopiedRecord& a_other);
};

// The assignment: the copied fields in order, the pointer by a counted assignment written out (take a reference on
// the new object, store it, drop the old one), and *this returned.
CopiedRecord& CopiedRecord::CombatPathingGoalPolicyInvestigateLocation_operator_assign(const CopiedRecord& a_other)
{
	unk00 = a_other.unk00;
	NiRefObject* old = m_object.m_object;
	NiRefObject* object = a_other.m_object.m_object;
	if (old != object) {
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_object.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
	unk10 = a_other.unk10;
	unk18 = a_other.unk18;
	unk20 = a_other.unk20;
	unk28 = a_other.unk28;
	unk2C = a_other.unk2C;
	unk30 = a_other.unk30;
	unk38 = a_other.unk38;
	return *this;
}
}   // namespace ns_CombatPathingGoalPolicyInvestigateLocation_operator_assign

// @f4 0x1411a53f0
namespace ns_CombatPathingGoalPolicySearchWander_operator_assign {
extern "C" void BSTSmartPointer_operator_assign_CombatBehaviorSearch(void* dst, void* src);

struct Cls {
    void* unk00;
    uint32_t unk08;
    uint8_t unk0c[4];
    void* unk10;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint8_t unk24[4];
    uint8_t unk28[0x58];
};

struct RefCounted {
    uint8_t unk00[0x80];
    volatile long refCount;
};

extern "C" Cls* CombatPathingGoalPolicySearchWander_operator_assign(Cls* self, Cls* other)
{
    self->unk00 = other->unk00;
    self->unk08 = other->unk08;
    void* rax = other->unk10;
    void* rcx = self->unk10;
    if (rax != rcx) {
        if (rax != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<RefCounted*>(rax)->refCount);
        }
        self->unk10 = rax;
        if (rcx != nullptr) {
            if (_InterlockedDecrement(&reinterpret_cast<RefCounted*>(rcx)->refCount) == 0) {
                delete reinterpret_cast<BSPathingLOSGridMap*>(rcx);
            }
        }
    }
    self->unk18 = other->unk18;
    self->unk1c = other->unk1c;
    self->unk20 = other->unk20;
    BSTSmartPointer_operator_assign_CombatBehaviorSearch(&self->unk28, &other->unk28);
    return self;
}
}   // namespace ns_CombatPathingGoalPolicySearchWander_operator_assign

// @f4 0x1411a5550
namespace ns_AutoRegisterCombatPathingRequestGeneric_vector_deleting_dtor_CombatBehaviorSearch {
// src: reasoned from the primary and secondary deleting destructor slots
struct PathingRequestCreator
{
    virtual void* AutoRegisterCombatPathingRequestGeneric_scalar_deleting_dtor_CombatPathingGoalPolicyInvestigateLocation(unsigned int flags) = 0;
};

struct PathingRequestRegistration
{
    virtual void* AutoRegisterCombatPathingRequestGeneric_scalar_deleting_dtor_CombatPathingGoalPolicyInvestigateLocation(unsigned int flags) = 0;
};

// src: RTTI AutoRegisterCombatPathingRequestGeneric
class CombatPathingGoalPolicyInvestigateLocation;
class CombatPathingSearchPolicyStandard;
class CombatPathDestinationLocation;

template <class GoalPolicy, class SearchPolicy, class Destination>
class AutoRegisterCombatPathingRequestGeneric : public PathingRequestCreator, public PathingRequestRegistration
{
public:
    AutoRegisterCombatPathingRequestGeneric() {}
    virtual void* AutoRegisterCombatPathingRequestGeneric_scalar_deleting_dtor_CombatPathingGoalPolicyInvestigateLocation(unsigned int flags);
};

template AutoRegisterCombatPathingRequestGeneric<CombatPathingGoalPolicyInvestigateLocation,
    CombatPathingSearchPolicyStandard, CombatPathDestinationLocation>::AutoRegisterCombatPathingRequestGeneric();
}   // namespace ns_AutoRegisterCombatPathingRequestGeneric_vector_deleting_dtor_CombatBehaviorSearch

// @f4 0x1411a555c
namespace ns_AutoRegisterCombatPathingRequestGeneric_vector_deleting_dtor_CombatBehaviorSearch_2 {
class CombatPathingGoalPolicySearch;
class CombatPathingSearchPolicyStandard;
class CombatPathDestinationNone;

struct PrimaryBase {
    virtual ~PrimaryBase();
    char pad[0x8];
};

struct SecondaryBase {
    virtual ~SecondaryBase();
};

template <class T1, class T2, class T3>
class AutoRegisterCombatPathingRequestGeneric : public PrimaryBase, public SecondaryBase {
public:
    // src: RTTI 0x1411a555c
    virtual ~AutoRegisterCombatPathingRequestGeneric();
};

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<AutoRegisterCombatPathingRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard, CombatPathDestinationNone> >();
}   // namespace ns_AutoRegisterCombatPathingRequestGeneric_vector_deleting_dtor_CombatBehaviorSearch_2

// @f4 0x1411a5568
namespace ns_AutoRegisterCombatPathingRequestGeneric_vector_deleting_dtor_CombatBehaviorSearch_3 {
// src: RTTI for the search request registration and its base classes.
class CombatPathingGoalPolicySearch;
class CombatPathingSearchPolicyStandard;
class CombatPathDestinationNone;
class BSPathingRequest;
class CombatPathingRequestBuilder;

template <class Goal, class Search>
class CombatPathingRequestGeneric;

template <class Request, class Base, int Type>
class AutoRegisterSmartPtrDerivedPathingType {
public:
    virtual ~AutoRegisterSmartPtrDerivedPathingType();

private:
    // src: reasoned registration links from the primary base size.
    AutoRegisterSmartPtrDerivedPathingType* previous;
    AutoRegisterSmartPtrDerivedPathingType* next;
};

// src: RTTI AutoRegisterCombatPathingRequestGeneric, secondary deleting destructor.
template <class Goal, class Search, class Destination>
class AutoRegisterCombatPathingRequestGeneric
    : public AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestGeneric<Goal, Search>, BSPathingRequest, 64>,
      public AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<Goal, Search>, CombatPathingRequestBuilder> {
public:
    AutoRegisterCombatPathingRequestGeneric() {}
    virtual ~AutoRegisterCombatPathingRequestGeneric() {}
};

template class AutoRegisterCombatPathingRequestGeneric<CombatPathingGoalPolicySearch,
                                                       CombatPathingSearchPolicyStandard,
                                                       CombatPathDestinationNone>;
}   // namespace ns_AutoRegisterCombatPathingRequestGeneric_vector_deleting_dtor_CombatBehaviorSearch_3

// @f4 0x1411a5574
namespace ns_AutoRegisterCombatPathingRequestGeneric_vector_deleting_dtor_CombatBehaviorSearch_4 {
class CombatPathingGoalPolicySearch;
class CombatPathingSearchPolicyStandard;
class CombatPathDestinationNone;

struct PrimaryBase {
    virtual ~PrimaryBase();
    char pad[0x18];
};

struct SecondaryBase {
    virtual ~SecondaryBase();
};

template <class T1, class T2, class T3>
class AutoRegisterCombatPathingRequestGeneric : public PrimaryBase, public SecondaryBase {
public:
    // src: RTTI 0x1411a5574
    virtual ~AutoRegisterCombatPathingRequestGeneric();
};

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<AutoRegisterCombatPathingRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard, CombatPathDestinationNone> >();
}   // namespace ns_AutoRegisterCombatPathingRequestGeneric_vector_deleting_dtor_CombatBehaviorSearch_4

// @f4 0x1411a5580
namespace ns_AutoRegisterCombatPathingRequestGeneric_vector_deleting_dtor_CombatBehaviorSearch_5 {
// src: RTTI, combat pathing registration classes
class CombatPath;

template<class Object>
class AutoRegisterCombatObject
{
public:
    virtual Object* Create();
};

template<class Goal, class Search> class CombatPathingRequestGeneric;

template<class Request, class Base, int Type>
class AutoRegisterSmartPtrDerivedPathingType
{
public:
    virtual ~AutoRegisterSmartPtrDerivedPathingType();
};


template<class Goal, class Search, class Destination>
class AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>,
    CombatPathRequestGeneric<Goal, Search>, Destination> >
{
public:
    virtual ~AutoRegisterCombatObject();
};

// src: RTTI, AutoRegisterCombatPathingRequestGeneric
template<class Goal, class Search, class Destination>
class AutoRegisterCombatPathingRequestGeneric :
    public AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestGeneric<Goal, Search>, BSPathingRequest, 64>,
    public AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<Goal, Search>, CombatPathingRequestBuilder>,
    public AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestGeneric<Goal, Search>, Destination> >,
    public AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<Goal, Search>, Destination> >,
    public AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<Goal, Search>, Destination> >,
    public AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<Goal, Search>, Destination> >
{
public:
    AutoRegisterCombatPathingRequestGeneric() {}
    virtual ~AutoRegisterCombatPathingRequestGeneric();
};

template AutoRegisterCombatPathingRequestGeneric<CombatPathingGoalPolicySearch,
    CombatPathingSearchPolicyStandard, CombatPathDestinationNone>::AutoRegisterCombatPathingRequestGeneric();
}   // namespace ns_AutoRegisterCombatPathingRequestGeneric_vector_deleting_dtor_CombatBehaviorSearch_5

// @f4 0x1411a558c
namespace ns_AutoRegisterCombatPathingRequestGeneric_vector_deleting_dtor_CombatBehaviorSearch_6 {
// src: PC_PDB_2019 0x1411a5ab0
class CombatPathingGoalPolicyInvestigateLocation;
class CombatPathingSearchPolicyStandard;
class CombatPathDestinationLocation;

// src: reasoned from the secondary destructor and the size of the primary base
struct RegistrationBase
{
    virtual ~RegistrationBase();
};

struct RequestRegistration
{
    virtual ~RequestRegistration();
};

// src: RTTI 0x1411a558c
// The secondary base shares the complete object's deleting destructor.
template <class Goal, class Search, class Destination>
class AutoRegisterCombatPathingRequestGeneric : public RegistrationBase, public RequestRegistration
{
public:
    AutoRegisterCombatPathingRequestGeneric() {}
    virtual ~AutoRegisterCombatPathingRequestGeneric() {}
};

template class AutoRegisterCombatPathingRequestGeneric<CombatPathingGoalPolicyInvestigateLocation,
    CombatPathingSearchPolicyStandard, CombatPathDestinationLocation>;
}   // namespace ns_AutoRegisterCombatPathingRequestGeneric_vector_deleting_dtor_CombatBehaviorSearch_6

// @f4 0x1411a5598
namespace ns_AutoRegisterCombatPathingRequestGeneric_vector_deleting_dtor_CombatBehaviorSearch_7 {
// src: RTTI, registration bases of AutoRegisterCombatPathingRequestGeneric
class CombatPathingGoalPolicyInvestigateLocation;
class CombatPathingSearchPolicyStandard;
class CombatPathDestinationLocation;
class BSPathingRequest;
class CombatPathingRequestBuilder;

template <class Goal, class Search>
class CombatPathingRequestGeneric;

template <class Request, class Base, int Capacity>
class AutoRegisterSmartPtrDerivedPathingType
{
public:
    virtual ~AutoRegisterSmartPtrDerivedPathingType();
    AutoRegisterSmartPtrDerivedPathingType* next;  // src: reasoned registration link
};

template <class Goal, class Search, class Destination>
class AutoRegisterCombatPathingRequestGeneric :
    public AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestGeneric<Goal, Search>, BSPathingRequest, 64>,
    public AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<Goal, Search>, CombatPathingRequestBuilder>
{
public:
    virtual ~AutoRegisterCombatPathingRequestGeneric() {}
};

// src: PC_PDB_2019 0x1411a5ab0
// The path builder factory shares its deleting destructor with the primary base.
template class AutoRegisterCombatPathingRequestGeneric<CombatPathingGoalPolicyInvestigateLocation,
    CombatPathingSearchPolicyStandard, CombatPathDestinationLocation>;
}   // namespace ns_AutoRegisterCombatPathingRequestGeneric_vector_deleting_dtor_CombatBehaviorSearch_7

// @f4 0x1411a55a4
namespace ns_AutoRegisterCombatPathingRequestGeneric_vector_deleting_dtor_CombatBehaviorSearch_8 {
class CombatPathingGoalPolicyInvestigateLocation;
class CombatPathingSearchPolicyStandard;
class CombatPathDestinationLocation;

struct PrimaryBase {
    virtual ~PrimaryBase();
    char pad[0x10];
};

struct SecondaryBase {
    virtual ~SecondaryBase();
};

template <class T1, class T2, class T3>
class AutoRegisterCombatPathingRequestGeneric : public PrimaryBase, public SecondaryBase {
public:
    // src: RTTI 0x1411a55a4
    virtual ~AutoRegisterCombatPathingRequestGeneric();
};

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<AutoRegisterCombatPathingRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard, CombatPathDestinationLocation> >();
}   // namespace ns_AutoRegisterCombatPathingRequestGeneric_vector_deleting_dtor_CombatBehaviorSearch_8

// @f4 0x1411a55b0
namespace ns_AutoRegisterCombatPathingRequestGeneric_vector_deleting_dtor_CombatBehaviorSearch_9 {
class CombatPathingGoalPolicyInvestigateLocation;
class CombatPathingSearchPolicyStandard;
class CombatPathDestinationLocation;

struct PrimaryBase {
    virtual ~PrimaryBase();
    char pad[0x18];
};

struct SecondaryBase {
    virtual ~SecondaryBase();
};

template <class T1, class T2, class T3>
class AutoRegisterCombatPathingRequestGeneric : public PrimaryBase, public SecondaryBase {
public:
    // src: RTTI 0x1411a55b0
    virtual ~AutoRegisterCombatPathingRequestGeneric();
};

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<AutoRegisterCombatPathingRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard, CombatPathDestinationLocation> >();
}   // namespace ns_AutoRegisterCombatPathingRequestGeneric_vector_deleting_dtor_CombatBehaviorSearch_9

// @f4 0x1411a55bc
namespace ns_AutoRegisterCombatPathingRequestGeneric_vector_deleting_dtor_CombatBehaviorSearch_10 {
class CombatPathingGoalPolicyInvestigateLocation;
class CombatPathingSearchPolicyStandard;
class CombatPathDestinationLocation;

struct PrimaryBase {
    virtual ~PrimaryBase();
    char pad[0x20];
};

struct SecondaryBase {
    virtual ~SecondaryBase();
};

template <class T1, class T2, class T3>
class AutoRegisterCombatPathingRequestGeneric : public PrimaryBase, public SecondaryBase {
public:
    // src: RTTI 0x1411a55bc
    virtual ~AutoRegisterCombatPathingRequestGeneric();
};

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<AutoRegisterCombatPathingRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard, CombatPathDestinationLocation> >();
}   // namespace ns_AutoRegisterCombatPathingRequestGeneric_vector_deleting_dtor_CombatBehaviorSearch_10

// @f4 0x1411a55c8
namespace ns_AutoRegisterCombatPathingRequestGeneric_vector_deleting_dtor_CombatBehaviorSearch_11 {
class CombatPathingGoalPolicySearchWander;
class CombatPathingSearchPolicyStandard;
class CombatPathDestinationNone;

struct PrimaryBase {
    virtual ~PrimaryBase();
};

struct SecondaryBase {
    virtual ~SecondaryBase();
};

template <class T1, class T2, class T3>
class AutoRegisterCombatPathingRequestGeneric : public PrimaryBase, public SecondaryBase {
public:
    // src: RTTI 0x1411a55c8
    virtual ~AutoRegisterCombatPathingRequestGeneric();
};

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<AutoRegisterCombatPathingRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard, CombatPathDestinationNone> >();
}   // namespace ns_AutoRegisterCombatPathingRequestGeneric_vector_deleting_dtor_CombatBehaviorSearch_11

// @f4 0x1411a55d4
namespace ns_AutoRegisterCombatPathingRequestGeneric_vector_deleting_dtor_CombatBehaviorSearch_12 {
// src: RTTI, SearchWander registration and its pathing interfaces.
class CombatPathingGoalPolicySearchWander;
class CombatPathingSearchPolicyStandard;
class CombatPathDestinationNone;
class BSPathingRequest;
class CombatPathingRequestBuilder;

template <class Goal, class Search>
class CombatPathingRequestGeneric;

template <class Request, class Base, int Type>
class AutoRegisterSmartPtrDerivedPathingType {
public:
    virtual ~AutoRegisterSmartPtrDerivedPathingType();

    // src: Inferred registration link from the secondary base position.
    AutoRegisterSmartPtrDerivedPathingType* next;
};

// src: RTTI, secondary deleting destructor for the SearchWander registration.
template <class Goal, class Search, class Destination>
class AutoRegisterCombatPathingRequestGeneric
    : public AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestGeneric<Goal, Search>, BSPathingRequest, 64>,
      public AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<Goal, Search>, CombatPathingRequestBuilder> {
public:
    AutoRegisterCombatPathingRequestGeneric() {}
    virtual ~AutoRegisterCombatPathingRequestGeneric();
};

template AutoRegisterCombatPathingRequestGeneric<CombatPathingGoalPolicySearchWander,
                                                        CombatPathingSearchPolicyStandard,
                                                        CombatPathDestinationNone>::AutoRegisterCombatPathingRequestGeneric();
}   // namespace ns_AutoRegisterCombatPathingRequestGeneric_vector_deleting_dtor_CombatBehaviorSearch_12

// @f4 0x1411a55e0
namespace ns_AutoRegisterCombatPathingRequestGeneric_vector_deleting_dtor_CombatBehaviorSearch_13 {
class CombatPathingGoalPolicySearchWander;
class CombatPathingSearchPolicyStandard;
class CombatPathDestinationNone;

struct PrimaryBase {
    virtual ~PrimaryBase();
    char pad[0x10];
};

struct SecondaryBase {
    virtual ~SecondaryBase();
};

template <class T1, class T2, class T3>
class AutoRegisterCombatPathingRequestGeneric : public PrimaryBase, public SecondaryBase {
public:
    // src: RTTI 0x1411a55e0
    virtual ~AutoRegisterCombatPathingRequestGeneric();
};

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<AutoRegisterCombatPathingRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard, CombatPathDestinationNone> >();
}   // namespace ns_AutoRegisterCombatPathingRequestGeneric_vector_deleting_dtor_CombatBehaviorSearch_13

// @f4 0x1411a55ec
namespace ns_AutoRegisterCombatPathingRequestGeneric_vector_deleting_dtor_CombatBehaviorSearch_14 {
// src: RTTI, registration classes and policy types
class CombatPathingGoalPolicySearchWander;
class CombatPathingSearchPolicyStandard;
class CombatPathDestinationNone;
class BSPathingRequest;
class CombatPathingRequestBuilder;
class CombatPath;
class CombatCoveredPath;
template <class Goal, class Search> class CombatPathingRequestGeneric;
template <class Goal, class Search> class CombatPathRequestGeneric;
template <class Path, class Request, class Destination> class CombatPathT;
template <class Path> class CombatSharedPathT;

template <class Request, class Base, int Capacity>
class AutoRegisterSmartPtrDerivedPathingType {
public:
    virtual ~AutoRegisterSmartPtrDerivedPathingType();
};

template <class T>
class AutoRegisterCombatObject {
public:
    virtual ~AutoRegisterCombatObject();
};

// src: reasoned layout of the registrations preceding the shared path creator
template <class Goal, class Search, class Destination>
class PathingRegistrations :
    public AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestGeneric<Goal, Search>, BSPathingRequest, 64> {
    AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<Goal, Search>, CombatPathingRequestBuilder> builder;
    AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestGeneric<Goal, Search>, Destination> > path;
    AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<Goal, Search>, Destination> > coveredPath;
};

// src: RTTI, secondary virtual destructor of the shared path registration
template <class Goal, class Search, class Destination>
class AutoRegisterCombatPathingRequestGeneric :
    public PathingRegistrations<Goal, Search, Destination>,
    public AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<Goal, Search>, Destination> > {
public:
    AutoRegisterCombatPathingRequestGeneric() {}
    virtual ~AutoRegisterCombatPathingRequestGeneric() {}
};

// src: PC_PDB_2019 0x1411a55ec
// The suggested smart pointer name conflicts with the destructor slot identified by RTTI.
template class AutoRegisterCombatPathingRequestGeneric<CombatPathingGoalPolicySearchWander,
    CombatPathingSearchPolicyStandard, CombatPathDestinationNone>;
}   // namespace ns_AutoRegisterCombatPathingRequestGeneric_vector_deleting_dtor_CombatBehaviorSearch_14

// @f4 0x1411a55f8
namespace ns_AutoRegisterCombatPathingRequestGeneric_vector_deleting_dtor_CombatBehaviorSearch_15 {
class CombatPathingGoalPolicySearchWander;
class CombatPathingSearchPolicyStandard;
class CombatPathDestinationNone;

struct PrimaryBase {
    virtual ~PrimaryBase();
    char pad[0x20];
};

struct SecondaryBase {
    virtual ~SecondaryBase();
};

template <class T1, class T2, class T3>
class AutoRegisterCombatPathingRequestGeneric : public PrimaryBase, public SecondaryBase {
public:
    // src: RTTI 0x1411a55f8
    virtual ~AutoRegisterCombatPathingRequestGeneric();
};

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<AutoRegisterCombatPathingRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard, CombatPathDestinationNone> >();
}   // namespace ns_AutoRegisterCombatPathingRequestGeneric_vector_deleting_dtor_CombatBehaviorSearch_15

// @f4 0x1411a5604
namespace ns_AutoRegisterCombatPathingRequestGenericPath_vector_deleting_dtor_CombatBehaviorSearch {
class CombatPathingGoalPolicyInvestigateLocation;
class CombatPathingSearchPolicyStandard;
class CombatPathDestinationLocation;

struct PrimaryBase {
    virtual ~PrimaryBase();
};

struct SecondaryBase {
    virtual ~SecondaryBase();
};

template <class T1, class T2, class T3>
class AutoRegisterCombatPathingRequestGenericPath : public PrimaryBase, public SecondaryBase {
public:
    // src: RTTI 0x1411a5604
    virtual ~AutoRegisterCombatPathingRequestGenericPath();
};

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<AutoRegisterCombatPathingRequestGenericPath<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard, CombatPathDestinationLocation> >();
}   // namespace ns_AutoRegisterCombatPathingRequestGenericPath_vector_deleting_dtor_CombatBehaviorSearch

// @f4 0x1411a5610
namespace ns_AutoRegisterCombatPathingRequestGenericPath_vector_deleting_dtor_CombatBehaviorSearch_2 {
class CombatPathingGoalPolicyInvestigateLocation;
class CombatPathingSearchPolicyStandard;
class CombatPathDestinationLocation;

struct PrimaryBase {
    virtual ~PrimaryBase();
    char pad[0x8];
};

struct SecondaryBase {
    virtual ~SecondaryBase();
};

template <class T1, class T2, class T3>
class AutoRegisterCombatPathingRequestGenericPath : public PrimaryBase, public SecondaryBase {
public:
    // src: RTTI 0x1411a5610
    virtual ~AutoRegisterCombatPathingRequestGenericPath();
};

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<AutoRegisterCombatPathingRequestGenericPath<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard, CombatPathDestinationLocation> >();
}   // namespace ns_AutoRegisterCombatPathingRequestGenericPath_vector_deleting_dtor_CombatBehaviorSearch_2

// @f4 0x1411a561c
namespace ns_AutoRegisterCombatPathingRequestGenericPath_vector_deleting_dtor_CombatBehaviorSearch_3 {
class CombatPathingGoalPolicyInvestigateLocation;
class CombatPathingSearchPolicyStandard;
class CombatPathDestinationLocation;

struct PrimaryBase {
    virtual ~PrimaryBase();
    char pad[0x10];
};

struct SecondaryBase {
    virtual ~SecondaryBase();
};

template <class T1, class T2, class T3>
class AutoRegisterCombatPathingRequestGenericPath : public PrimaryBase, public SecondaryBase {
public:
    // src: RTTI 0x1411a561c
    virtual ~AutoRegisterCombatPathingRequestGenericPath();
};

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<AutoRegisterCombatPathingRequestGenericPath<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard, CombatPathDestinationLocation> >();
}   // namespace ns_AutoRegisterCombatPathingRequestGenericPath_vector_deleting_dtor_CombatBehaviorSearch_3

// @f4 0x1411a5628
namespace ns_AutoRegisterCombatPathingRequestGenericPath_vector_deleting_dtor_CombatBehaviorSearch_4 {
class CombatPathingGoalPolicySearch;
class CombatPathingSearchPolicyStandard;
class CombatPathDestinationNone;

struct PrimaryBase {
    virtual ~PrimaryBase();
};

struct SecondaryBase {
    virtual ~SecondaryBase();
};

template <class T1, class T2, class T3>
class AutoRegisterCombatPathingRequestGenericPath : public PrimaryBase, public SecondaryBase {
public:
    // src: RTTI 0x1411a5628
    virtual ~AutoRegisterCombatPathingRequestGenericPath();
};

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<AutoRegisterCombatPathingRequestGenericPath<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard, CombatPathDestinationNone> >();
}   // namespace ns_AutoRegisterCombatPathingRequestGenericPath_vector_deleting_dtor_CombatBehaviorSearch_4

// @f4 0x1411a5634
namespace ns_AutoRegisterCombatPathingRequestGenericPath_vector_deleting_dtor_CombatBehaviorSearch_5 {
// src: RTTI for the four registration bases and their path types
class CombatPath;
class CombatCoveredPath;
class CombatPathingGoalPolicySearch;
class CombatPathingSearchPolicyStandard;
class CombatPathDestinationNone;

template <class Path> class CombatSharedPathT;
template <class Goal, class Search> class CombatPathRequestGeneric;
template <class Path, class Request, class Destination> class CombatPathT;

template <class T>
class AutoRegisterCombatObject
{
public:
    virtual ~AutoRegisterCombatObject();
};


// src: RTTI for the path and covered path registrations
template <class Request, class Destination>
class PathRegistrations : public AutoRegisterCombatObject<CombatPathT<CombatPath, Request, Destination> >
{
    AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, Request, Destination> > coveredPath;
};

// src: RTTI for the shared path registration base
template <class Goal, class Search, class Destination>
class AutoRegisterCombatPathingRequestGenericPath :
    public PathRegistrations<CombatPathRequestGeneric<Goal, Search>, Destination>,
    public AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>,
        CombatPathRequestGeneric<Goal, Search>, Destination> >
{
public:
    AutoRegisterCombatPathingRequestGenericPath() {}
    virtual ~AutoRegisterCombatPathingRequestGenericPath() {}

private:
    AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>,
        CombatPathRequestGeneric<Goal, Search>, Destination> > sharedCoveredPath;
};

// src: RTTI 0x1411a5634
template class AutoRegisterCombatPathingRequestGenericPath<CombatPathingGoalPolicySearch,
    CombatPathingSearchPolicyStandard, CombatPathDestinationNone>;
}   // namespace ns_AutoRegisterCombatPathingRequestGenericPath_vector_deleting_dtor_CombatBehaviorSearch_5

// @f4 0x1411a5640
namespace ns_AutoRegisterCombatPathingRequestGenericPath_vector_deleting_dtor_CombatBehaviorSearch_6 {
class CombatPathingGoalPolicySearch;
class CombatPathingSearchPolicyStandard;
class CombatPathDestinationNone;

struct PrimaryBase {
    virtual ~PrimaryBase();
    char pad[0x10];
};

struct SecondaryBase {
    virtual ~SecondaryBase();
};

template <class T1, class T2, class T3>
class AutoRegisterCombatPathingRequestGenericPath : public PrimaryBase, public SecondaryBase {
public:
    // src: RTTI 0x1411a5640
    virtual ~AutoRegisterCombatPathingRequestGenericPath();
};

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<AutoRegisterCombatPathingRequestGenericPath<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard, CombatPathDestinationNone> >();
}   // namespace ns_AutoRegisterCombatPathingRequestGenericPath_vector_deleting_dtor_CombatBehaviorSearch_6

// @f4 0x1411a564c
namespace ns_AutoRegisterCombatPathingRequestGenericPath_vector_deleting_dtor_CombatBehaviorSearch_7 {
class CombatPathingGoalPolicySearchWander;
class CombatPathingSearchPolicyStandard;
class CombatPathDestinationNone;

struct PrimaryBase {
    virtual ~PrimaryBase();
};

struct SecondaryBase {
    virtual ~SecondaryBase();
};

template <class T1, class T2, class T3>
class AutoRegisterCombatPathingRequestGenericPath : public PrimaryBase, public SecondaryBase {
public:
    // src: RTTI 0x1411a564c
    virtual ~AutoRegisterCombatPathingRequestGenericPath();
};

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<AutoRegisterCombatPathingRequestGenericPath<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard, CombatPathDestinationNone> >();
}   // namespace ns_AutoRegisterCombatPathingRequestGenericPath_vector_deleting_dtor_CombatBehaviorSearch_7

// @f4 0x1411a5658
namespace ns_AutoRegisterCombatPathingRequestGenericPath_vector_deleting_dtor_CombatBehaviorSearch_8 {
class CombatPathingGoalPolicySearchWander;
class CombatPathingSearchPolicyStandard;
class CombatPathDestinationNone;

struct PrimaryBase {
    virtual ~PrimaryBase();
    char pad[0x8];
};

struct SecondaryBase {
    virtual ~SecondaryBase();
};

template <class T1, class T2, class T3>
class AutoRegisterCombatPathingRequestGenericPath : public PrimaryBase, public SecondaryBase {
public:
    // src: RTTI 0x1411a5658
    virtual ~AutoRegisterCombatPathingRequestGenericPath();
};

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<AutoRegisterCombatPathingRequestGenericPath<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard, CombatPathDestinationNone> >();
}   // namespace ns_AutoRegisterCombatPathingRequestGenericPath_vector_deleting_dtor_CombatBehaviorSearch_8

// @f4 0x1411a5670
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorSe {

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

// Destroy the combat object factory and release its storage when requested.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}

    IBSTCreator* AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorSe(uint8_t deleteFlags)
    {
        this->IBSTCreator::~IBSTCreator();
        if (deleteFlags & 1)
        {
            ReleaseMemory(this);
        }
        return this;
    }
};

template class IBSTCreator<CombatObjectBase>;
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorSe

// @f4 0x1411a56c0
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorSe_2 {
// Deleting destructor of the auto-registering combat object for covered shared paths (search goal, standard search,
// no destination): resets the object to the creator interface and frees it when asked to.  src: RTTI (class names)





struct MemoryManager
{
	void MemoryManager_UpdateInitState(int32_t* a_state);
	void MemoryManager_Deallocate(void* a_memory, bool a_aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

template <class Base>
class IBSTCreator  // src: RTTI
{
public:
	virtual ~IBSTCreator() {}
};

template <class T>
class AutoRegisterCombatObject : public IBSTCreator<CombatObjectBase>  // src: RTTI
{
public:
	AutoRegisterCombatObject() {}

	static void operator delete(void* a_memory)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.MemoryManager_Deallocate(a_memory, false);
	}
};

// Instantiating the constructor emits the vtable and with it the deleting destructor.
template AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>,
                                              CombatPathRequestGeneric<CombatPathingGoalPolicySearch,
                                                                       CombatPathingSearchPolicyStandard>,
                                              CombatPathDestinationNone> >::AutoRegisterCombatObject();
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorSe_2

// @f4 0x1411a5710
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorSe_3 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorSe_2(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorSe_2(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorSe_3

// @f4 0x1411a5760
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorSearch {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorSearch(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorSearch(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorSearch

// @f4 0x1411a57b0
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorSearch_2 {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline void ReleaseMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

template<class Object>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}

    IBSTCreator* AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorSearch_2(uint8_t deleteFlags)
    {
        this->IBSTCreator::~IBSTCreator();
        if (deleteFlags & 1)
            ReleaseMemory(this);
        return this;
    }
};

template class IBSTCreator<CombatObjectBase>;
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorSearch_2

// @f4 0x1411a5800
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorSearch_3 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorSearch_3(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorSearch_3(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorSearch_3

// @f4 0x1411a5850
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatBehaviorSearch {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterCombatObject_scalar_deleting_dtor_CombatBehaviorSearch(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterCombatObject_scalar_deleting_dtor_CombatBehaviorSearch(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatBehaviorSearch

// @f4 0x1411a58a0
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatBehaviorSearch_2 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterCombatObject_scalar_deleting_dtor_CombatBehaviorSearch_2(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterCombatObject_scalar_deleting_dtor_CombatBehaviorSearch_2(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatBehaviorSearch_2

// @f4 0x1411a58f0
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatBehaviorSearch_3 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterCombatObject_scalar_deleting_dtor_CombatBehaviorSearch_3(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterCombatObject_scalar_deleting_dtor_CombatBehaviorSearch_3(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatBehaviorSearch_3

// @f4 0x1411a5940
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatBehaviorSe {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatBehaviorSe(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatBehaviorSe(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatBehaviorSe

// @f4 0x1411a5990
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatBehaviorSe_2 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatBehaviorSe_2(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatBehaviorSe_2(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatBehaviorSe_2

// @f4 0x1411a59e0
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatBehaviorSe_3 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatBehaviorSe_3(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatBehaviorSe_3(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatBehaviorSe_3

// @f4 0x1411a5a30
namespace ns_AutoRegisterCombatPathingRequestGeneric_scalar_deleting_dtor_CombatPathingGoalPolicyInvestigateLocation {
extern "C" {
    extern void* IPathBuilderFactoryBase_vftable[];
    extern void* IBSTCreator_BSPathingRequest_vftable[];
    extern void* IBSTCreator_CombatObjectBase_vftable[];
    extern uint32_t MemoryManager_Instance_uiinitFence;
    extern uint8_t MemoryManager_Instance_cbuffer[];
    void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
    void __fastcall MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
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
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_AutoRegisterCombatPathingRequestGeneric_scalar_deleting_dtor_CombatPathingGoalPolicyInvestigateLocation

// @f4 0x1411a5ab0
namespace ns_AutoRegisterCombatPathingRequestGeneric_scalar_deleting_dtor_CombatPathingGoalPolicySearch {
// Vftables installed into the object at construction, bound by their addresses.
// src: RTTI symbols in the executable
extern "C" char IBSTCreator_CombatObjectBase_vftable[];   // ??_7?$IBSTCreator@VCombatObjectBase@@@@6B@
extern "C" char IPathBuilderFactoryBase_vftable[];   // ??_7IPathBuilderFactoryBase@@6B@
extern "C" char IBSTCreator_BSPathingRequest_vftable[];   // ??_7?$IBSTCreator@VBSPathingRequest@@@@6B@

extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];

// src: shared symbol map (registered by address)
extern "C" void MemoryManager_UpdateInitState(void* manager, void* flag);
extern "C" void MemoryManager_Deallocate(void* manager, void* self, void* arg);

// Object under construction: inherited vftable pointers of the auto-registering
// combat pathing request factory.  src: RTTI (class layout)
struct AutoRegisterCombatPathingRequestGeneric {
    void* vft0;
    void* vft1;
    void* vft2;
    void* vft3;
    void* vft4;
    void* vft5;
};

// AutoRegisterCombatPathingRequestGeneric<...Search...>, virtual function slot 0.
// src: RTTI (owner name)
void* AutoRegisterCombatPathingRequestGeneric_scalar_deleting_dtor_CombatPathingGoalPolicySearch(AutoRegisterCombatPathingRequestGeneric* self, uint8_t registerNow)
{
    self->vft5 = &IBSTCreator_CombatObjectBase_vftable;
    self->vft4 = &IBSTCreator_CombatObjectBase_vftable;
    self->vft3 = &IBSTCreator_CombatObjectBase_vftable;
    self->vft2 = &IBSTCreator_CombatObjectBase_vftable;
    self->vft1 = &IPathBuilderFactoryBase_vftable;
    self->vft0 = &IBSTCreator_BSPathingRequest_vftable;

    if (registerNow & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, nullptr);
    }
    return self;
}
}   // namespace ns_AutoRegisterCombatPathingRequestGeneric_scalar_deleting_dtor_CombatPathingGoalPolicySearch

// @f4 0x1411a5b30
namespace ns_AutoRegisterCombatPathingRequestGeneric_scalar_deleting_dtor_CombatPathingGoalPolicySearchWander {
extern "C" {
    extern void* IPathBuilderFactoryBase_vftable[];
    extern void* IBSTCreator_BSPathingRequest_vftable[];
    extern void* IBSTCreator_CombatObjectBase_vftable[];
    extern uint32_t MemoryManager_Instance_uiinitFence;
    extern uint8_t MemoryManager_Instance_cbuffer[];
    void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
    void __fastcall MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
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
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_AutoRegisterCombatPathingRequestGeneric_scalar_deleting_dtor_CombatPathingGoalPolicySearchWander

// @f4 0x1411a5bb0
namespace ns_AutoRegisterCombatPathingRequestGenericPath_scalar_deleting_dtor_CombatPathingGoalPolicyInvestigateLocation {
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
void* AutoRegisterCombatPathingRequestGenericPath_scalar_deleting_dtor_CombatPathingGoalPolicyInvestigateLocation(MultiBaseObject* object, uint32_t flags)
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
}   // namespace ns_AutoRegisterCombatPathingRequestGenericPath_scalar_deleting_dtor_CombatPathingGoalPolicyInvestigateLocation

// @f4 0x1411a5c10
namespace ns_AutoRegisterCombatPathingRequestGenericPath_scalar_deleting_dtor_CombatPathingGoalPolicySearch {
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
void* AutoRegisterCombatPathingRequestGenericPath_scalar_deleting_dtor_CombatPathingGoalPolicySearch(MultiBaseObject* object, uint32_t flags)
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
}   // namespace ns_AutoRegisterCombatPathingRequestGenericPath_scalar_deleting_dtor_CombatPathingGoalPolicySearch

// @f4 0x1411a5c70
namespace ns_AutoRegisterCombatPathingRequestGenericPath_scalar_deleting_dtor_CombatPathingGoalPolicySearchWander {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_CombatObjectBase_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct CombatObjectCreatorSet {
    void* creatorVtable0;
    void* creatorVtable1;
    void* creatorVtable2;
    void* creatorVtable3;
};

// Resets the vtable pointers of the four creator bases to the base creator vtable, then frees the object when the low flag bit is set.
void* AutoRegisterCombatPathingRequestGenericPath_scalar_deleting_dtor_CombatPathingGoalPolicySearchWander(CombatObjectCreatorSet* object, uint32_t flags)
{
    object->creatorVtable3 = &IBSTCreator_CombatObjectBase_vftable;
    object->creatorVtable2 = &IBSTCreator_CombatObjectBase_vftable;
    object->creatorVtable1 = &IBSTCreator_CombatObjectBase_vftable;
    object->creatorVtable0 = &IBSTCreator_CombatObjectBase_vftable;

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
}   // namespace ns_AutoRegisterCombatPathingRequestGenericPath_scalar_deleting_dtor_CombatPathingGoalPolicySearchWander

// @f4 0x1411a5cd0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorSearch {

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyInvestigateLocation_CombatPathingSearchPolicyStandard_CombatPathDestinationLocation_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* object, uint32_t flags)
{
    object->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorSearch

// @f4 0x1411a5d20
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorSearch_2 {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyStandard_CombatPathDestinationNone_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorSearch_2

// @f4 0x1411a5d70
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorSearch_3 {

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander_CombatPathingSearchPolicyStandard_CombatPathDestinationNone_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* object, uint32_t flags)
{
    object->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorSearch_3

// @f4 0x1411a5dc0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorSearch {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyInvestigateLocation_CombatPathingSearchPolicyStandard_CombatPathDestinationLocation_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorSearch

// @f4 0x1411a5e10
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorSearch_2 {
extern const unsigned char IBSTCreator_CombatObjectBase_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(void* cbuffer, void* initFence);      // MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern void MemoryManager_Deallocate(void* cbuffer, void* ptr, bool zero); // MemoryManager::Deallocate  // src: PDB 1.10.155

// AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicySearch,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::`scalar deleting destructor'  // src: PDB 1.10.155
void* AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestGeneric(void* thisPtr, unsigned int shouldDeallocate)
{
    *reinterpret_cast<const void**>(thisPtr) = IBSTCreator_CombatObjectBase_vftable;

    if (shouldDeallocate & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, thisPtr, false);
    }
    return thisPtr;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorSearch_2

// @f4 0x1411a5e60
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorSearch_3 {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander_CombatPathingSearchPolicyStandard_CombatPathDestinationNone_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorSearch_3

// @f4 0x1411a5eb0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatBehaviorSearch {

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyInvestigateLocation_CombatPathingSearchPolicyStandard_CombatPathDestinationLocation_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* object, uint32_t flags)
{
    object->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatBehaviorSearch

// @f4 0x1411a5f00
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatBehaviorSearch_2 {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyStandard_CombatPathDestinationNone_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatBehaviorSearch_2

// @f4 0x1411a5f50
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatBehaviorSearch_3 {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander_CombatPathingSearchPolicyStandard_CombatPathDestinationNone_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatBehaviorSearch_3

// @f4 0x1411a5fa0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatBehaviorSearch {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyInvestigateLocation_CombatPathingSearchPolicyStandard_CombatPathDestinationLocation_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatBehaviorSearch

// @f4 0x1411a5ff0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch

// @f4 0x1411a6040
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatBehaviorSearch_2 {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander_CombatPathingSearchPolicyStandard_CombatPathDestinationNone_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatBehaviorSearch_2

// @f4 0x1411a6090
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathingRequestGeneric_CombatPathingGoalPolicyInvestigateLocation {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* AutoRegisterCreator_CombatPathingRequestGeneric_CombatPathingGoalPolicyInvestigateLocation_CombatPathingSearchPolicyStandard_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* creator, uint32_t flags)
{
    creator->IBSTCreator<BSPathingRequest>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathingRequestGeneric_CombatPathingGoalPolicyInvestigateLocation

// @f4 0x1411a60e0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathingRequestGeneric_CombatPathingGoalPolicySearch {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* AutoRegisterCreator_CombatPathingRequestGeneric_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyStandard_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* creator, uint32_t flags)
{
    creator->IBSTCreator<BSPathingRequest>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathingRequestGeneric_CombatPathingGoalPolicySearch

// @f4 0x1411a6130
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathingRequestGeneric_CombatPathingGoalPolicySearchWander {

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* AutoRegisterCreator_CombatPathingRequestGeneric_CombatPathingGoalPolicySearchWander_CombatPathingSearchPolicyStandard_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* object, uint32_t flags)
{
    object->IBSTCreator<BSPathingRequest>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathingRequestGeneric_CombatPathingGoalPolicySearchWander

// @f4 0x1411a6180
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatSearchLockData {

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<CombatSearchLockData, BSTSmartPointerPathingFactoryManager<BSPathingLockData, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingLockData>* AutoRegisterCreator_CombatSearchLockData_ScalarDeletingDestructor(IBSTCreator<BSPathingLockData>* object, uint32_t flags)
{
    object->IBSTCreator<BSPathingLockData>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatSearchLockData

// @f4 0x1411a61d0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatBehaviorSearch {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatBehaviorSearch(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatBehaviorSearch(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatBehaviorSearch

// @f4 0x1411a6220
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatBehaviorSearch_2 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatBehaviorSearch_2(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatBehaviorSearch_2(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatBehaviorSearch_2

// @f4 0x1411a6270
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatBehaviorSearch_3 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatBehaviorSearch_3(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatBehaviorSearch_3(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatBehaviorSearch_3

// @f4 0x1411a62c0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatBehaviorSearch_4 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatBehaviorSearch_4(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatBehaviorSearch_4(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatBehaviorSearch_4

// @f4 0x1411a6310
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatBehaviorSearch_5 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatBehaviorSearch_5(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatBehaviorSearch_5(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatBehaviorSearch_5

// @f4 0x1411a6360
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatBehaviorSearch_6 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatBehaviorSearch_6(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatBehaviorSearch_6(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatBehaviorSearch_6

// @f4 0x1411a63b0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatBehaviorSearch {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatBehaviorSearch(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatBehaviorSearch(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatBehaviorSearch

// @f4 0x1411a6400
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatBehaviorSearch_2 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatBehaviorSearch_2(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatBehaviorSearch_2(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatBehaviorSearch_2

// @f4 0x1411a6450
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatBehaviorSearch_3 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatBehaviorSearch_3(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatBehaviorSearch_3(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatBehaviorSearch_3

// @f4 0x1411a64a0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatBehaviorSearch {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatBehaviorSearch(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatBehaviorSearch(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatBehaviorSearch

// @f4 0x1411a64f0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatBehaviorSearch_2 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatBehaviorSearch_2(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatBehaviorSearch_2(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatBehaviorSearch_2

// @f4 0x1411a6540
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatBehaviorSearch_3 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatBehaviorSearch_3(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatBehaviorSearch_3(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatBehaviorSearch_3

// @f4 0x1411a6590
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatBehaviorSearch {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<BSPathingRequest>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatBehaviorSearch(unsigned int flags);
};

template <>
void* IBSTCreator<BSPathingRequest>::AutoRegisterFactory_scalar_deleting_dtor_CombatBehaviorSearch(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatBehaviorSearch

// @f4 0x1411a65e0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatPathingRequestGeneric_CombatPathingGoalPolicySearch {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<BSPathingRequest>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatPathingRequestGeneric_CombatPathingGoalPolicySearch(unsigned int flags);
};

template <>
void* IBSTCreator<BSPathingRequest>::AutoRegisterFactory_scalar_deleting_dtor_CombatPathingRequestGeneric_CombatPathingGoalPolicySearch(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatPathingRequestGeneric_CombatPathingGoalPolicySearch

// @f4 0x1411a6630
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatBehaviorSearch_2 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<BSPathingRequest>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatBehaviorSearch_2(unsigned int flags);
};

template <>
void* IBSTCreator<BSPathingRequest>::AutoRegisterFactory_scalar_deleting_dtor_CombatBehaviorSearch_2(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatBehaviorSearch_2

// @f4 0x1411a6680
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatSearchLockData {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<BSPathingLockData>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatSearchLockData(unsigned int flags);
};

template <>
void* IBSTCreator<BSPathingLockData>::AutoRegisterFactory_scalar_deleting_dtor_CombatSearchLockData(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatSearchLockData

// @f4 0x1411a66d0
namespace ns_AutoRegisterPathBuilderFactory_scalar_deleting_dtor_CombatPathingGoalPolicyInvestigateLocation {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (IPathBuilderFactoryBase, vtable slot 0 is its scalar deleting destructor)
class IPathBuilderFactoryBase
{
public:
	virtual ~IPathBuilderFactoryBase() {}

	void* AutoRegisterPathBuilderFactory_scalar_deleting_dtor_CombatPathingGoalPolicyInvestigateLocation(unsigned int flags);
};

void* IPathBuilderFactoryBase::AutoRegisterPathBuilderFactory_scalar_deleting_dtor_CombatPathingGoalPolicyInvestigateLocation(unsigned int flags)
{
	this->IPathBuilderFactoryBase::~IPathBuilderFactoryBase();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterPathBuilderFactory_scalar_deleting_dtor_CombatPathingGoalPolicyInvestigateLocation

// @f4 0x1411a6720
namespace ns_AutoRegisterPathBuilderFactory_scalar_deleting_dtor_CombatPathingGoalPolicySearch {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (IPathBuilderFactoryBase, vtable slot 0 is its scalar deleting destructor)
class IPathBuilderFactoryBase
{
public:
	virtual ~IPathBuilderFactoryBase() {}

	void* AutoRegisterPathBuilderFactory_scalar_deleting_dtor_CombatPathingGoalPolicySearch(unsigned int flags);
};

void* IPathBuilderFactoryBase::AutoRegisterPathBuilderFactory_scalar_deleting_dtor_CombatPathingGoalPolicySearch(unsigned int flags)
{
	this->IPathBuilderFactoryBase::~IPathBuilderFactoryBase();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterPathBuilderFactory_scalar_deleting_dtor_CombatPathingGoalPolicySearch

// @f4 0x1411a6770
namespace ns_AutoRegisterPathBuilderFactory_scalar_deleting_dtor_CombatPathingGoalPolicySearchWander {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (IPathBuilderFactoryBase, vtable slot 0 is its scalar deleting destructor)
class IPathBuilderFactoryBase
{
public:
	virtual ~IPathBuilderFactoryBase() {}

	void* AutoRegisterPathBuilderFactory_scalar_deleting_dtor_CombatPathingGoalPolicySearchWander(unsigned int flags);
};

void* IPathBuilderFactoryBase::AutoRegisterPathBuilderFactory_scalar_deleting_dtor_CombatPathingGoalPolicySearchWander(unsigned int flags)
{
	this->IPathBuilderFactoryBase::~IPathBuilderFactoryBase();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterPathBuilderFactory_scalar_deleting_dtor_CombatPathingGoalPolicySearchWander

// @f4 0x1411a67c0
namespace ns_AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_CombatPathingGoalPolicyInvestigateLocation {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<BSPathingRequest>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_CombatPathingGoalPolicyInvestigateLocation(unsigned int flags);
};

template <>
void* IBSTCreator<BSPathingRequest>::AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_CombatPathingGoalPolicyInvestigateLocation(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_CombatPathingGoalPolicyInvestigateLocation

// @f4 0x1411a6810
namespace ns_AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_CombatPathingGoalPolicySearch {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<BSPathingRequest>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_CombatPathingGoalPolicySearch(unsigned int flags);
};

template <>
void* IBSTCreator<BSPathingRequest>::AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_CombatPathingGoalPolicySearch(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_CombatPathingGoalPolicySearch

// @f4 0x1411a6860
namespace ns_AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_CombatPathingGoalPolicySearchWander {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<BSPathingRequest>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_CombatPathingGoalPolicySearchWander(unsigned int flags);
};

template <>
void* IBSTCreator<BSPathingRequest>::AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_CombatPathingGoalPolicySearchWander(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_CombatPathingGoalPolicySearchWander

// @f4 0x1411a68b0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorSearch {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyInvestigateLocation_CombatPathingSearchPolicyStandard_CombatPathDestinationLocation_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorSearch

// @f4 0x1411a6900
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorSearch_2 {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyStandard_CombatPathDestinationNone_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorSearch_2

// @f4 0x1411a6950
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorSearch_3 {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander_CombatPathingSearchPolicyStandard_CombatPathDestinationNone_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorSearch_3

// @f4 0x1411a69a0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorSearch {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyInvestigateLocation_CombatPathingSearchPolicyStandard_CombatPathDestinationLocation_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorSearch

// @f4 0x1411a69f0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorSearch_2 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* BSTDerivedCreator_scalar_deleting_dtor_CombatPathingGoalPolicySearch(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::BSTDerivedCreator_scalar_deleting_dtor_CombatPathingGoalPolicySearch(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorSearch_2

// @f4 0x1411a6a40
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorSearch_3 {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander_CombatPathingSearchPolicyStandard_CombatPathDestinationNone_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorSearch_3

// @f4 0x1411a6a90
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatBehaviorSearch {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyInvestigateLocation_CombatPathingSearchPolicyStandard_CombatPathDestinationLocation_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatBehaviorSearch

// @f4 0x1411a6ae0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatBehaviorSearch_2 {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyStandard_CombatPathDestinationNone_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatBehaviorSearch_2

// @f4 0x1411a6b30
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatBehaviorSearch_3 {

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

// The deleting destructor releases the creator when the delete flag is set.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}

    IBSTCreator* BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatCoveredPath(uint8_t deleteFlags)
    {
        this->IBSTCreator::~IBSTCreator();
        if (deleteFlags & 1)
        {
            ReleaseMemory(this);
        }
        return this;
    }
};

template class IBSTCreator<CombatObjectBase>;
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatBehaviorSearch_3

// @f4 0x1411a6b80
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatBehaviorSearch {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, int32_t alignment);

template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
    virtual T* Create() = 0;

    IBSTCreator* BSTDerivedCreator_scalar_deleting_dtor_CombatPathingGoalPolicyInvestigateLocation(uint32_t flags);
};

inline void FreeMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
}

// Scalar deleting destructor: destroys the creator and frees it when bit 0 of the flags is set.
template <class T>
IBSTCreator<T>* IBSTCreator<T>::BSTDerivedCreator_scalar_deleting_dtor_CombatPathingGoalPolicyInvestigateLocation(uint32_t flags)
{
    this->IBSTCreator<T>::~IBSTCreator();
    if (flags & 1)
    {
        FreeMemory(this);
    }
    return this;
}

template class IBSTCreator<CombatObjectBase>;
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatBehaviorSearch

// @f4 0x1411a6bd0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyStandard_CombatPathDestinationNone_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch

// @f4 0x1411a6c20
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatBehaviorSearch_2 {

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

// The deleting destructor releases the creator when the delete flag is set.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}

    IBSTCreator* BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatPath(uint8_t deleteFlags)
    {
        this->IBSTCreator::~IBSTCreator();
        if (deleteFlags & 1)
        {
            ReleaseMemory(this);
        }
        return this;
    }
};

template class IBSTCreator<CombatObjectBase>;
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatBehaviorSearch_2

// @f4 0x1411a6c70
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathingRequestGeneric_CombatPathingGoalPolicyInvestigateLocation {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* BSTDerivedCreator_CombatPathingRequestGeneric_CombatPathingGoalPolicyInvestigateLocation_CombatPathingSearchPolicyStandard_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* creator, uint32_t flags)
{
    creator->IBSTCreator<BSPathingRequest>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathingRequestGeneric_CombatPathingGoalPolicyInvestigateLocation

// @f4 0x1411a6cc0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathingRequestGeneric_CombatPathingGoalPolicySearch {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, BSPathingRequest>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* BSTDerivedCreator_CombatPathingRequestGeneric_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyStandard_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* creator, uint32_t flags)
{
    creator->IBSTCreator<BSPathingRequest>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathingRequestGeneric_CombatPathingGoalPolicySearch

// @f4 0x1411a6d10
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathingRequestGeneric_CombatPathingGoalPolicySearchWander {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>, BSPathingRequest>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* BSTDerivedCreator_CombatPathingRequestGeneric_CombatPathingGoalPolicySearchWander_CombatPathingSearchPolicyStandard_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* creator, uint32_t flags)
{
    creator->IBSTCreator<BSPathingRequest>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathingRequestGeneric_CombatPathingGoalPolicySearchWander

// @f4 0x1411a6d60

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatSearchLockData, BSPathingLockData>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingLockData>* BSTDerivedCreator_CombatSearchLockData_ScalarDeletingDestructor(IBSTCreator<BSPathingLockData>* creator, uint32_t flags)
{
    creator->IBSTCreator<BSPathingLockData>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}

// @f4 0x1411a6db0
namespace ns_CombatBehaviorTreeConditionalNode_scalar_deleting_dtor_CombatBehaviorContextSearch {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorContextSearch;

struct OpGreaterThan;

template <class T0, class T1, class T2> class CombatBehaviorBinaryExpression;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T> class CombatBehaviorTreeConditionalNode;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextSearch, unsigned int (CombatBehaviorContextSearch::*)() const>, unsigned int, OpGreaterThan>>>* object);  // CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextSearch, unsigned int (CombatBehaviorContextSearch::*)() const>, unsigned int, OpGreaterThan>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextSearch, unsigned int (CombatBehaviorContextSearch::*)() const>, unsigned int, OpGreaterThan>>>'s vtable, .?AV?$CombatBehaviorTreeConditionalNode@V?$CombatBehaviorExpression@V?$CombatBehaviorBinaryExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextSearch@@P81@EBAIXZ@@IUOpGreaterThan@@@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextSearch, unsigned int (CombatBehaviorContextSearch::*)() const>, unsigned int, OpGreaterThan>>>* object, unsigned int flags)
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
}   // namespace ns_CombatBehaviorTreeConditionalNode_scalar_deleting_dtor_CombatBehaviorContextSearch

// @f4 0x1411a6e10
namespace ns_CombatBehaviorTreeConditionalNode_scalar_deleting_dtor_Actor_ActorState {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class ActorState;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T> class CombatBehaviorTreeConditionalNode;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (ActorState::*)() const>>>* object);  // CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (ActorState::*)() const>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (ActorState::*)() const>>>'s vtable, .?AV?$CombatBehaviorTreeConditionalNode@V?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VActor@@P8ActorState@@EBA_NXZ@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (ActorState::*)() const>>>* object, unsigned int flags)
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
}   // namespace ns_CombatBehaviorTreeConditionalNode_scalar_deleting_dtor_Actor_ActorState

// @f4 0x1411a6e70
namespace ns_CombatBehaviorTreeConditionalNode_scalar_deleting_dtor_CombatGroup {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeConditionalNode_scalar_deleting_dtor_CombatGroup(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeConditionalNode_scalar_deleting_dtor_CombatGroup
