// Functions of game/ai/combat/CombatAIFormulas_Melee in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESObjectREFR.h"
#include <emmintrin.h>
#include <intrin.h>
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/ManagedObject.h"
#include "types/CombatAIFormulas.h"

// @f4 0x14123df20  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatAIFormulas_Melee_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool CombatAIFormulas_Melee_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatAIFormulas_Melee_lambda_3917b636_operator_call

// @f4 0x14123df70  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatAIFormulas_Melee_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatAIFormulas_Melee_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_CombatAIFormulas_Melee_lambda_4b841932_operator_call

// @f4 0x14123e160  game/ai/combat/CombatAIFormulas_Melee.cpp:152
namespace ns_CombatAIFormulas_CalcAttackChance {
extern float real_3f800000;

class BGSAttackData
{
public:
    char pad00[0x1c];
    float fAttackChance;        // 0x1c
    char pad20[0x8];
    uint32_t uiFlags;           // 0x28
    bool IsBlockable() const { return (uiFlags >> 2) & 1; }
};

class TESCombatStyle
{
public:
    char pad00[0x50];
    float fMultA;               // 0x50
    float fMultB;               // 0x54
    float fMultC;               // 0x58
};

class Actor : public TESObjectREFR
{
public:
    bool GetBlocking() const;
    TESCombatStyle* GetCombatStyle() const;
};

class CombatUtilities
{
public:
    static bool IsTargetWithinStrikeAngle(Actor* apActor, TESObjectREFR* apTarget, BGSAttackData* apAttackData, float afAngle, float* apOut, bool abFlag);
    static bool IsTargetIncapacitated(Actor* apActor);
};

class CombatAIFormulas
{
public:
    static float CalcAttackChance(Actor* apActor, Actor* apTarget, BGSAttackData* apAttackData);
};

// src: PC_PDB_2019 0x14123e160
float CombatAIFormulas::CalcAttackChance(Actor* apActor, Actor* apTarget, BGSAttackData* apAttackData)
{
    float fChance = apAttackData->fAttackChance;
    if (CombatUtilities::IsTargetIncapacitated(apTarget))
    {
        TESCombatStyle* pStyle = apActor->GetCombatStyle();
        fChance *= apAttackData->IsBlockable() ? pStyle->fMultB : pStyle->fMultA;
    }
    else if (apAttackData->IsBlockable())
    {
        if (apTarget->GetBlocking() && CombatUtilities::IsTargetWithinStrikeAngle(apTarget, apActor, 0, real_3f800000, 0, false))
            fChance *= apActor->GetCombatStyle()->fMultC;
    }
    return fChance;
}
}   // namespace ns_CombatAIFormulas_CalcAttackChance

// @f4 0x14123e230  game/ai/combat/CombatAIFormulas_Melee.cpp:118
namespace ns_CombatAIFormulas_CalcMeleeRetargetAttackChance {
extern const float real_3f800000;
extern float fCombatRetargetAttackChanceMax_uValue_str;
extern float fCombatRetargetAttackChanceMin_uValue_str;
extern float fCombatAttackChanceCrippledMultipleMult_uValue_str;
extern float fCombatAttackChanceCrippledSingleMult_uValue_str;
extern float AITimer_fTimer;
extern float fCombatAttackChanceLastAttackBonusTime_uValue_str;
extern float fCombatAttackChanceLastAttackBonus_uValue_str;

struct AITimeStamp {
    float fTimeStamp;

    float GetElapsedTime() const {
        return AITimer_fTimer - fTimeStamp;
    }
};

struct Block64 {
    uint64_t m_q0;
    uint64_t m_q1;
    uint64_t m_q2;
    uint64_t m_q3;
    uint64_t m_q4;
    uint64_t m_q5;
    uint64_t m_q6;
    uint64_t m_q7;
};

class TESCombatStyle {
public:
    Block64 m_blk0;
    Block64 m_blk1;
    Block64 m_blk2;
    uint64_t m_fieldC0;
    uint64_t m_fieldC8;
    uint64_t m_fieldD0;
    uint64_t m_fieldD8;
    uint32_t uiFlags;

