// Functions of game/magic/CommandEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include <windows.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "NiRefObject.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/HandleManager.h"
#include "types/BGSLoadFormBuffer.h"

// @f4 0x140c57f40  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CommandEffect_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool CommandEffect_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CommandEffect_lambda_3917b636_operator_call

// @f4 0x140c57f90  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CommandEffect_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CommandEffect_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_CommandEffect_lambda_4b841932_operator_call

// @f4 0x140c57fe0  game/magic/CommandEffect.cpp:34
namespace ns_CommandEffect_ctor {
struct CommandEffect
{
	void** pVtable;
	char pad08[0x90];
	volatile unsigned int uiValue;
};
extern void* CommandEffect_vftable[];
void ActiveEffect_ctor(CommandEffect* apThis);

CommandEffect* CommandEffect_ctor(CommandEffect* apThis)
{
	ActiveEffect_ctor(apThis);
	apThis->pVtable = CommandEffect_vftable;
	apThis->uiValue = 0;
	return apThis;
}
}   // namespace ns_CommandEffect_ctor

// @f4 0x140c58020  game/magic/CommandEffect.cpp:39
namespace ns_CommandEffect_dtor {
extern void* CommandEffect_vftable[];
void ActiveEffect_ClearTarget(void* apThis);
void ActiveEffect_dtor(void* apThis);

void CommandEffect_dtor(void** apThis)
{
	*apThis = CommandEffect_vftable;
	ActiveEffect_ClearTarget(apThis);
	ActiveEffect_dtor(apThis);
}
}   // namespace ns_CommandEffect_dtor

// @f4 0x140c58140  game/magic/CommandEffect.cpp:66
namespace ns_CommandEffect_OnAdd {
template <int A, int B> class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    uint32_t uiHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> > class BSPointerHandle
{
public:
    BSPointerHandle() {}
    H handle;
};

class Actor
{
public:
    char pad0[0x28];
    uint32_t uiRefCount;
};


template <class T, class M> class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);
};

extern uint32_t BSUntypedPointerHandle_21_5_hNull;

class MagicTarget
{
public:
    Actor* GetTargetAsActor();
};

class ActiveEffect
{
public:
    virtual void OnAdd(MagicTarget* apOriginalTarget);
};

class CommandEffect : public ActiveEffect
{
public:
    virtual void OnAdd(MagicTarget* apOriginalTarget);

    char pad8[0x98 - 8];
    BSPointerHandle<Actor> hCommandedActor;
};

// src: PC_PDB_2019 0x140c58140
void CommandEffect::OnAdd(MagicTarget* apOriginalTarget)
{
    Actor* pActor = apOriginalTarget->GetTargetAsActor();
    uint32_t uiHandle;
    if (pActor && (pActor->uiRefCount & 0x3FF) == 0)
        uiHandle = BSUntypedPointerHandle_21_5_hNull;
    else
    {
        BSPointerHandle<Actor> h = BSPointerHandleManagerInterface<Actor, HandleManager>::CreateHandle(pActor);
        uiHandle = h.handle.uiHandle;
    }
    hCommandedActor.handle.uiHandle = uiHandle;
    ActiveEffect::OnAdd(apOriginalTarget);
}
}   // namespace ns_CommandEffect_OnAdd

// @f4 0x140c581a0  game/magic/CommandEffect.cpp:175
namespace ns_CommandEffect_GetVisualsTarget {
struct Object
{
    uint8_t unknown000[8];
};

struct CommandEffect
{
    uint8_t unknown000[0x98];
    Object hCommandedActor;
};

struct NiRefObject
{
    virtual void unknown000();
    virtual void DeleteThis();
    long m_uiRefCount;
};

struct TESObjectREFR
{
    uint8_t unknown000[0x20];
    NiRefObject counted;
};

void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(Object* object, TESObjectREFR** result);

TESObjectREFR* CommandEffect_GetVisualsTarget(CommandEffect* container)
{
    TESObjectREFR* reference = NULL;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(&container->hCommandedActor, &reference);
    if (reference != NULL)
    {
        NiRefObject* counted = &reference->counted;
        long newCount = _InterlockedDecrement(&counted->m_uiRefCount);
        if ((newCount & 0x3ff) == 0)
            counted->DeleteThis();
    }
    return reference;
}
}   // namespace ns_CommandEffect_GetVisualsTarget

