// Functions of game/ai/combat/CombatAIFormulas_Cover in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include <type_traits>
#include <emmintrin.h>
#include <stdint.h>
#include <intrin.h>
#include "shared/EntryManager.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/ManagedObject.h"
#include "AIProcess.h"
#include "types/ActorMover.h"
#include "types/BGSKeyword.h"
#include "types/BGSLocation.h"

// @f4 0x14123caa0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatAIFormulas_Cover_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool CombatAIFormulas_Cover_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatAIFormulas_Cover_lambda_3917b636_operator_call

// @f4 0x14123caf0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatAIFormulas_Cover_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatAIFormulas_Cover_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_CombatAIFormulas_Cover_lambda_4b841932_operator_call

// @f4 0x14123cb40  game/ai/combat/CombatAIFormulas_Cover.cpp:67
class MovementControllerNPC;
class TESPackage;

// src: reasoned layout for the cover distance limits
class CombatRangeData
{
public:
    std::aligned_storage<0x1B0, 8>::type precedingData;
    float maxRange;
    std::aligned_storage<0x28, 4>::type interveningData;
    float activeMaxRange;
};

// src: reasoned layout from the actor's combat controller access
class CombatController
{
public:
    std::aligned_storage<0x50, 8>::type controllerState;
    CombatRangeData* rangeData;
};

// src: PC_PDB_2019 0x14123cb40
class Actor
{
public:
    std::aligned_storage<0x2D0, 8>::type baseSubobjects;
    unsigned int m_uFlags;
    float fUpdateTargetTimer;
    NiPoint3 EditorLocCoord;
    NiPoint3 EditorLocRot;
    TESForm* pEditorLocForm;
    BGSLocation* pEditorLocation;
    AIProcess* pCurrentProcess;
    ActorMover* pActorMover;
    BGSKeyword* pSpeakingAnimArchType;
    MovementControllerNPC* spMovementController;
    TESPackage* pInitialPackage;
    CombatController* pCombatController;
};

// src: PC_PDB_2019 0x14123cb40
class CombatRange
{
public:
    CombatRange() : fMinRange(0.0f), fMaxRange(0.0f) {}

    float fMinRange;
    float fMaxRange;
};

// src: PC_PDB_2019 0x14123cb40
class CombatAIFormulas
{
public:
    static void CalcCoverRanges(Actor* apActor, const NiPoint3& arTargetLocation, CombatRange& arCoverRange);

    // src: PC_PDB_2019 0x1412416b0
    static void CalcActiveOptimalRanges(Actor* apActor, const NiPoint3& arTargetLocation, CombatRange& arOptimalRange);
};

// src: PC_PDB_2019 0x143720658
extern SettingT<GameSettingCollection> fCombatCoverRangeMultMax;
// src: PC_PDB_2019 0x143720688
extern SettingT<GameSettingCollection> fCombatCoverRangeOffsetMax;
// src: PC_PDB_2019 0x143720640
extern SettingT<GameSettingCollection> fCombatCoverRangeMultMin;
// src: PC_PDB_2019 0x143720718
extern SettingT<GameSettingCollection> fCombatCoverMinimumRange;
// src: PC_PDB_2019 0x143720670
extern SettingT<GameSettingCollection> fCombatCoverRangeOffsetMin;