    bool AllowMeleeRetarget() const {
        return (static_cast<uint8_t>(uiFlags >> 4) & 1) != 0;
    }
};

class TESRace {
public:
    Block64 m_blk0;
    Block64 m_blk1;
    Block64 m_blk2;
    Block64 m_blk3;
    Block64 m_blk4;
    Block64 m_blk5;
    Block64 m_blk6;
    uint64_t m_field1C0;
    uint64_t m_field1C8;
    uint64_t m_field1D0;
    uint32_t uiFlags;

    bool CanCripple() const {
        return (static_cast<uint8_t>(uiFlags >> 19) & 1) != 0;
    }
};

class CombatState {
public:
    Block64 m_blk0;
    uint64_t m_field40;
    uint64_t m_field48;
    uint64_t m_field50;
    AITimeStamp kLastAttackTime;

    AITimeStamp GetLastAttackTime() const {
        return kLastAttackTime;
    }
};

class CombatController {
public:
    Block64 m_blk0;
    uint64_t m_field40;
    CombatState* pCombatState;
};

class Actor {
public:
    Block64 m_blk0;
    Block64 m_blk1;
    Block64 m_blk2;
    Block64 m_blk3;
    Block64 m_blk4;
    Block64 m_blk5;
    Block64 m_blk6;
    Block64 m_blk7;
    Block64 m_blk8;
    Block64 m_blk9;
    Block64 m_blk10;
    Block64 m_blk11;
    uint64_t m_field300;
    uint64_t m_field308;
    uint64_t m_field310;
    uint64_t m_field318;
    uint64_t m_field320;
    CombatController* pCombatController;
    Block64 m_blk12;
    Block64 m_blk13;
    Block64 m_blk14;
    uint64_t m_field3F0;
    uint64_t m_field3F8;
    uint64_t m_field400;
    uint64_t m_field408;
    uint64_t m_field410;
    TESRace* pRace;

    TESCombatStyle* GetCombatStyle() const;
};

class CombatFormulas {
public:
    static unsigned int GetNumCrippledAttackConditions(const Actor& arActor);
};

class CombatAIFormulas {
public:
    static float CalcModifiedOffensiveMult(Actor* apActor);
    static float CalcMeleeRetargetAttackChance(Actor* apActor);
};

float LerpByFactor(float afFactor, float afMin, float afMax);
float MapRangeClamped(float afValue, float afInMin, float afInMax, float afOutMin, float afOutMax);

inline float GetCrippleAttackChanceMult(const Actor* apActor) {
    if (apActor->pRace->CanCripple()) {
        unsigned int uiCrippled = CombatFormulas::GetNumCrippledAttackConditions(*apActor);
        if (uiCrippled > 1) {
            return fCombatAttackChanceCrippledMultipleMult_uValue_str;
        }
        if (uiCrippled != 0) {
            return fCombatAttackChanceCrippledSingleMult_uValue_str;
        }
    }
    return real_3f800000;
}

// src: PC_PDB_2019 0x14123e230
float CombatAIFormulas::CalcMeleeRetargetAttackChance(Actor* apActor) {
    float fChance = 0.0f;
    if (apActor->GetCombatStyle()->AllowMeleeRetarget()) {
        fChance = LerpByFactor(CalcModifiedOffensiveMult(apActor), fCombatRetargetAttackChanceMin_uValue_str, fCombatRetargetAttackChanceMax_uValue_str);
        fChance *= GetCrippleAttackChanceMult(apActor);

        CombatController* pController = apActor->pCombatController;
        if (pController) {
            float fMaxTime = fCombatAttackChanceLastAttackBonusTime_uValue_str;
            float fElapsed = pController->pCombatState->GetLastAttackTime().GetElapsedTime();
            if (fElapsed >= fMaxTime) {
                fElapsed = fMaxTime;
            }
            fChance *= MapRangeClamped(fElapsed, 0.0f, fMaxTime, real_3f800000, fCombatAttackChanceLastAttackBonus_uValue_str);
        }
    }
    return fChance;
}
}   // namespace ns_CombatAIFormulas_CalcMeleeRetargetAttackChance

// @f4 0x14123e340  game/ai/combat/CombatAIFormulas_Melee.cpp:173

class Actor;
char* Actor_GetCombatStyle(void* object);
float CombatAIFormulas_Interpolate(float value, float low, float high);
extern float fCombatSpecialAttackChanceMin_uValue_str;
extern float fCombatSpecialAttackChanceMax_uValue_str;

