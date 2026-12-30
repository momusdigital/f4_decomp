// Functions of shared/magic/EffectArchetype in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESForm.h"
#include <stdint.h>
#include <cstring>
#include <intrin.h>
#include "shared/ManagedObject.h"
#include "shared/PolymorphicObject.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "enums/BSEventNotifyControl.h"

// @f4 0x14006c380  shared/magic/EffectArchetype.cpp:167
namespace ns_EffectArchetypes_GetArchetypeName {
struct E {
    void* ptr;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

extern "C" E EffectArchetypes_Archetypes[];

void* EffectArchetypes_GetArchetypeName(int aeID)
{
    return EffectArchetypes_Archetypes[aeID].ptr;
}
}   // namespace ns_EffectArchetypes_GetArchetypeName

// @f4 0x14006c3a0  shared/magic/EffectArchetype.cpp:176
struct E {
    void* ptr;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

extern "C" E EffectArchetypes_Archetypes_0_pFixedActorValue[];

void* EffectArchetypes_GetFixedActorValue(int idx)
{
    return EffectArchetypes_Archetypes_0_pFixedActorValue[idx].ptr;
}

// @f4 0x14006c3c0  shared/magic/EffectArchetype.cpp:185
// One 0x28-byte entry of a static type table; the first dword holds flag bits.
struct TypeTableEntry {
    uint32_t flags;
    uint8_t pad04[0x24];
};

extern TypeTableEntry EffectArchetypes_Archetypes_0_iFlags[];

// Tests whether any of the given flag bits are set for the entry at index.
bool EffectArchetypes_IsFlagSet(uint32_t index, uint32_t mask)
{
    return (EffectArchetypes_Archetypes_0_iFlags[index].flags & mask) != 0;
}

// @f4 0x14006c3e0  shared/magic/EffectArchetype.cpp:157
namespace ns_EffectArchetypes_GetEffectSettingFlags {
struct E {
    void* ptr;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
};

extern "C" E EffectArchetypes_Archetypes[];

void EffectArchetypes_GetEffectSettingFlags(int aeID, uint32_t* aruiOverride, uint32_t* aruiDisable)
{
    *aruiOverride = EffectArchetypes_Archetypes[aeID].unk0c;
    *aruiDisable = EffectArchetypes_Archetypes[aeID].unk10;
}
}   // namespace ns_EffectArchetypes_GetEffectSettingFlags

// @f4 0x14006c410  shared/magic/EffectArchetype.cpp:194
struct Entry40 {
    int value;
    char pad[36];
};

extern "C" Entry40 EffectArchetypes_Archetypes_0_eAssociatedForm[];

int EffectArchetypes_GetAssociatedFormType(int aeID)
{
    return EffectArchetypes_Archetypes_0_eAssociatedForm[aeID].value;
}

// @f4 0x14006c430  shared/magic/EffectArchetype.cpp:108
namespace ns_EffectArchetypes_InitArchetypeActorValuePointers {
void* BSTSingletonImplicit_ActorValue_QInstance();
extern void* EffectArchetypes_Archetypes_6_pFixedActorValue;
extern void* EffectArchetypes_Archetypes_7_pFixedActorValue;
extern void* EffectArchetypes_Archetypes_8_pFixedActorValue;
extern void* EffectArchetypes_Archetypes_11_pFixedActorValue;
extern void* EffectArchetypes_Archetypes_14_pFixedActorValue;
extern void* EffectArchetypes_Archetypes_21_pFixedActorValue;
extern void* EffectArchetypes_Archetypes_24_pFixedActorValue;
extern void* EffectArchetypes_Archetypes_31_pFixedActorValue;
extern void* EffectArchetypes_Archetypes_38_pFixedActorValue;
extern void* EffectArchetypes_Archetypes_39_pFixedActorValue;
extern void* EffectArchetypes_Archetypes_42_pFixedActorValue;
extern void* EffectArchetypes_Archetypes_49_pFixedActorValue;

void EffectArchetypes_InitArchetypeActorValuePointers()
{
    EffectArchetypes_Archetypes_6_pFixedActorValue = *(void**)((char*)BSTSingletonImplicit_ActorValue_QInstance() + 0x10);
    EffectArchetypes_Archetypes_7_pFixedActorValue = *(void**)((char*)BSTSingletonImplicit_ActorValue_QInstance() + 0x98);
    EffectArchetypes_Archetypes_8_pFixedActorValue = *(void**)((char*)BSTSingletonImplicit_ActorValue_QInstance() + 0x10);
    EffectArchetypes_Archetypes_11_pFixedActorValue = *(void**)((char*)BSTSingletonImplicit_ActorValue_QInstance() + 0x108);
    EffectArchetypes_Archetypes_14_pFixedActorValue = *(void**)((char*)BSTSingletonImplicit_ActorValue_QInstance() + 0x168);
    EffectArchetypes_Archetypes_21_pFixedActorValue = *(void**)((char*)BSTSingletonImplicit_ActorValue_QInstance() + 0x320);
    EffectArchetypes_Archetypes_24_pFixedActorValue = *(void**)((char*)BSTSingletonImplicit_ActorValue_QInstance() + 0x98);
    EffectArchetypes_Archetypes_31_pFixedActorValue = *(void**)((char*)BSTSingletonImplicit_ActorValue_QInstance() + 0xd8);
    EffectArchetypes_Archetypes_38_pFixedActorValue = *(void**)((char*)BSTSingletonImplicit_ActorValue_QInstance() + 0x98);
    EffectArchetypes_Archetypes_39_pFixedActorValue = *(void**)((char*)BSTSingletonImplicit_ActorValue_QInstance() + 0x290);
    EffectArchetypes_Archetypes_42_pFixedActorValue = *(void**)((char*)BSTSingletonImplicit_ActorValue_QInstance() + 0x98);
    EffectArchetypes_Archetypes_49_pFixedActorValue = *(void**)((char*)BSTSingletonImplicit_ActorValue_QInstance() + 0x108);
}
}   // namespace ns_EffectArchetypes_InitArchetypeActorValuePointers

// @f4 0x14006c530  bsmain/BSQueuedResourceCollection.h:216
namespace ns_EffectArchetype_lambda_ff2c418e_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool EffectArchetype_lambda_ff2c418e_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_EffectArchetype_lambda_ff2c418e_operator_call

// @f4 0x14006c5b0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_EffectArchetype_lambda_5efdfb74_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool EffectArchetype_lambda_5efdfb74_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_EffectArchetype_lambda_5efdfb74_operator_call

// @f4 0x14006c640  bsmain/BSQueuedResourceCollection.h:251
namespace ns_EffectArchetype_lambda_19620b83_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool EffectArchetype_lambda_19620b83_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_EffectArchetype_lambda_19620b83_operator_call

// @f4 0x14006c660  bsmain/BSQueuedResourceCollection.h:251
namespace ns_EffectArchetype_lambda_19620b83_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool EffectArchetype_lambda_19620b83_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_EffectArchetype_lambda_19620b83_helper_func_cdecl

// @f4 0x14006c690  bsmain/BSQueuedResourceCollection.h:251
namespace ns_EffectArchetype_lambda_2904f904_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool EffectArchetype_lambda_2904f904_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_EffectArchetype_lambda_2904f904_operator_call

// @f4 0x14006c6e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_EffectArchetype_lambda_2904f904_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool EffectArchetype_lambda_2904f904_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_EffectArchetype_lambda_2904f904_helper_func_cdecl

// @f4 0x14006c750  shared/magic/EffectArchetype.cpp:126
namespace ns_EffectArchetypes_MainStatusHandler_ctor {
namespace EffectArchetypes
{
    class MainStatusHandler;
}

void MainStatus_RegisterForStageEvents(EffectArchetypes::MainStatusHandler* handler);

namespace EffectArchetypes
{
    class MainStatusHandler
    {
    public:
        virtual ~MainStatusHandler();

