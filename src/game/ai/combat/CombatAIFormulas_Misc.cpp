// Functions of game/ai/combat/CombatAIFormulas_Misc in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESObjectREFR.h"
#include <emmintrin.h>
#include "Setting.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/ManagedObject.h"
#include "types/CombatState.h"
#include "types/CombatController.h"
#include "types/CombatAIFormulas.h"

// @f4 0x14123eac0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatAIFormulas_Misc_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool CombatAIFormulas_Misc_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatAIFormulas_Misc_lambda_3917b636_operator_call

// @f4 0x14123eb10  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatAIFormulas_Misc_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatAIFormulas_Misc_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_CombatAIFormulas_Misc_lambda_4b841932_operator_call

// @f4 0x14123ec40  game/ai/combat/CombatAIFormulas_Misc.cpp:114
#pragma push_macro("VPAD10")
#pragma push_macro("VPAD50")
namespace ns_CombatAIFormulas_CalcOptimalRangeMult {
// src: PC_PDB_2019 0x14123ec40

extern const float fCombatMaximumOptimalRangeMultMin_uValue_str;
extern const float fCombatMaximumOptimalRangeMultMid_uValue_str;
extern const float fCombatMaximumOptimalRangeMultMax_uValue_str;
extern const float fCombatOptimalRangeMultMin_uValue_str;
extern const float fCombatOptimalRangeMultMid_uValue_str;
extern const float fCombatOptimalRangeMultMax_uValue_str;
extern const float fCombatOptimalRangeTargetVisibilityThresholdMin_uValue_str;
extern const float fCombatOptimalRangeTargetVisibilityThresholdMax_uValue_str;
extern const float fCombatOptimalRangeTargetVisibilityMultMin_uValue_str;
extern const float fCombatOptimalRangeTargetVisibilityMultMax_uValue_str;
extern const unsigned int iCombatOptimalRangeTargetVisibilityGroupCount_uValue_str;

class Actor;
float MapRangeClamped(float afValue, float afInMin, float afInMax, float afOutMin, float afOutMax);
float CombatAIFormulas_CalcDefensiveMultOffset(Actor* apActor);

class TESCombatStyle {
public:
    uint64_t f00[0xb8 / 8];
    float LongRangeData_fRangeMult;
};

struct Slot790Ret {
    uint64_t f00[0x30 / 8];
    unsigned int ui30;
};


#define VPAD10(n) virtual void v##n##_0(); virtual void v##n##_1(); virtual void v##n##_2(); virtual void v##n##_3(); virtual void v##n##_4(); virtual void v##n##_5(); virtual void v##n##_6(); virtual void v##n##_7(); virtual void v##n##_8(); virtual void v##n##_9()
#define VPAD50(n) VPAD10(n##0); VPAD10(n##1); VPAD10(n##2); VPAD10(n##3); VPAD10(n##4)

class Actor {
public:
    virtual ~Actor();
    VPAD50(a); VPAD50(b); VPAD50(c); VPAD50(d);
    VPAD10(e); VPAD10(f); VPAD10(g); VPAD10(h);
    virtual void v_last();
    virtual Slot790Ret* GetSlot790();

    uint64_t f08[(0x328 - 0x08) / 8];
    CombatController* p328;