// src: reasoned name (passes the float at offset 0x6C of the object Actor_GetCombatStyle returns, with the two global limits
// fCombatSpecialAttackChanceMin_uValue_str and fCombatSpecialAttackChanceMax_uValue_str, on to CombatAIFormulas_Interpolate).
float CombatAIFormulas::CalcSpecialAttackChance(Actor* object)
{
    return CombatAIFormulas_Interpolate(*reinterpret_cast<float*>(Actor_GetCombatStyle(object) + 0x6C), fCombatSpecialAttackChanceMin_uValue_str, fCombatSpecialAttackChanceMax_uValue_str);
}


// @f4 0x14123e3f0  game/ai/combat/CombatAIFormulas_Melee.cpp:200
namespace ns_CombatAIFormulas_CalcBlockThreatChance {
extern float fCombatBlockThreatChanceMax_uValue_str;
extern float fCombatBlockThreatChanceMin_uValue_str;

float LerpByFactor(float a, float b, float c);

struct Actor
{
    float CombatAIFormulas_CalcBlockThreatChance();
};

float CombatAIFormulas_CalcDefensiveMult(Actor* self);

float Actor::CombatAIFormulas_CalcBlockThreatChance()
{
    return LerpByFactor(CombatAIFormulas_CalcDefensiveMult(this), fCombatBlockThreatChanceMin_uValue_str, fCombatBlockThreatChanceMax_uValue_str);
}
}   // namespace ns_CombatAIFormulas_CalcBlockThreatChance

// @f4 0x14123e4e0  game/ai/combat/CombatAIFormulas_Melee.cpp:230
namespace ns_CombatAIFormulas_CalcBlockStartDistance {
struct CombatPath;
struct CombatActor;

extern const float fCombatBlockStartDistanceMax_uValue_str;
extern const float fCombatBlockStartDistanceMin_uValue_str;

float CombatAIFormulas_CalcDefensiveMult(CombatPath* path);
bool CombatUtilities_IsActorUsingMagic(CombatActor* actor);
float CombatAIFormulas_Interpolate(float score, float threshold, float scale);
float CombatUtilities_CalculateMeleeAttackRange(CombatActor* actor, CombatPath* path);

float CombatAIFormulas_CalcBlockStartDistance(CombatPath* apActor, CombatActor* apTarget)
{
    float score = CombatAIFormulas_CalcDefensiveMult(apActor);
    if (CombatUtilities_IsActorUsingMagic(apTarget))
        score = 0.0f;
    const float adjustedScore = CombatAIFormulas_Interpolate(score, fCombatBlockStartDistanceMin_uValue_str, fCombatBlockStartDistanceMax_uValue_str);
    return CombatUtilities_CalculateMeleeAttackRange(apTarget, apActor) + adjustedScore;
}
}   // namespace ns_CombatAIFormulas_CalcBlockStartDistance

// @f4 0x14123e550  game/ai/combat/CombatAIFormulas_Melee.cpp:248
namespace ns_CombatAIFormulas_CalcBlockStopDistance {
class Actor;
extern "C" float CombatAIFormulas_CalcDefensiveMult(void* self);
extern "C" bool CombatUtilities_IsActorUsingMagic(void* self);
extern "C" float CombatAIFormulas_Interpolate(float a, float b, float c);
extern "C" float CombatUtilities_CalculateMeleeAttackRange(void* self, void* other);
extern "C" float fCombatBlockStopDistanceMax_uValue_str;
extern "C" float fCombatBlockStopDistanceMin_uValue_str;

extern "C" float CombatAIFormulas_CalcBlockStopDistance(Actor* apActor, Actor* apTarget)
{
    float f = CombatAIFormulas_CalcDefensiveMult(apActor);
    if (CombatUtilities_IsActorUsingMagic(apTarget)) {
        f = 0.0f;
    }
    float lerped = CombatAIFormulas_Interpolate(f, fCombatBlockStopDistanceMin_uValue_str, fCombatBlockStopDistanceMax_uValue_str);
    float result = CombatUtilities_CalculateMeleeAttackRange(apTarget, apActor);
    return result + lerped;
}
}   // namespace ns_CombatAIFormulas_CalcBlockStopDistance

// @f4 0x14123e5c0  game/ai/combat/CombatAIFormulas_Melee.cpp:265
namespace ns_CombatAIFormulas_CalcBlockTime {
extern float fCombatBlockTimeMin_uValue_str;
extern float fCombatBlockTimeMid_uValue_str;
extern float fCombatBlockTimeMax_uValue_str;

float CombatAIFormulas_CalcDefensiveMult();
void CombatAIFormulas_Interpolate_3(float, float, float, float);

void CombatAIFormulas_CalcBlockTime()
{
    CombatAIFormulas_Interpolate_3(CombatAIFormulas_CalcDefensiveMult() * 2.0f - 1.0f, fCombatBlockTimeMin_uValue_str, fCombatBlockTimeMid_uValue_str, fCombatBlockTimeMax_uValue_str);
}
}   // namespace ns_CombatAIFormulas_CalcBlockTime

// @f4 0x14123e600  game/ai/combat/CombatAIFormulas_Melee.cpp:278
namespace ns_CombatAIFormulas_CalcBashChance {
struct Actor;

extern float fCombatBashChanceMin_uValue_str;
extern float fCombatBashChanceMax_uValue_str;

float CombatAIFormulas_CalcDefensiveMult(Actor* apActor);                                   // src: PDB 1.10.155 (CalcDefensiveMult)
float CombatAIFormulas_Interpolate(float aValue, float aMin, float aMax);            // src: PDB 1.10.155 (Interpolate)
float CombatAIFormulas_CalcBashChanceMult(Actor* apActor, Actor* apTarget);                 // src: PDB 1.10.155 (CalcBashChanceMult)

// src: PDB 1.10.155
namespace CombatAIFormulas
{
    float CalcBashChance(Actor* apActor, Actor* apTarget);
}

float CombatAIFormulas::CalcBashChance(Actor* apActor, Actor* apTarget)
{
    float defensiveMult = CombatAIFormulas_CalcDefensiveMult(apActor);
    float interpolated = CombatAIFormulas_Interpolate(defensiveMult, fCombatBashChanceMin_uValue_str, fCombatBashChanceMax_uValue_str);
    float bashChanceMult = CombatAIFormulas_CalcBashChanceMult(apActor, apTarget);
    return bashChanceMult * interpolated;
}
}   // namespace ns_CombatAIFormulas_CalcBashChance

// @f4 0x14123e660  game/ai/combat/CombatAIFormulas_Melee.cpp:292
namespace ns_CombatAIFormulas_CalcOffensiveBashChance {
// CombatAIFormulas_CalcOffensiveBashChance: multiplies the target's base factor by its clamped modifier.

extern float fCombatOffensiveBashChanceMin_uValue_str;
extern float fCombatOffensiveBashChanceMax_uValue_str;

float CombatAIFormulas_Interpolate(float a_value, float a_min, float a_max);

struct Actor
{
    float CombatAIFormulas_CalcOffensiveBashChance(void* a_target);
    float CombatAIFormulas_CalcModifiedOffensiveMult(void* a_target);
    float CombatAIFormulas_CalcBashChanceMult(void* a_target);
};

float Actor::CombatAIFormulas_CalcOffensiveBashChance(void* apTarget)
{
    float modifier = CombatAIFormulas_Interpolate(CombatAIFormulas_CalcModifiedOffensiveMult(apTarget), fCombatOffensiveBashChanceMin_uValue_str, fCombatOffensiveBashChanceMax_uValue_str);
    return CombatAIFormulas_CalcBashChanceMult(apTarget) * modifier;
}
}   // namespace ns_CombatAIFormulas_CalcOffensiveBashChance

// @f4 0x14123e6c0  game/ai/combat/CombatAIFormulas_Melee.cpp:307

struct Result
{
    uint8_t unk00[0x5c];
    float unk5c;
    float unk60;
    float unk64;
    float unk68;
};

struct Actor
{
    uint8_t unk00[0x134];
    uint8_t unk134;
};

extern int BGSEquipIndex_INVALID;
extern float real_3f800000;
extern float fCombatBashTargetBlockingMult_uValue_str;

Result* Actor_GetCombatStyle(void* first, Actor* second);
bool Actor_IsPowerAttacking(Actor* subject);
bool Actor_IsAttacking(Actor* subject, int value);
bool Actor_GetBlocking(Actor* subject);
bool CombatUtilities_IsTargetWithinStrikeAngle(Actor* subject, void* first, int mode, float scale, void* unused, bool flag);

