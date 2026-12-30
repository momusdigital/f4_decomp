// Functions of game/magic/JetpackEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSoundHandle.h"
#include "MemoryManager.h"
#include <stdint.h>
#include "NiPoint3.h"
#include <intrin.h>
#include "BSTArray.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "TESObjectREFR.h"
#include "types/BGSAction.h"
#include "MagicTarget.h"
#include "types/JetpackEffect.h"
#include "types/MenuModeChangeEvent.h"
#include "enums/BSEventNotifyControl.h"
#include "enums/EffectArchetypes.h"

// @f4 0x140c60640  bsmain/BSQueuedResourceCollection.h:216
namespace ns_JetpackEffect_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool JetpackEffect_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_JetpackEffect_lambda_3917b636_operator_call

// @f4 0x140c60690  bsmain/BSQueuedResourceCollection.h:251
namespace ns_JetpackEffect_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool JetpackEffect_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_JetpackEffect_lambda_4b841932_operator_call

// @f4 0x140c606e0  game/magic/JetpackEffect.cpp:69
namespace ns_JetpackEffect_ctor {
struct JetpackEffect;


struct JetpackEffect
{
    void* m0; // +0x0
    uint8_t pad8[0xa0];
    void* __restrict ma8; // +0xa8
    unsigned int uiCurrInputTimeCount; // +0xb0
    uint8_t padb4[4u];
    void* __restrict mb8; // +0xb8
    uint8_t InputEventHandlingEnabled; // +0xc0
    uint8_t padc1[0x7u];
    void* mc8; // +0xc8
    uint32_t fVelocityModAccumulated; // +0xd0
    uint32_t fJetpackActiveTime; // +0xd4
    uint8_t bJetpackThrustActive; // +0xd8
    uint8_t padd9[0x3u];
    BSSoundHandle JetpackThrustSound; // +0xdc
};

extern uint8_t JetpackEffect_vftable_ValueModifierEffect[];
extern char JetpackEffect_vftable_BSInputEventReceiver[];
extern unsigned char JetpackEffect_vftable_BSInputEventUser[];
extern uint32_t JetpackEffect_vftable_BSTEventSink[];
extern BSSoundHandle BSSoundHandle_NullHandle;
void ValueModifierEffect_ctor(void*) throw();
void* JetpackEffect_ctor(JetpackEffect* apArg1)
{
    ValueModifierEffect_ctor(apArg1);
    apArg1->uiCurrInputTimeCount = 0xffffffff;
    (&apArg1->m0)[0] = JetpackEffect_vftable_ValueModifierEffect;
    (&apArg1->InputEventHandlingEnabled)[0] = 1;
    (&apArg1->ma8)[0] = JetpackEffect_vftable_BSInputEventReceiver;
    (&apArg1->mb8)[0] = JetpackEffect_vftable_BSInputEventUser;
    apArg1->mc8 = JetpackEffect_vftable_BSTEventSink;
    apArg1->fVelocityModAccumulated = 0;
    apArg1->fJetpackActiveTime = 0;
    apArg1->bJetpackThrustActive = 0;
    apArg1->JetpackThrustSound = BSSoundHandle_NullHandle;
    return apArg1;
}
}   // namespace ns_JetpackEffect_ctor

// @f4 0x140c60760  game/magic/JetpackEffect.cpp:127
namespace ns_JetpackEffect_Instantiate {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state) throw();
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned) throw();

// The thread's current allocation context id.  src: reasoned name
extern __declspec(thread) uint32_t etMemContextS;

// Switches the thread's allocation context for a scope.  src: reasoned name
struct AllocationContextScope {
    uint32_t saved;

    AllocationContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~AllocationContextScope() { etMemContextS = saved; }
};

// src: reasoned name
struct Owner;
// src: reasoned name
struct Source;
// src: reasoned name
struct Settings;
// The created object (0xe8 bytes).  src: reasoned name
struct Created;

Created* JetpackEffect_ctor(void* memory, Owner* owner, Source* source, Settings* settings) throw();

// Creates the object in allocation context 0x5c.
Created* JetpackEffect_Instantiate(Owner* apCaster, Source* apSpell, Settings* apEffect)
{
    AllocationContextScope scope(0x5c);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xe8, 0, false);
    return memory ? JetpackEffect_ctor(memory, apCaster, apSpell, apEffect) : 0;
}
}   // namespace ns_JetpackEffect_Instantiate

// @f4 0x140c60820  game/magic/JetpackEffect.cpp:137
namespace ns_JetpackEffect_FinishLoadGame {
extern "C" void ActiveEffect_FinishLoadGame(void* self);
extern "C" void* MagicTarget_GetTargetAsActor(void* self);
extern "C" void BSTEventSource_MenuModeChangeEvent_RegisterSink(void* self, void* ptr);
extern "C" void* TESObjectREFR_pPlayerRefr;
extern "C" void* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;

struct JetpackEffect {
    uint8_t unk00[0x58];
    MagicTarget* pTarget;
    uint8_t unk60[0x68];
    uint8_t unkC8;
};

extern "C" void JetpackEffect_FinishLoadGame(JetpackEffect* self)
{
    ActiveEffect_FinishLoadGame(self);
    void* p = self->pTarget;
    if (p != nullptr) {
        void* r = MagicTarget_GetTargetAsActor(p);
        if (r != nullptr && r == TESObjectREFR_pPlayerRefr) {
            BSTEventSource_MenuModeChangeEvent_RegisterSink(static_cast<uint8_t*>(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer) + 0x70, &self->unkC8);
        }
    }
}
}   // namespace ns_JetpackEffect_FinishLoadGame

// @f4 0x140c60880  game/magic/JetpackEffect.cpp:149
void ActiveEffect_Revert(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void JetpackEffect_Revert(char* self)
{
    ActiveEffect_Revert(self);
    char* value2 = *reinterpret_cast<char**>(self);
    (*reinterpret_cast<void (***)(char*)>(self))[23](self);
}

// @f4 0x140c608b0  game/magic/JetpackEffect.cpp:161
namespace ns_JetpackEffect_ProcessEvent {
uint64_t JetpackEffect_JetpackStop(uint64_t);

uint32_t JetpackEffect_ProcessEvent(uint64_t self, const MenuModeChangeEvent* arEvt)
{
    const uint8_t value1 = arEvt->bEnteringMenuMode;
    if (value1 == 0) {
        return Continue;
    }
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(self + 0x10);
    if (value2 == 0) {
        return Continue;
    }
    JetpackEffect_JetpackStop((self + 0xffffffffffffff38ULL));
    return Continue;
}
}   // namespace ns_JetpackEffect_ProcessEvent

// @f4 0x140c60d10  game/magic/JetpackEffect.cpp:257
namespace ns_JetpackEffect_JetpackStop {
class BSFixedString {
public:
    const char* data;
    BSFixedString() throw();
    ~BSFixedString() throw();
};

class ActionInput {
public:
    enum ACTIONPRIORITY { Normal = 2 };
    struct Data {
        union {
            float f;
            unsigned u;
        };
        Data(float value) : f(value) {}
    };

protected:
    ActionInput(ACTIONPRIORITY, TESObjectREFR*, BGSAction*, TESObjectREFR*, Data) throw();

public:
    virtual ~ActionInput() throw();
    virtual void* GetSourceContext() const;
    virtual void* GetTargetContext() const;
    virtual void* GetSourceObject() const;
    TESObjectREFR* spRef;
    TESObjectREFR* spTargetRef;
    BGSAction* pAction;
    unsigned ePriority;
    Data ActionData;
};
class TESIdleForm;
class ActionOutput {
public:
    BSFixedString AnimEvent, TargetAnimEvent;
    unsigned iResult;
    TESIdleForm* pSequence;
    const TESIdleForm* pAnimObjIdle;
    unsigned uiSequenceIndex;
    ActionOutput() throw() : iResult(0), pSequence(0), pAnimObjIdle(0), uiSequenceIndex(0) {}
};
class BGSActionData : public ActionInput, public ActionOutput {
public:
    virtual ~BGSActionData() throw() {}
    virtual BGSActionData* CreateCopy() const;
    virtual bool DoIt() throw();
    unsigned uiFlags;
    BGSActionData(ACTIONPRIORITY priority, TESObjectREFR* source, BGSAction* action, TESObjectREFR* target, Data data) throw()
        : ActionInput(priority, source, action, target, data), uiFlags(0) {}
};
class TESActionData : public BGSActionData {
public:
    virtual void* GetSourceContext() const;
    virtual void* GetTargetContext() const;
    virtual void* GetSourceObject() const;
    virtual BGSActionData* CreateCopy() const;
    virtual bool DoIt() throw();
    TESActionData(ACTIONPRIORITY priority, TESObjectREFR* source, BGSAction* action, TESObjectREFR* target, Data data) throw()
        : BGSActionData(priority, source, action, target, data) {}
};

class bhkCharacterController;
class Actor : public TESObjectREFR {
public:
    bhkCharacterController* GetCharController() const throw();
};

class hknpCharacterState {
public:
    enum hknpCharacterStateType { kStateOnGround, kStateJetpack = 6 };
};
class hknpCharacterContext {
public:
    hknpCharacterState::hknpCharacterStateType getState() const throw();
    char data[0x60];
};
class bhkCharacterController {
public:
    void GetPosition(NiPoint3& arPos) const throw();
    char pad000[0x2a0];
    hknpCharacterContext Context;
    unsigned iFlags;
    hknpCharacterState::hknpCharacterStateType eWantState;
    float fVelocityTime, fRotMod, fRotModTime, fCalculatePitchTimer, fAcrobatics, fCenter, fWaterHeight, fJumpHeight;
    float fFallStartHeight;
    float fFallTime;
};

namespace JetpackUtils {
BGSAction* GetActionPostJetpack() throw();
}

extern bool BSSoundHandle_Stop(BSSoundHandle* self) throw();  // BSSoundHandle::Stop (not in the symbol map)
extern BSSoundHandle BSSoundHandle_NullHandle;

class ValueModifierEffect {
public:
    char pad000[0xa8];

protected:
    Actor* GetTarget() throw();
};
class BSInputEventSingleUser {
public:
    char pad[0x20];
};
class MenuModeChangeEvent;
template <class T>
class BSTEventSink {
public:
    void* vtbl;
};

class JetpackEffect : public ValueModifierEffect, public BSInputEventSingleUser, public BSTEventSink<MenuModeChangeEvent> {
public:
    float fVelocityModAccumulated;
    float fJetpackActiveTime;
    bool bJetpackThrustActive;
    BSSoundHandle JetpackThrustSound;

    void JetpackStop();
};

// src: PC_PDB_2019 0x140c60d10
void JetpackEffect::JetpackStop()
{
    Actor* pTarget = GetTarget();
    if (pTarget) {
        bhkCharacterController* pController = pTarget->GetCharController();
        if (pController) {
            if (pController->Context.getState() == hknpCharacterState::kStateJetpack) {
                NiPoint3 vpos;
                pController->GetPosition(vpos);
                pController->eWantState = hknpCharacterState::hknpCharacterStateType(2);
                pController->fFallStartHeight = vpos.z;
                BGSAction* pAction = JetpackUtils::GetActionPostJetpack();
                TESActionData actionData(ActionInput::Normal, pTarget, pAction, 0, ActionInput::Data(0));
                actionData.DoIt();
                pController->fFallTime = -(fVelocityModAccumulated * 0.00145574531f);
            }
            BSSoundHandle_Stop(&JetpackThrustSound);
            JetpackThrustSound = BSSoundHandle_NullHandle;
            bJetpackThrustActive = false;
            pController->iFlags &= ~0x8000u;
        }
    }
}
}   // namespace ns_JetpackEffect_JetpackStop

// @f4 0x140c60f80  game/magic/JetpackEffect.cpp:75
namespace ns_JetpackEffect_Start {
extern "C" void ValueModifierEffect_Start(void* self);
extern "C" void* MagicTarget_GetTargetAsActor(void* self);
extern "C" void BSTEventSource_MenuModeChangeEvent_RegisterSink(void* self, void* ptr);
extern "C" void BSInputEventQueue_RestartTimeCount(void* self, void* ptr);
extern "C" void* TESObjectREFR_pPlayerRefr;
extern "C" void* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSInputEventQueue;

struct JetpackEffect {
    uint8_t unk00[0x58];
    MagicTarget* pTarget;
    uint8_t unk60[0x48];
    uint8_t unkA8[0x20];
    uint8_t unkC8[0x8];
};

extern "C" void JetpackEffect_Start(JetpackEffect* self)
{
    ValueModifierEffect_Start(self);
    void* p = self->pTarget;
    if (p != nullptr) {
        void* r = MagicTarget_GetTargetAsActor(p);
        if (r != nullptr && r == TESObjectREFR_pPlayerRefr) {
            BSTEventSource_MenuModeChangeEvent_RegisterSink(static_cast<uint8_t*>(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer) + 0x70, self->unkC8);
        }
    }
    BSInputEventQueue_RestartTimeCount(BSTSingletonSDMBase_pinstanceS_BSInputEventQueue, self->unkA8);
}
}   // namespace ns_JetpackEffect_Start

// @f4 0x140c60fe0  game/magic/JetpackEffect.cpp:115
namespace ns_JetpackEffect_Finish {
class JetpackActor;
extern JetpackActor* TESObjectREFR_pPlayerRefr;   // the player actor
extern uint8_t* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;        // the object whose +0x70 member is updated

// src: RTTI (.?AVJetpackEffect@@, an ActiveEffect); fields from this function
struct JetpackEffect {
    uint8_t unk00[0x58];
    MagicTarget* pTarget;     // 58
    uint8_t unk60[0x68];
    uint8_t unkC8[0x10];     // C8
    bool bJetpackThrustActive;              // D8
};

void ValueModifierEffect_Finish(JetpackEffect* effect);                  // the base effect's step
JetpackActor* MagicTarget_GetTargetAsActor(MagicTarget* target);              // the target's actor
void JetpackEffect_JetpackStop(JetpackEffect* effect);                  // the step when +0xD8 is set
void BSTEventSource_MenuModeChangeEvent_UnregisterSink(void* member, void* value);                  // updates the member with the effect's value

// src: RTTI (slot 23 of JetpackEffect's vtable); the function's name is not known. Runs the base step; for a target
// actor, runs JetpackEffect_JetpackStop when +0xD8 is set and, for the player, updates BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer's +0x70 member with +0xC8.
void JetpackEffect_Finish(JetpackEffect* effect)
{
    ValueModifierEffect_Finish(effect);
    if (effect->pTarget) {
        JetpackActor* actor = MagicTarget_GetTargetAsActor(effect->pTarget);
        if (actor) {
            if (effect->bJetpackThrustActive) {
                JetpackEffect_JetpackStop(effect);
            }
            if (actor == TESObjectREFR_pPlayerRefr) {
                BSTEventSource_MenuModeChangeEvent_UnregisterSink(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer + 0x70, effect->unkC8);
            }
        }
    }
}
}   // namespace ns_JetpackEffect_Finish

// @f4 0x140c61050  game/magic/JetpackEffect.cpp:395
namespace ns_JetpackEffect_RegisterHandlers {
extern "C" void* MagicTarget_GetTargetAsActor(void* self);
extern "C" void BSTEventSource_MenuModeChangeEvent_RegisterSink(void* self, void* arg);
extern "C" void* TESObjectREFR_pPlayerRefr;
extern "C" void* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;

extern "C" void JetpackEffect_RegisterHandlers(JetpackEffect* self)
{
    void* p = self->pTarget;
    if (p != nullptr) {
        void* r = MagicTarget_GetTargetAsActor(p);
        if (r != nullptr && r == TESObjectREFR_pPlayerRefr) {
            void* base = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
            BSTEventSource_MenuModeChangeEvent_RegisterSink(reinterpret_cast<uint8_t*>(base) + 0x70, reinterpret_cast<uint8_t*>(self) + 0xC8);
        }
    }
}
}   // namespace ns_JetpackEffect_RegisterHandlers

// @f4 0x140c610a0  game/magic/JetpackEffect.cpp:408
namespace ns_JetpackEffect_UnregisterHandlers {
struct JetpackEffect;
struct Type;

struct Memberc8_Object
{
	char data[0x10];
};

struct JetpackEffect
{
	char pad00[0x58];
	unsigned __int64 pTarget;
	char pad60[0x68];
	Memberc8_Object kc8;
	unsigned char bJetpackThrustActive;
    void UnregisterHandlers();
};

struct Member70_Type
{
	char data[0x8];
};

struct Type
{
	char pad00[0x70];
	Member70_Type k70;
};

extern unsigned __int64 TESObjectREFR_pPlayerRefr;
extern Type* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
unsigned __int64 MagicTarget_GetTargetAsActor(unsigned __int64);
void JetpackEffect_JetpackStop(JetpackEffect*);
void BSTEventSource_MenuModeChangeEvent_UnregisterSink(void*, void*);

void JetpackEffect::UnregisterHandlers()
{
	unsigned __int64 u582 = pTarget;
	if (u582)
	{
	unsigned __int64 targetAsActor = MagicTarget_GetTargetAsActor(u582);
	if (targetAsActor)
	{
	if (bJetpackThrustActive)
	{
	JetpackEffect_JetpackStop(this);
	}
	if (targetAsActor == TESObjectREFR_pPlayerRefr)
	{
	BSTEventSource_MenuModeChangeEvent_UnregisterSink(&BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->k70, &kc8);
	}
	}
	}
}
}   // namespace ns_JetpackEffect_UnregisterHandlers

// @f4 0x140c61480  bsmain/BSQueuedResourceCollection.h:216
namespace ns_JetpackEffect_lambda_b6dc79e6_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool JetpackEffect_lambda_b6dc79e6_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_JetpackEffect_lambda_b6dc79e6_operator_call

// @f4 0x140c61500  bsmain/BSQueuedResourceCollection.h:216
namespace ns_JetpackEffect_lambda_9dab4513_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool JetpackEffect_lambda_9dab4513_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_JetpackEffect_lambda_9dab4513_operator_call

// @f4 0x140c61590  bsmain/BSQueuedResourceCollection.h:251
namespace ns_JetpackEffect_lambda_c9e70329_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool JetpackEffect_lambda_c9e70329_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_JetpackEffect_lambda_c9e70329_operator_call

// @f4 0x140c615b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_JetpackEffect_lambda_c9e70329_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool JetpackEffect_lambda_c9e70329_helper_func_cdecl(EventSink* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_JetpackEffect_lambda_c9e70329_helper_func_cdecl

// @f4 0x140c61600  bsmain/BSQueuedResourceCollection.h:251
namespace ns_JetpackEffect_lambda_9e9998f3_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool JetpackEffect_lambda_9e9998f3_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_JetpackEffect_lambda_9e9998f3_operator_call

// @f4 0x140c61650  bsmain/BSQueuedResourceCollection.h:251
namespace ns_JetpackEffect_lambda_9e9998f3_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool JetpackEffect_lambda_9e9998f3_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_JetpackEffect_lambda_9e9998f3_helper_func_cdecl

// @f4 0x140c61710
namespace ns_JetpackEffect_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct JetpackEffect
{
	char pad00[0xb8];
	void** pVtableb8;
	char padc0[0x8];
	void** pVtablec8;
};
extern void* BSTEventSink_MenuModeChangeEvent_vftable[];
extern void* BSInputEventUser_vftable[];
void ActiveEffect_dtor(JetpackEffect* apThis);

JetpackEffect* JetpackEffect_scalar_deleting_dtor(JetpackEffect* apThis, unsigned int auiFlags)
{
	apThis->pVtablec8 = BSTEventSink_MenuModeChangeEvent_vftable;
	apThis->pVtableb8 = BSInputEventUser_vftable;
	ActiveEffect_dtor(apThis);
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_JetpackEffect_scalar_deleting_dtor

// @f4 0x142a96510  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_JetpackEffect {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_JetpackEffect();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_JetpackEffect() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_JetpackEffect);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_JetpackEffect

// @f4 0x142a96540  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_JetpackEffect()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a96550  bsresource/BSResourceEntryDB.h:534
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}

// @f4 0x142a965a0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_JetpackEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_JetpackEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_JetpackEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_JetpackEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_JetpackEffect

// @f4 0x142a965b0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_JetpackEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_JetpackEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_JetpackEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_JetpackEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_JetpackEffect

// @f4 0x142a965c0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_JetpackEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_JetpackEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_JetpackEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_JetpackEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_JetpackEffect

// @f4 0x142a965d0  bscore/bscoremath.h:47
extern float DEG_1_JetpackEffect;
extern float real_41700000;
extern float DEG_15_JetpackEffect;

void init_DEG_15_JetpackEffect()
{
	DEG_15_JetpackEffect = real_41700000 * DEG_1_JetpackEffect;
}

// @f4 0x142a965f0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_JetpackEffect {
extern float DEG_TO_RAD_JetpackEffect;
extern float DEG_1_JetpackEffect;

void init_DEG_1_JetpackEffect()
{
    DEG_1_JetpackEffect = DEG_TO_RAD_JetpackEffect;
}
}   // namespace ns_init_DEG_1_JetpackEffect

