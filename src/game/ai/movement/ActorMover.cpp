// Functions of game/ai/movement/ActorMover in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <emmintrin.h>
#include "MemoryManager.h"
#include <stddef.h>
#include <stdint.h>
#include "NiPoint3.h"
#include "BSPathingLocation.h"
#include "Actor.h"
#include <new>
#include <stdlib.h>
#include <atomic>
#include <windows.h>
#include "shared/Collector.h"
#include "shared/EntryFilter.h"
#include "shared/Factory.h"
#include "shared/FactoryMapEntry.h"
#include "shared/HandleOwner.h"
#include "shared/IBSTCreator.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "BSTArray_inst.h"
#include "shared/BSPathingActorAttributes.h"
#include "shared/BSPathingRequest.h"
#include "BSFixedString.h"
#include "IMovementInterface.h"
#include "shared/RefBase.h"
#include "shared/Form.h"
#include "types/ActorMover.h"
#include "types/IMovementSetGoal.h"
#include "types/IMovementParameters.h"
#include "types/MovementParameters.h"
#include "BSTSingletonImplicit.h"
#include "types/TESObjectCELL.h"
#include "types/BSPathingStart.h"
#include "types/BSPathingGoal.h"
#include "types/MovementParametersFixed.h"
#include "enums/BSCRC32.h"
#include "enums/BSContainer.h"

// @f4 0x140f1ebd0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ActorMover_lambda_3917b636_operator_call {
struct ActorMover_lambda_3917b636_operator_call_Target;

struct ActorMover_lambda_3917b636_operator_call_Registry {
    uint8_t base[0x200];
    uint8_t table[1];
};

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, ActorMover_lambda_3917b636_operator_call_Target* target, uint32_t id);

extern ActorMover_lambda_3917b636_operator_call_Registry* BSTSingletonSDMBase_pinstanceS_BSModelDB;

// Registers the target under the given id when one is supplied; always reports false.
bool ActorMover_lambda_3917b636_operator_call(const uint32_t* id, ActorMover_lambda_3917b636_operator_call_Target** aHandle)
{
    if (*aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB->table, *aHandle, *id);
    }
    return false;
}
}   // namespace ns_ActorMover_lambda_3917b636_operator_call

// @f4 0x140f1ec20  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ActorMover_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ActorMover_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_ActorMover_lambda_4b841932_operator_call

// @f4 0x140f1ec90  bsmain/Setting.h:704
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int ActorMover_lambda_b4f61d57_operator_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}

// @f4 0x140f1ecf0  bsmain/Setting.h:728
struct Item;
struct Unused;
// Tests items.  src: reasoned name
struct Checker {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual bool Check(Item* item) = 0;  // vtable +0x20
};

// A callback's captured state: where the combined answer goes, and the checker.  src: reasoned name
struct CheckAll {
    bool* result;
    Checker* checker;
};

// Folds the checker's answer for the item into the result; always continues.
int ActorMover_lambda_8070c6ed_operator_call(CheckAll* state, Unused* unused, Item* item)
{
    if (item)
        *state->result &= state->checker->Check(item);
    return 1;
}

// @f4 0x140f1ed30  game/ai/movement/ActorMover.cpp:80
namespace ns_ActorMover_ctor {
struct ActorMover {
    void* m_vt;
    void* pActor;
};

extern "C" char ActorMover_vftable;
ActorMover* ActorMover_ctor(ActorMover* self, Actor* apActor) { self->pActor = apActor; self->m_vt = &ActorMover_vftable; return self; }
}   // namespace ns_ActorMover_ctor

// @f4 0x140f1ed50  game/ai/movement/ActorMover.cpp:86
namespace ns_ActorMover_dtor {
// src: RTTI
class ActorMover
{
public:
    ActorMover() {}
    virtual ~ActorMover();

    void ActorMover_dtor();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void ActorMover::ActorMover_dtor()
{
    this->ActorMover::ActorMover();
}
}   // namespace ns_ActorMover_dtor

// @f4 0x140f1ed70  game/ai/movement/ActorMover.cpp:100
namespace ns_ActorMover_SetGoal_BSTSmartPointer {
struct ActorMover;
struct Object2;
struct MovementControllerNPC;
struct IMovementSetGoal;

class Actor;
struct ActorMover
{
    uint8_t pad0[0x8];
    Actor* pActor;
    uint8_t ActorMover_SetGoal_BSTSmartPointer(void* apArg2);
};

struct Object2
{
    MovementControllerNPC* m0;
};

struct MovementControllerNPC
{
    virtual void vf0(int);
    virtual void RegisterInterface();
    virtual void vf2();
    virtual IMovementSetGoal* vf3(void*);
    int32_t uiRefCount;
};

struct IMovementSetGoal
{
    virtual void vf0();
    virtual uint8_t SetGoal(void*);
};

extern uint8_t IMovementSetGoal_TypeString[];
extern "C" Object2* Actor_QMovementControllerNPC(void*);

uint8_t ActorMover::ActorMover_SetGoal_BSTSmartPointer(void* aspRequest)
{
    uint8_t value8 = 0;
    Object2* result = Actor_QMovementControllerNPC(this->pActor);
    MovementControllerNPC* value9 = result->m0;
    if (result->m0 != 0)
    {
        MovementControllerNPC* value2 = result->m0;
        _InterlockedIncrement((long*)&result->m0->uiRefCount);
        if (value2 != 0)
        {
            IMovementSetGoal* result2 = value2->vf3(IMovementSetGoal_TypeString);
            if (result2 != 0)
            {
                value8 = result2->SetGoal(aspRequest);
            }
            if (_InterlockedDecrement((long*)&value2->uiRefCount) == 0)
            {
                value2->vf0(1);
            }
        }
        value9 = value2;
    }
    return value8;
}
}   // namespace ns_ActorMover_SetGoal_BSTSmartPointer

// @f4 0x140f1f050  game/ai/movement/ActorMover.cpp:161
namespace ns_ActorMover_SetGoal_TESObjectREFR {
class BSPathingAvoidNodeArray;
struct TESObjectREFR;

struct TESObjectREFR
{
    uint8_t unknown000[0xb8];
    TESObjectCELL* pParentCell;
    uint8_t unknown0c0[0x10];
    uint8_t unknown0d0[0x8];
};

void* TESObjectREFR_GetWorldSpace(TESObjectREFR*);  // TESObjectREFR::GetWorldspace (src: f4decomp symbol map)
bool ActorMover_SetGoal_NiPoint3(void*, uint8_t*, void*, void*, float, void*);  // ActorMover::SetGoal (src: PDB 1.10.155)

bool ActorMover_SetGoal_TESObjectREFR(ActorMover* object, TESObjectREFR* apReference, float afTargetRadius, BSPathingAvoidNodeArray* apAvoidNodes)
{
    void* node;
    bool flag;
    void* item;

    node = apReference->pParentCell;
    item = TESObjectREFR_GetWorldSpace(apReference);
    flag = ActorMover_SetGoal_NiPoint3(object, apReference->unknown0d0, node, item, afTargetRadius, apAvoidNodes);
    return flag;
}
}   // namespace ns_ActorMover_SetGoal_TESObjectREFR

// @f4 0x140f1f270  game/ai/movement/ActorMover.cpp:240
namespace ns_ActorMover_SetGoalAndAngle_TESObjectREFR {
class BSPathingAvoidNodeArray;
class TESObjectCELL;
class TESWorldSpace;

class TESObjectREFR
{
public:
    TESWorldSpace* GetWorldspace();

