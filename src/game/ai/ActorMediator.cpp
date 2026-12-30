// Functions of game/ai/ActorMediator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESForm.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <string.h>
#include <emmintrin.h>
#include <stddef.h>
#include "NiPoint3.h"
#include "shared/HandleOwner.h"
#include "shared/ManagedObject.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/BGSActionData.h"

// @f4 0x140e20ea0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ActorMediator_lambda_3917b636_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool ActorMediator_lambda_3917b636_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_NiNode((char*)BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_ActorMediator_lambda_3917b636_operator_call

// @f4 0x140e20ef0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ActorMediator_lambda_4b841932_operator_call {
// Model database singleton pointer.
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_BSModelDB;

// Force-loads a resource entry through the model database.  // src: PDB 1.10.155
extern void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* database, void* entry);

struct ResourceEntryControl {
    volatile unsigned int Value;
};

struct ModelResourceEntry {
    char nameId[0xc];
    ResourceEntryControl Ctrl;
};

// Lambda closure that force-loads eligible model entries (ActorMediator).  // src: PDB 1.10.155
char ActorMediator_lambda_4b841932_operator_call(void* aHandle, ModelResourceEntry** aEntry)
{
    ModelResourceEntry* entry = *aEntry;
    unsigned __int64 instance = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    unsigned int state = entry->Ctrl.Value & 0x70000000u;
    state += 0xF0000000u;
    if ((state & 0xEFFFFFFFu) == 0) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB((void*)(instance + 0x100), entry);
        (void)entry->Ctrl.Value;
    }
    return 1;
}
}   // namespace ns_ActorMediator_lambda_4b841932_operator_call

// @f4 0x140e20f40  game/ai/ActorMediator.cpp:29
namespace ns_ActorMediator_ctor {
extern const void* const ActorMediator_vftable[];

// src: RTTI
struct ActorMediator
{
    const void* const* vtable;
    uint64_t unk08;
    uint64_t pCallback;
};

extern ActorMediator* BSTSingletonSDMBase_pinstanceS_ActorMediator;

ActorMediator* ActorMediator_ctor(ActorMediator* object)
{
    ActorMediator* self = (ActorMediator*)((uint8_t*)object + 8);
    if (self != 0)
        BSTSingletonSDMBase_pinstanceS_ActorMediator = (ActorMediator*)((uint8_t*)self - 8);
    else
        BSTSingletonSDMBase_pinstanceS_ActorMediator = 0;
    object->pCallback = 0;
    object->vtable = ActorMediator_vftable;
    return object;
}
}   // namespace ns_ActorMediator_ctor