        MainStatusHandler() { MainStatus_RegisterForStageEvents(this); }
        MainStatusHandler* EffectArchetypes_MainStatusHandler_ctor();
    };

    MainStatusHandler* MainStatusHandler::EffectArchetypes_MainStatusHandler_ctor()
    {
        this->MainStatusHandler::MainStatusHandler();
        return this;
    }
}
}   // namespace ns_EffectArchetypes_MainStatusHandler_ctor

// @f4 0x14006c790  shared/magic/EffectArchetype.cpp:132
namespace ns_EffectArchetypes_MainStatusHandler_dtor {
namespace EffectArchetypes { class MainStatusHandler { public: virtual ~MainStatusHandler() {} }; }
namespace MainStatus { struct StageEvent {}; }
void MainStatus_UnregisterForStageEvents(void*);

typedef BSTEventSink<MainStatus::StageEvent> Sink;

void EffectArchetypes_MainStatusHandler_dtor(EffectArchetypes::MainStatusHandler* self)
{
    self->EffectArchetypes::MainStatusHandler::MainStatusHandler();
    MainStatus_UnregisterForStageEvents(self);
    ((Sink*)self)->BSTEventSink<MainStatus::StageEvent>::BSTEventSink();
}
}   // namespace ns_EffectArchetypes_MainStatusHandler_dtor

// @f4 0x14006c7c0
namespace ns_BSTEventSink_MainStatus_StageEvent_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSTEventSink_MainStatus_StageEvent_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTEventSink_MainStatus_StageEvent_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSTEventSink_MainStatus_StageEvent_vftable;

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
}   // namespace ns_BSTEventSink_MainStatus_StageEvent_scalar_deleting_dtor

// @f4 0x14006c810
// ExtraOcclusionPlaneRefData constructor. // src: RTTI (owner in pack.json)

extern "C" {
    extern char EffectArchetypes_MainStatusHandler_vftable[];
    extern char BSTEventSink_MainStatus_StageEvent_vftable[];
    extern int MemoryManager_Instance_uiinitFence;
    extern char MemoryManager_Instance_cbuffer[];
    void MainStatus_UnregisterForStageEvents(void*);
    void MemoryManager_UpdateInitState(void*, void*);
    void MemoryManager_Deallocate(void*, void*, void*);
}

struct EffectArchetypes_MainStatusHandler_scalar_deleting_dtor {
    void* vptr;

