// Functions of game/ai/movement/CharacterCollisionHandler in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <atomic>
#include <intrin.h>
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/ManagedObject.h"

// @f4 0x140f24450  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CharacterCollisionHandler_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool CharacterCollisionHandler_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CharacterCollisionHandler_lambda_3917b636_operator_call

// @f4 0x140f244a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CharacterCollisionHandler_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CharacterCollisionHandler_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_CharacterCollisionHandler_lambda_4b841932_operator_call

// @f4 0x140f244f0  game/ai/movement/CharacterCollisionHandler.cpp:28
namespace ns_CharacterCollisionHandler_ctor {
extern const void* const bhkCharacterCollisionHandler_vftable[];
extern const void* const CharacterCollisionHandler_vftable[];

// src: RTTI
struct CharacterCollisionHandler
{
    const void* const* vtable;
    uint8_t unk08;
    uint8_t unk09;
    uint8_t bSendMessages;
};

extern CharacterCollisionHandler* BSTSingletonExplicit_pInstanceS_bhkCharacterCollisionHandler;
extern CharacterCollisionHandler* BSTSingletonSDMBase_pinstanceS_CharacterCollisionHandler;

CharacterCollisionHandler* CharacterCollisionHandler_ctor(CharacterCollisionHandler* object)
{
    uint8_t* first = &object->unk08;
    BSTSingletonExplicit_pInstanceS_bhkCharacterCollisionHandler = first ? (CharacterCollisionHandler*)(first - 8) : 0;
    object->vtable = bhkCharacterCollisionHandler_vftable;

    uint8_t* second = &object->unk09;
    BSTSingletonSDMBase_pinstanceS_CharacterCollisionHandler = second ? (CharacterCollisionHandler*)(second - 9) : 0;
    object->bSendMessages = 1;
    object->vtable = CharacterCollisionHandler_vftable;
    return object;
}
}   // namespace ns_CharacterCollisionHandler_ctor