    char pad00[0xb8];
    TESObjectCELL* parentCell;      // 0xb8
    char padc0[8];
    float rotZ;                     // 0xc8
    char padcc[4];
    float pos[3];                   // 0xd0
};

struct Owner;

void ActorMover_SetGoalAndAngle_NiPoint3(Owner* self, const float* pos, TESObjectCELL* cell, TESWorldSpace* world,
                   float rot, float a, float b, void* extra);

void ActorMover_SetGoalAndAngle_TESObjectREFR(Owner* self, TESObjectREFR* apReference, float afTargetRadius, float afTargetAngleTolerance, BSPathingAvoidNodeArray* apAvoidNodes)
{
    TESObjectCELL* cell = apReference->parentCell;
    ActorMover_SetGoalAndAngle_NiPoint3(self, apReference->pos, cell, apReference->GetWorldspace(), apReference->rotZ, afTargetRadius, afTargetAngleTolerance, apAvoidNodes);
}
}   // namespace ns_ActorMover_SetGoalAndAngle_TESObjectREFR

// @f4 0x140f1f3c0  game/ai/movement/ActorMover.cpp:217
namespace ns_ActorMover_SetRequestAndPath {
struct Object2;
struct MovementControllerNPC;
struct IMovementSetGoal;


struct Object2
{
    MovementControllerNPC* ptr;
};

struct MovementControllerNPC
{
    virtual void Release(int flag);
    virtual void RegisterInterface();
    virtual void unk2();
    virtual IMovementSetGoal* GetPath(void* request);
    int32_t uiRefCount;
};

struct IMovementSetGoal
{
    virtual void unk0();
    virtual void SetGoal();
    virtual void SetRequestRestrictions();
    virtual void SetRequestAndPath(void* request, void* path);
};

extern uint8_t IMovementSetGoal_TypeString[];
extern "C" Object2* Actor_QMovementControllerNPC(void* actor);

uint8_t ActorMover_SetRequestAndPath(ActorMover* mover, void* aspRequest, void* aspPath)
{
    uint8_t result = 0;
    Object2* controller = Actor_QMovementControllerNPC(mover->pActor);
    MovementControllerNPC* movement = controller->ptr;
    if (controller->ptr != 0)
    {
        MovementControllerNPC* movement2 = controller->ptr;
        _InterlockedIncrement((long*)&controller->ptr->uiRefCount);
        if (movement2)
        {
            IMovementSetGoal* pathObj = movement->GetPath(&IMovementSetGoal_TypeString);
            if (pathObj)
            {
                pathObj->SetRequestAndPath(aspPath, aspRequest);
                result = 1;
            }
            if (_InterlockedDecrement((long*)&movement->uiRefCount) == 0)
            {
                movement->Release(1);
            }
        }
    }
    return result;
}
}   // namespace ns_ActorMover_SetRequestAndPath

// @f4 0x140f1f460  game/ai/movement/ActorMover.cpp:250
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_ActorMover_StopMoving {
#define NIPOINT3COPY_SPECIAL_MEMBERS

// ActorMover::StopMoving  // src: PC_PDB_2019 0x140f1f460

struct Pathing; // src: PDB 1.10.155

struct IMovementParameters
{
    void** __vftable;                   // 0x0
    long uiRefCount;                    // 0x8
    unsigned int uiUnknown0c;           // 0xc
    NiPoint3 DefaultRotationSpeedMult;  // 0x10
    float fUnknown1c;                   // 0x1c
    float fNormalizedAcceleration;      // 0x20
    float fNormalizedDeceleration;      // 0x24
    float fNormalizedAngleAcceleration; // 0x28
};




class BSPathingRequest
{
public:
    virtual void DeletingDestructor(int aFlags); // 0x0
    virtual unsigned int GetType();              // 0x8

    long uiRefCount;                          // 0x8
    BSPathingStart Start;                     // 0x10
    BSPathingGoal Goal;                       // 0x48
    unsigned char padRestrictions[0x28];      // 0x98
    BSPathingActorAttributes ActorAttributes; // 0xc0
    unsigned char padAvoidance[0x20];         // 0xe0
    IMovementParameters* spDefaultParameters; // 0x100
};

struct PathingRequestStopMoving : BSPathingRequest
{
};

// BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>  // src: PDB 1.10.155
struct BSPathingRequestPtr
{
    BSPathingRequest* pPtr; // 0x0
};

class MovementControllerNPC
{
public:
    virtual void DeletingDestructor(int aFlags) = 0;                      // 0x0
    virtual bool RegisterInterface(const void* apName, void* apIface) = 0; // 0x8
    virtual const void* GetInterface(const void* apName) = 0;              // 0x10
    virtual void* GetInterface_2(const void* apName) = 0;                  // 0x18
    virtual void UnregisterInterface(const void* apName) = 0;              // 0x20

    volatile long uiRefCount; // 0x8
};

struct IMovementSetGoal
{
    virtual void DestroyInterface() = 0;                                     // 0x0
    virtual bool SetGoal(const BSPathingRequestPtr* apRequest) = 0;          // 0x8
    virtual void SetRequestRestrictions(const void* apRequest) = 0;          // 0x10
    virtual void SetPath(const void* apSolution, const void* apRequest) = 0; // 0x18
    virtual void ClearGoal() = 0;                                            // 0x20
};

struct IMovementQueryPathingState
{
    virtual void DestroyInterface() = 0;                    // 0x0
    virtual bool GetCurrentRequest(BSPathingRequestPtr* apRequest) = 0; // 0x8
    virtual bool GetCurrentPath(void* apPath) = 0;          // 0x10
    virtual int DidRequestComplete(const void* apRequest) = 0; // 0x18
    virtual int DidRequestFail(const void* apRequest) = 0;  // 0x20
    virtual int IsRequestProcessing(const void* apRequest) = 0; // 0x28
    virtual int IsRequestBuilding(const void* apRequest) = 0; // 0x30
    virtual int GetCurrentPathingState() = 0;               // 0x38
    virtual int GetRequestState(const void* apRequest) = 0; // 0x40
    virtual bool DidPathingFail() = 0;                      // 0x48
    virtual bool IsPathingComplete() = 0;                   // 0x50
    virtual bool IsPathing() = 0;                           // 0x58
};

// The ActorState subobject of Actor, reached by name at its layout offset.
struct ActorStateView
{
    unsigned char pad[0x128];
    IMovementState State; // 0x128
};

class ActorMover
{
public:
    virtual void Move(); // 0x0 (the class's table keeps pActor at 0x8)

    Actor* pActor; // 0x8

    void StopMoving(float afDecelerationMult);
};

extern "C" {
extern unsigned char IMovementSetGoal_TypeString[]; // IMovementSetGoal::TypeString // src: PDB 1.10.155
extern unsigned char IMovementQueryPathingState_TypeString[]; // IMovementQueryPathingState::TypeString // src: PDB 1.10.155
extern NiPoint3 DefaultRotationSpeedMultS_ActorMover;       // DefaultRotationSpeedMultS // src: PDB 1.10.155
extern void* MovementParameters_vftable;           // MovementParameters vftable
extern Pathing* BSTSingletonSDMBase_pinstanceS_Pathing;        // Pathing::pinstanceS // src: PDB 1.10.155

struct MovementControllerHolder
{
    MovementControllerNPC* pPtr; // 0x0
};

MovementControllerHolder* Actor_QMovementControllerNPC(Actor* apActor);                 // Actor::QMovementControllerNPC // src: PDB 1.10.155
BSPathingLocation* Pathing_MakePathingLocation_Actor(Pathing* apPathing, BSPathingLocation* apResult, Actor* apActor); // Pathing::MakePathingLocation // src: PDB 1.10.155
PathingRequestStopMoving* PathingRequestStopMoving_ctor(PathingRequestStopMoving* apRequest); // PathingRequestStopMoving::PathingRequestStopMoving // src: PDB 1.10.155
unsigned int PathingRequestStopMoving_GetClassType();                                             // PathingRequestStopMoving::GetClassType // src: PDB 1.10.155
unsigned char Actor_GetTraversalFlags(Actor* apActor);                              // Actor::GetTraversalFlags // src: PDB 1.10.155
float Actor_GetNormalizedAcceleration(Actor* apActor);                                      // Actor::GetNormalizedAcceleration // src: PDB 1.10.155
float Actor_GetNormalizedDeceleration(Actor* apActor);                                      // Actor::GetNormalizedDeceleration // src: PDB 1.10.155
float Actor_GetNormalizedAngleAcceleration(Actor* apActor);                                      // Actor::GetNormalizedAngleAcceleration // src: PDB 1.10.155
bool IMovementState_RequestedMoving(IMovementState& arState);                              // IMovementState::RequestedMoving // src: PDB 1.10.155
void BSPathingLocation_dtor(BSPathingLocation* apLocation);                        // BSPathingLocation::~BSPathingLocation // src: PDB 1.10.155
BSPathingLocation* BSPathingLocation_operator_assign(BSPathingLocation* apDestination, const BSPathingLocation* apSource); // BSPathingLocation::operator= // src: PDB 1.10.155
void BSPathingRequest_SetActorAvoidanceParametersNoActor(BSPathingRequest* apRequest);                          // BSPathingRequest::SetActorAvoidanceParametersNoActor // src: PDB 1.10.155
}

void ActorMover::StopMoving(float afDecelerationMult)
{
    MovementControllerHolder* __restrict pHolder = Actor_QMovementControllerNPC(pActor);
    MovementControllerNPC* pController = pHolder->pPtr;
    if (pController)
        _InterlockedIncrement(&pController->uiRefCount);
    MovementControllerNPC* pControllerRef = pHolder->pPtr;
    if (pControllerRef)
    {
        bool bSkip;
        IMovementQueryPathingState* pQueryState = (IMovementQueryPathingState*)pControllerRef->GetInterface_2(IMovementQueryPathingState_TypeString);
        if (pQueryState)
        {
            BSPathingRequestPtr sprequest;
            sprequest.pPtr = nullptr;
            if (((pQueryState->GetCurrentRequest(&sprequest) && pQueryState->IsPathing())
                 || IMovementState_RequestedMoving(((ActorStateView*)pActor)->State))
                && (sprequest.pPtr == nullptr || sprequest.pPtr->GetType() != PathingRequestStopMoving_GetClassType()))
                bSkip = false;
            else
                bSkip = true;
            BSPathingRequest* pRelease = sprequest.pPtr;
            if (pRelease)
            {
                if (_InterlockedDecrement(&pRelease->uiRefCount) == 0)
                    pRelease->DeletingDestructor(1);
            }
            if (bSkip)
                goto releaseController;
        }

        IMovementSetGoal* pGoal = (IMovementSetGoal*)pControllerRef->GetInterface_2(IMovementSetGoal_TypeString);
        if (pGoal)
        {
            PathingRequestStopMoving* pRequest;
            if (PathingRequestStopMoving* pRawRequest = (PathingRequestStopMoving*)MemoryManager::Instance().Allocate(0x140, 0, false))
            {
                pRequest = PathingRequestStopMoving_ctor(pRawRequest);
                if (pRequest)
                    _InterlockedIncrement(&pRequest->uiRefCount);
            }
            else
                pRequest = nullptr;
            pRequest->ActorAttributes.ucTraversalFlags = Actor_GetTraversalFlags(pActor);

            BSPathingLocation result;
            BSPathingLocation* pPathingLocation = Pathing_MakePathingLocation_Actor(BSTSingletonSDMBase_pinstanceS_Pathing, &result, pActor);
            unsigned char uiStartClientData = pRequest->Start.Location.uiClientData;
            BSPathingLocation_operator_assign(&pRequest->Start.Location, pPathingLocation);
            pRequest->Start.Location.uiClientData = uiStartClientData;
            BSPathingLocation_dtor(&result);

            unsigned char uiGoalClientData = pRequest->Goal.Location.uiClientData;
            BSPathingLocation_operator_assign(&pRequest->Goal.Location, &pRequest->Start.Location);
            pRequest->Goal.Location.uiClientData = uiGoalClientData;

            IMovementParameters* pParameters = (IMovementParameters*)MemoryManager::Instance().Allocate(0x30, 0, false);
            if (pParameters)
            {
                float fAngleAcceleration = Actor_GetNormalizedAngleAcceleration(pActor);
                float fDeceleration = Actor_GetNormalizedDeceleration(pActor) * afDecelerationMult;
                float fAcceleration = Actor_GetNormalizedAcceleration(pActor);
                pParameters->uiRefCount = 0;
                pParameters->__vftable = (void**)&MovementParameters_vftable;
                pParameters->DefaultRotationSpeedMult = DefaultRotationSpeedMultS_ActorMover;
                pParameters->fNormalizedAcceleration = fAcceleration;
                pParameters->fNormalizedDeceleration = fDeceleration;
                pParameters->fUnknown1c = 2.0f;
                pParameters->fNormalizedAngleAcceleration = fAngleAcceleration;
                _InterlockedIncrement(&pParameters->uiRefCount);
                _InterlockedIncrement(&pParameters->uiRefCount);
            }
            else
                pParameters = nullptr;

            IMovementParameters* pOldParameters = pRequest->spDefaultParameters;
            if (pParameters != pOldParameters)
            {
                if (pParameters)
                    _InterlockedIncrement(&pParameters->uiRefCount);
                pRequest->spDefaultParameters = pParameters;
                if (pOldParameters && _InterlockedDecrement(&pOldParameters->uiRefCount) == 0)
                    ((void (__fastcall*)(IMovementParameters*, int))pOldParameters->__vftable[0])(pOldParameters, 1);
            }
            if (pParameters && _InterlockedDecrement(&pParameters->uiRefCount) == 0)
                ((void (__fastcall*)(IMovementParameters*, int))pParameters->__vftable[0])(pParameters, 1);

            BSPathingRequest_SetActorAvoidanceParametersNoActor(pRequest);
            BSPathingRequestPtr spGoalRequest;
            spGoalRequest.pPtr = pRequest;
            _InterlockedIncrement(&spGoalRequest.pPtr->uiRefCount);
            pGoal->SetGoal(&spGoalRequest);
            BSPathingRequest* pGoalRelease = spGoalRequest.pPtr;
            if (pGoalRelease)
            {
                if (_InterlockedDecrement(&pGoalRelease->uiRefCount) == 0)
                    pGoalRelease->DeletingDestructor(1);
            }

            if (pParameters && _InterlockedDecrement(&pParameters->uiRefCount) == 0)
                ((void (__fastcall*)(IMovementParameters*, int))pParameters->__vftable[0])(pParameters, 1);
            if (_InterlockedDecrement(&pRequest->uiRefCount) == 0)
                pRequest->DeletingDestructor(1);
        }

releaseController:
        if (_InterlockedDecrement(&pControllerRef->uiRefCount) == 0)
            pControllerRef->DeletingDestructor(1);
    }
}
}   // namespace ns_ActorMover_StopMoving
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x140f1f820  game/ai/movement/ActorMover.cpp:289
namespace ns_ActorMover_ClearPath {
// ActorMover_ClearPath: ActorMover::ClearPath  // src: PDB 1.10.155


struct ActorMover { // src: PDB 1.10.155
    void* vftable;  // +0
    Actor* pActor;  // +8

    void ClearPath(); // src: PDB 1.10.155
};


// MovementControllerNPC vtable order. // src: PDB 1.10.155
struct MovementControllerNPC {
    virtual void DeletingDestructor(int flags) = 0;                    // +0x00
    virtual bool RegisterInterface(const void* name, void* iface) = 0; // +0x08
    virtual const void* GetInterface(const void* name) = 0;            // +0x10
    virtual IMovementSetGoal* GetInterface_2(const void* name) = 0;    // +0x18
    virtual void UnregisterInterface(const void* name) = 0;            // +0x20
    volatile long refCount; // +8  (BSIntrusiveRefCounted) // src: PDB 1.10.155
};


// Actor::QMovementControllerNPC result. // src: PDB 1.10.155
struct MovementControllerHolder {
    MovementControllerNPC* pPtr; // +0
};

extern "C" {
extern unsigned char IMovementSetGoal_TypeString[]; // IMovementSetGoal::TypeString // src: PDB 1.10.155
MovementControllerHolder* Actor_QMovementControllerNPC(Actor* actor); // Actor::QMovementControllerNPC // src: PDB 1.10.155
}

void ActorMover::ClearPath()
{
    MovementControllerHolder* __restrict pHolder = Actor_QMovementControllerNPC(pActor);
    MovementControllerNPC* pPtr = pHolder->pPtr;
    if (pPtr)
        _InterlockedIncrement(&pPtr->refCount);
    MovementControllerNPC* pSecond = pHolder->pPtr;
    if (pSecond) {
        IMovementSetGoal* pGoal = pSecond->GetInterface_2(IMovementSetGoal_TypeString);
        if (pGoal != nullptr)
            pGoal->ClearGoal();
        if (_InterlockedDecrement(&pSecond->refCount) == 0)
            pSecond->DeletingDestructor(1);
    }
}
}   // namespace ns_ActorMover_ClearPath

// @f4 0x140f1f920  game/ai/movement/ActorMover.cpp:347
namespace ns_ActorMover_SetLookAtTarget_NiPoint3_2 {
class ActorMover;
class ActorMover {
public:
    void SetLookAtTarget(NiPoint3 const & arPoint, float afToleranceCCW, float afToleranceCW, float afNormalizedRotationSpeed, float afNormalizedRotationAcceleration);
};

extern uint8_t IMovementSetState_TypeString;
uint8_t * Actor_QMovementControllerNPC(uint8_t *);

// src: PC_PDB_2019 0x140f1f920
void ActorMover::SetLookAtTarget(NiPoint3 const & arPoint, float afToleranceCCW, float afToleranceCW, float afNormalizedRotationSpeed, float afNormalizedRotationAcceleration)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)&arPoint;
    int64_t *v1;
    uint8_t *movementControllerNPC;
    int64_t *v3;