// src: PC_PDB_2019 0x14123cb40
void CombatAIFormulas::CalcCoverRanges(Actor* apActor, const NiPoint3& arTargetLocation, CombatRange& arCoverRange)
{
    if (!apActor->pCombatController)
        return;

    CombatRange optimalRange;
    CalcActiveOptimalRanges(apActor, arTargetLocation, optimalRange);

    const CombatRangeData* rangeData = apActor->pCombatController->rangeData;
    // Q14: Read the secondary limit before the primary limit.
    const float activeMaxRange = rangeData->activeMaxRange;
    float maxAllowed = rangeData->maxRange;
    if (maxAllowed >= activeMaxRange)
        maxAllowed = activeMaxRange;

    const float scaledMax = fCombatCoverRangeMultMax.uValue.f * optimalRange.fMaxRange + fCombatCoverRangeOffsetMax.uValue.f;
    const float nonnegativeMax = scaledMax > 0.0f ? scaledMax : 0.0f;
    const float coverMax = !(nonnegativeMax >= maxAllowed) ? nonnegativeMax : maxAllowed;
    arCoverRange.fMaxRange = coverMax;

    const float scaledMin = fCombatCoverRangeMultMin.uValue.f * optimalRange.fMinRange + fCombatCoverRangeOffsetMin.uValue.f;
    const float clampedMin = scaledMin > fCombatCoverMinimumRange.uValue.f ? scaledMin : fCombatCoverMinimumRange.uValue.f;
    arCoverRange.fMinRange = !(clampedMin >= coverMax) ? clampedMin : coverMax;
}

// @f4 0x14123ccd0  game/ai/combat/CombatAIFormulas_Cover.cpp:101
uint64_t Actor_GetCombatStyle();
float CombatAIFormulas_Interpolate(float, float, float);

extern float fCombatCoverSearchDistanceMax_uValue_str;
extern float fCombatCoverSearchDistanceMin_uValue_str;

float CombatAIFormulas_CalcCoverSearchDistance()
{
    const uint64_t callResult41 = Actor_GetCombatStyle();
    const float value121 = *reinterpret_cast<const float*>(callResult41 + 0xbc);
    if (!(value121 > _mm_cvtss_f32(_mm_setzero_ps()))) {
        return 0.0f;
    } else {
        const float value251 = fCombatCoverSearchDistanceMax_uValue_str;
        const float value331 = fCombatCoverSearchDistanceMin_uValue_str;
        return CombatAIFormulas_Interpolate(value121, value331, value251);
    }
}

// @f4 0x14123cd10  game/ai/combat/CombatAIFormulas_Cover.cpp:112
namespace ns_CombatAIFormulas_CalcCoverWaitTime {
class Actor;
float CombatAIFormulas_CalcModifiedDefensiveMultOffset(void* subject) throw();
float CombatAIFormulas_Interpolate_3(float value, float first, float second, float third) throw();
// A random number between the two bounds.
float BSRandom_Float(float low, float high) throw();

extern float fCombatCoverWaitTimeMin_uValue_str;
extern float fCombatCoverWaitTimeMid_uValue_str;
extern float fCombatCoverWaitTimeMax_uValue_str;
extern float fCombatCoverWaitTimeVariance_uValue_str;

// The subject's value shaped by three settings and then varied at random by up to the fourth setting.
float CombatAIFormulas_CalcCoverWaitTime(Actor* apActor)
{
    float shaped = CombatAIFormulas_Interpolate_3(CombatAIFormulas_CalcModifiedDefensiveMultOffset(apActor), fCombatCoverWaitTimeMin_uValue_str, fCombatCoverWaitTimeMid_uValue_str, fCombatCoverWaitTimeMax_uValue_str);
    return (BSRandom_Float(-fCombatCoverWaitTimeVariance_uValue_str, fCombatCoverWaitTimeVariance_uValue_str) + 1.0f) * shaped;
}
}   // namespace ns_CombatAIFormulas_CalcCoverWaitTime

