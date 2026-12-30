// Functions of game/ai/combat/CombatDefs in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "Actor.h"
#include "BSPointerHandle.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "shared/EntryManager.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/RegistryHost.h"
#include "shared/RegistryKey.h"
#include "types/BGSLoadGameBuffer.h"
#include "shared/CombatRange.h"

// @f4 0x1408aa9b0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatDefs_lambda_3917b636_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BSModelDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool CombatDefs_lambda_3917b636_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_CombatDefs_lambda_3917b636_operator_call

// @f4 0x1408aaa00  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatDefs_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool CombatDefs_lambda_4b841932_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_CombatDefs_lambda_4b841932_operator_call

// @f4 0x1408aaa50  game/ai/combat/CombatDefs.cpp:52
namespace ns_CombatRange_SaveGame {
struct BGSSaveGameBuffer {
    void* vtable;
    char* Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
};

struct CombatRange {
    float fMinRange;
    float fMaxRange;
    void SaveGame(BGSSaveGameBuffer* buffer);
};

void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer* buffer, uint32_t newSize);

void CombatRange::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer)
{
    uint32_t newPosition = apSaveGameBuffer->iBufferPosition + 4;
    float x = fMinRange;
    if (newPosition > apSaveGameBuffer->iBufferSize)
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, newPosition);
    *reinterpret_cast<float*>(apSaveGameBuffer->Buffer + apSaveGameBuffer->iBufferPosition) = x;
    apSaveGameBuffer->iBufferPosition = newPosition;

    newPosition += 4;
    float y = fMaxRange;
    if (newPosition > apSaveGameBuffer->iBufferSize)
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, newPosition);
    *reinterpret_cast<float*>(apSaveGameBuffer->Buffer + apSaveGameBuffer->iBufferPosition) = y;
    apSaveGameBuffer->iBufferPosition = newPosition;
}
}   // namespace ns_CombatRange_SaveGame

// @f4 0x1408aaae0  game/ai/combat/CombatDefs.cpp:60

void BGSLoadGameBuffer_LoadDataEndian(void* stream, void* data, uint32_t size, uint32_t count);  // writes the data

// src: reasoned name (one instance of a save template). Writes both 4-byte values to the stream.
void CombatRange::LoadGame(BGSLoadGameBuffer* stream)
{
    BGSLoadGameBuffer_LoadDataEndian(stream, &fMinRange, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(stream, &fMaxRange, 4, 4);
}

// @f4 0x1408aacc0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatDefs_lambda_acce4c98_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool CombatDefs_lambda_acce4c98_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_CombatDefs_lambda_acce4c98_operator_call

// @f4 0x1408aad40  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatDefs_lambda_14119b38_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool CombatDefs_lambda_14119b38_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_CombatDefs_lambda_14119b38_operator_call

// @f4 0x1408aadd0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatDefs_lambda_28eb6bba_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool CombatDefs_lambda_28eb6bba_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatDefs_lambda_28eb6bba_operator_call

// @f4 0x1408aadf0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatDefs_lambda_28eb6bba_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool CombatDefs_lambda_28eb6bba_helper_func_cdecl(void* aHandle) {
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatDefs_lambda_28eb6bba_helper_func_cdecl

// @f4 0x1408aae40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatDefs_lambda_1b5d0ce5_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatDefs_lambda_1b5d0ce5_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_CombatDefs_lambda_1b5d0ce5_operator_call

// @f4 0x1408aae90  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatDefs_lambda_1b5d0ce5_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatDefs_lambda_1b5d0ce5_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_CombatDefs_lambda_1b5d0ce5_helper_func_cdecl

// @f4 0x1408aafe0  game/ai/combat/CombatDefs.cpp:35
namespace ns_CombatFlagsT_char_LoadGame {
void BGSLoadGameBuffer_LoadDataEndian(void*, void*, int, int);

void CombatFlagsT_char_LoadGame(void* apArg1, void* apLoadGameBuffer)
{
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, apArg1, 1, 1);
}
}   // namespace ns_CombatFlagsT_char_LoadGame

// @f4 0x1408ab000  game/ai/combat/CombatDefs.cpp:35
namespace ns_CombatFlagsT_short_LoadGame {
void BGSLoadGameBuffer_LoadDataEndian(void*, void*, int, int);

void CombatFlagsT_short_LoadGame(void* apArg1, void* apLoadGameBuffer)
{
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, apArg1, 2, 2);
}
}   // namespace ns_CombatFlagsT_short_LoadGame