    if (*(uint8_t **)(self + 8) != (uint8_t *)0x0) {
        movementControllerNPC = Actor_QMovementControllerNPC(*(uint8_t **)(self + 8));
        v1 = *(int64_t **)movementControllerNPC;
        if (v1 != (int64_t *)0x0) {
            _InterlockedIncrement((long *)&*(int *)(v1 + 1));
            if (v1 > 0) {
                v3 = (int64_t *)(*(uint64_t (**)(int64_t *, uint8_t *))(*v1 + 0x18))(v1,&IMovementSetState_TypeString);
                if (v3 != (int64_t *)0x0) {
                    struct { uint32_t f0; float f1; float f2; float f3; float f4; float f5; float f6; } ft;
                    ft.f1 = *(float *)a1;
                    ft.f2 = *(float *)(a1 + 4);
                    ft.f0 = 2;
                    ft.f3 = *(float *)(a1 + 8);
                    ft.f4 = 0.0f;
                    ft.f5 = afToleranceCCW;
                    ft.f6 = afToleranceCW;
                    (*(void (**)(int64_t *, uint32_t *, float, float))(*v3 + 8))(v3,&ft.f0,afNormalizedRotationSpeed,afNormalizedRotationAcceleration);
                }
                v3 = v1 + 1;
                if (_InterlockedDecrement((long *)&*v3) == 0) {
                    (*(void (**)(int64_t *, uint64_t))*v1)(v1,1);
                }
            }
        }
    }
    return;
}
}   // namespace ns_ActorMover_SetLookAtTarget_NiPoint3_2

// @f4 0x140f1fb40  game/ai/movement/ActorMover.cpp:361
namespace ns_ActorMover_HasLookAtTarget {
typedef uint64_t vfunc_t(...);

class ActorMover;
class ActorMover {
public:
    bool HasLookAtTarget() const;
};

extern uint8_t IMovementQueryState_TypeString;
uint8_t * Actor_QMovementControllerNPC(uint8_t *);

// src: PC_PDB_2019 0x140f1fb40
bool ActorMover::HasLookAtTarget() const
{
    uint8_t *self = (uint8_t *)this;
    int64_t *v1;
    uint8_t *movementControllerNPC;
    int64_t *v3;
    int *v4;
    bool v5;

    v5 = false;
    movementControllerNPC = Actor_QMovementControllerNPC(*(uint8_t **)(self + 8));
    v1 = *(int64_t **)movementControllerNPC;
    if (v1 != (int64_t *)0x0) {
        _InterlockedIncrement((long *)&*(int *)(v1 + 1));
        if (v1 > 0) {
            v3 = (int64_t *)(*(vfunc_t *)(*(vfunc_t **)(*v1 + 0x18)))(v1,&IMovementQueryState_TypeString);
            if (v3 != (int64_t *)0x0) {
                v4 = (int *)(*(vfunc_t *)(*(vfunc_t **)(*v3 + 8)))(v3);
                v5 = *v4 != 0;
            }
            v3 = v1 + 1;
            if (_InterlockedDecrement((long *)&*v3) == 0) {
                (*(vfunc_t *)(*(vfunc_t **)*v1))(v1,1);
            }
        }
    }
    return v5;
}
}   // namespace ns_ActorMover_HasLookAtTarget

// @f4 0x140f1fbc0  game/ai/movement/ActorMover.cpp:379
namespace ns_ActorMover_ClearLookAtTarget {
typedef uint64_t vfunc_t(...);

class ActorMover;
class ActorMover {
public:
    void ClearLookAtTarget();
};

extern float NiPoint3_INFINITY_POINT3;
extern float NiPoint3_INFINITY_POINT3_y;
extern float NiPoint3_INFINITY_POINT3_z;
extern uint8_t IMovementSetState_TypeString;
uint8_t * Actor_QMovementControllerNPC(uint8_t *);

// src: PC_PDB_2019 0x140f1fbc0
void ActorMover::ClearLookAtTarget()
{
    uint8_t *self = (uint8_t *)this;
    int64_t *v1;
    uint8_t *movementControllerNPC;
    int64_t *v3;

    movementControllerNPC = Actor_QMovementControllerNPC(*(uint8_t **)(self + 8));
    v1 = *(int64_t **)movementControllerNPC;
    if (v1 != (int64_t *)0x0) {
        _InterlockedIncrement((long *)&*(int *)(v1 + 1));
        if (v1 > 0) {
            v3 = (int64_t *)(*(uint64_t (**)(int64_t *, uint8_t *))(*v1 + 0x18))(v1,&IMovementSetState_TypeString);
            if (v3 != (int64_t *)0x0) {
                struct { uint32_t f0; float f1; float f2; float f3; float f4; uint32_t f5; uint32_t f6; } none;
                none.f0 = 0;
                none.f5 = 0x7f7fffff;
                none.f1 = NiPoint3_INFINITY_POINT3;
                none.f2 = NiPoint3_INFINITY_POINT3_y;
                none.f6 = 0x7f7fffff;
                none.f3 = NiPoint3_INFINITY_POINT3_z;
                none.f4 = 0.0f;
                (*(void (**)(int64_t *, uint32_t *))(*v3 + 0x10))(v3,&none.f0);
            }
            v3 = v1 + 1;
            if (_InterlockedDecrement((long *)&*v3) == 0) {

                (*(vfunc_t *)(*(vfunc_t **)*v1))(v1,1);
                return;
            }
        }
    }
    return;
}
}   // namespace ns_ActorMover_ClearLookAtTarget

// @f4 0x140f20970  game/ai/movement/ActorMover.cpp:587
namespace ns_ActorMover_DidPathingFail {
struct ActorMover;
struct Object2;
struct MovementControllerNPC;
struct IMovementQueryPathingState;

class Actor;
struct ActorMover
{
    uint8_t pad0[0x8];
    Actor* pActor;
    uint8_t DidPathingFail();
};

struct Object2
{
    MovementControllerNPC* m0;
};

struct MovementControllerNPC
{
    virtual void vf0(int);
    virtual void RegisterInterface();
    virtual void vf2();
    virtual IMovementQueryPathingState* vf3(void*);
    int uiRefCount;
};

struct IMovementQueryPathingState
{
    virtual void vf0();
    virtual void GetCurrentRequest();
    virtual void GetCurrentPath();
    virtual void DidRequestComplete();
    virtual void DidRequestFail();
    virtual void IsRequestProcessing();
    virtual void IsRequestBuilding();
    virtual void GetCurrentPathingState();
    virtual void GetRequestState();
    virtual uint8_t DidPathingFail();
};

extern unsigned char IMovementQueryPathingState_TypeString[];
Object2* Actor_QMovementControllerNPC(void*);

uint8_t ActorMover::DidPathingFail()
{
    uint8_t value8 = 0;
    Object2* result = Actor_QMovementControllerNPC(pActor);
    MovementControllerNPC* value9 = result->m0;
    if (result->m0 != 0)
    {
        MovementControllerNPC* value2 = result->m0;
        _InterlockedIncrement((long*)&result->m0->uiRefCount);
        if (value2 != 0)
        {
            IMovementQueryPathingState* result2 = value2->vf3(IMovementQueryPathingState_TypeString);
            if (result2 != 0)
            {
                value8 = result2->DidPathingFail();
            }
            if (_InterlockedDecrement((long*)&value2->uiRefCount) == 0)
            {
                value2->vf0(1);
            }
        }
    }
    return value8;
}
}   // namespace ns_ActorMover_DidPathingFail

// @f4 0x140f209f0  game/ai/movement/ActorMover.cpp:608
namespace ns_ActorMover_IsPathingComplete {
struct ActorMover;
struct Object2;
struct MovementControllerNPC;
struct IMovementQueryPathingState;

class Actor;
struct ActorMover
{
    uint8_t pad0[0x8];
    Actor* pActor;
    uint8_t IsPathingComplete();
};

struct Object2
{
    MovementControllerNPC* m0;
};

struct MovementControllerNPC
{
    virtual void vf0(int);
    virtual void RegisterInterface();
    virtual void vf2();
    virtual IMovementQueryPathingState* vf3(void*);
    int32_t uiRefCount;
};

struct IMovementQueryPathingState
{
    virtual void vf0();
    virtual void GetCurrentRequest();
    virtual void GetCurrentPath();
    virtual void DidRequestComplete();
    virtual void DidRequestFail();
    virtual void IsRequestProcessing();
    virtual void IsRequestBuilding();
    virtual void GetCurrentPathingState();
    virtual void GetRequestState();
    virtual void DidPathingFail();
    virtual uint8_t IsPathingComplete();
};

extern uint8_t IMovementQueryPathingState_TypeString[];
extern "C" Object2* Actor_QMovementControllerNPC(void*);

uint8_t ActorMover::IsPathingComplete()
{
    uint8_t result = 1;
    Object2* controller = Actor_QMovementControllerNPC(pActor);
    MovementControllerNPC* movement = controller->m0;
    if (controller->m0 != 0)
    {
        MovementControllerNPC* pinned = controller->m0;
        _InterlockedIncrement((long*)&controller->m0->uiRefCount);
        if (pinned != 0)
        {
            IMovementQueryPathingState* path = pinned->vf3(&IMovementQueryPathingState_TypeString[0]);
            if (path != 0)
            {
                result = path->IsPathingComplete();
            }
            if (_InterlockedDecrement((long*)&pinned->uiRefCount) == 0)
            {
                pinned->vf0(1);
            }
        }
    }
    return result;
}
}   // namespace ns_ActorMover_IsPathingComplete

// @f4 0x140f20ba0  game/ai/movement/ActorMover.cpp:672
namespace ns_ActorMover_IsRequestCompleteResend {
extern uint8_t IMovementSetGoal_TypeString;
extern uint8_t IMovementQueryPathingState_TypeString;

class RefObj {
public:
    virtual void Release(unsigned int flags) = 0;
    virtual void unk08(void* arg) = 0;
    virtual void unk10() = 0;
    void DecRef()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            Release(1);
    }

    long refCount;
};

class MovementControllerAI : public RefObj {
public:
    virtual RefObj* find(void* key) = 0;
};

class Entry : public RefObj {
public:
    virtual unsigned int state(void** p) = 0;
    virtual unsigned int check(void** p) = 0;
};


struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class R>
class BSTSmartPointer {
public:
    T* ptr;
    BSTSmartPointer() : ptr(0) {}
    BSTSmartPointer(const BSTSmartPointer& o) : ptr(o.ptr) {
        if (o.ptr)
            _InterlockedIncrement(&(o.ptr)->refCount);
    }
};

class MovementControllerNPC : public RefObj {};

class Actor {
public:
    virtual ~Actor() {}
    const BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount>& QMovementControllerNPC() const;
};

class ActorMover {
public:
    void* unk00;
    Actor* pActor;
    bool IsRequestCompleteResend(BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& arRequest, bool* apRequestFailedOut);
};

// src: PC_PDB_2019 0x140f20ba0
bool ActorMover::IsRequestCompleteResend(BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& arRequest, bool* apRequestFailedOut)
{
    bool result = true;
    bool out = result;

    BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount> ctrl = pActor->QMovementControllerNPC();
    RefObj* manager = ctrl.ptr;
    int index = -1;

    if (manager)
    {
        RefObj* found = ((MovementControllerAI*)manager)->find(&IMovementQueryPathingState_TypeString);
        if (found)
        {
            void* sprequest = 0;
            found->unk08(&sprequest);

            if (sprequest && arRequest.ptr == sprequest)
            {
                result = ((Entry*)found)->state(&sprequest) == 1;
                out = ((Entry*)found)->check(&sprequest) == 1;
            }
            else
            {
                result = false;
                out = false;
                RefObj* setter = ((MovementControllerAI*)manager)->find(&IMovementSetGoal_TypeString);
                if (setter)
                    setter->unk08(&arRequest);
            }

            if (sprequest)
            {
                ((RefObj*)sprequest)->DecRef();
            }
        }
    }

    if (apRequestFailedOut)
        *apRequestFailedOut = out;

    if (manager)
    {
        manager->DecRef();
    }
    return result;
}
}   // namespace ns_ActorMover_IsRequestCompleteResend

// @f4 0x140f20cf0  game/ai/movement/ActorMover.cpp:771
namespace ns_ActorMover_IsWaitingOnPath {
struct Controller;
struct ControllerSource;
struct ControllerState;
struct InterfaceId;

extern const InterfaceId IMovementQueryPathingState_TypeString;

struct ControllerOperations
{
    void (*destroy)(Controller*, uint32_t);
    void (*retainResources)(Controller*);
    void (*releaseResources)(Controller*);
    ControllerState* (*query)(Controller*, const InterfaceId&);
};

struct Controller
{
    const ControllerOperations* operations;
    volatile long references;
};

struct StateOperations
{
    void (*reserved[13])();
    bool (*isReady)(ControllerState*);
};

struct ControllerState
{
    const StateOperations* operations;
};

struct ControllerReference
{
    Controller* controller;

    explicit ControllerReference(const ControllerReference& source) : controller(source.controller)
    {
        if (source.controller)
            _InterlockedIncrement(&source.controller->references);
    }

    void ReleaseNonNull()
    {
        if (!_InterlockedDecrement(&controller->references))
            controller->operations->destroy(controller, 1);
    }
};

struct ActorMover
{
    void* dispatch;
    ControllerSource* pActor;