// @f4 0x14123cd80  game/ai/combat/CombatAIFormulas_Cover.cpp:127
namespace ns_CombatAIFormulas_CalcCoverAttackTime {
extern float CombatAIFormulas_CalcModifiedOffensiveMultOffset();
extern float CombatAIFormulas_Interpolate_3(float a, float b, float c, float d);
extern float BSRandom_Float(float lo, float hi);

extern float fCombatCoverAttackTimeMax_uValue_str;
extern float fCombatCoverAttackTimeMid_uValue_str;
extern float fCombatCoverAttackTimeMin_uValue_str;
extern float fCombatCoverAttackTimeVariance_uValue_str;
extern float real_3f800000;

// Scales a value drawn from the symmetric range [-r, r] (plus an offset)
// by a factor computed from the current state.
float CombatAIFormulas_CalcCoverAttackTime()
{
    float scale = CombatAIFormulas_Interpolate_3(CombatAIFormulas_CalcModifiedOffensiveMultOffset(), fCombatCoverAttackTimeMin_uValue_str, fCombatCoverAttackTimeMid_uValue_str, fCombatCoverAttackTimeMax_uValue_str);
    return (BSRandom_Float(-fCombatCoverAttackTimeVariance_uValue_str, fCombatCoverAttackTimeVariance_uValue_str) + real_3f800000) * scale;
}
}   // namespace ns_CombatAIFormulas_CalcCoverAttackTime

// @f4 0x14123cdf0  game/ai/combat/CombatAIFormulas_Cover.cpp:141
extern float fCombatCoverAttackStopHealthPercentageMin_uValue_str;
extern float fCombatCoverAttackStopHealthPercentageMax_uValue_str;
extern float fCombatCoverAttackStopChanceMin_uValue_str;
extern float fCombatCoverAttackStopChanceMax_uValue_str;

float LerpByFactor(float a, float b, float c);
float MapRangeClamped(float value, float inLow, float inHigh, float outLow, float outHigh);

struct Inner
{
    char pad00[0x48];
    void* field48;              // 0x48
};

struct Obj
{
    char pad00[0x328];
    Inner* inner;     // 0x328

    float CombatAIFormulas_CalcCoverAttackStopChance();
};

float CombatState_GetContinuousDamageTaken(void* arg);
float Actor_GetHealthPercentage_float(Obj* self, float arg);
float CombatAIFormulas_CalcDefensiveMult(Obj* self);

float Obj::CombatAIFormulas_CalcCoverAttackStopChance()
{
    if (inner)
    {
        float current = Actor_GetHealthPercentage_float(this, CombatState_GetContinuousDamageTaken(inner->field48));
        float threshold = LerpByFactor(CombatAIFormulas_CalcDefensiveMult(this), fCombatCoverAttackStopHealthPercentageMax_uValue_str, fCombatCoverAttackStopHealthPercentageMin_uValue_str);
        if (current > threshold)
            return MapRangeClamped(current, threshold, fCombatCoverAttackStopHealthPercentageMax_uValue_str, fCombatCoverAttackStopChanceMin_uValue_str, fCombatCoverAttackStopChanceMax_uValue_str);
        return 0.0f;
    }
    return 0.0f;
}

// @f4 0x14123cf10  game/ai/combat/CombatAIFormulas_Cover.cpp:182
namespace ns_CombatAIFormulas_CalcCoverBlindFireTime {
extern float fCombatCoverBlindFireTimeMin_uValue_str;
extern float fCombatCoverBlindFireTimeMax_uValue_str;
void BSRandom_Float(float, float);

void CombatAIFormulas_CalcCoverBlindFireTime()
{
    BSRandom_Float(fCombatCoverBlindFireTimeMin_uValue_str, fCombatCoverBlindFireTimeMax_uValue_str);
}
}   // namespace ns_CombatAIFormulas_CalcCoverBlindFireTime

// @f4 0x14123cf30  game/ai/combat/CombatAIFormulas_Cover.cpp:190
extern "C" const float fCombatCoverChangeStanceChance_uValue_str;

// src: reasoned - return the float constant at fCombatCoverChangeStanceChance_uValue_str
float CombatAIFormulas_CalcCoverChangeStanceChance()
{
    return fCombatCoverChangeStanceChance_uValue_str;
}

// @f4 0x14123cf40  game/ai/combat/CombatAIFormulas_Cover.cpp:197
extern float fCombatCoverChangePositionChance_uValue_str;