// @f4 0x140f24560  game/ai/movement/CharacterCollisionHandler.cpp:34
namespace ns_CharacterCollisionHandler_dtor {
struct CharacterCollisionHandler;

struct CharacterCollisionHandler
{
	void** pVtable;
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_CharacterCollisionHandler;
extern unsigned __int64 BSTSingletonExplicit_pInstanceS_bhkCharacterCollisionHandler;
extern void* bhkCharacterCollisionHandler_vftable[];

void CharacterCollisionHandler_dtor(CharacterCollisionHandler* apThis)
{
	BSTSingletonSDMBase_pinstanceS_CharacterCollisionHandler = 0;
	apThis->pVtable = bhkCharacterCollisionHandler_vftable;
	BSTSingletonExplicit_pInstanceS_bhkCharacterCollisionHandler = 0;
}
}   // namespace ns_CharacterCollisionHandler_dtor

// @f4 0x140f24730  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CharacterCollisionHandler_lambda_be5a35c2_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool CharacterCollisionHandler_lambda_be5a35c2_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CharacterCollisionHandler_lambda_be5a35c2_operator_call

// @f4 0x140f247b0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CharacterCollisionHandler_lambda_9f2e6169_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool CharacterCollisionHandler_lambda_9f2e6169_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CharacterCollisionHandler_lambda_9f2e6169_operator_call

// @f4 0x140f24840  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CharacterCollisionHandler_lambda_5c8dcedd_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool CharacterCollisionHandler_lambda_5c8dcedd_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CharacterCollisionHandler_lambda_5c8dcedd_operator_call

// @f4 0x140f24860  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CharacterCollisionHandler_lambda_5c8dcedd_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool CharacterCollisionHandler_lambda_5c8dcedd_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CharacterCollisionHandler_lambda_5c8dcedd_helper_func_cdecl

// @f4 0x140f248b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CharacterCollisionHandler_lambda_96ac7c3f_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CharacterCollisionHandler_lambda_96ac7c3f_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_CharacterCollisionHandler_lambda_96ac7c3f_operator_call

// @f4 0x140f24900  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CharacterCollisionHandler_lambda_96ac7c3f_helper_func_cdecl(ManagedObject* const& object)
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

// @f4 0x140f24b00
namespace ns_CharacterCollisionHandler_scalar_deleting_dtor {
struct CharacterCollisionHandler;

struct CharacterCollisionHandler
{
    void* m0; // +0x0
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char bhkCharacterCollisionHandler_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_CharacterCollisionHandler;
extern void* BSTSingletonExplicit_pInstanceS_bhkCharacterCollisionHandler;
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* CharacterCollisionHandler_scalar_deleting_dtor(CharacterCollisionHandler* apArg1, unsigned char apArg2)
{
    BSTSingletonSDMBase_pinstanceS_CharacterCollisionHandler = 0;
    apArg1->m0 = bhkCharacterCollisionHandler_vftable;
    BSTSingletonExplicit_pInstanceS_bhkCharacterCollisionHandler = 0;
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
}   // namespace ns_CharacterCollisionHandler_scalar_deleting_dtor

// @f4 0x140f24b60
namespace ns_bhkCharacterCollisionHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

extern char bhkCharacterCollisionHandler_vftable[];
extern char* BSTSingletonExplicit_pInstanceS_bhkCharacterCollisionHandler;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* bhkCharacterCollisionHandler_scalar_deleting_dtor(char* arg0, uint8_t arg1)
{
    *reinterpret_cast<char**>(arg0) = bhkCharacterCollisionHandler_vftable;
    BSTSingletonExplicit_pInstanceS_bhkCharacterCollisionHandler = 0;
    if ((arg1 & 1) != 0) {
        int value1 = MemoryManager_Instance_uiinitFence;
        if (value1 != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(arg0, false);
    }
    return arg0;
}
}   // namespace ns_bhkCharacterCollisionHandler_scalar_deleting_dtor

// @f4 0x142aae420  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CharacterCollisionHandler {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CharacterCollisionHandler();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CharacterCollisionHandler() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CharacterCollisionHandler);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CharacterCollisionHandler

// @f4 0x142aae450  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CharacterCollisionHandler()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142aae460  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CharacterCollisionHandler {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CharacterCollisionHandler();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CharacterCollisionHandler()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CharacterCollisionHandler);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CharacterCollisionHandler

// @f4 0x142aae470  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CharacterCollisionHandler {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CharacterCollisionHandler();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CharacterCollisionHandler()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CharacterCollisionHandler);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CharacterCollisionHandler

// @f4 0x142aae480  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CharacterCollisionHandler {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CharacterCollisionHandler();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CharacterCollisionHandler()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CharacterCollisionHandler);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CharacterCollisionHandler

// @f4 0x142aae490  bscore/bscoremath.h:47
namespace ns_init_DEG_15_CharacterCollisionHandler {
extern float DEG_1_CharacterCollisionHandler;
extern float real_41700000;
extern float DEG_15_CharacterCollisionHandler;

void init_DEG_15_CharacterCollisionHandler()
{
	DEG_15_CharacterCollisionHandler = real_41700000 * DEG_1_CharacterCollisionHandler;
}
}   // namespace ns_init_DEG_15_CharacterCollisionHandler

// @f4 0x142aae4b0  bscore/bscoremath.h:44
extern float DEG_TO_RAD_CharacterCollisionHandler;
extern float DEG_1_CharacterCollisionHandler;

void init_DEG_1_CharacterCollisionHandler()
{
    DEG_1_CharacterCollisionHandler = DEG_TO_RAD_CharacterCollisionHandler;
}

// @f4 0x142aae4d0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_CharacterCollisionHandler[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CharacterCollisionHandler()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CharacterCollisionHandler, 0);
}

// @f4 0x142aae4e0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_CharacterCollisionHandler {
extern float fHk2BSScaleSC_CharacterCollisionHandler;
extern float fBS2HkScaleSC_CharacterCollisionHandler;

float init_bhkConvert_fBS2HkScaleSC_CharacterCollisionHandler()
{
    fBS2HkScaleSC_CharacterCollisionHandler = 1.0f / fHk2BSScaleSC_CharacterCollisionHandler;
    return 1.0f / fHk2BSScaleSC_CharacterCollisionHandler;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CharacterCollisionHandler

// @f4 0x142aae500  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CharacterCollisionHandler {
extern float DEG_15_CharacterCollisionHandler;
extern float fMaxAngleToConsiderForwardC_CharacterCollisionHandler;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CharacterCollisionHandler()
{
    fMaxAngleToConsiderForwardC_CharacterCollisionHandler = DEG_15_CharacterCollisionHandler;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CharacterCollisionHandler

// @f4 0x142aae520  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_CharacterCollisionHandler {
extern float DEG_1_CharacterCollisionHandler;
extern float fSmallAngleS_CharacterCollisionHandler;

void init_Movement_Constants_fSmallAngleS_CharacterCollisionHandler()
{
    fSmallAngleS_CharacterCollisionHandler = DEG_1_CharacterCollisionHandler;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CharacterCollisionHandler

// @f4 0x142aae540  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CharacterCollisionHandler {
extern float DEG_1_CharacterCollisionHandler;
extern float fSmallAngleSpeedS_CharacterCollisionHandler;

void init_Movement_Constants_fSmallAngleSpeedS_CharacterCollisionHandler()
{
    fSmallAngleSpeedS_CharacterCollisionHandler = DEG_1_CharacterCollisionHandler;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CharacterCollisionHandler

// @f4 0x142aae560  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_CharacterCollisionHandler {
extern float fBS2HkScaleSC_CharacterCollisionHandler;
extern float vBS2HkScaleSC_CharacterCollisionHandler;
extern float vBS2HkScaleSC_m128_f32_1_CharacterCollisionHandler;
extern float vBS2HkScaleSC_m128_f32_2_CharacterCollisionHandler;

void init_bhkConvert_vBS2HkScaleSC_CharacterCollisionHandler()
{
	vBS2HkScaleSC_CharacterCollisionHandler = fBS2HkScaleSC_CharacterCollisionHandler;
	vBS2HkScaleSC_m128_f32_1_CharacterCollisionHandler = fBS2HkScaleSC_CharacterCollisionHandler;
	vBS2HkScaleSC_m128_f32_2_CharacterCollisionHandler = fBS2HkScaleSC_CharacterCollisionHandler;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CharacterCollisionHandler

// @f4 0x142aae590  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_CharacterCollisionHandler {
extern float fHk2BSScaleSC_CharacterCollisionHandler;
extern float vHk2BSScaleSC_CharacterCollisionHandler;
extern float vHk2BSScaleSC_m128_f32_1_CharacterCollisionHandler;
extern float vHk2BSScaleSC_m128_f32_2_CharacterCollisionHandler;

void init_bhkConvert_vHk2BSScaleSC_CharacterCollisionHandler()
{
	vHk2BSScaleSC_CharacterCollisionHandler = fHk2BSScaleSC_CharacterCollisionHandler;
	vHk2BSScaleSC_m128_f32_1_CharacterCollisionHandler = fHk2BSScaleSC_CharacterCollisionHandler;
	vHk2BSScaleSC_m128_f32_2_CharacterCollisionHandler = fHk2BSScaleSC_CharacterCollisionHandler;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CharacterCollisionHandler

// @f4 0x142be4f30
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CharacterCollisionHandler()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}

// @f4 0x142be4f90
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CharacterCollisionHandler {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CharacterCollisionHandler()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CharacterCollisionHandler

// @f4 0x142be4fa0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CharacterCollisionHandler {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CharacterCollisionHandler()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CharacterCollisionHandler

// @f4 0x142be4fb0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CharacterCollisionHandler {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CharacterCollisionHandler()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CharacterCollisionHandler
