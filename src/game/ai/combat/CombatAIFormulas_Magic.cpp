// Functions of game/ai/combat/CombatAIFormulas_Magic in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "shared/EntryManager.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "Actor.h"
#include "types/CombatAIFormulas.h"

// @f4 0x14123d820  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatAIFormulas_Magic_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool CombatAIFormulas_Magic_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatAIFormulas_Magic_lambda_3917b636_operator_call

// @f4 0x14123d870  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatAIFormulas_Magic_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatAIFormulas_Magic_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_CombatAIFormulas_Magic_lambda_4b841932_operator_call

// @f4 0x14123d8c0  game/ai/combat/CombatAIFormulas_Magic.cpp:39
namespace ns_CombatAIFormulas_CalcCastOffensiveImmediateMagicChance {
extern float fCombatCastImmediateOffensiveMagicChanceMin_uValue_str;
extern float fCombatCastImmediateOffensiveMagicChanceMax_uValue_str;

float LerpByFactor(float, float, float);
float CombatAIFormulas_CalcModifiedOffensiveMult();

float CombatAIFormulas_CalcCastOffensiveImmediateMagicChance()
{
    return LerpByFactor(CombatAIFormulas_CalcModifiedOffensiveMult(), fCombatCastImmediateOffensiveMagicChanceMin_uValue_str, fCombatCastImmediateOffensiveMagicChanceMax_uValue_str);
}
}   // namespace ns_CombatAIFormulas_CalcCastOffensiveImmediateMagicChance

// @f4 0x14123d9a0  game/ai/combat/CombatAIFormulas_Magic.cpp:65
namespace ns_CombatAIFormulas_CalcCastOffensiveConcentrationMagicChance {
extern float fCombatCastConcentrationOffensiveMagicChanceMin_uValue_str;
extern float fCombatCastConcentrationOffensiveMagicChanceMax_uValue_str;

float LerpByFactor(float, float, float);
float CombatAIFormulas_CalcModifiedOffensiveMult();

float CombatAIFormulas_CalcCastOffensiveConcentrationMagicChance()
{
    return LerpByFactor(CombatAIFormulas_CalcModifiedOffensiveMult(), fCombatCastConcentrationOffensiveMagicChanceMin_uValue_str, fCombatCastConcentrationOffensiveMagicChanceMax_uValue_str);
}
}   // namespace ns_CombatAIFormulas_CalcCastOffensiveConcentrationMagicChance

// @f4 0x14123d9d0  game/ai/combat/CombatAIFormulas_Magic.cpp:76
struct MagicItem;

extern float fCombatCastConcentrationOffensiveMagicCastTimeMin_uValue_str;
extern float fCombatCastConcentrationOffensiveMagicCastTimeMax_uValue_str;

float CombatAIFormulas_CalcModifiedOffensiveMult(Actor* apActor, MagicItem const* apMagic);
float BSRandom_Float(float lo, float hi);
float LerpByFactor(float a, float b, float t);


float CombatAIFormulas::CalcCastOffensiveConcentrationMagicCastTime(Actor* apActor, MagicItem const* apMagic)
{
    float base = CombatAIFormulas_CalcModifiedOffensiveMult(apActor, apMagic);
    float lerped = LerpByFactor(base, fCombatCastConcentrationOffensiveMagicCastTimeMin_uValue_str, fCombatCastConcentrationOffensiveMagicCastTimeMax_uValue_str);
    float rnd = BSRandom_Float(fCombatCastConcentrationOffensiveMagicCastTimeMin_uValue_str, lerped);
    void const* const* vtable = *reinterpret_cast<void const* const* const*>(apMagic);
    float extra = reinterpret_cast<float (*)(void const*)>(vtable[120])(apMagic);
    return rnd + extra;
}