    TESCombatStyle* GetCombatStyle() const;
};

class CombatAIFormulas {
public:
    static float CalcDefensiveMultOffset(Actor* apActor);
    static float Interpolate(float afT, float afMin, float afMid, float afMax);
    static float CalcOptimalRangeMult(Actor* apActor);
};

// src: PC_PDB_2019 0x14123ec40
float CombatAIFormulas::CalcOptimalRangeMult(Actor* apActor)
{
    TESCombatStyle* pStyle = apActor->GetCombatStyle();
    float fDefMult = Interpolate(
        CombatAIFormulas_CalcDefensiveMultOffset(apActor),
        fCombatMaximumOptimalRangeMultMin_uValue_str,
        fCombatMaximumOptimalRangeMultMid_uValue_str,
        fCombatMaximumOptimalRangeMultMax_uValue_str);
    float fStyleMult = Interpolate(
        pStyle->LongRangeData_fRangeMult * 2.0f - 1.0f,
        fCombatOptimalRangeMultMin_uValue_str,
        fCombatOptimalRangeMultMid_uValue_str,
        fCombatOptimalRangeMultMax_uValue_str);
    float fExtraMult = 1.0f;
    if (apActor->p328 && apActor->GetSlot790()->ui30 >= iCombatOptimalRangeTargetVisibilityGroupCount_uValue_str) {
        fExtraMult = MapRangeClamped(
            apActor->p328->pCombatState->fTargetVisibility,
            fCombatOptimalRangeTargetVisibilityThresholdMin_uValue_str,
            fCombatOptimalRangeTargetVisibilityThresholdMax_uValue_str,
            fCombatOptimalRangeTargetVisibilityMultMin_uValue_str,
            fCombatOptimalRangeTargetVisibilityMultMax_uValue_str);
    }
    return fStyleMult * fDefMult * fExtraMult;
}
}   // namespace ns_CombatAIFormulas_CalcOptimalRangeMult
#pragma pop_macro("VPAD10")
#pragma pop_macro("VPAD50")

// @f4 0x14123eeb0  game/ai/combat/CombatAIFormulas_Misc.cpp:163
namespace ns_CombatAIFormulas_CalcDesiredRangeScoreMult {
extern "C" float CombatAIFormulas_CalcDefensiveMultOffset();
extern "C" void CombatAIFormulas_Interpolate_3(float, float, float, float);

extern float fCombatInventoryDesiredRangeScoreMultMin_uValue_str;
extern float fCombatInventoryDesiredRangeScoreMultMid_uValue_str;
extern float fCombatInventoryDesiredRangeScoreMultMax_uValue_str;

void CombatAIFormulas_CalcDesiredRangeScoreMult()
{
    CombatAIFormulas_Interpolate_3(CombatAIFormulas_CalcDefensiveMultOffset(), fCombatInventoryDesiredRangeScoreMultMin_uValue_str, fCombatInventoryDesiredRangeScoreMultMid_uValue_str, fCombatInventoryDesiredRangeScoreMultMax_uValue_str);
}
}   // namespace ns_CombatAIFormulas_CalcDesiredRangeScoreMult

// @f4 0x14123f090  game/ai/combat/CombatAIFormulas_Misc.cpp:206
namespace ns_CombatAIFormulas_CalcPathRefLocationUpdateTime {
extern float fCombatPathingRefLocationUpdateTimeMax_uValue_str;
extern float fCombatPathingRefLocationUpdateTimeDistanceMax_uValue_str;
extern float fCombatPathingRefLocationUpdateTimeDistanceMin_uValue_str;
extern float fCombatPathingRefLocationUpdateTimeMin_uValue_str;

float CombatUtilities_CalculateDistanceSquared_TESObjectREFR(void* self);
float CombatAIFormulas_Interpolate_2(float a, float b, float c, float d, float e);

float CombatAIFormulas_CalcPathRefLocationUpdateTime(void* apActor)
{
    float a = CombatUtilities_CalculateDistanceSquared_TESObjectREFR(apActor);
    return CombatAIFormulas_Interpolate_2(a, fCombatPathingRefLocationUpdateTimeDistanceMin_uValue_str * fCombatPathingRefLocationUpdateTimeDistanceMin_uValue_str, fCombatPathingRefLocationUpdateTimeDistanceMax_uValue_str * fCombatPathingRefLocationUpdateTimeDistanceMax_uValue_str, fCombatPathingRefLocationUpdateTimeMin_uValue_str, fCombatPathingRefLocationUpdateTimeMax_uValue_str);
}
}   // namespace ns_CombatAIFormulas_CalcPathRefLocationUpdateTime

// @f4 0x14123f0e0  game/ai/combat/CombatAIFormulas_Misc.cpp:216