// @f4 0x140e20f90  game/ai/ActorMediator.cpp:34
namespace ns_ActorMediator_dtor {
struct ActorMediator;

struct ActorMediator
{
	void** pVtable;
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_ActorMediator;
extern void* BSTEventSink_BSAnimationGraphEvent_vftable[];

void ActorMediator_dtor(ActorMediator* apThis)
{
	apThis->pVtable = BSTEventSink_BSAnimationGraphEvent_vftable;
	BSTSingletonSDMBase_pinstanceS_ActorMediator = 0;
}
}   // namespace ns_ActorMediator_dtor

// @f4 0x140e20fb0  game/ai/ActorMediator.cpp:69
namespace ns_ActorMediator_DoAction {
struct Context;

struct TESObjectREFR
{
    uint8_t unk00[0x48];
    uint8_t unk48;
};

struct BGSActionData
{
    void* unk00;
    TESObjectREFR* spRef;
    uint8_t unk10[0x48];
    uint32_t uiFlags;
};

bool IAnimationGraphManagerHolder_HasAnimationGraphManager(void* object);
bool ActorMediator_DoActionGetEvent(Context* context, BGSActionData* record);
bool ActorMediator_DoActionRunEvent(Context* context, BGSActionData* record);
void ActorStateManager_SetStatesBeforeAction(BGSActionData* record);
void ActorStateManager_SetStatesAfterAction(BGSActionData* record, int flags);

bool ActorMediator_DoAction(Context* context, BGSActionData& arData)
{
    if (arData.spRef != 0 && !IAnimationGraphManagerHolder_HasAnimationGraphManager(&arData.spRef->unk48))
        return false;

    bool success = ActorMediator_DoActionGetEvent(context, &arData);
    if (success) {
        if ((arData.uiFlags & 1) != 0)
            arData.uiFlags = 2;
        else
            success = ActorMediator_DoActionRunEvent(context, &arData);
    } else if ((arData.uiFlags & 1) == 0) {
        ActorStateManager_SetStatesBeforeAction(&arData);
        ActorStateManager_SetStatesAfterAction(&arData, 0);
    }

    return success;
}
}   // namespace ns_ActorMediator_DoAction

// @f4 0x140e21080  game/ai/ActorMediator.cpp:52
// Does nothing (an empty override or callback).
void ActorMediator_SetEventTraceActorID()
{
}

// @f4 0x140e21090  game/ai/ActorMediator.cpp:193
namespace ns_ActorMediator_ProcessEvent {
extern "C" void* BGSAnimationSequencer_TriggerNextAnim(void* self, void* arg);
extern "C" void ActorMediator_DoAction(void* self, void* arg);

struct ActorMediator {
    uint8_t unk00[0x10];
    void (*unk10)(void*, void*);
};

extern "C" void ActorMediator_ProcessEvent(ActorMediator* self, void* arEvent, void* apSource)
{
    void* rbx = BGSAnimationSequencer_TriggerNextAnim(arEvent, apSource);
    if (rbx != nullptr) {
        ActorMediator_DoAction(self, rbx);
        delete reinterpret_cast<BGSActionData*>(rbx);
    }
    void (*fn)(void*, void*) = self->unk10;
    if (fn != nullptr) {
        fn(arEvent, apSource);
    }
}
}   // namespace ns_ActorMediator_ProcessEvent

// @f4 0x140e21110  game/ai/ActorMediator.cpp:106
namespace ns_ActorMediator_DoActionGetEvent {
class BGSActionData {
public:
    enum Flags { kEventReady = 2 };
    bool HasEvent() const
    {
        return (*reinterpret_cast<const uint32_t*>(reinterpret_cast<const char*>(this) + 0x58) & kEventReady) != 0;
    }
};
namespace ActorStateManager {
    bool TestAction(BGSActionData&);
    bool TestInterpretedAction(BGSActionData&);
}
namespace ActionInterpreter {
    bool InterpretAction(BGSActionData&);
}
class BGSSynchronizedAnimationManager {
public:
    bool InspectAction(BGSActionData&);
};
extern BGSSynchronizedAnimationManager* BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager;
class ActorMediator {
    bool DoActionGetEvent(BGSActionData&);
};

// src: PC_PDB_2019 0x140e21110
bool ActorMediator::DoActionGetEvent(BGSActionData& arData)
{
    bool success = true;
    if (!arData.HasEvent()) {
        if (!ActorStateManager::TestAction(arData))
            success = false;
        if (!ActionInterpreter::InterpretAction(arData))
            success = false;
        else if (success && !ActorStateManager::TestInterpretedAction(arData))
            success = false;
        success &= BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager->InspectAction(arData);
    }
    return success;
}
}   // namespace ns_ActorMediator_DoActionGetEvent

// @f4 0x140e211a0  game/ai/ActorMediator.cpp:136
namespace ns_ActorMediator_DoActionRunEvent {
// src: PC_PDB_2019 0x140e211a0 (ActorMediator::DoActionRunEvent, Game/AI/ActorMediator.cpp)

class ActionOutput
{
public:
    void ClearAnimEvent();

    unsigned char unk00[0x10];
    unsigned int eSequenceType;
};

class BGSActionData
{
public:
    virtual ~BGSActionData();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual BGSActionData* Clone() const;
    virtual bool Process();

    unsigned char unk08[0x28 - 0x8];
    ActionOutput kOutput;
    unsigned char unk3C[0x58 - 0x3c];
    unsigned int uiFlags;
};

class BGSAnimationSequencer
{
public:
    static bool EvaluateSequence(BGSActionData& arData);
};

class BGSSynchronizedAnimationManager
{
public:
    bool EvaluateAction(BGSActionData& arData, bool& arSynchronized);
    void PostEvaluateAction(BGSActionData& arData, bool abSucceeded);
};

class AnimationGraph
{
public:
    bool ProcessEvent(BGSActionData& arData);
};

namespace ActorStateManager
{
    void SetStatesBeforeAction(BGSActionData& arData);
    void SetStatesAfterAction(BGSActionData& arData, bool abSucceeded);
}

extern BGSSynchronizedAnimationManager* BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager;
extern AnimationGraph* BSTSingletonSDMBase_pinstanceS_AnimationGraph;

class ActorMediator
{
public:
    bool DoActionRunEvent(BGSActionData& arData);
};

bool ActorMediator::DoActionRunEvent(BGSActionData& arData)
{
    bool bRunAgain = false;
    if (BGSAnimationSequencer::EvaluateSequence(arData))
        bRunAgain = arData.kOutput.eSequenceType == 2;

    bool startedSyncScene = false;
    bool bResult = BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager->EvaluateAction(arData, startedSyncScene);
    ActorStateManager::SetStatesBeforeAction(arData);
    if (bResult)
        bResult = BSTSingletonSDMBase_pinstanceS_AnimationGraph->ProcessEvent(arData);
    ActorStateManager::SetStatesAfterAction(arData, bResult);
    if (startedSyncScene)
        BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager->PostEvaluateAction(arData, bResult);

    if (bRunAgain)
    {
        arData.uiFlags &= ~3u;
        arData.kOutput.ClearAnimEvent();
        return arData.Process();
    }
    return bResult;
}
}   // namespace ns_ActorMediator_DoActionRunEvent

// @f4 0x140e21280  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ActorMediator_lambda_1e4f6a86_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool ActorMediator_lambda_1e4f6a86_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_ActorMediator_lambda_1e4f6a86_operator_call

// @f4 0x140e21300  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ActorMediator_lambda_a2de5a3f_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool ActorMediator_lambda_a2de5a3f_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_ActorMediator_lambda_a2de5a3f_operator_call

// @f4 0x140e21390  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ActorMediator_lambda_e38a322b_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ActorMediator_lambda_e38a322b_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_ActorMediator_lambda_e38a322b_operator_call

// @f4 0x140e213e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ActorMediator_lambda_e38a322b_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ActorMediator_lambda_e38a322b_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_ActorMediator_lambda_e38a322b_helper_func_cdecl

// @f4 0x140e21460  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ActorMediator_lambda_7b8d9b5c_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool ActorMediator_lambda_7b8d9b5c_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_ActorMediator_lambda_7b8d9b5c_operator_call

// @f4 0x140e21480  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool ActorMediator_lambda_7b8d9b5c_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, apArg);
	return true;
}

// @f4 0x140e21550
namespace ns_ActorMediator_scalar_deleting_dtor {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);


// src: RTTI (vtable ??_7?$BSTEventSink@UBSAnimationGraphEvent@@@@6B@)
template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    virtual int ProcessEvent(const Event* event, void* source) = 0;
};

extern void* BSTSingletonSDMBase_pinstanceS_ActorMediator;     // the singleton pointer

// Clears the singleton pointer when the instance goes away.
struct Singleton
{
    ~Singleton() { BSTSingletonSDMBase_pinstanceS_ActorMediator = 0; }
};

// src: RTTI (ActorMediator, slot 0)
class ActorMediator : public Singleton, public BSTEventSink<BSAnimationGraphEvent>
{
public:
    static void operator delete(void* memory)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
    }

    void* ActorMediator_scalar_deleting_dtor(uint32_t flags);
};

// Deleting destructor.
void* ActorMediator::ActorMediator_scalar_deleting_dtor(uint32_t flags)
{
    this->ActorMediator::~ActorMediator();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_ActorMediator_scalar_deleting_dtor

// @f4 0x142aa7670  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActorMediator {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActorMediator();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActorMediator()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActorMediator);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActorMediator

// @f4 0x142aa7680  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActorMediator {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActorMediator();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActorMediator()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActorMediator);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActorMediator

// @f4 0x142aa7690  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ActorMediator {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ActorMediator();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ActorMediator()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ActorMediator);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ActorMediator

// @f4 0x142aa76a0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_ActorMediator[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_ActorMediator()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_ActorMediator, 0);
}

// @f4 0x142bdf100
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActorMediator {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActorMediator()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActorMediator

// @f4 0x142bdf110
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActorMediator {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActorMediator()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActorMediator

// @f4 0x142bdf120
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ActorMediator {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ActorMediator()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ActorMediator