// @f4 0x14123da30  game/ai/combat/CombatAIFormulas_Magic.cpp:88
namespace ns_CombatAIFormulas_CalcCastOffensiveConcentrationMagicWaitTime {
extern float fCombatCastConcentrationOffensiveMagicWaitTimeMin_uValue_str;
extern float fCombatCastConcentrationOffensiveMagicWaitTimeMax_uValue_str;

float CombatAIFormulas_CalcModifiedOffensiveMult();
float LerpByFactor(float a, float b, float factor);
float BSRandom_Float(float a, float b);

struct MagicItem {
    void* vtable;
};

struct VTable {
    void* unk00[0x3c0 / 8];
    float (*getFloat)(MagicItem* obj);
};

float CombatAIFormulas_CalcCastOffensiveConcentrationMagicWaitTime(float apActor, MagicItem* apMagic)
{
    float start = CombatAIFormulas_CalcModifiedOffensiveMult();
    float blended = LerpByFactor(start, fCombatCastConcentrationOffensiveMagicWaitTimeMax_uValue_str, fCombatCastConcentrationOffensiveMagicWaitTimeMin_uValue_str);
    float target = BSRandom_Float(fCombatCastConcentrationOffensiveMagicWaitTimeMin_uValue_str, blended);
    VTable* vtable = (VTable*)apMagic->vtable;
    float current = vtable->getFloat(apMagic);
    float diff = target - current;
    if (diff > fCombatCastConcentrationOffensiveMagicWaitTimeMin_uValue_str)
        return diff;
    return fCombatCastConcentrationOffensiveMagicWaitTimeMin_uValue_str;
}
}   // namespace ns_CombatAIFormulas_CalcCastOffensiveConcentrationMagicWaitTime

// @f4 0x14123daa0  game/ai/combat/CombatAIFormulas_Magic.cpp:101

// src: PC_PDB_2019 0x14123daa0
// CombatAIFormulas::CalcRestorePercentage

struct Actor;
struct ActorValueInfo;

// Minimal view of the actor-value singleton: only the field this function reads.
struct ActorValueSingleton {
    char reserved[0xd8];
    const ActorValueInfo* currentValue;
};

extern "C" {
    float CombatAIFormulas_CalcDefensiveMult(Actor* apActor, const ActorValueInfo* apActorValue);
    ActorValueSingleton* BSTSingletonImplicit_ActorValue_QInstance(void);
    float CombatAIFormulas_Interpolate(float a, float b, float c);
    extern float fCombatRestoreHealthPercentMin_uValue_str;
    extern float fCombatRestoreHealthPercentMax_uValue_str;
}

float CombatAIFormulas::CalcRestorePercentage(Actor* apActor, const ActorValueInfo* apActorValue)
{
    float defensiveMult = CombatAIFormulas_CalcDefensiveMult(apActor, apActorValue);
    ActorValueSingleton* values = BSTSingletonImplicit_ActorValue_QInstance();
    if (values->currentValue == apActorValue) {
        return CombatAIFormulas_Interpolate(defensiveMult, fCombatRestoreHealthPercentMin_uValue_str, fCombatRestoreHealthPercentMax_uValue_str);
    }
    return 0.0f;
}


// @f4 0x14123db00  game/ai/combat/CombatAIFormulas_Magic.cpp:115
namespace ns_CombatAIFormulas_CalcRestoreRestrictTime {
char* BSTSingletonImplicit_ActorValue_QInstance();
extern float fCombatRestoreHealthRestrictTime_uValue_str;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
float CombatAIFormulas_CalcRestoreRestrictTime(char* apActorValue)
{
    char* result1 = BSTSingletonImplicit_ActorValue_QInstance();
    char* value2 = *reinterpret_cast<char**>((result1 + 0xD8));
    if (value2 == apActorValue) {
        float value3 = fCombatRestoreHealthRestrictTime_uValue_str;
        return value3;
    }
    return 0.0f;
}
}   // namespace ns_CombatAIFormulas_CalcRestoreRestrictTime

// @f4 0x14123db50  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatAIFormulas_Magic_lambda_bfb18f1b_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool CombatAIFormulas_Magic_lambda_bfb18f1b_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatAIFormulas_Magic_lambda_bfb18f1b_operator_call

// @f4 0x14123dbd0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatAIFormulas_Magic_lambda_3fd05033_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool CombatAIFormulas_Magic_lambda_3fd05033_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatAIFormulas_Magic_lambda_3fd05033_operator_call

// @f4 0x14123dc50  bsmain/BSQueuedResourceCollection.h:216
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool CombatAIFormulas_Magic_lambda_983eea82_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}

// @f4 0x14123dce0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatAIFormulas_Magic_lambda_d44312be_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool CombatAIFormulas_Magic_lambda_d44312be_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatAIFormulas_Magic_lambda_d44312be_operator_call