float CombatAIFormulas::CalcBashChanceMult(Actor* first, Actor* second)
{
    Result* result = Actor_GetCombatStyle(first, second);
    float value = result->unk5c;

    if (second->unk134 & 0xc0)
        value *= result->unk60;
    else if (Actor_IsPowerAttacking(second))
        value *= result->unk68;
    else if (Actor_IsAttacking(second, BGSEquipIndex_INVALID))
        value *= result->unk64;
    else if (Actor_GetBlocking(second))
        if (CombatUtilities_IsTargetWithinStrikeAngle(second, first, 0, real_3f800000, 0, false))
            value *= fCombatBashTargetBlockingMult_uValue_str;

    return value;
}


// @f4 0x14123e810  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatAIFormulas_Melee_lambda_184be67c_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool CombatAIFormulas_Melee_lambda_184be67c_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatAIFormulas_Melee_lambda_184be67c_operator_call

// @f4 0x14123e890  bsmain/BSQueuedResourceCollection.h:216
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool CombatAIFormulas_Melee_lambda_e931915b_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}

// @f4 0x14123e920  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatAIFormulas_Melee_lambda_c82bbf1d_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool CombatAIFormulas_Melee_lambda_c82bbf1d_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatAIFormulas_Melee_lambda_c82bbf1d_operator_call

// @f4 0x14123e940  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatAIFormulas_Melee_lambda_c82bbf1d_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool CombatAIFormulas_Melee_lambda_c82bbf1d_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatAIFormulas_Melee_lambda_c82bbf1d_helper_func_cdecl

// @f4 0x14123e990  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatAIFormulas_Melee_lambda_d1e88cbc_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatAIFormulas_Melee_lambda_d1e88cbc_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_CombatAIFormulas_Melee_lambda_d1e88cbc_operator_call

// @f4 0x14123e9e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatAIFormulas_Melee_lambda_d1e88cbc_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatAIFormulas_Melee_lambda_d1e88cbc_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_CombatAIFormulas_Melee_lambda_d1e88cbc_helper_func_cdecl

// @f4 0x142ac1f80  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatAIFormulas_Melee {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatAIFormulas_Melee();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatAIFormulas_Melee() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatAIFormulas_Melee);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatAIFormulas_Melee

// @f4 0x142ac1fb0  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatAIFormulas_Melee()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142ac1fc0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatAIFormulas_Melee {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatAIFormulas_Melee();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatAIFormulas_Melee()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatAIFormulas_Melee);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatAIFormulas_Melee

// @f4 0x142ac1fd0  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatAIFormulas_Melee();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatAIFormulas_Melee()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatAIFormulas_Melee);
}

// @f4 0x142ac1fe0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatAIFormulas_Melee {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatAIFormulas_Melee();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatAIFormulas_Melee()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatAIFormulas_Melee);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatAIFormulas_Melee

// @f4 0x142ac1ff0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_CombatAIFormulas_Melee {
extern float DEG_1_CombatAIFormulas_Melee;
extern float real_41700000;
extern float DEG_15_CombatAIFormulas_Melee;

void init_DEG_15_CombatAIFormulas_Melee()
{
	DEG_15_CombatAIFormulas_Melee = real_41700000 * DEG_1_CombatAIFormulas_Melee;
}
}   // namespace ns_init_DEG_15_CombatAIFormulas_Melee

// @f4 0x142ac2010  bscore/bscoremath.h:44
namespace ns_init_DEG_1_CombatAIFormulas_Melee {
extern float DEG_TO_RAD_CombatAIFormulas_Melee;
extern float DEG_1_CombatAIFormulas_Melee;

void init_DEG_1_CombatAIFormulas_Melee()
{
    DEG_1_CombatAIFormulas_Melee = DEG_TO_RAD_CombatAIFormulas_Melee;
}
}   // namespace ns_init_DEG_1_CombatAIFormulas_Melee

// @f4 0x142ac2030  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_CombatAIFormulas_Melee[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatAIFormulas_Melee()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CombatAIFormulas_Melee, 0);
}