class Actor;
char* Actor_GetCombatStyle(void* object);
float CombatAIFormulas_Interpolate(float value, float low, float high);
extern float fCombatAvoidThreatChanceMin_uValue_str;
extern float fCombatAvoidThreatChanceMax_uValue_str;

// src: reasoned name (passes the float at offset 0x44 of the object Actor_GetCombatStyle returns, with the two global limits
// fCombatAvoidThreatChanceMin_uValue_str and fCombatAvoidThreatChanceMax_uValue_str, on to CombatAIFormulas_Interpolate).
float CombatAIFormulas::CalcAvoidThreatChance(Actor* object)
{
    return CombatAIFormulas_Interpolate(*reinterpret_cast<float*>(Actor_GetCombatStyle(object) + 0x44), fCombatAvoidThreatChanceMin_uValue_str, fCombatAvoidThreatChanceMax_uValue_str);
}


// @f4 0x14123f110  game/ai/combat/CombatAIFormulas_Misc.cpp:227

class Actor;
char* Actor_GetCombatStyle(void* object);
float CombatAIFormulas_Interpolate(float value, float low, float high);
extern float fCombatDodgeChanceMin_uValue_str;
extern float fCombatDodgeChanceMax_uValue_str;

// src: reasoned name (passes the float at offset 0x48 of the object Actor_GetCombatStyle returns, with the two global limits
// fCombatDodgeChanceMin_uValue_str and fCombatDodgeChanceMax_uValue_str, on to CombatAIFormulas_Interpolate).
float CombatAIFormulas::CalcDodgeChance(Actor* object)
{
    return CombatAIFormulas_Interpolate(*reinterpret_cast<float*>(Actor_GetCombatStyle(object) + 0x48), fCombatDodgeChanceMin_uValue_str, fCombatDodgeChanceMax_uValue_str);
}


// @f4 0x14123f140  game/ai/combat/CombatAIFormulas_Misc.cpp:238

class Actor;
char* Actor_GetCombatStyle(void* object);
float CombatAIFormulas_Interpolate(float value, float low, float high);
extern float fCombatEvadeChanceMin_uValue_str;
extern float fCombatEvadeChanceMax_uValue_str;

// src: reasoned name (passes the float at offset 0x4C of the object Actor_GetCombatStyle returns, with the two global limits
// fCombatEvadeChanceMin_uValue_str and fCombatEvadeChanceMax_uValue_str, on to CombatAIFormulas_Interpolate).
float CombatAIFormulas::CalcEvadeChance(Actor* object)
{
    return CombatAIFormulas_Interpolate(*reinterpret_cast<float*>(Actor_GetCombatStyle(object) + 0x4C), fCombatEvadeChanceMin_uValue_str, fCombatEvadeChanceMax_uValue_str);
}


// @f4 0x14123f170  game/ai/combat/CombatAIFormulas_Misc.cpp:250
namespace ns_CombatAIFormulas_CalcSearchStartWaitTime {
float MapRangeClamped(float value, float inMin, float inMax, float outMin, float outMax);

extern const float fCombatSearchStartWaitDistanceMin_uValue_str;
extern const float fCombatSearchStartWaitDistanceMax_uValue_str;
extern const float fCombatSearchStartWaitTimeMin_uValue_str;
extern const float fCombatSearchStartWaitTimeMax_uValue_str;

struct Actor;
float CombatUtilities_CalculateDistanceSquared_TESObjectREFR(Actor* object); // squared distance

struct Actor
{
    float CombatAIFormulas_CalcSearchStartWaitTime();
};

float Actor::CombatAIFormulas_CalcSearchStartWaitTime()
{
    float value = CombatUtilities_CalculateDistanceSquared_TESObjectREFR(this);
    return MapRangeClamped(value, fCombatSearchStartWaitDistanceMin_uValue_str * fCombatSearchStartWaitDistanceMin_uValue_str, fCombatSearchStartWaitDistanceMax_uValue_str * fCombatSearchStartWaitDistanceMax_uValue_str, fCombatSearchStartWaitTimeMin_uValue_str, fCombatSearchStartWaitTimeMax_uValue_str);
}
}   // namespace ns_CombatAIFormulas_CalcSearchStartWaitTime

