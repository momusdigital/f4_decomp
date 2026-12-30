// Functions of game/magic/SlowTimeEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "Setting.h"
#include <atomic>
#include "shared/EntryManager.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "BSTEventSink.h"
#include "BSSoundHandle.h"
#include "types/ActiveEffect.h"
#include "types/MenuOpenCloseEvent.h"
#include "MagicTarget.h"
#include "enums/BSEventNotifyControl.h"
#include "enums/EffectArchetypes.h"

// @f4 0x140c82f70  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* SlowTimeEffect_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x140c82f90  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool SlowTimeEffect_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::SlowTimeEffect_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}

// @f4 0x140c82fd0  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* SlowTimeEffect_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x140c82fe0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_SlowTimeEffect_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool SlowTimeEffect_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_SlowTimeEffect_lambda_3917b636_operator_call

// @f4 0x140c83030  bsmain/BSQueuedResourceCollection.h:251
namespace ns_SlowTimeEffect_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool SlowTimeEffect_lambda_4b841932_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_SlowTimeEffect_lambda_4b841932_operator_call

// @f4 0x140c83080  game/magic/SlowTimeEffect.cpp:79
namespace ns_SlowTimeEffect_ctor {
struct SlowTimeEffect;
struct Object2;
struct Object3;

struct SlowTimeEffect
{
    void* m0; // +0x0
    uint8_t pad8[0xa0];
    unsigned char ma8; // +0xa8
    uint8_t pada9[0x7];
    unsigned int ActiveSound_iSoundID; // +0xb0
    uint8_t ActiveSound_bAssumeSuccess;
    uint8_t ActiveSound_eState; // +0xb4
    uint8_t padb6[0x2];
    int CurrUpdateStatus; // +0xb8
    unsigned char ShouldBlockEffect; // +0xbc
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

extern Object3* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern unsigned char SlowTimeEffect_vftable_ScriptEffect[];
extern unsigned char SlowTimeEffect_vftable_BSTEventSink[];
void BSTEventSource_MenuOpenCloseEvent_RegisterSink(void*, Object2*);
void ScriptEffect_ctor(void*);

void* SlowTimeEffect_ctor(SlowTimeEffect* apArg1)
{
    ScriptEffect_ctor(apArg1);
    apArg1->m0 = SlowTimeEffect_vftable_ScriptEffect;
    Object2* sub = (Object2*)&apArg1->ma8;
    sub->m0 = SlowTimeEffect_vftable_BSTEventSink;
    apArg1->ActiveSound_iSoundID = 0xffffffff;
    apArg1->ActiveSound_bAssumeSuccess = 0x0; apArg1->ActiveSound_eState = 0x0;
    apArg1->CurrUpdateStatus = 0;
    apArg1->ShouldBlockEffect = 0;
    BSTEventSource_MenuOpenCloseEvent_RegisterSink(&BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->m18, sub);
    return apArg1;
}
}   // namespace ns_SlowTimeEffect_ctor

// @f4 0x140c830f0  game/magic/SlowTimeEffect.cpp:85
namespace ns_SlowTimeEffect_dtor {
extern "C" void* SlowTimeEffect_vftable_ScriptEffect;
extern "C" void* SlowTimeEffect_vftable_BSTEventSink;
extern "C" void* BSTEventSink_MenuOpenCloseEvent_vftable;
extern "C" void* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern "C" void* BSTSingletonSDMBase_pinstanceS_VATS;
extern "C" float real_3f800000;
extern "C" void BSTEventSource_MenuOpenCloseEvent_UnregisterSink(void* self, void* sink);
extern "C" void VATS_SetMagicTimeSlowdown(void* self, float a, float b);
extern "C" void ScriptEffect_dtor(void* self);

struct SlowTimeEffect {
    void* vtable;
    uint8_t unk08[0xa0];
    void* vtableA8;
};

extern "C" void SlowTimeEffect_dtor(SlowTimeEffect* self)
{
    self->vtable = &SlowTimeEffect_vftable_ScriptEffect;
    self->vtableA8 = &SlowTimeEffect_vftable_BSTEventSink;
    BSTEventSource_MenuOpenCloseEvent_UnregisterSink(static_cast<uint8_t*>(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer) + 0x18, &self->vtableA8);
    VATS_SetMagicTimeSlowdown(BSTSingletonSDMBase_pinstanceS_VATS, 0.0f, real_3f800000);
    self->vtableA8 = &BSTEventSink_MenuOpenCloseEvent_vftable;
    ScriptEffect_dtor(self);
}
}   // namespace ns_SlowTimeEffect_dtor

// @f4 0x140c83170  game/magic/SlowTimeEffect.cpp:169
// Base-class handler forwarded to when this override is inactive.
void ActiveEffect_EvaluateConditions(void* self);

// State used by this override: an activity byte and a cached value.
struct SlowTimeEffectData {
    unsigned char pad00[0x88];
    unsigned int value;
    unsigned char pad8C[0x30];
    unsigned char active;
};

void SlowTimeEffect_EvaluateConditions(SlowTimeEffectData* self) {
    if (self->active) {
        self->value = 0;
        return;
    }
    ActiveEffect_EvaluateConditions(self);
}

// @f4 0x140c83190  game/magic/SlowTimeEffect.cpp:144
extern float BSTimer_fGlobalTimeMultiplier;  // the global time multiplier the slowdown divides by

// src: RTTI (.?AVSlowTimeEffect@@, an ActiveEffect); fields from this function
struct SlowTimeEffectView {
    void* vtable;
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
    float elapsedSeconds;     // 78
    uint32_t unk7C;
    void* unk80;
    uint32_t unk88;           // 88
    uint8_t unk8C[0xb8 - 0x8c];
    volatile long pendingState;  // B8 1 or 2, taken (and reset to 0) by the update
};

bool ActiveEffect_IsExpired(SlowTimeEffectView* effect);                       // whether the effect's time is not scaled
void ActiveEffect_EvaluateActiveStatus(SlowTimeEffectView* effect, float value, bool flag);  // ActiveEffect slot taken when the state was 2
void ScriptEffect_Update(SlowTimeEffectView* effect, float elapsed);       // the base effect's update

// src: modding community (ActiveEffect::Update, slot 5, overridden by SlowTimeEffect) and RTTI. Counts the effect's
// elapsed time in real seconds while the world is slowed, handles a pending state change, then runs the base update.
void Update(SlowTimeEffectView* effect, float elapsed)
{
    if (!ActiveEffect_IsExpired(effect) && BSTimer_fGlobalTimeMultiplier > 0.0f) {
        effect->elapsedSeconds = effect->elapsedSeconds - elapsed + elapsed / BSTimer_fGlobalTimeMultiplier;
    }
    if (_InterlockedCompareExchange(&effect->pendingState, 0, 1) == 1) {
        effect->unk88 = 0;
    } else if (_InterlockedCompareExchange(&effect->pendingState, 0, 2) == 2) {
        ActiveEffect_EvaluateActiveStatus(effect, 0.0f, true);
    }
    ScriptEffect_Update(effect, elapsed);
}

// @f4 0x140c83340  game/magic/SlowTimeEffect.cpp:182
namespace ns_SlowTimeEffect_ProcessEvent {
struct MenuOpenCloseEvent
{
    void* MenuName; // 0x00
    bool  bOpening;   // 0x08
};

struct SlowTimeEffect;
void** InterfaceStrings_QVATSMenu(SlowTimeEffect* object, const MenuOpenCloseEvent* event);

struct SlowTimeEffect
{
    int SlowTimeEffect_ProcessEvent(const MenuOpenCloseEvent* event);