    bool ActorMover_IsWaitingOnPath();
};

const ControllerReference& Actor_QMovementControllerNPC(ControllerSource* source);

bool ActorMover::ActorMover_IsWaitingOnPath()
{
    bool ready = false;
    ControllerReference retained(Actor_QMovementControllerNPC(pActor));
    if (retained.controller)
    {
        ControllerState* state = retained.controller->operations->query(retained.controller, IMovementQueryPathingState_TypeString);
        if (state)
            ready = state->operations->isReady(state);
        retained.ReleaseNonNull();
    }
    return ready;
}
}   // namespace ns_ActorMover_IsWaitingOnPath

// @f4 0x140f20d70  game/ai/movement/ActorMover.cpp:714
namespace ns_ActorMover_IsPathing {
struct ActorMover;
struct Object2;
struct MovementControllerNPC;
struct IMovementQueryPathingState;

class Actor;
struct ActorMover
{
    uint8_t pad0[0x8];
    Actor* pActor; // +0x8
    unsigned char IsPathing();
};

struct Object2
{
    MovementControllerNPC* m0; // +0x0
};

struct MovementControllerNPC
{
    virtual void* vf0(int);
    virtual void RegisterInterface();
    virtual void vf2();
    virtual IMovementQueryPathingState* vf3(void*);
    int uiRefCount; // +0x8
};

struct IMovementQueryPathingState
{
    virtual void vf0();
    virtual void GetCurrentRequest();
    virtual void GetCurrentPath();
    virtual void DidRequestComplete();
    virtual void DidRequestFail();
    virtual void IsRequestProcessing();
    virtual void IsRequestBuilding();
    virtual void GetCurrentPathingState();
    virtual void GetRequestState();
    virtual void DidPathingFail();
    virtual void IsPathingComplete();
    virtual unsigned char IsPathing();
};


extern unsigned char IMovementQueryPathingState_TypeString[];
Object2* Actor_QMovementControllerNPC(void*);

unsigned char ActorMover::IsPathing()
{
    Object2* result;
    MovementControllerNPC* value3;
    void* value2;
    IMovementQueryPathingState* result2;
    unsigned char result3;
    void* result4;
    result = Actor_QMovementControllerNPC(pActor);
    value3 = result->m0;
    if (result->m0 != 0)
    {
        value2 = result->m0;
        _InterlockedIncrement((long*)&result->m0->uiRefCount);
        value3 = (MovementControllerNPC*)value2;
    }
    unsigned char value6;
    if (value3 != 0)
    {
        result2 = value3->vf3(IMovementQueryPathingState_TypeString);
        if (result2 == 0)
        {
            goto L_4c;
        }
        result3 = result2->IsPathing();
        if (result3 == 0)
        {
            goto L_4c;
        }
        value6 = 1;
    }
    else
    {
        L_4c: ;
        value6 = 0;
    }
    if (value3 != 0)
    {
        if (_InterlockedDecrement((long*)&value3->uiRefCount) == 0)
        {
            result4 = value3->vf0(1);
        }
    }
    return value6;
}
}   // namespace ns_ActorMover_IsPathing

// @f4 0x140f20df0  game/ai/movement/ActorMover.cpp:725
namespace ns_ActorMover_IsStopping {
struct BSTSmartPointerIntrusiveRefCount {};

// src: RTTI and movement controller symbols. Reference count inferred from ownership operations.
class MovementControllerNPC {
public:
    virtual ~MovementControllerNPC();
    virtual void ControllerVirtual1();
    virtual void ControllerVirtual2();
    virtual const IMovementInterface* GetInterface(const BSFixedString& name) const;

    long DecRef() { return _InterlockedDecrement(&refCount); }

    long refCount;
};

// src: Pathing request symbols. Reference count and type query inferred from usage.
class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
    virtual unsigned int GetType() const;

    long DecRef() { return _InterlockedExchangeAdd(&refCount, -1) - 1; }

    long refCount;
};

// src: Smart pointer types in the movement controller and pathing request signatures.
template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pointer(0) {}

    BSTSmartPointer(const BSTSmartPointer& other) : pointer(other.pointer) {
        if (pointer) {
            _InterlockedIncrement(&pointer->refCount);
        }
    }

    ~BSTSmartPointer() {
        T* object = pointer;
        if (object && object->DecRef() == 0) {
            delete object;
        }
    }

    T* Acquire() const {
        T* object = 0;
        if (pointer) {
            object = pointer;
            _InterlockedIncrement(&object->refCount);
        }
        return object;
    }

    T* get() const { return pointer; }
    T* operator->() const { return pointer; }

private:
    T* pointer;
};

// src: RTTI and MovementPathManagerArbiter symbols. Request query inferred from its output.
class IMovementQueryPathingState {
public:
    virtual ~IMovementQueryPathingState();
    virtual void GetCurrentRequest(BSPathingRequest*& request) const;
    virtual void PathingStateVirtual2();
    virtual void PathingStateVirtual3();
    virtual void PathingStateVirtual4();
    virtual void PathingStateVirtual5();
    virtual void PathingStateVirtual6();
    virtual void PathingStateVirtual7();
    virtual void PathingStateVirtual8();
    virtual void PathingStateVirtual9();
    virtual void PathingStateVirtual10();
    virtual bool IsPathing() const;
};

extern BSFixedString IMovementQueryPathingState_TypeString;

// src: PC_PDB_2019 movement controller getter.
class Actor {
public:
    const BSTSmartPointer<MovementControllerNPC>& QMovementControllerNPC() const;
};

unsigned int PathingRequestStopMoving_GetClassType(); // src: PC_PDB_2019 PathingRequestStopMoving::GetClassType

// src: PC_PDB_2019 ActorMover layout.
class ActorMover {
public:
    virtual ~ActorMover();
    bool IsStopping() const;

private:
    Actor* pActor;
};

// src: PC_PDB_2019 0x140f20df0
bool ActorMover::IsStopping() const {
    bool stopping = false;
    MovementControllerNPC* controller = pActor->QMovementControllerNPC().Acquire();
    if (controller) {
        const IMovementQueryPathingState* pathingState =
            reinterpret_cast<const IMovementQueryPathingState*>(controller->GetInterface(IMovementQueryPathingState_TypeString));
        if (pathingState && pathingState->IsPathing()) {
            BSPathingRequest* sprequest = 0;
            pathingState->GetCurrentRequest(sprequest);
            stopping = sprequest && sprequest->GetType() == PathingRequestStopMoving_GetClassType();
            BSPathingRequest* request = sprequest;
            if (request && request->DecRef() == 0) {
                delete request;
            }
        }
        if (controller->DecRef() == 0) {
            delete controller;
        }
    }
    return stopping;
}
}   // namespace ns_ActorMover_IsStopping

// @f4 0x140f20ee0  game/ai/movement/ActorMover.cpp:749
namespace ns_ActorMover_IsPathValid {
struct ActorMover;
struct Object2;
struct MovementControllerNPC;
struct IMovementQueryPathingState;

class Actor;
struct ActorMover
{
    uint8_t pad0[0x8];
    Actor* pActor;
    unsigned char ActorMover_IsPathValid();
};

struct Object2
{
    MovementControllerNPC* m0;
};

struct MovementControllerNPC
{
    virtual void vf0(int);
    virtual void RegisterInterface();
    virtual void vf2();
    virtual IMovementQueryPathingState* vf3(void*);
    int uiRefCount;
};

struct IMovementQueryPathingState
{
    virtual void vf0();
    virtual void GetCurrentRequest();
    virtual void GetCurrentPath();
    virtual void DidRequestComplete();
    virtual void DidRequestFail();
    virtual void IsRequestProcessing();
    virtual void IsRequestBuilding();
    virtual void GetCurrentPathingState();
    virtual void GetRequestState();
    virtual void DidPathingFail();
    virtual void IsPathingComplete();
    virtual void IsPathing();
    virtual unsigned char IsPathValid();
};

extern unsigned char IMovementQueryPathingState_TypeString[];
Object2* Actor_QMovementControllerNPC(void*);

unsigned char ActorMover::ActorMover_IsPathValid()
{
    unsigned char value8 = 0;
    Object2* result = Actor_QMovementControllerNPC(this->pActor);
    MovementControllerNPC* value9 = result->m0;
    if (result->m0 != 0)
    {
        MovementControllerNPC* value2 = result->m0;
        _InterlockedIncrement((long*)&result->m0->uiRefCount);
        if (value2 != 0)
        {
            IMovementQueryPathingState* result2 = value2->vf3(IMovementQueryPathingState_TypeString);
            if (result2 != 0)
            {
                value8 = result2->IsPathValid();
            }
            if (_InterlockedDecrement((long*)&value2->uiRefCount) == 0)
            {
                value2->vf0(1);
            }
        }
    }
    return value8;
}
}   // namespace ns_ActorMover_IsPathValid

// @f4 0x140f21240  game/ai/movement/ActorMover.cpp:917
namespace ns_ActorMover_GetCurrentSolution {
struct BSTSmartPointerIntrusiveRefCount {};

template<class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};

// The pathing solution's real PDB name in this build is the container placeholder.
class Container {
public:
    volatile long refCount;
    ~Container();
};

typedef Container BSPathingSolution;

class IMovementQueryPathingState {
public:
    virtual ~IMovementQueryPathingState();
    virtual void GetCurrentRequest() = 0;
    virtual bool GetSolution(BSTSmartPointer<BSPathingSolution>&) = 0;
};

class MovementControllerNPC {
public:
    virtual ~MovementControllerNPC();
    virtual void RegisterInterface() = 0;
    virtual void unk10() = 0;
    virtual IMovementQueryPathingState* FindInterface(const uint8_t&) = 0;
    volatile long refCount;
    void Release();
};

class Actor {
public:
    const BSTSmartPointer<MovementControllerNPC>& QMovementControllerNPC() const throw();
};

class ActorMover {
public:
    virtual ~ActorMover();
    Actor* pActor;
    bool GetCurrentSolution(BSTSmartPointer<BSPathingSolution>& arspRetPathingSolution) const;
};

extern uint8_t IMovementQueryPathingState_TypeString;
extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern "C" void MemoryManager_UpdateInitState(uint64_t*, int*);
extern "C" void MemoryManager_Deallocate(uint64_t*, void*, bool);

bool ActorMover::GetCurrentSolution(BSTSmartPointer<BSPathingSolution>& arspRetPathingSolution) const
{
    bool found = false;
    const long dec = -1;
    const BSTSmartPointer<MovementControllerNPC>& src = pActor->QMovementControllerNPC();
    MovementControllerNPC* controller = src.pPtr;
    if (src.pPtr)
        _InterlockedIncrement(&src.pPtr->refCount);
    if (controller) {

    IMovementQueryPathingState* provider = controller->FindInterface(IMovementQueryPathingState_TypeString);
    if (provider)
    {
        BSTSmartPointer<BSPathingSolution> spsolution;
        spsolution.pPtr = nullptr;
        if (provider->GetSolution(spsolution))
        {
            BSPathingSolution* previous = arspRetPathingSolution.pPtr;
            if (spsolution.pPtr != previous)
            {
                BSPathingSolution* incoming = spsolution.pPtr;
                if (incoming)
                    _InterlockedIncrement(&incoming->refCount);
                arspRetPathingSolution.pPtr = incoming;

                if (previous && _InterlockedExchangeAdd(&previous->refCount, dec) + dec == 0)
                {
                    previous->~BSPathingSolution();
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, previous, false);
                }
            }
            found = true;
        }
        BSPathingSolution* solution = spsolution.pPtr;
        if (solution && _InterlockedExchangeAdd(&solution->refCount, dec) + dec == 0)
        {
            solution->~BSPathingSolution();
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, solution, false);
        }
    }
    if (_InterlockedDecrement(&controller->refCount) == 0)
        delete controller;
    }
    return found;
}
}   // namespace ns_ActorMover_GetCurrentSolution

// @f4 0x140f21660  game/ai/movement/ActorMover.cpp:792
namespace ns_ActorMover_SetFlee {
struct LocalLookupResult;
struct LocalRefObject;

extern "C" char IMovementSetGoal_TypeString;

struct RefObject
{
    virtual void unk00(int flags) = 0;
    virtual bool unk08(RefObject** arg) = 0;
    virtual void unk10() = 0;
    virtual RefObject* unk18(void* arg) = 0;

    long refCount;
};

class Actor;
struct ActorMover
{
    uint64_t unk00;
    Actor* pActor;
    bool SetFlee(RefObject** source);
};

struct LookupResult
{
    RefObject* current;
};

static inline void ReleaseRef(RefObject* object)
{
    if (object != 0 && _InterlockedDecrement(&object->refCount) == 0)
        object->unk00(1);
}
LocalLookupResult* Actor_QMovementControllerNPC(void*, LocalRefObject**);

bool ActorMover::SetFlee(RefObject** aspRequest)
{
    RefObject* held = *aspRequest;
    if (held != 0)
        _InterlockedIncrement(&held->refCount);

    bool found = false;

    LookupResult* result = reinterpret_cast<LookupResult*>(Actor_QMovementControllerNPC(pActor, reinterpret_cast<LocalRefObject**>(aspRequest)));
    RefObject* current = result->current;

    if (result->current != 0)
        _InterlockedIncrement(&current->refCount);

    if (current != 0)
    {
        RefObject* other = current->unk18(&IMovementSetGoal_TypeString);
        if (other != 0)
            found = other->unk08(&held);

        if (_InterlockedDecrement(&current->refCount) == 0)
            current->unk00(1);
    }

    ReleaseRef(held);
    return found;
}
}   // namespace ns_ActorMover_SetFlee