float CombatAIFormulas_CalcCoverChangePositionChance()
{
    return fCombatCoverChangePositionChance_uValue_str;
}

// @f4 0x14123cf50  game/ai/combat/CombatAIFormulas_Cover.cpp:205
namespace ns_CombatAIFormulas_CalcCoverAdvanceChance {
extern "C" float CombatAIFormulas_CalcOffensiveMultOffset();
extern "C" void CombatAIFormulas_Interpolate_3(float, float, float, float);

extern float fCombatCoverAdvanceChanceMin_uValue_str;
extern float fCombatCoverAdvanceChanceMid_uValue_str;
extern float fCombatCoverAdvanceChanceMax_uValue_str;

void CombatAIFormulas_CalcCoverAdvanceChance()
{
    CombatAIFormulas_Interpolate_3(CombatAIFormulas_CalcOffensiveMultOffset(), fCombatCoverAdvanceChanceMin_uValue_str, fCombatCoverAdvanceChanceMid_uValue_str, fCombatCoverAdvanceChanceMax_uValue_str);
}
}   // namespace ns_CombatAIFormulas_CalcCoverAdvanceChance

// @f4 0x14123cf80  game/ai/combat/CombatAIFormulas_Cover.cpp:215
namespace ns_CombatAIFormulas_CalcCoverFlankChance {
extern "C" float CombatAIFormulas_CalcOffensiveMultOffset();
extern "C" void CombatAIFormulas_Interpolate_3(float, float, float, float);

extern float fCombatCoverFlankChanceMin_uValue_str;
extern float fCombatCoverFlankChanceMid_uValue_str;
extern float fCombatCoverFlankChanceMax_uValue_str;

void CombatAIFormulas_CalcCoverFlankChance()
{
    CombatAIFormulas_Interpolate_3(CombatAIFormulas_CalcOffensiveMultOffset(), fCombatCoverFlankChanceMin_uValue_str, fCombatCoverFlankChanceMid_uValue_str, fCombatCoverFlankChanceMax_uValue_str);
}
}   // namespace ns_CombatAIFormulas_CalcCoverFlankChance

// @f4 0x14123cfb0  game/ai/combat/CombatAIFormulas_Cover.cpp:225
extern float fCombatCoverChangeCoverChance_uValue_str;

float CombatAIFormulas_CalcCoverChangeCoverChance()
{
    return fCombatCoverChangeCoverChance_uValue_str;
}

// @f4 0x14123cfc0  game/ai/combat/CombatAIFormulas_Cover.cpp:233
namespace ns_CombatAIFormulas_CalcCoverPairedRushChance {
extern "C" float CombatAIFormulas_CalcOffensiveMultOffset();
extern "C" void CombatAIFormulas_Interpolate_3(float, float, float, float);

extern float fCombatCoverPairedRushChanceMin_uValue_str;
extern float fCombatCoverPairedRushChanceMid_uValue_str;
extern float fCombatCoverPairedRushChanceMax_uValue_str;

void CombatAIFormulas_CalcCoverPairedRushChance()
{
    CombatAIFormulas_Interpolate_3(CombatAIFormulas_CalcOffensiveMultOffset(), fCombatCoverPairedRushChanceMin_uValue_str, fCombatCoverPairedRushChanceMid_uValue_str, fCombatCoverPairedRushChanceMax_uValue_str);
}
}   // namespace ns_CombatAIFormulas_CalcCoverPairedRushChance

// @f4 0x14123d000  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatAIFormulas_Cover_lambda_d96f07e3_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool CombatAIFormulas_Cover_lambda_d96f07e3_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatAIFormulas_Cover_lambda_d96f07e3_operator_call

// @f4 0x14123d080  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatAIFormulas_Cover_lambda_a893821c_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool CombatAIFormulas_Cover_lambda_a893821c_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatAIFormulas_Cover_lambda_a893821c_operator_call