    uint8_t       unk00[0x10];
    volatile long state; // 0x10
    bool          flag;  // 0x14
};

int SlowTimeEffect::SlowTimeEffect_ProcessEvent(const MenuOpenCloseEvent* arEvent)
{
    if (arEvent->MenuName == *InterfaceStrings_QVATSMenu(this, arEvent))
    {
        bool f = arEvent->bOpening;
        flag = f;
        _InterlockedExchange(&state, f ? 1 : 2);
    }
    return Continue;
}
}   // namespace ns_SlowTimeEffect_ProcessEvent

// @f4 0x140c83390  game/magic/SlowTimeEffect.cpp:195
namespace ns_SlowTimeEffect_SaveGame {
class BGSSaveGameBuffer {
public:
    virtual ~BGSSaveGameBuffer();

    void SaveData(const long* source, unsigned int size, unsigned int elementCount = 1)
    {
        if (size != sizeof(*source)) {
            SaveDataEndian(source, size, sizeof(*source), elementCount);
            return;
        }
        const long value = *source;
        const uint32_t end = position + sizeof(value);
        if (end > capacity) {
            ExpandBuffer(end);
        }
        memcpy(buffer + position, &value, sizeof(value));
        position = end;
    }

    void SaveDataEndian(const void* source, unsigned int size, unsigned int elementSize,
                        unsigned int elementCount);

protected:
    void ExpandBuffer(unsigned int size);

private:
    unsigned char* buffer;
    uint32_t capacity;
    uint32_t position;
};

class BGSSaveFormBuffer : public BGSSaveGameBuffer {};


class ScriptEffect : public ActiveEffect {
public:
    virtual void SaveGame(BGSSaveFormBuffer* buffer) const;

private:
    uint8_t scriptData[0x10];
};




class SlowTimeEffect : public ScriptEffect, public BSTEventSink<MenuOpenCloseEvent> {
public:
    virtual void SaveGame(BGSSaveFormBuffer* buffer) const;

private:
    BSSoundHandle activeSound;
    long pendingMenuChange;
    bool vatsMenuOpen;
};

// src: PC_PDB_2019 0x140c83390
void SlowTimeEffect::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const
{
    ScriptEffect::SaveGame(apSaveGameBuffer);
    const long uistatus = pendingMenuChange;
    apSaveGameBuffer->SaveData(&uistatus, sizeof(uistatus));
}
}   // namespace ns_SlowTimeEffect_SaveGame

// @f4 0x140c833f0  game/magic/SlowTimeEffect.cpp:205
extern "C" void ScriptEffect_LoadGame(void* self);
extern "C" void BGSLoadGameBuffer_LoadDataEndian(void* self, void* out, uint32_t a, uint32_t b);

struct Cls {
    uint8_t unk00[0xb8];
    uint32_t field0b8;
};

extern "C" void SlowTimeEffect_LoadGame(Cls* self, void* obj)
{
    ScriptEffect_LoadGame(self);
    void** vtbl = *reinterpret_cast<void***>(obj);
    typedef uint8_t (*Fn)(void*);
    uint8_t result = reinterpret_cast<Fn>(vtbl[1])(obj);
    if (result >= 0xc) {
        uint32_t out = 0;
        BGSLoadGameBuffer_LoadDataEndian(obj, &out, 4, 4);
        self->field0b8 = out;
    }
}

// @f4 0x140c83450  game/magic/SlowTimeEffect.cpp:69
// Same code as 0x140043c10 (matched). Original name unknown.

extern void* sMagicSlowTimeNoRecast_uValue_str;

void* SlowTimeEffect_GetNoRecastString()
{
    return sMagicSlowTimeNoRecast_uValue_str;
}

// @f4 0x140c83460  game/magic/SlowTimeEffect.cpp:96
namespace ns_SlowTimeEffect_Start {
extern "C" float fVATSPlayerMagicTimeSlowdownMult_uValue_str;
extern "C" void* BSTSingletonSDMBase_pinstanceS_VATS;
extern "C" const char str_MAGShoutSlowTimeActiveLP[];

struct TBO_InstanceData
{
    virtual void unk00(int flags) = 0;
    long uiRefCount;
};

struct BGSObjectInstance
{
    uint64_t pObject;
    TBO_InstanceData* spInstanceData;
};

class MagicItem;
struct SlowTimeEffect
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t HitEffectController_pEffect;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t PersistentSound;
    uint64_t unk38;
    uint64_t spSourceNode;
    MagicItem* pSpell;
    uint64_t pEffect;
    MagicTarget* pTarget;
    uint64_t pSource;
    uint64_t pHitEffects;
    uint64_t pDisplacementSpell;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t pScript;
    uint64_t pEffectLocals;
    uint64_t unkA8;
    uint8_t effect[0x40];
};

void BGSObjectInstance_ctor_TESForm(BGSObjectInstance* data, void* source, int zero);
void* MagicTarget_GetTargetAsActor(void* target);
void BGSEntryPoint_HandleEntryPoint(int id, void* ptr, BGSObjectInstance* data, float* scale);
float ActiveEffect_GetMagnitude(SlowTimeEffect* state);
void VATS_SetMagicTimeSlowdown(void* global, float first, float second);
void* BSAudioManager_QInstance();
void BSAudioManager_GetSoundHandleByName(void* source, void* effect, const char* name, float value, uint32_t flags, void* unused);
void BSSoundHandle_Play(void* effect);
void ScriptEffect_Start(SlowTimeEffect* state);

void SlowTimeEffect_Start(SlowTimeEffect* state)
{
    float scale = fVATSPlayerMagicTimeSlowdownMult_uValue_str;
    BGSObjectInstance instance;

    BGSObjectInstance_ctor_TESForm(&instance, state->pSpell, 0);

    void* ptr = MagicTarget_GetTargetAsActor(state->pTarget);
    BGSEntryPoint_HandleEntryPoint(0x46, ptr, &instance, &scale);

    void* global = BSTSingletonSDMBase_pinstanceS_VATS;
    float adjustment = ActiveEffect_GetMagnitude(state);
    VATS_SetMagicTimeSlowdown(global, adjustment, scale);

    void* result = BSAudioManager_QInstance();
    BSAudioManager_GetSoundHandleByName(result, state->effect, str_MAGShoutSlowTimeActiveLP, 0.0f, 0x802, 0);

    BSSoundHandle_Play(state->effect);
    ScriptEffect_Start(state);

    TBO_InstanceData* handle = instance.spInstanceData;
    if (handle && _InterlockedDecrement(&handle->uiRefCount) == 0)
        handle->unk00(1);
}
}   // namespace ns_SlowTimeEffect_Start