// @f4 0x14123f200  bsmain/BSQueuedResourceCollection.h:216
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool CombatAIFormulas_Misc_lambda_2f5d21ae_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *appObject, *apValue);
	return false;
}

// @f4 0x14123f280  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatAIFormulas_Misc_lambda_df16fad0_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool CombatAIFormulas_Misc_lambda_df16fad0_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatAIFormulas_Misc_lambda_df16fad0_operator_call

// @f4 0x14123f310  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatAIFormulas_Misc_lambda_29825a74_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool CombatAIFormulas_Misc_lambda_29825a74_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatAIFormulas_Misc_lambda_29825a74_operator_call

// @f4 0x14123f330  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatAIFormulas_Misc_lambda_29825a74_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool CombatAIFormulas_Misc_lambda_29825a74_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatAIFormulas_Misc_lambda_29825a74_helper_func_cdecl

// @f4 0x14123f380  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatAIFormulas_Misc_lambda_1485f60d_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatAIFormulas_Misc_lambda_1485f60d_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_CombatAIFormulas_Misc_lambda_1485f60d_operator_call

// @f4 0x14123f3d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatAIFormulas_Misc_lambda_1485f60d_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatAIFormulas_Misc_lambda_1485f60d_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_CombatAIFormulas_Misc_lambda_1485f60d_helper_func_cdecl

// @f4 0x142ac2120  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatAIFormulas_Misc {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatAIFormulas_Misc();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatAIFormulas_Misc() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatAIFormulas_Misc);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatAIFormulas_Misc

// @f4 0x142ac2150  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatAIFormulas_Misc()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142ac2160  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatAIFormulas_Misc();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatAIFormulas_Misc()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatAIFormulas_Misc);
}

// @f4 0x142ac2170  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatAIFormulas_Misc {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatAIFormulas_Misc();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatAIFormulas_Misc()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatAIFormulas_Misc);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatAIFormulas_Misc

// @f4 0x142ac2180  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatAIFormulas_Misc {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatAIFormulas_Misc();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatAIFormulas_Misc()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatAIFormulas_Misc);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatAIFormulas_Misc

// @f4 0x142ac2190  bscore/bscoremath.h:47
namespace ns_init_DEG_15_CombatAIFormulas_Misc {
extern float DEG_1_CombatAIFormulas_Misc;
extern float real_41700000;
extern float DEG_15_CombatAIFormulas_Misc;

void init_DEG_15_CombatAIFormulas_Misc()
{
	DEG_15_CombatAIFormulas_Misc = real_41700000 * DEG_1_CombatAIFormulas_Misc;
}
}   // namespace ns_init_DEG_15_CombatAIFormulas_Misc

// @f4 0x142ac21b0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_CombatAIFormulas_Misc {
extern float DEG_TO_RAD_CombatAIFormulas_Misc;
extern float DEG_1_CombatAIFormulas_Misc;

void init_DEG_1_CombatAIFormulas_Misc()
{
    DEG_1_CombatAIFormulas_Misc = DEG_TO_RAD_CombatAIFormulas_Misc;
}
}   // namespace ns_init_DEG_1_CombatAIFormulas_Misc

// @f4 0x142ac21d0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_CombatAIFormulas_Misc[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatAIFormulas_Misc()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CombatAIFormulas_Misc, 0);
}

// @f4 0x142ac21e0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatAIFormulas_Misc {
extern float fHk2BSScaleSC_CombatAIFormulas_Misc;
extern float fBS2HkScaleSC_CombatAIFormulas_Misc;