// @f4 0x140f21710  game/ai/movement/ActorMover.cpp:801
namespace ns_ActorMover_SetHide {
extern "C" char IMovementSetGoal_TypeString;

struct LocalRefObject
{
    virtual void unk00(int flags) = 0;
    virtual bool unk08(LocalRefObject** arg) = 0;
    virtual void unk10() = 0;
    virtual LocalRefObject* unk18(void* arg) = 0;

    long refCount;
};

class Actor;
struct ActorMover
{
    uint64_t unk00;
    Actor* pActor;
    bool SetHide(LocalRefObject** source);
};

struct LocalLookupResult
{
    LocalRefObject* current;
};

static inline void ReleaseRef(LocalRefObject* object)
{
    if (object != 0 && _InterlockedDecrement(&object->refCount) == 0)
        object->unk00(1);
}

LocalLookupResult* Actor_QMovementControllerNPC(void* resolver, LocalRefObject** source);

bool ActorMover::SetHide(LocalRefObject** aspRequest)
{
    LocalRefObject* held = *aspRequest;
    if (held != 0)
        _InterlockedIncrement(&held->refCount);

    bool found = false;

    LocalLookupResult* result = Actor_QMovementControllerNPC(pActor, aspRequest);
    LocalRefObject* current = result->current;

    if (result->current != 0)
        _InterlockedIncrement(&current->refCount);

    if (current != 0)
    {
        LocalRefObject* other = current->unk18(&IMovementSetGoal_TypeString);
        if (other != 0)
            found = other->unk08(&held);

        if (_InterlockedDecrement(&current->refCount) == 0)
            current->unk00(1);
    }

    ReleaseRef(held);
    return found;
}
}   // namespace ns_ActorMover_SetHide

// @f4 0x140f217c0  game/ai/movement/ActorMover.cpp:810
namespace ns_ActorMover_SetGoalFromLOSRequest {
// src: PC_PDB_2019 0x140f217c0
class MovementControllerNPC { public: void** vtbl; };
class PathingRequestLOS { public: void** vtbl; };
struct BSTSmartPointerIntrusiveRefCount {};
struct RefCountedBase { void** vtbl; volatile long refCount; };

template<class T, class P> class BSTSmartPointer { public:
    T* ptr;
    BSTSmartPointer() throw() : ptr(0) {}
    BSTSmartPointer(BSTSmartPointer const& o) throw() : ptr(o.ptr)
    { if (o.ptr) _InterlockedIncrement(&((RefCountedBase*)ptr)->refCount); }
    ~BSTSmartPointer() throw()
    {
        T* old = ptr;
        if (old && _InterlockedDecrement(&((RefCountedBase*)old)->refCount) == 0)
            ((void(*)(RefCountedBase*,int))((RefCountedBase*)old)->vtbl[0])((RefCountedBase*)old, 1);
    }
    operator bool() const throw() { return ptr != 0; }
};

class Actor { public:
    BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount> const& QMovementControllerNPC() const throw();
};
struct ActorMover { void* vtbl; Actor* pActor;
    bool SetGoalFromLOSRequest(BSTSmartPointer<PathingRequestLOS, BSTSmartPointerIntrusiveRefCount> const& aspRequest) throw();
};
extern "C" { extern char IMovementSetGoal_TypeString[]; }

bool ActorMover::SetGoalFromLOSRequest(BSTSmartPointer<PathingRequestLOS, BSTSmartPointerIntrusiveRefCount> const& aspRequest) throw()
{
    BSTSmartPointer<PathingRequestLOS, BSTSmartPointerIntrusiveRefCount> request(aspRequest);
    bool result = false;
    BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount> controller(pActor->QMovementControllerNPC());
    if (controller)
    {
        RefCountedBase* p = ((RefCountedBase* (*)(MovementControllerNPC*, const void*))controller.ptr->vtbl[3])(controller.ptr, IMovementSetGoal_TypeString);
        if (p)
            result = ((bool (*)(RefCountedBase*, BSTSmartPointer<PathingRequestLOS, BSTSmartPointerIntrusiveRefCount> const&))p->vtbl[1])(p, request);
    }
    return result;
}
}   // namespace ns_ActorMover_SetGoalFromLOSRequest

// @f4 0x140f21870  game/ai/movement/ActorMover.cpp:819
namespace ns_ActorMover_SetSafeStraightLine {
// src: PC_PDB_2019 0x140f21870

class MovementControllerNPC;
class PathingRequestSafeStraightLine;
struct BSTSmartPointerIntrusiveRefCount {};


template <class T, class Policy>
class BSTSmartPointer {
public:
    T* ptr; // +0
    BSTSmartPointer() throw() : ptr(0) {}
    BSTSmartPointer(const BSTSmartPointer& o) throw() : ptr(o.ptr)
    {
        if (o.ptr) _InterlockedIncrement(&((RefBase*)o.ptr)->refCount);
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& o) throw()
    {
        T* p = o.ptr;
        if (p) _InterlockedIncrement(&(p)->refCount);
        T* old = ptr;
        ptr = p;
        if (old && _InterlockedDecrement(&(old)->refCount) == 0) ((void (**)(void*, int))*old)[0](old, 1);
        return *this;
    }
    ~BSTSmartPointer() throw()
    {
        T* old = ptr;
        if (old && _InterlockedDecrement(&((RefBase*)old)->refCount) == 0) ((void (**)(void*, int))*(void***)old)[0](old, 1);
    }
};

class TESFileArray;
class Actor {
public:
    char pad[8];
    TESFileArray* pActorData; // +8
    const BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount>& QMovementControllerNPC() const;
};

extern "C" char IMovementSetGoal_TypeString[];

class ActorMover {
public:
    char pad[8];
    Actor* pActor; // +8
    bool SetSafeStraightLine(const BSTSmartPointer<PathingRequestSafeStraightLine, BSTSmartPointerIntrusiveRefCount>& aspRequest) throw();
};

bool ActorMover::SetSafeStraightLine(const BSTSmartPointer<PathingRequestSafeStraightLine, BSTSmartPointerIntrusiveRefCount>& aspRequest) throw()
{
    BSTSmartPointer<PathingRequestSafeStraightLine, BSTSmartPointerIntrusiveRefCount> request(aspRequest);
    bool ret = false;
    BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount> ctrl(pActor->QMovementControllerNPC());
    if (!!ctrl.ptr)
    {
        void** vt = *(void***)ctrl.ptr;
        void* result = ((void* (__fastcall *)(void*, const void*))vt[3])(ctrl.ptr, IMovementSetGoal_TypeString);
        if (result)
        {
            void** rvt = *(void***)result;
            ret = ((bool (__fastcall *)(void*, void*))rvt[1])(result, &request);
        }
    }
    return ret;
}
}   // namespace ns_ActorMover_SetSafeStraightLine

// @f4 0x140f21920  game/ai/movement/ActorMover.cpp:972
namespace ns_ActorMover_BuildRequest_NiPoint3 {
struct Localm38;

struct Localm38
{
	char pad00[0x30];
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_Pathing;
void Pathing_MakePathingLocation_TESWorldSpace(unsigned __int64, void*, unsigned __int64, unsigned __int64, unsigned __int64);
void ActorMover_BuildRequest_BSPathingLocation(unsigned __int64, unsigned __int64, void*, float, unsigned __int64, unsigned char);
void BSPathingLocation_dtor(void*);

void ActorMover_BuildRequest_NiPoint3(unsigned __int64 apActor, unsigned __int64 aspRequest, unsigned __int64 aGoalLocation, unsigned __int64 apCell, unsigned __int64 apWorldSpace, float afTargetRadius, unsigned __int64 apAvoidNodes)
{
	Localm38 dest;
	Pathing_MakePathingLocation_TESWorldSpace(BSTSingletonSDMBase_pinstanceS_Pathing, &dest, aGoalLocation, apCell, apWorldSpace);
	ActorMover_BuildRequest_BSPathingLocation(apActor, aspRequest, &dest, afTargetRadius, apAvoidNodes, 0);
	BSPathingLocation_dtor(&dest);
}
}   // namespace ns_ActorMover_BuildRequest_NiPoint3

// @f4 0x140f22c70  game/ai/AIProcess.h:1380
namespace ns_ActorMover_lambda_f44117b8_operator_call {
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void *object);

int ActorMover_lambda_f44117b8_operator_call(void *object) {
  BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*reinterpret_cast<void **>(object));
  return BSContainer::Continue;
}
}   // namespace ns_ActorMover_lambda_f44117b8_operator_call

// @f4 0x140f22ca0  game/ai/AIProcess.h:1395
namespace ns_ActorMover_lambda_406d4f93_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int ActorMover_lambda_406d4f93_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_ActorMover_lambda_406d4f93_operator_call

// @f4 0x140f22cd0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ActorMover_lambda_d42345d7_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool ActorMover_lambda_d42345d7_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB((char*)BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_ActorMover_lambda_d42345d7_operator_call

// @f4 0x140f22d50  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ActorMover_lambda_88cab728_operator_call {
struct Manager {
    char pad000[0x200];
    char handles[8];  // 200
};
extern Manager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Register (id, object) in the manager's handle table.
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* handles, void* object, uint32_t id);

// Visitor: register each object under the visitor's id; always continue (returns 0 = keep going).
struct LocalVisitor {
    uint32_t id;

    bool ActorMover_lambda_88cab728_operator_call(void* const* object);
};

bool LocalVisitor::ActorMover_lambda_88cab728_operator_call(void* const* aHandle)
{
    if (*aHandle != NULL)
    {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->handles, *aHandle, id);
    }
    return false;
}
}   // namespace ns_ActorMover_lambda_88cab728_operator_call

// @f4 0x140f22de0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ActorMover_lambda_24e49ca5_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool ActorMover_lambda_24e49ca5_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_ActorMover_lambda_24e49ca5_operator_call

// @f4 0x140f22e00  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ActorMover_lambda_24e49ca5_helper_func_cdecl {
// Callee declarations
extern void __fastcall BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* a1, void* a2);
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

// Lambda helper: forces the handle through the global singleton, always succeeds // src: PDB 1.10.155
char __cdecl ActorMover_lambda_24e49ca5_helper_func_cdecl(void* aHandle) {
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return 1;
}
}   // namespace ns_ActorMover_lambda_24e49ca5_helper_func_cdecl

// @f4 0x140f22e50  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ActorMover_lambda_d7ad0377_operator_call {
// Singleton holding the animation entry database; the entry database base is at +0x100.
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

// Ctrl is a volatile atomic word in the resource entry.
struct AnimationDBCtrl
{
	volatile unsigned int Value;
};

struct AnimationDBEntry
{
	char NameID[0xc];
	AnimationDBCtrl Ctrl;
};

// BSResource::EntryDBBase<BShkbHkxDB::DBTraits>::ForceLoadEntry // src: PDB 1.10.155
extern void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void *aDBBase, AnimationDBEntry *aEntry);

// <lambda_d7ad0377756a91a7a8c24900977bf5a2>::operator() // src: PDB 1.10.155
bool ActorMover_lambda_d7ad0377_operator_call(void *aHandle, AnimationDBEntry **aEntries)
{
	AnimationDBEntry *entry = *aEntries;
	unsigned __int64 instance = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

	unsigned int state = entry->Ctrl.Value & 0x70000000u;
	state += 0xF0000000u;
	if ((state & 0xEFFFFFFFu) == 0)
	{
		BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB((void *)(instance + 0x100), entry);
		(void)entry->Ctrl.Value;
	}
	return true;
}
}   // namespace ns_ActorMover_lambda_d7ad0377_operator_call

// @f4 0x140f22ea0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ActorMover_lambda_d7ad0377_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ActorMover_lambda_d7ad0377_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_ActorMover_lambda_d7ad0377_helper_func_cdecl

// @f4 0x140f22f40  game/ai/AIProcess.h:1441
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* receiver, const void* const* entry);

int ActorMover_lambda_a9ee9c3b_operator_call(const EntryFilter* self, const void* const* entry)
{
    const void* incoming = *entry;
    uint8_t expected = *self->acceptedType;
    uint8_t actual = static_cast<const uint8_t*>(incoming)[0x1a];
    if (actual == expected) {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*self->receiver, entry);
    }
    return 1;
}

// @f4 0x140f22f80  game/ai/AIProcess.h:1453
namespace ns_ActorMover_lambda_c46ea825_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int ActorMover_lambda_c46ea825_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_ActorMover_lambda_c46ea825_operator_call