// @f4 0x142ac2040  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatAIFormulas_Melee {
extern float fHk2BSScaleSC_CombatAIFormulas_Melee;
extern float fBS2HkScaleSC_CombatAIFormulas_Melee;

float init_bhkConvert_fBS2HkScaleSC_CombatAIFormulas_Melee()
{
    fBS2HkScaleSC_CombatAIFormulas_Melee = 1.0f / fHk2BSScaleSC_CombatAIFormulas_Melee;
    return 1.0f / fHk2BSScaleSC_CombatAIFormulas_Melee;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatAIFormulas_Melee

// @f4 0x142ac2060  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatAIFormulas_Melee {
extern float DEG_15_CombatAIFormulas_Melee;
extern float fMaxAngleToConsiderForwardC_CombatAIFormulas_Melee;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatAIFormulas_Melee()
{
    fMaxAngleToConsiderForwardC_CombatAIFormulas_Melee = DEG_15_CombatAIFormulas_Melee;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatAIFormulas_Melee

// @f4 0x142ac2080  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_CombatAIFormulas_Melee {
extern float DEG_1_CombatAIFormulas_Melee;
extern float fSmallAngleS_CombatAIFormulas_Melee;

void init_Movement_Constants_fSmallAngleS_CombatAIFormulas_Melee()
{
    fSmallAngleS_CombatAIFormulas_Melee = DEG_1_CombatAIFormulas_Melee;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CombatAIFormulas_Melee

// @f4 0x142ac20a0  bspathfinding/MovementDefines.h:208
extern float DEG_1_CombatAIFormulas_Melee;
extern float fSmallAngleSpeedS_CombatAIFormulas_Melee;

void init_Movement_Constants_fSmallAngleSpeedS_CombatAIFormulas_Melee()
{
    fSmallAngleSpeedS_CombatAIFormulas_Melee = DEG_1_CombatAIFormulas_Melee;
}

// @f4 0x142ac20c0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatAIFormulas_Melee {
extern float fBS2HkScaleSC_CombatAIFormulas_Melee;
extern float vBS2HkScaleSC_CombatAIFormulas_Melee;
extern float vBS2HkScaleSC_m128_f32_1_CombatAIFormulas_Melee;
extern float vBS2HkScaleSC_m128_f32_2_CombatAIFormulas_Melee;

void init_bhkConvert_vBS2HkScaleSC_CombatAIFormulas_Melee()
{
	vBS2HkScaleSC_CombatAIFormulas_Melee = fBS2HkScaleSC_CombatAIFormulas_Melee;
	vBS2HkScaleSC_m128_f32_1_CombatAIFormulas_Melee = fBS2HkScaleSC_CombatAIFormulas_Melee;
	vBS2HkScaleSC_m128_f32_2_CombatAIFormulas_Melee = fBS2HkScaleSC_CombatAIFormulas_Melee;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatAIFormulas_Melee

// @f4 0x142ac20f0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatAIFormulas_Melee {
extern float fHk2BSScaleSC_CombatAIFormulas_Melee;
extern float vHk2BSScaleSC_CombatAIFormulas_Melee;
extern float vHk2BSScaleSC_m128_f32_1_CombatAIFormulas_Melee;
extern float vHk2BSScaleSC_m128_f32_2_CombatAIFormulas_Melee;

void init_bhkConvert_vHk2BSScaleSC_CombatAIFormulas_Melee()
{
	vHk2BSScaleSC_CombatAIFormulas_Melee = fHk2BSScaleSC_CombatAIFormulas_Melee;
	vHk2BSScaleSC_m128_f32_1_CombatAIFormulas_Melee = fHk2BSScaleSC_CombatAIFormulas_Melee;
	vHk2BSScaleSC_m128_f32_2_CombatAIFormulas_Melee = fHk2BSScaleSC_CombatAIFormulas_Melee;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatAIFormulas_Melee

// @f4 0x142bee200
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatAIFormulas_Melee {
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatAIFormulas_Melee()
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatAIFormulas_Melee

// @f4 0x142bee260
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatAIFormulas_Melee {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatAIFormulas_Melee()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatAIFormulas_Melee

// @f4 0x142bee270
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatAIFormulas_Melee {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatAIFormulas_Melee()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatAIFormulas_Melee

// @f4 0x142bee280
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatAIFormulas_Melee {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatAIFormulas_Melee()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatAIFormulas_Melee