// @f4 0x14123d110  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatAIFormulas_Cover_lambda_4b3ea0d1_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool CombatAIFormulas_Cover_lambda_4b3ea0d1_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatAIFormulas_Cover_lambda_4b3ea0d1_operator_call

// @f4 0x14123d130  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool CombatAIFormulas_Cover_lambda_4b3ea0d1_helper_func_cdecl(void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}

// @f4 0x14123d180  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatAIFormulas_Cover_lambda_a3476d1b_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool CombatAIFormulas_Cover_lambda_a3476d1b_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_CombatAIFormulas_Cover_lambda_a3476d1b_operator_call

// @f4 0x14123d1d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatAIFormulas_Cover_lambda_a3476d1b_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatAIFormulas_Cover_lambda_a3476d1b_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_CombatAIFormulas_Cover_lambda_a3476d1b_helper_func_cdecl

// @f4 0x142ac1aa0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatAIFormulas_Cover {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatAIFormulas_Cover();
void atexit_atonexit(void (*function)());

struct Entry
{
    uint64_t value;
    uint8_t unknown008[0x8];
};

extern Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatAIFormulas_Cover()
{
    int count = 0x1fffff;
    Entry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject;
    do
    {
        --count;
        entry->value = 0;
        ++entry;
    } while (count >= 0);
    atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatAIFormulas_Cover);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatAIFormulas_Cover

// @f4 0x142ac1ad0  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatAIFormulas_Cover()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142ac1ae0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatAIFormulas_Cover {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatAIFormulas_Cover();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatAIFormulas_Cover()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatAIFormulas_Cover);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatAIFormulas_Cover

// @f4 0x142ac1af0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatAIFormulas_Cover {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatAIFormulas_Cover();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatAIFormulas_Cover()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatAIFormulas_Cover);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatAIFormulas_Cover

// @f4 0x142ac1b00  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatAIFormulas_Cover {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatAIFormulas_Cover();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatAIFormulas_Cover()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatAIFormulas_Cover);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatAIFormulas_Cover

// @f4 0x142ac1b10  bscore/bscoremath.h:47
namespace ns_init_DEG_15_CombatAIFormulas_Cover {
extern float DEG_1_CombatAIFormulas_Cover;
extern float real_41700000;
extern float DEG_15_CombatAIFormulas_Cover;

void init_DEG_15_CombatAIFormulas_Cover()
{
	DEG_15_CombatAIFormulas_Cover = real_41700000 * DEG_1_CombatAIFormulas_Cover;
}
}   // namespace ns_init_DEG_15_CombatAIFormulas_Cover

// @f4 0x142ac1b30  bscore/bscoremath.h:44
namespace ns_init_DEG_1_CombatAIFormulas_Cover {
extern float DEG_TO_RAD_CombatAIFormulas_Cover;
extern float DEG_1_CombatAIFormulas_Cover;

void init_DEG_1_CombatAIFormulas_Cover()
{
    DEG_1_CombatAIFormulas_Cover = DEG_TO_RAD_CombatAIFormulas_Cover;
}
}   // namespace ns_init_DEG_1_CombatAIFormulas_Cover

// @f4 0x142ac1b50  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_CombatAIFormulas_Cover[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatAIFormulas_Cover()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CombatAIFormulas_Cover, 0);
}

// @f4 0x142ac1b60  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatAIFormulas_Cover {
extern float fHk2BSScaleSC_CombatAIFormulas_Cover;
extern float fBS2HkScaleSC_CombatAIFormulas_Cover;