    EffectArchetypes_MainStatusHandler_scalar_deleting_dtor(int flag);
};

EffectArchetypes_MainStatusHandler_scalar_deleting_dtor::EffectArchetypes_MainStatusHandler_scalar_deleting_dtor(int flag)
{
    vptr = EffectArchetypes_MainStatusHandler_vftable;
    MainStatus_UnregisterForStageEvents(this);
    vptr = BSTEventSink_MainStatus_StageEvent_vftable;
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
}

// @f4 0x14006c880  shared/magic/EffectArchetype.cpp:141
namespace ns_EffectArchetypes_MainStatusHandler_ProcessEvent {
namespace MainStatus {
struct StageEvent {
    uint32_t stage;
};
}
namespace EffectArchetypes {
class MainStatusHandler : public BSTEventSink<MainStatus::StageEvent> {
public:
    virtual ~MainStatusHandler();
    virtual uint32_t ProcessEvent(const MainStatus::StageEvent* event,
                                 BSTEventSource<MainStatus::StageEvent>* source);
};
}
extern void EffectArchetypes_InitArchetypeActorValuePointers(EffectArchetypes::MainStatusHandler* handler,
                          const MainStatus::StageEvent* event,
                          BSTEventSource<MainStatus::StageEvent>* source);

// src: RTTI for MainStatusHandler; handles the first main-status stage and continues event delivery.
uint32_t EffectArchetypes::MainStatusHandler::ProcessEvent(
    const MainStatus::StageEvent* arEvt, BSTEventSource<MainStatus::StageEvent>* apSrc)
{
    if (arEvt->stage == 1)
        EffectArchetypes_InitArchetypeActorValuePointers(this, arEvt, apSrc);
    return Continue;
}
}   // namespace ns_EffectArchetypes_MainStatusHandler_ProcessEvent

// @f4 0x14006c8a0  shared/ai/ActorValue.h:193
namespace ns_ActorValue_QAGGRESSION {
struct SharedEffectResources;
extern SharedEffectResources* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QAGGRESSION()
{
    SharedEffectResources* resources = BSTSingletonImplicit_ActorValue_QInstance();
    return *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(resources) + 0x10);
}
}   // namespace ns_ActorValue_QAGGRESSION

// @f4 0x14006c8c0  shared/ai/ActorValue.h:210
struct SharedEffectResources;
extern SharedEffectResources* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QCONFIDENCE()
{
    SharedEffectResources* resources = BSTSingletonImplicit_ActorValue_QInstance();
    return *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(resources) + 0x98);
}

// @f4 0x14006c8e0  shared/ai/ActorValue.h:218
namespace ns_ActorValue_QHEALTH {
struct SharedEffectResources;
extern SharedEffectResources* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QHEALTH()
{
    SharedEffectResources* resources = BSTSingletonImplicit_ActorValue_QInstance();
    return *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(resources) + 0xd8);
}
}   // namespace ns_ActorValue_QHEALTH

// @f4 0x14006c900  shared/ai/ActorValue.h:224
namespace ns_ActorValue_QINVISIBILITY {
struct SharedEffectResources;
extern SharedEffectResources* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QINVISIBILITY()
{
    SharedEffectResources* resources = BSTSingletonImplicit_ActorValue_QInstance();
    return *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(resources) + 0x108);
}
}   // namespace ns_ActorValue_QINVISIBILITY

// @f4 0x14006c920  shared/ai/ActorValue.h:236
namespace ns_ActorValue_QNIGHT_EYE_BONUS {
struct SharedEffectResources;
extern SharedEffectResources* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QNIGHT_EYE_BONUS()
{
    SharedEffectResources* resources = BSTSingletonImplicit_ActorValue_QInstance();
    return *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(resources) + 0x168);
}
}   // namespace ns_ActorValue_QNIGHT_EYE_BONUS

// @f4 0x14006c940  shared/ai/ActorValue.h:292
struct SharedEffectResources;
extern SharedEffectResources* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QPARALYSIS()
{
    SharedEffectResources* resources = BSTSingletonImplicit_ActorValue_QInstance();
    return *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(resources) + 0x320);
}