// @f4 0x140f22fc0  game/ai/AIProcess.h:1441
namespace ns_ActorMover_lambda_d5ae8381_operator_call {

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

uint32_t ActorMover_lambda_d5ae8381_operator_call(Functor* self, Form** arEquippedItem)
{
    return (*self)(arEquippedItem);
}
}   // namespace ns_ActorMover_lambda_d5ae8381_operator_call

// @f4 0x140f23070  bssystem/BSTSmartPointer.h:224
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	long iRefCount;
};

RefCounted** BSTSmartPointer_operator_assign_BSPathingRequest_PathingRequestFly(RefCounted** apThis, RefCounted* const* apOther)
{
	RefCounted* pNew = *apOther;
	RefCounted* pOld = *apThis;
	if (pNew)
		_InterlockedIncrement(&pNew->iRefCount);
	*apThis = pNew;
	if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
		pOld->Dtor(1);
	return apThis;
}

// @f4 0x140f230b0  bscore/BSTScatterTable.h:962
typedef void (*VisitFn)(void* key, void* val);

void BSTScatterTableBase_KillTable_IMovementParameters(void* self, VisitFn fn, bool resetCount)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint8_t* entries = *reinterpret_cast<uint8_t**>(base + 0x618);
    if (entries != nullptr) {
        uint32_t cap = *reinterpret_cast<uint32_t*>(base + 0x4);
        while (cap != 0) {
            --cap;
            if (*reinterpret_cast<void**>(entries + 0x10) != nullptr) {
                fn(entries, entries + 0x8);
                *reinterpret_cast<void**>(entries + 0x10) = nullptr;
            }
            entries += 0x18;
        }
        if (resetCount) {
            *reinterpret_cast<uint32_t*>(base + 0x4) = 0;
            *reinterpret_cast<void**>(base + 0x618) = nullptr;
        }
    } else {
        *reinterpret_cast<uint32_t*>(base + 0x4) = 0;
    }
    uint32_t cap = *reinterpret_cast<uint32_t*>(base + 0x4);
    *reinterpret_cast<uint32_t*>(base + 0x8) = cap;
    *reinterpret_cast<uint32_t*>(base + 0xc) = cap;
}

// @f4 0x140f23140  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_ActorMover {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_IMovementParameters(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_ActorMover(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const uintptr_t* aValue)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, aKey, aValue);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, aKey);
            if (found) {
                found->value = *aValue;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_IMovementParameters(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, aKey, aValue);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, aKey, aValue);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_ActorMover

// @f4 0x140f232b0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_ActorMover {
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);
bool BSTScatterTableKernel_SetAt_ActorMover(char* map, void* entries, unsigned int hash, unsigned int* key, void* value, bool* inserted);
void BSTScatterTableBase_Rehash_IMovementParameters(char* map);

// Inserts a key/value pair into the hash map, growing the table until the
// insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_ActorMover(char* map, unsigned int* aKey, void* aValue, bool* arPreviousValue)
{
    unsigned int hashOut;
    BSCRC32_GenerateCRC_2(&hashOut, *aKey, 0);
    const unsigned int hash = hashOut;
    while (!BSTScatterTableKernel_SetAt_ActorMover(map, *(void**)(map + 0x618), hash, aKey, aValue, arPreviousValue))
    {
        BSTScatterTableBase_Rehash_IMovementParameters(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_ActorMover

// @f4 0x140f23350  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_MovementParameters {
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;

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
    bool BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_ActorMover_2(uint32_t& key, IBSTCreator<IMovementParameters>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_IMovementParameters();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementParameters, IMovementParameters >, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64 > > : public BSTDerivedCreator<MovementParameters, IMovementParameters > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<IMovementParameters>* creator = this;
        BSTSingletonImplicit_QInstance_IMovementParameters()->creators.BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_ActorMover_2(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<MovementParameters, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<MovementParameters, IMovementParameters >, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MovementParameters, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementParameters, IMovementParameters >, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_MovementParameters

// @f4 0x140f233a0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_MovementParametersFixed {
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;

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
    bool BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_ActorMover_2(uint32_t& key, IBSTCreator<IMovementParameters>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_IMovementParameters();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementParametersFixed, IMovementParameters >, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64 > > : public BSTDerivedCreator<MovementParametersFixed, IMovementParameters > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<IMovementParameters>* creator = this;
        BSTSingletonImplicit_QInstance_IMovementParameters()->creators.BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_ActorMover_2(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<MovementParametersFixed, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<MovementParametersFixed, IMovementParameters >, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MovementParametersFixed, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementParametersFixed, IMovementParameters >, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_MovementParametersFixed

// @f4 0x140f233f0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_MovementParameters {
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;


// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_ActorMover_2(uint32_t& key, IBSTCreator<IMovementParameters>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_IMovementParameters();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<MovementParameters, IMovementParameters >, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<IMovementParameters>* creator = this;
    BSTSingletonImplicit_QInstance_IMovementParameters()->creators.BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_ActorMover_2(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_MovementParameters

// @f4 0x140f23440  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_MovementParametersFixed {
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class IMovementParameters;
class MovementParametersFixed;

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
    bool BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_ActorMover_2(uint32_t& key, IBSTCreator<IMovementParameters>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_IMovementParameters();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<MovementParametersFixed, IMovementParameters >, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<IMovementParameters>* creator = this;
    BSTSingletonImplicit_QInstance_IMovementParameters()->creators.BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_ActorMover_2(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_MovementParametersFixed

// @f4 0x140f23490  bspathfinding/bstpathingfactory.h:127
namespace ns_AutoRegisterSmartPtrDerivedPathingType_ctor_MovementParameters {
extern const uint8_t AutoRegisterFactory_vftable_MovementParameters;
extern const uint8_t AutoRegisterSmartPtrDerivedPathingType_vftable_MovementParameters;

struct FactoryManager {
    uint8_t field_0[0x618];
    void* registry;
};

struct FactoryInstance {
    uint64_t field_0;
    FactoryManager manager;
};

FactoryInstance* BSTSingletonImplicit_QInstance_IMovementParameters();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
bool BSTScatterTableKernel_SetAt_ActorMover(FactoryManager* manager, void* registry, uint32_t hash, uint32_t* key,
                   Factory** owner, bool* inserted);
void BSTScatterTableBase_Rehash_IMovementParameters(FactoryManager* manager);

// Registers the factory with the factory manager, retrying until the registration is accepted.
Factory* AutoRegisterSmartPtrDerivedPathingType_ctor_MovementParameters(Factory* factory, uint32_t aiIdentifier)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = aiIdentifier;
    factory->vtable = &AutoRegisterFactory_vftable_MovementParameters;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_IMovementParameters()->manager;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_ActorMover(manager, manager->registry, bucket, &aiIdentifier, &owner, &inserted)) {
        BSTScatterTableBase_Rehash_IMovementParameters(manager);
    }
    factory->vtable = &AutoRegisterSmartPtrDerivedPathingType_vftable_MovementParameters;
    return factory;
}
}   // namespace ns_AutoRegisterSmartPtrDerivedPathingType_ctor_MovementParameters

// @f4 0x140f23550  bspathfinding/bstpathingfactory.h:127
namespace ns_AutoRegisterSmartPtrDerivedPathingType_ctor_MovementParametersFixed {
extern const uint8_t AutoRegisterFactory_vftable_MovementParametersFixed;
extern const uint8_t AutoRegisterSmartPtrDerivedPathingType_vftable_MovementParametersFixed;

struct FactoryManager {
    uint8_t field_0[0x618];
    void* registry;
};

struct FactoryInstance {
    uint64_t field_0;
    FactoryManager manager;
};

FactoryInstance* BSTSingletonImplicit_QInstance_IMovementParameters();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
bool BSTScatterTableKernel_SetAt_ActorMover(FactoryManager* manager, void* registry, uint32_t hash, uint32_t* key,
                   Factory** owner, bool* inserted);
void BSTScatterTableBase_Rehash_IMovementParameters(FactoryManager* manager);

// Registers the factory with the factory manager, retrying until the registration is accepted.
Factory* AutoRegisterSmartPtrDerivedPathingType_ctor_MovementParametersFixed(Factory* factory, uint32_t aiIdentifier)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = aiIdentifier;
    factory->vtable = &AutoRegisterFactory_vftable_MovementParametersFixed;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_IMovementParameters()->manager;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_ActorMover(manager, manager->registry, bucket, &aiIdentifier, &owner, &inserted)) {
        BSTScatterTableBase_Rehash_IMovementParameters(manager);
    }
    factory->vtable = &AutoRegisterSmartPtrDerivedPathingType_vftable_MovementParametersFixed;
    return factory;
}
}   // namespace ns_AutoRegisterSmartPtrDerivedPathingType_ctor_MovementParametersFixed

// @f4 0x140f23850  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_IMovementParameters {
struct HashEntry {
    uint64_t key;      // 00
    uint64_t value;    // 08
    HashEntry* next;   // 10

    void BSTScatterTableKernel_NoOpFunctor_IMovementParameters(uint64_t* item);
};

struct StaticHashTable {
    uint32_t unk00;
    uint32_t capacity;     // 04
    uint32_t free;         // 08
    uint32_t good;         // 0C
    const void* sentinel;  // 10
    HashEntry buffer[64];  // 18
    HashEntry* entries;    // 618

    void BSTScatterTableBase_dtor_IMovementParameters();
};

// Destroys every occupied entry, releases the entry block and resets the counters.
void StaticHashTable::BSTScatterTableBase_dtor_IMovementParameters()
{
    HashEntry* entry = entries;
    if (entry) {
        uint32_t remaining = capacity;
        while (remaining) {
            --remaining;
            if (entry->next) {
                entry->BSTScatterTableKernel_NoOpFunctor_IMovementParameters(&entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        capacity = 0;
        free = 0;
        entries = 0;
    } else {
        capacity = 0;
        free = 0;
    }
    good = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_IMovementParameters

// @f4 0x140f23990
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementParameters {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class IMovementParameters;

class MovementParameters;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, int T1> class BSTSmartPointerPathingFactoryManager;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VIMovementParameters@@@@)
template <>
struct IBSTCreator<IMovementParameters> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementParameters@@VIMovementParameters@@@@)
template <>
struct BSTDerivedCreator<MovementParameters, IMovementParameters> : public IBSTCreator<IMovementParameters> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VMovementParameters@@VIMovementParameters@@@@V?$BSTSmartPointerPathingFactoryManager@VIMovementParameters@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementParameters, IMovementParameters>, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>> : public BSTDerivedCreator<MovementParameters, IMovementParameters> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VMovementParameters@@V?$BSTSmartPointerPathingFactoryManager@VIMovementParameters@@$0EA@@@@@)
template <>
struct AutoRegisterCreator<MovementParameters, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>> : public AutoRegisterFactory<BSTDerivedCreator<MovementParameters, IMovementParameters>, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<MovementParameters, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<MovementParameters, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<MovementParameters, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementParameters

// @f4 0x140f239e0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementParametersFixed {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class IMovementParameters;

class MovementParametersFixed;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, int T1> class BSTSmartPointerPathingFactoryManager;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VIMovementParameters@@@@)
template <>
struct IBSTCreator<IMovementParameters> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementParametersFixed@@VIMovementParameters@@@@)
template <>
struct BSTDerivedCreator<MovementParametersFixed, IMovementParameters> : public IBSTCreator<IMovementParameters> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VMovementParametersFixed@@VIMovementParameters@@@@V?$BSTSmartPointerPathingFactoryManager@VIMovementParameters@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementParametersFixed, IMovementParameters>, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>> : public BSTDerivedCreator<MovementParametersFixed, IMovementParameters> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VMovementParametersFixed@@V?$BSTSmartPointerPathingFactoryManager@VIMovementParameters@@$0EA@@@@@)
template <>
struct AutoRegisterCreator<MovementParametersFixed, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>> : public AutoRegisterFactory<BSTDerivedCreator<MovementParametersFixed, IMovementParameters>, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<MovementParametersFixed, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<MovementParametersFixed, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<MovementParametersFixed, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementParametersFixed

// @f4 0x140f23a30
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementParameters {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class IMovementParameters;

class MovementParameters;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, int T1> class BSTSmartPointerPathingFactoryManager;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VIMovementParameters@@@@)
template <>
struct IBSTCreator<IMovementParameters> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementParameters@@VIMovementParameters@@@@)
template <>
struct BSTDerivedCreator<MovementParameters, IMovementParameters> : public IBSTCreator<IMovementParameters> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VMovementParameters@@VIMovementParameters@@@@V?$BSTSmartPointerPathingFactoryManager@VIMovementParameters@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementParameters, IMovementParameters>, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>> : public BSTDerivedCreator<MovementParameters, IMovementParameters> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<MovementParameters, IMovementParameters>, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<MovementParameters, IMovementParameters>, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<MovementParameters, IMovementParameters>, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementParameters

// @f4 0x140f23a80
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementParametersFixed {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class IMovementParameters;

class MovementParametersFixed;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, int T1> class BSTSmartPointerPathingFactoryManager;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VIMovementParameters@@@@)
template <>
struct IBSTCreator<IMovementParameters> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementParametersFixed@@VIMovementParameters@@@@)
template <>
struct BSTDerivedCreator<MovementParametersFixed, IMovementParameters> : public IBSTCreator<IMovementParameters> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VMovementParametersFixed@@VIMovementParameters@@@@V?$BSTSmartPointerPathingFactoryManager@VIMovementParameters@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementParametersFixed, IMovementParameters>, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>> : public BSTDerivedCreator<MovementParametersFixed, IMovementParameters> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<MovementParametersFixed, IMovementParameters>, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<MovementParametersFixed, IMovementParameters>, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<MovementParametersFixed, IMovementParameters>, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementParametersFixed

// @f4 0x140f23ad0
namespace ns_AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_MovementParameters {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class IMovementParameters;

class MovementParameters;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class T0, class T1, int T2> struct AutoRegisterSmartPtrDerivedPathingType;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, int T1> class BSTSmartPointerPathingFactoryManager;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VIMovementParameters@@@@)
template <>
struct IBSTCreator<IMovementParameters> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementParameters@@VIMovementParameters@@@@)
template <>
struct BSTDerivedCreator<MovementParameters, IMovementParameters> : public IBSTCreator<IMovementParameters> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VMovementParameters@@VIMovementParameters@@@@V?$BSTSmartPointerPathingFactoryManager@VIMovementParameters@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementParameters, IMovementParameters>, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>> : public BSTDerivedCreator<MovementParameters, IMovementParameters> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VMovementParameters@@V?$BSTSmartPointerPathingFactoryManager@VIMovementParameters@@$0EA@@@@@)
template <>
struct AutoRegisterCreator<MovementParameters, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>> : public AutoRegisterFactory<BSTDerivedCreator<MovementParameters, IMovementParameters>, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AU?$AutoRegisterSmartPtrDerivedPathingType@VMovementParameters@@VIMovementParameters@@$0EA@@@)
template <>
struct AutoRegisterSmartPtrDerivedPathingType<MovementParameters, IMovementParameters, 64> : public AutoRegisterCreator<MovementParameters, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>> {
public:
    virtual ~AutoRegisterSmartPtrDerivedPathingType() {}
};