// @f4 0x140c58310  game/magic/CommandEffect.cpp:142
namespace ns_CommandEffect_SaveGame {
// src: modding community (BSHandleRefObject: reference count in the low 10 bits at +8, DeleteThis is vtable slot 1)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long handleRefCount;  // 08
};

// src: modding community (TESObjectREFR: its BSHandleRefObject base at +0x20)
struct CommandedReference {
    uint8_t unk00[0x20];
    NiRefObject handleRef;  // 20
};

// src: modding community (an NiPointer to a reference; released by hand below)
struct CommandedReferencePointer {
    CommandedReference* object;
};

// src: modding community (ObjectRefHandle: a 32-bit handle to a reference)
struct CommandRefHandle {
    uint32_t value;

    CommandRefHandle(const CommandRefHandle& other) : value(other.value) {}
};

class CommandSaveBuffer;
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(const CommandRefHandle& handle, CommandedReferencePointer& reference) throw();  // looks the handle up
void BGSSaveGameBuffer_SaveFormID_TESForm(CommandSaveBuffer* buffer, CommandedReference* reference, int unk) throw();      // writes a reference

// src: RTTI (.?AVCommandEffect@@, an ActiveEffect); the commanded reference's handle at +0x98
struct CommandEffect {
    uint8_t unk00[0x98];
    CommandRefHandle hCommandedActor;  // 98
};

void ActiveEffect_SaveGame(CommandEffect* effect, CommandSaveBuffer* buffer);  // ActiveEffect's save

// src: RTTI (slot 11 of CommandEffect's vtable); the function's name is not known. Writes the commanded reference
// (looked up from its handle), then saves the base effect.
void CommandEffect_SaveGame(CommandEffect* effect, CommandSaveBuffer* apSaveGameBuffer)
{
    {
        CommandedReferencePointer commanded;
        commanded.object = 0;
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(CommandRefHandle(effect->hCommandedActor), commanded);
        CommandedReference* reference = commanded.object;
        BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, reference, 0);
        // the NiPointer's release
        if (reference) {
            NiRefObject* ref = &reference->handleRef;
            if ((_InterlockedDecrement(&ref->handleRefCount) & 0x3FF) == 0) {
                ref->DeleteThis();
            }
        }
    }
    ActiveEffect_SaveGame(effect, apSaveGameBuffer);
}
}   // namespace ns_CommandEffect_SaveGame