// @f4 0x14006c970  shared/ai/ActorValue.h:274
namespace ns_ActorValue_QWEAPON_SPEED_MULT {
struct SharedEffectResources;
extern SharedEffectResources* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QWEAPON_SPEED_MULT()
{
    SharedEffectResources* resources = BSTSingletonImplicit_ActorValue_QInstance();
    return *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(resources) + 0x290);
}
}   // namespace ns_ActorValue_QWEAPON_SPEED_MULT

// @f4 0x1429a3060  shared/magic/EffectArchetype.cpp:53
namespace ns_init_EffectArchetypes_Archetypes {
struct ActorValueInfo;
extern ActorValueInfo** BSTSingletonImplicit_ActorValue_QInstance();

struct EffectArchetype {
    const char* name;
    unsigned flags;
    unsigned castingType;
    unsigned delivery;
    ActorValueInfo* actorValue;
    unsigned valueMode;


};

extern EffectArchetype EffectArchetypes_Archetypes_6_pcName[];

void init_EffectArchetypes_Archetypes() {
    EffectArchetypes_Archetypes_6_pcName[0].actorValue = BSTSingletonImplicit_ActorValue_QInstance()[2];
    EffectArchetypes_Archetypes_6_pcName[0].valueMode = 0;
    EffectArchetypes_Archetypes_6_pcName[1].name = "Demoralize";
    EffectArchetypes_Archetypes_6_pcName[1].flags = 2;
    EffectArchetypes_Archetypes_6_pcName[1].castingType = 0;
    EffectArchetypes_Archetypes_6_pcName[1].delivery = 0;
    EffectArchetypes_Archetypes_6_pcName[1].actorValue = BSTSingletonImplicit_ActorValue_QInstance()[19];
    EffectArchetypes_Archetypes_6_pcName[1].valueMode = 0;
    EffectArchetypes_Archetypes_6_pcName[2].name = "Frenzy";
    EffectArchetypes_Archetypes_6_pcName[2].flags = 2;
    EffectArchetypes_Archetypes_6_pcName[2].castingType = 0;
    EffectArchetypes_Archetypes_6_pcName[2].delivery = 0;
    EffectArchetypes_Archetypes_6_pcName[2].actorValue = BSTSingletonImplicit_ActorValue_QInstance()[2];
    EffectArchetypes_Archetypes_6_pcName[2].valueMode = 0;
    EffectArchetypes_Archetypes_6_pcName[3].name = "Disarm";
    EffectArchetypes_Archetypes_6_pcName[3].flags = 0;
    EffectArchetypes_Archetypes_6_pcName[3].castingType = 0;
    EffectArchetypes_Archetypes_6_pcName[3].delivery = 0;
    EffectArchetypes_Archetypes_6_pcName[3].actorValue = 0;
    EffectArchetypes_Archetypes_6_pcName[3].valueMode = 0;
    EffectArchetypes_Archetypes_6_pcName[4].name = "Command Summoned";
    EffectArchetypes_Archetypes_6_pcName[4].flags = 0;
    EffectArchetypes_Archetypes_6_pcName[4].castingType = 0;
    EffectArchetypes_Archetypes_6_pcName[4].delivery = 0;
    EffectArchetypes_Archetypes_6_pcName[4].actorValue = 0;
    EffectArchetypes_Archetypes_6_pcName[4].valueMode = 0;
    EffectArchetypes_Archetypes_6_pcName[5].name = "Invisibility";
    EffectArchetypes_Archetypes_6_pcName[5].flags = 0x22;
    EffectArchetypes_Archetypes_6_pcName[5].castingType = 0;
    EffectArchetypes_Archetypes_6_pcName[5].delivery = 0;
    EffectArchetypes_Archetypes_6_pcName[5].actorValue = BSTSingletonImplicit_ActorValue_QInstance()[33];
    EffectArchetypes_Archetypes_6_pcName[5].valueMode = 0;
    EffectArchetypes_Archetypes_6_pcName[6].name = "Light";
    EffectArchetypes_Archetypes_6_pcName[6].flags = 0x104;
    EffectArchetypes_Archetypes_6_pcName[6].castingType = 0;
    EffectArchetypes_Archetypes_6_pcName[6].delivery = 0;
    EffectArchetypes_Archetypes_6_pcName[6].actorValue = 0;
    EffectArchetypes_Archetypes_6_pcName[6].valueMode = 0x22;
    EffectArchetypes_Archetypes_6_pcName[7].name = "Darkness";
    EffectArchetypes_Archetypes_6_pcName[7].flags = 1;
    EffectArchetypes_Archetypes_6_pcName[7].castingType = 0;
    EffectArchetypes_Archetypes_6_pcName[7].delivery = 0;
    EffectArchetypes_Archetypes_6_pcName[7].actorValue = 0;
    EffectArchetypes_Archetypes_6_pcName[7].valueMode = 0;
    EffectArchetypes_Archetypes_6_pcName[8].name = "Night Eye";
    EffectArchetypes_Archetypes_6_pcName[8].flags = 3;
    EffectArchetypes_Archetypes_6_pcName[8].castingType = 0;
    EffectArchetypes_Archetypes_6_pcName[8].delivery = 0;
    EffectArchetypes_Archetypes_6_pcName[8].actorValue = BSTSingletonImplicit_ActorValue_QInstance()[45];
    EffectArchetypes_Archetypes_6_pcName[8].valueMode = 0;
    EffectArchetypes_Archetypes_6_pcName[9].name = "Lock";
    EffectArchetypes_Archetypes_6_pcName[9].flags = 0;
    EffectArchetypes_Archetypes_6_pcName[9].castingType = 0;
    EffectArchetypes_Archetypes_6_pcName[9].delivery = 0;
    EffectArchetypes_Archetypes_6_pcName[9].actorValue = 0;
    EffectArchetypes_Archetypes_6_pcName[9].valueMode = 0;
    EffectArchetypes_Archetypes_6_pcName[10].name = "Open";
    EffectArchetypes_Archetypes_6_pcName[10].flags = 0;
    EffectArchetypes_Archetypes_6_pcName[10].castingType = 0;
    EffectArchetypes_Archetypes_6_pcName[10].delivery = 0;
    EffectArchetypes_Archetypes_6_pcName[10].actorValue = 0;
    EffectArchetypes_Archetypes_6_pcName[10].valueMode = 0;
    EffectArchetypes_Archetypes_6_pcName[11].name = "Bound Weapon";
    EffectArchetypes_Archetypes_6_pcName[11].flags = 0x94;
    EffectArchetypes_Archetypes_6_pcName[11].castingType = 0;
    EffectArchetypes_Archetypes_6_pcName[11].delivery = 0;
    EffectArchetypes_Archetypes_6_pcName[11].actorValue = 0;
    EffectArchetypes_Archetypes_6_pcName[11].valueMode = 0x2b;
    EffectArchetypes_Archetypes_6_pcName[12].name = "Summon Creature";
    EffectArchetypes_Archetypes_6_pcName[12].flags = 0x94;
    EffectArchetypes_Archetypes_6_pcName[12].castingType = 0;
    EffectArchetypes_Archetypes_6_pcName[12].delivery = 0;
    EffectArchetypes_Archetypes_6_pcName[12].actorValue = 0;
    EffectArchetypes_Archetypes_6_pcName[12].valueMode = 0x2d;
    EffectArchetypes_Archetypes_6_pcName[13].name = "Detect Life";
    EffectArchetypes_Archetypes_6_pcName[13].flags = 0x80;
    EffectArchetypes_Archetypes_6_pcName[13].castingType = 0;
    EffectArchetypes_Archetypes_6_pcName[13].delivery = 0;
    EffectArchetypes_Archetypes_6_pcName[13].actorValue = 0;
    EffectArchetypes_Archetypes_6_pcName[13].valueMode = 0;
    EffectArchetypes_Archetypes_6_pcName[14].name = "Telekinesis";
    EffectArchetypes_Archetypes_6_pcName[14].flags = 0x80;
    EffectArchetypes_Archetypes_6_pcName[14].castingType = 0;
    EffectArchetypes_Archetypes_6_pcName[14].delivery = 0;
    EffectArchetypes_Archetypes_6_pcName[14].actorValue = 0;
    EffectArchetypes_Archetypes_6_pcName[14].valueMode = 0;
    EffectArchetypes_Archetypes_6_pcName[15].name = "Paralysis";
    EffectArchetypes_Archetypes_6_pcName[15].flags = 0x12;
    EffectArchetypes_Archetypes_6_pcName[15].castingType = 0;
    EffectArchetypes_Archetypes_6_pcName[15].delivery = 0;
    EffectArchetypes_Archetypes_6_pcName[15].actorValue = BSTSingletonImplicit_ActorValue_QInstance()[100];
    EffectArchetypes_Archetypes_6_pcName[15].valueMode = 0;
    EffectArchetypes_Archetypes_6_pcName[16].name = "Reanimate";
    EffectArchetypes_Archetypes_6_pcName[16].flags = 0x280;
    EffectArchetypes_Archetypes_6_pcName[16].castingType = 0;
    EffectArchetypes_Archetypes_6_pcName[16].delivery = 0;
    EffectArchetypes_Archetypes_6_pcName[16].actorValue = 0;
    EffectArchetypes_Archetypes_6_pcName[16].valueMode = 0;
    EffectArchetypes_Archetypes_6_pcName[17].name = "Soul Trap";
    EffectArchetypes_Archetypes_6_pcName[17].flags = 0;
    EffectArchetypes_Archetypes_6_pcName[17].castingType = 0;
    EffectArchetypes_Archetypes_6_pcName[17].delivery = 0;
    EffectArchetypes_Archetypes_6_pcName[17].actorValue = 0;
    EffectArchetypes_Archetypes_6_pcName[17].valueMode = 0;
    EffectArchetypes_Archetypes_6_pcName[18].name = "Turn Undead";
    EffectArchetypes_Archetypes_6_pcName[18].flags = 2;
    EffectArchetypes_Archetypes_6_pcName[18].castingType = 0;
    EffectArchetypes_Archetypes_6_pcName[18].delivery = 0;
    EffectArchetypes_Archetypes_6_pcName[18].actorValue = BSTSingletonImplicit_ActorValue_QInstance()[19];
    EffectArchetypes_Archetypes_6_pcName[18].valueMode = 0;
    EffectArchetypes_Archetypes_6_pcName[19].name = "Guide";
    EffectArchetypes_Archetypes_6_pcName[19].flags = 4;
    EffectArchetypes_Archetypes_6_pcName[19].castingType = 0;
    EffectArchetypes_Archetypes_6_pcName[19].delivery = 0;
    EffectArchetypes_Archetypes_6_pcName[19].actorValue = 0;
    EffectArchetypes_Archetypes_6_pcName[19].valueMode = 0x34;
    EffectArchetypes_Archetypes_6_pcName[20].name = "";
    EffectArchetypes_Archetypes_6_pcName[20].flags = 0;
    EffectArchetypes_Archetypes_6_pcName[20].castingType = 0;
    EffectArchetypes_Archetypes_6_pcName[20].delivery = 0;
    EffectArchetypes_Archetypes_6_pcName[20].actorValue = 0;
    EffectArchetypes_Archetypes_6_pcName[20].valueMode = 0;
    EffectArchetypes_Archetypes_6_pcName[21].name = "Cure Paralysis";
    EffectArchetypes_Archetypes_6_pcName[21].flags = 0;
    EffectArchetypes_Archetypes_6_pcName[21].castingType = 0;
    EffectArchetypes_Archetypes_6_pcName[21].delivery = 0;
    EffectArchetypes_Archetypes_6_pcName[21].actorValue = 0;
    EffectArchetypes_Archetypes_6_pcName[21].valueMode = 0;
    EffectArchetypes_Archetypes_6_pcName[22].name = "Cure Addiction";
    EffectArchetypes_Archetypes_6_pcName[22].flags = 0;
    EffectArchetypes_Archetypes_6_pcName[22].castingType = 0;
    EffectArchetypes_Archetypes_6_pcName[22].delivery = 0;
    EffectArchetypes_Archetypes_6_pcName[22].actorValue = 0;
    EffectArchetypes_Archetypes_6_pcName[22].valueMode = 0;
    EffectArchetypes_Archetypes_6_pcName[23].name = "Cure Poison";
    EffectArchetypes_Archetypes_6_pcName[23].flags = 0;
    EffectArchetypes_Archetypes_6_pcName[23].castingType = 0;
    EffectArchetypes_Archetypes_6_pcName[23].delivery = 0;
    EffectArchetypes_Archetypes_6_pcName[23].actorValue = 0;
    EffectArchetypes_Archetypes_6_pcName[23].valueMode = 0;
    EffectArchetypes_Archetypes_6_pcName[24].name = "Concussion";
    EffectArchetypes_Archetypes_6_pcName[24].flags = 0;
    EffectArchetypes_Archetypes_6_pcName[24].castingType = 0;
    EffectArchetypes_Archetypes_6_pcName[24].delivery = 0;
    EffectArchetypes_Archetypes_6_pcName[24].actorValue = 0;
    EffectArchetypes_Archetypes_6_pcName[24].valueMode = 0;
    EffectArchetypes_Archetypes_6_pcName[25].name = "Stimpak";
    EffectArchetypes_Archetypes_6_pcName[25].flags = 0x9a;
    EffectArchetypes_Archetypes_6_pcName[25].castingType = 0;
    EffectArchetypes_Archetypes_6_pcName[25].delivery = 0;
    EffectArchetypes_Archetypes_6_pcName[25].actorValue = BSTSingletonImplicit_ActorValue_QInstance()[27];
    EffectArchetypes_Archetypes_6_pcName[25].valueMode = 0;
    EffectArchetypes_Archetypes_6_pcName[26].name = "Accum. Magnitude";
    EffectArchetypes_Archetypes_6_pcName[26].flags = 0x9a;
    EffectArchetypes_Archetypes_6_pcName[26].castingType = 0;
    EffectArchetypes_Archetypes_6_pcName[26].delivery = 0;
    EffectArchetypes_Archetypes_6_pcName[26].actorValue = 0;
    EffectArchetypes_Archetypes_6_pcName[26].valueMode = 0;
    EffectArchetypes_Archetypes_6_pcName[27].name = "Stagger";
    EffectArchetypes_Archetypes_6_pcName[27].flags = 0;
    EffectArchetypes_Archetypes_6_pcName[27].castingType = 0;
    EffectArchetypes_Archetypes_6_pcName[27].delivery = 0;
    EffectArchetypes_Archetypes_6_pcName[27].actorValue = 0;
    EffectArchetypes_Archetypes_6_pcName[27].valueMode = 0;
    EffectArchetypes_Archetypes_6_pcName[28].name = "Peak Value Modifier";
    EffectArchetypes_Archetypes_6_pcName[28].flags = 0x8e;
    EffectArchetypes_Archetypes_6_pcName[28].castingType = 0;
    EffectArchetypes_Archetypes_6_pcName[28].delivery = 0;
    EffectArchetypes_Archetypes_6_pcName[28].actorValue = 0;
    EffectArchetypes_Archetypes_6_pcName[28].valueMode = 4;
    EffectArchetypes_Archetypes_6_pcName[29].name = "Cloak";
    EffectArchetypes_Archetypes_6_pcName[29].flags = 4;
    EffectArchetypes_Archetypes_6_pcName[29].castingType = 0;
    EffectArchetypes_Archetypes_6_pcName[29].delivery = 0;
    EffectArchetypes_Archetypes_6_pcName[29].actorValue = 0;
    EffectArchetypes_Archetypes_6_pcName[29].valueMode = 0x19;
    EffectArchetypes_Archetypes_6_pcName[30].name = "";
    EffectArchetypes_Archetypes_6_pcName[30].flags = 0;
    EffectArchetypes_Archetypes_6_pcName[30].castingType = 0;
    EffectArchetypes_Archetypes_6_pcName[30].delivery = 0;
    EffectArchetypes_Archetypes_6_pcName[30].actorValue = 0;
    EffectArchetypes_Archetypes_6_pcName[30].valueMode = 0;
    EffectArchetypes_Archetypes_6_pcName[31].name = "Slow Time";
    EffectArchetypes_Archetypes_6_pcName[31].flags = 4;
    EffectArchetypes_Archetypes_6_pcName[31].castingType = 0;
    EffectArchetypes_Archetypes_6_pcName[31].delivery = 0;
    EffectArchetypes_Archetypes_6_pcName[31].actorValue = 0;
    EffectArchetypes_Archetypes_6_pcName[31].valueMode = 0x16;
    EffectArchetypes_Archetypes_6_pcName[32].name = "Rally";
    EffectArchetypes_Archetypes_6_pcName[32].flags = 2;
    EffectArchetypes_Archetypes_6_pcName[32].castingType = 0;
    EffectArchetypes_Archetypes_6_pcName[32].delivery = 0;
    EffectArchetypes_Archetypes_6_pcName[32].actorValue = BSTSingletonImplicit_ActorValue_QInstance()[19];
    EffectArchetypes_Archetypes_6_pcName[32].valueMode = 0;
    EffectArchetypes_Archetypes_6_pcName[33].name = "Enhance Weapon";
    EffectArchetypes_Archetypes_6_pcName[33].flags = 6;
    EffectArchetypes_Archetypes_6_pcName[33].castingType = 0;
    EffectArchetypes_Archetypes_6_pcName[33].delivery = 0;
    EffectArchetypes_Archetypes_6_pcName[33].actorValue = BSTSingletonImplicit_ActorValue_QInstance()[82];
    EffectArchetypes_Archetypes_6_pcName[33].valueMode = 0x18;
    EffectArchetypes_Archetypes_6_pcName[34].name = "Spawn Hazard";
    EffectArchetypes_Archetypes_6_pcName[34].flags = 4;
    EffectArchetypes_Archetypes_6_pcName[34].castingType = 0;
    EffectArchetypes_Archetypes_6_pcName[34].delivery = 0;
    EffectArchetypes_Archetypes_6_pcName[34].actorValue = 0;
    EffectArchetypes_Archetypes_6_pcName[34].valueMode = 0x34;
    EffectArchetypes_Archetypes_6_pcName[35].name = "Etherealize";
    EffectArchetypes_Archetypes_6_pcName[35].flags = 0;
    EffectArchetypes_Archetypes_6_pcName[35].castingType = 0;
    EffectArchetypes_Archetypes_6_pcName[35].delivery = 0;
    EffectArchetypes_Archetypes_6_pcName[35].actorValue = 0;
    EffectArchetypes_Archetypes_6_pcName[35].valueMode = 0;
    EffectArchetypes_Archetypes_6_pcName[36].name = "Banish";
    EffectArchetypes_Archetypes_6_pcName[36].flags = 2;
    EffectArchetypes_Archetypes_6_pcName[36].castingType = 0;
    EffectArchetypes_Archetypes_6_pcName[36].delivery = 0;
    EffectArchetypes_Archetypes_6_pcName[36].actorValue = BSTSingletonImplicit_ActorValue_QInstance()[19];
    EffectArchetypes_Archetypes_6_pcName[36].valueMode = 0;
    EffectArchetypes_Archetypes_6_pcName[37].name = "Spawn Scripted Ref";
    EffectArchetypes_Archetypes_6_pcName[37].flags = 0x44;
    EffectArchetypes_Archetypes_6_pcName[37].castingType = 0;
    EffectArchetypes_Archetypes_6_pcName[37].delivery = 0;
    EffectArchetypes_Archetypes_6_pcName[37].actorValue = 0;
    EffectArchetypes_Archetypes_6_pcName[37].valueMode = 0x16;
    EffectArchetypes_Archetypes_6_pcName[38].name = "Disguise";
    EffectArchetypes_Archetypes_6_pcName[38].flags = 0;
    EffectArchetypes_Archetypes_6_pcName[38].castingType = 0;
    EffectArchetypes_Archetypes_6_pcName[38].delivery = 0;
    EffectArchetypes_Archetypes_6_pcName[38].actorValue = 0;
    EffectArchetypes_Archetypes_6_pcName[38].valueMode = 0;
    EffectArchetypes_Archetypes_6_pcName[39].name = "Damage";
    EffectArchetypes_Archetypes_6_pcName[39].flags = 4;
    EffectArchetypes_Archetypes_6_pcName[39].castingType = 5;
    EffectArchetypes_Archetypes_6_pcName[39].delivery = 0;
    EffectArchetypes_Archetypes_6_pcName[39].actorValue = 0;
    EffectArchetypes_Archetypes_6_pcName[39].valueMode = 0xc;
    EffectArchetypes_Archetypes_6_pcName[40].name = "Immunity";
    EffectArchetypes_Archetypes_6_pcName[40].flags = 4;
    EffectArchetypes_Archetypes_6_pcName[40].castingType = 2;
    EffectArchetypes_Archetypes_6_pcName[40].delivery = 5;
    EffectArchetypes_Archetypes_6_pcName[40].actorValue = 0;
    EffectArchetypes_Archetypes_6_pcName[40].valueMode = 0xc;
    EffectArchetypes_Archetypes_6_pcName[41].name = "Permanent Reanimate";
    EffectArchetypes_Archetypes_6_pcName[41].flags = 0x80;
    EffectArchetypes_Archetypes_6_pcName[41].castingType = 0;
    EffectArchetypes_Archetypes_6_pcName[41].delivery = 0;
    EffectArchetypes_Archetypes_6_pcName[41].actorValue = 0;
    EffectArchetypes_Archetypes_6_pcName[41].valueMode = 0;
    EffectArchetypes_Archetypes_6_pcName[42].name = "Jetpack";
    EffectArchetypes_Archetypes_6_pcName[42].flags = 2;
    EffectArchetypes_Archetypes_6_pcName[42].castingType = 0x204;
    EffectArchetypes_Archetypes_6_pcName[42].delivery = 0;
    EffectArchetypes_Archetypes_6_pcName[42].actorValue = 0;
    EffectArchetypes_Archetypes_6_pcName[42].valueMode = 0;
    EffectArchetypes_Archetypes_6_pcName[43].name = "Chameleon";
    EffectArchetypes_Archetypes_6_pcName[43].flags = 0x22;
    EffectArchetypes_Archetypes_6_pcName[43].castingType = 0;
    EffectArchetypes_Archetypes_6_pcName[43].delivery = 0;
    EffectArchetypes_Archetypes_6_pcName[43].actorValue = BSTSingletonImplicit_ActorValue_QInstance()[33];
    EffectArchetypes_Archetypes_6_pcName[43].valueMode = 0;
}
}   // namespace ns_init_EffectArchetypes_Archetypes