// @f4 0x142a96610  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_JetpackEffect[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_JetpackEffect()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_JetpackEffect, 0);
}

// @f4 0x142a96620  game/magic/JetpackEffect.cpp:57
namespace ns_init_JetpackRegistrar {
extern unsigned char JetpackRegistrar[];

void ActiveEffect_CheckTargetActorsOnly();
void JetpackEffect_Instantiate();
void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());

void init_JetpackRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(JetpackRegistrar, EffectArchetypes::JETPACK, JetpackEffect_Instantiate, 0, ActiveEffect_CheckTargetActorsOnly);
}
}   // namespace ns_init_JetpackRegistrar

// @f4 0x142a96650  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_JetpackEffect {
extern float fHk2BSScaleSC_JetpackEffect;
extern float fBS2HkScaleSC_JetpackEffect;

float init_bhkConvert_fBS2HkScaleSC_JetpackEffect()
{
    fBS2HkScaleSC_JetpackEffect = 1.0f / fHk2BSScaleSC_JetpackEffect;
    return 1.0f / fHk2BSScaleSC_JetpackEffect;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_JetpackEffect

// @f4 0x142a96670  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_JetpackEffect {
extern float DEG_15_JetpackEffect;
extern float fMaxAngleToConsiderForwardC_JetpackEffect;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_JetpackEffect()
{
    fMaxAngleToConsiderForwardC_JetpackEffect = DEG_15_JetpackEffect;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_JetpackEffect

// @f4 0x142a96690  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_JetpackEffect {
extern float DEG_1_JetpackEffect;
extern float fSmallAngleS_JetpackEffect;

void init_Movement_Constants_fSmallAngleS_JetpackEffect()
{
    fSmallAngleS_JetpackEffect = DEG_1_JetpackEffect;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_JetpackEffect

// @f4 0x142a966b0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_JetpackEffect {
extern float DEG_1_JetpackEffect;
extern float fSmallAngleSpeedS_JetpackEffect;

void init_Movement_Constants_fSmallAngleSpeedS_JetpackEffect()
{
    fSmallAngleSpeedS_JetpackEffect = DEG_1_JetpackEffect;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_JetpackEffect

// @f4 0x142a966d0  bshavok/bhkconvert.h:61
extern float fBS2HkScaleSC_JetpackEffect;
extern float vBS2HkScaleSC_JetpackEffect;
extern float vBS2HkScaleSC_m128_f32_1_JetpackEffect;
extern float vBS2HkScaleSC_m128_f32_2_JetpackEffect;

void init_bhkConvert_vBS2HkScaleSC_JetpackEffect()
{
	vBS2HkScaleSC_JetpackEffect = fBS2HkScaleSC_JetpackEffect;
	vBS2HkScaleSC_m128_f32_1_JetpackEffect = fBS2HkScaleSC_JetpackEffect;
	vBS2HkScaleSC_m128_f32_2_JetpackEffect = fBS2HkScaleSC_JetpackEffect;
}

// @f4 0x142a96700  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_JetpackEffect {
extern float fHk2BSScaleSC_JetpackEffect;
extern float vHk2BSScaleSC_JetpackEffect;
extern float vHk2BSScaleSC_m128_f32_1_JetpackEffect;
extern float vHk2BSScaleSC_m128_f32_2_JetpackEffect;

void init_bhkConvert_vHk2BSScaleSC_JetpackEffect()
{
	vHk2BSScaleSC_JetpackEffect = fHk2BSScaleSC_JetpackEffect;
	vHk2BSScaleSC_m128_f32_1_JetpackEffect = fHk2BSScaleSC_JetpackEffect;
	vHk2BSScaleSC_m128_f32_2_JetpackEffect = fHk2BSScaleSC_JetpackEffect;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_JetpackEffect

// @f4 0x142bd52c0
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

// @f4 0x142bd5320
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_JetpackEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_JetpackEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_JetpackEffect

// @f4 0x142bd5330
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_JetpackEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_JetpackEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_JetpackEffect

// @f4 0x142bd5340
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_JetpackEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_JetpackEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_JetpackEffect