// @f4 0x14123dd00  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatAIFormulas_Magic_lambda_d44312be_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool CombatAIFormulas_Magic_lambda_d44312be_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatAIFormulas_Magic_lambda_d44312be_helper_func_cdecl

// @f4 0x14123dd50  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatAIFormulas_Magic_lambda_6e4da15c_operator_call {
// State word of an animation database entry. // src: PDB 1.10.155
struct AnimDBEntry
{
    char Reserved[0xC];
    volatile uint32_t Ctrl;
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

extern "C" void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* aDatabase, AnimDBEntry* aEntry);

// Force-loads the animation entry when its control word is in the pending state.
// src: PDB 1.10.155 (lambda_6e4da15c6c8bdc9c5aba3c7e03f4c376::operator())
char CombatAIFormulas_Magic_lambda_6e4da15c_operator_call(void* aHandle, AnimDBEntry** aEntryPtr)
{
    (void)aHandle;
    AnimDBEntry* entry = *aEntryPtr;
    unsigned __int64 databasePtr = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t state = entry->Ctrl & 0x70000000u;
    state += 0xF0000000u;
    if ((state & 0xEFFFFFFFu) == 0)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB((void*)(databasePtr + 0x100), entry);
        (void)entry->Ctrl;
    }
    return 1;
}
}   // namespace ns_CombatAIFormulas_Magic_lambda_6e4da15c_operator_call

// @f4 0x14123dda0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatAIFormulas_Magic_lambda_6e4da15c_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatAIFormulas_Magic_lambda_6e4da15c_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_CombatAIFormulas_Magic_lambda_6e4da15c_helper_func_cdecl

// @f4 0x14123de00  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatAIFormulas_Magic_lambda_7d922c54_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool CombatAIFormulas_Magic_lambda_7d922c54_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_CombatAIFormulas_Magic_lambda_7d922c54_operator_call

// @f4 0x14123de50  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatAIFormulas_Magic_lambda_7d922c54_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatAIFormulas_Magic_lambda_7d922c54_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_CombatAIFormulas_Magic_lambda_7d922c54_helper_func_cdecl

// @f4 0x142ac1de0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatAIFormulas_Magic {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatAIFormulas_Magic();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatAIFormulas_Magic() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatAIFormulas_Magic);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatAIFormulas_Magic

// @f4 0x142ac1e10  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatAIFormulas_Magic()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142ac1e20  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatAIFormulas_Magic {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatAIFormulas_Magic();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatAIFormulas_Magic()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatAIFormulas_Magic);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatAIFormulas_Magic

// @f4 0x142ac1e30  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatAIFormulas_Magic();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatAIFormulas_Magic()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatAIFormulas_Magic);
}

// @f4 0x142ac1e40  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatAIFormulas_Magic {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatAIFormulas_Magic();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatAIFormulas_Magic()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatAIFormulas_Magic);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatAIFormulas_Magic

// @f4 0x142ac1e50  bscore/bscoremath.h:47
namespace ns_init_DEG_15_CombatAIFormulas_Magic {
extern float DEG_1_CombatAIFormulas_Magic;
extern float real_41700000;
extern float DEG_15_CombatAIFormulas_Magic;

void init_DEG_15_CombatAIFormulas_Magic()
{
	DEG_15_CombatAIFormulas_Magic = real_41700000 * DEG_1_CombatAIFormulas_Magic;
}
}   // namespace ns_init_DEG_15_CombatAIFormulas_Magic

// @f4 0x142ac1e70  bscore/bscoremath.h:44
namespace ns_init_DEG_1_CombatAIFormulas_Magic {
extern float DEG_TO_RAD_CombatAIFormulas_Magic;
extern float DEG_1_CombatAIFormulas_Magic;

void init_DEG_1_CombatAIFormulas_Magic()
{
    DEG_1_CombatAIFormulas_Magic = DEG_TO_RAD_CombatAIFormulas_Magic;
}
}   // namespace ns_init_DEG_1_CombatAIFormulas_Magic

// @f4 0x142ac1e90  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_CombatAIFormulas_Magic[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatAIFormulas_Magic()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CombatAIFormulas_Magic, 0);
}