float init_bhkConvert_fBS2HkScaleSC_CombatAIFormulas_Misc()
{
    fBS2HkScaleSC_CombatAIFormulas_Misc = 1.0f / fHk2BSScaleSC_CombatAIFormulas_Misc;
    return 1.0f / fHk2BSScaleSC_CombatAIFormulas_Misc;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatAIFormulas_Misc

// @f4 0x142ac2200  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatAIFormulas_Misc {
extern float DEG_15_CombatAIFormulas_Misc;
extern float fMaxAngleToConsiderForwardC_CombatAIFormulas_Misc;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatAIFormulas_Misc()
{
    fMaxAngleToConsiderForwardC_CombatAIFormulas_Misc = DEG_15_CombatAIFormulas_Misc;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatAIFormulas_Misc

// @f4 0x142ac2220  bspathfinding/MovementDefines.h:205
extern float DEG_1_CombatAIFormulas_Misc;
extern float fSmallAngleS_CombatAIFormulas_Misc;

void init_Movement_Constants_fSmallAngleS_CombatAIFormulas_Misc()
{
    fSmallAngleS_CombatAIFormulas_Misc = DEG_1_CombatAIFormulas_Misc;
}

// @f4 0x142ac2240  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatAIFormulas_Misc {
extern float DEG_1_CombatAIFormulas_Misc;
extern float fSmallAngleSpeedS_CombatAIFormulas_Misc;

void init_Movement_Constants_fSmallAngleSpeedS_CombatAIFormulas_Misc()
{
    fSmallAngleSpeedS_CombatAIFormulas_Misc = DEG_1_CombatAIFormulas_Misc;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatAIFormulas_Misc

// @f4 0x142ac2260  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatAIFormulas_Misc {
extern float fBS2HkScaleSC_CombatAIFormulas_Misc;
extern float vBS2HkScaleSC_CombatAIFormulas_Misc;
extern float vBS2HkScaleSC_m128_f32_1_CombatAIFormulas_Misc;
extern float vBS2HkScaleSC_m128_f32_2_CombatAIFormulas_Misc;

void init_bhkConvert_vBS2HkScaleSC_CombatAIFormulas_Misc()
{
	vBS2HkScaleSC_CombatAIFormulas_Misc = fBS2HkScaleSC_CombatAIFormulas_Misc;
	vBS2HkScaleSC_m128_f32_1_CombatAIFormulas_Misc = fBS2HkScaleSC_CombatAIFormulas_Misc;
	vBS2HkScaleSC_m128_f32_2_CombatAIFormulas_Misc = fBS2HkScaleSC_CombatAIFormulas_Misc;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatAIFormulas_Misc

// @f4 0x142ac2290  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatAIFormulas_Misc {
extern float fHk2BSScaleSC_CombatAIFormulas_Misc;
extern float vHk2BSScaleSC_CombatAIFormulas_Misc;
extern float vHk2BSScaleSC_m128_f32_1_CombatAIFormulas_Misc;
extern float vHk2BSScaleSC_m128_f32_2_CombatAIFormulas_Misc;

void init_bhkConvert_vHk2BSScaleSC_CombatAIFormulas_Misc()
{
	vHk2BSScaleSC_CombatAIFormulas_Misc = fHk2BSScaleSC_CombatAIFormulas_Misc;
	vHk2BSScaleSC_m128_f32_1_CombatAIFormulas_Misc = fHk2BSScaleSC_CombatAIFormulas_Misc;
	vHk2BSScaleSC_m128_f32_2_CombatAIFormulas_Misc = fHk2BSScaleSC_CombatAIFormulas_Misc;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatAIFormulas_Misc

// @f4 0x142bee290
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatAIFormulas_Misc {
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatAIFormulas_Misc()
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatAIFormulas_Misc

// @f4 0x142bee2f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatAIFormulas_Misc {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatAIFormulas_Misc()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatAIFormulas_Misc

// @f4 0x142bee300
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatAIFormulas_Misc {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatAIFormulas_Misc()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatAIFormulas_Misc

// @f4 0x142bee310
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatAIFormulas_Misc {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatAIFormulas_Misc()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatAIFormulas_Misc