// @f4 0x140c83540  game/magic/SlowTimeEffect.cpp:114
namespace ns_SlowTimeEffect_Finish {
extern const float real_3f800000;

struct BSSoundHandle
{
    uint32_t soundID;
    bool assumeSuccess;
    uint8_t state;

    BSSoundHandle() : soundID(0xFFFFFFFF), assumeSuccess(false), state(0) {}
    bool Stop();
    bool Release(bool value);
    bool BSSoundHandle_Play();
};

struct BSAudioManager
{
    bool BSAudioManager_GetSoundHandleByName(BSSoundHandle& handle, const char* editorID, float value, uint32_t flags, void* extra);
};

BSAudioManager* BSAudioManager_QInstance();

struct TimeMultiplier
{
    void VATS_SetMagicTimeSlowdown(float from, float to);
};

extern TimeMultiplier* BSTSingletonSDMBase_pinstanceS_VATS;

// Slow-time magic effect.  src: RTTI
class SlowTimeEffect
{
public:
    uint8_t unk00[0xb0];
    BSSoundHandle loopSound;

    void ScriptEffect_Finish();
    void Finish();
};

void SlowTimeEffect::Finish()
{
    loopSound.Stop();
    loopSound.Release(true);
    BSTSingletonSDMBase_pinstanceS_VATS->VATS_SetMagicTimeSlowdown(0.0f, real_3f800000);
    BSSoundHandle finishSound;
    BSAudioManager_QInstance()->BSAudioManager_GetSoundHandleByName(finishSound, "MAGShoutSlowTimeOut", 0.0f, 0x12, 0);
    finishSound.BSSoundHandle_Play();
    ScriptEffect_Finish();
}
}   // namespace ns_SlowTimeEffect_Finish