// src: RTTI (slot 0 of AutoRegisterSmartPtrDerivedPathingType<MovementParameters, IMovementParameters, 64>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterSmartPtrDerivedPathingType<MovementParameters, IMovementParameters, 64>* object, unsigned int flags)
{
    object->AutoRegisterSmartPtrDerivedPathingType<MovementParameters, IMovementParameters, 64>::~AutoRegisterSmartPtrDerivedPathingType();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_MovementParameters

// @f4 0x140f23b20
namespace ns_AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_MovementParametersFixed {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class IMovementParameters;

class MovementParametersFixed;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class T0, class T1, int T2> struct AutoRegisterSmartPtrDerivedPathingType;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, int T1> class BSTSmartPointerPathingFactoryManager;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VIMovementParameters@@@@)
template <>
struct IBSTCreator<IMovementParameters> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementParametersFixed@@VIMovementParameters@@@@)
template <>
struct BSTDerivedCreator<MovementParametersFixed, IMovementParameters> : public IBSTCreator<IMovementParameters> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VMovementParametersFixed@@VIMovementParameters@@@@V?$BSTSmartPointerPathingFactoryManager@VIMovementParameters@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementParametersFixed, IMovementParameters>, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>> : public BSTDerivedCreator<MovementParametersFixed, IMovementParameters> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VMovementParametersFixed@@V?$BSTSmartPointerPathingFactoryManager@VIMovementParameters@@$0EA@@@@@)
template <>
struct AutoRegisterCreator<MovementParametersFixed, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>> : public AutoRegisterFactory<BSTDerivedCreator<MovementParametersFixed, IMovementParameters>, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AU?$AutoRegisterSmartPtrDerivedPathingType@VMovementParametersFixed@@VIMovementParameters@@$0EA@@@)
template <>
struct AutoRegisterSmartPtrDerivedPathingType<MovementParametersFixed, IMovementParameters, 64> : public AutoRegisterCreator<MovementParametersFixed, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>> {
public:
    virtual ~AutoRegisterSmartPtrDerivedPathingType() {}
};

// src: RTTI (slot 0 of AutoRegisterSmartPtrDerivedPathingType<MovementParametersFixed, IMovementParameters, 64>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterSmartPtrDerivedPathingType<MovementParametersFixed, IMovementParameters, 64>* object, unsigned int flags)
{
    object->AutoRegisterSmartPtrDerivedPathingType<MovementParametersFixed, IMovementParameters, 64>::~AutoRegisterSmartPtrDerivedPathingType();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_MovementParametersFixed

// @f4 0x140f23b70
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementParameters {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class IMovementParameters;

class MovementParameters;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VIMovementParameters@@@@)
template <>
struct IBSTCreator<IMovementParameters> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementParameters@@VIMovementParameters@@@@)
template <>
struct BSTDerivedCreator<MovementParameters, IMovementParameters> : public IBSTCreator<IMovementParameters> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<MovementParameters, IMovementParameters>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<MovementParameters, IMovementParameters>* object, unsigned int flags)
{
    object->BSTDerivedCreator<MovementParameters, IMovementParameters>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementParameters

// @f4 0x140f23bc0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementParametersFixed {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class IMovementParameters;

class MovementParametersFixed;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VIMovementParameters@@@@)
template <>
struct IBSTCreator<IMovementParameters> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementParametersFixed@@VIMovementParameters@@@@)
template <>
struct BSTDerivedCreator<MovementParametersFixed, IMovementParameters> : public IBSTCreator<IMovementParameters> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<MovementParametersFixed, IMovementParameters>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<MovementParametersFixed, IMovementParameters>* object, unsigned int flags)
{
    object->BSTDerivedCreator<MovementParametersFixed, IMovementParameters>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementParametersFixed

// @f4 0x140f23c10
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

void* BSTScatterTableEntry_scalar_deleting_dtor_IMovementParameters(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}

// @f4 0x140f23c60
namespace ns_IBSTCreator_IMovementParameters_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class IMovementParameters;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VIMovementParameters@@@@)
template <>
struct IBSTCreator<IMovementParameters> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (slot 0 of IBSTCreator<IMovementParameters>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(IBSTCreator<IMovementParameters>* object, unsigned int flags)
{
    object->IBSTCreator<IMovementParameters>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_IBSTCreator_IMovementParameters_scalar_deleting_dtor

// @f4 0x140f23cb0
namespace ns_ActorMover_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVActorMover@@)
class ActorMover {
public:
    virtual ~ActorMover() {}

    void* ScalarDeletingDestructor(unsigned int flags);
};

// src: RTTI (slot 0 of ActorMover's vtable: its scalar deleting destructor, written out). Runs the destructor chain,
// which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ActorMover::ScalarDeletingDestructor(unsigned int flags)
{
    this->ActorMover::~ActorMover();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_ActorMover_scalar_deleting_dtor

// @f4 0x140f23d30  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_MovementParameters_IMovementParameters_Create {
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

// The settings of a moving actor.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class IMovementParameters {
public:
    IMovementParameters() : refCount(0) {}
    virtual ~IMovementParameters();

    uint32_t refCount;
};

// A speed that starts unset (-1).  src: reasoned
struct NiPoint3 {
    NiPoint3() : value(-1.0f) {}

    float value;
};

// How fast an actor moves and turns.  src: RTTI (vtable name); layout src: reasoned
class MovementParameters : public IMovementParameters {
public:
    MovementParameters()
    {
    }
    ~MovementParameters();

    NiPoint3 walkSpeed;
    NiPoint3 runSpeed;
    NiPoint3 rotateSpeed;
    NiPoint3 rotateRunSpeed;
    NiPoint3 acceleration;
    NiPoint3 deceleration;
    NiPoint3 turnSpeed;
};

// Allocates and constructs a new MovementParameters.  src: modding community (Buffout 4 PDB)
template <>
IMovementParameters* BSTDerivedCreator<MovementParameters, IMovementParameters>::Create()
{
    void* memory = GetMemoryManager().MemoryManager_Allocate(0x30, 0, false);  // sizeof(MovementParameters)
    return memory ? new (memory) MovementParameters : 0;
}
}   // namespace ns_BSTDerivedCreator_MovementParameters_IMovementParameters_Create

