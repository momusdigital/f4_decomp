// Functions of shared/ai/BGSProcedureRange in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <float.h>
#include <stdlib.h>
#include <type_traits>
#include <stdint.h>
#include "BSSpinLock.h"
#include "Actor.h"
#include "BSPointerHandle.h"
#include "BSTArray_inst.h"
#include <string.h>
#include <emmintrin.h>
#include "TESForm.h"
#include "hkPlanarPrelude.h"
#include "shared/ActorHandle.h"
#include "shared/BGSProcedureRange.h"
#include "shared/BSTDerivedCreator.h"
#include "shared/Collector.h"
#include "shared/FindTriangleForLocationFilter.h"
#include "shared/FormEntry.h"
#include "shared/FormTypeCollector.h"
#include "shared/HandleManager.h"
#include "shared/HashMap.h"
#include "shared/ListNode.h"
#include "shared/ManagedObject.h"
#include "shared/NodeQueue.h"
#include "shared/Page.h"
#include "shared/PolymorphicObject.h"
#include "shared/Position.h"
#include "shared/QueueNode.h"
#include "shared/RefCounted.h"
#include "shared/ValueChainNode.h"
#include "BSFixedString.h"
#include "shared/HashEntry.h"
#include "shared/HashTable.h"
#include "Setting.h"
#include "shared/IProcedure.h"
#include "shared/BGSProcedureParamInfo.h"
#include "shared/ScatterTableEntry.h"
#include "shared/AlwaysMatchFunctor.h"
#include "shared/RefObject.h"
#include "shared/HashMapEntry.h"
#include "shared/Form.h"
#include "shared/IProcedureTreeExecState.h"
#include "TESObjectREFR.h"
#include "shared/IPackageData.h"
#include "BSHandleRefObject.h"
#include "shared/BGSTypedItem.h"
#include "NiPointer.h"
#include "shared/BSPathingRequest.h"
#include "BSTEventSink.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "types/BGSProcessParams.h"
#include "AIProcess.h"
#include "types/BSNavmeshRaycast.h"
#include "types/BSNavmesh.h"
#include "types/CustomActorPackageData.h"
#include "types/NiNode.h"
#include "types/MovementParameters.h"
#include "types/BSActorPathingMessageQueue.h"
#include "types/BSPathingSolution.h"
#include "enums/BSCRC32.h"
#include "enums/BSContainer.h"
#include "enums/BSEventNotifyControl.h"
#include "types/BGSProcedureRangeExecState.h"

// @f4 0x140014a00  bsmain/BSModelDB.h:365
namespace ns_BGSProcedureRange_lambda_3763db3e_ctor {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BGSProcedureRange_lambda_3763db3e_ctor(PairB220* self, void* _ArHandle, void* _Pres)
{
    self->first = _ArHandle;
    self->second = _Pres;
    return self;
}
}   // namespace ns_BGSProcedureRange_lambda_3763db3e_ctor

// @f4 0x140014a20  bsmain/BSModelDB.h:365
namespace ns_BGSProcedureRange_lambda_3763db3e_operator_call {
void BSTSmartPointerPrivate_IfHelperDummy();

struct Entry
{
    void* refCount;
};

struct Holder
{
    Entry* current;
    Entry** slot;
};

bool BGSProcedureRange_lambda_3763db3e_operator_call(Holder* self, Entry* arEntry)
{
    void (*currentHelper)() = BSTSmartPointerPrivate_IfHelperDummy;
    if (self->current->refCount == 0)
    {
        currentHelper = nullptr;
    }
    void (*otherHelper)() = BSTSmartPointerPrivate_IfHelperDummy;
    if (arEntry->refCount == 0)
    {
        otherHelper = nullptr;
    }
    if (otherHelper == currentHelper)
    {
        *self->slot = arEntry;
    }
    return *self->slot == nullptr;
}
}   // namespace ns_BGSProcedureRange_lambda_3763db3e_operator_call

// @f4 0x140014a60  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:74
namespace ns_hkMath_quadReciprocal_BGSProcedureRange {
extern const __m128 hkMath_hkSse_floatTwo;

__m128 hkMath_quadReciprocal_BGSProcedureRange(const __m128* value)
{
    __m128 c = hkMath_hkSse_floatTwo;
    __m128 r = _mm_rcp_ps(*value);
    __m128 p = _mm_mul_ps(*value, r);
    __m128 q = _mm_sub_ps(c, p);
    return _mm_mul_ps(q, r);
}
}   // namespace ns_hkMath_quadReciprocal_BGSProcedureRange

// @f4 0x140014a80  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcedureRange_lambda_3917b636_ctor {
// A 32-bit value wrapper.
struct Value {
    uint32_t value;

    Value& BGSProcedureRange_lambda_3917b636_ctor(const Value& other);
};

// Copies the value from another wrapper and returns this one.
Value& Value::BGSProcedureRange_lambda_3917b636_ctor(const Value& _AeNewPriority)
{
    value = _AeNewPriority.value;
    return *this;
}
}   // namespace ns_BGSProcedureRange_lambda_3917b636_ctor

// @f4 0x140014a90  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcedureRange_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSProcedureRange_lambda_3917b636_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSProcedureRange_lambda_3917b636_operator_call

// @f4 0x140014ae0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureRange_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSProcedureRange_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSProcedureRange_lambda_4b841932_operator_call

// @f4 0x140014b50  bsmain/Setting.h:704
namespace ns_BGSProcedureRange_lambda_b4f61d57_operator_call {
// A visitor step: when an item is given, asks the checker about it and keeps the running answer true only while
// every answer is true. Always asks to continue.

typedef unsigned int uint32_t;

class Item;

class Checker
{
public:
    // Slots 0-2 are not used here and their purpose is not known.
    virtual void FirstFunction();
    virtual void SecondFunction();
    virtual void ThirdFunction();
    virtual bool Check(Item* item);
};

class AllCheck
{
public:
    uint32_t BGSProcedureRange_lambda_b4f61d57_operator_call(uint32_t index, Item* item);

    bool* allPassed;
    Checker* checker;
};

uint32_t AllCheck::BGSProcedureRange_lambda_b4f61d57_operator_call(uint32_t index, Item* apSetting)
{
    if (apSetting)
        *allPassed &= checker->Check(apSetting);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureRange_lambda_b4f61d57_operator_call

// @f4 0x140014bb0  bsmain/Setting.h:728
struct Validator
{
    virtual void* unknown000();
    virtual void* unknown008();
    virtual void* unknown010();
    virtual void* unknown018();
    virtual bool unknown020(void* argument);
};

struct ValidationContext
{
    bool* accepted;
    Validator* validator;
};

int BGSProcedureRange_lambda_8070c6ed_operator_call(ValidationContext* context, void* category, void* argument)
{
    if (argument == NULL)
        return 1;
    Validator* validator = context->validator;
    bool* accepted = context->accepted;
    bool valid = validator->unknown020(argument);
    *accepted &= valid;
    return 1;
}

// @f4 0x140014bf0  shared/ai/BGSProcedureRange.cpp:438
namespace ns_BGSProcedureRange_ctor {
struct HeapArrayStorage
{
    void* entries;
    uint32_t capacity;
};

void BSTArrayHeapAllocator_ctor(HeapArrayStorage* storage);
void BSTArrayBase_ctor(uint32_t* count);

struct ParameterArray
{
    HeapArrayStorage ParametersA;
    uint32_t ParametersA_iSize;
    uint32_t allocationFlags;
    bool bPointerMode;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&ParametersA);
        BSTArrayBase_ctor(&ParametersA_iSize);
        bPointerMode = false;
    }
};

struct ProcedureVTable;
extern ProcedureVTable BGSProcedureBase_vftable;
extern ProcedureVTable BGSProcedureRange_vftable;

struct BGSProcedureBase
{
    ProcedureVTable* vtable;
    ParameterArray conditions;

    void Initialize()
    {
        vtable = &BGSProcedureBase_vftable;
        conditions.Initialize();
    }
};

struct BGSProcedureRange : BGSProcedureBase
{
    struct Target
    {
        uint32_t id;
        void* object;

        void Clear()
        {
            id = 0;
            object = 0;
        }
    };

    Target target;

    BGSProcedureRange* BGSProcedureRange_ctor();
};

BGSProcedureRange* BGSProcedureRange::BGSProcedureRange_ctor()
{
    Initialize();
    target.Clear();
    vtable = &BGSProcedureRange_vftable;
    return this;
}
}   // namespace ns_BGSProcedureRange_ctor

// @f4 0x140014c70  shared/ai/BGSProcedureRange.cpp:457
namespace ns_BGSProcedureRange_GetNumParamsExpected {
class BGSProcedureRange;
// BGSProcedureRange_GetNumParamsExpected: returns the constant 15.
// src: reasoned â€” immediate-return shape.
int BGSProcedureRange_GetNumParamsExpected(const BGSProcedureRange* self) { return 15; }
}   // namespace ns_BGSProcedureRange_GetNumParamsExpected

// @f4 0x140014c80  shared/ai/BGSProcedureRange.cpp:448
namespace ns_BGSProcedureRange_GetCanSucceed {
// Always true (a trivial override).
bool BGSProcedureRange_GetCanSucceed()
{
    return true;
}
}   // namespace ns_BGSProcedureRange_GetCanSucceed

// @f4 0x140014c90  shared/ai/BGSProcedureRange.cpp:476
namespace ns_BGSProcedureRange_Process {
void BGSProcedureRange_ProcessLow(void*, void*);
void BGSProcedureRange_UpdateLeader(void*, void*);
void BGSProcedureRange_UpdateStartIdlingCooldown(void*, void*);
bool BGSProcedureRange_DoGuidedRanging(void*, void*);
void BGSProcedureRange_DoDynamicRanging(void*, void*);

struct BGSProcedureRange {
    virtual void v0() {}
    virtual void Copy() {}
    virtual void Compare() {}
    virtual void Save() {}
    virtual void Load() {}
    virtual void InitItem() {}
    virtual void Validate() {}
    virtual void ValidateExecState() {}
    virtual void CreateExecState() {}
    virtual void InitExecState(void* arg) = 0;
};


struct BGSProcessContext {
    BGSProcessParams* rParams;
};

void BGSProcedureRange_Process(BGSProcedureRange* self, BGSProcessContext* arContext)
{
    self->InitExecState(arContext);
    int v = arContext->rParams->eProcessLevel;
    if (v < 0)
        return;
    if (v > 1) {
        if (v <= 3)
            BGSProcedureRange_ProcessLow(self, arContext);
    } else {
        BGSProcedureRange_UpdateLeader(self, arContext);
        BGSProcedureRange_UpdateStartIdlingCooldown(self, arContext);
        if (!BGSProcedureRange_DoGuidedRanging(self, arContext))
            BGSProcedureRange_DoDynamicRanging(self, arContext);
    }
}
}   // namespace ns_BGSProcedureRange_Process

// @f4 0x140014d10  shared/ai/BGSProcedureRange.cpp:724
namespace ns_BGSProcedureRange_ProcessHigh {
struct FormProcessor;
struct FormContext;

void BGSProcedureRange_UpdateLeader(FormProcessor* processor, FormContext* context);
void BGSProcedureRange_UpdateStartIdlingCooldown(FormProcessor* processor, FormContext* context);
bool BGSProcedureRange_DoGuidedRanging(FormProcessor* processor, FormContext* context);
void BGSProcedureRange_DoDynamicRanging(FormProcessor* processor, FormContext* context);

void BGSProcedureRange_ProcessHigh(FormProcessor* processor, FormContext* arContext)
{
    BGSProcedureRange_UpdateLeader(processor, arContext);
    BGSProcedureRange_UpdateStartIdlingCooldown(processor, arContext);
    if (!BGSProcedureRange_DoGuidedRanging(processor, arContext))
    {
        BGSProcedureRange_DoDynamicRanging(processor, arContext);
    }
}
}   // namespace ns_BGSProcedureRange_ProcessHigh

// @f4 0x140014d60  shared/ai/BGSProcedureRange.cpp:503
namespace ns_BGSProcedureRange_ProcessLow {
extern const float real_44000000;
extern float NormalRangingSettingsSC_MaxRangingSpeed;
extern float DefaultRotationSpeedMultS_BGSProcedureRange;
extern float DefaultRotationSpeedMultS_y_BGSProcedureRange;
extern float DefaultRotationSpeedMultS_z_BGSProcedureRange;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

class TESWorldSpace;
class PathingRequest;

class BGSProcessContext {
public:
	BGSProcessParams* rParams;            // 0x00
	IProcedureTreeExecState* rExecState;  // 0x08
	bool bNodeDone;                       // 0x10
	bool bNodeSucceeded;                  // 0x11
	bool bSuccessCompletesPackage;        // 0x12
};

class BGSProcedureRange;

void BGSProcedureRange_UpdateLeader(const BGSProcedureRange* self, BGSProcessContext* context); // BGSProcedureRange::UpdateLeader  // src: PDB 1.10.155
TESWorldSpace* TESObjectREFR_GetWorldSpace(TESObjectREFR* ref); // TESObjectREFR::GetWorldSpace  // src: PDB 1.10.155
IPackageData* BGSProcedureBase_ParameterArray_GetParam_2(void* parameters, unsigned int index, void* packageData); // BGSProcedureBase::ParameterArray::GetParam  // src: PDB 1.10.155
PathingRequest* PathingRequest_ctor(PathingRequest* request); // PathingRequest::PathingRequest  // src: PDB 1.10.155
void* Actor_GetLocationOnActor(Actor* actor); // Actor::GetLocationOnActor  // src: PDB 1.10.155
float Actor_GetNormalizedAcceleration(Actor* actor); // Actor::GetNormalizedAcceleration  // src: PDB 1.10.155
float Actor_GetNormalizedDeceleration(Actor* actor); // Actor::GetNormalizedDeceleration  // src: PDB 1.10.155
float Actor_GetNormalizedAngleAcceleration(Actor* actor); // Actor::GetNormalizedAngleAcceleration  // src: PDB 1.10.155
void Actor_SetPathfindingGoal_BSTSmartPointer(Actor* actor, void* goal); // Actor::SetPathfindingGoal  // src: PDB 1.10.155
void Actor_BuildRequest_TESObjectCELL(Actor* actor, void* request, void* location, void* parentCell, TESWorldSpace* worldSpace, float targetRadius, void* goal, bool a8); // Actor::BuildRequest  // src: PDB 1.10.155
char Actor_IsPathingComplete(Actor* actor); // Actor::IsPathingComplete  // src: PDB 1.10.155
void* MemoryManager_Allocate(void* manager, unsigned __int64 size, unsigned int alignment, bool aligned); // MemoryManager::Allocate  // src: PDB 1.10.155
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned); // MemoryManager::Deallocate  // src: PDB 1.10.155
void MemoryManager_UpdateInitState(void* buffer, unsigned* initFence); // MemoryManager::UpdateInitState  // src: PDB 1.10.155
void BSPathingSolution_dtor(void* solution); // BSPathingSolution::~BSPathingSolution  // src: PDB 1.10.155

class BGSProcedureRange {
public:
	void ProcessLow(BGSProcessContext& arContext) const; // src: PC_PDB_2019 0x140014d60
};

// src: PC_PDB_2019 0x140014d60
void BGSProcedureRange::ProcessLow(BGSProcessContext& arContext) const
{
	IProcedureTreeExecState* rExecState = arContext.rExecState;
	if (*(unsigned int*)((char*)rExecState + 0xC0) != 3) {
		*(unsigned int*)((char*)rExecState + 0xC0) = 3;
		void** pV5 = (void**)((char*)rExecState + 0xA0);
		void* v5 = *pV5;
		if (v5 != 0) {
			*pV5 = 0;
			if (_InterlockedDecrement((long*)((char*)v5 + 8)) == 0) {
				(*(void (**)(void*, unsigned __int64))(*(unsigned __int64*)v5))(v5, 1);
			}
		}
		void* pathingSolution = *(void**)((char*)rExecState + 0xC8);
		if (pathingSolution != 0) {
			*(void**)((char*)rExecState + 0xC8) = 0;
			if (_InterlockedDecrement((long*)pathingSolution) == 0) {
				BSPathingSolution_dtor(pathingSolution);
				if (MemoryManager_Instance_uiinitFence != 2) {
					MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
				}
				MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pathingSolution, false);
			}
		}
	}

	void** requestSlot = (void**)((char*)rExecState + 0xA0);
	Actor* processingActor = *(Actor**)arContext.rParams;
	if (*requestSlot == 0 || Actor_IsPathingComplete(processingActor) != 0) {
		BGSProcedureRange_UpdateLeader(this, &arContext);
		void* targetRef = *(void**)((char*)rExecState + 0xF8);
		if (targetRef != 0) {
			Actor* locationActor = 0;
			if (*((unsigned char*)targetRef + 0x1A) == 0x41) {
				locationActor = (Actor*)targetRef;
			}
			if (MemoryManager_Instance_uiinitFence != 2) {
				MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
			}
			PathingRequest* newRequest = (PathingRequest*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x140, 0, false);
			if (newRequest != 0) {
				newRequest = PathingRequest_ctor(newRequest);
			}
			PathingRequest* oldRequest = (PathingRequest*)*requestSlot;
			if (newRequest != oldRequest) {
				if (newRequest != 0) {
					_InterlockedIncrement((long*)((char*)newRequest + 8));
				}
				*requestSlot = newRequest;
				if (oldRequest != 0) {
					if (_InterlockedDecrement((long*)((char*)oldRequest + 8)) == 0) {
						(*(void (**)(void*, unsigned __int64))(*(unsigned __int64*)oldRequest))(oldRequest, 1);
					}
				}
			}

			BGSProcessParams* p2 = arContext.rParams;
			void* packageData = *(void**)((char*)p2 + 0x10);
			IPackageData* param = BGSProcedureBase_ParameterArray_GetParam_2((char*)this + 8, 1, packageData);
			float targetRadius;
			if (param != 0) {
				targetRadius = *(float*)((char*)param + 0x10);
			} else {
				targetRadius = real_44000000;
			}

			void* location;
			if (locationActor != 0) {
				location = Actor_GetLocationOnActor(locationActor);
			} else {
				location = (char*)*(void**)((char*)rExecState + 0xF8) + 0xD0;
			}

			TESObjectREFR* targetObject = (TESObjectREFR*)*(void**)((char*)rExecState + 0xF8);
			void* parentCell = *(void**)((char*)targetObject + 0xB8);
			TESWorldSpace* worldSpace = TESObjectREFR_GetWorldSpace(targetObject);
			Actor_BuildRequest_TESObjectCELL(processingActor, requestSlot, location, parentCell, worldSpace, targetRadius, 0, false);

			void* execData = *(void**)((char*)rExecState + 0xA8);
			*(float*)((char*)execData + 0x10) = DefaultRotationSpeedMultS_BGSProcedureRange;
			*(float*)((char*)execData + 0x14) = DefaultRotationSpeedMultS_y_BGSProcedureRange;
			*(float*)((char*)execData + 0x18) = DefaultRotationSpeedMultS_z_BGSProcedureRange;
			void* execData2 = *(void**)((char*)rExecState + 0xA8);
			*(float*)((char*)execData2 + 0x20) = Actor_GetNormalizedAcceleration(processingActor);
			execData2 = *(void**)((char*)rExecState + 0xA8);
			*(float*)((char*)execData2 + 0x24) = Actor_GetNormalizedDeceleration(processingActor);
			execData2 = *(void**)((char*)rExecState + 0xA8);
			*(float*)((char*)execData2 + 0x28) = Actor_GetNormalizedAngleAcceleration(processingActor);
			execData = *(void**)((char*)rExecState + 0xA8);
			*(float*)((char*)execData + 0x1C) = NormalRangingSettingsSC_MaxRangingSpeed;

			void* desiredGoal = *(void**)((char*)rExecState + 0xA8);
			if (desiredGoal != 0) {
				_InterlockedIncrement((long*)((char*)desiredGoal + 8));
			}
			void* requestObject = *requestSlot;
			void* currentGoal = *(void**)((char*)requestObject + 0x100);
			if (desiredGoal != currentGoal) {
				if (desiredGoal != 0) {
					_InterlockedIncrement((long*)((char*)desiredGoal + 8));
				}
				*(void**)((char*)requestObject + 0x100) = desiredGoal;
				if (currentGoal != 0) {
					if (_InterlockedDecrement((long*)((char*)currentGoal + 8)) == 0) {
						(*(void (**)(void*, unsigned __int64))(*(unsigned __int64*)currentGoal))(currentGoal, 1);
					}
				}
			}
			if (desiredGoal != 0) {
				if (_InterlockedDecrement((long*)((char*)desiredGoal + 8)) == 0) {
					(*(void (**)(void*, unsigned __int64))(*(unsigned __int64*)desiredGoal))(desiredGoal, 1);
				}
			}

			requestObject = *requestSlot;
			*((unsigned char*)requestObject + 0x83) &= 0xFE;
			*((unsigned char*)requestObject + 0x83) |= 2;
			Actor_SetPathfindingGoal_BSTSmartPointer(processingActor, requestSlot);
		}
	}
}
}   // namespace ns_BGSProcedureRange_ProcessLow

// @f4 0x1400151e0  shared/ai/BGSProcedureRange.cpp:542
namespace ns_BGSProcedureRange_UpdateStartIdlingCooldown {
struct IMovementState {
    virtual void Slot0();
    virtual void DoGetNumericID();
    virtual void DoGetPathingLocation();
    virtual void DoGetLocation();
    virtual void DoGetEulerAngles();
    virtual float DoGetMovementSpeed();
};

struct Actor;
typedef bool (*ObjectPredicate)(Actor*);

class AIProcess;
struct Actor {
    ObjectPredicate* vtable;
    uint8_t pad08[0x12];
    uint8_t cFormType;
    uint8_t pad1B[0x10D];
    IMovementState subobject;
    uint8_t pad130[0x1D0];
    AIProcess* pCurrentProcess;
};

struct Reference {
    uint8_t pad00[0xF8];
    Actor* baseForm;
};

struct Arguments {
    Actor** source;
    Reference* target;
};

extern "C" {
extern float real_40a00000;
extern void* pPlayer_2;
Actor* PlayerCharacter_GetActorDoingPlayerCommand(void* manager);
void AIProcess_StartRangeWaypointIdleTimer(void* state);
}

void BGSProcedureRange_UpdateStartIdlingCooldown(void*, const Arguments* arContext)
{
    Actor* form = arContext->target->baseForm;
    Actor* target = form->cFormType == 0x41 ? form : 0;
    if (target) {
        Actor* source = *arContext->source;
        if (source->pCurrentProcess) {
            if (target->subobject.DoGetMovementSpeed() > real_40a00000 ||
                source->vtable[0xFE](source) ||
                target->vtable[0xFE](target) ||
                PlayerCharacter_GetActorDoingPlayerCommand(pPlayer_2) == source) {
                AIProcess_StartRangeWaypointIdleTimer(source->pCurrentProcess);
            }
        }
    }
}
}   // namespace ns_BGSProcedureRange_UpdateStartIdlingCooldown

// @f4 0x140017870  shared/ai/BGSProcedureRange.cpp:1419
namespace ns_BGSProcedureRange_InitExecState {
extern int BSUntypedPointerHandle_21_5_hNull;
void* Actor_GetActorHandle(void*, void*);
void BSTEventSource_MovementMessageUpdateRequestImmediate_RegisterSink(void*, void*);

struct A {
    char pad[0x9c];
    int field9c;
};

struct Arg2 {
    void* field0;
    A* field8;
};

void BGSProcedureRange_InitExecState(void*, Arg2* arg2)
{
    A* a = arg2->field8;
    if (a->field9c != BSUntypedPointerHandle_21_5_hNull)
        return;
    void** p0 = (void**)arg2->field0;
    void* b = *p0;
    void* tmp;
    void* r = Actor_GetActorHandle(b, &tmp);
    a->field9c = *(int*)r;
    BSTEventSource_MovementMessageUpdateRequestImmediate_RegisterSink((char*)b + 0x170, (char*)a + 8);
}
}   // namespace ns_BGSProcedureRange_InitExecState

// @f4 0x140017a80  shared/ai/BGSProcedureRange.cpp:466
namespace ns_BGSProcedureRange_InitSDM {

class BSFixedString // src: RTTI
{
public:
    uint64_t data;

    void Assign( const char* text );
};

struct ProcedureFactoryTable; // src: reasoned

extern "C" BSFixedString* BSFixedString_ctor_char( BSFixedString* outStr, const char* text );
extern "C" void           BSFixedString_operator_assign_2( BSFixedString* dst, const BSFixedString* src );
extern "C" void           BSFixedString_dtor( BSFixedString* str );
extern "C" void           BSCRC32_GenerateCRC_uint64( uint32_t* outHash, uint64_t key, uint32_t seed );
extern "C" bool           BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack(
    ProcedureFactoryTable* table,
    void*                  entries,
    uint32_t               hash,
    const BSFixedString*   key,
    void* const*           value,
    bool*                  existingOut );
extern "C" void BSTScatterTableBase_Rehash_IProcedure( ProcedureFactoryTable* table );
extern "C" int  atexit_atonexit( void ( *func )() );

inline void BSFixedString::Assign( const char* text )
{
    BSFixedString temp;
    BSFixedString_operator_assign_2( this, BSFixedString_ctor_char( &temp, text ) );
    BSFixedString_dtor( &temp );
}

struct ProcedureFactoryTable // src: reasoned
{
    uint8_t headerBytes[0x1818];
    void*   entries;
};

template <class Key, class Base, unsigned int Capacity>
class BSTCreateFactoryManager // src: RTTI
{
public:
    uint64_t              headerWord00;
    ProcedureFactoryTable table;
};

typedef BSTCreateFactoryManager<BSFixedString, IProcedure, 256> ProcedureFactoryManager;
typedef BSTDerivedCreator<BGSProcedureRange, IProcedure>        ProcedureRangeCreator;

extern "C" ProcedureFactoryManager* BSTSingletonImplicit_QInstance_IProcedure();

extern "C" BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureRangeParamTypes;
extern "C" uint64_t      autoRegBGSProcedureRange;
extern "C" uint32_t      S31_BGSProcedureRange;
extern "C" void          atexit_BGSProcedureRange_InitSDM_autoRegBGSProcedureRange();

template <class Creator, class FactoryManager>
class AutoRegisterFactory // src: RTTI
{
public:
    AutoRegisterFactory() {}
    virtual void Create() {}
};

template <class Product, class FactoryManager>
class AutoRegisterCreator // src: RTTI
    : public AutoRegisterFactory<BSTDerivedCreator<Product, IProcedure>, FactoryManager>
{
public:
    AutoRegisterCreator() {}
};

void RegisterProcedureRangeFactory() // src: RTTI
{
    BGSProcedureTyped_ProcedureTypeName_kProcedureRangeParamTypes.Assign( "Range" );

    if ( ( S31_BGSProcedureRange & 1 ) == 0 )
    {
        S31_BGSProcedureRange |= 1;
        void* self = new ( &autoRegBGSProcedureRange )
            AutoRegisterFactory<ProcedureRangeCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &BSTSingletonImplicit_QInstance_IProcedure()->table;
        uint32_t               crc;
        BSCRC32_GenerateCRC_uint64( &crc, BGSProcedureTyped_ProcedureTypeName_kProcedureRangeParamTypes.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack( table, table->entries, hash, &BGSProcedureTyped_ProcedureTypeName_kProcedureRangeParamTypes, &self, &existing ) )
        {
            BSTScatterTableBase_Rehash_IProcedure( table );
        }
        new ( &autoRegBGSProcedureRange ) AutoRegisterCreator<BGSProcedureRange, ProcedureFactoryManager>();
        atexit_atonexit( &atexit_BGSProcedureRange_InitSDM_autoRegBGSProcedureRange );
    }
}
}   // namespace ns_BGSProcedureRange_InitSDM

// @f4 0x140017e00  shared/ai/BGSProcedureRange.cpp:1609
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSProcedureRangeExecState_dtor {
#define BSTARRAY_SPECIAL_MEMBERS

class TESFileArray;
class TESForm {
public:
  virtual ~TESForm();
  TESFileArray* pSourceFiles;
  unsigned iFormFlags;
  unsigned iFormID;
  unsigned short sInGameFormFlags;
  unsigned char cFormType;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class MovementMessageUpdateRequestImmediate;
template <class T> class BSTEventSink {
public:
  virtual ~BSTEventSink() {}
};
template <class T> class BSTEventSource {
public:
  void UnregisterSink(BSTEventSink<T> *);
};
class Actor : public TESObjectREFR {
public:
  char referenceData[0x140];
  BSTEventSource<MovementMessageUpdateRequestImmediate> immediateUpdates;
};
template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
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
  BSUntypedPointerHandle() {}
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
class HandleManager
    : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5>> {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry
    BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut);
};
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

class NiNode : public NiRefObject {};
class BSPathingLocation {
public:
  char location[48];
  ~BSPathingLocation();
};
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  ~BSTArray() {
    if (this->data) {
      this->Deallocate();
      this->size = 0;
    }
  }
};
class BSPathingRequest {
public:
  virtual ~BSPathingRequest();
  long refCount;
};
class MovementParameters {
public:
  virtual ~MovementParameters();
  long refCount;
};
class BSActorPathingMessageQueue;
extern void *BSActorPathingMessageQueue_scalar_deleting_dtor(BSActorPathingMessageQueue *, unsigned);
class BSActorPathingMessageQueue {
public:
  long refCount;
  void Release() {
    if (!_InterlockedDecrement(&refCount))
      BSActorPathingMessageQueue_scalar_deleting_dtor(this, 1);
  }
};
class BSPathingSolution;
extern void BSPathingSolution_dtor(BSPathingSolution *);
class BSPathingSolution {
public:
  long refCount;
  void Release() {
    if (!_InterlockedDecrement(&refCount)) {
      BSPathingSolution_dtor(this);
      MemoryManager::Instance().Deallocate(this, false);
    }
  }
};
template <class T> struct BSTSmartPointer {
  T *ptr;
  ~BSTSmartPointer() {
    T *object = ptr;
    if (object && !_InterlockedDecrement(&object->refCount))
      delete object;
  }
};
template <>
inline BSTSmartPointer<BSActorPathingMessageQueue>::~BSTSmartPointer() {
  if (ptr)
    ptr->Release();
}
template <> inline BSTSmartPointer<BSPathingSolution>::~BSTSmartPointer() {
  if (ptr)
    ptr->Release();
}
class IProcedureTreeExecState {
public:
  virtual ~IProcedureTreeExecState() {}
};
class BGSProcedureRangeExecState
    : public BGSTypedItem<BGSProcedureRangeExecState, IProcedureTreeExecState>,
      public BSTEventSink<MovementMessageUpdateRequestImmediate> {
public:
  virtual ~BGSProcedureRangeExecState() throw();
  virtual void RecycleChildren();
  class WaypointRecord;
  NiPointer<NiNode> spWaypointGeometry;
  BSPathingLocation CurrentTargetLocation;
  BSTArray<WaypointRecord, BSTArrayHeapAllocator> ValidWaypoints,
      InvalidWaypoints;
  char CurrentWaypoint[20], WarpUtil[12];
  float fLastWaypointEvalTime;
  BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> hActor;
  BSTSmartPointer<BSPathingRequest> spRequest;
  BSTSmartPointer<MovementParameters> spParameters;
  BSTSmartPointer<BSActorPathingMessageQueue> spMessageQueue;
  BSTSmartPointer<BSPathingRequest> spRequestFromLeaderToLocation;
  int eState, eDestination;
  BSTSmartPointer<BSPathingSolution> spSolution;
  int iSpliceStartIndex, iSpliceEndIndex;
  float MovementTimer, GoToLeaderCooldown, SideSwitchCooldown;
  NiPoint3 IdleWanderPoint;
  bool bDoSplice, bPreferRightSide, RequiresDirectPathFromLeader, IsVisible;
  NiPointer<TESObjectREFR> spLeaderRef;
};

// src: PC_PDB_2019 0x140017e00
BGSProcedureRangeExecState::~BGSProcedureRangeExecState() throw() {
  NiPointer<Actor> spactor;
  BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
      hActor, spactor);
  Actor *actor = spactor.m_pObject;
  if (actor)
    actor->immediateUpdates.UnregisterSink(this);
  BGSProcedureRangeExecState::RecycleChildren();
}
}   // namespace ns_BGSProcedureRangeExecState_dtor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140018010  shared/ai/BGSProcedureRange.cpp:1621
// Does nothing (an empty override or callback).
void BGSProcedureRangeExecState_CleanUp()
{
}

// @f4 0x140018020  shared/ai/BGSProcedureRange.cpp:1627
namespace ns_BGSProcedureRangeExecState_RecycleChildren {
// addr: 0x140018020
// src: public symbol PC_PDB_2019 0x140018020
// BGSProcedureRangeExecState::RecycleChildren()

extern unsigned int uRangingCompanionFailsBeforeWarpAttempt_uValue_str;
extern float fRangingCompanionFailsAtDistanceRatio_uValue_str;

struct NiPoint3
{
    float x;
    float y;
    float z;
};

struct BSNavmeshWaypoint
{
    NiPoint3 Position;
    unsigned short usTriangleIndex;
    unsigned int uiFlags;
};

class BSPathingLocation;
class CompanionWarpUtil;

// BSPathingLocation::ClearTriangleData, CompanionWarpUtil::Initialize
extern void BSPathingLocation_ClearTriangleData(BSPathingLocation* self);
extern void CompanionWarpUtil_Initialize(CompanionWarpUtil* self, unsigned int uiMaxAttempts, float fDistance, unsigned int uiType, bool bEnabled);

class BSPathingLocation
{
public:
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    unsigned long long unk20;
    unsigned long long unk28;
};

class CompanionWarpUtil
{
public:
    unsigned int PathToStraightLineFailRatio;
    unsigned int unk04;
    unsigned int unk08;
};

class NiNode;

class BSHandleRefObject
{
public:
    virtual void Unused();
    virtual void DeleteThis();

    long m_uiRefCount;
};


class MovementParameters
{
public:
    virtual ~MovementParameters();

    long m_refCount;
};

void BSActorPathingMessageArray_BaseDtor(unsigned int* apSize);   // BSTArrayBase::~BSTArrayBase
// The items of the queue: room for one message inside, or a buffer on the heap; the size follows.  layout: ??_GBSActorPathingMessageQueue 0x14000da30
class BSActorPathingMessageArray
{
public:
    ~BSActorPathingMessageArray()
    {
        if (QBuffer())
        {
            DestructItems(0, uiSize);
            Deallocate();
            uiSize = 0;
        }
        BSActorPathingMessageArray_BaseDtor(&uiSize);
    }
    void DestructItems(unsigned int auiStart, unsigned int auiCount);
    void Deallocate();
    void* QBuffer() { return (uiLocalCapacity & 0x80000000) ? LocalBuffer : pHeapBuffer; }

    unsigned int uiLocalCapacity;
    union
    {
        void* pHeapBuffer;
        unsigned char LocalBuffer[24];
    };
    unsigned int uiSize;
};


class BSIntrusiveRefCounted
{
public:
    long m_refCount;
};

class BSActorPathingMessageQueue : public BSIntrusiveRefCounted
{
public:
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    BSActorPathingMessageArray Messages;
};

template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer& operator=(T* p)
    {
        if (m_pObject != p)
        {
            if (p)
                _InterlockedIncrement(&p->m_refCount);
            T* old = m_pObject;
            m_pObject = p;
            if (old && _InterlockedDecrement(&old->m_refCount) == 0)
                delete old;
        }
        return *this;
    }

    T* m_pObject;
};

class BGSProcedureRangeExecState
{
public:
    void* vtable;
    unsigned long long unk08;
    NiPointer<NiNode> spWaypointGeometry;
    BSPathingLocation CurrentTargetLocation;
    unsigned long long unk48;
    unsigned long long unk50;
    unsigned long long unk58;
    unsigned long long unk60;
    unsigned long long unk68;
    unsigned long long unk70;
    BSNavmeshWaypoint CurrentWaypoint;
    CompanionWarpUtil WarpUtil;
    float fLastWaypointEvalTime;
    unsigned int hActor;
    BSTSmartPointer<BSPathingRequest> spRequest;
    BSTSmartPointer<MovementParameters> spParameters;
    BSTSmartPointer<BSActorPathingMessageQueue> spMessageQueue;
    BSTSmartPointer<BSPathingRequest> spRequestFromLeaderToLocation;
    int eState;
    int eDestination;
    unsigned long long spSolution;
    int iSpliceStartIndex;
    int iSpliceEndIndex;
    int MovementTimer;
    int GoToLeaderCooldown;
    int SideSwitchCooldown;
    NiPoint3 IdleWanderPoint;
    bool bDoSplice;
    bool bPreferRightSide;
    bool RequiresDirectPathFromLeader;
    bool IsVisible;
    int unkF4;
    NiPointer<TESObjectREFR> spLeaderRef;
};

void BGSProcedureRangeExecState_RecycleChildren(BGSProcedureRangeExecState* self)
{
    BSPathingLocation_ClearTriangleData(&self->CurrentTargetLocation);
    self->CurrentWaypoint.usTriangleIndex = 0xffff;
    CompanionWarpUtil_Initialize(&self->WarpUtil, uRangingCompanionFailsBeforeWarpAttempt_uValue_str, fRangingCompanionFailsAtDistanceRatio_uValue_str, 2, true);
    self->fLastWaypointEvalTime = -FLT_MAX;
    self->spLeaderRef = 0;
    self->spRequest = 0;
    self->spParameters = 0;
    self->spMessageQueue = 0;
    self->eState = ::BGSProcedureRangeExecState::RANGE_STATE_RANGING;
}
}   // namespace ns_BGSProcedureRangeExecState_RecycleChildren

// @f4 0x140018130  shared/ai/BGSProcedureRange.cpp:1652
namespace ns_BGSProcedureRangeExecState_SaveGame {
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
};

// stand-in: BSHandleRefObject (the refcount of a reference)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();          // 08

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long m_refCount;           // 08
};

// src: RTTI (Actor)
class Actor : public TESForm, public BSHandleRefObject
{
};

// src: symbol map (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(ActorHandle& handle, Actor*& actor);

// src: reasoned name (counted actor pointer returned by a handle lookup)
struct ActorPointer
{
    Actor* m_pointer;
};

// src: reasoned name (resolves an actor handle to a counted pointer)
inline ActorPointer LookupActor(ActorHandle handle)
{
    ActorPointer actor;
    actor.m_pointer = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(handle, actor.m_pointer);
    return actor;
}

struct NiPoint3
{
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other) { x = other.x; y = other.y; z = other.z; return *this; }

    float x, y, z;
};

// src: symbol map (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);   // SaveDataEndian
    void SaveFormID(const TESForm* form, uint32_t flags);                                   // SaveFormID
    void ExpandBuffer(uint32_t size);                                                         // ExpandBuffer

    // writes count copies of value
    template <class T>
    void Write(T value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            const uint32_t size = m_size + sizeof(T);
            if (size > m_capacity)
                ExpandBuffer(size);
            *(T*)(m_buffer + m_size) = value;
            m_size = size;
        }
    }

    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019 (BGSSaveFormBuffer)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    uint8_t pad18[0x30 - 0x18];
};


// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T>
struct BSTSmartPointer
{
    T* m_pointer;
};


// src: RTTI (BSPathingStreamWrite)
class BSPathingStreamWrite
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
    virtual void DoWriteNumericID();
    // src: reasoned name (slot 12, writes a pathing request smart pointer)
    virtual void WriteRequest(const BSTSmartPointer<BSPathingRequest>& request);
};

// src: symbol map (PathingStreamSaveGame); constructor and destructor are out of line
struct PathingStreamSaveGame
{
    void PathingStreamSaveGame_ctor(BGSSaveGameBuffer* buffer);                // constructor
    void PathingStreamSaveGame_dtor();                                         // destructor

    BSPathingStreamWrite& Stream() { return *reinterpret_cast<BSPathingStreamWrite*>(this); }

    void* m_vtable;                 // 00
    BGSSaveGameBuffer* m_buffer;    // 08
};

// src: PC_PDB_2019 (BSPathingLocation)
class BSPathingLocation
{
public:
    void Write(BSPathingStreamWrite& stream) const;

    uint8_t pad00[0x30];
};

// src: PC_PDB_2019 (AITimeStamp)
struct AITimeStamp
{
    void SaveGame(BGSSaveGameBuffer* buffer) const;

    float m_time;
};


// src: PC_PDB_2019 (BSTEventSink<MovementMessageUpdateRequestImmediate>)
class MovementMessageUpdateRequestImmediateSink
{
public:
    virtual ~MovementMessageUpdateRequestImmediateSink();
};

// src: PC_PDB_2019 (BGSProcedureRangeExecState)
class TESObjectREFR;
class BGSProcedureRangeExecState : public IProcedureTreeExecState, public MovementMessageUpdateRequestImmediateSink
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData*);

    NiNode* spWaypointGeometry;                                       // 10
    BSPathingLocation CurrentTargetLocation;                        // 18
    uint8_t pad48[0x9c - 0x48];
    ActorHandle hActor;                                             // 9c
    BSTSmartPointer<BSPathingRequest> spRequest;                    // a0
    MovementParameters* spParameters;                                             // a8
    BSActorPathingMessageQueue* spMessageQueue;                                           // b0
    BSTSmartPointer<BSPathingRequest> spRequestFromLeaderToLocation;  // b8
    int32_t eState;                                                 // c0
    int32_t eDestination;                                           // c4
    BSPathingSolution* spSolution;                                               // c8
    int32_t iSpliceStartIndex;                                      // d0
    int32_t iSpliceEndIndex;                                        // d4
    AITimeStamp MovementTimer;                                      // d8
    AITimeStamp GoToLeaderCooldown;                                 // dc
    AITimeStamp SideSwitchCooldown;                                 // e0
    NiPoint3 IdleWanderPoint;                                       // e4
    bool bDoSplice;                                                 // f0
    bool bPreferRightSide;                                          // f1
    bool RequiresDirectPathFromLeader;                              // f2
    bool IsVisible;                                                 // f3
    TESObjectREFR* spLeaderRef;                                              // f8
};

// src: PC_PDB_2019 0x140018130
void BGSProcedureRangeExecState::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData*)
{
    PathingStreamSaveGame requestStream;
    requestStream.PathingStreamSaveGame_ctor(apSaveGameBuffer);
    CurrentTargetLocation.Write(requestStream.Stream());
    requestStream.Stream().WriteRequest(spRequest);
    requestStream.Stream().WriteRequest(spRequestFromLeaderToLocation);
    apSaveGameBuffer->SaveDataEndian(&eState, sizeof(eState), sizeof(eState), 0);
    apSaveGameBuffer->SaveDataEndian(&eDestination, sizeof(eDestination), sizeof(eDestination), 0);
    MovementTimer.SaveGame(apSaveGameBuffer);
    GoToLeaderCooldown.SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->Write(IdleWanderPoint);
    SideSwitchCooldown.SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->Write(bPreferRightSide);
    ActorPointer actor = LookupActor(hActor);
    apSaveGameBuffer->SaveFormID(actor.m_pointer, 0);
    if (actor.m_pointer)
        actor.m_pointer->DecRefHandle();
    apSaveGameBuffer->Write(RequiresDirectPathFromLeader);
    apSaveGameBuffer->Write(IsVisible);
    requestStream.PathingStreamSaveGame_dtor();
}
}   // namespace ns_BGSProcedureRangeExecState_SaveGame

// @f4 0x140018590  shared/ai/BGSProcedureRange.cpp:1704
namespace ns_BGSProcedureRangeExecState_InitLoadGame {
extern unsigned int uRangingCompanionFailsBeforeWarpAttempt_uValue_str;
extern float fRangingCompanionFailsAtDistanceRatio_uValue_str;
extern NiPoint3 NiPoint3_ZERO;
extern float real_42800000;

class BGSLoadFormBuffer;
class NiNode;
class BSPathingCell;
class BSNavmeshInfo;
class BSNavmesh;
class BSActorPathingMessageQueue;
class Actor;
class MovementMessageUpdateRequestImmediate;

// src: reasoned from the virtual destructor and intrusive reference count
class BSPathingRefObject {
public:
    virtual ~BSPathingRefObject() throw(); // Q14: The scoped intrusive reference uses a non-throwing release.

    long refCount;

    void IncRef()
    {
        _InterlockedIncrement(&refCount);
    }

    void DecRef() throw()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            delete this;
    }
};

// src: PC_PDB_2019 (smart pointer types)
struct BSTSmartPointerIntrusiveRefCount;

template <class T>
class NiPointer {
public:
    T* ptr;
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& other) throw() : ptr(other.ptr)
    {
        if (ptr)
            ptr->IncRef();
    }

    ~BSTSmartPointer() throw()
    {
        if (ptr)
            ptr->DecRef();
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& other) throw()
    {
        Assign(other.ptr);
        return *this;
    }

    BSTSmartPointer& operator=(T* replacement)
    {
        Assign(replacement);
        return *this;
    }

    T* ptr;

private:
    void Assign(T* replacement) throw()
    {
        // Q14: Test the incoming pointer against the current pointer before replacing it.
        if (replacement == ptr)
            return;

        T* previous = ptr;
        if (replacement)
            replacement->IncRef();
        ptr = replacement;
        if (previous)
            previous->DecRef();
    }
};

// src: PC_PDB_2019 (handle and event types)
template <unsigned int IndexBits, unsigned int AgeShift>
class BSUntypedPointerHandle {
    unsigned int value;
};


template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>>& handle,
                                NiPointer<T>& result);
};


template <class Event>
class BSTEventSource {
public:
    void RegisterSink(BSTEventSink<Event>* sink);
};


struct FindTriangleForLocationTraversableFilter : FindTriangleForLocationFilter {
    FindTriangleForLocationTraversableFilter(unsigned char traversal, float minHeight, float maxHeight);
    bool IsValidTri(const NiPoint3&, const BSNavmesh&, unsigned short, const NiPoint3&);

private:
    unsigned char traversal;
    float minHeight;
    float maxHeight;
};

class BSPathingLocation {
public:
    void ClearTriangleData();
    bool ResolveNavMeshInfo(FindTriangleForLocationFilter& filter);

private:
    NiPoint3 position;
    unsigned int locationFlags;
    BSTSmartPointer<BSPathingCell> cell;
    const BSNavmeshInfo* navMeshInfo;
    const BSNavmesh* navMesh;
    unsigned short triangle;
    float navMeshHeight;
};

// src: reasoned from the movement parameters reset
class MovementParameters : public BSPathingRefObject {
public:
    NiPoint3 targetDirection;
    float targetSpeed;
    float turnSpeed;
    float acceleration;
    float deceleration;
};

// src: PC_PDB_2019 (request type and pathing members)
class BSPathingRequest : public BSPathingRefObject {
public:
    BSPathingLocation start;
    BSPathingLocation destination;
    std::aligned_storage<0x6c, 4>::type searchParameters;
    unsigned char traversal;
    std::aligned_storage<0x20, 1>::type smoothingParameters;
    BSTSmartPointer<MovementParameters> movementParameters;
};

class BSPathingSolution {
public:
    ~BSPathingSolution();

    void IncRef()
    {
        _InterlockedIncrement(&refCount);
    }

    void DecRef()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            this->~BSPathingSolution();
            MemoryManager::Instance().Deallocate(this, false);
        }
    }

private:
    long refCount;
};

// src: PC_PDB_2019 (path manager singleton)
class BSPathManager {
public:
    BSPathManager();
    ~BSPathManager();

    bool BuildPath(const BSTSmartPointer<BSPathingRequest>& request,
                   const BSTSmartPointer<BSActorPathingMessageQueue>& queue, bool rebuild);
};

extern BSPathManager BSPathManager_QInstance_instance;
extern unsigned int BSPathManager_QInstance_local_static_guard;
extern void atexit_BSPathManager_QInstance_instance();

unsigned char* InitializeFields8And10And19And0(unsigned char* manager);


// src: reasoned from the actor handle and immediate movement event source
class Actor {
public:
    std::aligned_storage<0x20, 8>::type form;
    BSHandleRefObject handleRef;
    std::aligned_storage<0x140, 8>::type referenceAndActorInterfaces;
    BSTEventSource<MovementMessageUpdateRequestImmediate> movementUpdateRequests;

    void DecRefCount()
    {
        handleRef.DecRefCount();
    }
};

// src: PC_PDB_2019 (range procedure members)
class CompanionWarpUtil {
public:
    void Initialize(unsigned int attempts, float distance, unsigned int mode, bool enabled);

private:
    unsigned int attempts;
    float distance;
    unsigned int modeAndFlags;
};

class BSNavmeshWaypoint {
    NiPoint3 position;
    unsigned int navMeshID;
    unsigned short triangle;
};


class BGSProcedureRangeExecState : public IProcedureTreeExecState,
                                   public BSTEventSink<MovementMessageUpdateRequestImmediate> {
public:
    virtual void InitLoadGame(BGSLoadFormBuffer*);

private:
    struct WaypointRecord;

    enum RANGE_STATE {
        kIdle,
        kMoving,
        kPathPending
    };

    enum DESTINATION_MODE {};

    NiPointer<NiNode> spWaypointGeometry;
    BSPathingLocation CurrentTargetLocation;
    BSTArray<WaypointRecord, BSTArrayHeapAllocator> ValidWaypoints;
    BSTArray<WaypointRecord, BSTArrayHeapAllocator> InvalidWaypoints;
    BSNavmeshWaypoint CurrentWaypoint;
    CompanionWarpUtil WarpUtil;
    float fLastWaypointEvalTime;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> hActor;
    BSTSmartPointer<BSPathingRequest> spRequest;
    BSTSmartPointer<MovementParameters> spParameters;
    BSTSmartPointer<BSActorPathingMessageQueue> spMessageQueue;
    BSTSmartPointer<BSPathingRequest> spRequestFromLeaderToLocation;
    RANGE_STATE eState;
    DESTINATION_MODE eDestination;
    BSTSmartPointer<BSPathingSolution> spSolution;
};

// src: PC_PDB_2019 0x140018590
void BGSProcedureRangeExecState::InitLoadGame(BGSLoadFormBuffer*)
{
    WarpUtil.Initialize(uRangingCompanionFailsBeforeWarpAttempt_uValue_str, fRangingCompanionFailsAtDistanceRatio_uValue_str, 2, true);

    BSPathingRequest* request = spRequest.ptr;
    if (!request) {
        spParameters.ptr->targetSpeed = 0.0f;
        // Q14: The direction components are assigned as scalars.
        MovementParameters* parameters = spParameters.ptr;
        parameters->targetDirection.x = NiPoint3_ZERO.x;
        parameters->targetDirection.y = NiPoint3_ZERO.y;
        parameters->targetDirection.z = NiPoint3_ZERO.z;
        spParameters.ptr->turnSpeed = 0.0f;
        spParameters.ptr->acceleration = 0.0f;
        spParameters.ptr->deceleration = 0.0f;
    } else {
        BSTSmartPointer<MovementParameters> parameters(request->movementParameters);
        spParameters = parameters;
    }

    CurrentTargetLocation.ClearTriangleData();
    if (BSPathingRequest* currentRequest = spRequest.ptr) {
        FindTriangleForLocationTraversableFilter filter(currentRequest->traversal, 0.0f, real_42800000);
        CurrentTargetLocation.ResolveNavMeshInfo(filter);
    }

    if (eState == kPathPending) {
        // Q14: Use the existing path manager singleton and its initialization guard.
        if ((BSPathManager_QInstance_local_static_guard & 1) == 0) {
            BSPathManager_QInstance_local_static_guard |= 1;
            InitializeFields8And10And19And0(reinterpret_cast<unsigned char*>(&BSPathManager_QInstance_instance));
            atexit(atexit_BSPathManager_QInstance_instance);
        }
        if (!BSPathManager_QInstance_instance.BuildPath(spRequestFromLeaderToLocation, spMessageQueue, true))
            eState = kIdle;
    } else if (eState == kMoving) {
        eState = kIdle;
        spRequest = 0;
        spSolution = 0;
    }

    NiPointer<Actor> spactor = {0};
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hActor, spactor);
    if (Actor* actor = spactor.ptr) {
        actor->movementUpdateRequests.RegisterSink(this);
        actor->DecRefCount();
    }
}
}   // namespace ns_BGSProcedureRangeExecState_InitLoadGame

// @f4 0x140018b60  shared/ai/BGSProcedureRange.cpp:1644
namespace ns_BGSProcedureRangeExecState_ShouldIdle {


class Actor
{
public:
    uint8_t unk00[0x20];
    BSHandleRefObject handleRef; // 0x20
    uint8_t unk30[0x300 - 0x30];
    AIProcess* currentProcess;   // 0x300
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

bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const uint32_t& handle, Actor*& outActor);

class BGSProcedureRangeExecState
{
public:
    uint8_t unk00[0x9c];
    uint32_t hActor; // 0x9c

    bool ShouldIdle() const;
};

// src: PC_PDB_2019 0x140018b60
bool BGSProcedureRangeExecState::ShouldIdle() const
{
    Actor* spactor = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(hActor, spactor);
    NiPointerHolder<Actor> actor = { spactor };
    bool result = actor.ptr && actor.ptr->currentProcess && actor.ptr->currentProcess->CheckRangeWaypointIdleTimer();
    actor.Release();
    return result;
}
}   // namespace ns_BGSProcedureRangeExecState_ShouldIdle

// @f4 0x140018c00  shared/ai/BGSProcedureRange.cpp:1971
namespace ns_BGSProcedureRangeExecState_ProcessEvent {
extern "C" void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(void* self, void** out);
extern "C" float BSPathingSolution_ComputeDistanceBetweenNodes(const void* path, uint32_t a, uint32_t b);
extern "C" void SetDesiredMoveModeAndPathingSpeed_BGSProcedureRange(void* self, float value);
extern "C" float real_34000000;

struct BGSProcedureRangeExecState {
    uint8_t unk00[0x94];
    uint8_t unk94[0x24];
    uint32_t unk_b8;
};

struct MovementMessageUpdateRequestImmediate {
    uint8_t unk00[0x18];
    BSPathingSolution* spPath;
};

extern "C" int BGSProcedureRangeExecState_ProcessEvent(BGSProcedureRangeExecState* self, MovementMessageUpdateRequestImmediate* arEvent)
{
    void* result = nullptr;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&self->unk94, &result);
    void* ptr = result;
    if (ptr != nullptr) {
        if (self->unk_b8 == 4U) {
            float len = BSPathingSolution_ComputeDistanceBetweenNodes(arEvent->spPath, 0, 0xFFFFFFFFU);
            if (len > real_34000000) {
                SetDesiredMoveModeAndPathingSpeed_BGSProcedureRange(ptr, len);
            }
        }
        RefCounted* rc = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
    return Continue;
}
}   // namespace ns_BGSProcedureRangeExecState_ProcessEvent

// @f4 0x140018ca0  shared/ai/BGSProcedureRange.cpp:1940
namespace ns_BGSProcedureRangeExecState_SelectBestWaypointForActor {
class Actor;
extern uint64_t appTimer_uiLastTime;     // tick counter
extern const float real_3a83126f;  // tick scale
extern const float fRangingSearchDistanceSC_uValue_str;
extern const float fRangingearchHeightSC_uValue_str;

struct BSNavmeshWaypoint
{
	BSNavmeshWaypoint& operator=(const BSNavmeshWaypoint& a_rhs)
	{
		a = a_rhs.a;
		b = a_rhs.b;
		c = a_rhs.c;
		d = a_rhs.d;
		e = a_rhs.e;
		return *this;
	}

	uint32_t a;  // 00
	uint32_t b;  // 04
	uint32_t c;  // 08
	uint16_t d;  // 0C
	uint16_t pad0E;
	uint32_t e;  // 10
};

struct Candidate
{
	float         score;  // 00
	uint32_t      unk04;  // 04
	BSNavmeshWaypoint info;   // 08
};

struct CandidateArray
{
	Candidate* begin() const { return size == 0 ? 0 : data; }
	Candidate* end() const { return size == 0 ? 0 : data + size; }

	Candidate* data;      // 00
	uint32_t   capacity;  // 08
	uint32_t   pad0C;     // 0C
	uint32_t   size;      // 10
};

struct TESObjectREFR
{
	uint8_t unk00[0xD0];
	uint8_t position[0x10];  // D0
};

class BGSProcedureRangeExecState
{
public:
	void BGSProcedureRangeExecState_EnumerateWaypointsWithinCylinderForActor(void* a_context, void* a_position, float a_first, float a_second);
	bool BGSProcedureRangeExecState_SelectBestWaypointForActor(void* a_context, BSNavmeshWaypoint* a_best);

	uint8_t        unk000[0x48];
	CandidateArray candidates;  // 48
	uint8_t        unk060[0x38];
	float          fLastWaypointEvalTime;        // 98
	uint8_t        unk09C[0x5C];
	TESObjectREFR*    target;      // F8
};

bool BGSProcedureRangeExecState::BGSProcedureRangeExecState_SelectBestWaypointForActor(void* apActor, BSNavmeshWaypoint* arOutWaypoint)
{
	bool found = false;
	fLastWaypointEvalTime = static_cast<float>(appTimer_uiLastTime) * real_3a83126f;
	BGSProcedureRangeExecState_EnumerateWaypointsWithinCylinderForActor(apActor, target->position, fRangingSearchDistanceSC_uValue_str, fRangingearchHeightSC_uValue_str);
	if (candidates.size != 0) {
		float best = 0.0f;
		for (Candidate* it = candidates.begin(), *end = candidates.end(); it != end; ++it) {
			if (it->score > best) {
				found = true;
				best = it->score;
				*arOutWaypoint = it->info;
			}
		}
	}
	return found;
}
}   // namespace ns_BGSProcedureRangeExecState_SelectBestWaypointForActor

// @f4 0x140019680  shared/ai/BGSProcedureRange.cpp:2061
namespace ns_RangeFollowerInfo_SaveGame {
struct Payload {
    uint32_t header;
    uint32_t value;
    float x;
    float y;
    float z;
};

struct BGSSaveGameBuffer {
    void* header;
    uint8_t* Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
};

extern "C" {
void AITimeStamp_SaveGame(const Payload* self, BGSSaveGameBuffer* buffer);
void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer* buffer, uint32_t requiredSize);
}

void FUN_ADDRESS(const Payload* self, BGSSaveGameBuffer* apSaveGameBuffer)
{
    AITimeStamp_SaveGame(self, apSaveGameBuffer);

    uint32_t end = apSaveGameBuffer->iBufferPosition;
    const uint32_t value = self->value;
    end += 4;
    if (end > apSaveGameBuffer->iBufferSize)
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, end);
    *reinterpret_cast<uint32_t*>(apSaveGameBuffer->Buffer + apSaveGameBuffer->iBufferPosition) = value;
    apSaveGameBuffer->iBufferPosition = end;

    end += 4;
    const float x = self->x;
    if (end > apSaveGameBuffer->iBufferSize)
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, end);
    *reinterpret_cast<float*>(apSaveGameBuffer->Buffer + apSaveGameBuffer->iBufferPosition) = x;
    apSaveGameBuffer->iBufferPosition = end;

    end += 4;
    const float y = self->y;
    if (end > apSaveGameBuffer->iBufferSize)
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, end);
    *reinterpret_cast<float*>(apSaveGameBuffer->Buffer + apSaveGameBuffer->iBufferPosition) = y;
    apSaveGameBuffer->iBufferPosition = end;

    end += 4;
    const float z = self->z;
    if (end > apSaveGameBuffer->iBufferSize)
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, end);
    *reinterpret_cast<float*>(apSaveGameBuffer->Buffer + apSaveGameBuffer->iBufferPosition) = z;
    apSaveGameBuffer->iBufferPosition = end;
}
}   // namespace ns_RangeFollowerInfo_SaveGame

// @f4 0x140019760  shared/ai/BGSProcedureRange.cpp:2072
void AITimeStamp_LoadGame(void*, void*);
void BGSLoadGameBuffer_LoadDataEndian(void*, void*, uint32_t, uint32_t);

void RangeFollowerInfo_LoadGame(int* self, void* apLoadGameBuffer)
{
    AITimeStamp_LoadGame(self, apLoadGameBuffer);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, self + 1, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, self + 2, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, self + 3, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, self + 4, 4, 4);
}

// @f4 0x140019a00  shared/ai/BGSProcedureRange.cpp:2258
namespace ns_RangeLeaderInfo_LoadGame {
class BGSLoadGameBuffer;
void AITimeStamp_LoadGame(void*, void*);
uint32_t BGSLoadGameBuffer_LoadVariableSizedValue(void*);
void BSTArray_SetSize_Actor(void*, uint32_t);
void BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(void*, void*);

struct RangeLeaderInfo {
    char pad[8];
    int* FollowersA_pBuffer;
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
};

void RangeLeaderInfo::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    AITimeStamp_LoadGame(this, apLoadGameBuffer);
    uint32_t n = BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
    BSTArray_SetSize_Actor(&FollowersA_pBuffer, n);
    for (uint32_t i = 0; i < n; i++)
        BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(apLoadGameBuffer, &FollowersA_pBuffer[i]);
}
}   // namespace ns_RangeLeaderInfo_LoadGame

// @f4 0x14001a710  shared/ai/BGSProcedureRange.cpp:2392
namespace ns_BGSRangeFormationsSingleton_SaveGame {
class TESForm;
class Actor;
class RangeFollowerInfo;
class RangeLeaderInfo;
class HandleManager;
class BSTSingletonSDMOpStaticBuffer;
template <unsigned int BITS_PER_INDEX, unsigned int BITS_PER_HANDLE> class BSUntypedPointerHandle;
template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle;

class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* apForm, unsigned int auiFormID);
    template <class T, class Handle> void SaveFormID(BSPointerHandle<T, Handle> a_handle, unsigned int auiFormID);
    void SaveVariableSizedValue(unsigned int auiValue);
};

// A reference-counted object as NiPointer sees it: the low ten bits of the count record changes since the last one
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void OnRefCountChanged();   // slot 1

    void Release()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3FF) == 0)
            OnRefCountChanged();
    }

    unsigned int m_uiRefCount;   // 0x8
};

class TESForm {};

class Actor : public TESForm
{
public:
    void Release() { refCounted.Release(); }

    unsigned char unused000[0x20];
    NiRefObject refCounted;   // 0x20
};

// A handle to an actor, and the smart pointer the handle manager resolves it into
template <unsigned int BITS_PER_INDEX, unsigned int BITS_PER_HANDLE>
class BSUntypedPointerHandle
{
public:
    unsigned int handle;
};

template <class T, class Handle>
class BSPointerHandle
{
public:
    Handle handle;
};

// The part of the engine's smart pointer that the handle manager fills (the release is written out below)
template <class T>
class NiPointer
{
public:
    NiPointer() : _ptr(nullptr) {}

    T* _ptr;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Without aliasing: the callers of the game keep the resolved pointer in a register across their later calls
    static __declspec(noalias) bool GetSmartPointer(BSPointerHandle<T>& a_handle, NiPointer<T>& a_ptr);
};


// A slot of the table: the key, the value and the chain pointer (null while the slot is empty)
template <class K, class V, class S>
struct BSTScatterTableEntry
{
    K key;
    V value;
    BSTScatterTableEntry* next;
    bool IsEmpty() const { return next == nullptr; }
};

// The table's hash policy: a CRC of the key
template <class K> struct BSTScatterTableDefaultHashPolicy {};


template <class K, class V, class S, class H, class A, unsigned int GROW = 8>
struct BSTScatterTableTraits
{
    typedef K key_type;
    typedef V value_type;
    typedef BSTScatterTableEntry<K, V, S> entry_type;
};

template <class Traits>
class BSTScatterTableKernel
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type Entry;

    template <class F>
    bool SetAt(Entry* a_table, unsigned int auiHash, const key_type& a_key, const value_type& a_value, F& a_functor);

    unsigned int unused000;          // 0x00
    unsigned int m_size;             // 0x04
    unsigned int m_freeCount;        // 0x08
    unsigned int m_growThreshold;    // 0x0C
    Entry* m_chainEnd;               // 0x10
    Entry* unused018;                // 0x18
    Entry* m_table;                  // 0x20
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
    typedef BSTScatterTableKernel<Traits> Kernel;
public:
    struct ConstIterator
    {
        Entry* m_entry;
        Entry* m_bufferEnd;

        ConstIterator(Entry* a_entry, Entry* a_bufferEnd) : m_entry(a_entry), m_bufferEnd(a_bufferEnd) {}

        ConstIterator& operator++()
        {
            do
            {
                ++m_entry;
            }
            while (m_entry < m_bufferEnd && m_entry->IsEmpty());
            return *this;
        }
        const Entry& operator*() const { return *m_entry; }
        const Entry* operator->() const { return m_entry; }
        bool operator!=(const ConstIterator& a_other) const { return m_entry != a_other.m_entry; }
    };

    // Advance a_entry while it is inside the buffer and its slot is empty; false once it cannot advance
    static bool SkipEmpty(Entry*& a_entry, Entry* a_bufferEnd)
    {
        if (a_entry < a_bufferEnd && a_entry->IsEmpty())
        {
            ++a_entry;
            return true;
        }
        return false;
    }

    // The first occupied slot; past the buffer when every slot is empty
    ConstIterator begin() const
    {
        Entry* pEntry = nullptr;
        Entry* pBufferEnd = nullptr;
        if (m_table)
        {
            pBufferEnd = m_table + m_size;
            pEntry = m_table;
            while (SkipEmpty(pEntry, pBufferEnd)) {}
        }
        return ConstIterator(pEntry, pBufferEnd);
    }

    ConstIterator end() const
    {
        Entry* pBufferEnd = m_table ? m_table + m_size : nullptr;
        return ConstIterator(pBufferEnd, pBufferEnd);
    }

    unsigned int size() const { return m_size - m_freeCount; }

protected:
    BSTScatterTableBase(unsigned int auiSize);
    ~BSTScatterTableBase();

private:
    void Rehash();
};

// The 8 bytes a hash table container has in front of its scatter table (this function does not touch them)
struct BSTScatterTablePrefix
{
    void* unused000;
};

template <class K, class V>
struct BSTDefaultScatterTable
{
    typedef BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> Entry;
    typedef BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>, BSTScatterTableHeapAllocator<Entry> > Traits;
};

template <class K, class V, template <class, class> class T = BSTDefaultScatterTable>
class BSTHashMap : public BSTScatterTablePrefix, public BSTScatterTableBase<typename T<K, V>::Traits>
{
    typedef BSTScatterTableBase<typename T<K, V>::Traits> Base;
public:
    typedef typename Base::key_type key_type;
    typedef typename Base::value_type value_type;
    typedef typename Base::ConstIterator ConstIterator;

    BSTHashMap(unsigned int auiSize) : Base(auiSize) {}

    ConstIterator begin() const { return Base::begin(); }
    ConstIterator end() const { return Base::end(); }
    unsigned int size() const { return Base::size(); }
};

class RangeFollowerInfo
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;
};

class RangeLeaderInfo
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;
};


template <class T, class Op>
class BSTSingletonSDM
{
public:
    unsigned int unused000;
};

typedef BSPointerHandle<Actor> ActorHandle;
typedef BSTHashMap<ActorHandle, RangeFollowerInfo*, BSTDefaultScatterTable> FollowerInfoMap;
typedef BSTHashMap<ActorHandle, RangeLeaderInfo*, BSTDefaultScatterTable> LeaderInfoMap;

class BGSRangeFormationsSingleton : public BSTSingletonSDM<BGSRangeFormationsSingleton, BSTSingletonSDMOpStaticBuffer>
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    BSReadWriteLock MapsLock;       // 0x4
    FollowerInfoMap FollowerInfo;   // 0x10
    LeaderInfoMap LeaderInfo;       // 0x40
};

// src: PC_PDB_2019 0x14001a710
void BGSRangeFormationsSingleton::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    apSaveGameBuffer->SaveVariableSizedValue(FollowerInfo.size());
    for (auto iter = FollowerInfo.begin(); iter != FollowerInfo.end(); ++iter)
    {
        uint32_t handleValue = 0;
        RangeFollowerInfo* pInfo = nullptr;
        if (auto pEntry = iter.operator->())
        {
            handleValue = pEntry->key.handle.handle;
            pInfo = pEntry->value;
        }
        BSPointerHandle<Actor> handle;
        handle.handle.handle = handleValue;
        NiPointer<Actor> actor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, actor);

        // Resolve the handle, write the actor's id and give the reference back
        Actor* pActor = actor._ptr;
        apSaveGameBuffer->SaveFormID(pActor, 0);
        if (pActor)
            pActor->Release();
        pInfo->SaveGame(apSaveGameBuffer);
    }

    apSaveGameBuffer->SaveVariableSizedValue(LeaderInfo.size());
    for (auto iter = LeaderInfo.begin(); iter != LeaderInfo.end(); ++iter)
    {
        uint32_t handleValue = 0;
        RangeLeaderInfo* pInfo = nullptr;
        if (auto pEntry = iter.operator->())
        {
            handleValue = pEntry->key.handle.handle;
            pInfo = pEntry->value;
        }
        BSPointerHandle<Actor> handle;
        handle.handle.handle = handleValue;
        NiPointer<Actor> actor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, actor);

        // Resolve the handle, write the actor's id and give the reference back
        Actor* pActor = actor._ptr;
        apSaveGameBuffer->SaveFormID(pActor, 0);
        if (pActor)
            pActor->Release();
        pInfo->SaveGame(apSaveGameBuffer);
    }
}
}   // namespace ns_BGSRangeFormationsSingleton_SaveGame

// @f4 0x14001ae50  shared/ai/BGSProcedureRange.cpp:2449
namespace ns_BGSRangeFormationsSingleton_Revert {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned char MemoryManager_Instance_uiinitFence[];
void BSTScatterTableBase_KillTable_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange_2(__int64, __int64, int);
void MemoryManager_Deallocate(__int64, __int64, int);
void MemoryManager_UpdateInitState(__int64, __int64);

void BGSRangeFormationsSingleton_Revert(__int64 self)
{
    __int64 v1007;
    __int64 v1008;
    unsigned int v1009;
    __int64 v1010;
    __int64 v1011;
    __int64 v1012;
    __int64 v1013;
    __int64 v1014;
    __int64 v1028;
    unsigned int v1029;
    __int64 v1030;
    unsigned int v1045;
    unsigned int v1046;
    __int64 v1047;
    __int64 v1048;
    unsigned int v1049;
    {
        __int64 v_lh0;
    v1007 = (__int64)(*(__int64*)((char*)((__int64)(self)) + 56));
    v1008 = (__int64)((__int64)(self));
    if (v1007 != (__int64)0) {
        v1009 = (unsigned int)(*(int*)((char*)((__int64)(self)) + 28));
        if (v1009 == (unsigned int)0) goto LocalL;
        v1010 = (__int64)(v1007 + (__int64)16);
        v1011 = (unsigned int)((unsigned int)0);
        do {
            v1009 = (unsigned int)(v1009 - (unsigned int)1);
            if ((__int64)*(__int64*)((char*)(v1010)) != v1011) {
                v1012 = (__int64)(*(__int64*)((char*)(v1010) - 8));
                if ((int)(*(int*)MemoryManager_Instance_uiinitFence) != (int)2) {
                    v1013 = (__int64)((__int64)MemoryManager_Instance_uiinitFence);
                    v1014 = (__int64)((__int64)MemoryManager_Instance_cbuffer);
                    MemoryManager_UpdateInitState((__int64)(v1014), (__int64)(v1013));
                }
                v1028 = (__int64)((__int64)MemoryManager_Instance_cbuffer);
                v1029 = (unsigned int)((unsigned int)0);
                v1030 = (__int64)(v1012);
                MemoryManager_Deallocate((__int64)(v1028), (__int64)(v1030), (int)((int)(v1029)));
                *(__int64*)((char*)(v1010)) = (__int64)(v1011);
            }
            v1010 = (__int64)(v1010 + (__int64)24);
        } while (v1009 != (unsigned int)0);
        goto LocalL;
    }
    v1045 = (unsigned int)((unsigned int)0);
    *(int*)((char*)((__int64)(self)) + 28) = (int)(v1045);
    LocalL:;
    v1046 = (unsigned int)(*(int*)((char*)(v1008) + 28));
    v1047 = (__int64)(v1008 + (__int64)72);
    v1048 = (__int64)((__int64)&v_lh0);
    v1049 = (unsigned int)((unsigned int)0);
    *(int*)((char*)(v1008) + 32) = (int)(v1046);
    *(int*)((char*)(v1008) + 36) = (int)(v1046);
    }
    BSTScatterTableBase_KillTable_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange_2((__int64)(v1047), (__int64)(v1048), (int)((int)(v1049)));
    return;
}
}   // namespace ns_BGSRangeFormationsSingleton_Revert

// @f4 0x14001b0c0  game/ai/AIProcess.h:1380
namespace ns_BGSProcedureRange_lambda_86af4137_operator_call {
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void*);

int BGSProcedureRange_lambda_86af4137_operator_call(void** self)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*self);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureRange_lambda_86af4137_operator_call

// @f4 0x14001b0f0  game/ai/AIProcess.h:1395
namespace ns_BGSProcedureRange_lambda_78ddb681_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void*);

int BGSProcedureRange_lambda_78ddb681_operator_call(void** self)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*self);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureRange_lambda_78ddb681_operator_call

// @f4 0x14001b790  shared/ai/BGSProcedureRange.cpp:283
namespace ns_SetDesiredMoveModeAndPathingSpeed_BGSProcedureRange {
extern float fMinDistToRunC_uValue_str;
extern float fMinDistToJogC_uValue_str;
extern float fMinDistToWalkFastC_uValue_str;

extern "C" void AIProcess_SetActorsAnimation(void* sink, void* owner, uint32_t flags, uint32_t extra);

struct Owner300 {
    char pad[0x300];
    void* sink;
};

void SetDesiredMoveModeAndPathingSpeed_BGSProcedureRange(Owner300* arActor, float afCurrentDistanceC)
{
    uint32_t flags = 0x41;
    if (afCurrentDistanceC > fMinDistToRunC_uValue_str)
        flags = 0x81;
    else if (afCurrentDistanceC > fMinDistToJogC_uValue_str)
        flags = 0x1001;
    else if (afCurrentDistanceC > fMinDistToWalkFastC_uValue_str)
        flags = 0x2001;

    void* sink = arActor->sink;
    if (sink)
        AIProcess_SetActorsAnimation(sink, arActor, flags, 0);
}
}   // namespace ns_SetDesiredMoveModeAndPathingSpeed_BGSProcedureRange

// @f4 0x14001b8e0  shared/ai/BGSProcedureRange.cpp:330
namespace ns_IsPlayerInDialogue {
extern void* BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
extern void* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
bool PlayerCamera_QCameraEquals(void*, int);

struct Obj {
    char pad[0x4c];
    char field4c;
};

bool IsPlayerInDialogue()
{
    Obj* p = (Obj*)BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
    if (p->field4c != 0 || PlayerCamera_QCameraEquals(BSTSingletonSDMBase_pinstanceS_PlayerCamera, 0xc))
        return true;
    return false;
}
}   // namespace ns_IsPlayerInDialogue

// @f4 0x14001b920  shared/ai/BGSProcedureRange.cpp:338
namespace ns_FixPathingLocationZ {
extern "C" bool BSPathingLocation_IsWaterLocation(void*, bool);
extern "C" bool BSPathingLocation_GetNavMeshZRange(void*, float*);

struct Vec3 {
    float x, y, z;
    void FixPathingLocationZ(float target, bool flag);
};

void Vec3::FixPathingLocationZ(float aRefZ, bool isSwimming)
{
    Vec3 v = *this;
    if (BSPathingLocation_IsWaterLocation(this, true) || isSwimming)
        v.z = aRefZ;
    else {
        float out;
        if (BSPathingLocation_GetNavMeshZRange(this, &out))
            v.z = out;
    }
    *this = v;
}
}   // namespace ns_FixPathingLocationZ

// @f4 0x14001b9c0  shared/ai/BGSProcedureRange.cpp:2128
namespace ns_BGSProcedureRange_lambda_544a6126_operator_call {
struct R { char pad[4]; uint32_t d; };
extern "C" R* BGSRangeFormationsSingleton_QFollowerInfo(void*, int*);
extern void* BSTSingletonSDMBase_pinstanceS_BGSRangeFormationsSingleton;

int BGSProcedureRange_lambda_544a6126_operator_call(void* self, int* a, int* ahActorRight)
{
    int v;
    v = *a;
    R* followerInfo = BGSRangeFormationsSingleton_QFollowerInfo(BSTSingletonSDMBase_pinstanceS_BGSRangeFormationsSingleton, &v);
    v = *ahActorRight;
    R* followerInfo2 = BGSRangeFormationsSingleton_QFollowerInfo(BSTSingletonSDMBase_pinstanceS_BGSRangeFormationsSingleton, &v);
    uint32_t d1 = followerInfo ? followerInfo->d : 0xffffffffu;
    uint32_t d2 = followerInfo2 ? followerInfo2->d : 0xffffffffu;
    int r = 0;
    if (d1 > d2) {
        r = 1;
    } else {
        if (d2 > d1) r = -1;
    }
    return r;
}
}   // namespace ns_BGSProcedureRange_lambda_544a6126_operator_call

// @f4 0x14001ba50  shared/ai/BGSProcedureRange.cpp:2143
namespace ns_BGSProcedureRange_lambda_544a6126_helper_func_cdecl {
extern "C" int BGSProcedureRange_lambda_544a6126_operator_call(void*, void*, void*);

int BGSProcedureRange_lambda_544a6126_helper_func_cdecl(int* self, int* a)
{
    int v1 = *a;
    int v2 = *self;
    return BGSProcedureRange_lambda_544a6126_operator_call(0, &v2, &v1);
}
}   // namespace ns_BGSProcedureRange_lambda_544a6126_helper_func_cdecl

// @f4 0x14001bc00  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcedureRange_lambda_295e0008_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSProcedureRange_lambda_295e0008_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSProcedureRange_lambda_295e0008_operator_call

// @f4 0x14001bc80  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcedureRange_lambda_07d5c107_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSProcedureRange_lambda_07d5c107_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSProcedureRange_lambda_07d5c107_operator_call

// @f4 0x14001bd30  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureRange_lambda_4ff0e854_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSProcedureRange_lambda_4ff0e854_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSProcedureRange_lambda_4ff0e854_operator_call

// @f4 0x14001bd80  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureRange_lambda_4ff0e854_helper_func_cdecl {
struct AnimationSingleton;

// Singleton instance pointer for the animation entry database.
extern AnimationSingleton* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

// Forces the given entry to load. // src: PDB 1.10.155
extern void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* aDatabase, void* aEntry);

// State word of a resource entry. // src: PDB 1.10.155
struct EntryCtrl
{
    volatile unsigned int Value;
};

// BSResource::EntryBase layout up to the state word. // src: PDB 1.10.155
struct ResourceEntry
{
    char Reserved[0xC];
    EntryCtrl Ctrl;
};

// Handle holding a pointer to its resource entry. // src: PDB 1.10.155
struct EntryHandle
{
    ResourceEntry* pEntry;
};

// Entry database embedded in the animation singleton. // src: PDB 1.10.155
struct EntryDBBase
{
    char Opaque[1];
};

// Animation database singleton layout. // src: PDB 1.10.155
struct AnimationSingleton
{
    char Reserved[0x100];
    EntryDBBase Database;
};

// Lambda helper for BGSProcedureRange: force-loads entries still in a
// pending state, then reports success. // src: PDB 1.10.155
bool BGSProcedureRange_lambda_4ff0e854_helper_func_cdecl(const EntryHandle* aHandle)
{
    AnimationSingleton* instance = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    ResourceEntry* entry = aHandle->pEntry;
    unsigned int state = entry->Ctrl.Value & 0x70000000u;
    if (state == 0x10000000u || state == 0x20000000u)
    {
        void* db = &instance->Database;
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(db, entry);
        (void)entry->Ctrl.Value;
    }
    return true;
}
}   // namespace ns_BGSProcedureRange_lambda_4ff0e854_helper_func_cdecl

// @f4 0x14001be00  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool BGSProcedureRange_lambda_7036b973_operator_call(void* context, void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}

// @f4 0x14001be20  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureRange_lambda_7036b973_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSProcedureRange_lambda_7036b973_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSProcedureRange_lambda_7036b973_helper_func_cdecl

// @f4 0x14001beb0  game/ai/AIProcess.h:1441
namespace ns_BGSProcedureRange_lambda_4f851cc7_operator_call {
uint32_t BSTArray_EquippedItem_BSScrapArrayAllocator_Add(FormEntryArray* output, const FormEntry* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType(FormTypeCollector* collector, const FormEntry& arEquippedItem)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(arEquippedItem.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*collector->output, &arEquippedItem);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureRange_lambda_4f851cc7_operator_call

// @f4 0x14001bef0  game/ai/AIProcess.h:1453
namespace ns_BGSProcedureRange_lambda_ab1a202e_operator_call {
extern "C" void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void*);

int BGSProcedureRange_lambda_ab1a202e_operator_call(void** self)
{
    void* p = *self;
    void* q = *(void**)p;
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(q);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureRange_lambda_ab1a202e_operator_call

// @f4 0x14001bf30  game/ai/AIProcess.h:1441
namespace ns_BGSProcedureRange_lambda_fecbe090_operator_call {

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

uint32_t BGSProcedureRange_lambda_fecbe090_operator_call(Functor* self, Form** arEquippedItem)
{
    return (*self)(arEquippedItem);
}
}   // namespace ns_BGSProcedureRange_lambda_fecbe090_operator_call

// @f4 0x14001bfc0  bscore/bstarrayalg.h:351
namespace ns_AddUnique_BGSProcedureRangeExecState {
extern int Find_BGSProcedureRangeExecState(void*, void*, int, void*);
extern void BSTArray_Add_BGSProcedureRangeExecState(void*, void*);

void AddUnique_BGSProcedureRangeExecState(void* arArray, void* arValue)
{
    uint64_t tmp;
    int r = Find_BGSProcedureRangeExecState(arArray, arValue, 0, &tmp);
    if (r == -1) {
        BSTArray_Add_BGSProcedureRangeExecState(arArray, arValue);
    }
}
}   // namespace ns_AddUnique_BGSProcedureRangeExecState

// @f4 0x14001c000  bscore/bstarrayalg.inl:49
namespace ns_ArrayPartitionRecursive_lambda_544a6126 {

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

struct RangeFollowerInfo
{
    float fExpiration;
    unsigned int iGroup;
};

extern void* BSTSingletonSDMBase_pinstanceS_BGSRangeFormationsSingleton;
RangeFollowerInfo* BGSRangeFormationsSingleton_QFollowerInfo(void*, const ActorHandle&);

struct FollowerGroupLess
{
    bool operator()(ActorHandle a, ActorHandle b) const
    {
        ActorHandle tmp = a;
        RangeFollowerInfo* infoA = BGSRangeFormationsSingleton_QFollowerInfo(BSTSingletonSDMBase_pinstanceS_BGSRangeFormationsSingleton, tmp);
        tmp = b;
        RangeFollowerInfo* infoB = BGSRangeFormationsSingleton_QFollowerInfo(BSTSingletonSDMBase_pinstanceS_BGSRangeFormationsSingleton, tmp);
        unsigned int ga = infoA ? infoA->iGroup : -1;
        unsigned int gb = infoB ? infoB->iGroup : -1;
        return ga > gb;
    }
};

template <class T>
inline void Swap(T& a, T& b)
{
    unsigned int ta = a.iBits, tb = b.iBits;
    b.iBits = ta;
    a.iBits = tb;
}

unsigned int ArrayPartitionRecursive_lambda_544a6126(BSTArray<ActorHandle, BSTArrayHeapAllocator>& arArray, const FollowerGroupLess& arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
    unsigned int i = aiLowIndex;
    unsigned int j = aiHighIndex;
    const ActorHandle& pivot = ((ActorHandle*)arArray.data)[aiLowIndex];
    while (i < j)
    {
        while (i < j && arFunctor(((ActorHandle*)arArray.data)[j], pivot))
        {
            --j;
        }
        while (i < j)
        {
            if (arFunctor(((ActorHandle*)arArray.data)[i], pivot))
            {
                Swap(((ActorHandle*)arArray.data)[j], ((ActorHandle*)arArray.data)[i]);
                break;
            }
            ++i;
        }
    }
    Swap(((ActorHandle*)arArray.data)[j], ((ActorHandle*)arArray.data)[aiLowIndex]);
    return j;
}
}   // namespace ns_ArrayPartitionRecursive_lambda_544a6126

// @f4 0x14001c170  bscore/bstarrayalg.inl:75
namespace ns_ArrayQuickSortRecursive_lambda_544a6126 {
// Sorts the items from first to last of an array with a comparison: partitions the range around a pivot and
// sorts both sides.


class Comparison;

// A BSTArray; a private stand-in until include/ has the BSTArray template.
class SortedArray
{
public:
    uint32_t ArrayPartitionRecursive_lambda_544a6126(Comparison& compare, uint32_t first, uint32_t last);  // partitions, returns the pivot
    void ArrayQuickSortRecursive_lambda_544a6126(Comparison& compare, uint32_t first, uint32_t last);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase items;
};

void SortedArray::ArrayQuickSortRecursive_lambda_544a6126(Comparison& arFunctor, uint32_t aiLowIndex, uint32_t aiHighIndex)
{
    if (aiLowIndex < aiHighIndex)
    {
        uint32_t pivot = ArrayPartitionRecursive_lambda_544a6126(arFunctor, aiLowIndex, aiHighIndex);
        if (pivot != 0)
            ArrayQuickSortRecursive_lambda_544a6126(arFunctor, aiLowIndex, pivot - 1);
        if (pivot < items.size - 1)
            ArrayQuickSortRecursive_lambda_544a6126(arFunctor, pivot + 1, aiHighIndex);
    }
}
}   // namespace ns_ArrayQuickSortRecursive_lambda_544a6126

// @f4 0x14001c250  bscore/BSCRC32.h:107
namespace ns_BSCRC32_CRC_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_BGSProcedureRange {
extern "C" void BSCRC32_GenerateCRC_2(int*, int, int);

int BSCRC32_CRC_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_BGSProcedureRange(int* aData, int aInitialValue)
{
    int result;
    BSCRC32_GenerateCRC_2(&result, *aData, aInitialValue);
    return result;
}
}   // namespace ns_BSCRC32_CRC_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_BGSProcedureRange

// @f4 0x14001c270  bscore/BSCRC32.h:88
namespace ns_BSCRC32_CRC_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_BSIntToType {
extern "C" void BSCRC32_GenerateCRC_2(int*, int, int);

int BSCRC32_CRC_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_BSIntToType(int* aData, int aInitialValue, int unused)
{
    int uiCRC;
    BSCRC32_GenerateCRC_2(&uiCRC, *aData, aInitialValue);
    return uiCRC;
}
}   // namespace ns_BSCRC32_CRC_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_BSIntToType

// @f4 0x14001c290  bspathfinding/BSNavmeshRaycast.h:78
namespace ns_BSNavmeshRaycast_Cast_NullEdgeTraversalFunctor {
// A point or vector in game space.  src: modding community (Buffout 4 PDB)
class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    NiPoint3 operator+(const NiPoint3& other) const { return NiPoint3(x + other.x, y + other.y, z + other.z); }
    NiPoint3 operator-(const NiPoint3& other) const { return NiPoint3(x - other.x, y - other.y, z - other.z); }
    NiPoint3 operator*(float scale) const { return NiPoint3(x * scale, y * scale, z * scale); }
    NiPoint3& operator+=(const NiPoint3& other)
    {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }
    NiPoint3& operator*=(float scale)
    {
        x *= scale;
        y *= scale;
        z *= scale;
        return *this;
    }

    float x;
    float y;
    float z;
};

// One navmesh triangle: its three vertex indices and the triangles across its three edges.
struct BSNavmeshTriangle {
    uint16_t vertices[3];
    uint16_t neighbours[3];
    uint32_t flags;
    uint32_t coverFlags;
    uint32_t extraInfo;
};

struct BSNavmeshVertexArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct BSNavmeshTriangleArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct BSFastNavmeshEdgeHandle;

// The kind of extra information an edge carries; -1 when it has none.  src: modding community (Buffout 4 PDB)
enum EDGE_EXTRA_INFO_TYPE {
    EDGE_EXTRA_INFO_NONE = -1
};

// A navmesh of one cell.  src: RTTI
class BSNavmesh : public NiRefObject {
public:
    // BSNavmesh::FindExitEdge  // src: modding community (Buffout 4 PDB)
    int FindExitEdge(uint16_t triangle, NiPoint3& from, NiPoint3& to, NiPoint3& exitPoint);
    // BSNavmesh::GetEdgeVertices  // src: modding community (Buffout 4 PDB)
    bool GetEdgeVertices(uint16_t triangle, int edge, NiPoint3* start, NiPoint3* end);
    // BSNavmesh::ComputeTriangleZForLocation  // src: modding community (Buffout 4 PDB)
    bool ComputeTriangleZForLocation(uint16_t triangle, NiPoint3& location, float& z);
    // BSNavmesh::GetEdgeType  // src: modding community (Buffout 4 PDB)
    static EDGE_EXTRA_INFO_TYPE GetEdgeType(BSFastNavmeshEdgeHandle& edge);
    // BSNavmesh::GetMatchingEdge  // src: modding community (Buffout 4 PDB)
    static bool GetMatchingEdge(BSFastNavmeshEdgeHandle& edge, BSFastNavmeshEdgeHandle& matchingEdge);

    BSNavmeshVertexArray vertices;
    BSNavmeshTriangleArray triangles;
};

// A triangle of a navmesh.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshTriHandle {
    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& other) : navmesh(other.navmesh), triangle(other.triangle) {}
    BSFastNavmeshTriHandle& operator=(const BSFastNavmeshTriHandle& other)
    {
        navmesh = other.navmesh;
        triangle = other.triangle;
        return *this;
    }

    BSNavmesh* navmesh;
    uint16_t triangle;
};

// One edge (0-2) of a navmesh triangle.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int edge;
};

// An edge and a point on it.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle {
    NiPoint3 location;
};

namespace BSNavmeshMath {
// BSNavmeshMath::LineSegmentToLine2DIntersection  // src: modding community (Buffout 4 PDB)
bool LineSegmentToLine2DIntersection(NiPoint3& segmentStart, NiPoint3& segmentEnd, NiPoint3& lineStart, NiPoint3& lineEnd, float& t);
}

// Finds the matching edge of the neighbouring triangle through the edge handles.  src: modding community (Buffout 4 PDB)
struct FindMatchingEdgeFunctorUseHandles {
    bool operator()(BSFastNavmeshEdgeHandle& edge, BSFastNavmeshEdgeHandle& matchingEdge)
    {
        return BSNavmesh::GetMatchingEdge(edge, matchingEdge);
    }
};

// Lets the ray cross every edge.  src: modding community (Buffout 4 PDB)
struct NullEdgeTraversalFunctor {
    bool operator()(BSFastNavmeshEdgeLocation&, BSFastNavmeshEdgeHandle&, EDGE_EXTRA_INFO_TYPE) { return true; }
};

// A ray along a navmesh, from a location on it to a point.  src: modding community (Buffout 4 PDB)
class BSNavmeshRaycast {
public:
    // BSNavmeshRaycast::Cast  // src: modding community (Buffout 4 PDB)
    template <class MatchEdgeFunctor, class TraversalFunctor>
    bool Cast(MatchEdgeFunctor& matchEdge, TraversalFunctor& canTraverse, BSFastNavmeshEdgeLocation& result);

    BSFastNavmeshEdgeLocation* start;
    NiPoint3* end;
};

// How far past an edge the ray steps into the next triangle, as a fraction of the way to its centre.
extern const float BSNavmeshRaycast_fEpsilonSC;

// Walks the ray from triangle to triangle until it reaches the end point, a closed edge, or the step limit; result
// gets the last edge reached (or the end point, with its height on the navmesh, when the walk succeeds).
template <class MatchEdgeFunctor, class TraversalFunctor>
bool BSNavmeshRaycast::Cast(MatchEdgeFunctor& arFindMatchingEdgeFunctor, TraversalFunctor& arTraverseFunctor, BSFastNavmeshEdgeLocation& arOutLocation)
{
    bool success = start->navmesh != NULL;
    if (success) {
        NiPoint3 rayStart = start->location;
        NiPoint3 rayEnd = *end;
        BSFastNavmeshEdgeLocation hcurrentEdge = *start;
        uint32_t steps = 0;
        do {
            hcurrentEdge.edge = hcurrentEdge.navmesh->FindExitEdge(hcurrentEdge.triangle, rayStart, rayEnd, hcurrentEdge.location);
            if (hcurrentEdge.edge == -1) {
                break;
            }
            success = ++steps < 1000;
            if (!success) {
                break;
            }
            EDGE_EXTRA_INFO_TYPE edgeType = BSNavmesh::GetEdgeType(hcurrentEdge);
            BSFastNavmeshEdgeHandle hmatchingEdge;
            if (!arFindMatchingEdgeFunctor(hcurrentEdge, hmatchingEdge)) {
                success = false;
                break;
            }
            success = arTraverseFunctor(hcurrentEdge, hmatchingEdge, edgeType);
            if (!success) {
                break;
            }
            if (edgeType != EDGE_EXTRA_INFO_NONE) {
                NiPoint3 edgeVert0;
                NiPoint3 edgeVert1;
                success = hmatchingEdge.navmesh->GetEdgeVertices(hmatchingEdge.triangle, hmatchingEdge.edge, &edgeVert0, &edgeVert1);
                if (!success) {
                    break;
                }
                float t = 0.5f;
                BSNavmeshMath::LineSegmentToLine2DIntersection(edgeVert0, edgeVert1, rayStart, rayEnd, t);
                if (t > 1.0f) {
                    t = 1.0f;
                } else if (!(t >= 0.0f)) {
                    t = 0.0f;
                }
                rayStart = edgeVert0 + (edgeVert1 - edgeVert0) * t;

                // Step slightly into the new triangle, toward its centre.
                BSNavmeshTriangle& triangle = static_cast<BSNavmeshTriangle*>(hmatchingEdge.navmesh->triangles.data)[hmatchingEdge.triangle];
                NiPoint3* vertices = static_cast<NiPoint3*>(hmatchingEdge.navmesh->vertices.data);
                NiPoint3 centre = vertices[triangle.vertices[0]];
                centre += vertices[triangle.vertices[1]];
                centre += vertices[triangle.vertices[2]];
                centre *= 0.333333f;
                rayStart += (centre - rayStart) * BSNavmeshRaycast_fEpsilonSC;

                // When the end point is behind the edge, the walk ends here.
                NiPoint3 edgeDirection = edgeVert1 - edgeVert0;
                NiPoint3 toTarget = rayEnd - rayStart;
                if (!(toTarget.y * edgeDirection.x - toTarget.x * edgeDirection.y > 0.0f)) {
                    rayEnd = rayStart;
                }
            }
            static_cast<BSFastNavmeshEdgeHandle&>(hcurrentEdge) = hmatchingEdge;
        } while (hcurrentEdge.edge != -1);

        arOutLocation = hcurrentEdge;
        if (success) {
            arOutLocation.edge = -1;
            float z = rayEnd.z;
            hcurrentEdge.navmesh->ComputeTriangleZForLocation(hcurrentEdge.triangle, rayEnd, z);
            arOutLocation.location.x = rayEnd.x;
            arOutLocation.location.y = rayEnd.y;
            arOutLocation.location.z = z;
        }
    }
    return success;
}

template bool BSNavmeshRaycast::Cast<FindMatchingEdgeFunctorUseHandles, NullEdgeTraversalFunctor>(
    FindMatchingEdgeFunctorUseHandles& matchEdge, NullEdgeTraversalFunctor& canTraverse, BSFastNavmeshEdgeLocation& result);
}   // namespace ns_BSNavmeshRaycast_Cast_NullEdgeTraversalFunctor

// @f4 0x14001c700  bscore/bstbtree.h:359
namespace ns_BSTBTreePolicy_ClearEachImpl_Setting {
extern "C" void BSTBTreePolicy_ClearNode_Setting(void*, void*, void*, bool);
extern "C" void BSTObjectArenaHeapAlloc_Deallocate(void*, void*);

struct Node { char pad[0x40]; Node* next; };
struct S { uint32_t f0; char pad4[0xc]; Node* list; };

void BSTBTreePolicy_ClearEachImpl_Setting(S* self, void* arFunctor, bool abFreeMemory)
{
    BSTBTreePolicy_ClearNode_Setting(self, (char*)self + 8, arFunctor, abFreeMemory);
    if (abFreeMemory && self->list) {
        Node* p = self->list;
        do {
            Node* old = p;
            p = p->next;
            BSTObjectArenaHeapAlloc_Deallocate(self, old);
        } while (p);
    }
    self->f0 = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearEachImpl_Setting

// @f4 0x14001c7c0  bscore/bstbtree.h:1145
namespace ns_BSTBTreePolicy_ClearNode_Setting {
extern "C" void BSFixedString_dtor(void*);
extern "C" void BSTObjectArenaHeapAlloc_Deallocate(void*, void*);

struct P {
    char pad[0x40];
    char arr[0x28];
    uint32_t count;
};
struct M {
    char pad[4];
    uint32_t f4;
    char pad2[8];
    P* list;
};

void BSTBTreePolicy_ClearNode_Setting(M* self, P** appNode, void* arFunctor, bool abFreeMemory)
{
    P* p = *appNode;
    if (p) {
        uint32_t n = p->count;
        if (n) {
            P** a = (P**)((char*)p + 0x40);
            char* q = (char*)p;
            do {
                BSTBTreePolicy_ClearNode_Setting(self, a, arFunctor, abFreeMemory);
                BSFixedString_dtor(q);
                q += 0x10;
                a++;
            } while (--n);
            BSTBTreePolicy_ClearNode_Setting(self, a, arFunctor, abFreeMemory);
        }
        if (abFreeMemory) {
            BSTObjectArenaHeapAlloc_Deallocate(self, p);
            self->f4 -= 4;
        } else {
            *(P**)((char*)p + 0x40) = self->list;
            p->count = 0;
            self->list = p;
        }
    }
    *appNode = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearNode_Setting

// @f4 0x14001c8a0  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_53988c36 {
extern "C" int BGSProcedureRange_lambda_53988c36_operator_call(void* ctx, uint32_t* item, bool* removeFlag);

struct UInt32Array : public BSTArrayHeapAllocator, public BSTArrayBase {
    uint32_t* Data() const { return static_cast<uint32_t*>(data); }

    uint32_t* RemoveFastAt(uint32_t idx) {
        uint32_t remain = size - idx - 1;
        uint32_t count = 1;
        if (remain < count) {
            count = remain;
        }
        MoveItems(data, idx, size - count, count, sizeof(uint32_t));
        if (--size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    uint32_t* RemoveOrderedAt(uint32_t idx) {
        if (size == 1) {
            if (data) {
                size = 0;
                return 0;
            }
        } else {
            MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(uint32_t));
            --size;
        }
        if (size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    void ForEachRemovable(void* ctx, bool fastRemove);
};

struct UInt32EndIter {
    uint32_t* ptr;
    UInt32EndIter(const UInt32Array* arr)
        : ptr(!arr->size ? 0 : (arr->Data() + arr->size)) {}
    ~UInt32EndIter() {}
};

// Iterates array items with a callback and erases items flagged for removal.
// src: PC_PDB_2019 0x14001c8a0
void UInt32Array::ForEachRemovable(void* aFunctor, bool abRemoveFast) {
    bool bshouldDelete = false;
    uint32_t* it;
    if (size == 0) {
        it = 0;
    } else {
        it = Data();
    }
    int result = 1;
    while (it != UInt32EndIter(this).ptr && result == 1) {
        bshouldDelete = false;
        result = BGSProcedureRange_lambda_53988c36_operator_call(aFunctor, it, &bshouldDelete);
        if (bshouldDelete) {
            uint32_t idx = static_cast<uint32_t>(it - Data());
            if (abRemoveFast) {
                it = RemoveFastAt(idx);
            } else {
                it = RemoveOrderedAt(idx);
            }
        } else {
            ++it;
        }
    }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_53988c36

// @f4 0x14001ca10  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_RangeFollowerInfo {
struct ScatterTableEntry
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry* next;
};

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* apTable, uint32_t auiHashValue, const uint32_t* arKey)
{
    bool removed = false;
    if (apTable) {
        ScatterTableEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry* previous = 0;
            do {
                if (entry->key == *arKey) {
                    removed = true;
                    ScatterTableEntry* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_RangeFollowerInfo

// @f4 0x14001cb30  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_BGSProcedureRangeExecState {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& pt) : x(pt.x), y(pt.y), z(pt.z) {}
};

struct BSNavmeshWaypoint {
    NiPoint3 position;
    unsigned short triangleIndex;
    unsigned flags;
};

class BGSProcedureRangeExecState {
public:
    struct WaypointRecord {
        float score, evaluationTime;
        BSNavmeshWaypoint waypoint;
    };
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<> template<>
// src: PC_PDB_2019 0x14001cb30
void BSTArray<BGSProcedureRangeExecState::WaypointRecord, BSTArrayHeapAllocator>::ConstructItems<const BGSProcedureRangeExecState::WaypointRecord&>(
    unsigned aiStartIndex, unsigned aiCount, const BGSProcedureRangeExecState::WaypointRecord& aP0)
{
    BGSProcedureRangeExecState::WaypointRecord* next = static_cast<BGSProcedureRangeExecState::WaypointRecord*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) BGSProcedureRangeExecState::WaypointRecord(aP0);
}
}   // namespace ns_BSTArray_ConstructItems_BGSProcedureRangeExecState

// @f4 0x14001ccf0  bscore/BSTArray.inl:1352
// A 0x48-byte element with an out-of-line copy constructor.
struct BSPathingNode {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t Location_pNavMesh;
    uint64_t Location_pNavMeshes;
    uint64_t Location_spCell;
    uint64_t unk28;
    uint64_t spActionAtNode;
    uint64_t unk38;
    uint64_t unk40;
};

void BSPathingNode_ctor_2(BSPathingNode* element, const BSPathingNode* source);

struct ElementArray {
    BSPathingNode* data;
};

// Copy-constructs count elements from source starting at index.
void BSTArray_ConstructItems_BGSProcedureRange(ElementArray* array, uint32_t index, uint32_t count, const BSPathingNode* source) {
    BSPathingNode* element = &array->data[index];
    for (uint32_t i = 0; i < count; ++i) {
        BSPathingNode* slot = &element[i];
        if (slot) {
            BSPathingNode_ctor_2(slot, source);
        }
    }
}

// @f4 0x14001cef0  bscore/bstarrayalg.h:197
namespace ns_Find_MovementMessageUpdateRequestImmediate_ArrayEqualFunctor {
struct BSTEventSinkMovementMessageUpdateRequestImmediate;  // BSTEventSink<MovementMessageUpdateRequestImmediate>

// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTArrayHeapAllocator>
struct BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTEventSink<MovementMessageUpdateRequestImmediate>*>: tells whether two items are the same.
struct BSTEventSinkMovementMessageUpdateRequestImmediateEqualFunctor {
    bool operator()(const BSTEventSinkMovementMessageUpdateRequestImmediate* a, const BSTEventSinkMovementMessageUpdateRequestImmediate* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_MovementMessageUpdateRequestImmediate_ArrayEqualFunctor(BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray& arArray, BSTEventSinkMovementMessageUpdateRequestImmediate*& arValue, uint32_t aiStartIndex, BSTEventSinkMovementMessageUpdateRequestImmediateEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkMovementMessageUpdateRequestImmediate**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_MovementMessageUpdateRequestImmediate_ArrayEqualFunctor

// @f4 0x14001cf40  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_MovementMessageUpdateRequestImmediate {
struct BSTEventSinkMovementMessageUpdateRequestImmediate;  // BSTEventSink<MovementMessageUpdateRequestImmediate>

// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTArrayHeapAllocator>
struct BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_MovementMessageUpdateRequestImmediate(BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray& arArray, BSTEventSinkMovementMessageUpdateRequestImmediate*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkMovementMessageUpdateRequestImmediate**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_MovementMessageUpdateRequestImmediate

// @f4 0x14001cf90  bscore/bstarrayalg.h:197
namespace ns_Find_BGSProcedureRangeExecState {
extern const float real_3c23d70a;  // squared position tolerance

struct NiPoint3 {
    float x, y, z;
    float DistanceSquared(const NiPoint3& other) const {
        const float dx = x - other.x;
        const float dy = y - other.y;
        const float dz = z - other.z;
        return dx * dx + dy * dy + dz * dz;
    }
};

struct BSNavmeshWaypoint {
    NiPoint3 Position;
    unsigned short usTriangleIndex;
    unsigned int uiFlags;
};

struct WaypointRecord {
    float score, weight;
    BSNavmeshWaypoint Waypoint;
};

struct LocationEqual {
    bool operator()(const BSNavmeshWaypoint& lhs, const BSNavmeshWaypoint& rhs) const {
        if (lhs.usTriangleIndex == rhs.usTriangleIndex) {
            if (!(lhs.Position.DistanceSquared(rhs.Position) >= real_3c23d70a))
                return true;
        }
        return false;
    }
};

struct LocationArray : BSTArrayHeapAllocator, BSTArrayBase {};

int Find_BGSProcedureRangeExecState(const LocationArray* arArray, const WaypointRecord& arValue,
                  unsigned aiStartIndex, const LocationEqual& arFunctor) {
    int result = -1;
    for (unsigned i = aiStartIndex; i < arArray->size && result == -1; ++i) {
        const WaypointRecord& entry = static_cast<const WaypointRecord*>(arArray->data)[i];
        if (arFunctor(entry.Waypoint, arValue.Waypoint))
            result = i;
    }
    return result;
}
}   // namespace ns_Find_BGSProcedureRangeExecState

// @f4 0x14001d1d0  bscore/bstarrayalg.h:197
namespace ns_Find_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_ArrayEqualFunctor_BSTArray {
// BSTArray<uint32_t> (public modding-community layout): heap allocator, then the element count.
struct IdArray
{
    struct Allocator
    {
        uint32_t* data;
        uint32_t capacity;
    };

    Allocator allocator;
    uint32_t size;
};

// Index of the first element equal to value at or after start, or -1.
int Find_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_ArrayEqualFunctor_BSTArray(const IdArray* arArray, const uint32_t* arValue, uint32_t aiStartIndex)
{
    int index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->size && index == -1; ++i)
    {
        if (arArray->allocator.data[i] == *arValue)
            index = i;
    }
    return index;
}
}   // namespace ns_Find_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_ArrayEqualFunctor_BSTArray

// @f4 0x14001d260  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange(TableHeader* table, TableEntry* apTable, uint32_t auiHashValue, const uint32_t* aKey, void** aValue)
{
	TableEntry* found = NULL;
	if (apTable)
	{
		TableEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *aKey)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*aValue = found->value;
	return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange

// @f4 0x14001d2d0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange_2 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange_2(TableHeader* table, TableEntry* apTable, uint32_t auiHashValue, const uint32_t* aKey, void** aValue)
{
	TableEntry* found = NULL;
	if (apTable)
	{
		TableEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *aKey)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*aValue = found->value;
	return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange_2

// @f4 0x14001d340  shared/ai/BGSProcedure.h:192
namespace ns_BGSProcedureBase_GetParam_BGSPackageDataInt_int {
struct Result {
    char pad[0x10];
    uint32_t val;
};
extern Result* BGSProcedureBase_ParameterArray_GetParam_2(void*, uint32_t, void*, uint32_t);

    struct BGSProcedureBase { char pad[8]; char a;
    uint32_t GetParam(void** pp, uint32_t auiParamIndex, uint32_t def);
};
struct Obj { char pad[0x10]; char b; };

uint32_t BGSProcedureBase::GetParam(void** arContext, uint32_t auiParamIndex, uint32_t aDefault)
{
    Obj* obj = (Obj*)*arContext;
    void* x = *(void**)((char*)obj + 0x10);
    Result* r = BGSProcedureBase_ParameterArray_GetParam_2((char*)this + 8, auiParamIndex, x, aDefault);
    if (r)
        return r->val;
    return aDefault;
}
}   // namespace ns_BGSProcedureBase_GetParam_BGSPackageDataInt_int

// @f4 0x14001d870  bscore/bstbtree.h:507
namespace ns_BSTBTreePolicy_InsertEntryAtRoot_Setting {
struct Chunk {
    char pad[0x40];
    Chunk* next;
    char pad2[0x20];
    uint32_t zero;
};
struct S {
    uint32_t a;
    uint32_t count;
    Chunk* cur;
    Chunk* free;
};
extern Chunk* BSTObjectArenaHeapAlloc_Allocate(void*, uint32_t);
extern void BSTBTreePolicy_InsertEntry_BSFixedString_Setting_SettingCollectionMap_Entry_BSTObjectArenaHeapAlloc_128_0_NoOpFunctor(S*, Chunk**, void*, void*, void*, bool);

void BSTBTreePolicy_InsertEntryAtRoot_Setting(S* self, void* arKey, void* arValue, void* arPreviousValue, bool abRequireUnique)
{
    if (self->cur == nullptr) {
        Chunk* chunk;
        if (self->free) {
            chunk = self->free;
            self->free = chunk->next;
        } else {
            chunk = BSTObjectArenaHeapAlloc_Allocate(self, 0x80);
            self->count += 4;
        }
        chunk->zero = 0;
        self->cur = chunk;
        chunk->next = nullptr;
    }
    BSTBTreePolicy_InsertEntry_BSFixedString_Setting_SettingCollectionMap_Entry_BSTObjectArenaHeapAlloc_128_0_NoOpFunctor(self, &self->cur, arKey, arValue, arPreviousValue, abRequireUnique);
}
}   // namespace ns_BSTBTreePolicy_InsertEntryAtRoot_Setting

// @f4 0x14001d910  bscore/bstarrayalg.h:305
namespace ns_IsInArray_MovementMessageUpdateRequestImmediate_ArrayEqualFunctor {
struct BSTEventSinkMovementMessageUpdateRequestImmediate;  // BSTEventSink<MovementMessageUpdateRequestImmediate>

// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTArrayHeapAllocator>
struct BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTEventSink<MovementMessageUpdateRequestImmediate>*>: tells whether two items are the same.
struct BSTEventSinkMovementMessageUpdateRequestImmediateEqualFunctor {
    bool operator()(const BSTEventSinkMovementMessageUpdateRequestImmediate* a, const BSTEventSinkMovementMessageUpdateRequestImmediate* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_MovementMessageUpdateRequestImmediate_ArrayEqualFunctor(BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray& arArray, BSTEventSinkMovementMessageUpdateRequestImmediate*& arValue, BSTEventSinkMovementMessageUpdateRequestImmediateEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkMovementMessageUpdateRequestImmediate**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_MovementMessageUpdateRequestImmediate_ArrayEqualFunctor

// @f4 0x14001d970  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_MovementMessageUpdateRequestImmediate {
struct BSTEventSinkMovementMessageUpdateRequestImmediate;  // BSTEventSink<MovementMessageUpdateRequestImmediate>

// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTArrayHeapAllocator>
struct BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_MovementMessageUpdateRequestImmediate(BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray& arArray, BSTEventSinkMovementMessageUpdateRequestImmediate*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkMovementMessageUpdateRequestImmediate**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_MovementMessageUpdateRequestImmediate

// @f4 0x14001d9d0  bscore/bstarrayalg.h:305
struct SearchArray
{
    uint32_t* entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

struct SearchValue
{
    uint32_t value;
};

bool IsInArray_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_ArrayEqualFunctor(SearchArray* array, SearchValue* target)
{
    uint32_t count = array->count;
    int found = -1;
    for (uint32_t i = 0; i < count && found == -1; ++i)
    {
        if (array->entries[i] == target->value)
            found = (int)i;
    }
    return found != -1;
}

// @f4 0x14001da30  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSPointerHandle_Actor_BSUntypedPointerHandle_BGSProcedureRange {
struct Arr {
    int* data;
    char pad[8];
    uint32_t size;
};

bool IsInArray_BGSProcedureRange(Arr* arArray, int* arValue)
{
    int n = (int)arArray->size;
    int found = -1;
    uint32_t i = 0;
    uint64_t idx = 0;
    if (n == 0)
        goto done;
    do {
        if (found != -1)
            break;
        if (arArray->data[idx] == *arValue)
            found = (int)i;
        ++i;
        ++idx;
    } while (i < (uint32_t)n);
done:
    return found != -1;
}
}   // namespace ns_IsInArray_BSPointerHandle_Actor_BSUntypedPointerHandle_BGSProcedureRange

// @f4 0x14001da90  bscore/bstbtree.h:1018
namespace ns_BSTBTreePolicy_IterateNode_lambda_8070c6ed {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class SettingRef;

class SettingTester
{
public:
    virtual void vf00();
    virtual void Add();
    virtual void Remove();
    virtual void WriteSetting();
    virtual bool Test(SettingRef* apSetting);
};

struct SettingEntry
{
    uint64_t key;
    SettingRef* value;
};

struct SettingLambda
{
    bool* pResult;
    SettingTester* pTester;
};

struct SettingNode
{
    SettingEntry entries[4];
    SettingNode* children[5];
    uint32_t count;
};

// src: PC_PDB_2019 0x14001da90
BSContainer::ForEachResult BSTBTreePolicy_IterateNode_lambda_8070c6ed(const SettingNode* apNode, const SettingLambda& arFunctor)
{
    uint32_t count = apNode->count;
    if (count != 0)
    {
        SettingNode* const* child = apNode->children;
        const SettingEntry* entry = apNode->entries;
        do
        {
            if (*child)
            {
                BSContainer::ForEachResult result = BSTBTreePolicy_IterateNode_lambda_8070c6ed(*child, arFunctor);
                if (result != BSContainer::kContinue)
                    return result;
            }
            if (entry->value)
                *arFunctor.pResult &= arFunctor.pTester->Test(entry->value);
            ++entry;
            ++child;
        } while (--count);
        return *child ? BSTBTreePolicy_IterateNode_lambda_8070c6ed(*child, arFunctor) : BSContainer::kContinue;
    }
    return BSContainer::kContinue;
}
}   // namespace ns_BSTBTreePolicy_IterateNode_lambda_8070c6ed

// @f4 0x14001db40  bscore/bstbtree.h:1018
namespace ns_BSTBTreePolicy_IterateNode_lambda_b4f61d57 {
// Decides whether a key passes.
class KeyChecker {
public:
    virtual void Unknown0();
    virtual void Add();
    virtual void Remove();
    virtual bool Check(void* key);
};

// Visits keys and keeps whether all of them passed the checker.
struct AllKeysPass {
    uint32_t operator()(void* key) const
    {
        *result &= checker->Check(key);
        return 1;
    }

    bool* result;
    KeyChecker* checker;
};

// A key with its value.
struct TreeEntry {
    void* key;
    void* value;
};

// A node of a search tree: up to three entries with a child before, between and after them.
struct TreeNode {
    uint32_t BSTBTreePolicy_IterateNode_lambda_b4f61d57(AllKeysPass& visitor);

    uint64_t pChange;
    TreeEntry entries[3];
    uint64_t unk38;
    TreeNode* children[4];
    uint64_t unk60;
    uint32_t count;
};

// Visits every key of the subtree in order.  Returns 1 when the walk ran to the end, else the value that stopped it.
uint32_t TreeNode::BSTBTreePolicy_IterateNode_lambda_b4f61d57(AllKeysPass& arFunctor)
{
    uint32_t remaining = count;
    if (remaining != 0) {
        TreeNode** child = children;
        TreeEntry* entry = entries;
        do {
            if (*child) {
                uint32_t result = (*child)->BSTBTreePolicy_IterateNode_lambda_b4f61d57(arFunctor);
                if (result != 1) {
                    return result;
                }
            }
            if (entry->key) {
                arFunctor(entry->key);
            }
            ++entry;
            ++child;
        } while (--remaining != 0);
        return *child ? (*child)->BSTBTreePolicy_IterateNode_lambda_b4f61d57(arFunctor) : 1;
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTBTreePolicy_IterateNode_lambda_b4f61d57

// @f4 0x14001dbf0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(void*, void*);
extern void MemoryManager_Deallocate(void*, void*, int);

struct Elem {
    char pad[8];
    void* obj;
    void* ptr;
};
struct Self {
    uint32_t a;
    uint32_t count;
    uint32_t f8;
    uint32_t fc;
    char pad[0x10];
    Elem* list;
};

static void log_release(void* p)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, 0);
}

void BSTScatterTableBase_KillTable_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange(Self* self, void* aFunctor, bool abFreeMemory)
{
    Elem* e = self->list;
    if (e) {
        uint32_t n = self->count;
        if (n) {
            do {
                --n;
                if (e->ptr) {
                    log_release(e->obj);
                    e->ptr = nullptr;
                }
                ++e;
            } while (n);
        }
        if (abFreeMemory) {
            log_release(self->list);
            self->count = 0;
            self->list = nullptr;
        }
    } else {
        self->count = 0;
    }
    uint32_t v = self->count;
    self->f8 = v;
    self->fc = v;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange

// @f4 0x14001de00  game/savegame/buffers/BGSLoadGameBuffer.h:123
namespace ns_BGSLoadGameBuffer_LoadFormID_Actor {
extern bool BGSLoadGameBuffer_LoadFormID(void*, uint32_t*);
extern void* TESForm_GetFormByNumericID(uint32_t);
extern char Actor_RTTI_Type_Descriptor;
extern char TESForm_RTTI_Type_Descriptor;

bool BGSLoadGameBuffer_LoadFormID_Actor(void* self, void** out)
{
    uint32_t x = 0;
    bool ok = BGSLoadGameBuffer_LoadFormID(self, &x);
    void* p = TESForm_GetFormByNumericID(x);
    void* casted = __RTDynamicCast(p, 0, &TESForm_RTTI_Type_Descriptor, &Actor_RTTI_Type_Descriptor, 0);
    *out = casted;
    return ok;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_Actor

// @f4 0x14001de60  game/savegame/buffers/BGSLoadGameBuffer.h:136
namespace ns_BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5 {
extern bool BGSLoadGameBuffer_LoadFormID(void*, uint32_t*);
extern void* TESForm_GetFormByNumericID(uint32_t);
extern void BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(uint32_t*, void*);
extern char Actor_RTTI_Type_Descriptor;
extern char TESForm_RTTI_Type_Descriptor;
extern uint32_t BSUntypedPointerHandle_21_5_hNull;

struct A {
    char pad[0x28];
    uint32_t flags;
};

bool BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(void* self, uint32_t* out)
{
    uint32_t x = 0;
    bool ok = BGSLoadGameBuffer_LoadFormID(self, &x);
    void* p = TESForm_GetFormByNumericID(x);
    A* actor = (A*)__RTDynamicCast(p, 0, &TESForm_RTTI_Type_Descriptor, &Actor_RTTI_Type_Descriptor, 0);
    uint32_t result;
    if (actor && (actor->flags & 0x3ff) == 0) {
        result = BSUntypedPointerHandle_21_5_hNull;
    } else {
        uint32_t tmp;
        BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(&tmp, actor);
        result = tmp;
    }
    *out = result;
    return ok;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5

// @f4 0x14001df00  bscore/bstarrayalg.inl:99
namespace ns_QuickSort_lambda_544a6126 {
struct SortEntry;
struct SortOrder;

struct EntryArray
{
    SortEntry* entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t size;

    void QuickSort_lambda_544a6126(const SortOrder& order);
};

uint32_t ArrayPartitionRecursive_lambda_544a6126(EntryArray* array, const SortOrder& order, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_lambda_544a6126(EntryArray* array, const SortOrder& order, uint32_t first, uint32_t last);

void EntryArray::QuickSort_lambda_544a6126(const SortOrder& arFunctor)
{
    if (size <= 1)
        return;

    const uint32_t last = size - 1;
    if (last == 0)
        return;

    const uint32_t pivot = ArrayPartitionRecursive_lambda_544a6126(this, arFunctor, 0, last);
    if (pivot != 0)
        ArrayQuickSortRecursive_lambda_544a6126(this, arFunctor, 0, pivot - 1);
    if (pivot < size - 1)
        ArrayQuickSortRecursive_lambda_544a6126(this, arFunctor, pivot + 1, last);
}
}   // namespace ns_QuickSort_lambda_544a6126

// @f4 0x14001dfa0  bspathfinding/bspathingstream.h:122
void BSPathingLocation_Read(void* object, void* source);

bool BSPathingStreamRead_Read_BSPathingLocation(void* first, void* second)
{
    BSPathingLocation_Read(second, first);
    return true;
}

// @f4 0x14001dfc0  bscore/bstbtree.h:666
namespace ns_BSTBTreePolicy_RemoveEntry_BSFixedString_Setting_SettingCollectionMap_BSTObjectArenaHeapAlloc {
extern "C" bool BSTBTreePolicy_RemoveEntry_Setting(void* self, void* node, uint32_t* changed,
                             void* key, void* context);

// src: target disassembly
bool RemoveEntry(void* self, void** arpNode, void* arKey, void* arFunctor)
{
    void* node = *arpNode;
    uint32_t changed = 0;
    bool removed = BSTBTreePolicy_RemoveEntry_Setting(self, node, &changed, arKey, arFunctor);

    if (changed != 0) {
        uint8_t* nodeBytes = static_cast<uint8_t*>(node);
        uint32_t& count = *reinterpret_cast<uint32_t*>(nodeBytes + 0x68);
        if (count == 0) {
            void*& next = *reinterpret_cast<void**>(nodeBytes + 0x40);
            if (next) {
                *arpNode = next;
                void*& freeHead =
                    *reinterpret_cast<void**>(static_cast<uint8_t*>(self) + 0x10);
                next = freeHead;
                count = 0;
                freeHead = node;
            }
        }
    }

    *static_cast<uint32_t*>(self) -= removed;
    return removed;
}
}   // namespace ns_BSTBTreePolicy_RemoveEntry_BSFixedString_Setting_SettingCollectionMap_BSTObjectArenaHeapAlloc

// @f4 0x14001e040  bscore/bstbtree.h:695
namespace ns_BSTBTreePolicy_RemoveEntry_Setting_SettingCollectionMap_BSTObjectArenaHeapAlloc_uint {
struct NameTree;


struct NameRecord
{
    BSFixedString name;
    void* value;
};

struct NameNode
{
    NameRecord records[4];
    NameNode* children[5];
    uint32_t count;
};

const char* BSFixedString_QString(const BSFixedString* name);
void BSFixedString_dtor(BSFixedString* name);
void BSTBTreePolicy_ShiftLeft_Setting(NameNode* node, uint32_t index, uint32_t newCount);
void BSTBTreePolicy_RemoveEntryFromNonLeaf_Setting(NameTree* tree, NameNode* node, NameNode* child, uint32_t* needsRebalance, uint32_t index);
void BSTBTreePolicy_HandleUnderflow_Setting(NameTree* tree, NameNode* node, NameNode* child, uint32_t* needsRebalance, uint32_t index);

bool BSTBTreePolicy_RemoveEntry_Setting(NameTree* tree, NameNode* apNode, uint32_t* aruiHeightModified,
                  const BSFixedString* arKey, void* arFunctor)
{
    uint32_t count = apNode->count;
    uint32_t lower = 0;
    uint32_t upper = count;
    // Find the first record whose interned text address is at or above the target.
    while (lower < upper)
    {
        uint32_t midpoint = (upper + lower) / 2;
        const char* target = BSFixedString_QString(arKey);
        if (target <= BSFixedString_QString(&apNode->records[midpoint].name))
            upper = midpoint;
        else
            lower = midpoint + 1;
    }

    NameNode* child = apNode->children[upper];
    if (upper < count && apNode->records[upper].name.pData == arKey->pData)
    {
        BSFixedString_dtor(&apNode->records[upper].name);
        if (!child)
        {
            --count;
            BSTBTreePolicy_ShiftLeft_Setting(apNode, upper, count);
            apNode->count = count;
            *aruiHeightModified = count < 2;
        }
        else
        {
            BSTBTreePolicy_RemoveEntryFromNonLeaf_Setting(tree, apNode, child, aruiHeightModified, upper);
            if (*aruiHeightModified)
                BSTBTreePolicy_HandleUnderflow_Setting(tree, apNode, child, aruiHeightModified, upper);
        }
        return true;
    }

    if (child)
    {
        bool removed = BSTBTreePolicy_RemoveEntry_Setting(tree, child, aruiHeightModified, arKey, arFunctor);
        if (*aruiHeightModified)
            BSTBTreePolicy_HandleUnderflow_Setting(tree, apNode, child, aruiHeightModified, upper);
        return removed;
    }
    return false;
}
}   // namespace ns_BSTBTreePolicy_RemoveEntry_Setting_SettingCollectionMap_BSTObjectArenaHeapAlloc_uint

// @f4 0x14001e1d0  game/savegame/buffers/BGSSaveGameBuffer.h:139
namespace ns_BGSSaveGameBuffer_SaveFormID_Actor_BSUntypedPointerHandle_21_5 {
// addr: 0x140c5e2b0
// src: reasoned (BGSSaveGameBuffer::SaveFormID for a Hazard handle; BSHandleRefObject refcount)

struct NiRefObject {
    virtual void V00() throw();
    virtual void DeleteThis() throw();
    long m_uiRefCount;                          // 0x08
};

struct LocalHazard {
    char pad00[0x20];
    NiRefObject handleRefObject; // 0x20
};

struct LocalBGSSaveGameBuffer;

__declspec(noalias) bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(uint32_t* handle, LocalHazard** smartPointer) throw();
void BGSSaveGameBuffer_SaveFormID_TESForm(LocalBGSSaveGameBuffer* buffer, const LocalHazard* form, uint32_t flags) throw();

void BGSSaveGameBuffer_SaveFormID_Actor_BSUntypedPointerHandle_21_5(LocalBGSSaveGameBuffer* buffer, uint32_t* ahHandle, uint32_t aiUnusuedMetaDataArg)
{
    LocalHazard* spForm = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(ahHandle, &spForm);
    BGSSaveGameBuffer_SaveFormID_TESForm(buffer, spForm, aiUnusuedMetaDataArg);
    if (spForm)
    {
        NiRefObject* ref = &spForm->handleRefObject;
        if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0)
            ref->DeleteThis();
    }
}
}   // namespace ns_BGSSaveGameBuffer_SaveFormID_Actor_BSUntypedPointerHandle_21_5

// @f4 0x14001e240  game/savegame/buffers/BGSSaveGameBuffer.h:147
namespace ns_BGSSaveGameBuffer_SaveSimpleData_int {
// A growable byte buffer: makes room for one more 32-bit word and stores it.
// src: reasoned name (byte buffer writer)

struct BGSSaveGameBuffer {
    void* vtable;        // 0x00
    char* Buffer;          // 0x08
    uint32_t iBufferSize;       // 0x10
    uint32_t iBufferPosition;   // 0x14
    void SaveSimpleData(uint32_t value);
};

void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer* buffer, uint32_t newSize);

void BGSSaveGameBuffer::SaveSimpleData(uint32_t aData)
{
    uint32_t newPosition = iBufferPosition + 4;
    if (newPosition > iBufferSize)
        BGSSaveGameBuffer_ExpandBuffer(this, newPosition);
    *reinterpret_cast<uint32_t*>(Buffer + iBufferPosition) = aData;
    iBufferPosition = newPosition;
}
}   // namespace ns_BGSSaveGameBuffer_SaveSimpleData_int

// @f4 0x14001e290  bscore/bstbtree.h:966
namespace ns_BSTBTreePolicy_Search_Setting {
// A key that compares by the value BSFixedString_QString reads from it.
struct BSFixedString
{
	unsigned long long m_handle;

	unsigned long long BSFixedString_QString() const;
};

struct MapEntry
{
	BSFixedString m_key;
	void* m_value;
};

// B-tree node: up to four sorted entries, five children, the entry count.
struct MapNode
{
	MapEntry m_entries[4];
	MapNode* m_children[5];
	unsigned int m_count;

	bool BSTBTreePolicy_Search_Setting(const BSFixedString& a_key, void**& a_result);
};

bool MapNode::BSTBTreePolicy_Search_Setting(const BSFixedString& arKey, void**& arFunctor)
{
	MapNode* node = this;
	do
	{
		unsigned int count = node->m_count;
		unsigned int low = 0;
		unsigned int high = count;
		while (low < high)
		{
			unsigned int mid = (high + low) >> 1;
			unsigned long long key = arKey.BSFixedString_QString();
			if (key <= node->m_entries[mid].m_key.BSFixedString_QString())
				high = mid;
			else
				low = mid + 1;
		}
		if (high < count && node->m_entries[high].m_key.m_handle == arKey.m_handle)
		{
			*arFunctor = node->m_entries[high].m_value;
			return true;
		}
		node = node->m_children[high];
	} while (node);
	return false;
}
}   // namespace ns_BSTBTreePolicy_Search_Setting

// @f4 0x14001e370  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange {
struct ScatterEntry {
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;

    ScatterEntry(const uint32_t& newKey, const uint64_t& newValue, ScatterEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_RangeFollowerInfo(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    // src: reasoned name (insert key-value entry into scatter table without growing)
    bool InsertEntry(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const uint64_t* value);
};

bool ScatterTable::InsertEntry(ScatterEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const uint64_t* aValue) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_RangeFollowerInfo(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange

// @f4 0x14001e4e0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange_2 {
struct ScatterEntry {
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;

    ScatterEntry(const uint32_t& newKey, const uint64_t& newValue, ScatterEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_RangeLeaderInfo(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    // src: reasoned name (insert key-value entry into scatter table without growing)
    bool InsertEntry(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const uint64_t* value);
};

bool ScatterTable::InsertEntry(ScatterEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const uint64_t* aValue) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_RangeLeaderInfo(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange_2

// @f4 0x14001e650  bscore/bstbtree.h:251
namespace ns_BSTBTreePolicy_SetAtImpl_BSFixedString_Setting_SettingCollectionMap_Entry_BSTObjectArenaHeapAlloc_128_0_NoOpFunctor {
extern "C" void BSTBTreePolicy_InsertEntryAtRoot_Setting(void*, void*, void*, void*, bool);

void BSTBTreePolicy_SetAtImpl_BSFixedString_Setting_SettingCollectionMap_Entry_BSTObjectArenaHeapAlloc_128_0_NoOpFunctor(void* a, void* arKey, void* arValue, void* arPreviousValue)
{
    BSTBTreePolicy_InsertEntryAtRoot_Setting(a, arKey, arValue, arPreviousValue, false);
}
}   // namespace ns_BSTBTreePolicy_SetAtImpl_BSFixedString_Setting_SettingCollectionMap_Entry_BSTObjectArenaHeapAlloc_128_0_NoOpFunctor

// @f4 0x14001e670  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_RangeFollowerInfo(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange(Object* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange(object, object->field_20, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_RangeFollowerInfo(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange

// @f4 0x14001e700  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange_2 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange_2(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_RangeLeaderInfo(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange_2(Object* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange_2(object, object->field_20, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_RangeLeaderInfo(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange_2

// @f4 0x14001e7b0  bspathfinding/bspathingstream.h:215
namespace ns_BSPathingStreamWrite_Write_BSPathingLocation {
extern "C" void BSPathingLocation_Write(void*, void*);

bool BSPathingStreamWrite_Write_BSPathingLocation(void* a, void* arVal)
{
    BSPathingLocation_Write(arVal, a);
    return true;
}
}   // namespace ns_BSPathingStreamWrite_Write_BSPathingLocation

// @f4 0x14001e880  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_BGSProcedureRange {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureRange, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
extern const void* const AutoRegisterFactory_vftable_BGSProcedureRange;
// vtable of AutoRegisterCreator<BGSProcedureRange, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
extern const void* const AutoRegisterCreator_vftable_BGSProcedureRange;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_IProcedure();
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureRange, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the IProcedure
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureRange(const void** creator, const BSFixedString& arIdentifier)
{
    *creator = &AutoRegisterFactory_vftable_BGSProcedureRange;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(static_cast<char*>(BSTSingletonImplicit_QInstance_IProcedure()) + 8, arIdentifier, &self);
    *creator = &AutoRegisterCreator_vftable_BGSProcedureRange;
    return creator;
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSProcedureRange

// @f4 0x14001e8d0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_BGSProcedureRange {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureRange, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
extern const void* const AutoRegisterFactory_vftable_BGSProcedureRange;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_IProcedure();
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<BGSProcedureRange, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
// (constructor): registers the creator under its key with the IProcedure factory manager.
const void** AutoRegisterFactory_BGSProcedureRange(const void** creator, const BSFixedString& aIdentifier)
{
    *creator = &AutoRegisterFactory_vftable_BGSProcedureRange;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(static_cast<char*>(BSTSingletonImplicit_QInstance_IProcedure()) + 8, aIdentifier, &self);
    return creator;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSProcedureRange

// @f4 0x14001e990  bscore/bsautolock.h:99
namespace ns_BSAutoLock_BSReadWriteLock_BSAutoLockReadLockPolicy_ctor_BGSProcedureRange {
extern "C" void BSReadWriteLock_LockForRead(void*);

struct S990 {
    void* ptr;
};

S990* BSAutoLock_BSReadWriteLock_BSAutoLockReadLockPolicy_ctor(S990* self, void* arLock)
{
    self->ptr = arLock;
    BSReadWriteLock_LockForRead(arLock);
    return self;
}
}   // namespace ns_BSAutoLock_BSReadWriteLock_BSAutoLockReadLockPolicy_ctor_BGSProcedureRange

// @f4 0x14001e9b0  bscore/bsautolock.h:99
namespace ns_BSAutoLock_BSSpinLock_BSAutoLockDefaultPolicy_ctor_BGSProcedureRange {
extern "C" void BSSpinLock_Lock(void*, int);

struct S9b0 {
    void* ptr;
};

S9b0* BSAutoLock_BSSpinLock_BSAutoLockDefaultPolicy_ctor_BGSProcedureRange(S9b0* self, void* arLock)
{
    self->ptr = arLock;
    BSSpinLock_Lock(arLock, 0);
    return self;
}
}   // namespace ns_BSAutoLock_BSSpinLock_BSAutoLockDefaultPolicy_ctor_BGSProcedureRange

// @f4 0x14001ea30  bsmain/bspointerhandlesmartpointer.h:69
namespace ns_BSPointerHandleSmartPointer_ctor_Actor_BGSProcedureRange {
extern "C" void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(void*, void*);

struct Sea30 {
    void* ptr;
};

Sea30* BSPointerHandleSmartPointer_ctor_Actor_BGSProcedureRange(Sea30* self, void* ahHandle)
{
    self->ptr = nullptr;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(ahHandle, self);
    return self;
}
}   // namespace ns_BSPointerHandleSmartPointer_ctor_Actor_BGSProcedureRange

// @f4 0x14001ea60  bsmain/bspointerhandlesmartpointer.h:79
namespace ns_BSPointerHandleSmartPointer_ctor_Actor_BGSProcedureRange_2 {
extern "C" void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(void*, void*);

struct Sea60 {
    void* ptr;
};

Sea60* BSPointerHandleSmartPointer_ctor_Actor_BGSProcedureRange_2(Sea60* self, void* ahHandle)
{
    self->ptr = nullptr;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(ahHandle, self);
    return self;
}
}   // namespace ns_BSPointerHandleSmartPointer_ctor_Actor_BGSProcedureRange_2

// @f4 0x14001eac0  bscore/BSTArray.inl:56
namespace ns_BSTArray_ctor_BGSProcedureRangeExecState_WaypointRecord_uint {


extern "C" void BSTArrayHeapAllocator_ctor(void*);
extern "C" void BSTArrayBase_ctor(void*);
extern "C" void BSTArrayBase_InitialReserve(void*, void*, uint32_t, uint32_t);

struct OuterEac0 {
    char pad[0x10];
    char array[0x30];
};

OuterEac0* BSTArray_ctor_BGSProcedureRangeExecState_WaypointRecord_uint(OuterEac0* self, uint32_t aiReserveSize)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(self->array);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor((BSTArrayHeapAllocator*)self);
    BSTArrayBase_InitialReserve(self->array, &functor, aiReserveSize, 0x1c);
    return self;
}
}   // namespace ns_BSTArray_ctor_BGSProcedureRangeExecState_WaypointRecord_uint

// @f4 0x14001eb20  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BGSProcedureRangeExecState {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BGSProcedureRangeExecState(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BGSProcedureRangeExecState

// @f4 0x14001eb40  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BGSProcedureRange {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BGSProcedureRange(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BGSProcedureRange

// @f4 0x14001ec00  bscore/bstbtree.h:1214
namespace ns_BSTBTree_ctor_Setting {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

struct StorageBlock
{
    uint8_t records[0x40];
    void* activeRecord;
    uint8_t entryData[0x20];
    uint32_t activeCount;
    uint8_t trailingData[0x14];
};

struct RecordStorage;
StorageBlock* BSTObjectArenaHeapAlloc_Allocate(RecordStorage* storage, uint32_t bytes);

struct RecordStorage
{
    uint32_t size;
    uint32_t capacity;
    StorageBlock* block;
    uint64_t readPosition;

    void Initialize()
    {
        capacity = 4;
        size = 0;
        block = 0;
        readPosition = 0;

        StorageBlock* buffer = BSTObjectArenaHeapAlloc_Allocate(this, sizeof(StorageBlock));
        buffer->activeCount = 0;
        buffer->activeRecord = 0;
        block = buffer;
    }
};

struct RecordQueue
{
    void* dispatch;
    RecordStorage storage;

    RecordQueue* BSTBTree_ctor_Setting();
};

// BSTBTree<BSFixedString,Setting * __ptr64,SettingCollectionMap<Setting>::Entry,BSTObjectArenaHeapAlloc,128,0>::BSTBTree<BSFixedString,Setting * __ptr64,SettingCo in the 2019 PC symbols; placeholder name kept (template: BSTBTree<BSFixedString,Setting * __ptr64,SettingCollectionMap<Setting>::Entry,BSTObjectArenaHeapAlloc,128,0>::)
RecordQueue* RecordQueue::BSTBTree_ctor_Setting()
{
    storage.Initialize();
    return this;
}
}   // namespace ns_BSTBTree_ctor_Setting

// @f4 0x14001ec60  bscore/bstbtree.h:227
namespace ns_BSTBTreePolicy_ctor_Setting {
struct ResultEc60 {
    char pad40[0x40];
    void* f40;
    char pad48[0x20];
    uint32_t f68;
};

struct OuterEc60 {
    uint32_t f0;
    uint32_t f4;
    uint64_t f8;
    uint64_t f10;
};

extern "C" ResultEc60* BSTObjectArenaHeapAlloc_Allocate(void*, uint32_t);

OuterEc60* BSTBTreePolicy_ctor_Setting(OuterEc60* self)
{
    uint64_t zero = 0;
    self->f0 = (uint32_t)zero;
    self->f8 = zero;
    self->f10 = zero;
    self->f4 = 4;
    ResultEc60* r = BSTObjectArenaHeapAlloc_Allocate(self, 0x80);
    r->f68 = (uint32_t)zero;
    r->f40 = (void*)zero;
    self->f8 = (uint64_t)r;
    return self;
}
}   // namespace ns_BSTBTreePolicy_ctor_Setting

// @f4 0x14001ecd0  bscore/bsthashmap.h:153
namespace ns_BSTHashMapBase_ctor_Setting {
struct StorageBlock
{
    uint8_t records[0x40];
    void* activeRecord;
    uint8_t entryData[0x20];
    uint32_t activeCount;
    uint8_t trailingData[0x14];
};

struct RecordStorage;
StorageBlock* BSTObjectArenaHeapAlloc_Allocate(RecordStorage* storage, uint32_t bytes);

struct RecordStorage
{
    uint32_t size;
    uint32_t capacity;
    StorageBlock* block;
    uint64_t readPosition;

    void Initialize()
    {
        capacity = 4;
        size = 0;
        block = 0;
        readPosition = 0;

        StorageBlock* buffer = BSTObjectArenaHeapAlloc_Allocate(this, sizeof(StorageBlock));
        buffer->activeCount = 0;
        buffer->activeRecord = 0;
        block = buffer;
    }
};

struct RecordQueue
{
    void* dispatch;
    RecordStorage storage;

    RecordQueue* BSTHashMapBase_ctor_Setting();
};

RecordQueue* RecordQueue::BSTHashMapBase_ctor_Setting()
{
    storage.Initialize();
    return this;
}
}   // namespace ns_BSTHashMapBase_ctor_Setting

// @f4 0x14001ed30  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_ctor_BSNavmesh {
struct Node;

struct NodeList
{
    uint8_t unknown000[0x8];
    Node* headNode;
    Node** headLink;
    void* tailNode;
    void* owner;
    void* allocator;
    void* storage;
    uint32_t count;
};

void BSTObjectArenaScrapAllocBase_ctor(NodeList* object);

NodeList* BSTObjectArena_ctor_BSNavmesh(NodeList* object)
{
    BSTObjectArenaScrapAllocBase_ctor(object);
    object->tailNode = 0;
    object->owner = 0;
    object->headNode = 0;
    object->headLink = &object->headNode;
    object->allocator = 0;
    object->storage = 0;
    object->count = 0;
    return object;
}
}   // namespace ns_BSTObjectArena_ctor_BSNavmesh

// @f4 0x14001ef00  bsmain/Setting.h:547
namespace ns_SettingCollectionMap_Setting_ctor {
// vftable of SettingCollectionMap<Setting>  src: RTTI
// (??_7?$SettingCollectionMap@VSetting@@@@6B@)
extern char SettingCollectionMap_Setting_vftable[];

// The 0x80-byte table the map constructor allocates and then clears.
struct AllocResult {
    char pad00[0x40];
    uint64_t field40;
    char pad48[0x20];
    uint32_t field68;
    char pad6c[0x14];
};

// The map embedded in the collection at offset 0x120.
struct SubMap {
    uint32_t count;
    uint32_t capacity;
    void* entries;
    void* allocator;
};

extern "C" void* BSTObjectArenaHeapAlloc_Allocate(void* obj, uint32_t size);

struct Obj {
    char pad0[8];
    bool flag8;
    char pad09[0x107];
    void* field110;
    char pad118[8];
    SubMap map;
};

// Constructs a SettingCollectionMap<Setting>: installs its vftable, clears its
// fields, and allocates and links an empty table into the embedded map.
// src: RTTI (vftable of SettingCollectionMap<Setting>)
void* SettingCollectionMapCtor(Obj* self) {
    self->field110 = nullptr;
    self->flag8 = false;
    ((void**)self)[0] = SettingCollectionMap_Setting_vftable;
    SubMap* map = &self->map;
    map->count = 0;
    map->capacity = 4;
    map->entries = nullptr;
    map->allocator = nullptr;
    AllocResult* result = (AllocResult*)BSTObjectArenaHeapAlloc_Allocate(map, 0x80);
    result->field68 = 0;
    result->field40 = 0;
    map->entries = result;
    return self;
}
}   // namespace ns_SettingCollectionMap_Setting_ctor

// @f4 0x14001ef70  bsmain/Setting.h:1004
namespace ns_SettingT_GameSettingCollection_ctor_uint {

// Interface of the global settings collection: slot 1 takes a setting that registers itself.
class SettingRegistry {
public:
    virtual void Slot0() = 0;
    virtual void Register(void* setting) = 0;
};

extern SettingRegistry* SettingT_GameSettingCollection_pCollection;
extern __declspec(thread) uint32_t etMemContextS;
void SettingT_GameSettingCollection_InitCollection(void);

// src: RTTI (vtable symbol ??_7?$SettingT@VGameSettingCollection@@@@6B@)
template <class T>
class SettingT {
public:
    SettingT(const char* settingName, int32_t settingType);
    virtual void Refresh();

    int32_t type;
    const char* name;
};

template <class T>
SettingT<T>::SettingT(const char* settingName, int32_t settingType)
{
    name = settingName;
    type = settingType;

    // Raise the thread-local marker while the setting joins the collection, then restore the previous value.
    uint32_t previous = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(this);
    etMemContextS = previous;
}

template SettingT<GameSettingCollection>::SettingT(const char*, int32_t);
}   // namespace ns_SettingT_GameSettingCollection_ctor_uint

// @f4 0x14001eff0  bsmain/Setting.h:1010
namespace ns_SettingT_GameSettingCollection_ctor_float {
// src: RTTI ??_7?$SettingT@VGameSettingCollection@@@@6B@
extern char SettingT_GameSettingCollection_vftable[];
extern __declspec(thread) uint32_t etMemContextS;
struct VT { void* pad; void (*fn)(void*, void*); };
struct Global { VT* vtable; };
extern Global* SettingT_GameSettingCollection_pCollection;
extern "C" void SettingT_GameSettingCollection_InitCollection();
struct S { char pad[0x10]; };

S* SettingT_GameSettingCollection_ctor(S* self, void* apID, float afValue)
{
    *(void**)((char*)self + 0x10) = apID;
    *(float*)((char*)self + 8) = afValue;
    void* vt = SettingT_GameSettingCollection_vftable;
    *(void**)self = vt;
    uint32_t saved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    Global* g = SettingT_GameSettingCollection_pCollection;
    g->vtable->fn(g, self);
    etMemContextS = saved;
    return self;
}
}   // namespace ns_SettingT_GameSettingCollection_ctor_float

// @f4 0x14001f070  bsmain/Setting.h:1010
namespace ns_SettingT_INISettingCollection_ctor_float {
// src: RTTI ??_7?$SettingT@VGameSettingCollection@@@@6B@
extern char SettingT_INISettingCollection_vftable[];
extern __declspec(thread) uint32_t etMemContextS;
struct VT { void* pad; void (*fn)(void*, void*); };
struct Global { VT* vtable; };
extern Global* SettingT_INISettingCollection_pCollection;
extern "C" void SettingT_INISettingCollection_InitCollection();
struct S { char pad[0x10]; };

S* SettingT_INISettingCollection_ctor_float(S* self, void* apID, float afValue)
{
    *(void**)((char*)self + 0x10) = apID;
    *(float*)((char*)self + 8) = afValue;
    void* vt = SettingT_INISettingCollection_vftable;
    *(void**)self = vt;
    uint32_t saved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    Global* g = SettingT_INISettingCollection_pCollection;
    g->vtable->fn(g, self);
    etMemContextS = saved;
    return self;
}
}   // namespace ns_SettingT_INISettingCollection_ctor_float

// @f4 0x14001f0f0  bsmain/Setting.h:1016
namespace ns_SettingT_INISettingCollection_ctor_bool {
// src: RTTI ??_7?$SettingT@VINISettingCollection@@@@6B@
extern char SettingT_INISettingCollection_vftable[];
extern __declspec(thread) uint32_t etMemContextS;
struct VT { void* pad; void (*fn)(void*, void*); };
struct Global { VT* vtable; };
extern Global* SettingT_INISettingCollection_pCollection;
extern "C" void SettingT_INISettingCollection_InitCollection();
struct S { char pad[0x10]; };

S* SettingT_INISettingCollection_ctor_bool(S* self, void* apID, uint8_t abValue)
{
    *(void**)((char*)self + 0x10) = apID;
    *(uint32_t*)((char*)self + 8) = 0;
    *(uint8_t*)((char*)self + 8) = abValue;
    void* vt = SettingT_INISettingCollection_vftable;
    *(void**)self = vt;
    uint32_t saved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    Global* g = SettingT_INISettingCollection_pCollection;
    g->vtable->fn(g, self);
    etMemContextS = saved;
    return self;
}
}   // namespace ns_SettingT_INISettingCollection_ctor_bool

// @f4 0x14001f380  bscore/BSTObjectArena.h:617
namespace ns_BSTObjectArenaScrapAlloc_ctor {
struct BSTObjectArenaScrapAlloc;
void BSTObjectArenaScrapAllocBase_ctor(void*);

void* BSTObjectArenaScrapAlloc_ctor(BSTObjectArenaScrapAlloc* first)
{
    BSTObjectArenaScrapAllocBase_ctor(first);
    return first;
}
}   // namespace ns_BSTObjectArenaScrapAlloc_ctor

// @f4 0x14001f3a0
// Hands the object pointer straight back.
void* hknpCollisionResult_BodyInfo_ctor(void* object)
{
    return object;
}

// @f4 0x14001f3b0  bshavok/bhkCollisionFilter.h:86
// CFilter_ctor: set dword field to value, return self (fluent setter).
// src: reasoned â€” store then return-this shape.
int* CFilter_ctor(int* self, int v) { *self = v; return self; }

// @f4 0x14001f3c0  bscore/BSTScatterTable.h:851
namespace ns_BSTScatterTableBase_ConstIterator_ctor_RangeFollowerInfo {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BSTScatterTableBase_ConstIterator_ctor_RangeFollowerInfo(PairB220* self, void* apCurr, void* apEnd)
{
    self->first = apCurr;
    self->second = apEnd;
    return self;
}
}   // namespace ns_BSTScatterTableBase_ConstIterator_ctor_RangeFollowerInfo

// @f4 0x14001f3d0  bscore/BSTScatterTable.h:851
namespace ns_BSTScatterTableBase_ConstIterator_ctor_RangeLeaderInfo {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BSTScatterTableBase_ConstIterator_ctor_RangeLeaderInfo(PairB220* self, void* apCurr, void* apEnd)
{
    self->first = apCurr;
    self->second = apEnd;
    return self;
}
}   // namespace ns_BSTScatterTableBase_ConstIterator_ctor_RangeLeaderInfo

// @f4 0x14001f3e0  bsmain/Setting.h:603
namespace ns_SettingCollectionMap_Entry_ctor_BGSProcedureRange {
struct Object
{
    uint8_t unknown000[0x8];
    uint64_t unknown008;
};

struct Source
{
    uint8_t unknown000[0x8];
    uint64_t unknown008;
};

void BSFixedString_ctor_2(Object* object, Source* source);

Object* SettingCollectionMap_Entry_ctor_BGSProcedureRange(Object* object, Source* arRhs)
{
    BSFixedString_ctor_2(object, arRhs);
    object->unknown008 = arRhs->unknown008;
    return object;
}
}   // namespace ns_SettingCollectionMap_Entry_ctor_BGSProcedureRange

// @f4 0x14001f410  bsmain/Setting.h:595
namespace ns_SettingCollectionMap_Entry_ctor_BGSProcedureRange_2 {
extern "C" void BSFixedString_ctor(void*);
struct S { char pad[8]; void* f8; };
S* SettingCollectionMap_Entry_ctor_BGSProcedureRange_2(S* self)
{
    BSFixedString_ctor(self);
    self->f8 = nullptr;
    return self;
}
}   // namespace ns_SettingCollectionMap_Entry_ctor_BGSProcedureRange_2

// @f4 0x14001f430  bscore/bstbtree.h:135
namespace ns_BSTBTreePolicy_EntryAccum_ctor_Setting {
extern "C" void BSFixedString_ctor(void*);
struct S { char pad[8]; void* f8; void* f10; };
S* BSTBTreePolicy_EntryAccum_ctor_Setting(S* self)
{
    BSFixedString_ctor(self);
    self->f8 = nullptr;
    self->f10 = nullptr;
    return self;
}
}   // namespace ns_BSTBTreePolicy_EntryAccum_ctor_Setting

// @f4 0x14001f480  shared/misc/XGameSetting.h:50
namespace ns_GameSettingCollection_ctor {
extern "C" {
uint8_t* BSTObjectArenaHeapAlloc_Allocate(void* allocator, uint32_t size);
extern uint8_t SettingCollectionMap_Setting_vftable;
extern uint8_t GameSettingCollection_vftable;
}

uint8_t* GameSettingCollection_ctor(uint8_t* self)
{
    const uint64_t zero = 0;
    uint8_t* allocator = self + 0x120;

    *reinterpret_cast<uint64_t*>(self + 0x110) = zero;
    self[8] = static_cast<uint8_t>(zero);
    *reinterpret_cast<const void**>(self) = &SettingCollectionMap_Setting_vftable;

    *reinterpret_cast<uint32_t*>(allocator) = static_cast<uint32_t>(zero);
    *reinterpret_cast<uint32_t*>(allocator + 4) = 4;
    *reinterpret_cast<uint64_t*>(allocator + 8) = zero;
    *reinterpret_cast<uint64_t*>(allocator + 0x10) = zero;

    uint8_t* block = BSTObjectArenaHeapAlloc_Allocate(allocator, 0x80);
    *reinterpret_cast<uint32_t*>(block + 0x68) = static_cast<uint32_t>(zero);
    *reinterpret_cast<uint64_t*>(block + 0x40) = zero;
    *reinterpret_cast<uint8_t**>(allocator + 8) = block;

    *reinterpret_cast<const void**>(self) = &GameSettingCollection_vftable;
    return self;
}
}   // namespace ns_GameSettingCollection_ctor

// @f4 0x14001f680
namespace ns_RangeLeaderInfo_ctor {
struct ArrayHeap;
struct ArrayCount;
void BSTArrayHeapAllocator_ctor(ArrayHeap* heap) throw();
void BSTArrayBase_ctor(ArrayCount* count) throw();

// The heap block of an array; its constructor is the shared one.  src: BSTArray.h note
struct ArrayHeap {
    void* data;
    uint32_t capacity;
    ArrayHeap() { BSTArrayHeapAllocator_ctor(this); }
};

// The count of an array; its constructor is the shared one.  src: BSTArray.h note
struct ArrayCount {
    uint32_t size;
    ArrayCount() { BSTArrayBase_ctor(this); }
};

// src: reasoned name
struct Array {
    ArrayHeap heap;
    ArrayCount count;
};

// A best value (starts at the lowest float) and an array.  src: reasoned name
struct Tracker {
    float best;
    Array array;

    Tracker();
};

Tracker::Tracker()
    : best(-3.402823466e+38f)
{
}
}   // namespace ns_RangeLeaderInfo_ctor

// @f4 0x14001f760  bshavok/bhkWorld.h:685
namespace ns_bhkPickData_ctor_BGSProcedureRange {
struct bhkPickData;

class hknpCollisionFilter;
class hknpBSWorld;
class hknpCollisionQueryCollector;
struct bhkPickData
{
    hknpCollisionFilter* npCastQuery_m_filter_m_storage; // +0x0
    unsigned short npCastQuery_m_filterData_m_materialId_m_value; // +0x8
    uint8_t pada[0x2];
    int npCastQuery_m_filterData_m_collisionFilterInfo_m_storage; // +0xc
    void* npCastQuery_m_filterData_m_userData_m_storage; // +0x10
    unsigned char npCastQuery_m_levelOfDetail; // +0x18
    uint8_t pad19[0x37];
    int npCastQuery_m_flags_m_storage; // +0x50
    uint8_t pad54[0xc];
    __m128 m60; // +0x60
    __m128 m70; // +0x70
    int npResult_m_fraction_m_storage; // +0x80
    uint8_t pad84[0x4];
    int npResult_m_queryBodyInfo_m_bodyId_m_value; // +0x88
    unsigned short npResult_m_queryBodyInfo_m_shapeMaterialId_m_value; // +0x8c
    uint8_t pad8e[0x2];
    unsigned int npResult_m_queryBodyInfo_m_shapeKey_m_storage; // +0x90
    int npResult_m_queryBodyInfo_m_shapeCollisionFilterInfo_m_storage; // +0x94
    void* npResult_m_queryBodyInfo_m_shapeUserData_m_storage; // +0x98
    int npResult_m_hitBodyInfo_m_bodyId_m_value; // +0xa0
    unsigned short npResult_m_hitBodyInfo_m_shapeMaterialId_m_value; // +0xa4
    uint8_t pada6[0x2];
    unsigned int npResult_m_hitBodyInfo_m_shapeKey_m_storage; // +0xa8
    int npResult_m_hitBodyInfo_m_shapeCollisionFilterInfo_m_storage; // +0xac
    void* npResult_m_hitBodyInfo_m_shapeUserData_m_storage; // +0xb0
    void* mb8; // +0xb8
    hknpBSWorld* spCastWorld_m_pntr; // +0xc0
    void* CustomCollideLayers; // +0xc8
    hknpCollisionQueryCollector* pnpCollector; // +0xd0
    int eCollectorType; // +0xd8
    uint8_t IncrementPickTime;
    uint8_t mdc_hi; // +0xdc
    unsigned char bPickFailed; // +0xde
    bhkPickData();
};

bhkPickData::bhkPickData()
{
    this->npCastQuery_m_filterData_m_materialId_m_value = 0xffff;
    this->npCastQuery_m_filterData_m_collisionFilterInfo_m_storage = 0;
    this->npCastQuery_m_filterData_m_userData_m_storage = 0;
    this->npCastQuery_m_filter_m_storage = 0;
    this->npCastQuery_m_levelOfDetail = 0;
    this->npCastQuery_m_flags_m_storage = 0;
    (&this->m60)[0] = _mm_setzero_ps();
    this->m70 = _mm_setzero_ps();
    this->mb8 = 0;
    this->npResult_m_fraction_m_storage = 0x7f7fffee;
    this->npResult_m_queryBodyInfo_m_bodyId_m_value = 0x7fffffff;
    this->npResult_m_queryBodyInfo_m_shapeKey_m_storage = 0xffffffff;
    (&this->npResult_m_queryBodyInfo_m_shapeMaterialId_m_value)[0] = 0xffff;
    this->npResult_m_queryBodyInfo_m_shapeCollisionFilterInfo_m_storage = 0;
    this->npResult_m_queryBodyInfo_m_shapeUserData_m_storage = 0;
    this->npResult_m_hitBodyInfo_m_bodyId_m_value = 0x7fffffff;
    this->npResult_m_hitBodyInfo_m_shapeKey_m_storage = 0xffffffff;
    (&this->npResult_m_hitBodyInfo_m_shapeMaterialId_m_value)[0] = 0xffff;
    this->npResult_m_hitBodyInfo_m_shapeCollisionFilterInfo_m_storage = 0;
    this->npResult_m_hitBodyInfo_m_shapeUserData_m_storage = 0;
    (&this->spCastWorld_m_pntr)[0] = 0;
    this->CustomCollideLayers = 0;
    this->pnpCollector = 0;
    this->eCollectorType = 3;
    this->IncrementPickTime = 0x1; this->mdc_hi = 0x1;
    this->bPickFailed = 0;
}
}   // namespace ns_bhkPickData_ctor_BGSProcedureRange

// @f4 0x14001f820  Havok/common/base/object/hkBaseObject.h:43
namespace ns_hkBaseObject_ctor_BGSProcedureRange {
struct hkBaseObject
{
    virtual void unknown000();
};

hkBaseObject hkBaseObject_ctor_BGSProcedureRange()
{
    return hkBaseObject();
}
}   // namespace ns_hkBaseObject_ctor_BGSProcedureRange

// @f4 0x14001f830  Havok/common/base/types/hkBaseTypes.h:611
namespace ns_hkBool_ctor {
class hkBool;
// Hands the object pointer straight back.
void* hkBool_ctor(hkBool* object)
{
    return object;
}
}   // namespace ns_hkBool_ctor

// @f4 0x14001f840  Havok/common/base/math/vector/hkSimdFloat32.h:89
class hkSimdFloat32;
// Hands the object pointer straight back.
void* hkSimdFloat32_ctor(hkSimdFloat32* object)
{
    return object;
}

// @f4 0x14001f850  Havok/common/base/math/vector/sse/hkssevector4.inl:32
namespace ns_hkVector4f_ctor_BGSProcedureRange {
// Copy assignment of a 16-byte aligned four-float vector.

struct Vector4
{
	Vector4& operator=(const Vector4& a_rhs);

	__m128 quad;  // 00
};

// src: reasoned name (copy assignment of one aligned vector register)
Vector4& Vector4::operator=(const Vector4& a_rhs)
{
	quad = a_rhs.quad;
	return *this;
}
}   // namespace ns_hkVector4f_ctor_BGSProcedureRange

// @f4 0x14001f860  Havok/common/base/math/vector/hkVector4f.h:109
namespace ns_hkVector4f_ctor_BGSProcedureRange_2 {
class hkVector4f;
// Hands the object pointer straight back.
void* hkVector4f_ctor(hkVector4f* object)
{
    return object;
}
}   // namespace ns_hkVector4f_ctor_BGSProcedureRange_2

// @f4 0x14001f870
namespace ns_hkcdRay_ctor {
struct hkcdRay;
// Hands the object pointer straight back.
void* hkcdRay_ctor(hkcdRay* object)
{
    return object;
}
}   // namespace ns_hkcdRay_ctor

// @f4 0x14001f880  Havok/physics/physics/dynamics/body/hknpBodyId.h:40
namespace ns_hknpBodyId_ctor_hkHandle {
// A 32-bit value wrapper.
struct Value {
    uint32_t value;

    Value& hknpBodyId_ctor_hkHandle(const Value& other);
};

// Copies the value from another wrapper and returns this one.
Value& Value::hknpBodyId_ctor_hkHandle(const Value& b)
{
    value = b.value;
    return *this;
}
}   // namespace ns_hknpBodyId_ctor_hkHandle

// @f4 0x14001f890  Havok/physics/physics/dynamics/body/hknpBodyId.h:29
struct hknpBodyId;
// Hands the object pointer straight back.
void* hknpBodyId_ctor_BGSProcedureRange(hknpBodyId* object)
{
    return object;
}

// @f4 0x14001f8a0  Havok/physics/physics/collide/query/collector/hknpClosestHitCollector.inl:11
namespace ns_hknpClosestHitCollector_ctor {
struct hknpClosestHitCollector;

struct hknpClosestHitCollector
{
    void* m0; // +0x0
    int m_hints; // +0x8
    uint8_t padc[0x4];
    __m128 m10; // +0x10
    __m128 m20; // +0x20
    __m128 m30; // +0x30
    int m_hit_m_fraction_m_storage; // +0x40
    uint8_t pad44[0x4];
    int m_hit_m_queryBodyInfo_m_bodyId_m_value; // +0x48
    unsigned short m_hit_m_queryBodyInfo_m_shapeMaterialId_m_value; // +0x4c
    uint8_t pad4e[0x2];
    unsigned int m_hit_m_queryBodyInfo_m_shapeKey_m_storage; // +0x50
    int m_hit_m_queryBodyInfo_m_shapeCollisionFilterInfo_m_storage; // +0x54
    void* m_hit_m_queryBodyInfo_m_shapeUserData_m_storage; // +0x58
    int m_hit_m_hitBodyInfo_m_bodyId_m_value; // +0x60
    unsigned short m_hit_m_hitBodyInfo_m_shapeMaterialId_m_value; // +0x64
    uint8_t pad66[0x2];
    unsigned int m_hit_m_hitBodyInfo_m_shapeKey_m_storage; // +0x68
    int m_hit_m_hitBodyInfo_m_shapeCollisionFilterInfo_m_storage; // +0x6c
    void* m_hit_m_hitBodyInfo_m_shapeUserData_m_storage; // +0x70
    void* m78; // +0x78
    volatile unsigned char m80; // +0x80
    hknpClosestHitCollector();
};


extern __m128 g_vectorfConstants_34_m128_f32_0;
extern unsigned char hknpCollisionQueryCollector_vftable[];
extern unsigned char hknpClosestHitCollector_vftable[];

hknpClosestHitCollector::hknpClosestHitCollector()
{
    this->m0 = hknpCollisionQueryCollector_vftable;
    this->m_hints = 0;
    this->m10 = g_vectorfConstants_34_m128_f32_0;
    this->m0 = hknpClosestHitCollector_vftable;
    this->m78 = 0;
    (&this->m_hit_m_fraction_m_storage)[0] = 0x7f7fffee;
    this->m20 = _mm_setzero_ps();
    this->m30 = _mm_setzero_ps();
    this->m_hit_m_queryBodyInfo_m_bodyId_m_value = 0x7fffffff;
    this->m_hit_m_queryBodyInfo_m_shapeKey_m_storage = 0xffffffff;
    (&this->m_hit_m_queryBodyInfo_m_shapeMaterialId_m_value)[0] = 0xffff;
    this->m_hit_m_queryBodyInfo_m_shapeCollisionFilterInfo_m_storage = 0;
    this->m_hit_m_hitBodyInfo_m_bodyId_m_value = 0x7fffffff;
    this->m_hit_m_queryBodyInfo_m_shapeUserData_m_storage = 0;
    this->m_hit_m_hitBodyInfo_m_bodyId_m_value = 0x7fffffff;
    (&this->m_hit_m_hitBodyInfo_m_shapeKey_m_storage)[0] = 0xffffffff;
    this->m_hit_m_hitBodyInfo_m_shapeMaterialId_m_value = 0xffff;
    this->m_hit_m_hitBodyInfo_m_shapeCollisionFilterInfo_m_storage = 0;
    this->m_hit_m_hitBodyInfo_m_shapeUserData_m_storage = 0;
    this->m10 = g_vectorfConstants_34_m128_f32_0;
    (&this->m78)[0] = 0;
    this->m20 = _mm_setzero_ps();
    (&this->m_hit_m_fraction_m_storage)[0] = 0x7f7fffee;
    (&this->m30)[0] = _mm_setzero_ps();
    this->m_hit_m_queryBodyInfo_m_bodyId_m_value = 0x7fffffff;
    this->m_hit_m_queryBodyInfo_m_shapeKey_m_storage = 0xffffffff;
    (&this->m_hit_m_queryBodyInfo_m_shapeMaterialId_m_value)[0] = 0xffff;
    this->m_hit_m_queryBodyInfo_m_shapeCollisionFilterInfo_m_storage = 0;
    this->m_hit_m_queryBodyInfo_m_shapeUserData_m_storage = 0;
    (&this->m_hit_m_hitBodyInfo_m_bodyId_m_value)[0] = 0x7fffffff;
    (&this->m_hit_m_hitBodyInfo_m_shapeKey_m_storage)[0] = 0xffffffff;
    this->m_hit_m_hitBodyInfo_m_shapeMaterialId_m_value = 0xffff;
    this->m_hit_m_hitBodyInfo_m_shapeCollisionFilterInfo_m_storage = 0;
    this->m_hit_m_hitBodyInfo_m_shapeUserData_m_storage = 0;
    this->m80 = 0;
}
}   // namespace ns_hknpClosestHitCollector_ctor

// @f4 0x14001f970  Havok/physics/physics/collide/query/hknpCollisionQuery.inl:119
namespace ns_hknpCollisionQuery_ctor {
struct hknpCollisionQuery {
    uint64_t m_filter;
    uint16_t m_filterData_m_materialId;
    uint32_t m_filterData_m_collisionFilterInfo;
    uint64_t m_filterData_m_userData;
    uint8_t m_levelOfDetail;
};

hknpCollisionQuery* hknpCollisionQuery_ctor(hknpCollisionQuery* self)
{
    self->m_filterData_m_materialId = 0xffff;
    self->m_filterData_m_collisionFilterInfo = 0;
    self->m_filterData_m_userData = 0;
    self->m_filter = 0;
    self->m_levelOfDetail = 0;
    return self;
}
}   // namespace ns_hknpCollisionQuery_ctor

// @f4 0x14001f990  Havok/physics/physics/collide/query/collector/hknpCollisionQueryCollector.h:34
extern char hknpCollisionQueryCollector_vftable;
extern __m128 g_vectorfConstants_34_m128_f32_0;

class hknpCollisionQueryCollector {
public:
    hknpCollisionQueryCollector();

    void* vtable;
    uint32_t m_hints;
    uint32_t field_0c;
    __m128 field_10;
};

// src: RTTI (class and vtable ??_7hknpCollisionQueryCollector@@6B@)
hknpCollisionQueryCollector::hknpCollisionQueryCollector()
{
    m_hints = 0;
    vtable = &hknpCollisionQueryCollector_vftable;
    field_10 = g_vectorfConstants_34_m128_f32_0;
}

// @f4 0x14001f9b0  Havok/physics/physics/collide/query/hknpCollisionResult.inl:15
struct hknpCollisionResult
{
    __m128 unk00;
    __m128 unk10;
    uint32_t m_fraction;
    uint32_t unk24;
    uint32_t m_queryBodyInfo_m_bodyId;
    uint16_t m_queryBodyInfo_m_shapeMaterialId;
    uint32_t m_queryBodyInfo_m_shapeKey;
    uint32_t m_queryBodyInfo_m_shapeCollisionFilterInfo;
    uint64_t m_queryBodyInfo_m_shapeUserData;
    uint32_t m_hitBodyInfo_m_bodyId;
    uint16_t m_hitBodyInfo_m_shapeMaterialId;
    uint32_t m_hitBodyInfo_m_shapeKey;
    uint32_t m_hitBodyInfo_m_shapeCollisionFilterInfo;
    uint64_t m_hitBodyInfo_m_shapeUserData;
    uint64_t unk58;
};

hknpCollisionResult* hknpCollisionResult_ctor(hknpCollisionResult* state)
{
    state->m_fraction = 0x7f7fffee;
    uint16_t flag = 0xffff;
    (&state->unk58)[0] = 0;
    __m128 zero = _mm_setzero_ps();
    state->unk00 = zero;
    (&state->unk10)[0] = zero;
    state->m_queryBodyInfo_m_bodyId = 0x7fffffff;
    (&state->m_queryBodyInfo_m_shapeKey)[0] = 0xffffffff;
    state->m_queryBodyInfo_m_shapeMaterialId = flag;
    state->m_queryBodyInfo_m_shapeCollisionFilterInfo = 0;
    state->m_queryBodyInfo_m_shapeUserData = 0;
    state->m_hitBodyInfo_m_bodyId = 0x7fffffff;
    (&state->m_hitBodyInfo_m_shapeKey)[0] = 0xffffffff;
    state->m_hitBodyInfo_m_shapeMaterialId = flag;
    state->m_hitBodyInfo_m_shapeCollisionFilterInfo = 0;
    state->m_hitBodyInfo_m_shapeUserData = 0;
    return state;
}

// @f4 0x14001fa10  Havok/physics/physics/dynamics/material/hknpMaterialId.h:56
namespace ns_hknpMaterialId_ctor_hkHandle {
// src: reasoned - copies a 16-bit value and returns the destination address.
unsigned short* CopyWordValue(unsigned short* destination, const unsigned short* b)
{
    *destination = *b;
    return destination;
}
}   // namespace ns_hknpMaterialId_ctor_hkHandle

// @f4 0x14001fa20  Havok/physics/physics/dynamics/material/hknpMaterialId.h:47
struct hknpMaterialId;
// Hands the object pointer straight back.
void* hknpMaterialId_ctor(hknpMaterialId* object)
{
    return object;
}

// @f4 0x14001fa30  Havok/physics/physics/collide/query/hknpCollisionQuery.inl:40
namespace ns_hknpQueryFilterData_ctor {
struct hknpQueryFilterData
{
	unsigned short m_materialId;
	char pad02[0x2];
	unsigned int m_collisionFilterInfo;
	unsigned __int64 m_userData;
};


hknpQueryFilterData* hknpQueryFilterData_ctor(hknpQueryFilterData* apThis)
{
	apThis->m_materialId = 0xffff;
	apThis->m_collisionFilterInfo = 0;
	apThis->m_userData = 0;
	return apThis;
}
}   // namespace ns_hknpQueryFilterData_ctor

// @f4 0x14001fa50  Havok/physics/physics/collide/query/hknpCollisionQuery.inl:182
namespace ns_hknpRayCastQuery_ctor_BGSProcedureRange {
// src: reasoned
struct Entry
{
    Entry();

    void*    unk00;  // 0x00
    uint16_t index;  // 0x08, 0xFFFF when unset
    uint16_t unk0A;
    uint32_t unk0C;  // 0x0C
    void*    unk10;  // 0x10
    bool     unk18;  // 0x18
    uint8_t  unk19[0x37];
    uint32_t unk50;  // 0x50
};

// Constructor: an empty entry.
Entry::Entry()
{
    index = 0xFFFF;
    unk0C = 0;
    unk10 = NULL;
    unk00 = NULL;
    unk18 = false;
    unk50 = 0;
}
}   // namespace ns_hknpRayCastQuery_ctor_BGSProcedureRange

// @f4 0x14001fa70
struct hknpRayCastQueryResult
{
    __m128 unk00;
    __m128 unk10;
    uint32_t m_fraction;
    uint32_t unk24;
    uint32_t m_queryBodyInfo_m_bodyId;
    uint16_t m_queryBodyInfo_m_shapeMaterialId;
    uint16_t unk2e;
    uint32_t m_queryBodyInfo_m_shapeKey;
    uint32_t m_queryBodyInfo_m_shapeCollisionFilterInfo;
    uint64_t m_queryBodyInfo_m_shapeUserData;
    uint32_t m_hitBodyInfo_m_bodyId;
    uint16_t m_hitBodyInfo_m_shapeMaterialId;
    uint16_t unk46;
    uint32_t m_hitBodyInfo_m_shapeKey;
    uint32_t m_hitBodyInfo_m_shapeCollisionFilterInfo;
    uint64_t m_hitBodyInfo_m_shapeUserData;
    uint64_t unk58;
};

hknpRayCastQueryResult* hknpRayCastQueryResult_ctor(hknpRayCastQueryResult* state)
{
    state->m_fraction = 0x7f7fffee;
    (&state->unk58)[0] = 0;
    state->unk00 = _mm_setzero_ps();
    (&state->unk10)[0] = _mm_setzero_ps();
    state->m_queryBodyInfo_m_bodyId = 0x7fffffff;
    (&state->m_queryBodyInfo_m_shapeKey)[0] = 0xffffffff;
    state->m_queryBodyInfo_m_shapeMaterialId = 0xffff;
    state->m_queryBodyInfo_m_shapeCollisionFilterInfo = 0;
    state->m_queryBodyInfo_m_shapeUserData = 0;
    state->m_hitBodyInfo_m_bodyId = 0x7fffffff;
    (&state->m_hitBodyInfo_m_shapeKey)[0] = 0xffffffff;
    state->m_hitBodyInfo_m_shapeMaterialId = 0xffff;
    state->m_hitBodyInfo_m_shapeCollisionFilterInfo = 0;
    state->m_hitBodyInfo_m_shapeUserData = 0;
    return state;
}

// @f4 0x14001fad0  shared/misc/handletypes.h:126
namespace ns_HandleDetail_AsKeyStorage_dtor_RangeFollowerInfo {
// Does nothing (an empty override or callback).
void HandleDetail_AsKeyStorage_dtor_RangeFollowerInfo()
{
}
}   // namespace ns_HandleDetail_AsKeyStorage_dtor_RangeFollowerInfo

// @f4 0x14001fae0  shared/misc/handletypes.h:126
// Does nothing (an empty override or callback).
void HandleDetail_AsKeyStorage_dtor_RangeLeaderInfo()
{
}

// @f4 0x14001faf0
namespace ns_AutoRegisterCreator_dtor_BGSProcedureRange {
// Object whose vtable is installed here (src: RTTI IBSTCreator<IProcedure>).
struct IBSTCreator_IProcedure {
    const void* const* vtable;
};

// vtable of IBSTCreator<IProcedure> (src: RTTI .?AU?$IBSTCreator@VIProcedure@@@@)
extern const void* const IBSTCreator_IProcedure_vftable[];

// src: RTTI (constructor of IBSTCreator<IProcedure> with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructIBSTCreator_IProcedure(IBSTCreator_IProcedure* object)
{
    object->vtable = IBSTCreator_IProcedure_vftable;
}
}   // namespace ns_AutoRegisterCreator_dtor_BGSProcedureRange

// @f4 0x14001fb00
namespace ns_AutoRegisterFactory_dtor_BGSProcedureRange {
// Object whose vtable is installed here (src: RTTI IBSTCreator<IProcedure>).
struct IBSTCreator_IProcedure {
    const void* const* vtable;
};

// vtable of IBSTCreator<IProcedure> (src: RTTI .?AU?$IBSTCreator@VIProcedure@@@@)
extern const void* const IBSTCreator_IProcedure_vftable[];

// src: RTTI (constructor of IBSTCreator<IProcedure> with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructIBSTCreator_IProcedure(IBSTCreator_IProcedure* object)
{
    object->vtable = IBSTCreator_IProcedure_vftable;
}
}   // namespace ns_AutoRegisterFactory_dtor_BGSProcedureRange

// @f4 0x14001fb10
namespace ns_BGSPackageDataTypeCheck_BGSPackageDataInt_BGSPackageDataInt_dtor {
// Object whose vtable is installed here (src: RTTI IPackageDataTypeCheck).
struct IPackageDataTypeCheck {
    const void* const* vtable;
};

// vtable of IPackageDataTypeCheck (src: RTTI .?AVIPackageDataTypeCheck@@)
extern const void* const IPackageDataTypeCheck_vftable[];

// src: RTTI (constructor of IPackageDataTypeCheck with nothing to do but install its vtable)
void ConstructIPackageDataTypeCheck(IPackageDataTypeCheck* object)
{
    object->vtable = IPackageDataTypeCheck_vftable;
}
}   // namespace ns_BGSPackageDataTypeCheck_BGSPackageDataInt_BGSPackageDataInt_dtor

// @f4 0x14001fb20
extern "C" void BGSProcedureBase_dtor(void* self);
// src: PC_PDB_2019 0x14001fb20
void BGSProcedureTyped_BGSProcedureBase_kProcedureRangeParamTypes_dtor(void* self) { BGSProcedureBase_dtor(self); }

// @f4 0x14001fb30
namespace ns_BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_dtor {
// Object whose vtable is installed here (src: RTTI IProcedureTreeExecState).
struct IProcedureTreeExecState {
    const void* const* vtable;
};

// vtable of IProcedureTreeExecState (src: RTTI .?AVIProcedureTreeExecState@@)
extern const void* const IProcedureTreeExecState_vftable[];

// src: RTTI (constructor of IProcedureTreeExecState with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructIProcedureTreeExecState(IProcedureTreeExecState* object)
{
    object->vtable = IProcedureTreeExecState_vftable;
}
}   // namespace ns_BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_dtor

// @f4 0x14001fb40  bscore/bsautolock.h:144
namespace ns_BSAutoLock_BSReadWriteLock_BSAutoLockReadLockPolicy_dtor {
void BSReadWriteLock_UnlockRead(void* apObject);

void BSAutoLock_BSReadWriteLock_BSAutoLockReadLockPolicy_dtor(void** apThis)
{
	if (*apThis)
		BSReadWriteLock_UnlockRead(*apThis);
}
}   // namespace ns_BSAutoLock_BSReadWriteLock_BSAutoLockReadLockPolicy_dtor

// @f4 0x14001fb50  bscore/bsautolock.h:144
namespace ns_BSAutoLock_BSSpinLock_BSAutoLockDefaultPolicy_dtor {
// src: Fallout 4 1.10.163 x64 disassembly
void ReleaseSpinLockIfPresent(BSSpinLock* const* lockSlot)
{
    BSSpinLock* lock = *lockSlot;
    if (lock)
    {
        const uint32_t count = lock->lockCount;
        const uint32_t remaining = count - 1;
        if (remaining == 0)
        {
            lock->owningThread = remaining;
            _mm_mfence();
            _InterlockedCompareExchange(
                (long*)&lock->lockCount,
                static_cast<long>(remaining),
                static_cast<long>(count));
        }
        else
        {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
}
}   // namespace ns_BSAutoLock_BSSpinLock_BSAutoLockDefaultPolicy_dtor

// @f4 0x14001fb80  bscore/bsautolock.h:50
// Does nothing (an empty override or callback).
void BSAutoLockDefaultPolicy_BSSpinLock_dtor()
{
}

// @f4 0x14001fb90  bscore/bsautolock.h:67
namespace ns_BSAutoLockReadLockPolicy_BSReadWriteLock_dtor {
// Does nothing (an empty override or callback).
void BSAutoLockReadLockPolicy_BSReadWriteLock_dtor()
{
}
}   // namespace ns_BSAutoLockReadLockPolicy_BSReadWriteLock_dtor

// @f4 0x14001fba0
namespace ns_BSPointerHandleSmartPointer_dtor {
struct NiRefObject
{
    virtual void unknown000();
    virtual void DeleteThis();
    long m_uiRefCount;
};

struct Actor
{
    uint8_t unknown000[0x20];
    NiRefObject counted;
};

struct RefPtr
{
    Actor* object;
};

void BSPointerHandleSmartPointer_dtor(RefPtr* reference)
{
    Actor* object = reference->object;
    if (object != NULL)
    {
        NiRefObject* counted = &object->counted;
        long newCount = _InterlockedDecrement(&counted->m_uiRefCount);
        if ((newCount & 0x3ff) == 0)
            counted->DeleteThis();
    }
}
}   // namespace ns_BSPointerHandleSmartPointer_dtor

// @f4 0x14001fbd0  bscore/BSSimpleList.inl:40
namespace ns_BSSimpleList_Setting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void BSSimpleList_Setting_dtor(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            BSSimpleList_Setting_dtor(node);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace ns_BSSimpleList_Setting_dtor

// @f4 0x14001fc70  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BGSProcedureRangeExecState {
struct BGSProcedureRangeExecState_WaypointRecord;  // BGSProcedureRangeExecState::WaypointRecord
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSProcedureRangeExecState::WaypointRecord, BSTArrayHeapAllocator>
struct BGSProcedureRangeExecState_WaypointRecordArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BGSProcedureRangeExecState();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSProcedureRangeExecState_WaypointRecordArray::BSTArray_dtor_BGSProcedureRangeExecState()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BGSProcedureRangeExecState

// @f4 0x14001fcb0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BGSProcedureRange {
struct BSPointerHandleActorBSUntypedPointerHandle215;  // BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>, BSTArrayHeapAllocator>
struct BSPointerHandleActorBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BGSProcedureRange();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSPointerHandleActorBSUntypedPointerHandle215Array::BSTArray_dtor_BGSProcedureRange()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BGSProcedureRange

// @f4 0x14001fcf0  bscore/BSTArray.h:835
namespace ns_BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_dtor {
// Object whose vtable is installed here (src: RTTI BSTArrayBase::IAllocatorFunctor).
struct BSTArrayBase_IAllocatorFunctor {
    const void* const* vtable;
};

// vtable of BSTArrayBase::IAllocatorFunctor (src: RTTI .?AUIAllocatorFunctor@BSTArrayBase@@)
extern const void* const BSTArrayBase_IAllocatorFunctor_vftable[];

// src: RTTI (constructor of BSTArrayBase::IAllocatorFunctor with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructBSTArrayBase_IAllocatorFunctor(BSTArrayBase_IAllocatorFunctor* object)
{
    object->vtable = BSTArrayBase_IAllocatorFunctor_vftable;
}
}   // namespace ns_BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_dtor

// @f4 0x14001fd00  bscore/BSTArray.inl:1567
// Does nothing (an empty override or callback).
void BSTArrayConstIterator_BSNavmeshWaypoint_dtor()
{
}

// @f4 0x14001fd10  bscore/BSTArray.inl:1567
namespace ns_BSTArrayConstIterator_BGSProcedureRangeExecState_WaypointRecord_dtor {
// Does nothing (an empty override or callback).
void BSTArrayConstIterator_BGSProcedureRangeExecState_WaypointRecord_dtor()
{
}
}   // namespace ns_BSTArrayConstIterator_BGSProcedureRangeExecState_WaypointRecord_dtor

// @f4 0x14001fd20  bscore/BSTArray.inl:1567
// Does nothing (an empty override or callback).
void BSTArrayConstIterator_dtor()
{
}

// @f4 0x14001fd30  bscore/BSTArray.inl:1668
// Does nothing (an empty override or callback).
void BSTArrayIterator_BSNavmeshWaypoint_dtor()
{
}

// @f4 0x14001fd40  bscore/BSTArray.inl:1668
namespace ns_BSTArrayIterator_BGSProcedureRangeExecState_WaypointRecord_dtor {
// Does nothing (an empty override or callback).
void BSTArrayIterator_BGSProcedureRangeExecState_WaypointRecord_dtor()
{
}
}   // namespace ns_BSTArrayIterator_BGSProcedureRangeExecState_WaypointRecord_dtor

// @f4 0x14001fd50  bscore/BSTArray.inl:1668
// Does nothing (an empty override or callback).
void BSTArrayIterator_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_dtor()
{
}

// @f4 0x14001fd60  bscore/bstbtree.h:1219
namespace ns_BSTBTree_dtor_BSFixedString {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTBTreePolicy_dtor_Setting(void*);

void BSTBTree_dtor_BSFixedString(Object* apArg1)
{
    BSTBTreePolicy_dtor_Setting(&apArg1->m8);
}
}   // namespace ns_BSTBTree_dtor_BSFixedString

// @f4 0x14001fd70  bscore/bstbtree.h:237
namespace ns_BSTBTreePolicy_dtor_Setting {
// src: reasoned name (recursive B-tree style arena block, deduced from the release walk).
struct BTreeBlock {
    struct Value {
        uint64_t key;
        uint64_t payload;
    };

    Value values[4];          // +0x00
    BTreeBlock* children[5];  // +0x40
    uint32_t count;           // +0x68
};

// src: reasoned name (owner of the tree and its free list).
struct BTreeOwner {
    uint32_t nodeCount;       // +0x00
    uint32_t statCounter;     // +0x04
    BTreeBlock* root;         // +0x08
    BTreeBlock* freeList;     // +0x10
};

void BSTBTreePolicy_ClearNode_Setting(BTreeOwner* owner, BTreeBlock** link, void* context, bool release);
void BSFixedString_dtor(void* value);
void BSTObjectArenaHeapAlloc_Deallocate(BTreeOwner* owner, void* block);

// Releases every node owned by the tree and empties its free list.
void BSTBTreePolicy_dtor_Setting(BTreeOwner* owner)  // src: reasoned name (tree teardown)
{
    void* context;
    BTreeBlock* block = owner->root;
    if (block) {
        uint32_t count = block->count;
        if (count) {
            BTreeBlock::Value* value = block->values;
            BTreeBlock** child = block->children;
            do {
                BSTBTreePolicy_ClearNode_Setting(owner, child, &context, true);
                BSFixedString_dtor(value);
                value = value + 1;
                ++child;
            } while (--count);
            BSTBTreePolicy_ClearNode_Setting(owner, child, &context, true);
        }
        BSTObjectArenaHeapAlloc_Deallocate(owner, block);
        owner->statCounter -= 4;
    }
    BTreeBlock*& freeListRef = owner->freeList;
    owner->root = nullptr;
    BTreeBlock* freeBlock = freeListRef;
    while (freeBlock) {
        BTreeBlock* dead = freeBlock;
        freeBlock = dead->children[0];
        BSTObjectArenaHeapAlloc_Deallocate(owner, dead);
    }
    owner->nodeCount = 0;
}
}   // namespace ns_BSTBTreePolicy_dtor_Setting

// @f4 0x14001fe60  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_dtor_BSNavmesh {
class BSNavmesh
{
public:
    virtual void Destroy(uint32_t flags);

    long uiRefCount;  // 08

    void DecRef()
    {
        if (_InterlockedDecrement(&uiRefCount) == 0) {
            Destroy(1);
        }
    }
};

class ItemQueue;

// A block holds 32 item slots followed by the link to the next block.
void BSTObjectArenaScrapAlloc_Deallocate(ItemQueue* queue, void** block);
void BSTObjectArenaScrapAllocBase_dtor(ItemQueue* queue);

class ItemQueue
{
public:
    enum { kBlockItems = 32 };

    uint64_t unk00;     // 00
    void** head;        // 08
    void*** tailLink;   // 10
    void** tail;        // 18
    void** freeBlocks;  // 20
    uint64_t unk28;     // 28
    void** front;       // 30
    uint32_t count;     // 38

    void PopBlock()
    {
        void** next = static_cast<void**>(head[kBlockItems]);
        if (head == tail) {
            unk28 = 0;
            front = 0;
            tailLink = &head;
            tail = 0;
        } else {
            front = next;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, head);
        head = next;
    }

    void BSTObjectArena_dtor_BSNavmesh();
};

void ItemQueue::BSTObjectArena_dtor_BSNavmesh()
{
    while (count != 0) {
        BSNavmesh* item = static_cast<BSNavmesh*>(*front);
        if (item) {
            item->DecRef();
        }
        ++front;
        if (front >= head + kBlockItems) {
            PopBlock();
        }
        --count;
    }
    while (head) {
        PopBlock();
    }
    tail = 0;
    unk28 = 0;
    front = 0;
    tailLink = &head;
    while (freeBlocks) {
        void** next = static_cast<void**>(freeBlocks[kBlockItems]);
        BSTObjectArenaScrapAlloc_Deallocate(this, freeBlocks);
        freeBlocks = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTObjectArena_dtor_BSNavmesh

// @f4 0x1400200d0  bsmain/Setting.h:758
namespace ns_SettingCollectionList_Setting_dtor {
struct SettingCollectionVTable;

struct SettingListNode
{
    Setting* setting;
    SettingListNode* next;
};

struct SettingCollectionList
{
    const SettingCollectionVTable* vtable;
    char fileName[260];
    void* file;
    SettingListNode head;

    void SettingCollectionList_Setting_dtor();
};

extern const SettingCollectionVTable SettingCollectionList_Setting_vftable;
extern const SettingCollectionVTable SettingCollection_Setting_vftable;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSSimpleList_Setting_dtor(SettingListNode* node);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline void DeleteNode(SettingListNode* node)
{
    if (node)
    {
        BSSimpleList_Setting_dtor(node);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, false);
    }
}

__forceinline void ClearList(SettingListNode& head)
{
    while (head.next)
    {
        SettingListNode* next = head.next->next;
        head.next->next = nullptr;
        DeleteNode(head.next);
        head.next = next;
    }
    head.setting = nullptr;
}

void SettingCollectionList::SettingCollectionList_Setting_dtor()
{
    vtable = &SettingCollectionList_Setting_vftable;
    ClearList(head);
    BSSimpleList_Setting_dtor(&head);
    vtable = &SettingCollection_Setting_vftable;
}
}   // namespace ns_SettingCollectionList_Setting_dtor

// @f4 0x1400201a0  bsmain/Setting.h:549
namespace ns_SettingCollectionMap_Setting_dtor {
// src: RTTI ??_7?$SettingCollectionMap@VSetting@@@@6B@
extern char SettingCollectionMap_Setting_vftable[];
// src: RTTI ??_7?$SettingCollection@VSetting@@@@6B@
extern char SettingCollection_Setting_vftable[];
extern "C" void BSTBTreePolicy_dtor_Setting(void*);
struct S { char pad[0x120]; };
void* SettingCollectionMap_Setting_dtor(S* self)
{
    *(void**)self = SettingCollectionMap_Setting_vftable;
    BSTBTreePolicy_dtor_Setting((char*)self + 0x120);
    void* r = SettingCollection_Setting_vftable;
    *(void**)self = r;
    return r;
}
}   // namespace ns_SettingCollectionMap_Setting_dtor

// @f4 0x1400201e0  bsmain/Setting.h:1033
namespace ns_SettingT_GameSettingCollection_dtor {
template<class T> class SettingT { public: virtual void f(); };
struct VT { void* pad[2]; void (*fn)(void*, void*); };
struct Global { VT* vtable; };
extern Global* SettingT_GameSettingCollection_pCollection;
extern "C" void SettingT_GameSettingCollection_InitCollection(void*);
extern "C" void* Setting_dtor(void*);

void* SettingT_GameSettingCollection_dtor(void* self)
{
    ((SettingT<GameSettingCollection>*)self)->SettingT::SettingT();
    SettingT_GameSettingCollection_InitCollection(self);
    Global* g = SettingT_GameSettingCollection_pCollection;
    g->vtable->fn(g, self);
    return Setting_dtor(self);
}
}   // namespace ns_SettingT_GameSettingCollection_dtor

// @f4 0x140020220  bsmain/Setting.h:1033
namespace ns_SettingT_INISettingCollection_dtor {
template<class T> class SettingT { public: virtual void f(); };
struct VT { void* pad[2]; void (*fn)(void*, void*); };
struct Global { VT* vtable; };
extern Global* SettingT_INISettingCollection_pCollection;
extern "C" void SettingT_INISettingCollection_InitCollection(void*);
extern "C" void* Setting_dtor(void*);

void* SettingT_INISettingCollection_dtor(void* self)
{
    ((SettingT<INISettingCollection>*)self)->SettingT::SettingT();
    SettingT_INISettingCollection_InitCollection(self);
    Global* g = SettingT_INISettingCollection_pCollection;
    g->vtable->fn(g, self);
    return Setting_dtor(self);
}
}   // namespace ns_SettingT_INISettingCollection_dtor

// @f4 0x140020260  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hknpBSWorld_dtor_BGSProcedureRange {
class hkClass;

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot(hkReferencedObject*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace ns_hkRefPtr_hknpBSWorld_dtor_BGSProcedureRange

// @f4 0x1400202d0  bscore/BSTObjectArena.h:620
namespace ns_BSTObjectArenaScrapAlloc_dtor {
extern void BSTObjectArenaScrapAllocBase_dtor();

void BSTObjectArenaScrapAlloc_dtor()
{
    BSTObjectArenaScrapAllocBase_dtor();
}
}   // namespace ns_BSTObjectArenaScrapAlloc_dtor

// @f4 0x1400202e0  bscore/BSTScatterTable.h:807
// Does nothing (an empty override or callback).
void BSTScatterTableBase_ConstIterator_dtor_RangeFollowerInfo()
{
}

// @f4 0x1400202f0  bscore/BSTScatterTable.h:807
namespace ns_BSTScatterTableBase_ConstIterator_dtor_RangeLeaderInfo {
// Does nothing (an empty override or callback).
void BSTScatterTableBase_ConstIterator_dtor_RangeLeaderInfo()
{
}
}   // namespace ns_BSTScatterTableBase_ConstIterator_dtor_RangeLeaderInfo

// @f4 0x140020300
namespace ns_SettingCollectionMap_Entry_dtor {
extern "C" void BSFixedString_dtor(void* self);
// src: PC_PDB_2019 0x140020300
void SettingCollectionMap_Entry_dtor(void* self) { BSFixedString_dtor(self); }
}   // namespace ns_SettingCollectionMap_Entry_dtor

// @f4 0x140020310  bscore/bstbtree.h:142
extern "C" void BSFixedString_dtor(void* self);
// src: PC_PDB_2019 0x140020310
void BSTBTreePolicy_EntryAccum_dtor_BSFixedString(void* self) { BSFixedString_dtor(self); }

// @f4 0x140020320
// vtable of FindTriangleForLocationFilter (src: RTTI .?AUFindTriangleForLocationFilter@@)
extern const void* const FindTriangleForLocationFilter_vftable[];

// src: RTTI (constructor of FindTriangleForLocationFilter with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructFindTriangleForLocationFilter(FindTriangleForLocationFilter* object)
{
    object->vtable = FindTriangleForLocationFilter_vftable;
}

// @f4 0x140020330
namespace ns_GameSettingCollection_dtor {
template<class T> class SettingCollectionMap { char pad[0x118]; public: virtual void f() {} };

extern "C" void BSTBTreePolicy_dtor_Setting(void*);

void GameSettingCollection_dtor(SettingCollection<Setting>* self)
{
    ((SettingCollectionMap<Setting>*)self)->SettingCollectionMap<Setting>::SettingCollectionMap();
    BSTBTreePolicy_dtor_Setting((char*)self + 0x120);
    self->SettingCollection<Setting>::SettingCollection();
}
}   // namespace ns_GameSettingCollection_dtor

// @f4 0x1400203b0
namespace ns_RangeLeaderInfo_dtor {
extern "C" void BSTArrayBase_dtor(void*);
extern "C" void BSTArrayHeapAllocator_dtor(void*);

struct Inner {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};
struct RangeLeaderInfo {
    void* pad0;
    Inner FollowersA;
};

void RangeLeaderInfo_dtor(RangeLeaderInfo* self)
{
    Inner* a = &self->FollowersA;
    if (a->alloc.data) {
        a->alloc.Deallocate();
        a->base.size = 0;
    }
    BSTArrayBase_dtor(&a->base.size);
    BSTArrayHeapAllocator_dtor(&a->alloc);
}
}   // namespace ns_RangeLeaderInfo_dtor

// @f4 0x1400203f0
namespace ns_bhkPickData_dtor {
struct hknpBSWorld {
    void** vtbl;
    uint32_t m_memSizeAndRefCount;
};
struct bhkPickData {
    char pad[0xc0];
    hknpBSWorld* spCastWorld;
};

void bhkPickData_dtor(bhkPickData* self)
{
    hknpBSWorld* p = self->spCastWorld;
    if (!p || !*(uint16_t*)((char*)p + 0xa)) {
        self->spCastWorld = nullptr;
        return;
    }
    uint32_t oldv;
    uint32_t desired;
    do {
        oldv = p->m_memSizeAndRefCount;
        desired = oldv ^ (((oldv - 1) ^ oldv) & 0xffff);
    } while (_InterlockedCompareExchange((long*)&p->m_memSizeAndRefCount, desired, oldv) != oldv);
    if ((uint16_t)desired != 0) {
        self->spCastWorld = nullptr;
        return;
    }
    void** vt = p->vtbl;
    ((void (*)(hknpBSWorld*))vt[3])(p);
    self->spCastWorld = nullptr;
}
}   // namespace ns_bhkPickData_dtor

// @f4 0x1400204a0  Havok/physics/physics/collide/query/collector/hknpClosestHitCollector.h:22
namespace ns_hknpClosestHitCollector_operator_delete {
extern "C" {
    extern uint32_t hkMemoryRouter_s_memoryRouter;
    __declspec(dllimport) void* TlsGetValue(uint32_t);
}

struct Obj { void* vtbl; };

void hknpClosestHitCollector_operator_delete(Obj* p)
{
    if (!p) return;
    void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void** mgr = *(void***)((char*)tls + 0x58);
    reinterpret_cast<hkMemoryAllocator*>(mgr)->blockFree(p, 0x90);
}
}   // namespace ns_hknpClosestHitCollector_operator_delete

// @f4 0x1400204e0  Havok/physics/physics/collide/query/collector/hknpCollisionQueryCollector.h:31
namespace ns_hknpCollisionQueryCollector_operator_delete {
extern "C" {
    extern uint32_t hkMemoryRouter_s_memoryRouter;
    __declspec(dllimport) void* TlsGetValue(uint32_t);
}

struct Obj { void* vtbl; };

void hknpCollisionQueryCollector_operator_delete(Obj* p)
{
    if (!p) return;
    void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void** mgr = *(void***)((char*)tls + 0x58);
    reinterpret_cast<hkMemoryAllocator*>(mgr)->blockFree(p, 0x20);
}
}   // namespace ns_hknpCollisionQueryCollector_operator_delete

// @f4 0x140020560  bssystem/BSTSmartPointer.h:175
namespace ns_BSTSmartPointer_operator_assign_BSPathingSolution_BGSProcedureRange {
extern "C" void BSPathingSolution_dtor(void*);
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, int c);

struct Ref { long refs; };
struct Holder { Ref* ptr; };

Holder* BSTSmartPointer_operator_assign_BSPathingSolution_BGSProcedureRange(Holder* self, Ref* apRhs)
{
    Ref* old = self->ptr;
    if (apRhs == old) return self;
    if (apRhs) _InterlockedIncrement(&apRhs->refs);
    self->ptr = apRhs;
    if (!old) return self;
    if (_InterlockedDecrement(&old->refs) != 0) return self;
    BSPathingSolution_dtor(old);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, old, 0);
    return self;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSPathingSolution_BGSProcedureRange

// @f4 0x1400205d0  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_operator_assign_IMovementParameters_BGSProcedureRange {
struct Ref { void** vtbl; long refs; };
struct Holder { Ref* ptr; };
struct Src { Ref* p; };

Holder* BSTSmartPointer_operator_assign_IMovementParameters_BGSProcedureRange(Holder* self, Src* aRhs)
{
    Ref* p = aRhs->p;
    Ref* old = self->ptr;
    if (p == old) return self;
    if (p) _InterlockedIncrement(&p->refs);
    self->ptr = p;
    if (old) {
        long r = _InterlockedDecrement(&old->refs);
        if (r == 0) {
            delete reinterpret_cast<IMovementParameters*>(old);
        }
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_operator_assign_IMovementParameters_BGSProcedureRange

// @f4 0x140020610  bssystem/BSTSmartPointer.h:175
namespace ns_BSTSmartPointer_operator_assign_MovementParameters {
struct Ref { void** vtbl; long refs; };
struct Holder { Ref* ptr; };

Holder* BSTSmartPointer_operator_assign_MovementParameters(Holder* self, Ref* apRhs)
{
    Ref* old = self->ptr;
    if (apRhs == old) return self;
    if (apRhs) _InterlockedIncrement(&apRhs->refs);
    self->ptr = apRhs;
    if (old) {
        long r = _InterlockedDecrement(&old->refs);
        if (r == 0) {
            delete reinterpret_cast<MovementParameters*>(old);
        }
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_operator_assign_MovementParameters

// @f4 0x140020650  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_Actor_operator_assign_BGSProcedureRange {
struct FirstBase {
    virtual void unk00();

    char unk08[0x18];
};

// Reference-counted base; the count keeps its own 10-bit field, so dropping to zero is a masked test.
struct NiRefObject {
    virtual void unk00();
    virtual void release();

    long volatile refCount;    // 0x08

    void ReleaseReference()
    {
        if ((_InterlockedDecrement(&this->refCount) & 0x3ff) != 0)
            return;
        release();
    }
};

struct RefObject : FirstBase, NiRefObject {
};

struct PtrHolder {
    RefObject* ptr;

    PtrHolder* NiPointer_Actor_operator_assign_BGSProcedureRange(RefObject* rhs);
};

PtrHolder* PtrHolder::NiPointer_Actor_operator_assign_BGSProcedureRange(RefObject* apObject)
{
    RefObject* prev = this->ptr;
    if (prev != apObject) {
        if (apObject != 0) {
            _InterlockedIncrement(&apObject->refCount);
        }
        this->ptr = apObject;
        if (prev != 0) {
            prev->ReleaseReference();
        }
    }
    return this;
}
}   // namespace ns_NiPointer_Actor_operator_assign_BGSProcedureRange

// @f4 0x1400206a0  gamebryo/corelibs/nimain/nismartpointer.h:143
namespace ns_NiPointer_TESObjectREFR_operator_assign_BGSProcedureRange {
struct NiRefObject
{
    virtual void unknown000();
    virtual void DeleteThis();
    long m_uiRefCount;
};

struct RefObject
{
    uint8_t unknown000[0x20];
    NiRefObject counted;
};

struct RefPtr
{
    RefObject* object;
};

RefPtr& NiPointer_TESObjectREFR_operator_assign_BGSProcedureRange(RefPtr* self, RefPtr* arPtr)
{
    RefObject* next = arPtr->object;
    RefObject* previous = self->object;
    if (previous != next)
    {
        if (next != NULL)
            _InterlockedIncrement(&next->counted.m_uiRefCount);
        self->object = next;
        if (previous != NULL)
        {
            NiRefObject* oldCounted = &previous->counted;
            long newCount = _InterlockedDecrement(&oldCounted->m_uiRefCount);
            if ((newCount & 0x3ff) == 0)
                oldCounted->DeleteThis();
        }
    }
    return *self;
}
}   // namespace ns_NiPointer_TESObjectREFR_operator_assign_BGSProcedureRange

// @f4 0x1400207e0  bsmain/Setting.h:605
namespace ns_SettingCollectionMap_Entry_operator_assign {
void BSFixedString_operator_assign(void*, void*);

struct Obj { char pad[8]; void* field8; };

Obj* SettingCollectionMap_Entry_operator_assign(Obj* self, Obj* arRhs)
{
    BSFixedString_operator_assign(self, arRhs);
    self->field8 = arRhs->field8;
    return self;
}
}   // namespace ns_SettingCollectionMap_Entry_operator_assign

// @f4 0x140020810  bscore/bstbtree.h:144
namespace ns_BSTBTreePolicy_EntryAccum_operator_assign_Setting {
void BSFixedString_operator_assign(void*, void*);

struct Obj { char pad[8]; void* field8; void* field10; };

Obj* BSTBTreePolicy_EntryAccum_operator_assign_Setting(Obj* self, Obj* arRhs)
{
    BSFixedString_operator_assign(self, arRhs);
    self->field8 = arRhs->field8;
    self->field10 = arRhs->field10;
    return self;
}
}   // namespace ns_BSTBTreePolicy_EntryAccum_operator_assign_Setting

// @f4 0x140020ef0  bscore/bsthashmaputils.h:36
namespace ns_BSContainer_HashMapDeleter_operator_call_RangeFollowerInfo {
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initializationState);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

// src: deallocation of the third argument followed by a constant integer result.
int ReleaseHeapEntry(void*, void*, void* apItem)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apItem, false);
    return BSContainer::Continue;
}
}   // namespace ns_BSContainer_HashMapDeleter_operator_call_RangeFollowerInfo

// @f4 0x140021080
namespace ns_NiPointer_NiAVObject_vector_deleting_dtor {
// src: PC_PDB_2019 0x140021080

extern "C" char MemoryManager_Instance_cbuffer[];        // cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;      // uiinitFence

struct NiAVObject
{
    void** vtbl;
    volatile long m_uiRefCount;
};

template <class T>
struct NiPointer
{
    T* m_pObject;
};

struct NiPointerArrayCookie
{
    int count;
    uint32_t alignment;
};

class MemoryManager
{
protected:
    static void UpdateInitState(char* buf, unsigned int* fence);

public:
    void Deallocate(void* p, bool b);

    static void FreeBlock(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ((MemoryManager*)MemoryManager_Instance_cbuffer)->Deallocate(block, false);
    }
};

static inline void Release(NiAVObject* o)
{
    if (o)
    {
        long r = _InterlockedDecrement(&o->m_uiRefCount);
        if (!r)
        {
            void** vt = o->vtbl;
            ((void (*)(NiAVObject*))vt[1])(o);
        }
    }
}

void* DestroyNiAVObjectPointers(NiPointer<NiAVObject>* self, unsigned int flags)
{
    if (flags & 2)
    {
        NiPointerArrayCookie* header = reinterpret_cast<NiPointerArrayCookie*>(self) - 1;
        int count = header->count;
        NiPointer<NiAVObject>* p = self + count;
        while (--count >= 0)
            Release((--p)->m_pObject);
        if (flags & 1)
            MemoryManager::FreeBlock(header);
        return header;
    }
    Release(self->m_pObject);
    if (flags & 1)
        MemoryManager::FreeBlock(self);
    return self;
}
}   // namespace ns_NiPointer_NiAVObject_vector_deleting_dtor

// @f4 0x140021180
#pragma push_macro("IBST_CREATOR_DECLARED")
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureRange {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef IBST_CREATOR_DECLARED
#define IBST_CREATOR_DECLARED
template<class Product>
class IBSTCreator {
public:
    virtual ~IBSTCreator() {}
};
#endif

IBSTCreator<IProcedure>* AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureRange(IBSTCreator<IProcedure>* object, unsigned int flags)
{
    object->IBSTCreator<IProcedure>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureRange
#pragma pop_macro("IBST_CREATOR_DECLARED")

// @f4 0x1400211d0
#pragma push_macro("IBST_CREATOR_DECLARED")
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureRange {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef IBST_CREATOR_DECLARED
#define IBST_CREATOR_DECLARED
template<class Product>
class IBSTCreator {
public:
    virtual ~IBSTCreator() {}
};
#endif

IBSTCreator<IProcedure>* AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureRange(IBSTCreator<IProcedure>* object, unsigned int flags)
{
    object->IBSTCreator<IProcedure>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureRange
#pragma pop_macro("IBST_CREATOR_DECLARED")

// @f4 0x140021220
#pragma push_macro("IPackageDataTypeCheck_DESTRUCTOR_DECLARED")
namespace ns_BGSPackageDataTypeCheck_scalar_deleting_dtor_BGSPackageDataInt {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef IPackageDataTypeCheck_DESTRUCTOR_DECLARED
#define IPackageDataTypeCheck_DESTRUCTOR_DECLARED
class IPackageDataTypeCheck {
public:
    virtual ~IPackageDataTypeCheck() {}
};
#endif

IPackageDataTypeCheck* BGSPackageDataTypeCheck_scalar_deleting_dtor_BGSPackageDataInt(IPackageDataTypeCheck* object, unsigned int flags)
{
    object->IPackageDataTypeCheck::~IPackageDataTypeCheck();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BGSPackageDataTypeCheck_scalar_deleting_dtor_BGSPackageDataInt
#pragma pop_macro("IPackageDataTypeCheck_DESTRUCTOR_DECLARED")

// @f4 0x140021270
namespace ns_BGSProcedureTyped_scalar_deleting_dtor_kProcedureRangeParamTypes {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BGSProcedureBase_dtor(void* object);

void* BGSProcedureTyped_scalar_deleting_dtor_kProcedureRangeParamTypes(void* object, unsigned int flags)
{
    BGSProcedureBase_dtor(object);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BGSProcedureTyped_scalar_deleting_dtor_kProcedureRangeParamTypes

// @f4 0x1400212d0
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSProcedureRangeExecState {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState() {}
};
#endif

IProcedureTreeExecState* BGSTypedItem_scalar_deleting_dtor_BGSProcedureRangeExecState(IProcedureTreeExecState* object, unsigned int flags)
{
    object->IProcedureTreeExecState::~IProcedureTreeExecState();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSProcedureRangeExecState
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x140021320
namespace ns_BSSimpleList_Setting_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void MemoryManager_Deallocate(BSSpinLock*, void*, int);
extern void BSSimpleList_Setting_RemoveAll(void*, int, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* vtbl;             // +0x00 (unused here; shape-compatible)

    Cls* BSSimpleList_Setting_scalar_deleting_dtor(int flags);
};

Cls* Cls::BSSimpleList_Setting_scalar_deleting_dtor(int flags)
{
    BSSimpleList_Setting_RemoveAll(this, 0, 0);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_BSSimpleList_Setting_scalar_deleting_dtor

// @f4 0x140021380
namespace ns_BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSTArrayBase_IAllocatorFunctor_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSTArrayBase_IAllocatorFunctor_vftable;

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
}   // namespace ns_BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_scalar_deleting_dtor

// @f4 0x1400213d0
#pragma push_macro("IBST_CREATOR_DECLARED")
namespace ns_BSTDerivedCreator_BGSProcedureRange_IProcedure_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef IBST_CREATOR_DECLARED
#define IBST_CREATOR_DECLARED
template<class Product>
class IBSTCreator {
public:
    virtual ~IBSTCreator() {}
};
#endif

IBSTCreator<IProcedure>* BSTDerivedCreator_BGSProcedureRange_IProcedure_scalar_deleting_dtor(IBSTCreator<IProcedure>* object, unsigned int flags)
{
    object->IBSTCreator<IProcedure>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_BGSProcedureRange_IProcedure_scalar_deleting_dtor
#pragma pop_macro("IBST_CREATOR_DECLARED")

// @f4 0x140021420
namespace ns_BSTEventSink_MovementMessageUpdateRequestImmediate_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSTEventSink_MovementMessageUpdateRequestImmediate_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTEventSink_MovementMessageUpdateRequestImmediate_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSTEventSink_MovementMessageUpdateRequestImmediate_vftable;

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
}   // namespace ns_BSTEventSink_MovementMessageUpdateRequestImmediate_scalar_deleting_dtor

// @f4 0x140021470
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_RangeFollowerInfo {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>, RangeFollowerInfo*>: one slot of the hash table.
struct BSPointerHandleActorBSUntypedPointerHandle215RangeFollowerInfoEntry {
    uint32_t key;
    void* value;
    BSPointerHandleActorBSUntypedPointerHandle215RangeFollowerInfoEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    BSPointerHandleActorBSUntypedPointerHandle215RangeFollowerInfoEntry* BSTScatterTableEntry_scalar_deleting_dtor_RangeFollowerInfo(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
BSPointerHandleActorBSUntypedPointerHandle215RangeFollowerInfoEntry* BSPointerHandleActorBSUntypedPointerHandle215RangeFollowerInfoEntry::BSTScatterTableEntry_scalar_deleting_dtor_RangeFollowerInfo(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_RangeFollowerInfo

// @f4 0x1400214c0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_RangeLeaderInfo {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>, RangeLeaderInfo*>: one slot of the hash table.
struct BSPointerHandleActorBSUntypedPointerHandle215RangeLeaderInfoEntry {
    uint32_t key;
    void* value;
    BSPointerHandleActorBSUntypedPointerHandle215RangeLeaderInfoEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    BSPointerHandleActorBSUntypedPointerHandle215RangeLeaderInfoEntry* BSTScatterTableEntry_scalar_deleting_dtor_RangeLeaderInfo(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
BSPointerHandleActorBSUntypedPointerHandle215RangeLeaderInfoEntry* BSPointerHandleActorBSUntypedPointerHandle215RangeLeaderInfoEntry::BSTScatterTableEntry_scalar_deleting_dtor_RangeLeaderInfo(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_RangeLeaderInfo

// @f4 0x140021510
namespace ns_BSTSmartPointer_scalar_deleting_dtor_BSNavmesh {
// Destroys a holder of one counted reference (releasing it) and, when bit 0 of the flags is set, frees the holder to
// the game heap; returns the holder.

class BSNavmesh
{
public:
	virtual void* DeleteThis(uint32_t a_flags);  // slot 0: deleting destructor

	long uiRefCount;  // 08
};

struct MemoryManager
{
	void MemoryManager_UpdateInitState(int32_t* a_state);
	void MemoryManager_Deallocate(void* a_memory, bool a_aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

struct RefHolder
{
	RefHolder* BSTSmartPointer_scalar_deleting_dtor_BSNavmesh(uint32_t a_flags);

	BSNavmesh* object;  // 00
};

RefHolder* RefHolder::BSTSmartPointer_scalar_deleting_dtor_BSNavmesh(uint32_t a_flags)
{
	BSNavmesh* held = object;
	if (held && _InterlockedDecrement(&held->uiRefCount) == 0)
		held->DeleteThis(1);
	if (a_flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.MemoryManager_Deallocate(this, false);
	}
	return this;
}
}   // namespace ns_BSTSmartPointer_scalar_deleting_dtor_BSNavmesh

// @f4 0x140021580
namespace ns_SettingCollection_Setting_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char SettingCollection_Setting_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* SettingCollection_Setting_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &SettingCollection_Setting_vftable;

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
}   // namespace ns_SettingCollection_Setting_scalar_deleting_dtor

// @f4 0x1400215d0
namespace ns_SettingCollectionList_Setting_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void SettingCollectionList_Setting_dtor(void* object);

void* SettingCollectionList_Setting_scalar_deleting_dtor(void* object, unsigned int flags)
{
    SettingCollectionList_Setting_dtor(object);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_SettingCollectionList_Setting_scalar_deleting_dtor

// @f4 0x140021630
namespace ns_SettingCollectionMap_Setting_scalar_deleting_dtor {
extern "C" {
void BSTBTreePolicy_dtor_Setting(void* self);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, int c);
}

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];

template<class T> class SettingCollectionMap { public: virtual void f(); };

void* SettingCollectionMap_Setting_scalar_deleting_dtor(void* self, int flag)
{
    ((SettingCollectionMap<Setting>*)self)->SettingCollectionMap<Setting>::SettingCollectionMap();
    BSTBTreePolicy_dtor_Setting((char*)self + 0x120);
    ((SettingCollection<Setting>*)self)->SettingCollection<Setting>::SettingCollection();
    if (flag & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_SettingCollectionMap_Setting_scalar_deleting_dtor

// @f4 0x1400216b0
namespace ns_SettingT_GameSettingCollection_scalar_deleting_dtor {
extern "C" {
void SettingT_GameSettingCollection_InitCollection(void* self);
void Setting_dtor(void* self);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, int c);
}

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];

template<class T> class SettingT { public: virtual void f(); virtual void g(); virtual void h(); };

struct VT { void* pad[2]; void (*fn)(void*, void*); };
struct Global { VT* vtable; };
extern Global* SettingT_GameSettingCollection_pCollection;

void* SettingT_GameSettingCollection_scalar_deleting_dtor(void* self, int flag)
{
    ((SettingT<GameSettingCollection>*)self)->SettingT::SettingT();
    SettingT_GameSettingCollection_InitCollection(self);
    Global* g = SettingT_GameSettingCollection_pCollection;
    g->vtable->fn(g, self);
    Setting_dtor(self);
    if (flag & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_SettingT_GameSettingCollection_scalar_deleting_dtor

// @f4 0x140021730
namespace ns_SettingT_INISettingCollection_scalar_deleting_dtor {
extern "C" {
void SettingT_INISettingCollection_InitCollection(void* self);
void Setting_dtor(void* self);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, int c);
}

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];

template<class T> class SettingT { public: virtual void f(); virtual void g(); virtual void h(); };

struct VT { void* pad[2]; void (*fn)(void*, void*); };
struct Global { VT* vtable; };
extern Global* SettingT_INISettingCollection_pCollection;

void* SettingT_INISettingCollection_scalar_deleting_dtor(void* self, int flag)
{
    ((SettingT<INISettingCollection>*)self)->SettingT::SettingT();
    SettingT_INISettingCollection_InitCollection(self);
    Global* g = SettingT_INISettingCollection_pCollection;
    g->vtable->fn(g, self);
    Setting_dtor(self);
    if (flag & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_SettingT_INISettingCollection_scalar_deleting_dtor

// @f4 0x1400217b0
namespace ns_BGSProcedureRange_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void BGSProcedureBase_dtor(void* object);

// src: RTTI (BGSProcedureRange, vtable slot 0 is its scalar deleting destructor)
class BGSProcedureRange
{
public:
	virtual ~BGSProcedureRange() { BGSProcedureBase_dtor(this); }

	void* BGSProcedureRange_scalar_deleting_dtor(unsigned int flags);
};

void* BGSProcedureRange::BGSProcedureRange_scalar_deleting_dtor(unsigned int flags)
{
	this->BGSProcedureRange::~BGSProcedureRange();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BGSProcedureRange_scalar_deleting_dtor

// @f4 0x140021810
namespace ns_BGSProcedureRangeExecState_scalar_deleting_dtor {
class BGSProcedureRangeExecState {
public:
    void* BGSProcedureRangeExecState_scalar_deleting_dtor(unsigned int flags);
};

extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BGSProcedureRangeExecState_dtor(void* object);

void* BGSProcedureRangeExecState::BGSProcedureRangeExecState_scalar_deleting_dtor(unsigned int flags)
{
    BGSProcedureRangeExecState_dtor(this);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BGSProcedureRangeExecState_scalar_deleting_dtor

// @f4 0x140021870
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSFixedString_dtor(void* object);

void* SettingCollectionMap_Entry_scalar_deleting_dtor(void* object, unsigned int flags)
{
    BSFixedString_dtor(object);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}

// @f4 0x1400218d0
namespace ns_GameSettingCollection_scalar_deleting_dtor {
extern "C" {
void BSTBTreePolicy_dtor_Setting(void* self);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, int c);
}

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];

template<class T> class SettingCollectionMap { public: virtual void f(); };

void* GameSettingCollection_scalar_deleting_dtor(void* self, int flag)
{
    ((SettingCollectionMap<Setting>*)self)->SettingCollectionMap<Setting>::SettingCollectionMap();
    BSTBTreePolicy_dtor_Setting((char*)self + 0x120);
    ((SettingCollection<Setting>*)self)->SettingCollection<Setting>::SettingCollection();
    if (flag & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_GameSettingCollection_scalar_deleting_dtor

// @f4 0x140021950
#pragma push_macro("IMovementParameters_DESTRUCTOR_DECLARED")
namespace ns_IMovementParameters_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef IMovementParameters_DESTRUCTOR_DECLARED
#define IMovementParameters_DESTRUCTOR_DECLARED
class IMovementParameters {
public:
    virtual ~IMovementParameters() {}
};
#endif

IMovementParameters* IMovementParameters_scalar_deleting_dtor(IMovementParameters* object, unsigned int flags)
{
    object->IMovementParameters::~IMovementParameters();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_IMovementParameters_scalar_deleting_dtor
#pragma pop_macro("IMovementParameters_DESTRUCTOR_DECLARED")

// @f4 0x1400219a0
namespace ns_INISettingCollection_scalar_deleting_dtor {
class INISettingCollection {
public:
    void* INISettingCollection_scalar_deleting_dtor(unsigned int flags);
};

extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void SettingCollectionList_Setting_dtor(void* object);

void* INISettingCollection::INISettingCollection_scalar_deleting_dtor(unsigned int flags)
{
    SettingCollectionList_Setting_dtor(this);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_INISettingCollection_scalar_deleting_dtor

// @f4 0x140021a00
#pragma push_macro("IMovementParameters_DESTRUCTOR_DECLARED")
namespace ns_MovementParameters_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef IMovementParameters_DESTRUCTOR_DECLARED
#define IMovementParameters_DESTRUCTOR_DECLARED
class IMovementParameters {
public:
    virtual ~IMovementParameters() {}
};
#endif

IMovementParameters* MovementParameters_scalar_deleting_dtor(IMovementParameters* object, unsigned int flags)
{
    object->IMovementParameters::~IMovementParameters();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_MovementParameters_scalar_deleting_dtor
#pragma pop_macro("IMovementParameters_DESTRUCTOR_DECLARED")

// @f4 0x140021a50
namespace ns_RangeLeaderInfo_scalar_deleting_dtor {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// Stand-ins for destructors that have no shared declaration yet.
class BSTArrayHeapAllocator_dtor_ : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_dtor_() throw();
};

struct BSTArrayBase_dtor_ : public BSTArrayBase
{
    ~BSTArrayBase_dtor_() throw();
};

template <class T>
class LocalBSTArray : public BSTArrayHeapAllocator_dtor_, public BSTArrayBase_dtor_
{
public:
    ~LocalBSTArray() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

class Holder
{
public:
    void* RangeLeaderInfo_scalar_deleting_dtor(uint32_t flags);

    static void operator delete(void* memory) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
    }

    void* unknown00;                    // 0x00
    LocalBSTArray<void*> items;    // 0x08
};

void* Holder::RangeLeaderInfo_scalar_deleting_dtor(uint32_t flags)
{
    this->Holder::~Holder();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_RangeLeaderInfo_scalar_deleting_dtor

// @f4 0x140021ae0
namespace ns_Setting_scalar_deleting_dtor {
class Setting {
public:
    void* Setting_scalar_deleting_dtor(unsigned int flags);
};

extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void Setting_dtor(void* object);

void* Setting::Setting_scalar_deleting_dtor(unsigned int flags)
{
    Setting_dtor(this);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_Setting_scalar_deleting_dtor

// @f4 0x140021b40
namespace ns_hkBaseObject_scalar_deleting_dtor {
struct hkBaseObject;

struct hkBaseObject
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

hkBaseObject* hkBaseObject_scalar_deleting_dtor(hkBaseObject* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return apArg1;
}
}   // namespace ns_hkBaseObject_scalar_deleting_dtor

// @f4 0x140021b50
namespace ns_hknpClosestHitCollector_scalar_deleting_dtor {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t hkBaseObject_vftable[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hknpClosestHitCollector_scalar_deleting_dtor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(hkBaseObject_vftable);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x90));
  }
  return argument1;
}
}   // namespace ns_hknpClosestHitCollector_scalar_deleting_dtor

// @f4 0x140021b90
namespace ns_hknpCollisionQueryCollector_scalar_deleting_dtor {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t hkBaseObject_vftable[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hknpCollisionQueryCollector_scalar_deleting_dtor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(hkBaseObject_vftable);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x20));
  }
  return argument1;
}
}   // namespace ns_hknpCollisionQueryCollector_scalar_deleting_dtor

// @f4 0x140021bd0  bscore/newoverloads.inl:125
namespace ns_operator_delete_array {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void operator_delete_array(void* apPtr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apPtr, false);
}
}   // namespace ns_operator_delete_array

// @f4 0x140022110  bscore/BSSimpleList.inl:93
namespace ns_BSSimpleList_Setting_AddHead {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool zeroed);
void MemoryManager_UpdateInitState(void* heap, int* guard);

// Pushes the current value of the head onto the chain when the head holds one, then stores the new value.
void BSSimpleList_Setting_AddHead(ValueChainNode* head, void** item, ValueChainNode* (*apAllocateFn)(void* value, void* apArg),
                   void* apArg)
{
    void* value = *item;
    if (value == 0) {
        return;
    }
    if (head->value == 0) {
        head->value = value;
        return;
    }
    ValueChainNode* node;
    if (apAllocateFn != 0) {
        node = apAllocateFn(head->value, apArg);
    } else {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(ValueChainNode), 0, false);
        node = memory ? new (memory) ValueChainNode(head->value) : 0;
    }
    node->next = head->next;
    head->next = node;
    head->value = *item;
}
}   // namespace ns_BSSimpleList_Setting_AddHead

// @f4 0x140022270  bscore/bstbtree.h:151
namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_Setting {
extern "C" {
    void BSFixedString_dtor();
    __declspec(dllimport) int memcpy_s(void* dest, uint64_t destSize, const void* src, uint64_t count);
}

void BSTBTreePolicy_EntryAccum_AdoptNodeEntry_Setting(char* dst, char* apNode, uint32_t auiIndex)
{
    BSFixedString_dtor();
    memcpy_s(dst, 0x10, apNode + (uint64_t)auiIndex * 16, 0x10);
    uint32_t idx = auiIndex + 1;
    *(uint64_t*)(dst + 0x10) = *(uint64_t*)(apNode + (uint64_t)idx * 8 + 0x40);
}
}   // namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_Setting

// @f4 0x1400222d0  bscore/BSTArray.h:838
namespace ns_BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_Allocate {
class PinnedArrayAllocator;
void BSTArrayHeapAllocator_Allocate(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_Allocate();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_Allocate()
{
    BSTArrayHeapAllocator_Allocate(allocator);
}
}   // namespace ns_BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_Allocate

// @f4 0x1400222e0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_RangeFollowerInfo {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>, RangeFollowerInfo*>: one slot of the hash table.
struct BSPointerHandleActorBSUntypedPointerHandle215RangeFollowerInfoEntry {
    uint32_t key;
    void* value;
    BSPointerHandleActorBSUntypedPointerHandle215RangeFollowerInfoEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>, RangeFollowerInfo*>>
struct BSPointerHandleActorBSUntypedPointerHandle215RangeFollowerInfoEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_RangeFollowerInfo(uint32_t count);
};

// Allocates the entry block for count entries.
void* BSPointerHandleActorBSUntypedPointerHandle215RangeFollowerInfoEntryAllocator::BSTScatterTableHeapAllocator_Allocate_RangeFollowerInfo(uint32_t auiCount)
{
    return GetMemoryManager().MemoryManager_Allocate(auiCount * sizeof(BSPointerHandleActorBSUntypedPointerHandle215RangeFollowerInfoEntry), 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_RangeFollowerInfo

// @f4 0x140022330  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_RangeLeaderInfo {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>, RangeLeaderInfo*>: one slot of the hash table.
struct BSPointerHandleActorBSUntypedPointerHandle215RangeLeaderInfoEntry {
    uint32_t key;
    void* value;
    BSPointerHandleActorBSUntypedPointerHandle215RangeLeaderInfoEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>, RangeLeaderInfo*>>
struct BSPointerHandleActorBSUntypedPointerHandle215RangeLeaderInfoEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_RangeLeaderInfo(uint32_t count);
};

// Allocates the entry block for count entries.
void* BSPointerHandleActorBSUntypedPointerHandle215RangeLeaderInfoEntryAllocator::BSTScatterTableHeapAllocator_Allocate_RangeLeaderInfo(uint32_t auiCount)
{
    return GetMemoryManager().MemoryManager_Allocate(auiCount * sizeof(BSPointerHandleActorBSUntypedPointerHandle215RangeLeaderInfoEntry), 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_RangeLeaderInfo

// @f4 0x1400224a0  bscore/BSTObjectArena.h:554
namespace ns_BSTObjectArena_Begin_BSNavmesh {
// Returns the read position of a paged buffer: at the end of the current page, the start of the next page when
// there is one; otherwise the current position with its owner.

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0x100 && page->next)
            where = page->next->data;
        return where;
    }

    Position BSTObjectArena_Begin_BSNavmesh() const;

    unsigned char unknown000[8];
    void* owner;
    unsigned char unknown010[8];
    Page* page;
    unsigned char unknown020[8];
    unsigned char* start;
    unsigned char* current;
};

Position PagedBuffer::BSTObjectArena_Begin_BSNavmesh() const
{
    return current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
}
}   // namespace ns_BSTObjectArena_Begin_BSNavmesh

// @f4 0x1400225e0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BGSProcedureRangeExecState {
struct BGSProcedureRangeExecState_WaypointRecord;  // BGSProcedureRangeExecState::WaypointRecord

// BSTArray<BGSProcedureRangeExecState::WaypointRecord, BSTArrayHeapAllocator>
struct BGSProcedureRangeExecState_WaypointRecordArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSProcedureRangeExecState_WaypointRecordArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BGSProcedureRangeExecState

// @f4 0x140022610  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BGSProcedureRange {
struct BSPointerHandleActorBSUntypedPointerHandle215;  // BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>

// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>, BSTArrayHeapAllocator>
struct BSPointerHandleActorBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSPointerHandleActorBSUntypedPointerHandle215Array::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BGSProcedureRange

// @f4 0x140022640  bscore/BSTObjectArena.h:367

struct DequeEntry {
    RefObject* object;

    ~DequeEntry() throw() {
        RefObject* o = object;
        if (o && _InterlockedDecrement(&o->refCount) == 0)
            delete o;
    }
};

struct DequeBlock {
    DequeEntry entries[32];
    DequeBlock* next;
};

// Paged deque of entries (blocks of 32, spare blocks kept for reuse).
struct BlockDeque {
    typedef DequeBlock Block;

    void* allocator;
    Block* firstBlock;          // 0x08
    Block** lastLink;           // 0x10
    Block* lastBlock;           // 0x18
    Block* spareBlocks;         // 0x20
    DequeEntry* back; // 0x28
    DequeEntry* front;// 0x30
    uint32_t count;             // 0x38

    void BSTObjectArenaScrapAlloc_Deallocate(Block* block) throw();
    void BSTObjectArena_Clear_BSNavmesh(bool release);
};

void BlockDeque::BSTObjectArena_Clear_BSNavmesh(bool release) {
    while (count != 0) {
        front->~DequeEntry();
        Block* first = firstBlock;
        ++front;
        if (front >= first->entries + 32) {
            Block* next = first->next;
            if (first == lastBlock) {
                back = 0;
                front = 0;
                lastLink = &firstBlock;
                lastBlock = 0;
            } else {
                front = next->entries;
            }
            if (release) {
                BSTObjectArenaScrapAlloc_Deallocate(first);
            } else {
                first->next = spareBlocks;
                spareBlocks = firstBlock;
            }
            firstBlock = next;
        }
        --count;
    }

    while (firstBlock != 0) {
        Block* next = firstBlock->next;
        if (firstBlock == lastBlock) {
            back = 0;
            front = 0;
            lastLink = &firstBlock;
            lastBlock = 0;
        } else {
            front = next->entries;
        }
        if (release) {
            BSTObjectArenaScrapAlloc_Deallocate(firstBlock);
        } else {
            firstBlock->next = spareBlocks;
            spareBlocks = firstBlock;
        }
        firstBlock = next;
    }

    lastBlock = 0;
    back = 0;
    front = 0;
    lastLink = &firstBlock;
    if (release) {
        while (spareBlocks != 0) {
            Block* next = spareBlocks->next;
            BSTObjectArenaScrapAlloc_Deallocate(spareBlocks);
            spareBlocks = next;
        }
    }
}

// @f4 0x1400227d0  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_BSNavmesh {
extern "C" {
    void BSTObjectArena_RemoveHeadPage_BSNavmesh(void* self, uint32_t b);
}

struct S {
    uint64_t f0;
    uint64_t base;
    char pad[0x20];
    uint64_t cur;
    uint32_t count;
};

void BSTObjectArena_ClearFront_BSNavmesh(S* self, uint8_t abFreeMemory)
{
    void* p = *(void**)self->cur;
    if (p) {
        if (_InterlockedDecrement((long*)((char*)p + 8)) == 0) {
            delete reinterpret_cast<BSNavmesh*>(p);
        }
    }
    uint64_t limit = self->base + 0x100;
    self->cur += 8;
    if (self->cur >= limit) BSTObjectArena_RemoveHeadPage_BSNavmesh(self, abFreeMemory);
    self->count--;
}
}   // namespace ns_BSTObjectArena_ClearFront_BSNavmesh

// @f4 0x140022830  bscore/bstbtree.h:401
namespace ns_BSTBTreePolicy_ClearImpl_Setting {
extern "C" {
    void BSTBTreePolicy_ClearNode_Setting(void*, void*, void*, bool);
    void BSTObjectArenaHeapAlloc_Deallocate(void*, void*);
}

struct Node {
    char pad[0x40];
    Node* next;
};

struct S {
    uint32_t f0;
    char pad[4];
    Node* list;
    Node* head;
};

void BSTBTreePolicy_ClearImpl_Setting(S* self, bool flag)
{
    char tmp;
    BSTBTreePolicy_ClearNode_Setting(self, &self->list, &tmp, flag);
    if (flag) {
        Node* p = self->head;
        while (p) {
            Node* cur = p;
            p = p->next;
            BSTObjectArenaHeapAlloc_Deallocate(self, cur);
        }
    }
    self->f0 = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearImpl_Setting

// @f4 0x140022890  bsmain/Setting.h:378
namespace ns_SettingCollection_Setting_Close {
class Setting;
template <class T> class SettingCollection;

// src: RTTI and CommonLibF4, SettingCollection<Setting>::Close, slot 6.
extern "C" bool SettingCollection_Setting_Close(SettingCollection<Setting>*)
{
    return true;
}
}   // namespace ns_SettingCollection_Setting_Close

// @f4 0x1400228a0  bscore/BSTArray.inl:1313
// Does nothing (an empty override or callback).
void BSTArray_ConstructDefaultItems_BGSProcedureRangeExecState()
{
}

// @f4 0x1400228b0  bscore/BSTArray.inl:1313
namespace ns_BSTArray_ConstructDefaultItems_Actor {
// src: Fallout 4 1.10.163 disassembly
void InitializeArrayItems(BSTArrayHeapAllocator* allocator, uint32_t aiStartIndex, uint32_t aiCount)
{
    uint32_t* item = static_cast<uint32_t*>(allocator->data) + aiStartIndex;
    if (aiCount != 0) {
        uint64_t remaining = aiCount;
        do {
            if (item)
                *item = 0;
            ++item;
        } while (--remaining != 0);
    }
}
}   // namespace ns_BSTArray_ConstructDefaultItems_Actor

// @f4 0x1400228e0  bscore/BSTScatterTable.h:209
void BSTScatterTableKernel_ConstructEntry_RangeFollowerInfo(void* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    if (apArg1 != nullptr)
    {
        int value = *(int*)apArg3;
        *(int*)apArg1 = value;

        void* ptr1 = *(void**)apArg4;
        *(void**)((uint8_t*)apArg1 + 8) = ptr1;
        *(void**)((uint8_t*)apArg1 + 0x10) = apArg2;
    }
}

// @f4 0x140022900  bscore/BSTScatterTable.h:209
void BSTScatterTableKernel_ConstructEntry_RangeLeaderInfo(void* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    if (apArg1 != nullptr)
    {
        int value = *(int*)apArg3;
        *(int*)apArg1 = value;

        void* ptr1 = *(void**)apArg4;
        *(void**)((uint8_t*)apArg1 + 8) = ptr1;
        *(void**)((uint8_t*)apArg1 + 0x10) = apArg2;
    }
}

// @f4 0x1400229c0  bsmain/bspointerhandlemanager.h:269
namespace ns_BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

struct VolU32 {
    volatile uint32_t v;
};

struct HandleEntry {
    union {
        uint32_t uiEntryBits;
        struct {
            uint32_t uiNextFree : 21;
            uint32_t uiAge : 5;
            uint32_t bInUse : 1;
        };
    };
    uint32_t pad04;
    void* pObject;

    uint32_t GetAge() const { return uiAge << 21; }
    uint32_t GetNextFree() const { return uiEntryBits & 0x1FFFFFu; }
    void SetInUse() {
        uiEntryBits = (((uiEntryBits + 0x200000u) & 0x3E00000u) | (uiEntryBits & 0xFC1FFFFFu)) | 0x04000000u;
    }
};

struct BSHandleRefObject {
    uint8_t pad00[0x08];
    uint32_t uiRefCount;

    bool IsHandleValid() const { return ((uiRefCount >> 10) & 1) != 0; }
    uint32_t GetHandleEntryIndex() const { return uiRefCount >> 11; }
    void SetHandleEntryIndex(uint32_t idx) {
        uiRefCount &= 0x3FFu;
        uiRefCount |= (idx << 11) | 0x400u;
    }
};

struct Actor {
    uint8_t pad00[0x20];
    BSHandleRefObject kRefObj;
};

struct BSPointerHandle {
    uint32_t uiHandle;
    BSPointerHandle() : uiHandle(0) {}
    BSPointerHandle(uint32_t idx, uint32_t age) : uiHandle(idx | age) {}
    bool operator==(const BSPointerHandle& rhs) const { return uiHandle == rhs.uiHandle; }
    bool operator!=(const BSPointerHandle& rhs) const { return uiHandle != rhs.uiHandle; }
};

extern "C" {
extern VolU32 BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListHead;
extern uint32_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListTail;
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
extern BSPointerHandle BSUntypedPointerHandle_21_5_hNull;
void __fastcall BSReadWriteLock_LockForWrite(void* lock);
void __fastcall BSReadWriteLock_UnlockWrite(void* lock);
void __fastcall NiPointer_BSHandleRefObject_operator_assign(void** dst, BSHandleRefObject* obj);
}

__forceinline BSPointerHandle GetHandle(Actor* apObject) {
    BSPointerHandle h;
    if (apObject->kRefObj.IsHandleValid()) {
        uint32_t idx = apObject->kRefObj.GetHandleEntryIndex();
        h.uiHandle = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[idx].GetAge() | idx;
    }
    return h;
}

// Acquires or allocates a managed pointer handle for the target handle-ref object.
// src: PC_PDB_2019 0x1400229c0
BSPointerHandle __fastcall CreateHandle(Actor* apPtr) {
    BSPointerHandle outHandle;
    if (apPtr) {
        outHandle = GetHandle(apPtr);
        if (outHandle == BSUntypedPointerHandle_21_5_hNull) {
            BSReadWriteLock_LockForWrite(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);

            outHandle = GetHandle(apPtr);
            if (outHandle == BSUntypedPointerHandle_21_5_hNull) {
                if (BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListHead.v == 0xFFFFFFFFu) {
                    outHandle.uiHandle = 0;
                } else {
                    HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListHead.v];
                    entry.SetInUse();
                    uint32_t age = entry.GetAge();
                    outHandle.uiHandle = BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListHead.v | age;
                    NiPointer_BSHandleRefObject_operator_assign(&entry.pObject, &apPtr->kRefObj);
                    apPtr->kRefObj.SetHandleEntryIndex(BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListHead.v);
                    uint32_t nextFree = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListHead.v].GetNextFree();
                    if (nextFree == BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListHead.v) {
                        BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListHead.v = 0xFFFFFFFFu;
                        BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListTail = 0xFFFFFFFFu;
                    } else {
                        BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListHead.v = nextFree;
                    }
                }
            }

            BSReadWriteLock_UnlockWrite(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
        }
    }
    return outHandle;
}
}   // namespace ns_BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle

// @f4 0x140022be0  bscore/BSTArray.h:847
namespace ns_BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_Deallocate {
void BSTArrayHeapAllocator_Deallocate(void*);

struct Object
{
    uint64_t pad0;
    void* vtable;
};

void BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_Deallocate(Object* apObject)
{
    BSTArrayHeapAllocator_Deallocate(apObject->vtable);
}
}   // namespace ns_BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_Deallocate

// @f4 0x140022bf0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_RangeFollowerInfo {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


void BSTScatterTableHeapAllocator_Deallocate_RangeFollowerInfo(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_RangeFollowerInfo

// @f4 0x140022c30  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_RangeLeaderInfo {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


void BSTScatterTableHeapAllocator_Deallocate_RangeLeaderInfo(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_RangeLeaderInfo

// @f4 0x140022c70  bscore/bstbtree.h:1122
namespace ns_BSTBTreePolicy_DeleteNode_Setting {
void BSTObjectArenaHeapAlloc_Deallocate(void* self);

struct Node {
    int f0;
    int count;
    char pad[8];
    Node* head;
    char pad2[0x28];
    void* f40;
    char pad3[0x20];
    int f68;
};

void BSTBTreePolicy_DeleteNode_Setting(Node* self, Node* apNode, bool abFreeMemory)
{
    if (abFreeMemory) {
        BSTObjectArenaHeapAlloc_Deallocate(self);
        self->count -= 4;
    } else {
        Node* old = self->head;
        apNode->f68 = 0;
        apNode->f40 = old;
        self->head = apNode;
    }
}
}   // namespace ns_BSTBTreePolicy_DeleteNode_Setting

// @f4 0x140022cb0  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_BGSProcedureRange_IProcedure_Destroy {
class BGSProcedureRangeCreator
{
public:
    void BSTDerivedCreator_BGSProcedureRange_IProcedure_Destroy(BGSProcedureRange* procedure);
};

void BGSProcedureRangeCreator::BSTDerivedCreator_BGSProcedureRange_IProcedure_Destroy(BGSProcedureRange* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_BGSProcedureRange_IProcedure_Destroy

// @f4 0x140022cd0  bscore/BSTScatterTable.h:211
void BSTScatterTableKernel_DestructEntry_RangeFollowerInfo(void* rcx)
{
    *(void**)((char*)rcx + 0x10) = nullptr;
}

// @f4 0x140022ce0  bscore/BSTScatterTable.h:211
namespace ns_BSTScatterTableKernel_DestructEntry_RangeLeaderInfo {
void BSTScatterTableKernel_DestructEntry_RangeLeaderInfo(void* apEntry)
{
    *(void**)((char*)apEntry + 0x10) = nullptr;
}
}   // namespace ns_BSTScatterTableKernel_DestructEntry_RangeLeaderInfo

// @f4 0x140022cf0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_MovementMessageUpdateRequestImmediate()
{
}

// @f4 0x140022d00  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_BGSProcedureRangeExecState {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_BGSProcedureRangeExecState()
{
}
}   // namespace ns_BSTArray_DestructItems_BGSProcedureRangeExecState

// @f4 0x140022d10  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_BGSProcedureRange()
{
}

// @f4 0x140022d20  gamebryo/corelibs/nimain/NiPoint3.h:505
namespace ns_NiPoint3_Dot {
struct NiPoint3
{
    float x, y, z;
    float NiPoint3_Dot(const NiPoint3& o) const;
    float Dot(const NiPoint3& o) const { return y * o.y + x * o.x + z * o.z; }
    float DotR(const NiPoint3& o) const { return o.y * y + o.x * x + o.z * z; }
};

float NiPoint3::NiPoint3_Dot(const NiPoint3& pt) const
{
    return Dot(pt);
}
}   // namespace ns_NiPoint3_Dot

// @f4 0x140022d50  gamebryo/corelibs/nimain/NiPoint3.h:302
namespace ns_NiPoint3A_Dot {
struct NiPoint3A
{
    float x;
    float y;
    float z;
    float w;
    float NiPoint3A_Dot(const NiPoint3A& b);
};

float NiPoint3A::NiPoint3A_Dot(const NiPoint3A& pt)
{
    __m128 t = _mm_mul_ps(_mm_load_ps((float*)this), _mm_load_ps((float*)&pt));
    __m128 u = _mm_shuffle_ps(t, t, 0x99);
    t = _mm_add_ss(t, u);
    u = _mm_shuffle_ps(u, u, 0x55);
    t = _mm_add_ss(t, u);
    return _mm_cvtss_f32(t);
}
}   // namespace ns_NiPoint3A_Dot

// @f4 0x140022d70  bscore/bsthashmap.h:369
namespace ns_BSTHashMapBase_End_RangeFollowerInfo {
struct Item
{
    uint8_t unknown000[0x18];
};

struct Object
{
    uint8_t unknown000[0xc];
    uint32_t index;
    uint8_t unknown010[0x18];
    Item* unknown028;
};

struct OutputRange
{
    void* begin;
    void* end;
};

OutputRange* BSTHashMapBase_End_RangeFollowerInfo(Object* object, OutputRange* result)
{
    if (object->unknown028 != nullptr)
    {
        Item* item = &object->unknown028[object->index];
        result->begin = item;
        result->end = item;
        return result;
    }
    result->begin = nullptr;
    result->end = nullptr;
    return result;
}
}   // namespace ns_BSTHashMapBase_End_RangeFollowerInfo

// @f4 0x140022da0  bscore/bsthashmap.h:361
namespace ns_BSTHashMapBase_End_BSPointerHandle_Actor_BSUntypedPointerHandle_BGSProcedureRange {
void** BSTHashMapBase_End_BSPointerHandle_Actor_BSUntypedPointerHandle_BGSProcedureRange(char* apThis, void** apOut)
{
	char* pBase = *reinterpret_cast<char**>(apThis + 0x28);
	if (pBase)
	{
		char* pEnd = pBase + *reinterpret_cast<unsigned int*>(apThis + 0xc) * 24ull;
		apOut[0] = pEnd;
		apOut[1] = pEnd;
		return apOut;
	}
	apOut[0] = 0;
	apOut[1] = 0;
	return apOut;
}
}   // namespace ns_BSTHashMapBase_End_BSPointerHandle_Actor_BSUntypedPointerHandle_BGSProcedureRange

// @f4 0x140022dd0  bscore/bsthashmap.h:369
void** BSTHashMapBase_End_BSPointerHandle_Actor_BSUntypedPointerHandle_BGSProcedureRange_2(char* apThis, void** apOut)
{
	char* pBase = *reinterpret_cast<char**>(apThis + 0x28);
	if (pBase)
	{
		char* pEnd = pBase + *reinterpret_cast<unsigned int*>(apThis + 0xc) * 24ull;
		apOut[0] = pEnd;
		apOut[1] = pEnd;
		return apOut;
	}
	apOut[0] = 0;
	apOut[1] = 0;
	return apOut;
}

// @f4 0x140022e00  bscore/BSTObjectArena.h:535
namespace ns_BSTObjectArena_End_BSNavmesh {
struct PagedBuffer
{
    uint8_t unknown000[0x18];
    Page* page;
    uint8_t unknown020[0x8];
    unsigned char* start;

    Position BSTObjectArena_End_BSNavmesh() const;
};

Position PagedBuffer::BSTObjectArena_End_BSNavmesh() const
{
    unsigned char* where = start;
    if (page && where >= page->data + 0x100 && page->next)
        where = page->next->data;
    return Position(where, 0);
}
}   // namespace ns_BSTObjectArena_End_BSNavmesh

// @f4 0x140022e40  bscore/BSTScatterTable.h:1340
namespace ns_BSTScatterTableBase_EndImpl_RangeFollowerInfo {
struct Item
{
    uint8_t unknown000[0x18];
};

struct Object
{
    uint8_t unknown000[0x4];
    uint32_t index;
    uint8_t unknown008[0x18];
    Item* unknown020;
};

struct OutputRange
{
    void* begin;
    void* end;
};

OutputRange* BSTScatterTableBase_EndImpl_RangeFollowerInfo(Object* object, OutputRange* result)
{
    if (object->unknown020 != nullptr)
    {
        Item* item = &object->unknown020[object->index];
        result->begin = item;
        result->end = item;
        return result;
    }
    result->begin = nullptr;
    result->end = nullptr;
    return result;
}
}   // namespace ns_BSTScatterTableBase_EndImpl_RangeFollowerInfo

// @f4 0x140022e70  bscore/BSTScatterTable.h:1354
namespace ns_BSTScatterTableBase_EndImpl_BSPointerHandle_Actor_BSUntypedPointerHandle_BGSProcedureRange {
// src: PDB 1.10.155
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,
// RangeLeaderInfo *,BSTScatterTableDefaultKVStorage,
// BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > >,
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,
// RangeLeaderInfo *,BSTScatterTableDefaultKVStorage> >,8> >::EndImpl

struct BSTScatterTableEntry_ActorHandle_RangeLeaderInfo { // src: PDB 1.10.155
    char data[0x18];
};

struct BSTScatterTableIterator_ActorHandle_RangeLeaderInfo { // src: PDB 1.10.155
    BSTScatterTableEntry_ActorHandle_RangeLeaderInfo* pCurr; // src: PDB 1.10.155
    BSTScatterTableEntry_ActorHandle_RangeLeaderInfo* pEnd;  // src: PDB 1.10.155
};

struct BSTScatterTableBase_ActorHandle_RangeLeaderInfo { // src: PDB 1.10.155
    char pad0[4];
    unsigned int uiSize;                                      // src: PDB 1.10.155
    char pad8[0x18];
    BSTScatterTableEntry_ActorHandle_RangeLeaderInfo* pTable; // src: PDB 1.10.155
};

BSTScatterTableIterator_ActorHandle_RangeLeaderInfo* BSTScatterTableBase_EndImpl_RangeLeaderInfo(
    BSTScatterTableBase_ActorHandle_RangeLeaderInfo* aThis,
    BSTScatterTableIterator_ActorHandle_RangeLeaderInfo* result)
{
    BSTScatterTableEntry_ActorHandle_RangeLeaderInfo* pTable = aThis->pTable;
    if (pTable != nullptr) {
        BSTScatterTableEntry_ActorHandle_RangeLeaderInfo* end = &pTable[aThis->uiSize];
        result->pCurr = end;
        result->pEnd = end;
    } else {
        result->pCurr = nullptr;
        result->pEnd = nullptr;
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_EndImpl_BSPointerHandle_Actor_BSUntypedPointerHandle_BGSProcedureRange

// @f4 0x140022ea0  bscore/BSTScatterTable.h:1340
void** FUN_00000000(const uint8_t* self, void** result)
{
    typedef uint64_t Item[3];
    Item* items = *reinterpret_cast<Item* const*>(self + 0x20);
    if (items) {
        const uint32_t index = *reinterpret_cast<const uint32_t*>(self + 4);
        Item* end = items + index;
        result[0] = end;
        result[1] = end;
    } else {
        result[0] = nullptr;
        result[1] = nullptr;
    }
    return result;
}

// @f4 0x140022ed0  bspathfinding/BSNavmeshRaycast.h:190
namespace ns_BSNavmeshRaycast_FindExitEdge {
extern "C" int BSNavmesh_FindExitEdge(void* a, uint16_t b, void* c, void* d, void* e);

struct BSFastNavmeshEdgeLocation {
    BSNavmesh* pNavMesh;
    uint16_t usTriangle;
    char pad[6];
    int iEdgeIndex;
    char pad2[8];
};

bool BSNavmeshRaycast_FindExitEdge(BSNavmeshRaycast* unused, BSFastNavmeshEdgeLocation& arINOUTCurrentEdge, void* arRayStart, void* arRayEnd)
{
    int r = BSNavmesh_FindExitEdge(arINOUTCurrentEdge.pNavMesh, arINOUTCurrentEdge.usTriangle, arRayStart, arRayEnd, (char*)&arINOUTCurrentEdge + 0x18);
    arINOUTCurrentEdge.iEdgeIndex = r;
    return r != -1;
}
}   // namespace ns_BSNavmeshRaycast_FindExitEdge

// @f4 0x140022f10  bspathfinding/MovementParameters.h:94
namespace ns_MovementParameters_GetAcceleration {
// MovementParameters_GetAcceleration: float getter at offset 0x20.
// src: reasoned â€” movss getter shape.
struct MovementParameters {
    void* f00; void* f08; void* f10; void* f18;
    float fAcceleration;
};
float MovementParameters_GetAcceleration(const MovementParameters* self) { return self->fAcceleration; }
}   // namespace ns_MovementParameters_GetAcceleration

// @f4 0x140022f20  shared/ai/BGSProcedureRange.h:82
// Always false (a trivial override).
bool BGSProcedureRange_GetAllowPreferredSpeed()
{
    return false;
}

// @f4 0x140022f30  bspathfinding/MovementParameters.h:106


float MovementParameters::GetAngleAcceleration() const
{
    const char* fields = reinterpret_cast<const char*>(this);
    return *reinterpret_cast<const float*>(fields + 0x28);
}


// @f4 0x140022f40  bscore/bsthashmap.h:388
namespace ns_BSTHashMapBase_GetAt_Actor_RangeFollowerInfo_BSTScatterTableHeapAllocator {
struct Node
{
    uint32_t value;
    uint8_t unknown004[4];
    uint64_t next;
};

void BSTHashMapBase_GetAt_Actor_RangeFollowerInfo_BSTScatterTableHeapAllocator(void* object, Node** aWhere, uint32_t* aKey, uint64_t* aValue)
{
    if (*aWhere != nullptr)
    {
        *aKey = (*aWhere)->value;
        uint64_t next = (*aWhere)->next;
        *aValue = next;
    }
}
}   // namespace ns_BSTHashMapBase_GetAt_Actor_RangeFollowerInfo_BSTScatterTableHeapAllocator

// @f4 0x140022f60  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_BSPointerHandle_Actor_RangeFollowerInfo {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_RangeFollowerInfo(void*);

void BSTHashMapBase_GetAt_BSPointerHandle_Actor_RangeFollowerInfo(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl_RangeFollowerInfo(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_GetAt_BSPointerHandle_Actor_RangeFollowerInfo

// @f4 0x140022f70  bscore/bsthashmap.h:388
namespace ns_BSTHashMapBase_GetAt_Actor_RangeLeaderInfo_BSTScatterTableHeapAllocator {
struct KeyValueNode {
    uint32_t key;
    void* value;
};
// src: reasoned — copies the current optional node's key and value.
void ReadOptionalKeyValue(void* context, KeyValueNode** aWhere, uint32_t* aKey, void** aValue)
{
    (void)context;
    if (*aWhere) {
        *aKey = (*aWhere)->key;
        *aValue = (*aWhere)->value;
    }
}
}   // namespace ns_BSTHashMapBase_GetAt_Actor_RangeLeaderInfo_BSTScatterTableHeapAllocator

// @f4 0x140022f90  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_BSPointerHandle_Actor_RangeLeaderInfo {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_RangeLeaderInfo(void*);

void BSTHashMapBase_GetAt_RangeLeaderInfo(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl_RangeLeaderInfo(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_GetAt_BSPointerHandle_Actor_RangeLeaderInfo

// @f4 0x140022fa0  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_Setting {
extern "C" bool BSTBTreePolicy_Search_Setting(void* a, void* b, void* c);

struct Holder {
    char pad[0x10];
    void* ptr;
};

bool BSTHashMapBase_GetAt_Setting(Holder* self, void* aKey, void* aValue)
{
    void* local = aValue;
    void* p = self->ptr;
    if (p)
        return BSTBTreePolicy_Search_Setting(p, aKey, &local);
    return false;
}
}   // namespace ns_BSTHashMapBase_GetAt_Setting

// @f4 0x140022fd0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange_3 {

struct HashMap
{
    uint8_t unknown000[0x4];
    uint32_t count;
    uint8_t unknown008[0x8];
    HashMapEntry* endMarker;
};

HashMapEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange_3(HashMap* map, HashMapEntry* apTable, uint32_t aHashValue, uint32_t* aKey)
{
    HashMapEntry* result = NULL;
    if (apTable != NULL)
    {
        uint32_t mask = map->count - 1;
        HashMapEntry* entry = &apTable[mask & aHashValue];
        if (entry != NULL && entry->next != NULL)
        {
            do
            {
                if (entry->key == *aKey)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            }
            while (entry != NULL && entry != map->endMarker);
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange_3

// @f4 0x140023030  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange_4 {

struct FormEntry {
    uint32_t formId;
    Form* form;
    FormEntry* next;
};

struct FormTable {
    uint32_t size;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    FormEntry* endOfChain;
};

FormEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange_4(const FormTable* table, FormEntry* apTable, uint32_t aHashValue,
                        const uint32_t& aKey)
{
    FormEntry* result = nullptr;
    if (apTable) {
        const size_t bucket = static_cast<size_t>(table->capacity - 1) & aHashValue;
        FormEntry* entry = apTable + bucket;
        if (entry && entry->next) {
            const uint32_t wantedId = aKey;
            do {
                if (entry->formId == wantedId) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->endOfChain);
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange_4

// @f4 0x140023090  bscore/bstbtree.h:338
namespace ns_BSTBTreePolicy_GetAtImpl_BSFixedString {
extern "C" bool BSTBTreePolicy_Search_Setting(void* a, void* b, void* c);

struct Holder {
    void* pad;
    void* ptr;
};

bool BSTBTreePolicy_GetAtImpl_BSFixedString(Holder* self, void* arKey, void* arValue)
{
    void* local = arValue;
    void* p = self->ptr;
    if (p)
        return BSTBTreePolicy_Search_Setting(p, arKey, &local);
    return false;
}
}   // namespace ns_BSTBTreePolicy_GetAtImpl_BSFixedString

// @f4 0x1400230e0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_RangeFollowerInfo {
// Looks a 32-bit key up in a scatter table; when it is there, copies its value out. Returns whether it was found.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);  // the engine's hash of a 32-bit key

inline uint32_t HashKey(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

// A BSTScatterTable (field names after CommonLibF4); a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Entry
    {
        uint32_t key;
        uint64_t value;
        Entry* next;
    };

    bool BSTScatterTableBase_GetAtImpl_RangeFollowerInfo(const uint32_t& key, uint64_t& value) const;

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;  // ends every chain
    unsigned char unknown018[8];
    Entry* entries;
};

bool ScatterTable::BSTScatterTableBase_GetAtImpl_RangeFollowerInfo(const uint32_t& aKey, uint64_t& aValue) const
{
    uint32_t hash = HashKey(aKey);
    Entry* result = 0;
    if (entries)
    {
        Entry* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == aKey)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }

    bool found = result != 0;
    if (found)
        aValue = result->value;
    return found;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_RangeFollowerInfo

// @f4 0x140023190  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_RangeLeaderInfo {
struct LookupEntry
{
    uint32_t key;
    void* value;
    LookupEntry* next;
};

struct LookupTable
{
    uint32_t freeCount;
    uint32_t capacity;
    uint32_t count;
    uint32_t freeIndex;
    const LookupEntry* end;
    void* allocator;
    const LookupEntry* entries;

    bool Find(const uint32_t& key, const LookupEntry*& result) const;
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

__forceinline bool LookupTable::Find(const uint32_t& key, const LookupEntry*& result) const
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    result = 0;
    if (entries)
    {
        size_t index = size_t(capacity - 1) & hash;
        const LookupEntry* entry = entries + index;
        if (entry && entry->next)
        {
            uint32_t searchKey = key;
            do
            {
                if (entry->key == searchKey)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            }
            while (entry && entry != end);
        }
    }
    return result != 0;
}

bool BSTScatterTableBase_GetAtImpl_RangeLeaderInfo(const LookupTable* table, const uint32_t& aKey, void*& aValue)
{
    const LookupEntry* entry;
    bool found = table->Find(aKey, entry);
    if (found)
    {
        aValue = entry->value;
    }
    return found;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_RangeLeaderInfo

// @f4 0x1400232b0  bspathfinding/BSNavmesh.inl:107
namespace ns_BSNavmesh_GetCenter_ushort {
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}

    float x;
    float y;
    float z;
};

class BSNavmeshTriangle
{
public:
    uint16_t usVertex[3];       // 0x00
    char pad06[0x18 - 0x06];
};

class BSNavmesh
{
public:
    NiPoint3 GetCenter(uint16_t ausTriangle) const;

    virtual ~BSNavmesh();
    char pad10[0x10 - 0x08];
    NiPoint3* Vertices;                 // 0x10
    char pad18[0x28 - 0x18];
    BSNavmeshTriangle* Triangles;       // 0x28
};

extern const float real_3eaaaa9f;      // 1/3

// src: PC_PDB_2019 0x1400232b0
NiPoint3 BSNavmesh::GetCenter(uint16_t ausTriangle) const
{
    const BSNavmeshTriangle& tri = Triangles[ausTriangle];
    const NiPoint3& a = Vertices[tri.usVertex[0]];
    const NiPoint3& b = Vertices[tri.usVertex[1]];
    const NiPoint3& c = Vertices[tri.usVertex[2]];
    return NiPoint3((b.x + a.x + c.x) * real_3eaaaa9f, (b.y + a.y + c.y) * real_3eaaaa9f, (b.z + a.z + c.z) * real_3eaaaa9f);
}
}   // namespace ns_BSNavmesh_GetCenter_ushort

// @f4 0x140023350  bspathfinding/MovementParameters.h:139

extern uint32_t MovementParameters_GetClassType_icrc;

void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* value, const char* name, uint32_t flags, uint32_t reserved);

uint32_t MovementParameters::GetClassType()
{
    if (MovementParameters_GetClassType_icrc == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&MovementParameters_GetClassType_icrc, "MovementParameters", BSCRC32::FORCE_CASE_NONE, 0);
    }
    return MovementParameters_GetClassType_icrc;
}


// @f4 0x1400233e0  bsmain/bspointerhandlemanager.h:553
namespace ns_BSPointerHandleManagerInterface_Actor_HandleManager_GetCurrentHandle {
extern "C" uint32_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[][4];

uint32_t* FUN_Unknown(uint32_t* out, const void* apPtr)
{
    *out = 0;
    if (apPtr) {
        uint32_t flags = *reinterpret_cast<const uint32_t*>(
            static_cast<const uint8_t*>(apPtr) + 0x28);
        const uint8_t shifted = static_cast<uint8_t>(flags >> 10);
        if (shifted & 1) {
            const uint32_t index = flags >> 11;
            *out = (BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index][0] & 0x03E00000u) | index;
        }
    }
    return out;
}
}   // namespace ns_BSPointerHandleManagerInterface_Actor_HandleManager_GetCurrentHandle

// @f4 0x140023420  bspathfinding/MovementParameters.h:98
namespace ns_MovementParameters_GetDeceleration {
// MovementParameters_GetDeceleration: float getter at offset 0x24.
// src: reasoned â€” movss getter shape.
struct MovementParameters {
    void* f00; void* f08; void* f10; void* f18;
    int   fAcceleration;
    float fDeceleration;
};
float MovementParameters_GetDeceleration(const MovementParameters* self) { return self->fDeceleration; }
}   // namespace ns_MovementParameters_GetDeceleration

// @f4 0x140023430  shared/ai/IPackageData.h:148
namespace ns_BGSPackageDataTypeCheck_GetDefaultTypeName_BGSPackageDataInt {
extern uint8_t kPackageDataIntTypeName[];

// Returns the address of a static object.
void* BGSPackageDataTypeCheck_GetDefaultTypeName_BGSPackageDataInt()
{
    return kPackageDataIntTypeName;
}
}   // namespace ns_BGSPackageDataTypeCheck_GetDefaultTypeName_BGSPackageDataInt

// @f4 0x140023440  shared/formcomponents/TESForm.h:581
namespace ns_TESForm_GetDeleted {
struct TESForm
{
    unsigned __int64 unk00;
    unsigned __int64 SourceFiles;
    unsigned int iFormFlags;
    unsigned char GetDeleted() const;
};
unsigned char TESForm::GetDeleted() const
{
    unsigned char bits = static_cast<unsigned char>(iFormFlags >> 5);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace ns_TESForm_GetDeleted

// @f4 0x140023450  bspathfinding/BSPathingRequest.h:137
namespace ns_BSPathingRequest_GetDestination {
struct BSPathingRequest
{
    uint8_t unk00[0x58];
    uint8_t value; // 0x58
    uint8_t* GetDestination();
};

// Returns the address of the member at offset 0x58.
uint8_t* BSPathingRequest::GetDestination()
{
    return &value;
}
}   // namespace ns_BSPathingRequest_GetDestination

// @f4 0x140023460  shared/formcomponents/TESForm.h:614
namespace ns_TESForm_GetDisabled {
struct TESForm
{
    unsigned __int64 unk00;
    unsigned __int64 SourceFiles;
    unsigned int iFormFlags;
    unsigned char GetDisabled() const;
};

unsigned char TESForm::GetDisabled() const
{
    unsigned char bits = static_cast<unsigned char>(iFormFlags >> 11);
    return static_cast<unsigned char>(bits & 1ULL);
}
}   // namespace ns_TESForm_GetDisabled

// @f4 0x140023470  shared/formcomponents/TESForm.h:619

class TESFileArray;
bool TESForm::GetDisabledOrDeleted() const
{
    const uint8_t disabled = static_cast<uint8_t>(iFormFlags >> 11);
    const uint8_t deleted = static_cast<uint8_t>(iFormFlags >> 5);
    return (disabled & 1) || (deleted & 1);
}


// @f4 0x140023490  bspathfinding/BSPathingSolution.h:573
namespace ns_BSPathingSolution_GetFirstNode_BGSProcedureRange {
// BSPathingSolution_GetFirstNode_BGSProcedureRange: small accessor; the real name is unknown (Q9).
// The object stores an entries pointer at +0x90 and a 32-bit count/flag at +0xA0.
// The accessor yields the pointer only when that count/flag is non-zero.
struct BSPathingSolution {
    uint8_t preceding[0x90];   // +0x00: earlier fields, not used here
    void* CurrentPathingNodes_pBuffer;             // +0x90
    uint64_t gap;              // +0x98: intervening field
    uint32_t CurrentPathingNodes_iSize;            // +0xA0
    void* GetFirstNode();
};

void* BSPathingSolution::GetFirstNode()
{
    if (CurrentPathingNodes_iSize == 0)
        return nullptr;
    return CurrentPathingNodes_pBuffer;
}
}   // namespace ns_BSPathingSolution_GetFirstNode_BGSProcedureRange

// @f4 0x1400234b0  game/ai/Actor.h:2961
// The object holding the bit field tested here.  src: reasoned name
struct FlagHolder {
    char pad000[0x43c];
    uint32_t bits;  // +0x43c
};

// Tells whether the given bit of the holder's field is set.  src: reasoned name
bool IsBitSet(FlagHolder* self, uint32_t bit)
{
    if (self->bits & (1u << bit))
        return true;

    return false;
}

// @f4 0x1400234c0  shared/formcomponents/TESForm.h:903
namespace ns_TESForm_GetFormID {
// Object read by this accessor: the word of interest sits at 0x14.
struct TESForm
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint32_t GetFormID();
};

uint32_t TESForm::GetFormID()
{
    return iFormID;
}
}   // namespace ns_TESForm_GetFormID

// @f4 0x1400234d0  bshavok/bhkCollisionFilter.h:149
namespace ns_CFilter_GetGroup {
struct CFilter {
    uint16_t unk00;
    uint16_t unk02;
    unsigned int GetGroup();
};

unsigned int CFilter::GetGroup() {
    return unk02;
}
}   // namespace ns_CFilter_GetGroup

// @f4 0x1400234e0  bsmain/bspointerhandlemanager.h:534
namespace ns_BSPointerHandleManagerInterface_Actor_HandleManager_GetHandle {
extern "C" int BSUntypedPointerHandle_21_5_hNull;
void BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(void* self);

struct Arg {
    char pad[0x28];
    int flags;
};

int* BSPointerHandleManagerInterface_Actor_HandleManager_GetHandle(int* out, Arg* apPtr)
{
    if (apPtr && (apPtr->flags & 0x3ff) == 0) {
        *out = BSUntypedPointerHandle_21_5_hNull;
        return out;
    }
    BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(out);
    return out;
}
}   // namespace ns_BSPointerHandleManagerInterface_Actor_HandleManager_GetHandle

// @f4 0x140023560  bspathfinding/MovementParameters.h:90
namespace ns_MovementParameters_GetMaxSpeed {
// Pathing movement parameter block (RTTI: MovementParameters).
class MovementParameters {
public:
    virtual float GetMaxSpeed();

    int uiRefCount;
    int unk0C;
    int MaxRotationSpeedMult_x;
    int MaxRotationSpeedMult_y;
    int MaxRotationSpeedMult_z;
    float fMaxSpeed;
};

// Read-only accessor for the float stored at +0x1c.
float MovementParameters::GetMaxSpeed() {
    return fMaxSpeed;
}
}   // namespace ns_MovementParameters_GetMaxSpeed

// @f4 0x140023570  bspathfinding/IMovementState.h:95
namespace ns_IMovementState_GetMovementSpeed {
struct IMovementState {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
};


void IMovementState_GetMovementSpeed(__int64 self)
{
    (*(__int64*)((char*)((__int64)(self))));
    ((IMovementState*)((__int64)(self)))->s5();
    return;
}
}   // namespace ns_IMovementState_GetMovementSpeed

// @f4 0x140023580  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_RangeFollowerInfo {
// BSTScatterTableEntry<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>, RangeFollowerInfo*>: one slot of the hash table.
struct BSPointerHandleActorBSUntypedPointerHandle215RangeFollowerInfoEntry {
    uint32_t key;
    void* value;
    BSPointerHandleActorBSUntypedPointerHandle215RangeFollowerInfoEntry* next;
};

// BSTScatterTableKernel for keys BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>> and values RangeFollowerInfo*: the counts of a hash table.
struct BSPointerHandleActorBSUntypedPointerHandle215RangeFollowerInfoEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSPointerHandleActorBSUntypedPointerHandle215RangeFollowerInfoEntry* BSTScatterTableKernel_GetNewEntry_RangeFollowerInfo(BSPointerHandleActorBSUntypedPointerHandle215RangeFollowerInfoEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSPointerHandleActorBSUntypedPointerHandle215RangeFollowerInfoEntry* BSPointerHandleActorBSUntypedPointerHandle215RangeFollowerInfoEntryKernel::BSTScatterTableKernel_GetNewEntry_RangeFollowerInfo(BSPointerHandleActorBSUntypedPointerHandle215RangeFollowerInfoEntry* apTable)
{
    BSPointerHandleActorBSUntypedPointerHandle215RangeFollowerInfoEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_RangeFollowerInfo

// @f4 0x1400235e0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_RangeLeaderInfo {
// BSTScatterTableEntry<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>, RangeLeaderInfo*>: one slot of the hash table.
struct BSPointerHandleActorBSUntypedPointerHandle215RangeLeaderInfoEntry {
    uint32_t key;
    void* value;
    BSPointerHandleActorBSUntypedPointerHandle215RangeLeaderInfoEntry* next;
};

// BSTScatterTableKernel for keys BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>> and values RangeLeaderInfo*: the counts of a hash table.
struct BSPointerHandleActorBSUntypedPointerHandle215RangeLeaderInfoEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSPointerHandleActorBSUntypedPointerHandle215RangeLeaderInfoEntry* BSTScatterTableKernel_GetNewEntry_RangeLeaderInfo(BSPointerHandleActorBSUntypedPointerHandle215RangeLeaderInfoEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSPointerHandleActorBSUntypedPointerHandle215RangeLeaderInfoEntry* BSPointerHandleActorBSUntypedPointerHandle215RangeLeaderInfoEntryKernel::BSTScatterTableKernel_GetNewEntry_RangeLeaderInfo(BSPointerHandleActorBSUntypedPointerHandle215RangeLeaderInfoEntry* apTable)
{
    BSPointerHandleActorBSUntypedPointerHandle215RangeLeaderInfoEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_RangeLeaderInfo

// @f4 0x1400236c0  shared/ai/BGSProcedure.h:354
namespace ns_BGSProcedureTyped_GetParamRequired_kProcedureRangeParamTypes {
// One 24-byte entry of a static table; its first byte is a flag.
struct TableEntry {
    uint8_t flag;
    uint8_t unk01[7];
    void* unk08;
    void* unk10;
};

extern TableEntry kProcedureRangeParamTypes_0_bRequired[];

struct TableOwner {
    uint8_t BGSProcedureTyped_GetParamRequired_kProcedureRangeParamTypes(uint32_t index);
};

// Returns the flag of a table entry.
uint8_t TableOwner::BGSProcedureTyped_GetParamRequired_kProcedureRangeParamTypes(uint32_t iparamIndex)
{
    return kProcedureRangeParamTypes_0_bRequired[iparamIndex].flag;
}
}   // namespace ns_BGSProcedureTyped_GetParamRequired_kProcedureRangeParamTypes

// @f4 0x1400236e0  bspathfinding/IMovementState.h:92
namespace ns_IMovementState_GetPathingLocation {
struct IMovementState {
    virtual void s0();
    virtual void s1();
    virtual void s2();
};


void IMovementState_GetPathingLocation(__int64 self)
{
    (*(__int64*)((char*)((__int64)(self))));
    ((IMovementState*)((__int64)(self)))->s2();
    return;
}
}   // namespace ns_IMovementState_GetPathingLocation

// @f4 0x1400236f0  bssystem/BSTSmartPointer.h:76
// Object read by this accessor: the pointer it holds sits at 0.
struct Source00
{
    void* unk00;
};

void* BSTSmartPointer_BSPathingRequest_BSTSmartPointerIntrusiveRefCount_GetPtr(Source00* self)
{
    return self->unk00;
}

// @f4 0x140023700  bssystem/BSTSmartPointer.h:76
namespace ns_BSTSmartPointer_GetPtr_BSPathingSolution {
// Object read by this accessor: the pointer it holds sits at 0.
struct RawHolder
{
    void* unk00;
};

void* BSTSmartPointer_GetPtr_BSPathingSolution(RawHolder* self)
{
    return self->unk00;
}
}   // namespace ns_BSTSmartPointer_GetPtr_BSPathingSolution

// @f4 0x140023710  bssystem/BSTSmartPointer.h:74
namespace ns_GetPtr_IMovementParameters {
class IMovementParameters;
// Object read by this accessor: the pointer it holds sits at 0.
struct PointerField
{
    void* unk00;
};

void* GetPtr_IMovementParameters(PointerField* aPtr)
{
    return aPtr->unk00;
}
}   // namespace ns_GetPtr_IMovementParameters

// @f4 0x140023720  bspathfinding/MovementParameters.h:102
namespace ns_MovementParameters_GetRotationSpeedMult {
struct NiPoint3
{
    uint32_t elements[3];
};

struct MovementParameters
{
    char prefix[16];
    NiPoint3 MaxRotationSpeedMult;
};

void MovementParameters_GetRotationSpeedMult(const MovementParameters* source, NiPoint3* arRotationSpeedMult)
{
    *arRotationSpeedMult = source->MaxRotationSpeedMult;
}
}   // namespace ns_MovementParameters_GetRotationSpeedMult

// @f4 0x140023740  bsmain/bspointerhandlemanager.h:460
namespace ns_BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange {
// src: PC_PDB_2019 0x140023740

// Base of every object a pointer handle can hold: a vtable, then the reference count.  The low ten
// bits of the count hold the number of handle references, the owning handle's index sits above bit 11.
class BSHandleRefObject
{
public:
	virtual void Unk_00();
	virtual void DeleteThis() throw();

	void IncRef() { _InterlockedIncrement(&m_uiRefCount); }
	void DecRef() throw()
	{
		if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
			DeleteThis();
	}
	uint32_t GetHandleIndex() const { return static_cast<uint32_t>(m_uiRefCount) >> 11; }

	volatile long m_uiRefCount;	// 0x08
};


// A reference keeps its handle-counted part at 0x20.
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

class Actor : public TESObjectREFR
{
};

template <class T>
class NiPointer
{
public:
	NiPointer() : m_pObject(0) {}
	~NiPointer()
	{
		if (m_pObject)
			m_pObject->DecRef();
	}

	NiPointer& operator=(T* apObject)
	{
		if (m_pObject != apObject)
		{
			if (apObject)
				apObject->IncRef();
			T* pOld = m_pObject;
			m_pObject = apObject;
			if (pOld)
				pOld->DecRef();
		}
		return *this;
	}

	// Takes apObject, reading the held object out first and releasing it last.
	void Set(T* apObject) throw()
	{
		T* pOld = m_pObject;
		if (pOld != apObject)
		{
			if (apObject)
				apObject->IncRef();
			m_pObject = apObject;
			if (pOld)
				pOld->DecRef();
		}
	}

	operator T*() const { return m_pObject; }

	T* m_pObject;	// 0x00
};

// A handle: 21 bits of slot index, 5 bits of age and a used flag.
template <int kBlockBits, int kHandleBits>
class BSUntypedPointerHandle
{
public:
	uint32_t uiHandle;	// 0x00
};


struct HandleEntry
{
	uint32_t uiHandle;		// 0x00
	uint32_t uiUnk04;		// 0x04
	BSHandleRefObject* pObject;	// 0x08, points 0x20 into the object
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class HandleManagerT>
class BSPointerHandleManagerInterface
{
public:
	typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > Handle;

	static bool GetSmartPointer(Handle& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Resolves aHandle into spSmartPointerOut and clears the handle if the slot no longer belongs to it.
template <>
bool BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(Handle& aHandle, NiPointer<Actor>& spSmartPointerOut)
{
	uint32_t uiHandle = aHandle.uiHandle;
	if (uiHandle)
	{
		uint32_t uiIndex = uiHandle & 0x1fffff;
		uint32_t uiAge = uiHandle & 0x3e00000;
		HandleEntry* pEntry = &BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
		spSmartPointerOut.Set(pEntry->pObject ? static_cast<Actor*>(pEntry->pObject) : 0);
		if ((pEntry->uiHandle & 0x4000000) == 0
			|| (pEntry->uiHandle & 0x3e00000) != uiAge
			|| static_cast<TESObjectREFR*>(spSmartPointerOut)->GetHandleIndex() != uiIndex)
		{
			aHandle.uiHandle = 0;
			spSmartPointerOut = 0;
		}
	}
	else
	{
		spSmartPointerOut = 0;
	}
	return spSmartPointerOut != 0;
}
}   // namespace ns_BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange

// @f4 0x140023870  bsmain/bspointerhandlemanager.h:427
namespace ns_BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2 {

struct BSHandleRefObject {
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    long refCountAndHandle;

    void IncRefCount() {
        _InterlockedIncrement(&refCountAndHandle);
    }

    void DecRefCount() {
        if (((_InterlockedExchangeAdd(&refCountAndHandle, -1) - 1) & 0x3FF) == 0) {
            DeleteThis();
        }
    }

    uint32_t GetHandleEntryIndex() const {
        return static_cast<uint32_t>(refCountAndHandle) >> 11;
    }
};

struct TESObjectREFR : public TESForm, public BSHandleRefObject {};

struct HandleEntry {
    uint32_t flags;
    BSHandleRefObject* object;
};

extern "C" HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T>
class NiPointer {
public:
    T* ptr;

    void Reset() {
        T* old = ptr;
        if (old) {
            ptr = nullptr;
            old->DecRefCount();
        }
    }

    NiPointer& operator=(T* rhs) {
        if (ptr != rhs) {
            T* old = ptr;
            if (rhs) {
                rhs->IncRefCount();
            }
            ptr = rhs;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }
};

struct ObjectRefHandle {
    uint32_t value;

    // BSPointerHandleManagerInterface<TESObjectREFR>::GetSmartPointer  // src: reasoned
    bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(NiPointer<TESObjectREFR>& outRef) const;
};

bool ObjectRefHandle::BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(NiPointer<TESObjectREFR>& spSmartPointerOut) const {
    uint32_t raw = value;
    if (raw != 0) {
        uint32_t index = raw & 0x1FFFFFu;
        uint32_t age = raw & 0x03E00000u;
        const HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        spSmartPointerOut = static_cast<TESObjectREFR*>(entry.object);

        uint32_t flags = entry.flags;
        if ((flags & (1u << 26)) == 0 || (flags & 0x03E00000u) != age ||
            spSmartPointerOut.ptr->GetHandleEntryIndex() != index) {
            spSmartPointerOut.Reset();
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.ptr != nullptr;
}
}   // namespace ns_BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2

// @f4 0x140023a30  bspathfinding/MovementParameters.h:135
namespace ns_MovementParameters_GetType {
extern int MovementParameters_GetClassType_icrc;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int MovementParameters_GetType()
{
    if (MovementParameters_GetClassType_icrc == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&MovementParameters_GetClassType_icrc, "MovementParameters", BSCRC32::FORCE_CASE_NONE, 0);
    }
    return MovementParameters_GetClassType_icrc;
}
}   // namespace ns_MovementParameters_GetType

// @f4 0x140023a70  shared/ai/IPackageData.h:143
namespace ns_BGSPackageDataTypeCheck_BGSPackageDataInt_BGSPackageDataInt_GetTypeName {
// Static data object of the package data type check.
extern uint8_t kPackageDataIntTypeName[];

// src: RTTI (BGSPackageDataTypeCheck<BGSPackageDataInt>, virtual slot 1)
struct LocalBGSPackageDataTypeCheck {
    void* BGSPackageDataTypeCheck_BGSPackageDataInt_BGSPackageDataInt_GetTypeName();
};

// Returns the address of the static type data.
void* LocalBGSPackageDataTypeCheck::BGSPackageDataTypeCheck_BGSPackageDataInt_BGSPackageDataInt_GetTypeName()
{
    return kPackageDataIntTypeName;
}
}   // namespace ns_BGSPackageDataTypeCheck_BGSPackageDataInt_BGSPackageDataInt_GetTypeName

// @f4 0x140023a80  bspathfinding/BSNavmeshTriangle.h:375
unsigned short BSNavmeshTriangle_GetVert(const unsigned short* values, unsigned int index)
{
    return values[index];
}

// @f4 0x140023a90  bspathfinding/BSNavmesh.inl:33
namespace ns_BSNavmesh_GetVertex {
// Private stand-in (Q5 debt): owner of triple-int records behind a header.
struct BSNavmesh {
    char pad0000[0x10];
    int (*records)[3];           // 0x10
    int* GetVertex(unsigned short index);
};

// Addresses the record at the given index.
int* BSNavmesh::GetVertex(unsigned short asVertexIndex)
{
    return &records[asVertexIndex][0];
}
}   // namespace ns_BSNavmesh_GetVertex

// @f4 0x140023aa0  game/misc/Main.h:228
// Global pointer this accessor returns.
extern void* Main_spWorldRoot;

// Returns the global pointer.
void* Main_GetWorldSceneGraph()
{
    return Main_spWorldRoot;
}

// @f4 0x140023ab0  bscore/bstbtree.h:800
namespace ns_BSTBTreePolicy_HandleUnderflow_Setting {
struct Setting;

struct SettingTreeEntry {
    const char *name;
    Setting *setting;
};

struct SettingTreeNode {
    SettingTreeEntry entries[4];
    SettingTreeNode *branches[5];
    unsigned count;

    void copy(unsigned dest, const SettingTreeNode *source, unsigned first, unsigned amount) {
        if (amount) {
            size_t bytes = sizeof(SettingTreeEntry) * amount;
            memcpy_s(entries + dest, bytes,
                     source->entries + first, bytes);
            bytes = sizeof(SettingTreeNode *) * amount;
            memcpy_s(branches + 1 + dest, bytes,
                     source->branches + 1 + first, bytes);
        }
    }
    void move(unsigned dest, unsigned first, unsigned amount) {
        if (amount) {
            size_t bytes = sizeof(SettingTreeEntry) * amount;
            memmove_s(entries + dest, bytes,
                     entries + first, bytes);
            bytes = sizeof(SettingTreeNode *) * amount;
            memmove_s(branches + 1 + dest, bytes,
                     branches + 1 + first, bytes);
        }
    }
};
struct SettingTree {
    SettingTreeNode *root;
    void *storage;
    SettingTreeNode *freeNodes;

    // src: REASONED, repairs an underfull child in the setting collection tree.
    void RestoreUnderflow(SettingTreeNode *parent, SettingTreeNode *node, unsigned &underflow, unsigned index);
};

void SettingTree::RestoreUnderflow(SettingTreeNode *apParent, SettingTreeNode *apUnderflow,
                                  unsigned &aruiHeightModified, unsigned auiIndex) {
    if (auiIndex < apParent->count) {
        SettingTreeNode *right = apParent->branches[auiIndex + 1];
        unsigned transfer = (right->count - 1) / 2;
        apUnderflow->copy(1, apParent, auiIndex, 1);
        apUnderflow->branches[2] = right->branches[0];
        if (transfer) {
            unsigned remain = right->count - transfer;
            if (transfer - 1) {
                memcpy_s(apUnderflow->entries + 2, (transfer - 1) * sizeof(SettingTreeEntry),
                         right->entries, (transfer - 1) * sizeof(SettingTreeEntry));
                memcpy_s(apUnderflow->branches + 3, (transfer - 1) * sizeof(SettingTreeNode *),
                         right->branches + 1, (transfer - 1) * sizeof(SettingTreeNode *));
            }
            apParent->copy(auiIndex, right, transfer - 1, 1);
            right->branches[0] = apParent->branches[auiIndex + 1];
            apParent->branches[auiIndex + 1] = right;
            if (remain) {
                memmove_s(right->entries, remain * sizeof(SettingTreeEntry),
                         right->entries + transfer, remain * sizeof(SettingTreeEntry));
                memmove_s(right->branches + 1, remain * sizeof(SettingTreeNode *),
                         right->branches + 1 + transfer, remain * sizeof(SettingTreeNode *));
            }
            right->count = remain;
            apUnderflow->count = transfer + 1;
            aruiHeightModified = 0;
        } else {
            unsigned count = apParent->count - 1;
            apUnderflow->copy(2, right, 0, 2);
            right->branches[0] = freeNodes;
            right->count = 0;
            freeNodes = right;
            if (count - auiIndex) {
                memmove_s(apParent->entries + auiIndex, (count - auiIndex) * sizeof(SettingTreeEntry),
                         apParent->entries + auiIndex + 1, (count - auiIndex) * sizeof(SettingTreeEntry));
                memmove_s(apParent->branches + 1 + auiIndex, (count - auiIndex) * sizeof(SettingTreeNode *),
                         apParent->branches + 2 + auiIndex, (count - auiIndex) * sizeof(SettingTreeNode *));
            }
            apParent->count = count;
            apUnderflow->count = 4;
            aruiHeightModified = count < 2;
        }
    } else {
        --auiIndex;
        SettingTreeNode *left = apParent->branches[auiIndex];
        unsigned count = left->count;
        unsigned transfer = (count - 1) / 2;
        if (transfer) {
            unsigned remain = count - transfer;
            apUnderflow->move(transfer, 0, 1);
            apUnderflow->copy(transfer - 1, apParent, auiIndex, 1);
            apUnderflow->branches[transfer] = apUnderflow->branches[0];
            unsigned firstMoved = remain + 1;
            if (transfer - 1) {
                memcpy_s(apUnderflow->entries, (transfer - 1) * sizeof(SettingTreeEntry),
                         left->entries + firstMoved, (transfer - 1) * sizeof(SettingTreeEntry));
                memcpy_s(apUnderflow->branches + 1, (transfer - 1) * sizeof(SettingTreeNode *),
                         left->branches + 1 + firstMoved, (transfer - 1) * sizeof(SettingTreeNode *));
            }
            apParent->copy(auiIndex, left, remain, 1);
            apUnderflow->branches[0] = apParent->branches[auiIndex + 1];
            apParent->branches[auiIndex + 1] = apUnderflow;
            apUnderflow->count = transfer + 1;
            left->count = remain;
            aruiHeightModified = 0;
        } else {
            apParent->branches[auiIndex + 1] = apUnderflow->branches[0];
            left->copy(2, apParent, auiIndex, 1);
            left->copy(3, apUnderflow, 0, 1);
            apUnderflow->branches[0] = freeNodes;
            apUnderflow->count = 0;
            freeNodes = apUnderflow;
            left->count = 4;
            unsigned parentCount = apParent->count - 1;
            apParent->count = parentCount;
            aruiHeightModified = parentCount < 2;
        }
    }
}
}   // namespace ns_BSTBTreePolicy_HandleUnderflow_Setting

// @f4 0x140023fe0  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_Hash_Actor {
extern "C" int BSCRC32_GenerateCRC_2(int* out, int val, void* arg);

int BSTScatterTableDefaultHashPolicy_Hash_Actor(void* a, int* aKey)
{
    int result;
    BSCRC32_GenerateCRC_2(&result, *aKey, nullptr);
    return result;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_Hash_Actor

// @f4 0x1400240b0  bsmain/Setting.h:1137
namespace ns_SettingT_GameSettingCollection_InitCollection {
struct MemoryManager;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, int alignment, int flags);
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);
void* GameSettingCollection_ctor(void* memory);
extern void* SettingT_GameSettingCollection_pCollection;
extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void SettingT_GameSettingCollection_InitCollection() {
    if (SettingT_GameSettingCollection_pCollection == 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x138, 0, 0);
        if (memory != 0) {
            SettingT_GameSettingCollection_pCollection = GameSettingCollection_ctor(memory);
        } else {
            SettingT_GameSettingCollection_pCollection = 0;
        }
    }
}
}   // namespace ns_SettingT_GameSettingCollection_InitCollection

// @f4 0x140024120  bsmain/Setting.h:1137
namespace ns_SettingT_INISettingCollection_InitCollection {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern void* SettingT_INISettingCollection_pCollection;
void MemoryManager_UpdateInitState(void*, void*);
void* MemoryManager_Allocate(void*, uint32_t, uint32_t, uint32_t);

class INISettingCollection {
public:
    virtual void anchor() {}
    uint8_t f8;
    char pad9[0x107];
    void* pHandle;
    Setting* SettingsA_m_item;
    void* SettingsA_m_pkNext;
};

void SettingT_INISettingCollection_InitCollection()
{
    if (SettingT_INISettingCollection_pCollection)
        return;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    INISettingCollection* p = (INISettingCollection*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x128, 0, 0);
    if (p) {
        p->pHandle = nullptr;
        p->f8 = 0;
        p->SettingsA_m_item = nullptr;
        p->SettingsA_m_pkNext = nullptr;
        p->INISettingCollection::INISettingCollection();
        SettingT_INISettingCollection_pCollection = p;
    } else {
        SettingT_INISettingCollection_pCollection = nullptr;
    }
}
}   // namespace ns_SettingT_INISettingCollection_InitCollection

// @f4 0x1400242c0  bspathfinding/BSPathingSolution.h:427
namespace ns_BSPathingSolution_InsertPathingNode {
extern "C" uint8_t BSTArray_BSPathingNode_BSTArrayHeapAllocator_Insert(void* p);
uint32_t BSPathingSolution_InsertPathingNode(void* self)
{
    return (uint32_t)BSTArray_BSPathingNode_BSTArrayHeapAllocator_Insert((char*)self + 0x90);
}
}   // namespace ns_BSPathingSolution_InsertPathingNode

// @f4 0x1400242e0  bscore/BSTArray.inl:1024
namespace ns_BSTArray_BSPathingNode_BSTArrayHeapAllocator_InsertUninitialized {
extern "C" uint32_t BSTArrayBase_InsertUninitialized(
    BSTArrayBase* array,
    BSTArrayBase::IAllocatorFunctor& allocator,
    void* items,
    uint32_t capacity,
    uint32_t index,
    uint32_t itemSize);

// src: BSTArrayHeapAllocator insertion wrapper
uint32_t InsertUninitialized72(BSTArrayHeapAllocator* allocator, uint32_t aiIndex)
{
    const uint32_t capacity = allocator->capacity;
    void* const items = allocator->data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(allocator);
    return BSTArrayBase_InsertUninitialized(
        reinterpret_cast<BSTArrayBase*>(allocator + 1),
        functor, items, capacity, aiIndex, 0x48);
}
}   // namespace ns_BSTArray_BSPathingNode_BSTArrayHeapAllocator_InsertUninitialized

// @f4 0x140024370  game/ai/Actor.h:2411
namespace ns_Actor_IsOnMount {
struct ExtraData;
struct BaseExtraList
{
    ExtraData* pHead;
    ExtraData** ppTail;
    const uint8_t* pFlags;
};

struct BSReadWriteLock
{
    uint32_t uiWriterThread;
    uint32_t uiLock;
};

struct ExtraDataList
{
    void* dispatch;
    BaseExtraList records;
    BSReadWriteLock lock;
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);
bool BaseExtraList_HasExtra(const BaseExtraList* records, uint8_t type);

struct ExtraDataReadScope
{
    BSReadWriteLock* lock;

    void Enter(BSReadWriteLock* target)
    {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }

    void Leave()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};

struct Actor
{
    std::aligned_storage<0x100, 8>::type referenceState;
    ExtraDataList* extraData;
    std::aligned_storage<0x334, 4>::type actorState;
    uint32_t flags;

    bool SkipExtraDataCheck() const { return (flags >> 1) & 1; }
    bool IsOnMount() const;
};

bool Actor::IsOnMount() const
{
    if (!SkipExtraDataCheck())
    {
        ExtraDataList* extraData = this->extraData;
        ExtraDataReadScope scope;
        scope.Enter(reinterpret_cast<BSReadWriteLock*>(
            reinterpret_cast<uintptr_t>(extraData) + offsetof(ExtraDataList, lock)));
        const bool present = BaseExtraList_HasExtra(&extraData->records, 0xa9);
        scope.Leave();
        if (present)
            return true;
    }
    return false;
}
}   // namespace ns_Actor_IsOnMount

// @f4 0x1400243e0  game/ai/Actor.h:708
namespace ns_Actor_IsSneaking {
struct ActorState
{
    const void* vtable;
    uint32_t movementFlags;
    uint32_t actionFlags;
};

struct Actor
{
    uint8_t actorHeader[0x128];
    ActorState state;
    bool IsSneaking();
};

bool ActorState_DoGetMoveModeBits(const ActorState* state, uint16_t mask);
bool PowerArmor_QActorInPowerArmor(Actor* actor);
bool Actor_IsOnMount(Actor* actor);

bool Actor::IsSneaking()
{
    if ((state.actionFlags & 0x3800) == 0x800 &&
        (!ActorState_DoGetMoveModeBits(&state, 0x400) || PowerArmor_QActorInPowerArmor(this)) &&
        !Actor_IsOnMount(this))
    {
        return true;
    }
    return false;
}
}   // namespace ns_Actor_IsSneaking

// @f4 0x1400244d0  bscore/BSSpinLock.h:87

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// src: PDB 1.10.155
// BSSpinLock::Lock
void BSSpinLock::Lock(const char* formal)
{
    unsigned long currentThreadId;

    currentThreadId = GetCurrentThreadId();
    if (owningThread == currentThreadId) {
        _InterlockedIncrement((long*)&lockCount);
    } else {
        unsigned int spinCount = 0;
        while (_InterlockedCompareExchange((long*)&lockCount, 1, 0) != 0) {
            unsigned long sleepMs;
            if (spinCount < 0x2710) {
                ++spinCount;
                sleepMs = 0;
            } else {
                sleepMs = 1;
            }
            Sleep(sleepMs);
        }
        owningThread = (unsigned int)currentThreadId;
        _mm_mfence();
    }
}


// @f4 0x140024550  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_MovementMessageUpdateRequestImmediate {
struct BSTEventSinkMovementMessageUpdateRequestImmediate;  // BSTEventSink<MovementMessageUpdateRequestImmediate>

// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTArrayHeapAllocator>
struct BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkMovementMessageUpdateRequestImmediate*));
}
}   // namespace ns_BSTArray_MoveItems_MovementMessageUpdateRequestImmediate

// @f4 0x140024580  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_Actor {
struct BSPointerHandleActorBSUntypedPointerHandle215;  // BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>

// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>, BSTArrayHeapAllocator>
struct BSPointerHandleActorBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSPointerHandleActorBSUntypedPointerHandle215Array::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 4  /* sizeof(BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>) */);
}
}   // namespace ns_BSTArray_MoveItems_Actor

// @f4 0x1400246f0  bscore/bstbtree.h:952
namespace ns_BSTBTreePolicy_MoveToNode_Setting {
extern "C" __declspec(dllimport) int memcpy_s(void*, size_t, const void*, size_t);

void BSTBTreePolicy_MoveToNode_Setting(void* apDestNode, uint32_t auiDestIndex, void* apSourceNode, uint32_t auiSourceIndex, uint32_t auiCount)
{
    if (auiCount == 0)
        return;
    uint64_t n1 = (uint64_t)auiCount * 16;
    memcpy_s((char*)apDestNode + (uint64_t)auiDestIndex * 16, n1,
             (char*)apSourceNode + (uint64_t)auiSourceIndex * 16, n1);
    uint64_t n2 = (uint64_t)auiCount * 8;
    memcpy_s((char*)apDestNode + (uint64_t)auiDestIndex * 8 + 0x48, n2,
             (char*)apSourceNode + (uint64_t)auiSourceIndex * 8 + 0x48, n2);
}
}   // namespace ns_BSTBTreePolicy_MoveToNode_Setting

// @f4 0x1400247e0  bscore/bstbtree.h:1100
namespace ns_BSTBTreePolicy_NewNode_Setting {
struct PoolEntry
{
    PoolEntry*& NextFree()
    {
        return *reinterpret_cast<PoolEntry**>(reinterpret_cast<uint8_t*>(this) + 0x40);
    }

    uint32_t& UsedCount()
    {
        return *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(this) + 0x68);
    }
};

struct EntryPool
{
    uint32_t allocationFlags;
    uint32_t allocatedUnits;
    void* blocks;
    PoolEntry* freeList;
};

PoolEntry* BSTObjectArenaHeapAlloc_Allocate(EntryPool* pool, size_t size);

PoolEntry* BSTBTreePolicy_NewNode_Setting(EntryPool* pool)
{
    PoolEntry* entry = pool->freeList;
    if (entry)
    {
        pool->freeList = entry->NextFree();
    }
    else
    {
        entry = BSTObjectArenaHeapAlloc_Allocate(pool, 0x80);
        pool->allocatedUnits += 4;
    }

    entry->NextFree() = 0;
    entry->UsedCount() = 0;
    return entry;
}
}   // namespace ns_BSTBTreePolicy_NewNode_Setting

// @f4 0x140024890  bsmain/Setting.h:376
namespace ns_SettingCollection_Setting_Open_BGSProcedureRange {
class Setting;
template <class T> class SettingCollection;

// src: RTTI and CommonLibF4, SettingCollection<Setting>::Open, slot 5.
extern "C" bool SettingCollection_Setting_Open_BGSProcedureRange(SettingCollection<Setting>*, bool /* write */)
{
    return false;
}
}   // namespace ns_SettingCollection_Setting_Open_BGSProcedureRange

// @f4 0x1400248a0  bscore/BSTObjectArena.h:66
namespace ns_BSTObjectArena_PageEnd_BSNavmesh {
struct Owner {
    uint8_t unk000[0x100];
    uint8_t unk100[8];

    void* BSTObjectArena_PageEnd_BSNavmesh();
};

// Returns the address of the member block at offset 0x100.
void* Owner::BSTObjectArena_PageEnd_BSNavmesh()
{
    return unk100;
}
}   // namespace ns_BSTObjectArena_PageEnd_BSNavmesh

// @f4 0x1400248b0  bscore/BSTObjectArena.h:68
namespace ns_BSTObjectArena_PageEndT_BSNavmesh {
struct Owner {
    uint8_t unk000[0x100];
    uint8_t unk100[8];

    void* BSTObjectArena_PageEndT_BSNavmesh();
};

// Returns the address of the member block at offset 0x100.
void* Owner::BSTObjectArena_PageEndT_BSNavmesh()
{
    return unk100;
}
}   // namespace ns_BSTObjectArena_PageEndT_BSNavmesh

// @f4 0x1400248c0  bscore/BSTArray.inl:367
// A read-only word at offset 8.
struct DwordAt08
{
    void* unk00;      // 00
    uint32_t unk08;   // 08
};

uint32_t BSTArray_QAllocSize_BGSProcedureRangeExecState(DwordAt08* self)
{
    return self->unk08;
}

// @f4 0x1400248d0  bscore/BSTArray.h:875
namespace ns_BSTArrayHeapAllocator_QAllocSize {
// A read-only word at offset 8 (distinct from the DwordAt08 type already in this unit).
struct BSTArrayHeapAllocator
{
    void* pBuffer;      // 00
    uint32_t iAllocSize;   // 08
    uint32_t QAllocSize();
};

uint32_t BSTArrayHeapAllocator::QAllocSize()
{
    return iAllocSize;
}
}   // namespace ns_BSTArrayHeapAllocator_QAllocSize

// @f4 0x1400248e0  shared/tesforms/character/TESRace.h:542
struct TESRace {
    char m_pad_0x0[0x1d4];
    float Data_fAngleTolerance;
    float QAngleTolerance();
};

float TESRace::QAngleTolerance() { return Data_fAngleTolerance; }

// @f4 0x1400248f0  bscore/BSTArray.inl:1546
namespace ns_BSTArrayHeapAllocator_QBuffer_BGSProcedureRange {
// The object this reads from; only the pointer it returns is known.
struct BSTArrayHeapAllocator
{
    void* pBuffer;
    void* QBuffer();
};

void* BSTArrayHeapAllocator::QBuffer()
{
    return pBuffer;
}
}   // namespace ns_BSTArrayHeapAllocator_QBuffer_BGSProcedureRange

// @f4 0x140024900  bsmain/Setting.h:1131
extern void* SettingT_GameSettingCollection_pCollection;
void SettingT_GameSettingCollection_InitCollection();

void* SettingT_GameSettingCollection_QCollection()
{
    SettingT_GameSettingCollection_InitCollection();
    return SettingT_GameSettingCollection_pCollection;
}

// @f4 0x140024920  bsmain/Setting.h:1131
namespace ns_SettingT_INISettingCollection_QCollection {
extern void* SettingT_INISettingCollection_pCollection;
void SettingT_INISettingCollection_InitCollection();

void* SettingT_INISettingCollection_QCollection()
{
    SettingT_INISettingCollection_InitCollection();
    return SettingT_INISettingCollection_pCollection;
}
}   // namespace ns_SettingT_INISettingCollection_QCollection

// @f4 0x1400249a0  shared/ai/BGSProcedure.h:342
namespace ns_BGSProcedureTyped_QExpectedParamName_kProcedureRangeParamTypes {

extern const BGSProcedureParamInfo kProcedureRangeParamTypes_2[];

// src: RTTI on the procedure parameter table, whose first entry is named "MinDistance".
// Looks up the parameter name stored in the table entry for the given index.
const char* BGSProcedureTyped_QExpectedParamName_kProcedureRangeParamTypes(const void* object, uint32_t iparamIndex)
{
    return kProcedureRangeParamTypes_2[iparamIndex].name;
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamName_kProcedureRangeParamTypes

// @f4 0x1400249c0  shared/ai/BGSProcedure.h:336
namespace ns_BGSProcedureTyped_QExpectedParamType_kProcedureRangeParamTypes {
extern void* kProcedureRangeParamTypes_0_pTypeCheck[1];

void* BGSProcedureTyped_QExpectedParamType_kProcedureRangeParamTypes(void* self, uint32_t iparamIndex)
{
    return kProcedureRangeParamTypes_0_pTypeCheck[(uint64_t)iparamIndex * 3];
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamType_kProcedureRangeParamTypes

// @f4 0x1400249e0  shared/ai/BGSProcedure.h:348
namespace ns_BGSProcedureTyped_QExpectedParamTypeName_kProcedureRangeParamTypes {
struct IPackageDataTypeCheck
{
    virtual ~IPackageDataTypeCheck();
    virtual const void* GetTypeInfo() const;
};

struct ProcedureParameterInfo
{
    const IPackageDataTypeCheck* type;
    const char* name;
    const void* defaultValue;
};

extern const ProcedureParameterInfo kProcedureRangeParamTypes_0_pTypeCheck[];

struct RangeProcedure
{
    const void* BGSProcedureTyped_QExpectedParamTypeName_kProcedureRangeParamTypes(uint32_t parameterIndex) const;
};

const void* RangeProcedure::BGSProcedureTyped_QExpectedParamTypeName_kProcedureRangeParamTypes(uint32_t iparamIndex) const
{
    return kProcedureRangeParamTypes_0_pTypeCheck[iparamIndex].type->GetTypeInfo();
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamTypeName_kProcedureRangeParamTypes

// @f4 0x140024a00  shared/tesforms/world/TESObjectREFR.h:674
namespace ns_TESObjectREFR_QExtra_BGSProcedureRange {
class ExtraDataList;
struct TESObjectREFR {
    uint8_t unk000[0x100];
    ExtraDataList* spExtraList;

    void* TESObjectREFR_QExtra_BGSProcedureRange();
};

// Returns the pointer stored at offset 0x100.
void* TESObjectREFR::TESObjectREFR_QExtra_BGSProcedureRange()
{
    return spExtraList;
}
}   // namespace ns_TESObjectREFR_QExtra_BGSProcedureRange

// @f4 0x140024a10  bspathfinding/BSPathingRequest.h:281
namespace ns_BSPathingRequest_QGoal {
struct BSPathingRequest
{
    uint8_t unk00[0x48];
    uint8_t value; // 0x48
    uint8_t* QGoal();
};

// Returns the address of the member at offset 0x48.
uint8_t* BSPathingRequest::QGoal()
{
    return &value;
}
}   // namespace ns_BSPathingRequest_QGoal

// @f4 0x140024a20  bscore/bstsingleton.h:336
namespace ns_BSTSingletonExplicit_BSPathing_QInstance {
extern void* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;

// Returns the pointer stored in the global BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS.
void* BSTSingletonExplicit_BSPathing_QInstance()
{
    return BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;
}
}   // namespace ns_BSTSingletonExplicit_BSPathing_QInstance

// @f4 0x140024a30  bscore/bstsingleton.h:200
namespace ns_BSTSingletonSDM_QInstance_BGSRangeFormationsSingleton {
extern void* BSTSingletonSDMBase_pinstanceS_BGSRangeFormationsSingleton;

// Returns the pointer stored in the global BSTSingletonSDMBase_pinstanceS_BGSRangeFormationsSingleton.
void* BSTSingletonSDM_QInstance_BGSRangeFormationsSingleton()
{
    return BSTSingletonSDMBase_pinstanceS_BGSRangeFormationsSingleton;
}
}   // namespace ns_BSTSingletonSDM_QInstance_BGSRangeFormationsSingleton

// @f4 0x140024a40  bscore/bstsingleton.h:200
namespace ns_BSTSingletonSDM_MenuTopicManager_BSTSingletonSDMOpStaticBuffer_QInstance {
extern void* BSTSingletonSDMBase_pinstanceS_MenuTopicManager;

// Returns the pointer stored in the global BSTSingletonSDMBase_pinstanceS_MenuTopicManager.
void* BSTSingletonSDM_MenuTopicManager_BSTSingletonSDMOpStaticBuffer_QInstance()
{
    return BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
}
}   // namespace ns_BSTSingletonSDM_MenuTopicManager_BSTSingletonSDMOpStaticBuffer_QInstance

// @f4 0x140024a50  bscore/bstsingleton.h:200
namespace ns_BSTSingletonSDM_PlayerCamera_BSTSingletonSDMOpStaticBuffer_QInstance {
extern void* BSTSingletonSDMBase_pinstanceS_PlayerCamera;

// Returns the pointer stored in the global BSTSingletonSDMBase_pinstanceS_PlayerCamera.
void* BSTSingletonSDM_PlayerCamera_BSTSingletonSDMOpStaticBuffer_QInstance()
{
    return BSTSingletonSDMBase_pinstanceS_PlayerCamera;
}
}   // namespace ns_BSTSingletonSDM_PlayerCamera_BSTSingletonSDMOpStaticBuffer_QInstance

// @f4 0x140024a60  bscore/bstsingleton.h:138
extern void* BSTSingletonSDMBase_pinstanceS_BGSRangeFormationsSingleton;

// Returns the pointer stored in the global BSTSingletonSDMBase_pinstanceS_BGSRangeFormationsSingleton.
void* BSTSingletonSDMBase_QInstance_BGSRangeFormationsSingleton()
{
    return BSTSingletonSDMBase_pinstanceS_BGSRangeFormationsSingleton;
}

// @f4 0x140024a70  bscore/bstsingleton.h:138
namespace ns_BSTSingletonSDMBase_QInstance_MenuTopicManager {
extern void* BSTSingletonSDMBase_pinstanceS_MenuTopicManager;

// Returns the pointer stored in the global BSTSingletonSDMBase_pinstanceS_MenuTopicManager.
void* BSTSingletonSDMBase_QInstance_MenuTopicManager()
{
    return BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
}
}   // namespace ns_BSTSingletonSDMBase_QInstance_MenuTopicManager

// @f4 0x140024a80  bscore/bstsingleton.h:138
namespace ns_BSTSingletonSDMBase_QInstance_PlayerCamera {
extern void* BSTSingletonSDMBase_pinstanceS_PlayerCamera;

// Returns the pointer stored in the global BSTSingletonSDMBase_pinstanceS_PlayerCamera.
void* BSTSingletonSDMBase_QInstance_PlayerCamera()
{
    return BSTSingletonSDMBase_pinstanceS_PlayerCamera;
}
}   // namespace ns_BSTSingletonSDMBase_QInstance_PlayerCamera

// @f4 0x140024a90  bscore/bstsingleton.h:81
namespace ns_BSTSingletonSDMBase_QInstancePtr_BGSRangeFormationsSingleton {
extern void* BSTSingletonSDMBase_pinstanceS_BGSRangeFormationsSingleton;

// Returns the address of the global slot BSTSingletonSDMBase_pinstanceS_BGSRangeFormationsSingleton.
void** BSTSingletonSDMBase_QInstancePtr_BGSRangeFormationsSingleton()
{
    return &BSTSingletonSDMBase_pinstanceS_BGSRangeFormationsSingleton;
}
}   // namespace ns_BSTSingletonSDMBase_QInstancePtr_BGSRangeFormationsSingleton

// @f4 0x140024aa0  bscore/bstsingleton.h:81
namespace ns_BSTSingletonSDMBase_QInstancePtr_MenuTopicManager {
extern void* BSTSingletonSDMBase_pinstanceS_MenuTopicManager;

// Returns the address of the global slot BSTSingletonSDMBase_pinstanceS_MenuTopicManager.
void** BSTSingletonSDMBase_QInstancePtr_MenuTopicManager()
{
    return &BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
}
}   // namespace ns_BSTSingletonSDMBase_QInstancePtr_MenuTopicManager

// @f4 0x140024ab0  bscore/bstsingleton.h:81
namespace ns_BSTSingletonSDMBase_QInstancePtr_PlayerCamera {
extern void* BSTSingletonSDMBase_pinstanceS_PlayerCamera;

// Returns the address of the global slot BSTSingletonSDMBase_pinstanceS_PlayerCamera.
void** BSTSingletonSDMBase_QInstancePtr_PlayerCamera()
{
    return &BSTSingletonSDMBase_pinstanceS_PlayerCamera;
}
}   // namespace ns_BSTSingletonSDMBase_QInstancePtr_PlayerCamera

// @f4 0x140024ac0  shared/ai/IPackageData.h:153
namespace ns_BGSPackageDataTypeCheck_BGSPackageDataInt_BGSPackageDataInt_QInstanceS {
class BGSPackageDataInt {};
template <class A, class B>
class BGSPackageDataTypeCheck {
public:
    virtual void anchor() {}
};

extern uint32_t BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataInt;
extern void* BGSPackageDataTypeCheck_Instance_BGSPackageDataInt;
extern char atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataInt;
void atexit_atonexit(void*);

void* BGSPackageDataTypeCheck_BGSPackageDataInt_BGSPackageDataInt_QInstanceS()
{
    uint32_t f = BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataInt;
    if ((f & 1) == 0) {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataInt = f | 1;
        BGSPackageDataTypeCheck<BGSPackageDataInt, BGSPackageDataInt> tmp;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataInt = *(void**)&tmp;
        atexit_atonexit(&atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataInt);
    }
    return &BGSPackageDataTypeCheck_Instance_BGSPackageDataInt;
}
}   // namespace ns_BGSPackageDataTypeCheck_BGSPackageDataInt_BGSPackageDataInt_QInstanceS

// @f4 0x140024ce0  shared/ai/BGSProcedure.h:313
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureRangeParamTypes_QType {
class BSFixedString;
extern BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureRangeParamTypes;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureRangeParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureRangeParamTypes> {
public:
    virtual const BSFixedString& QType() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureRangeParamTypes>::QType() const
{
    return BGSProcedureTyped_ProcedureTypeName_kProcedureRangeParamTypes;
}
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureRangeParamTypes_QType

// @f4 0x140024cf0  shared/ai/BGSTypedItem.h:46
namespace ns_BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_QType {
extern char BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_TypeName;

class BGSProcedureRangeExecState
{
public:
    const void* BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_QType() const;
};

const void* BGSProcedureRangeExecState::BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_QType() const
{
    return &BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_TypeName;
}
}   // namespace ns_BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_QType

// @f4 0x140024d00  shared/ai/BGSNamedPackageData.h:383
namespace ns_BGSPackageDataBasicTemplate_QTypeS_int {
extern void* kPackageDataIntTypeName;

// Returns the address of the global slot kPackageDataIntTypeName.
void** BGSPackageDataBasicTemplate_QTypeS_int()
{
    return &kPackageDataIntTypeName;
}
}   // namespace ns_BGSPackageDataBasicTemplate_QTypeS_int

// @f4 0x140024d10  shared/ai/BGSProcedure.h:314
extern void* BGSProcedureTyped_ProcedureTypeName_kProcedureRangeParamTypes;

// Returns the address of the global slot BGSProcedureTyped_ProcedureTypeName_kProcedureRangeParamTypes.
void** BGSProcedureTyped_BGSProcedureBase_kProcedureRangeParamTypes_QTypeS()
{
    return &BGSProcedureTyped_ProcedureTypeName_kProcedureRangeParamTypes;
}

// @f4 0x140024d20  shared/misc/handletypes.h:118
namespace ns_HandleDetail_AsKeyStorage_QValue_RangeFollowerInfo {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* HandleDetail_AsKeyStorage_QValue_RangeFollowerInfo(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_HandleDetail_AsKeyStorage_QValue_RangeFollowerInfo

// @f4 0x140024d30  shared/misc/handletypes.h:118
namespace ns_HandleDetail_AsKeyStorage_QValue_RangeLeaderInfo {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* HandleDetail_AsKeyStorage_QValue_RangeLeaderInfo(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_HandleDetail_AsKeyStorage_QValue_RangeLeaderInfo

// @f4 0x140024d40  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_RangeFollowerInfo {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_RangeFollowerInfo(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_RangeFollowerInfo

// @f4 0x140024d50  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_RangeLeaderInfo {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_RangeLeaderInfo(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_RangeLeaderInfo

// @f4 0x140024d60  bsmain/Setting.h:622
namespace ns_SettingCollectionMap_Entry_QValue {
struct Object
{
    uint8_t unk00[0x8];
    uint64_t value; // 0x08
};

// Returns the 64-bit field at offset 0x8.
uint64_t SettingCollectionMap_Entry_QValue(const Object* object)
{
    return object->value;
}
}   // namespace ns_SettingCollectionMap_Entry_QValue

// @f4 0x140024d70  bspathfinding/BSNavmesh.h:475
// Returns the address of the member that starts 0x1F0 bytes into the object.
void* BSNavmesh_QWaypoints(uint8_t* object)
{
    return object + 0x1F0;
}

// @f4 0x140024d80  bscore/bstsingleton.h:306
namespace ns_BSTSingletonExplicit_BSPathing_QinstancePtr {
extern void* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;

// Returns the address of the global slot BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS.
void** BSTSingletonExplicit_BSPathing_QinstancePtr()
{
    return &BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;
}
}   // namespace ns_BSTSingletonExplicit_BSPathing_QinstancePtr

// @f4 0x140024d90  bscore/BSRandom.h:101
namespace ns_RandomFloatTwoPi {
namespace BSRandom
{
    float FloatTwoPi();
}

// src: PC_PDB_2019 0x140024d90
float RandomFloatTwoPi()
{
    return BSRandom::FloatTwoPi();
}
}   // namespace ns_RandomFloatTwoPi

// @f4 0x140024da0  bspathfinding/bspathingstream.h:314
namespace ns_BSPathingStream_Trait_float_Read {
struct BSPathingStreamRead {
    virtual void s0();
    virtual void s1();
};


void BSPathingStream_Trait_float_Read(__int64 arStream)
{
    (*(__int64*)((char*)((__int64)(arStream))));
    ((BSPathingStreamRead*)((__int64)(arStream)))->s1();
    return;
}
}   // namespace ns_BSPathingStream_Trait_float_Read

// @f4 0x140024db0  bspathfinding/bspathingstream.h:326
namespace ns_BSPathingStream_Trait_Read_BSPathingRequest {
struct BSPathingStreamRead {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
};


void BSPathingStream_Trait_Read_BSPathingRequest(__int64 arStream)
{
    (*(__int64*)((char*)((__int64)(arStream))));
    ((BSPathingStreamRead*)((__int64)(arStream)))->s13();
    return;
}
}   // namespace ns_BSPathingStream_Trait_Read_BSPathingRequest

// @f4 0x140024dc0  bspathfinding/bspathingstream.h:69
namespace ns_BSPathingStream_Trait_BSPathingLocation_Read {
void BSPathingLocation_Read(void*, void*);

bool BSPathingStream_Trait_BSPathingLocation_Read(void* arStream, void* arVal)
{
    BSPathingLocation_Read(arVal, arStream);
    return true;
}
}   // namespace ns_BSPathingStream_Trait_BSPathingLocation_Read

// @f4 0x140024ee0  bsmain/Setting.h:498
namespace ns_SettingCollection_Setting_ReadSettings {
struct Obj {
    char m_pad_0x0[0x110];
    void* m_value;
};

bool SettingCollection_Setting_ReadSettings(Obj* self) { return self->m_value != 0; }
}   // namespace ns_SettingCollection_Setting_ReadSettings

// @f4 0x140024fa0  bsmain/Setting.h:719
namespace ns_SettingCollectionMap_Setting_ReadSettings {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

class Collection;

struct Closure
{
    bool* result;
    Collection* owner;
};

struct Node;
void BSTBTreePolicy_IterateNode_lambda_8070c6ed(Node* node, Closure* closure) throw();

class Collection
{
public:
    bool SettingCollectionMap_Setting_ReadSettings();

    char pad00[0x110];
    void* items;                // 0x110
    char pad118[0x128 - 0x118];
    Node* root;       // 0x128
};

bool Collection::SettingCollectionMap_Setting_ReadSettings()
{
    ScopedMemoryContext scope(0x63);
    bool bres = items != 0;
    if (bres)
    {
        Closure closure = { &bres, this };
        if (root)
            BSTBTreePolicy_IterateNode_lambda_8070c6ed(root, &closure);
    }
    return bres;
}
}   // namespace ns_SettingCollectionMap_Setting_ReadSettings

// @f4 0x140025020  bsmain/Setting.h:389
// Always false (a trivial override).
bool SettingCollection_Setting_ReadSettingsFromProfile()
{
    return false;
}

// @f4 0x140025030  bscore/BSTArray.h:844
namespace ns_BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_Reallocate {
class PinnedArrayAllocator;
void BSTArrayHeapAllocator_Reallocate(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_Reallocate();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_Reallocate()
{
    BSTArrayHeapAllocator_Reallocate(allocator);
}
}   // namespace ns_BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_Reallocate

// @f4 0x1400251f0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_RangeFollowerInfo {
struct MemoryManager;
extern "C" void  MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
extern "C" void  MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
extern "C" void  BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern "C" uint32_t      MemoryManager_Instance_uiinitFence;

struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};


struct BSTScatterTable;
extern "C" void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange_3(
    BSTScatterTable*   table,
    ScatterTableEntry* entries,
    uint32_t           hash,
    ScatterTableEntry* sourceEntry);

struct BSTScatterTable {
    uint32_t                 tableFlags;
    uint32_t                 capacity;
    uint32_t                 freeCount;
    uint32_t                 lastFree;
    const ScatterTableEntry* sentinel;
    uint64_t                 allocatorTag;
    ScatterTableEntry*       entries;

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_RangeFollowerInfo();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_RangeFollowerInfo() {
    uint32_t           oldCapacity = capacity;
    ScatterTableEntry* oldEntries  = entries;
    uint32_t           newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterTableEntry* newEntries = static_cast<ScatterTableEntry*>(MemoryManager_Allocate(
        MemoryManager::GetSingleton(),
        static_cast<size_t>(newCapacity) * sizeof(ScatterTableEntry),
        0,
        false));
    capacity  = newCapacity;
    freeCount = newCapacity;
    entries   = newEntries;
    lastFree  = newCapacity;

    if (newEntries) {
        ScatterTableEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterTableEntry* entry     = oldEntries;
        uint32_t           remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange_3(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_RangeFollowerInfo

// @f4 0x140025300  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_RangeLeaderInfo {
struct MemoryManager;
extern "C" void  MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
extern "C" void  MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
extern "C" void  BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern "C" uint32_t      MemoryManager_Instance_uiinitFence;

struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};


struct BSTScatterTable;
extern "C" void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange_4(
    BSTScatterTable*   table,
    ScatterTableEntry* entries,
    uint32_t           hash,
    ScatterTableEntry* sourceEntry);

struct BSTScatterTable {
    uint32_t                 tableFlags;
    uint32_t                 capacity;
    uint32_t                 freeCount;
    uint32_t                 lastFree;
    const ScatterTableEntry* sentinel;
    uint64_t                 allocatorTag;
    ScatterTableEntry*       entries;

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_RangeLeaderInfo();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_RangeLeaderInfo() {
    uint32_t           oldCapacity = capacity;
    ScatterTableEntry* oldEntries  = entries;
    uint32_t           newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterTableEntry* newEntries = static_cast<ScatterTableEntry*>(MemoryManager_Allocate(
        MemoryManager::GetSingleton(),
        static_cast<size_t>(newCapacity) * sizeof(ScatterTableEntry),
        0,
        false));
    capacity  = newCapacity;
    freeCount = newCapacity;
    entries   = newEntries;
    lastFree  = newCapacity;

    if (newEntries) {
        ScatterTableEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterTableEntry* entry     = oldEntries;
        uint32_t           remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange_4(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_RangeLeaderInfo

// @f4 0x1400254e0  bscore/BSSimpleList.inl:125
namespace ns_BSSimpleList_Setting_Remove {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);

// Singly linked list whose first node is stored inline in the list.
struct ListNode
{
    void* item;
    ListNode* next;
};

typedef void (*NodeDeleter)(ListNode* node, void* context);

void BSSimpleList_Setting_RemoveAll(ListNode* node, int flags);

// Removes the first node holding *item; the removed node goes to deleter, or is freed when there is none.
void BSSimpleList_Setting_Remove(ListNode* list, void* const* item, NodeDeleter apDeallocateFn, void* apArg)
{
    void* value = *item;
    if (!value)
        return;
    ListNode* second = list->next;
    if (!second && !list->item)
        return;
    ListNode* prev = list;
    ListNode* node = list;
    do {
        if (node->item == value)
            break;
        prev = node;
        node = node->next;
    } while (node);
    if (!node)
        return;
    if (node == list) {
        if (second) {
            list->next = second->next;
            list->item = second->item;
            second->next = 0;
            if (apDeallocateFn)
                apDeallocateFn(second, apArg);
            else
            {
                BSSimpleList_Setting_RemoveAll(second, 0);
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, second, false);
            }
        } else {
            list->item = 0;
        }
    } else {
        prev->next = node->next;
        node->next = 0;
        if (apDeallocateFn)
            apDeallocateFn(node, apArg);
        else
        {
            BSSimpleList_Setting_RemoveAll(node, 0);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, false);
        }
    }
}
}   // namespace ns_BSSimpleList_Setting_Remove

// @f4 0x140025610  bscore/BSTArray.inl:1040
namespace ns_BSTArray_Remove_Actor {
void BSTArrayBase_MoveItems(void* base, void* data, uint32_t dstIndex, uint32_t srcIndex, uint32_t moveCount, uint32_t elemSize);

struct ArrayAlloc {  // src: reasoned
    uint32_t* data;
    uint32_t capacity;
};

struct BSTArrayBase {  // src: RTTI
    uint32_t size;

    void ResizeZeroIfAllocated(const uint32_t* buf) {
        if (buf) {
            size = 0;
        }
    }
};

struct Uint32Array {  // src: reasoned
    ArrayAlloc alloc;
    BSTArrayBase base;

    void Clear() {
        base.ResizeZeroIfAllocated(alloc.data);
    }

    void BSTArray_Remove_Actor(uint32_t index, uint32_t count);  // src: reasoned
};

void Uint32Array::BSTArray_Remove_Actor(uint32_t aiIndex, uint32_t aiHowMany) {
    if (aiHowMany == base.size) {
        Clear();
    } else {
        BSTArrayBase_MoveItems(&base, alloc.data, aiIndex, aiIndex + aiHowMany, base.size - aiIndex - aiHowMany, sizeof(uint32_t));
        base.size -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_Remove_Actor

// @f4 0x140025670  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_RangeFollowerInfo {
// Removes a 32-bit key from the owner's scatter table; returns whether it was there.

typedef unsigned int uint32_t;

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);  // the engine's hash of a 32-bit key

inline uint32_t HashKey(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

// A BSTScatterTable keyed by 32-bit values; a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Entry;

    // Removes the key from the chain of its bucket. The last argument is a one-byte out flag that this callee
    // leaves unset.
    bool BSTScatterTableKernel_ConditionalRemoveAt_RangeFollowerInfo(Entry* table, uint32_t hash, const uint32_t& key, bool& flag);

    bool Remove(const uint32_t& key)
    {
        uint32_t hash = HashKey(key);
        bool flag;
        return BSTScatterTableKernel_ConditionalRemoveAt_RangeFollowerInfo(entries, hash, key, flag);
    }

    unsigned char unknown000[0x20];
    Entry* entries;
};

class TableOwner
{
public:
    bool BSTHashMapBase_Remove_RangeFollowerInfo(const uint32_t& key);

    unsigned char unknown000[8];
    ScatterTable table;
};

bool TableOwner::BSTHashMapBase_Remove_RangeFollowerInfo(const uint32_t& aKey)
{
    return table.Remove(aKey);
}
}   // namespace ns_BSTHashMapBase_Remove_RangeFollowerInfo

// @f4 0x1400256d0  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_RangeFollowerInfo {
// Removes a key from the chain of its bucket in a scatter table, for callers that do not want the removed key and
// value back; returns whether the key was there.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

// A BSTScatterTable keyed by 32-bit values; a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Pair
    {
        uint32_t key;
        uint64_t value;
    };

    struct Entry
    {
        Pair pair;
        Entry* next;
    };

    // The last argument receives the removed key and value (this callee does not fill it).
    bool BSTScatterTableKernel_ConditionalRemoveAt_RangeFollowerInfo(Entry* table, uint32_t hash, const uint32_t& key, Pair& removed);
    bool BSTScatterTableKernel_Remove_RangeFollowerInfo(Entry* table, uint32_t hash, const uint32_t& key);
};

bool ScatterTable::BSTScatterTableKernel_Remove_RangeFollowerInfo(Entry* apTable, uint32_t auiHashValue, const uint32_t& aKey)
{
    Pair functor;
    return BSTScatterTableKernel_ConditionalRemoveAt_RangeFollowerInfo(apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_RangeFollowerInfo

// @f4 0x1400256f0  bsmain/Setting.h:872
namespace ns_SettingCollectionList_Setting_Remove {
extern "C" void BSSimpleList_Setting_Remove(void*, void*, void*, void*);
void SettingCollectionList_Setting_Remove(void* self, void* apSetting)
{
    BSSimpleList_Setting_Remove((char*)self + 0x118, &apSetting, 0, 0);
}
}   // namespace ns_SettingCollectionList_Setting_Remove

// @f4 0x140025720  bsmain/Setting.h:664
namespace ns_SettingCollectionMap_Setting_Remove {
struct Setting {
    const void* dispatch;
    union {
        bool boolean;
        int32_t integer;
        float real;
        const char* string;
    } value;
    const char* key;
};

struct SettingTreeNode;
struct SettingTreeState {
    uint32_t size;
    uint32_t allocated;
    SettingTreeNode* root;
    SettingTreeNode* available;
};

struct SettingKeyCompare {};
struct SettingTree {
    SettingKeyCompare compare;
    SettingTreeState state;
};

struct SettingCollectionMap {
    const void* dispatch;
    char settingFile[260];
    void* handle;
    SettingTree settings;
    void Remove(const Setting* setting);
};

BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
bool BSTBTreePolicy_RemoveImpl_Setting(SettingTreeState* state, const BSFixedString* key);
void BSFixedString_dtor(BSFixedString* string);

// RTTI: SettingCollectionMap<Setting>, slot 2 (Remove).
void SettingCollectionMap::Remove(const Setting* setting)
{
    if (setting && setting->key) {
        BSFixedString key;
        BSTBTreePolicy_RemoveImpl_Setting(&settings.state, BSFixedString_ctor_char(&key, setting->key));
        BSFixedString_dtor(&key);
    }
}
}   // namespace ns_SettingCollectionMap_Setting_Remove

// @f4 0x140025760  bscore/BSSimpleList.inl:19
namespace ns_BSSimpleList_Setting_RemoveAll {
// BSSimpleList_Setting_RemoveAll: empties a singly linked list (BSSimpleList, name after CommonLibF4): each node after the head is
// unlinked and handed to the callback, or, without one, deleted (a node's destructor empties its own tail). The list
// is a private stand-in until include/ has it.

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

static inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

struct SimpleList
{
    typedef void (*NodeCallback)(SimpleList* node, void* argument);

    ~SimpleList() { BSSimpleList_Setting_RemoveAll(0, 0); }
    static void operator delete(void* pointer) { GetMemoryManager().Deallocate(pointer, false); }

    void BSSimpleList_Setting_RemoveAll(NodeCallback callback, void* argument);

    void* item;
    SimpleList* next;
};

void SimpleList::BSSimpleList_Setting_RemoveAll(NodeCallback apDeallocateFn, void* apArg)
{
    while (next)
    {
        SimpleList* rest = next->next;
        next->next = 0;
        if (apDeallocateFn)
            apDeallocateFn(next, apArg);
        else
            delete next;
        next = rest;
    }
    item = 0;
}
}   // namespace ns_BSSimpleList_Setting_RemoveAll

// @f4 0x140025830  bscore/BSTArray.inl:1076
namespace ns_BSTArray_RemoveAt_Actor {

// The packed index and age of a handle.  src: PC_PDB_2019 (class name)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t handle;
};


// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // Destroys count elements from index and closes the gap.
    void Remove(uint32_t index, uint32_t count)
    {
        T* items = static_cast<T*>(this->data);
        if (count == size) {
            if (items) {
                for (uint32_t i = 0; i < size; ++i) {
                    items[i].~T();
                }
                size = 0;
            }
        } else {
            for (uint32_t i = 0; i < count; ++i) {
                items[index + i].~T();
            }
            MoveItems(items, index, index + count, size - index - count, sizeof(T));
            size -= count;
        }
    }

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x140025830
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> aWhere)
{
    uint32_t index = IndexOf(aWhere);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > > BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > >);
}   // namespace ns_BSTArray_RemoveAt_Actor

// @f4 0x1400258d0  bscore/bsthashmap.h:410
namespace ns_BSTHashMapBase_RemoveAt_RangeLeaderInfo {
struct Object
{
    uint8_t unknown000[8];
    uint8_t unknown008;
};

void BSTScatterTableBase_RemoveAtImpl_RangeLeaderInfo(uint8_t* field, void* value);

void* BSTHashMapBase_RemoveAt_RangeLeaderInfo(Object* object, void* value)
{
    BSTScatterTableBase_RemoveAtImpl_RangeLeaderInfo(&object->unknown008, value);
    return value;
}
}   // namespace ns_BSTHashMapBase_RemoveAt_RangeLeaderInfo

// @f4 0x1400258f0  bscore/BSTScatterTable.h:1442
namespace ns_BSTScatterTableBase_RemoveAtImpl_RangeLeaderInfo {
struct HashEntry
{
    uint32_t key;
    void* value;
    HashEntry* next;
};

struct HashIterator
{
    HashEntry* entry;
    HashEntry* limit;

    void Set(HashEntry* current, HashEntry* end)
    {
        entry = current;
        limit = end;
    }
};

struct HashTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
    void* allocator;
    HashEntry* entries;
};

void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

HashIterator* BSTScatterTableBase_RemoveAtImpl_RangeLeaderInfo(HashTable* table, HashIterator* result, const HashIterator& aWhere)
{
    HashEntry* entry = aWhere.entry;
    if (entry)
    {
        HashEntry* removed = entry->next;
        if (removed)
        {
            if (removed == table->chainEnd)
            {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, entry->key, 0);
                const size_t index = size_t(table->capacity - 1) & size_t(hash);
                HashEntry* head = table->entries + index;
                if (head != entry)
                {
                    HashEntry* predecessor = head;
                    while (predecessor->next != entry)
                        predecessor = predecessor->next;
                    predecessor->next = table->chainEnd;
                }
                removed = entry;
                ++entry;
            }
            else
            {
                entry->key = removed->key;
                entry->value = removed->value;
                entry->next = removed->next;
                if (removed < entry)
                    ++entry;
            }
            removed->next = nullptr;
            ++table->freeCount;
        }

        HashEntry* limit = aWhere.limit;
        bool occupied = false;
        while (!occupied && entry < limit)
        {
            if (entry->next)
                occupied = true;
            else
                ++entry;
        }
    }
    result->Set(entry, aWhere.limit);
    return result;
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_RangeLeaderInfo

// @f4 0x1400259f0  bscore/bstbtree.h:767
namespace ns_BSTBTreePolicy_RemoveEntryFromNonLeaf_Setting {
// One entry of a setting tree node: 16 bytes (layout not used here).
struct SettingTreeEntry
{
	void* m_key;
	void* m_value;
};

// A node of the settings B-tree: up to four entries, five children, the entry count at +0x68.
struct SettingTreeNode
{
	SettingTreeEntry m_entries[4];
	SettingTreeNode* m_children[5];
	unsigned int m_count;
};

class SettingTree
{
public:
	void RestoreUnderflow(SettingTreeNode* a_node, SettingTreeNode* a_child, unsigned int& a_underflow, unsigned int a_index);

	void BSTBTreePolicy_RemoveEntryFromNonLeaf_Setting(SettingTreeNode* a_target, SettingTreeNode* a_node, unsigned int& a_underflow, unsigned int a_index);
};

// Replaces entry a_index of a_target by the last entry of the rightmost leaf under a_node (the in-order predecessor),
// with the child pointer that follows it, and reports whether that leaf fell below two entries; on the way back up
// each level repairs an underflow through RestoreUnderflow.
void SettingTree::BSTBTreePolicy_RemoveEntryFromNonLeaf_Setting(SettingTreeNode* apNode, SettingTreeNode* apNextNode, unsigned int& aruiHeightModified, unsigned int auiRight)
{
	unsigned int last = apNextNode->m_count - 1;
	SettingTreeNode* child = apNextNode->m_children[last + 1];
	if (child)
	{
		BSTBTreePolicy_RemoveEntryFromNonLeaf_Setting(apNode, child, aruiHeightModified, auiRight);
		if (aruiHeightModified)
			RestoreUnderflow(apNextNode, child, aruiHeightModified, apNextNode->m_count);
		return;
	}

	apNextNode->m_children[last + 1] = apNode->m_children[auiRight + 1];
	memcpy_s(&apNode->m_entries[auiRight], sizeof(SettingTreeEntry), &apNextNode->m_entries[last], sizeof(SettingTreeEntry));
	memcpy_s(apNode->m_children + 1 + auiRight, sizeof(SettingTreeNode*), apNextNode->m_children + 1 + last, sizeof(SettingTreeNode*));
	apNextNode->m_count = last;
	aruiHeightModified = last < 2;
}
}   // namespace ns_BSTBTreePolicy_RemoveEntryFromNonLeaf_Setting

// @f4 0x140025af0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_MovementMessageUpdateRequestImmediate {
void BSTArray_RemoveFast_MovementMessageUpdateRequestImmediate(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_MovementMessageUpdateRequestImmediate

// @f4 0x140025b50  bscore/BSTArray.inl:1121
namespace ns_BSTArray_RemoveFast_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_BSTArrayIterator {
template<unsigned Bits, unsigned AgeShift> class BSUntypedPointerHandle {
    unsigned value;
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

template<class T> class BSTArrayIterator {
public:
    T* current;
    template<class A> BSTArrayIterator(A& a, unsigned i) {
        if (a.size == 0)
            current = 0;
        else
            current = a.GetData() + i;
    }
    BSTArrayIterator(const BSTArrayIterator& other) : current(other.current) {}
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(this->data); }
    unsigned IndexOf(BSTArrayIterator<T> it) {
        return static_cast<unsigned>(it.current - GetData());
    }
    BSTArrayIterator<T> RemoveFast(BSTArrayIterator<T> aWhere);
};
typedef BSTArray<ActorHandle, BSTArrayHeapAllocator> ActorHandleArray;
typedef BSTArrayIterator<ActorHandle> ActorHandleIterator;

template<>
// src: PC_PDB_2019 0x140025b50
ActorHandleIterator ActorHandleArray::RemoveFast(ActorHandleIterator aWhere)
{
    unsigned index = IndexOf(aWhere);
    unsigned remaining = size - index - 1;
    unsigned moved = remaining < 1 ? remaining : 1;
    MoveItems(GetData(), index, size - moved, moved, sizeof(ActorHandle));
    --size;
    return ActorHandleIterator(*this, index);
}
}   // namespace ns_BSTArray_RemoveFast_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_BSTArrayIterator

// @f4 0x140025be0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_uint {
struct BSPointerHandleActorBSUntypedPointerHandle215;  // BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>

// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>, BSTArrayHeapAllocator>
struct BSPointerHandleActorBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast_Actor(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSPointerHandleActorBSUntypedPointerHandle215Array::BSTArray_RemoveFast_Actor(uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t remaining = size - aiIndex - aiHowMany;
    uint32_t moveCount = remaining < aiHowMany ? remaining : aiHowMany;
    MoveItems(data, aiIndex, size - moveCount, moveCount, 4  /* sizeof(BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>) */);
    size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_uint

// @f4 0x140025c40  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_BSNavmesh {
void BSTObjectArenaScrapAlloc_Deallocate(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void BSTObjectArena_RemoveHeadPage_BSNavmesh(NodeQueue* queue, bool abFreeMemory)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->unk28 = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (abFreeMemory)
	{
		BSTObjectArenaScrapAlloc_Deallocate(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BSNavmesh

// @f4 0x140025cc0  bscore/bstbtree.h:326
namespace ns_BSTBTreePolicy_RemoveImpl_Setting {
// BSTBTreePolicy<BSFixedString,Setting*,SettingCollectionMap<Setting>::Entry,BSTObjectArenaHeapAlloc,128,0>
// (the kit's Setting.h does not model SettingCollectionMap<T>::Entry yet, so placeholder names are used)
class BSFixedString;

struct SettingEntry
{
    void* key;
    void* value;
};

class BTreePolicy
{
public:
    struct Node
    {
        SettingEntry entries[4];  // 0x00
        Node* children[5];                  // 0x40
        uint32_t count;                     // 0x68
    };
    struct NoOpFunctor {};

    bool BSTBTreePolicy_RemoveImpl_Setting(const BSFixedString& arKey);

    uint32_t uiSize;    // 0x00
    Node* pRoot;        // 0x08
    Node* pFreeList;    // 0x10
};

bool BSTBTreePolicy_RemoveEntry_Setting(BTreePolicy* tree, BTreePolicy::Node* node, uint32_t& underflow,
                   const BSFixedString& key, BTreePolicy::NoOpFunctor& functor);

// src: PC_PDB_2019 0x140025cc0 (RemoveImpl)
bool BTreePolicy::BSTBTreePolicy_RemoveImpl_Setting(const BSFixedString& arKey)
{
    Node* root = pRoot;
    if (root)
    {
        NoOpFunctor functor;
        uint32_t underflow = 0;
        bool removed = BSTBTreePolicy_RemoveEntry_Setting(this, root, underflow, arKey, functor);
        if (underflow && root->count == 0 && root->children[0])
        {
            pRoot = root->children[0];
            root->children[0] = pFreeList;
            root->count = 0;
            pFreeList = root;
        }
        uiSize -= removed;
        return removed;
    }
    return false;
}
}   // namespace ns_BSTBTreePolicy_RemoveImpl_Setting

// @f4 0x140025d50  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_RangeFollowerInfo {
// BSCRC32::GenerateCRC  // src: PDB 1.10.155
void __cdecl BSCRC32_GenerateCRC_2(uint32_t* crcOut, uint32_t key, uint32_t init);


// BSTScatterTableKernel<...>::ConditionalRemoveAt  // src: PDB 1.10.155
bool __cdecl BSTScatterTableKernel_ConditionalRemoveAt_RangeFollowerInfo(void* table, void* pTable, uint32_t crc,
                           const uint32_t* key, AlwaysMatchFunctor* functor);

// BSTDefaultScatterTable<...>  // src: PDB 1.10.155
struct ScatterTable {
    char pad0[0x20];
    void* pTable;
};

// BSTScatterTableBase<...>::RemoveImpl  // src: PDB 1.10.155
bool BSTScatterTableBase_RemoveImpl_RangeFollowerInfo(ScatterTable* self, const uint32_t* aKey)
{
    uint32_t aiCRC;
    BSCRC32_GenerateCRC_2(&aiCRC, *aKey, 0);
    AlwaysMatchFunctor functor;
    return BSTScatterTableKernel_ConditionalRemoveAt_RangeFollowerInfo(self, self->pTable, aiCRC, aKey, &functor);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_RangeFollowerInfo

// @f4 0x140025db0  game/savegame/buffers/BGSSaveGameBuffer.h:87
    struct BGSSaveGameBuffer { char pad[8]; char* data; uint32_t cap; uint32_t pos;
    void SaveData(void* apData, uint32_t type, uint32_t aiUnusuedMetaDataArg);
};

extern "C" void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer* self, uint32_t n);
extern "C" void BGSSaveGameBuffer_SaveDataEndian(BGSSaveGameBuffer* self, void* arg2, uint32_t type, uint32_t n, uint32_t arg5);

void BGSSaveGameBuffer::SaveData(void* apData, uint32_t type, uint32_t aiUnusuedMetaDataArg)
{
    if (type == 4) {
        uint32_t value = *(uint32_t*)apData;
        uint32_t n = pos + type;
        if (n > cap)
            BGSSaveGameBuffer_ExpandBuffer(this, n);
        *(uint32_t*)(data + pos) = value;
        pos = n;
    } else {
        BGSSaveGameBuffer_SaveDataEndian(this, apData, type, 4, aiUnusuedMetaDataArg);
    }
}

// @f4 0x140025e20  bsmain/Setting.h:611
extern "C" void BSFixedString_operator_assign(void* a, void* b);

void SettingCollectionMap_Entry_Set(void* self, void* a, void* b)
{
    BSFixedString_operator_assign(self, a);
    *(void**)((char*)self + 8) = b;
}

// @f4 0x140025ec0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange_3 {
class BSTScatterTable {
public:
    struct Entry {
        uint32_t key;
        uint64_t value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange_3(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
BSTScatterTable::Entry* BSTScatterTableKernel_GetNewEntry_RangeFollowerInfo(BSTScatterTable* table, BSTScatterTable::Entry* entries);
void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);
}

bool BSTScatterTable::BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange_3(Entry* entries, uint32_t auiHashValue, const Entry* apEntry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[auiHashValue & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), apEntry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = BSTScatterTableKernel_GetNewEntry_RangeFollowerInfo(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC_2(&existingHash, bucket->key, 0);
            Entry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(Entry), apEntry, sizeof(Entry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(Entry), bucket, sizeof(Entry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(Entry), apEntry, sizeof(Entry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange_3

// @f4 0x140026010  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange_4 {


extern HashEntry* BSTScatterTableKernel_GetNewEntry_RangeLeaderInfo(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange_4(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_RangeLeaderInfo(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange_4

// @f4 0x140026160  bscore/bstbtree.h:259
namespace ns_BSTBTreePolicy_SetAtImpl_BGSProcedureRange {
struct Chunk {
    char pad[0x40];
    Chunk* next;
    char pad2[0x20];
    uint32_t zero;
};
struct S {
    uint32_t a;
    uint32_t count;
    Chunk* cur;
    Chunk* free;
};
extern Chunk* BSTObjectArenaHeapAlloc_Allocate(void*, uint32_t);
extern void BSTBTreePolicy_InsertEntry_BSFixedString_Setting_SettingCollectionMap_Entry_BSTObjectArenaHeapAlloc_128_0_NoOpFunctor(S*, Chunk**, void*, void*, void*, bool);

void BSTBTreePolicy_SetAtImpl_BGSProcedureRange(S* self, void* arKey, void* arValue)
{
    if (self->cur == nullptr) {
        Chunk* chunk;
        if (self->free) {
            chunk = self->free;
            self->free = chunk->next;
        } else {
            chunk = BSTObjectArenaHeapAlloc_Allocate(self, 0x80);
            self->count += 4;
        }
        chunk->zero = 0;
        self->cur = chunk;
        chunk->next = nullptr;
    }
    void* tmp;
    BSTBTreePolicy_InsertEntry_BSFixedString_Setting_SettingCollectionMap_Entry_BSTObjectArenaHeapAlloc_128_0_NoOpFunctor(self, &self->cur, arKey, arValue, &tmp, false);
}
}   // namespace ns_BSTBTreePolicy_SetAtImpl_BGSProcedureRange

// @f4 0x1400261f0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange_3 {
// Inserts a key and its value into a scatter table keyed by 32-bit values, growing the table until the
// insertion succeeds.

typedef unsigned int uint32_t;

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);  // the engine's hash of a 32-bit key

inline uint32_t HashKey(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

class TableValue;  // the value type, passed through by reference only

// A BSTScatterTable keyed by 32-bit values; a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Entry;

    // Inserts into a table with room; false when it has none. The last argument is a one-byte out flag.
    bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange(Entry* table, uint32_t hash, const uint32_t& key, const TableValue& value, bool& flag);
    void BSTScatterTableBase_Rehash_RangeFollowerInfo();  // grows the table
    void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange_3(const uint32_t& key, const TableValue& value);

    unsigned char unknown000[0x20];
    Entry* entries;
};

void ScatterTable::BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange_3(const uint32_t& aKey, const TableValue& aValue)
{
    uint32_t hash = HashKey(aKey);
    bool functor;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange(entries, hash, aKey, aValue, functor))
        BSTScatterTableBase_Rehash_RangeFollowerInfo();
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange_3

// @f4 0x140026280  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange_4 {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange_2(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_RangeLeaderInfo(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange_4(HashMap* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange_2(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_RangeLeaderInfo(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange_4

// @f4 0x140026520  bscore/BSTArray.inl:380
namespace ns_BSTArray_SetSize_BGSProcedureRangeExecState {
struct BGSProcedureRangeExecState_WaypointRecord;  // BGSProcedureRangeExecState::WaypointRecord
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BGSProcedureRangeExecState::WaypointRecord, BSTArrayHeapAllocator>
struct BGSProcedureRangeExecState_WaypointRecordArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BGSProcedureRangeExecState_WaypointRecordArray::SetSize(uint32_t aiNewSize)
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
            result = BSTArrayHeapAllocator_Allocate(this, aiNewSize, 28  /* sizeof(BGSProcedureRangeExecState::WaypointRecord) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, 28  /* sizeof(BGSProcedureRangeExecState::WaypointRecord) */);
        }
    }
    if (result) {
        size = aiNewSize;
    }
    return result;
}
}   // namespace ns_BSTArray_SetSize_BGSProcedureRangeExecState

// @f4 0x1400265b0  bscore/BSTArray.inl:380
namespace ns_BSTArray_SetSize_Actor {
struct Array : BSTArrayHeapAllocator, BSTArrayBase {
    void clear() {
        if (data) {
            size = 0;
        }
    }

    // src: reasoned name
    bool __fastcall Resize(uint32_t a_newSize);
};

extern "C" {
    bool __fastcall BSTArrayHeapAllocator_Allocate(void* a_alloc, uint32_t a_cap, uint32_t a_elemSz);
    bool __fastcall BSTArrayHeapAllocator_Reallocate(void* a_alloc, uint32_t a_cap, uint32_t a_oldSize, uint32_t a_copyIdx, uint32_t a_zero, uint32_t a_elemSz);
}

static __forceinline void ConstructRange(uint32_t* a_start, uint32_t a_count) {
    if (a_count != 0) {
        size_t i = a_count;
        do {
            new (a_start) uint32_t();
            ++a_start;
        } while (--i);
    }
}

bool __fastcall Array::Resize(uint32_t aiNewSize) {
    bool ok = true;
    if (aiNewSize == 0) {
        clear();
    } else if (aiNewSize == size) {
        ok = true;
    } else if (aiNewSize > capacity) {
        if (capacity == 0) {
            ok = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(uint32_t));
        } else {
            ok = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(uint32_t));
        }
        if (ok) {
            ConstructRange(reinterpret_cast<uint32_t*>(data) + size, aiNewSize - size);
        }
    } else if (aiNewSize >= size) {
        ConstructRange(reinterpret_cast<uint32_t*>(data) + size, aiNewSize - size);
    }
    if (ok) {
        size = aiNewSize;
    }
    return ok;
}
}   // namespace ns_BSTArray_SetSize_Actor

// @f4 0x1400266c0  bshavok/bhkWorld.h:773
namespace ns_bhkPickData_SetStartEnd_NiPoint3 {
// 0x1400266c0
// bhkPickData::SetStartEnd(NiPoint3 const& arStart, NiPoint3 const& arEnd)
//
// Both points are scaled by the shared BGS->Havok float scale into hkVector4f
// temporaries built lane by lane (W = 0). The cast direction is their difference
// with its W lane taken from the zero vector, its negative zeros cleared, and the
// inverse direction is built with the SET_MAX reciprocal (rcpps plus one Newton
// step, a huge signed value on zero lanes); the integer octant mask for the query
// rides in the W lane of the inverse direction.

extern "C" { extern const float fBS2HkScaleSC_BGSProcedureRange; }
extern "C" { extern const __declspec(align(16)) hkInt32 g_vectorfConstants_3_m128_f32_0[4]; }

class hknpRayCastQuery
{
public:
    char m_pad0[0x20];
    hkVector4f m_from;            // +0x20
    hkVector4f m_direction;       // +0x30
    hkVector4f m_invDirection;    // +0x40
};

class bhkPickData
{
public:
    void SetStartEnd(const NiPoint3& arStart, const NiPoint3& arEnd);

    hknpRayCastQuery npCastQuery;  // +0x00
};

// src: PC_PDB_2019 0x1400266c0
void bhkPickData::SetStartEnd(const NiPoint3& arStart, const NiPoint3& arEnd)
{
    hkVector4f end;
    end.m_quad.m128_f32[0] = fBS2HkScaleSC_BGSProcedureRange * arEnd.x;
    end.m_quad.m128_f32[1] = fBS2HkScaleSC_BGSProcedureRange * arEnd.y;
    end.m_quad.m128_f32[2] = fBS2HkScaleSC_BGSProcedureRange * arEnd.z;
    end.m_quad.m128_f32[3] = 0.0f;

    hkVector4f from;
    from.m_quad.m128_f32[0] = fBS2HkScaleSC_BGSProcedureRange * arStart.x;
    from.m_quad.m128_f32[1] = fBS2HkScaleSC_BGSProcedureRange * arStart.y;
    from.m_quad.m128_f32[2] = fBS2HkScaleSC_BGSProcedureRange * arStart.z;
    from.m_quad.m128_f32[3] = 0.0f;

    hkVector4f zero;
    zero.setZero();

    hkVector4f dir;
    dir.setSub(end, from);
    dir.m_quad = _mm_shuffle_ps(dir.m_quad, _mm_unpackhi_ps(dir.m_quad, *(const __m128*)g_vectorfConstants_3_m128_f32_0), 0xc4);
    dir.m_quad = _mm_andnot_ps(_mm_cmpeq_ps(zero.m_quad, dir.m_quad), dir.m_quad);

    hkVector4f zeroM;
    zeroM.setZero();

    hkVector4f inv;
    hkVector4_AdvancedInterface::unrollf_setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>::apply(inv.m_quad, dir);
    inv.setInt24W(zeroM.lessEqual(dir).getMask() & 7);

    npCastQuery.m_from = from;
    npCastQuery.m_direction = dir;
    npCastQuery.m_invDirection = inv;
}
}   // namespace ns_bhkPickData_SetStartEnd_NiPoint3

// @f4 0x140026870  bscore/bstbtree.h:898
namespace ns_BSTBTreePolicy_ShiftLeft_Setting {
struct WideSlot {
    uint64_t first;
    uint64_t second;
};

struct SlotTable {
    void BSTBTreePolicy_ShiftLeft_Setting(uint32_t index, uint32_t last);

    WideSlot wide[4];
    uint64_t unk40;
    uint64_t narrow[8];
};

// Removes the entries from index up to last by shifting both arrays down.
void SlotTable::BSTBTreePolicy_ShiftLeft_Setting(uint32_t auiEnd, uint32_t auiStart) {
    uint32_t count = auiStart - auiEnd;
    if (count) {
        memmove_s(wide + auiEnd, count * sizeof(WideSlot), wide + auiEnd + 1, count * sizeof(WideSlot));
        memmove_s(narrow + auiEnd, count * sizeof(uint64_t), narrow + auiEnd + 1, count * sizeof(uint64_t));
    }
}
}   // namespace ns_BSTBTreePolicy_ShiftLeft_Setting

// @f4 0x1400268e0  bscore/bstbtree.h:883
// src: Fallout 4 executable; shifts two overlapping ranges one element forward.
void ShiftInsertRanges(uint8_t* base, uint32_t index, uint32_t endIndex)
{
    const uint32_t count = endIndex - index;
    if (count != 0) {
        const size_t firstBytes = static_cast<size_t>(count) * 16;
        const size_t start = index;
        uint8_t* const first = base + start * 16;
        memmove_s(first + 16, firstBytes, first, firstBytes);

        const size_t secondBytes = static_cast<size_t>(count) * 8;
        const uint8_t* const second = (base + 0x48) + start * 8;
        memmove_s(base + (start + 10) * 8, secondBytes, second, secondBytes);
    }
}

// @f4 0x140026a20  gamebryo/corelibs/nimain/NiPoint3.h:272
namespace ns_NiPoint3A_Unitize {
class NiPoint3A;
extern __m128 DirectX_g_XMInfinity;

void NiPoint3A_Unitize(NiPoint3A* p)
{
    float* pf = (float*)p;
    __m128 v = _mm_load_ps(pf);
    __m128 s = _mm_mul_ps(v, v);
    __m128 t = _mm_shuffle_ps(s, s, 0x99);
    s = _mm_add_ss(s, t);
    t = _mm_shuffle_ps(t, t, 0x55);
    s = _mm_add_ss(s, t);
    __m128 len = _mm_sqrt_ps(_mm_shuffle_ps(s, s, 0));
    __m128 zero = _mm_setzero_ps();
    __m128 cd = _mm_load_ps((float*)&DirectX_g_XMInfinity);
    __m128 m1 = _mm_cmpneq_ps(len, zero);
    __m128 m2 = _mm_cmpneq_ps(cd, len);
    __m128 r = _mm_and_ps(_mm_div_ps(v, len), m1);
    r = _mm_and_ps(r, m2);
    _mm_store_ps(pf, r);
}
}   // namespace ns_NiPoint3A_Unitize

// @f4 0x140026a70  bscore/bsautolock.h:46
namespace ns_BSAutoLockDefaultPolicy_BSSpinLock_Unlock {
void BSAutoLockDefaultPolicy_BSSpinLock_Unlock(BSSpinLock* aLock)
{
    uint32_t c = aLock->lockCount;
    uint32_t next = c - 1;
    if (next == 0) {
        aLock->owningThread = next;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&aLock->lockCount, (long)next, (long)c);
    } else {
        _InterlockedDecrement((long*)&aLock->lockCount);
    }
}
}   // namespace ns_BSAutoLockDefaultPolicy_BSSpinLock_Unlock

// @f4 0x140026a90  bscore/bsautolock.h:63
namespace ns_BSAutoLockReadLockPolicy_BSReadWriteLock_Unlock {
extern "C" void BSReadWriteLock_UnlockRead(void* self);
// src: PC_PDB_2019 0x140026a90
void BSAutoLockReadLockPolicy_BSReadWriteLock_Unlock(void* aLock) { BSReadWriteLock_UnlockRead(aLock); }
}   // namespace ns_BSAutoLockReadLockPolicy_BSReadWriteLock_Unlock

// @f4 0x140026aa0  bscore/BSSpinLock.h:125
void BSSpinLock_Unlock(BSSpinLock* lock)
{
    uint32_t c = lock->lockCount;
    uint32_t next = c - 1;
    if (next == 0) {
        lock->owningThread = next;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock->lockCount, (long)next, (long)c);
    } else {
        _InterlockedDecrement((long*)&lock->lockCount);
    }
}

// @f4 0x140026c80  bspathfinding/bspathingstream.h:64
bool BSPathingLocation_Write(void*, void*);

bool BSPathingStream_Trait_BSPathingLocation_Write(void* a, void* b)
{
    BSPathingLocation_Write(b, a);
    return true;
}

// @f4 0x140026ca0  bspathfinding/MovementParameters.h:146
namespace ns_MovementParameters_Write {
struct MovementParameters {
    char pad[0x10];
    float f10, f14, f18, f1c, f20, f24, f28;
};

class BSPathingStreamWrite {
public:
    virtual void a() {}
    virtual void set(float v) {}
};

void MovementParameters_Write(const MovementParameters* self, BSPathingStreamWrite& arStream)
{
    arStream.set(self->f1c);
    arStream.set(self->f20);
    arStream.set(self->f24);
    arStream.set(self->f10);
    arStream.set(self->f14);
    arStream.set(self->f18);
    arStream.set(self->f28);
}
}   // namespace ns_MovementParameters_Write

// @f4 0x140026d20  bsmain/Setting.h:487
namespace ns_SettingCollection_Setting_WriteSettings {
struct Obj {
    char m_pad_0x0[0x110];
    void* m_value;
};

bool SettingCollection_Setting_WriteSettings(Obj* self) { return self->m_value != 0; }
}   // namespace ns_SettingCollection_Setting_WriteSettings

// @f4 0x140026d30  bsmain/Setting.h:907
namespace ns_SettingCollectionList_Setting_WriteSettings {
struct Node {
    void* payload;
    Node* next;
};

class Iface {
public:
    virtual void a() {}
    virtual void b() {}
    virtual void c() {}
    virtual bool check(void* p) { return false; }
};

struct S : Iface {
    char pad[0x108];
    uint64_t flag;
    Node first;
};

bool SettingCollectionList_Setting_WriteSettings(S* self)
{
    bool b = self->flag != 0;
    if (b) {
        Node* n = &self->first;
        while (n) {
            b = (uint8_t)(b & self->check(n->payload));
            n = n->next;
        }
    }
    return b;
}
}   // namespace ns_SettingCollectionList_Setting_WriteSettings

// @f4 0x140026da0  bsmain/Setting.h:697
namespace ns_SettingCollectionMap_Setting_WriteSettings {
struct CheckContext {
    bool* result;
    void* owner;
};

extern "C" void BSTBTreePolicy_IterateNode_lambda_b4f61d57(void* context, CheckContext* check);

bool SettingCollectionMap_Setting_WriteSettings(void* owner)
{
    unsigned char* fields = static_cast<unsigned char*>(owner);
    bool result = *reinterpret_cast<void**>(fields + 0x110) != 0;
    if (result) {
        CheckContext check;
        check.owner = owner;
        void* context = *reinterpret_cast<void**>(fields + 0x128);
        check.result = &result;
        if (context)
            BSTBTreePolicy_IterateNode_lambda_b4f61d57(context, &check);
    }
    return result;
}
}   // namespace ns_SettingCollectionMap_Setting_WriteSettings

// @f4 0x140026ed0  Havok/common/base/object/hkBaseObject.h:38
namespace ns_hkBaseObject_first_virtual_table_function {
class hkBaseObject
{
public:
    virtual void __first_virtual_table_function__();
};

// src: PC_PDB_2019 0x140026ed0
void hkBaseObject::__first_virtual_table_function__()
{
}
}   // namespace ns_hkBaseObject_first_virtual_table_function

// @f4 0x140026ee0  Havok/common/base/thread/atomic/hkatomicprimitives_win32.inl:30
namespace ns_hkAtomic_CasImpl_32_apply {
bool hkAtomic_CasImpl_32_apply(long* address, long* oldValue, long* newValue)
{
    long expectedValue = *oldValue;
    long desiredValue = *newValue;
    return _InterlockedCompareExchange(address, desiredValue, expectedValue) == expectedValue;
}
}   // namespace ns_hkAtomic_CasImpl_32_apply

// @f4 0x140026f40  Havok/common/base/math/vector/sse/hkssevector4.inl:1005
void hkVector4_AdvancedInterface_unrollf_setReciprocal_1_0_apply(__m128* result, const __m128* values)
{
    const __m128 estimate = _mm_rcp_ps(*values);
    const __m128 product = _mm_mul_ps(*values, estimate);
    *result = _mm_mul_ps(_mm_sub_ps(_mm_set1_ps(2.0f), product), estimate);
}

// @f4 0x140026f60  bscore/BSTArray.inl:286
namespace ns_BSTArray_BSNavmeshWaypoint_BSTArrayHeapAllocator_begin {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object2
{
    void* m0; // +0x0
};


Object2* BSTArray_BSNavmeshWaypoint_BSTArrayHeapAllocator_begin(Object* apArg1, Object2* apArg2)
{
    if (apArg1->m10 == 0)
    {
        apArg2->m0 = 0;
        return apArg2;
    }
    apArg2->m0 = apArg1->m0;
    return apArg2;
}
}   // namespace ns_BSTArray_BSNavmeshWaypoint_BSTArrayHeapAllocator_begin

// @f4 0x140026f80  bscore/BSTArray.inl:286
namespace ns_BSTArray_begin_BGSProcedureRangeExecState_WaypointRecord_BGSProcedureRange {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object2
{
    void* m0; // +0x0
};


Object2* BSTArray_begin_BGSProcedureRangeExecState_WaypointRecord_BGSProcedureRange(Object* apArg1, Object2* apArg2)
{
    if (apArg1->m10 == 0)
    {
        apArg2->m0 = 0;
        return apArg2;
    }
    apArg2->m0 = apArg1->m0;
    return apArg2;
}
}   // namespace ns_BSTArray_begin_BGSProcedureRangeExecState_WaypointRecord_BGSProcedureRange

// @f4 0x140026fa0  bscore/BSTArray.inl:276
namespace ns_BSTArray_begin_BGSProcedureRangeExecState_WaypointRecord_BGSProcedureRange_2 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object2
{
    void* m0; // +0x0
};


Object2* BSTArray_begin_BGSProcedureRangeExecState_WaypointRecord_BGSProcedureRange_2(Object* apArg1, Object2* apArg2)
{
    if (apArg1->m10 == 0)
    {
        apArg2->m0 = 0;
        return apArg2;
    }
    apArg2->m0 = apArg1->m0;
    return apArg2;
}
}   // namespace ns_BSTArray_begin_BGSProcedureRangeExecState_WaypointRecord_BGSProcedureRange_2

// @f4 0x140026fc0  bscore/BSTArray.inl:286
namespace ns_BSTArray_begin_Actor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object2
{
    void* m0; // +0x0
};


Object2* BSTArray_begin_Actor(Object* apArg1, Object2* apArg2)
{
    if (apArg1->m10 == 0)
    {
        apArg2->m0 = 0;
        return apArg2;
    }
    apArg2->m0 = apArg1->m0;
    return apArg2;
}
}   // namespace ns_BSTArray_begin_Actor

// @f4 0x140026fe0  bscore/BSTObjectArena.h:555
namespace ns_BSTObjectArena_begin_BSNavmesh {
// Returns the read position of a paged buffer: at the end of the current page, the start of the next page when
// there is one; otherwise the current position with its owner.

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0x100 && page->next)
            where = page->next->data;
        return where;
    }

    Position BSTObjectArena_begin_BSNavmesh() const;

    unsigned char unknown000[8];
    void* owner;
    unsigned char unknown010[8];
    Page* page;
    unsigned char unknown020[8];
    unsigned char* start;
    unsigned char* current;
};

Position PagedBuffer::BSTObjectArena_begin_BSNavmesh() const
{
    return current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
}
}   // namespace ns_BSTObjectArena_begin_BSNavmesh