// @f4 0x142ac1ea0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatAIFormulas_Magic {
extern float fHk2BSScaleSC_CombatAIFormulas_Magic;
extern float fBS2HkScaleSC_CombatAIFormulas_Magic;

float init_bhkConvert_fBS2HkScaleSC_CombatAIFormulas_Magic()
{
    fBS2HkScaleSC_CombatAIFormulas_Magic = 1.0f / fHk2BSScaleSC_CombatAIFormulas_Magic;
    return 1.0f / fHk2BSScaleSC_CombatAIFormulas_Magic;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatAIFormulas_Magic

// @f4 0x142ac1ec0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatAIFormulas_Magic {
extern float DEG_15_CombatAIFormulas_Magic;
extern float fMaxAngleToConsiderForwardC_CombatAIFormulas_Magic;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatAIFormulas_Magic()
{
    fMaxAngleToConsiderForwardC_CombatAIFormulas_Magic = DEG_15_CombatAIFormulas_Magic;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatAIFormulas_Magic

// @f4 0x142ac1ee0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_CombatAIFormulas_Magic {
extern float DEG_1_CombatAIFormulas_Magic;
extern float fSmallAngleS_CombatAIFormulas_Magic;

void init_Movement_Constants_fSmallAngleS_CombatAIFormulas_Magic()
{
    fSmallAngleS_CombatAIFormulas_Magic = DEG_1_CombatAIFormulas_Magic;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CombatAIFormulas_Magic

// @f4 0x142ac1f00  bspathfinding/MovementDefines.h:208
extern float DEG_1_CombatAIFormulas_Magic;
extern float fSmallAngleSpeedS_CombatAIFormulas_Magic;

void init_Movement_Constants_fSmallAngleSpeedS_CombatAIFormulas_Magic()
{
    fSmallAngleSpeedS_CombatAIFormulas_Magic = DEG_1_CombatAIFormulas_Magic;
}

// @f4 0x142ac1f20  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatAIFormulas_Magic {
extern float fBS2HkScaleSC_CombatAIFormulas_Magic;
extern float vBS2HkScaleSC_CombatAIFormulas_Magic;
extern float vBS2HkScaleSC_m128_f32_1_CombatAIFormulas_Magic;
extern float vBS2HkScaleSC_m128_f32_2_CombatAIFormulas_Magic;

void init_bhkConvert_vBS2HkScaleSC_CombatAIFormulas_Magic()
{
	vBS2HkScaleSC_CombatAIFormulas_Magic = fBS2HkScaleSC_CombatAIFormulas_Magic;
	vBS2HkScaleSC_m128_f32_1_CombatAIFormulas_Magic = fBS2HkScaleSC_CombatAIFormulas_Magic;
	vBS2HkScaleSC_m128_f32_2_CombatAIFormulas_Magic = fBS2HkScaleSC_CombatAIFormulas_Magic;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatAIFormulas_Magic

// @f4 0x142ac1f50  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatAIFormulas_Magic {
extern float fHk2BSScaleSC_CombatAIFormulas_Magic;
extern float vHk2BSScaleSC_CombatAIFormulas_Magic;
extern float vHk2BSScaleSC_m128_f32_1_CombatAIFormulas_Magic;
extern float vHk2BSScaleSC_m128_f32_2_CombatAIFormulas_Magic;

void init_bhkConvert_vHk2BSScaleSC_CombatAIFormulas_Magic()
{
	vHk2BSScaleSC_CombatAIFormulas_Magic = fHk2BSScaleSC_CombatAIFormulas_Magic;
	vHk2BSScaleSC_m128_f32_1_CombatAIFormulas_Magic = fHk2BSScaleSC_CombatAIFormulas_Magic;
	vHk2BSScaleSC_m128_f32_2_CombatAIFormulas_Magic = fHk2BSScaleSC_CombatAIFormulas_Magic;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatAIFormulas_Magic

// @f4 0x142bee170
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

// @f4 0x142bee1d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatAIFormulas_Magic {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatAIFormulas_Magic()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatAIFormulas_Magic

// @f4 0x142bee1e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatAIFormulas_Magic {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatAIFormulas_Magic()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatAIFormulas_Magic

// @f4 0x142bee1f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatAIFormulas_Magic {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatAIFormulas_Magic()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatAIFormulas_Magic