// @f4 0x1429a3880  shared/magic/EffectArchetype.cpp:149
namespace ns_init_EffectArchetypes_StatusHandler {
void MainStatus_RegisterForStageEvents(void* object);
void atexit_atonexit(void (*callback)());
void atexit_EffectArchetypes_StatusHandler();
extern uint64_t EffectArchetypes_StatusHandler;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_EffectArchetypes_StatusHandler() {
    MainStatus_RegisterForStageEvents(&EffectArchetypes_StatusHandler);
    atexit_atonexit(atexit_EffectArchetypes_StatusHandler);
}
}   // namespace ns_init_EffectArchetypes_StatusHandler

// @f4 0x142b52b30
namespace ns_atexit_EffectArchetypes_StatusHandler {
extern void* EffectArchetypes_StatusHandler;
extern void* EffectArchetypes_MainStatusHandler_vftable[];
extern void* BSTEventSink_MainStatus_StageEvent_vftable[];
void MainStatus_UnregisterForStageEvents(void* apThis);

void atexit_EffectArchetypes_StatusHandler()
{
	EffectArchetypes_StatusHandler = EffectArchetypes_MainStatusHandler_vftable;
	MainStatus_UnregisterForStageEvents(&EffectArchetypes_StatusHandler);
	EffectArchetypes_StatusHandler = BSTEventSink_MainStatus_StageEvent_vftable;
}
}   // namespace ns_atexit_EffectArchetypes_StatusHandler