// @f4 0x140c583a0  game/magic/CommandEffect.cpp:151
void BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(void*, char*);
void ActiveEffect_LoadGame(char*, void*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void CommandEffect_LoadGame(char* self, void* apLoadGameBuffer)
{
    BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(apLoadGameBuffer, (self + 0x98));
    ActiveEffect_LoadGame(self, apLoadGameBuffer);
}

// @f4 0x140c583e0  game/magic/CommandEffect.cpp:159
namespace ns_CommandEffect_FinishLoadGame {
struct CommandEffect;
struct Object2;
struct NiRefObject;
struct Object4;
struct Object5;

struct CommandEffect
{
    uint8_t pad0[0x38];
    int hCaster_iBits; // +0x38
    uint8_t pad3c[0x5c];
    unsigned char m98; // +0x98
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct NiRefObject
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};

struct Object4
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object5
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};


void* BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(void*, void*);
void* BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(void*, void*);
void* ActiveEffect_FinishLoadGame(void*, void*);
void* Actor_InitCommandedActor(void*, void*, void*);

void CommandEffect_FinishLoadGame(CommandEffect* apThis, BGSLoadFormBuffer* apLoadGameBuffer)
{
    void* spcommanded;
    void* spcaster;
    int tmp3;
    spcommanded = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&apThis->m98, &spcommanded);
    tmp3 = apThis->hCaster_iBits;
    spcaster = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(&tmp3, &spcaster);
    void* value7 = spcommanded;
    Object2* value8 = (Object2*)spcaster;
    if ((spcommanded != 0 && spcaster != 0) && spcommanded != spcaster)
    {
        void* value4 = spcommanded;
        void* value5 = spcaster;
        Actor_InitCommandedActor(spcommanded, spcaster, apThis);
        value7 = value4;
        value8 = (Object2*)value5;
    }
    ActiveEffect_FinishLoadGame(apThis, apLoadGameBuffer);
    Object4* value13 = (Object4*)value7;
    if (value8 != 0)
    {
        NiRefObject* sub = (NiRefObject*)&value8->m20;
        long result5 = _InterlockedDecrement((long*)&sub->m_uiRefCount);
        if (((result5) & 0x3ff) == 0)
        {
            sub->DeleteThis();
        }
        value13 = (Object4*)spcommanded;
    }
    int value17 = -1;
    if (value13 != 0)
    {
        Object5* sub2 = (Object5*)&value13->m20;
        long result7 = _InterlockedDecrement((long*)&sub2->m_uiRefCount);
        if (((result7) & 0x3ff) == 0)
        {
            sub2->DeleteThis();
        }
        value17 = result7;
    }
}
}   // namespace ns_CommandEffect_FinishLoadGame

// @f4 0x140c58650  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CommandEffect_lambda_524e1ab6_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool CommandEffect_lambda_524e1ab6_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CommandEffect_lambda_524e1ab6_operator_call

// @f4 0x140c586d0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CommandEffect_lambda_f9e649fa_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool CommandEffect_lambda_f9e649fa_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CommandEffect_lambda_f9e649fa_operator_call

// @f4 0x140c58760  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CommandEffect_lambda_4ee014d3_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool CommandEffect_lambda_4ee014d3_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CommandEffect_lambda_4ee014d3_operator_call

// @f4 0x140c58780  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool CommandEffect_lambda_4ee014d3_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, apArg);
	return true;
}

// @f4 0x140c587d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CommandEffect_lambda_ee3b429f_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CommandEffect_lambda_ee3b429f_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_CommandEffect_lambda_ee3b429f_operator_call

// @f4 0x140c58820  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CommandEffect_lambda_ee3b429f_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CommandEffect_lambda_ee3b429f_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_CommandEffect_lambda_ee3b429f_helper_func_cdecl

// @f4 0x140c58890
namespace ns_CommandEffect_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct CommandEffect
{
	void** pVtable;
};
extern void* CommandEffect_vftable[];
void ActiveEffect_ClearTarget(CommandEffect* apThis);
void ActiveEffect_dtor(CommandEffect* apThis);

CommandEffect* CommandEffect_scalar_deleting_dtor(CommandEffect* apThis, unsigned int auiFlags)
{
	apThis->pVtable = CommandEffect_vftable;
	ActiveEffect_ClearTarget(apThis);
	ActiveEffect_dtor(apThis);
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_CommandEffect_scalar_deleting_dtor

// @f4 0x142a94b20  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CommandEffect {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CommandEffect();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CommandEffect() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CommandEffect);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CommandEffect

// @f4 0x142a94b50  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CommandEffect()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a94b60  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CommandEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CommandEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CommandEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CommandEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CommandEffect

// @f4 0x142a94b70  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CommandEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CommandEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CommandEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CommandEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CommandEffect

// @f4 0x142a94b80  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CommandEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CommandEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CommandEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CommandEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CommandEffect

// @f4 0x142a94b90  bscore/bscoremath.h:47
extern float DEG_1_CommandEffect;
extern float real_41700000;
extern float DEG_15_CommandEffect;

void init_DEG_15_CommandEffect()
{
	DEG_15_CommandEffect = real_41700000 * DEG_1_CommandEffect;
}

// @f4 0x142a94bb0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_CommandEffect {
extern float DEG_TO_RAD_CommandEffect;
extern float DEG_1_CommandEffect;

void init_DEG_1_CommandEffect()
{
    DEG_1_CommandEffect = DEG_TO_RAD_CommandEffect;
}
}   // namespace ns_init_DEG_1_CommandEffect