// @f4 0x140c83650  bsmain/BSQueuedResourceCollection.h:216
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool SlowTimeEffect_lambda_144355c7_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *appObject, *apValue);
	return false;
}

// @f4 0x140c836d0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_SlowTimeEffect_lambda_4e2609c4_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool SlowTimeEffect_lambda_4e2609c4_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_SlowTimeEffect_lambda_4e2609c4_operator_call

// @f4 0x140c83760  bsmain/BSQueuedResourceCollection.h:251
namespace ns_SlowTimeEffect_lambda_ec4fa2f9_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool SlowTimeEffect_lambda_ec4fa2f9_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_SlowTimeEffect_lambda_ec4fa2f9_operator_call

// @f4 0x140c83780  bsmain/BSQueuedResourceCollection.h:251
namespace ns_SlowTimeEffect_lambda_ec4fa2f9_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool SlowTimeEffect_lambda_ec4fa2f9_helper_func_cdecl(EventSink* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_SlowTimeEffect_lambda_ec4fa2f9_helper_func_cdecl

// @f4 0x140c837d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_SlowTimeEffect_lambda_8e8e7bec_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool SlowTimeEffect_lambda_8e8e7bec_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_SlowTimeEffect_lambda_8e8e7bec_operator_call

// @f4 0x140c83820  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool SlowTimeEffect_lambda_8e8e7bec_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x140c83890
namespace ns_SlowTimeEffect_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class SlowTimeEffect;

void SlowTimeEffect_dtor(SlowTimeEffect* object);  // SlowTimeEffect's destructor

// src: RTTI (slot 0 of SlowTimeEffect's vtable, .?AVSlowTimeEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(SlowTimeEffect* object, unsigned int flags)
{
    SlowTimeEffect_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_SlowTimeEffect_scalar_deleting_dtor

// @f4 0x140c83920  game/magic/SlowTimeEffect.cpp:38
namespace ns_TargetIsPlayer {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

extern unsigned __int64 TESObjectREFR_pPlayerRefr;
unsigned __int64 MagicTarget_GetTargetAsActor(unsigned __int64);

unsigned char TargetIsPlayer(Object* arArgs)
{
	unsigned __int64 v0 = arArgs->u0;
	if (v0)
	{
	unsigned __int64 targetAsActor = MagicTarget_GetTargetAsActor(v0);
	if (targetAsActor)
	{
	unsigned __int64 r1 = MagicTarget_GetTargetAsActor(arArgs->u0);
	unsigned __int64 v1 = r1;
	if (v1 == TESObjectREFR_pPlayerRefr)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace ns_TargetIsPlayer

// @f4 0x142a984d0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SlowTimeEffect {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SlowTimeEffect();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SlowTimeEffect() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SlowTimeEffect);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SlowTimeEffect

// @f4 0x142a98500  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_SlowTimeEffect()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a98510  bsresource/BSResourceEntryDB.h:534
// A 3x3 rotation matrix stored as three 16-byte rows (the fourth float of each row is padding).
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 Scaleform_Render_Matrix3x4_float_Identity;

// Static initializer of an identity matrix: clears every entry, then sets the diagonal to one.
void init_Scaleform_Render_Matrix3x4_float_Identity_SlowTimeEffect()
{
    for (int row = 0; row < 3; ++row)
        for (int column = 0; column < 4; ++column)
            Scaleform_Render_Matrix3x4_float_Identity.entry[row][column] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[2][2] = 1.0f;
}

// @f4 0x142a98560  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_SlowTimeEffect();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_SlowTimeEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_SlowTimeEffect);
}

// @f4 0x142a98570  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SlowTimeEffect {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SlowTimeEffect();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SlowTimeEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SlowTimeEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SlowTimeEffect

// @f4 0x142a98580  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_SlowTimeEffect {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_SlowTimeEffect();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_SlowTimeEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_SlowTimeEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_SlowTimeEffect

// @f4 0x142a98590  bscore/bscoremath.h:47
namespace ns_init_DEG_15_SlowTimeEffect {
extern float DEG_1_SlowTimeEffect;
extern float real_41700000;
extern float DEG_15_SlowTimeEffect;

void init_DEG_15_SlowTimeEffect()
{
	DEG_15_SlowTimeEffect = real_41700000 * DEG_1_SlowTimeEffect;
}
}   // namespace ns_init_DEG_15_SlowTimeEffect

// @f4 0x142a985b0  bscore/bscoremath.h:44
extern float DEG_TO_RAD_SlowTimeEffect;
extern float DEG_1_SlowTimeEffect;

void init_DEG_1_SlowTimeEffect()
{
    DEG_1_SlowTimeEffect = DEG_TO_RAD_SlowTimeEffect;
}

// @f4 0x142a985d0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_SlowTimeEffect[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_SlowTimeEffect()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_SlowTimeEffect, 0);
}

// @f4 0x142a985e0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_SlowTimeEffect {
extern float fHk2BSScaleSC_SlowTimeEffect;
extern float fBS2HkScaleSC_SlowTimeEffect;

float init_bhkConvert_fBS2HkScaleSC_SlowTimeEffect()
{
    fBS2HkScaleSC_SlowTimeEffect = 1.0f / fHk2BSScaleSC_SlowTimeEffect;
    return 1.0f / fHk2BSScaleSC_SlowTimeEffect;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_SlowTimeEffect

// @f4 0x142a98600  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_SlowTimeEffect {
extern float DEG_15_SlowTimeEffect;
extern float fMaxAngleToConsiderForwardC_SlowTimeEffect;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_SlowTimeEffect()
{
    fMaxAngleToConsiderForwardC_SlowTimeEffect = DEG_15_SlowTimeEffect;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_SlowTimeEffect

// @f4 0x142a98620  bspathfinding/MovementDefines.h:205
extern float DEG_1_SlowTimeEffect;
extern float fSmallAngleS_SlowTimeEffect;

void init_Movement_Constants_fSmallAngleS_SlowTimeEffect()
{
    fSmallAngleS_SlowTimeEffect = DEG_1_SlowTimeEffect;
}

// @f4 0x142a98640  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_SlowTimeEffect {
extern float DEG_1_SlowTimeEffect;
extern float fSmallAngleSpeedS_SlowTimeEffect;

void init_Movement_Constants_fSmallAngleSpeedS_SlowTimeEffect()
{
    fSmallAngleSpeedS_SlowTimeEffect = DEG_1_SlowTimeEffect;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_SlowTimeEffect

// @f4 0x142a98660  game/magic/SlowTimeEffect.cpp:55
namespace ns_init_slowtimeRegistrar {
extern unsigned char slowtimeRegistrar[];

void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), void (*)(), void (*)());
void SlowTimeEffect_Instantiate();
void TimeNotAlreadySlowed();
void TargetIsPlayer();

void init_slowtimeRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(slowtimeRegistrar, EffectArchetypes::SLOW_TIME, SlowTimeEffect_Instantiate, TimeNotAlreadySlowed, TargetIsPlayer);
}
}   // namespace ns_init_slowtimeRegistrar

// @f4 0x142a986a0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_SlowTimeEffect {
extern float fBS2HkScaleSC_SlowTimeEffect;
extern float vBS2HkScaleSC_SlowTimeEffect;
extern float vBS2HkScaleSC_m128_f32_1_SlowTimeEffect;
extern float vBS2HkScaleSC_m128_f32_2_SlowTimeEffect;

void init_bhkConvert_vBS2HkScaleSC_SlowTimeEffect()
{
	vBS2HkScaleSC_SlowTimeEffect = fBS2HkScaleSC_SlowTimeEffect;
	vBS2HkScaleSC_m128_f32_1_SlowTimeEffect = fBS2HkScaleSC_SlowTimeEffect;
	vBS2HkScaleSC_m128_f32_2_SlowTimeEffect = fBS2HkScaleSC_SlowTimeEffect;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_SlowTimeEffect

// @f4 0x142a986d0  bshavok/bhkconvert.h:55
extern float fHk2BSScaleSC_SlowTimeEffect;
extern float vHk2BSScaleSC_SlowTimeEffect;
extern float vHk2BSScaleSC_m128_f32_1_SlowTimeEffect;
extern float vHk2BSScaleSC_m128_f32_2_SlowTimeEffect;

void init_bhkConvert_vHk2BSScaleSC_SlowTimeEffect()
{
	vHk2BSScaleSC_SlowTimeEffect = fHk2BSScaleSC_SlowTimeEffect;
	vHk2BSScaleSC_m128_f32_1_SlowTimeEffect = fHk2BSScaleSC_SlowTimeEffect;
	vHk2BSScaleSC_m128_f32_2_SlowTimeEffect = fHk2BSScaleSC_SlowTimeEffect;
}

// @f4 0x142bd5ff0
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

// @f4 0x142bd6050
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_SlowTimeEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_SlowTimeEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_SlowTimeEffect

// @f4 0x142bd6060
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SlowTimeEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SlowTimeEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SlowTimeEffect

// @f4 0x142bd6070
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_SlowTimeEffect()
{
}