float init_bhkConvert_fBS2HkScaleSC_CombatAIFormulas_Cover()
{
    fBS2HkScaleSC_CombatAIFormulas_Cover = 1.0f / fHk2BSScaleSC_CombatAIFormulas_Cover;
    return 1.0f / fHk2BSScaleSC_CombatAIFormulas_Cover;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatAIFormulas_Cover

// @f4 0x142ac1b80  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatAIFormulas_Cover {
extern float DEG_15_CombatAIFormulas_Cover;
extern float fMaxAngleToConsiderForwardC_CombatAIFormulas_Cover;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatAIFormulas_Cover()
{
    fMaxAngleToConsiderForwardC_CombatAIFormulas_Cover = DEG_15_CombatAIFormulas_Cover;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatAIFormulas_Cover

// @f4 0x142ac1ba0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_CombatAIFormulas_Cover {
extern float DEG_1_CombatAIFormulas_Cover;
extern float fSmallAngleS_CombatAIFormulas_Cover;

void init_Movement_Constants_fSmallAngleS_CombatAIFormulas_Cover()
{
    fSmallAngleS_CombatAIFormulas_Cover = DEG_1_CombatAIFormulas_Cover;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CombatAIFormulas_Cover

// @f4 0x142ac1bc0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatAIFormulas_Cover {
extern float DEG_1_CombatAIFormulas_Cover;
extern float fSmallAngleSpeedS_CombatAIFormulas_Cover;

void init_Movement_Constants_fSmallAngleSpeedS_CombatAIFormulas_Cover()
{
    fSmallAngleSpeedS_CombatAIFormulas_Cover = DEG_1_CombatAIFormulas_Cover;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatAIFormulas_Cover

// @f4 0x142ac1be0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatAIFormulas_Cover {
extern float fBS2HkScaleSC_CombatAIFormulas_Cover;
extern float vBS2HkScaleSC_CombatAIFormulas_Cover;
extern float vBS2HkScaleSC_m128_f32_1_CombatAIFormulas_Cover;
extern float vBS2HkScaleSC_m128_f32_2_CombatAIFormulas_Cover;

void init_bhkConvert_vBS2HkScaleSC_CombatAIFormulas_Cover()
{
	vBS2HkScaleSC_CombatAIFormulas_Cover = fBS2HkScaleSC_CombatAIFormulas_Cover;
	vBS2HkScaleSC_m128_f32_1_CombatAIFormulas_Cover = fBS2HkScaleSC_CombatAIFormulas_Cover;
	vBS2HkScaleSC_m128_f32_2_CombatAIFormulas_Cover = fBS2HkScaleSC_CombatAIFormulas_Cover;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatAIFormulas_Cover

// @f4 0x142ac1c10  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatAIFormulas_Cover {
extern float fHk2BSScaleSC_CombatAIFormulas_Cover;
extern float vHk2BSScaleSC_CombatAIFormulas_Cover;
extern float vHk2BSScaleSC_m128_f32_1_CombatAIFormulas_Cover;
extern float vHk2BSScaleSC_m128_f32_2_CombatAIFormulas_Cover;

void init_bhkConvert_vHk2BSScaleSC_CombatAIFormulas_Cover()
{
	vHk2BSScaleSC_CombatAIFormulas_Cover = fHk2BSScaleSC_CombatAIFormulas_Cover;
	vHk2BSScaleSC_m128_f32_1_CombatAIFormulas_Cover = fHk2BSScaleSC_CombatAIFormulas_Cover;
	vHk2BSScaleSC_m128_f32_2_CombatAIFormulas_Cover = fHk2BSScaleSC_CombatAIFormulas_Cover;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatAIFormulas_Cover

// @f4 0x142bee050
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatAIFormulas_Cover {
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatAIFormulas_Cover()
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatAIFormulas_Cover

// @f4 0x142bee0b0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatAIFormulas_Cover()
{
}

// @f4 0x142bee0c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatAIFormulas_Cover {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatAIFormulas_Cover()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatAIFormulas_Cover

// @f4 0x142bee0d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatAIFormulas_Cover {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatAIFormulas_Cover()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatAIFormulas_Cover