// @f4 0x142a94bd0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_CommandEffect[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CommandEffect()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CommandEffect, 0);
}

// @f4 0x142a94be0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_CommandEffect {
extern float fHk2BSScaleSC_CommandEffect;
extern float fBS2HkScaleSC_CommandEffect;

float init_bhkConvert_fBS2HkScaleSC_CommandEffect()
{
    fBS2HkScaleSC_CommandEffect = 1.0f / fHk2BSScaleSC_CommandEffect;
    return 1.0f / fHk2BSScaleSC_CommandEffect;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CommandEffect

// @f4 0x142a94c00  bspathfinding/MovementDefines.h:247
extern float DEG_15_CommandEffect;
extern float fMaxAngleToConsiderForwardC_CommandEffect;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CommandEffect()
{
    fMaxAngleToConsiderForwardC_CommandEffect = DEG_15_CommandEffect;
}

// @f4 0x142a94c20  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_CommandEffect {
extern float DEG_1_CommandEffect;
extern float fSmallAngleS_CommandEffect;

void init_Movement_Constants_fSmallAngleS_CommandEffect()
{
    fSmallAngleS_CommandEffect = DEG_1_CommandEffect;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CommandEffect

// @f4 0x142a94c40  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CommandEffect {
extern float DEG_1_CommandEffect;
extern float fSmallAngleSpeedS_CommandEffect;

void init_Movement_Constants_fSmallAngleSpeedS_CommandEffect()
{
    fSmallAngleSpeedS_CommandEffect = DEG_1_CommandEffect;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CommandEffect

// @f4 0x142a94c60  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_CommandEffect {
extern float fBS2HkScaleSC_CommandEffect;
extern float vBS2HkScaleSC_CommandEffect;
extern float vBS2HkScaleSC_m128_f32_1_CommandEffect;
extern float vBS2HkScaleSC_m128_f32_2_CommandEffect;

void init_bhkConvert_vBS2HkScaleSC_CommandEffect()
{
	vBS2HkScaleSC_CommandEffect = fBS2HkScaleSC_CommandEffect;
	vBS2HkScaleSC_m128_f32_1_CommandEffect = fBS2HkScaleSC_CommandEffect;
	vBS2HkScaleSC_m128_f32_2_CommandEffect = fBS2HkScaleSC_CommandEffect;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CommandEffect

// @f4 0x142a94c90  bshavok/bhkconvert.h:55
extern float fHk2BSScaleSC_CommandEffect;
extern float vHk2BSScaleSC_CommandEffect;
extern float vHk2BSScaleSC_m128_f32_1_CommandEffect;
extern float vHk2BSScaleSC_m128_f32_2_CommandEffect;

void init_bhkConvert_vHk2BSScaleSC_CommandEffect()
{
	vHk2BSScaleSC_CommandEffect = fHk2BSScaleSC_CommandEffect;
	vHk2BSScaleSC_m128_f32_1_CommandEffect = fHk2BSScaleSC_CommandEffect;
	vHk2BSScaleSC_m128_f32_2_CommandEffect = fHk2BSScaleSC_CommandEffect;
}

// @f4 0x142bd4ae0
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

// @f4 0x142bd4b40
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CommandEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CommandEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CommandEffect

// @f4 0x142bd4b50
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CommandEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CommandEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CommandEffect

// @f4 0x142bd4b60
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CommandEffect()
{
}