// @f4 0x140f23dc0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_MovementParametersFixed_IMovementParameters_Create {
class MemoryManager;
class MovementParametersFixed;
class IMovementParameters;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern MovementParametersFixed* MovementParametersFixed_ctor(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<MovementParametersFixed, IMovementParameters> {
public:
    virtual ~BSTDerivedCreator();
    virtual MovementParametersFixed* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
MovementParametersFixed* BSTDerivedCreator<MovementParametersFixed, IMovementParameters>::Create()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t objectSize = 0x30;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, objectSize, 0, false);
    if (storage) {
        return MovementParametersFixed_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_MovementParametersFixed_IMovementParameters_Create

// @f4 0x140f23e20  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_MovementParameters_IMovementParameters_Destroy {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class MovementParameters;

template <class TDerived, class TBase> struct BSTDerivedCreator;


// src: RTTI (.?AVIMovementParameters@@)
class IMovementParameters : public BSIntrusiveRefCounted {
public:
    virtual ~IMovementParameters() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<MovementParameters, IMovementParameters>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<MovementParameters, IMovementParameters>* creator, IMovementParameters* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_MovementParameters_IMovementParameters_Destroy

// @f4 0x140f23e40  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_MovementParametersFixed_IMovementParameters_Destroy {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class MovementParametersFixed;

template <class TDerived, class TBase> struct BSTDerivedCreator;


// src: RTTI (.?AVIMovementParameters@@)
class IMovementParameters : public BSIntrusiveRefCounted {
public:
    virtual ~IMovementParameters() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<MovementParametersFixed, IMovementParameters>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<MovementParametersFixed, IMovementParameters>* creator, IMovementParameters* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_MovementParametersFixed_IMovementParameters_Destroy

// @f4 0x140f23e60  bscore/BSTScatterTable.h:211
struct Self {
    void* f0;
    void* f1;
    void* value;
};

void BSTScatterTableKernel_DestructEntry_IMovementParameters(Self* self)
{
    self->value = nullptr;
}

// @f4 0x140f23e70  bscore/BSTScatterTable.h:236
// BSTScatterTableEntry<uint, IBSTCreator<IMovementParameters>*>: one slot of the hash table.
struct UintIBSTCreatorIMovementParametersEntry {
    uint32_t key;
    void* value;
    UintIBSTCreatorIMovementParametersEntry* next;
};

// BSTScatterTableKernel for keys uint and values IBSTCreator<IMovementParameters>*: the counts of a hash table.
struct UintIBSTCreatorIMovementParametersEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintIBSTCreatorIMovementParametersEntry* GetNewEntry(UintIBSTCreatorIMovementParametersEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintIBSTCreatorIMovementParametersEntry* UintIBSTCreatorIMovementParametersEntryKernel::GetNewEntry(UintIBSTCreatorIMovementParametersEntry* entries)
{
    UintIBSTCreatorIMovementParametersEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}

// @f4 0x140f23f30  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_IMovementParameters {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_IMovementParameters()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_IMovementParameters

// @f4 0x140f23f40  bscore/bstsingleton.h:412
// src: PC_PDB_2019 0x140f23f40
// BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<IMovementParameters>,64,BSTSingletonImplicit> >::QInstance
// (Game/AI/Movement/ActorMover.cpp): waits on the init barrier, constructs the movement-parameters factory map once and
// returns it.

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);


// The scatter tables' shared end-of-chain sentinel ("deadbeef").
extern char BSTScatterTableKernel_deadbeef_IMovementParameters;

// src: PC_PDB_2019 (BSTFactoryManager: a BSTStaticHashMap<Key, const Creator*, N>, reduced)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    typedef FactoryMapEntry<Key, Creator> Entry;

    BSTFactoryManager() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((Entry*)&BSTScatterTableKernel_deadbeef_IMovementParameters), pEntries(0) {}
    ~BSTFactoryManager();

    uint64_t uiHashPad;                 // 00
    uint32_t uiPad08;                   // 08
    uint32_t uiCapacity;                // 0c
    uint32_t uiFree;                    // 10
    uint32_t uiGood;                    // 14
    Entry* pSentinel;                   // 18
    Entry staticEntries[N];             // 20
    Entry* pEntries;                    // 620 (N = 64)
};


typedef BSTFactoryManager<unsigned int, IBSTCreator<IMovementParameters>, 64, BSTSingletonImplicit> MovementParametersFactory;

extern unsigned int BSTSingletonImplicit_initBarrier_IMovementParameters;
extern uint32_t BSTSingletonImplicit_local_static_guard_IMovementParameters;
extern MovementParametersFactory BSTSingletonImplicit_instance_IMovementParameters;
void atexit_BSTSingletonImplicit_instance_IMovementParameters();

template <>
MovementParametersFactory& BSTSingletonImplicit<MovementParametersFactory>::QInstance()
{
    struct SpinCounter { unsigned int uiCount; };
    unsigned int uiBarrier = BSTSingletonImplicit_initBarrier_IMovementParameters;
    if (uiBarrier != 2)
    {
        uiBarrier = (unsigned int)_InterlockedCompareExchange((long*)&BSTSingletonImplicit_initBarrier_IMovementParameters, 1, 0);
        if (uiBarrier == 1)
        {
            SpinCounter spin = { 0 };
            do
            {
                if (spin.uiCount < 10000)
                {
                    ++spin.uiCount;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
                uiBarrier = BSTSingletonImplicit_initBarrier_IMovementParameters;
            } while (uiBarrier == 1);
        }
    }

    if (!(BSTSingletonImplicit_local_static_guard_IMovementParameters & 1))
    {
        BSTSingletonImplicit_local_static_guard_IMovementParameters |= 1;
        new (&BSTSingletonImplicit_instance_IMovementParameters) MovementParametersFactory;
        atexit(atexit_BSTSingletonImplicit_instance_IMovementParameters);
    }

    if (uiBarrier == 0)
    {
        _mm_mfence();
        BSTSingletonImplicit_initBarrier_IMovementParameters = 2;
    }
    return BSTSingletonImplicit_instance_IMovementParameters;
}

// @f4 0x140f24070  bssystem/bstfactory.h:100
namespace ns_BSTFactoryManager_RegisterFactory_IMovementParameters {
struct Arg;

// An object with a member at +0x08.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[8];
    Member member;

    bool BSTFactoryManager_RegisterFactory_IMovementParameters(Arg* first, Arg* second);
};

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_ActorMover_2(Member* member, Arg* first, Arg** second);

// Hands both arguments to the member; always succeeds.
bool Holder::BSTFactoryManager_RegisterFactory_IMovementParameters(Arg* arName, Arg* apFactory)
{
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_ActorMover_2(&member, arName, &apFactory);
    return true;
}
}   // namespace ns_BSTFactoryManager_RegisterFactory_IMovementParameters

// @f4 0x140f24090  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_IMovementParameters {
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);
extern void BSTScatterTableKernel_SetAt_ActorMover_2(void* table, void* entries, uint32_t hash, void* entry);

void BSTScatterTableBase_Rehash_IMovementParameters(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t oldCap = *reinterpret_cast<uint32_t*>(base + 0x4);
    uint8_t* oldEntries = *reinterpret_cast<uint8_t**>(base + 0x618);
    uint32_t newCap = (oldCap != 0) ? (oldCap * 2) : 0x40;
    uint8_t* newEntries = base + 0x18;
    *reinterpret_cast<uint32_t*>(base + 0x4) = newCap;
    *reinterpret_cast<uint32_t*>(base + 0x8) = newCap;
    *reinterpret_cast<uint8_t**>(base + 0x618) = newEntries;
    *reinterpret_cast<uint32_t*>(base + 0xc) = newCap;
    if (newEntries != nullptr && newCap != 0) {
        uint8_t* p = newEntries + 0x10;
        uint32_t n = newCap;
        do {
            *reinterpret_cast<void**>(p) = nullptr;
            p += 0x18;
            --n;
        } while (n != 0);
    }
    if (oldEntries != nullptr && oldCap != 0) {
        uint32_t n = oldCap;
        do {
            --n;
            if (*reinterpret_cast<void**>(oldEntries + 0x10) != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, *reinterpret_cast<uint32_t*>(oldEntries), 0);
                BSTScatterTableKernel_SetAt_ActorMover_2(self, *reinterpret_cast<void**>(base + 0x618), hash, oldEntries);
            }
            oldEntries += 0x18;
        } while (n != 0);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_IMovementParameters

// @f4 0x140f24170  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_ActorMover_2 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_IMovementParameters(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_ActorMover_2(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_IMovementParameters(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_ActorMover_2

// @f4 0x140f242c0  bscore/BSTScatterTable.h:1077
void BSCRC32_GenerateCRC_2(uint32_t* a_hash, uint32_t a_value, uint32_t a_seed);
bool BSTScatterTableKernel_SetAt_ActorMover(char* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, void* a_value, bool* a_inserted);
void BSTScatterTableBase_Rehash_IMovementParameters(char* a_map);

// Inserts a key/value pair into the hash map, growing the table until the
// insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_ActorMover_2(char* a_map, const uint32_t* a_key, void* a_value)
{
	uint32_t hashOut;
	BSCRC32_GenerateCRC_2(&hashOut, *a_key, 0);
	const uint32_t hash = hashOut;
	bool inserted;
	while (!BSTScatterTableKernel_SetAt_ActorMover(a_map, *reinterpret_cast<void**>(a_map + 0x618), hash, a_key, a_value, &inserted)) {
		BSTScatterTableBase_Rehash_IMovementParameters(a_map);
	}
}

// @f4 0x142aadff0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActorMover {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActorMover();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActorMover() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActorMover);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActorMover

// @f4 0x142aae020  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_ActorMover()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142aae030  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActorMover {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActorMover();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActorMover()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActorMover);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActorMover

// @f4 0x142aae040  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActorMover {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActorMover();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActorMover()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActorMover);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActorMover

// @f4 0x142aae050  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ActorMover {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ActorMover();

void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ActorMover()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ActorMover);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ActorMover

// @f4 0x142aae060  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ActorMover {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ActorMover();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ActorMover()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ActorMover);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ActorMover

// @f4 0x142aae070  bscore/bscoremath.h:47
namespace ns_init_DEG_15_ActorMover {
extern float DEG_1_ActorMover;
extern float real_41700000;
extern float DEG_15_ActorMover;

void init_DEG_15_ActorMover()
{
	DEG_15_ActorMover = real_41700000 * DEG_1_ActorMover;
}
}   // namespace ns_init_DEG_15_ActorMover

// @f4 0x142aae090  bscore/bscoremath.h:44
extern float DEG_TO_RAD_ActorMover;
extern float DEG_1_ActorMover;

void init_DEG_1_ActorMover()
{
    DEG_1_ActorMover = DEG_TO_RAD_ActorMover;
}

// @f4 0x142aae0b0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_ActorMover[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_ActorMover()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_ActorMover, 0);
}

// @f4 0x142aae0c0  game/ai/movement/ActorMover.cpp:72
namespace ns_init_autoRegisterMovementParameters {
extern int MovementParameters_GetClassType_icrc;
extern unsigned char autoRegisterMovementParameters[];
void AutoRegisterSmartPtrDerivedPathingType_ctor_MovementParameters(void*, int);
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);
void atexit_atonexit(void (*)());
void atexit_autoRegisterMovementParameters();

void init_autoRegisterMovementParameters()
{
    if (MovementParameters_GetClassType_icrc == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&MovementParameters_GetClassType_icrc, "MovementParameters", BSCRC32::FORCE_CASE_NONE, 0);
    }
    AutoRegisterSmartPtrDerivedPathingType_ctor_MovementParameters(autoRegisterMovementParameters, MovementParameters_GetClassType_icrc);
    atexit_atonexit(atexit_autoRegisterMovementParameters);
}
}   // namespace ns_init_autoRegisterMovementParameters

// @f4 0x142aae110  game/ai/movement/ActorMover.cpp:73
namespace ns_init_autoRegisterMovementParametersFixed {
extern int MovementParametersFixed_GetClassType_icrc;
extern unsigned char autoRegisterMovementParametersFixed[];
void AutoRegisterSmartPtrDerivedPathingType_ctor_MovementParametersFixed(void*, int);
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);
void atexit_atonexit(void (*)());
void atexit_autoRegisterMovementParametersFixed();

void init_autoRegisterMovementParametersFixed()
{
    if (MovementParametersFixed_GetClassType_icrc == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&MovementParametersFixed_GetClassType_icrc, "MovementParametersFixed", BSCRC32::FORCE_CASE_NONE, 0);
    }
    AutoRegisterSmartPtrDerivedPathingType_ctor_MovementParametersFixed(autoRegisterMovementParametersFixed, MovementParametersFixed_GetClassType_icrc);
    atexit_atonexit(atexit_autoRegisterMovementParametersFixed);
}
}   // namespace ns_init_autoRegisterMovementParametersFixed

// @f4 0x142aae160  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_ActorMover {
extern float fHk2BSScaleSC_ActorMover;
extern float fBS2HkScaleSC_ActorMover;

float init_bhkConvert_fBS2HkScaleSC_ActorMover()
{
    fBS2HkScaleSC_ActorMover = 1.0f / fHk2BSScaleSC_ActorMover;
    return 1.0f / fHk2BSScaleSC_ActorMover;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_ActorMover

// @f4 0x142aae260  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_ActorMover {
extern float DEG_15_ActorMover;
extern float fMaxAngleToConsiderForwardC_ActorMover;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_ActorMover()
{
    fMaxAngleToConsiderForwardC_ActorMover = DEG_15_ActorMover;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_ActorMover

// @f4 0x142aae280  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_ActorMover {
extern float DEG_15_ActorMover;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_ActorMover;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_ActorMover()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_ActorMover = DEG_15_ActorMover;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_ActorMover

// @f4 0x142aae380  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_ActorMover {
extern float DEG_1_ActorMover;
extern float fSmallAngleS_ActorMover;

void init_Movement_Constants_fSmallAngleS_ActorMover()
{
    fSmallAngleS_ActorMover = DEG_1_ActorMover;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_ActorMover

// @f4 0x142aae3a0  bspathfinding/MovementDefines.h:208
extern float DEG_1_ActorMover;
extern float fSmallAngleSpeedS_ActorMover;

void init_Movement_Constants_fSmallAngleSpeedS_ActorMover()
{
    fSmallAngleSpeedS_ActorMover = DEG_1_ActorMover;
}

// @f4 0x142aae3c0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_ActorMover {
extern float fBS2HkScaleSC_ActorMover;
extern float vBS2HkScaleSC_ActorMover;
extern float vBS2HkScaleSC_m128_f32_1_ActorMover;
extern float vBS2HkScaleSC_m128_f32_2_ActorMover;

void init_bhkConvert_vBS2HkScaleSC_ActorMover()
{
	vBS2HkScaleSC_ActorMover = fBS2HkScaleSC_ActorMover;
	vBS2HkScaleSC_m128_f32_1_ActorMover = fBS2HkScaleSC_ActorMover;
	vBS2HkScaleSC_m128_f32_2_ActorMover = fBS2HkScaleSC_ActorMover;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_ActorMover

// @f4 0x142aae3f0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_ActorMover {
extern float fHk2BSScaleSC_ActorMover;
extern float vHk2BSScaleSC_ActorMover;
extern float vHk2BSScaleSC_m128_f32_1_ActorMover;
extern float vHk2BSScaleSC_m128_f32_2_ActorMover;

void init_bhkConvert_vHk2BSScaleSC_ActorMover()
{
	vHk2BSScaleSC_ActorMover = fHk2BSScaleSC_ActorMover;
	vHk2BSScaleSC_m128_f32_1_ActorMover = fHk2BSScaleSC_ActorMover;
	vHk2BSScaleSC_m128_f32_2_ActorMover = fHk2BSScaleSC_ActorMover;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_ActorMover

// @f4 0x142be4d60
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActorMover {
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActorMover

// @f4 0x142be4dc0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActorMover {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActorMover()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActorMover

// @f4 0x142be4dd0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActorMover {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActorMover()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActorMover

// @f4 0x142be4de0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ActorMover {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ActorMover()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ActorMover

// @f4 0x142be4df0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ActorMover {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ActorMover()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ActorMover

// @f4 0x142be4e00
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IMovementParameters_vftable;
extern void* autoRegisterMovementParameters;

void atexit_autoRegisterMovementParameters()
{
    autoRegisterMovementParameters = &IBSTCreator_IMovementParameters_vftable;
}

// @f4 0x142be4e10
namespace ns_atexit_autoRegisterMovementParametersFixed {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IMovementParameters_vftable;
extern void* autoRegisterMovementParametersFixed;

void atexit_autoRegisterMovementParametersFixed()
{
    autoRegisterMovementParametersFixed = &IBSTCreator_IMovementParameters_vftable;
}
}   // namespace ns_atexit_autoRegisterMovementParametersFixed

// @f4 0x142be4f20
namespace ns_atexit_BSTSingletonImplicit_instance_IMovementParameters {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char instance_at_8_ActorMover;
void BSTScatterTableBase_dtor_IMovementParameters(void *object);

void atexit_BSTSingletonImplicit_instance_IMovementParameters() { BSTScatterTableBase_dtor_IMovementParameters(&instance_at_8_ActorMover); }
}   // namespace ns_atexit_BSTSingletonImplicit_instance_IMovementParameters