// @f4 0x1408ab020  game/ai/combat/CombatDefs.cpp:35
class DataStream;

// Reads size bytes with the given alignment from the stream into the buffer.
void BGSLoadGameBuffer_LoadDataEndian(DataStream* stream, void* buffer, uint32_t size, uint32_t alignment);

// src: reasoned name (one instance of a typed read). Reads a 4-byte value from the stream.
void CombatFlagsT_int_LoadGame(uint32_t* value, DataStream* stream)
{
    BGSLoadGameBuffer_LoadDataEndian(stream, value, 4, 4);
}

// @f4 0x1408ab040  game/ai/combat/CombatDefs.h:43
// src: reasoned name. An object with a uint16_t field at +0x0.
struct FieldHolder_u16_0 {
    uint16_t field;  // 0
};

// src: reasoned name (one instance of a field getter). Returns the field.
uint16_t CombatFlagsT_short_QFlags(const FieldHolder_u16_0* holder)
{
    return holder->field;
}

// @f4 0x1408ab050  game/ai/combat/CombatDefs.h:43
// src: reasoned name. An object with a uint32_t field at +0x0.
struct FieldHolder_u32_0 {
    uint32_t field;  // 0
};

// src: reasoned name (one instance of a field getter). Returns the field.
uint32_t CombatFlagsT_int_QFlags(const FieldHolder_u32_0* holder)
{
    return holder->field;
}

// @f4 0x1408ab060  game/ai/combat/CombatDefs.cpp:27
namespace ns_CombatFlagsT_char_SaveGame {
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t count);

struct BGSSaveGameBuffer {
    uint64_t unk00;
    uint8_t* Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
};

extern "C" void CombatFlagsT_char_SaveGame(uint8_t* value, BGSSaveGameBuffer* apSaveGameBuffer)
{
    uint32_t index = apSaveGameBuffer->iBufferPosition;
    uint8_t byte = *value;
    ++index;
    if (index > apSaveGameBuffer->iBufferSize) {
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, index);
    }
    apSaveGameBuffer->Buffer[apSaveGameBuffer->iBufferPosition] = byte;
    apSaveGameBuffer->iBufferPosition = index;
}
}   // namespace ns_CombatFlagsT_char_SaveGame

// @f4 0x1408ab0b0  game/ai/combat/CombatDefs.cpp:27
namespace ns_CombatFlagsT_short_SaveGame {
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t size);

struct BGSSaveGameBuffer {
    uint64_t unk00;
    uint8_t* Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
};

extern "C" void CombatFlagsT_short_SaveGame(uint16_t* value, BGSSaveGameBuffer* apSaveGameBuffer)
{
    uint32_t newSize = apSaveGameBuffer->iBufferPosition + 2;
    uint16_t v = *value;
    if (newSize > apSaveGameBuffer->iBufferSize) {
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, newSize);
    }
    uint32_t pos = apSaveGameBuffer->iBufferPosition;
    uint8_t* data = apSaveGameBuffer->Buffer;
    *reinterpret_cast<uint16_t*>(data + pos) = v;
    apSaveGameBuffer->iBufferPosition = newSize;
}
}   // namespace ns_CombatFlagsT_short_SaveGame

// @f4 0x1408ab100  game/ai/combat/CombatDefs.cpp:27
namespace ns_CombatFlagsT_int_SaveGame {
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t newCapacity);

struct BGSSaveGameBuffer {
    uint64_t unk00;
    uint8_t* Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
};

extern "C" void CombatFlagsT_int_SaveGame(uint32_t* value, BGSSaveGameBuffer* apSaveGameBuffer)
{
    uint32_t newSize = apSaveGameBuffer->iBufferPosition + 4;
    uint32_t val = *value;
    if (newSize > apSaveGameBuffer->iBufferSize) {
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, newSize);
    }
    uint32_t size = apSaveGameBuffer->iBufferPosition;
    uint8_t* data = apSaveGameBuffer->Buffer;
    *reinterpret_cast<uint32_t*>(data + size) = val;
    apSaveGameBuffer->iBufferPosition = newSize;
}
}   // namespace ns_CombatFlagsT_int_SaveGame

// @f4 0x142a72190  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatDefs {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatDefs();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatDefs() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatDefs);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatDefs

// @f4 0x142a721c0  bsmain/bspointerhandlemanager.h:614
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatDefs()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a721d0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatDefs {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatDefs;

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatDefs()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatDefs);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatDefs

// @f4 0x142a721e0  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatDefs;

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatDefs()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatDefs);
}

// @f4 0x142a721f0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatDefs {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatDefs;

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatDefs()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatDefs);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatDefs

// @f4 0x142a72200  bscore/bscoremath.h:47
namespace ns_init_DEG_15_CombatDefs {
extern float DEG_1_CombatDefs;
extern float real_41700000;
extern float DEG_15_CombatDefs;

void init_DEG_15_CombatDefs()
{
	DEG_15_CombatDefs = real_41700000 * DEG_1_CombatDefs;
}
}   // namespace ns_init_DEG_15_CombatDefs

// @f4 0x142a72220  bscore/bscoremath.h:44
namespace ns_init_DEG_1_CombatDefs {
extern float DEG_TO_RAD_CombatDefs;
extern float DEG_1_CombatDefs;

void init_DEG_1_CombatDefs()
{
    DEG_1_CombatDefs = DEG_TO_RAD_CombatDefs;
}
}   // namespace ns_init_DEG_1_CombatDefs

// @f4 0x142a72240  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_CombatDefs[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatDefs()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CombatDefs, 0);
}

// @f4 0x142a72250  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatDefs {
extern float fHk2BSScaleSC_CombatDefs;
extern float fBS2HkScaleSC_CombatDefs;

float init_bhkConvert_fBS2HkScaleSC_CombatDefs()
{
    fBS2HkScaleSC_CombatDefs = 1.0f / fHk2BSScaleSC_CombatDefs;
    return 1.0f / fHk2BSScaleSC_CombatDefs;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatDefs

// @f4 0x142a72270  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatDefs {
extern float DEG_15_CombatDefs;
extern float fMaxAngleToConsiderForwardC_CombatDefs;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatDefs()
{
    fMaxAngleToConsiderForwardC_CombatDefs = DEG_15_CombatDefs;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatDefs

// @f4 0x142a72290  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_CombatDefs {
extern float DEG_1_CombatDefs;
extern float fSmallAngleS_CombatDefs;

void init_Movement_Constants_fSmallAngleS_CombatDefs()
{
    fSmallAngleS_CombatDefs = DEG_1_CombatDefs;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CombatDefs

// @f4 0x142a722b0  bspathfinding/MovementDefines.h:208
extern float DEG_1_CombatDefs;
extern float fSmallAngleSpeedS_CombatDefs;

void init_Movement_Constants_fSmallAngleSpeedS_CombatDefs()
{
    fSmallAngleSpeedS_CombatDefs = DEG_1_CombatDefs;
}

// @f4 0x142a722d0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatDefs {
extern float fBS2HkScaleSC_CombatDefs;
extern float vBS2HkScaleSC_CombatDefs;
extern float vBS2HkScaleSC_m128_f32_1_CombatDefs;
extern float vBS2HkScaleSC_m128_f32_2_CombatDefs;

void init_bhkConvert_vBS2HkScaleSC_CombatDefs()
{
	vBS2HkScaleSC_CombatDefs = fBS2HkScaleSC_CombatDefs;
	vBS2HkScaleSC_m128_f32_1_CombatDefs = fBS2HkScaleSC_CombatDefs;
	vBS2HkScaleSC_m128_f32_2_CombatDefs = fBS2HkScaleSC_CombatDefs;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatDefs

// @f4 0x142a72300  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatDefs {
extern float fHk2BSScaleSC_CombatDefs;
extern float vHk2BSScaleSC_CombatDefs;
extern float vHk2BSScaleSC_m128_f32_1_CombatDefs;
extern float vHk2BSScaleSC_m128_f32_2_CombatDefs;

void init_bhkConvert_vHk2BSScaleSC_CombatDefs()
{
	vHk2BSScaleSC_CombatDefs = fHk2BSScaleSC_CombatDefs;
	vHk2BSScaleSC_m128_f32_1_CombatDefs = fHk2BSScaleSC_CombatDefs;
	vHk2BSScaleSC_m128_f32_2_CombatDefs = fHk2BSScaleSC_CombatDefs;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatDefs

// @f4 0x142bc5940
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

// @f4 0x142bc59a0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatDefs()
{
}

// @f4 0x142bc59b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatDefs {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatDefs()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatDefs

// @f4 0x142bc59c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatDefs {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatDefs()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatDefs
